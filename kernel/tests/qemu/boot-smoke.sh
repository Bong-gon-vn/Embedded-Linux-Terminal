#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
image=$(realpath "$1")
dtb=$(realpath "$2")
ver=$3
board=$4
mkdir -p initrd proof
flags=()
if [[ -n ${M3_TEST_SYSROOT:-} ]]; then flags+=("--sysroot=$M3_TEST_SYSROOT"); fi
aarch64-linux-gnu-gcc-14 "${flags[@]}" -Wall -Wextra -Werror -static -Os -s "-DEXPECT_RELEASE=\"$ver\"" init.c -o initrd/init
if [[ -n ${5:-} ]]; then cp "$5" initrd/m3_probe.ko; else rm -f initrd/m3_probe.ko; fi
cat > root.list <<'LIST'
dir /dev 0755 0 0
nod /dev/console 0600 0 0 c 5 1
nod /dev/kmsg 0600 0 0 c 1 11
file /init initrd/init 0755 0 0
LIST
if [[ -n ${5:-} ]]; then echo 'file /m3_probe.ko initrd/m3_probe.ko 0644 0 0' >> root.list; fi
if [[ -n ${6:-} ]]; then
    cp "$6" initrd/incompatible.ko
    echo 'file /incompatible.ko initrd/incompatible.ko 0644 0 0' >> root.list
fi
if [[ ${7:-} == check-dt ]]; then
    echo 'dir /expect-dt 0755 0 0' >> root.list
fi
if [[ -n ${M3_PAIR:-} ]]; then
    [[ "$board" == virt && -z ${5:-} ]] || exit 2
    for mod in button_driver project_lcd; do
        cp "$M3_PAIR/$mod.ko" "initrd/$mod.ko"
        echo "file /$mod.ko initrd/$mod.ko 0644 0 0" >> root.list
    done
fi
"${GEN_INIT_CPIO:-./gen_init_cpio}" root.list | gzip -1 > initramfs.cpio.gz
case "$board" in
    raspi4b) opts=(-machine raspi4b -dtb "$dtb" -smp 4); serial='console=ttyAMA1,115200 earlycon=pl011,mmio32,0xfe201000' ;;
    virt) opts=(-machine "virt,gic-version=2" -cpu cortex-a72 -m 1024M -smp 2); serial='console=ttyAMA0,115200 earlycon=pl011,mmio32,0x9000000' ;;
    *) exit 2;;
esac
log="proof/$board.log"
qemu-system-aarch64 --version | head -1
timeout 75s qemu-system-aarch64 "${opts[@]}" -display none -serial stdio -monitor none -nic none \
    -kernel "$image" -initrd initramfs.cpio.gz -append "$serial rdinit=/init panic=1 loglevel=7" -no-reboot > "$log" 2>&1 || rc=$?
tail -18 "$log"
grep -Fq 'M3: PASS' "$log" || { echo "Failed QEMU boot (rc=${rc:-0})"; exit 1; }
if [[ -n ${6:-} ]]; then
    grep -Fq 'M3: incompatible module rejected (ENOEXEC)' "$log"
    grep -Fq 'version magic' "$log"
fi
if [[ ${7:-} == check-dt ]]; then grep -Fq 'M3: both device tree nodes visible' "$log"; fi
if [[ -n ${5:-} ]]; then grep -Fq 'M3: external module unloaded' "$log"; fi
if [[ -n ${M3_PAIR:-} ]]; then
    for mod in button_driver project_lcd; do
        grep -Fq "M3: registered $mod" "$log"
        grep -Fq "M3: unloaded $mod" "$log"
    done
fi
