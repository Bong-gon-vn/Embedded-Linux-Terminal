#!/usr/bin/env bash
# Give the extracted kernel bundle as $1; write only to a fresh test folder.
set -euo pipefail
export LC_ALL=C
here=$(cd "$(dirname "$0")" && pwd)
bundle=$(realpath "${1:?Path to the extracted bundle}")
sdk="$bundle/sdk-x86_64"
dest="${2:?New directory for test outputs}"
mkdir "$dest"
dest=$(realpath "$dest")
[[ $dest != *[[:space:]]* && $sdk != *[[:space:]]* ]] || { echo 'Avoid spaces in build paths.'; exit 1; }
cp -a "$here/qemu/." "$dest/"
cd "$dest"
release=$(cat "$sdk/include/config/kernel.release")
test -s "$sdk/Module.symvers"
grep -Fxq "kernelrelease=$release" "$bundle/meta/manifest.txt"
cmp "$sdk/.config" "$bundle/meta/.config"
make -C "$sdk" ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- CC=aarch64-linux-gnu-gcc-14 M="$dest/mod" modules >module-build.log 2>&1 || { tail -30 module-build.log; exit 1; }
ko="$dest/mod/m3_probe.ko"
{
    aarch64-linux-gnu-readelf -h "$ko" | grep -E 'Machine:.*AArch64'
    name=$(modinfo -F name "$ko")
    magic=$(modinfo -F vermagic "$ko")
    echo "module=$name"
    echo "vermagic=$magic"
    [[ $name == m3_probe ]]
    python3 "$here/m3_verify.py" module "$sdk/.config" "$release" probe "$ko"
    aarch64-linux-gnu-readelf -SW "$ko" | grep -E '__versions|__version_ext_crcs'
    sha256sum mod/m3_probe.ko
    echo 'PASS external module build with SDK'
} | tee sdk-check.txt
if [[ ${3:-} == qemu ]]; then
    export GEN_INIT_CPIO="$bundle/meta/gen_init_cpio"
    # Negative control only. Change the compile-time preemption marker in a
    # disposable probe, leaving the actual SDK, source and target untouched.
    mkdir negative
    cp "$here/qemu/mod/"{Makefile,m3_probe.c} negative/
    echo '#undef CONFIG_PREEMPT_BUILD' > negative/mismatch.h
    make -C "$sdk" ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- CC=aarch64-linux-gnu-gcc-14 \
        M="$dest/negative" KCFLAGS="-include $dest/negative/mismatch.h" modules >negative-build.log 2>&1 || { tail -30 negative-build.log; exit 1; }
    bad="$dest/negative/m3_probe.ko"
    [[ $(modinfo -F vermagic "$bad") != "$(modinfo -F vermagic "$ko")" ]]
    if python3 "$here/m3_verify.py" module "$sdk/.config" "$release" probe "$bad" > rejected.log 2>&1; then exit 1; fi
    grep -F 'FAIL full vermagic mismatch' rejected.log
    echo "negative_vermagic=$(modinfo -F vermagic "$bad")" | tee -a sdk-check.txt
    dt="$bundle/boot/bcm2711-rpi-4-b.dtb"
    bash boot-smoke.sh "$bundle/boot/Image" "$dt" "$release" virt "$ko" "$bad"
    ov="$bundle/offline-only"
    if [[ -d "$ov" ]]; then
        fdtoverlay -i "$dt" -o combined.dtb "$ov/project-buttons.dtbo" "$ov/project-lcd.dtbo"
        bash boot-smoke.sh "$bundle/boot/Image" combined.dtb "$release" raspi4b "$ko" "$bad" check-dt
    else
        bash boot-smoke.sh "$bundle/boot/Image" "$dt" "$release" raspi4b "$ko" "$bad"
    fi
fi
