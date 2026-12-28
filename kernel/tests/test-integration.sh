#!/usr/bin/env bash
# Offline test of Kconfig + Kbuild on a new temporary copy of the source.
# The two fixture objects are NOT device drivers and must never be deployed.
set -euo pipefail
export LC_ALL=C
here=$(cd "$(dirname "$0")" && pwd)
archive="$HOME/ELT/downloads/linux-5eafcb4f0fe5b158f2c91895d337cbe93bc55cdb.tar.gz"
printf '70d4954deed19d7591de8664d69d69aebd6bc8db6234e2769877e53808b183a9  %s\n' "$archive" | sha256sum -c --status
testdir=$(mktemp -d "$HOME/ELT/.test-integration.XXXXXXXX")
trap 'rm -rf -- "$testdir"' EXIT
cd "$testdir"
mkdir src out
tar -xzf "$archive" --no-same-owner --strip-components=1 -C src
touch src/.elt-disposable
for group in buttons st7789; do
    folder="fixture/drivers/$group"
    mkdir -p "$folder"
    echo "obj-y += test_$group.o" > "$folder/Kbuild.builtin"
    cat > "$folder/test_$group.c" <<EOC
// SPDX-License-Identifier: GPL-2.0-only
#include <linux/module.h>
static int __init m3_test_${group}_start(void) { return 0; }
module_init(m3_test_${group}_start);
MODULE_LICENSE("GPL");
EOC
done
bash "$here/../build/integrate.sh" src fixture
buildkernel(){ make -C "$testdir/src" O="$testdir/out" -s ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- CC=aarch64-linux-gnu-gcc-14 -j2 "$@"; }
buildkernel bcm2711_defconfig
src/scripts/config --file out/.config -e SPI_BCM2835 -e ELT_BUTTONS -e ELT_ST7789
buildkernel olddefconfig
grep -x 'CONFIG_ELT_BUTTONS=y' out/.config
grep -x 'CONFIG_ELT_ST7789=y' out/.config
buildkernel drivers/elt/
cd out
aarch64-linux-gnu-ar t drivers/elt/built-in.a | tee fixture-members
grep -q '/test_buttons.o$' fixture-members
grep -q '/test_st7789.o$' fixture-members
echo 'PASS integration fixture only. Two ARM64 objects in built-in.a. No project drivers or final built-in Image tested.'
