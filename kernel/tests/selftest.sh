#!/usr/bin/env bash
# Offline guard and glue tests. This does not build a driver.
set -euo pipefail
cd "$(dirname "$0")/.."
unset G1 G2 G3 G4 G5 MODULE_TESTS M3_ID
temp=$(mktemp -d)
trap 'rm -rf -- "$temp"' EXIT
reject(){
    local pattern=$1; shift
    if "$@" > "$temp/error" 2>&1; then echo 'Unexpected success'; exit 1; fi
    grep -Fq "$pattern" "$temp/error" || { cat "$temp/error"; exit 1; }
    echo "PASS rejected: $pattern"
}
for f in build/*.sh tests/*.sh tests/qemu/*.sh; do bash -n "$f"; done
echo 'PASS bash -n'
reject 'G1 is pending' bash build/m3.sh build
reject 'G2 confirmation' env G1=approved bash build/m3.sh pack
for mode in builtin; do
    reject 'G3 requires' env G1=approved G2=approved bash build/m3.sh "$mode"
done
reject 'G4 requires' env G1=approved G2=approved G3=passed bash build/m3.sh builtin
reject 'G5 requires' env G1=approved G2=approved G3=passed G4=passed MODULE_TESTS=passed bash build/m3.sh builtin
# shellcheck disable=SC2016
reject 'Missing C code' env HOME="$temp" G1=approved G2=approved G3=passed bash -c 'mkdir -p "$HOME/ELT/evidence"; echo fixture > "$HOME/ELT/evidence/stock-package.config"; bash build/m3.sh drivers "$HOME"'
reject 'Invalid JOBS' env JOBS=0 bash build/m3.sh review
if [[ $(uname -m) == x86_64 ]]; then reject 'FAIL ARM64' bash tests/check-pi.sh dummy boot; fi
for d in buttons st7789; do
    mkdir -p "$temp/fixture/drivers/$d"
    echo "obj-y += $d.o" > "$temp/fixture/drivers/$d/Kbuild.builtin"
done
mkdir -p "$temp/tree/drivers"
touch "$temp/tree/.elt-disposable"
bash build/integrate.sh "$temp/tree" "$temp/fixture"
grep -Fq 'config ELT_BUTTONS' "$temp/tree/drivers/elt/Kconfig"
grep -Fq 'config ELT_ST7789' "$temp/tree/drivers/elt/Kconfig"
# shellcheck disable=SC2016
grep -Fq 'obj-$(CONFIG_ELT_ST7789) += st7789/' "$temp/tree/drivers/elt/Makefile"
grep -Fq 'source "drivers/elt/Kconfig"' "$temp/tree/drivers/Kconfig"
echo 'PASS generated Kbuild/Kconfig structure (synthetic directories only)'
