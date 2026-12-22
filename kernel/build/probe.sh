#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C
root="$HOME/ELT"
mkdir -p "$root/evidence"
work=$(mktemp -d "$root/.probe.XXXXXXXX")
trap 'rm -rf -- "$work"' EXIT
cc=aarch64-linux-gnu-gcc-14
for bin in "$cc" aarch64-linux-gnu-ld aarch64-linux-gnu-readelf git make dtc; do
    command -v "$bin" >/dev/null || { echo "Thiếu $bin" >&2; exit 1; }
done
[[ $("$cc" -dumpmachine) == aarch64-linux-gnu ]] || { echo 'Sai kiến trúc compiler' >&2; exit 1; }
cat > "$work/test.c" <<'C'
#include <stdio.h>
#if !defined(__aarch64__)
#error Expected ARM64
#endif
int main(void) { puts("ELT M3 ARM64"); return 0; }
C
flags=()
if [[ -n ${M3_TEST_SYSROOT:-} ]]; then flags+=("--sysroot=$M3_TEST_SYSROOT"); fi
"$cc" "${flags[@]}" -std=c17 -Wall -Wextra -Werror "$work/test.c" -o "$work/test-arm64"
aarch64-linux-gnu-readelf -h "$work/test-arm64" > "$work/elf"
grep -Eq 'Machine:.*AArch64' "$work/elf"
grep -Eq 'Class:.*ELF64' "$work/elf"
printf '/dts-v1/;\n/ { compatible = "elt,tool-test"; };\n' > "$work/test.dts"
dtc -I dts -O dtb -o "$work/test.dtb" "$work/test.dts"
[[ $(fdtget "$work/test.dtb" / compatible) == elt,tool-test ]]
{
    echo 'T04a | HOST AND CROSS-COMPILER'
    date -u +%FT%TZ
    grep '^PRETTY_NAME=' /etc/os-release
    printf 'Host: '; uname -m
    printf 'vCPU: '; nproc
    printf 'Disk free at HOME: '; df -h --output=avail "$HOME" | tail -1
    git --version
    make --version | sed -n '1p'
    "$cc" --version | sed -n '1p'
    "$cc" -dumpmachine
    printf 'Compiler sysroot candidate: '; "$cc" "${flags[@]}" -print-sysroot
    aarch64-linux-gnu-ld --version | sed -n '1p'
    dtc --version
    grep -E 'Class:|Machine:' "$work/elf"
    echo 'PASS: C17 ARM64 ELF + DTC round-trip'
    echo 'NOT RUN: Pi execution, full kernel build, boot and drivers'
} | tee "$work/host.txt"
mv "$work/host.txt" "$root/evidence/host.txt"
