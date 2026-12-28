#!/usr/bin/env bash
# Run on the real Pi. Read-only, no driver reload or writes to device nodes.
set -euo pipefail
if [[ $# -ne 2 || ! $2 =~ ^(boot|module|builtin)$ ]]; then
  echo "Usage: bash check-pi.sh EXPECTED_KERNEL_RELEASE boot|module|builtin" >&2; exit 2
fi
expected=$1
phase=$2
fail=0
check() {
    local label=$1; shift
    if "$@"; then echo "PASS $label"; else echo "FAIL $label"; fail=1; fi
}
dt=/sys/firmware/devicetree/base
echo "UTC $(date -u +%FT%TZ) | $(uname -mrs)"
check ARM64 test "$(uname -m)" = aarch64
check Release test "$(uname -r)" = "$expected"
check Board grep -aq 'raspberrypi,4-model-b' "$dt/compatible"
check Modules test -d "/lib/modules/$(uname -r)"
findmnt -n -o TARGET,SOURCE,FSTYPE --mountpoint / || true
findmnt -n -o TARGET,SOURCE,FSTYPE --mountpoint /boot/firmware || true
lsblk -o NAME,TYPE,TRAN,MOUNTPOINTS || true
# shellcheck disable=SC2317
usb_root() {
    local dev
    dev=$(findmnt -n -o SOURCE --mountpoint /) || return 1
    lsblk -snro TRAN "$dev" | grep -x 'usb' >/dev/null
}
check 'USB root' usb_root
# shellcheck disable=SC2317
same_disk() {
    local rootdev bootdev parent
    rootdev=$(findmnt -n -o SOURCE --mountpoint /) || return 1
    bootdev=$(findmnt -n -o SOURCE --mountpoint /boot/firmware) || return 1
    parent=$(lsblk -dnro PKNAME "$rootdev") || return 1
    [[ -n $parent && $parent == "$(lsblk -dnro PKNAME "$bootdev")" ]]
}
check 'Root and /boot/firmware on same disk' same_disk
if [[ "$phase" != boot ]]; then
  for name in project_buttons project_lcd; do check "$name" test -c "/dev/$name"; done
  for pair in 'platform elt,buttons' 'spi elt,st7789'; do
    read -r bus compat <<< "$pair"
    matches=0
    for p in /sys/bus/"$bus"/devices/*; do
      [[ -r "$p/of_node/compatible" ]] || continue
      if tr '\0' '\n' < "$p/of_node/compatible" | grep -Fx "$compat" >/dev/null; then
        matches=$((matches+1))
        echo "$p -> $(readlink -f "$p/driver" || true)"
        check "$compat driver" test -L "$p/driver"
        owner=$(readlink -e "$p/driver/module" || true)
        mod=${owner##*/}
        if [[ "$phase" == builtin ]]; then
          # A built-in driver can legitimately have no driver/module symlink.
          here=$(cd "$(dirname "$0")" && pwd)
          dev=buttons
          [[ $bus != spi ]] || dev=st7789
          check "$compat config" grep -Fxq "CONFIG_ELT_${dev^^}=y" "$here/.config"
          check "$compat build record" grep -Fq "kernel/drivers/elt/$dev/" "/lib/modules/$expected/modules.builtin"
          if [[ -n "$mod" ]] && grep -q "^$mod " /proc/modules; then echo "FAIL $mod loaded as module"; fail=1; fi
        elif [[ -z $mod ]]; then
          echo "FAIL $compat cannot determine driver owner"; fail=1
        else
          check "$compat module" grep -q "^$mod " /proc/modules
        fi
        if [[ "$bus" == spi ]]; then check "no spidev conflict" test ! -e "/dev/spidev${p##*/spi}"; fi
      fi
    done
    check "exactly one $compat" test "$matches" -eq 1
  done
fi
echo 'Manual checks still needed: pin ownership, physical input/display, recovery and rollback.'
exit "$fail"
