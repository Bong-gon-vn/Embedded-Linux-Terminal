#!/usr/bin/env bash
# On an x86_64 host with an extracted ELT bundle. Never installs or loads a .ko.
set -euo pipefail
export LC_ALL=C
[[ $# == 3 ]] || { echo 'Usage: bash driver.sh BUNDLE REPO/drivers/{buttons|st7789} NEW_DIR'; exit 2; }
bundle=$(realpath -e "$1")
src=$(realpath -e "$2")
sdk="$bundle/sdk-x86_64"
name=$(basename "$src")
[[ $name == buttons || $name == st7789 ]] || { echo 'Expected buttons or st7789'; exit 2; }
[[ -f $src/Makefile || -f $src/Kbuild ]] || { echo "Missing Makefile or Kbuild in $src"; exit 1; }
[[ -n $(find "$src" -type f -name '*.c' -print -quit) ]] || { echo "Missing .c in $src"; exit 1; }
[[ $(uname -m) == x86_64 ]] || { echo 'Use the x86_64 build VM'; exit 2; }
python3 "$(dirname "$0")/../tests/verify-bundle.py" "$bundle"
rel=$(cat "$sdk/include/config/kernel.release")
if [[ $rel != *-trial* ]]; then
    [[ ${G1:-} == approved && ${G2:-} == approved ]] || {
        echo 'Need G1 and G2 for project drivers'; exit 1; }
fi
out=$(realpath -m "$3")
[[ $out != "$src" && $out != "$src/"* && $out != "$bundle/"* && $sdk != *[[:space:]]* && $out != *[[:space:]]* ]] || { echo 'Use a new external path without spaces'; exit 2; }
mkdir "$out"
mkdir "$out/work"
rsync -a --safe-links --exclude='.git*' --exclude='*.o' --exclude='*.ko*' --exclude='*.mod*' \
  --exclude='*.cmd' --exclude=Module.symvers --exclude=modules.order "$src/" "$out/work/"
make -C "$sdk" ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- CC=aarch64-linux-gnu-gcc-14 \
    M="$out/work" modules 2>&1 | tee "$out/build.log"
mapfile -t kos < <(find "$out/work" -type f -name '*.ko')
[[ ${#kos[@]} == 1 ]] || { echo "Expected one .ko for $name"; exit 1; }
ko=${kos[0]}
aarch64-linux-gnu-readelf -h "$ko" | grep -E 'Machine:.*AArch64'
python3 "$(dirname "$0")/../tests/m3_verify.py" module "$sdk/.config" "$rel" "$name" "$ko"
python3 "$(dirname "$0")/../tests/crc.py" "$sdk/Module.symvers" "$ko"
cp "$ko" "$out/"
cd "$out"
modinfo "./$(basename "$ko")" > module.txt
sha256sum ./*.ko > SHA256SUMS
echo "PASS compiled $name for $rel. Hardware test pending."
if [[ $rel == *-trial* ]]; then echo 'TRIAL ONLY. Do not load on stock or production.'; fi
