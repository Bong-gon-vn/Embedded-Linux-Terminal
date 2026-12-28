#!/usr/bin/env bash
# T04a. Fetch the exact upstream snapshot and compare it with the stock package.
set -euo pipefail
export LC_ALL=C
root="$HOME/ELT"
cache="$root/downloads"
commit=5eafcb4f0fe5b158f2c91895d337cbe93bc55cdb
release=6.18.65+rpt-rpi-v8
base=https://archive.raspberrypi.com/debian/pool/main/l/linux
pkg=linux-image-${release}_6.18.65-1+rpt1_arm64.deb
meta=linux_6.18.65-1+rpt1.debian.tar.xz
archive="linux-$commit.tar.gz"
src="$root/linux-source/$commit"
mkdir -p "$cache" "$root/evidence" "$root/linux-source"
temp=$(mktemp -d "$root/.source.XXXXXXXX")
trap 'rm -rf -- "$temp"' EXIT
verify_file() {
    local hash=$1 path=$2
    printf '%s  %s\n' "$hash" "$path" | sha256sum --check --status
}
obtain() {
    local name=$1 url=$2 hash=$3
    if [[ -f "$cache/$name" ]] && verify_file "$hash" "$cache/$name"; then
        printf 'Cache OK: %s\n' "$name"
        return
    fi
    printf 'Downloading %s\n' "$name"
    curl --proto '=https' --proto-redir '=https' -fSL --retry 3 --connect-timeout 25 "$url" -o "$temp/$name"
    if ! verify_file "$hash" "$temp/$name"; then
        echo "SHA256 mismatch: $name. Stop and review the download." >&2
        exit 1
    fi
    mv -fT -- "$temp/$name" "$cache/$name"
}
obtain "$meta" "$base/$meta" e5776ffcdb69332c264053888fc0931432ee623c8858bda76977630d7feb94c6
tar -xJOf "$cache/$meta" debian/changelog > "$temp/changelog"
sed -n '1,/^ -- /p' "$temp/changelog" > "$temp/entry"
grep -Fq 'linux (1:6.18.65-1+rpt1)' "$temp/entry"
grep -Fq "Linux commit: $commit" "$temp/entry"
obtain "$pkg" "$base/$pkg" 96ff98d3b92e72c3a856e3e26564ef2eebd3442850bab68d8308a60a60cec997
dpkg-deb --fsys-tarfile "$cache/$pkg" | tar -xf - -C "$temp" "./boot/config-$release" "./boot/vmlinuz-$release"
verify_file 893b8a6de21c16d7e1031df0083a62b35804f5b9e7a0c44d60a5a8898fb1fecd "$temp/boot/vmlinuz-$release" || { echo 'Stock vmlinuz mismatch' >&2; exit 1; }
verify_file 373989a7d12af0f39830985437540969f5ec35cf46a02cc66885c12aaeaec15f "$temp/boot/config-$release" || { echo 'Stock config mismatch' >&2; exit 1; }
cp "$temp/boot/config-$release" "$root/evidence/stock-package.config"
obtain "$archive" "https://codeload.github.com/raspberrypi/linux/tar.gz/$commit" 70d4954deed19d7591de8664d69d69aebd6bc8db6234e2769877e53808b183a9
# Check the Git commit recorded in the PAX archive header.
python3 - "$cache/$archive" "$commit" <<'PY'
import sys, tarfile
with tarfile.open(sys.argv[1], 'r:gz') as stream:
    member = stream.next()
    if not member or member.name != 'linux-' + sys.argv[2] or stream.pax_headers.get('comment') != sys.argv[2]:
        sys.exit('Archive commit mismatch')
PY
if [[ ! -e "$src" ]]; then
    echo 'Extracting Raspberry Pi kernel source...'
    mkdir "$temp/unpacked"
    tar -xzf "$cache/$archive" --no-same-owner --strip-components=1 -C "$temp/unpacked"
    mv -T -- "$temp/unpacked" "$src"
else
    echo 'Keeping the existing snapshot. Only the Makefile and Pi defconfig are rechecked in that directory.'
fi
verify_file f175876b3928b8b219627d3fab0bdcb48e9df9734e37a06d39cf3160d0dc7ab7 "$src/Makefile" || { echo 'Unexpected source Makefile' >&2; exit 1; }
verify_file d18f24d99c4609b7a83d1cf4263b278b0ce78d829e8d03cfdebf1093a2486751 "$src/arch/arm64/configs/bcm2711_defconfig" || { echo 'Unexpected Pi defconfig' >&2; exit 1; }
[[ -f "$src/arch/arm/boot/dts/broadcom/bcm2711-rpi-4-b.dts" || -f "$src/arch/arm64/boot/dts/broadcom/bcm2711-rpi-4-b.dts" ]] || { echo 'Pi 4 DTS missing' >&2; exit 1; }
{
    echo 'T04a | Raspberry Pi 4B | ARM64'
    echo "Source package: linux 1:6.18.65-1+rpt1"
    echo "Stock release: $release"
    echo "Linux commit from debian/changelog: $commit"
    echo "Source: https://github.com/raspberrypi/linux/commit/$commit"
    echo "Snapshot location: ~/ELT/linux-source/$commit"
    echo 'Base config: bcm2711_defconfig'
    sed -n '2,4p' "$src/Makefile"
    (cd "$cache"; sha256sum "$meta" "$pkg" "$archive")
    (cd "$temp/boot"; sha256sum "config-$release" "vmlinuz-$release")
    echo 'PASS: source archive, release metadata, Pi defconfig and reference vmlinuz'
    echo 'Scope: stock package config, not a direct read of the running Pi.'
    echo 'Stock check only. No full custom build, deployment, boot or driver test.'
} | tee "$temp/source.txt"
mv "$temp/source.txt" "$root/evidence/source.txt"
