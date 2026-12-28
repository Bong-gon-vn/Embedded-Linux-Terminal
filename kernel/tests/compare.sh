#!/usr/bin/env bash
# K02. Compare two unmodified baseline packages extracted into distinct paths.
set -euo pipefail
[[ $# == 2 ]] || { echo 'Use: bash compare.sh DIR_A DIR_B'; exit 2; }
for dir in "$@"; do
    (cd "$dir"; sha256sum --quiet -c SHA256SUMS)
done
for f in meta/.config meta/manifest.txt sdk-x86_64/Module.symvers sdk-x86_64/include/generated/utsrelease.h \
         sdk-x86_64/include/generated/autoconf.h boot/bcm2711-rpi-4-b.dtb; do
    cmp "$1/$f" "$2/$f" || { echo "DIFF $f"; exit 1; }
done
echo 'PASS compared release, configuration, tools in manifest, symbols, generated headers and DTB'
if ! cmp -s "$1/boot/Image" "$2/boot/Image"; then echo 'Image differs. Investigate timestamps/paths and verify runtime.'; fi
echo 'Still test the same external driver on both hosts and the Pi.'
