#!/usr/bin/env bash
# T04a. Inspect packages as data only. Never install ARM64 packages on the PC.
set -euo pipefail
export LC_ALL=C
root="$HOME/ELT"
cache="$root/downloads"
release=6.18.65+rpt-rpi-v8
image="linux-image-${release}_6.18.65-1+rpt1_arm64.deb"
hdr="linux-headers-${release}_6.18.65-1+rpt1_arm64.deb"
mkdir -p "$cache" "$root/evidence"
tmp=$(mktemp -d "$root/.stock.XXXXXXXX")
trap 'rm -rf -- "$tmp"' EXIT
cd "$cache"
check() { printf '%s  %s\n' "$1" "$2" | sha256sum -c -; }
check 96ff98d3b92e72c3a856e3e26564ef2eebd3442850bab68d8308a60a60cec997 "$image"
if [[ ! -f "$hdr" ]]; then
    curl -fsSL --proto '=https' --proto-redir '=https' --retry 3 "https://archive.raspberrypi.com/debian/pool/main/l/linux/$hdr" -o "$tmp/$hdr"
    check 827a367751eb306e467575f583b41fc8f6726c5a1f5814b3c5447dffb9f90985 "$tmp/$hdr"
    mv "$tmp/$hdr" "$hdr"
fi
check 827a367751eb306e467575f583b41fc8f6726c5a1f5814b3c5447dffb9f90985 "$hdr"
dpkg-deb -x "$hdr" "$tmp"
dpkg-deb -x "$image" "$tmp"
cd "$tmp"
h="usr/src/linux-headers-$release"
dt="usr/lib/modules/$release/dtb/broadcom/bcm2711-rpi-4-b.dtb"
ko="usr/lib/modules/$release/kernel/drivers/spi/spi-bcm2835.ko.xz"
check 9b572c00662cd3acab6a2b1ae5187bfb30faa78c3d3f0ded17e6910a5541d8fb "$dt"
check 0cf41361ab4e9ea0a7c62f77145389540bab42c5f64ebaba7f2500d572139277 "$h/Module.symvers"
grep -Fq "\"$release\"" "$h/include/generated/utsrelease.h"
[[ "$(modinfo -F vermagic "$ko")" == "$release SMP preempt mod_unload modversions aarch64" ]]
[[ "$(fdtget "$dt" / compatible)" == *raspberrypi,4-model-b* ]]
cp "$dt" "$root/evidence/stock-pi4.dtb"
{
  echo "T04a (stock package only) | $release"
  sha256sum "$h"/{.config,Module.symvers,include/generated/autoconf.h,include/generated/utsrelease.h} "boot/config-$release" "$dt" "$ko"
  modinfo -F vermagic "$ko"
  echo "Diff: image config to headers config"
  diff -u "boot/config-$release" "$h/.config" || test "$?" -eq 1
  echo 'PASS: stock DTB, headers and reference SPI vermagic. No module loaded.'
} | tee "$root/evidence/stock-audit.txt"
