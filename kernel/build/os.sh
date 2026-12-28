#!/usr/bin/env bash
# Read only the official compressed distribution, never a live disk.
set -euo pipefail
export LC_ALL=C
root="$HOME/ELT"
mkdir -p "$root"/{downloads,evidence,sysroots}
name=2026-12-16-raspios-trixie-arm64-lite
url="https://downloads.raspberrypi.com/raspios_lite_arm64/images/raspios_lite_arm64-2026-12-16/$name"
hash=2e140981dbf6fd89b1eaae434229b35cd263a25347a95d7bd87021fcf7da970f
image=${1:-"$root/downloads/$name.img.xz"}
tmp=$(mktemp -d "$root/.os.XXXXXXXX")
trap 'rm -rf -- "$tmp"' EXIT
if [[ $# == 0 && ! -e $image ]]; then
    curl -fSL --retry 3 --proto '=https' --proto-redir '=https' "$url.img.xz" -o "$tmp/download"
    printf '%s  %s\n' "$hash" "$tmp/download" | sha256sum -c --status
    mv "$tmp/download" "$image"
fi
[[ -f $image ]] || { echo 'Need a regular file .img.xz' >&2; exit 1; }
printf '%s  %s\n' "$hash" "$image" | sha256sum -c -
echo "$hash  $name.img.xz" > "$root/evidence/os.sha256"
if [[ $# -gt 0 ]]; then echo 'Supplied .img.xz matches the reference'; exit; fi
sys="$root/sysroots/$name"
if [[ ! -s $sys/usr/include/aarch64-linux-gnu/asm/errno.h ]]; then
    cd "$tmp"
    python3 - "$image" <<'PY'
import subprocess,sys,struct,shutil
with subprocess.Popen(["xz","-T4","-dc","--",sys.argv[1]],stdout=subprocess.PIPE) as proc, open("root.ext4","wb") as out:
    f=proc.stdout
    mbr=f.read(512)
    off=446+16
    if mbr[510:]!=b'\x55\xaa' or mbr[off+4]!=0x83:
        sys.exit('Unexpected partition layout')
    start,size=struct.unpack_from('<II',mbr,off+8)
    left=start*512-512
    while left>0:
        buf=f.read(min(left,2**20))
        if not buf: sys.exit('Truncated image')
        left-=len(buf)
    shutil.copyfileobj(f,out,2**20)
    if proc.wait(): sys.exit("xz failed")
    if out.tell()<size*512: sys.exit('Incomplete rootfs')
PY
    mkdir -p tree/usr/lib/linux
    for item in "rdump /usr/include tree/usr" "rdump /usr/lib/linux/uapi tree/usr/lib/linux" "rdump /usr/lib/aarch64-linux-gnu tree/usr/lib"; do
        debugfs -R "$item" root.ext4 2>>debugfs.log
    done
    # Unprivileged extraction keeps the current user's ownership.
    if grep -Ev '^debugfs |while changing ownership' debugfs.log; then exit 1; fi
    debugfs -R 'cat /etc/rpi-issue' root.ext4 > tree/rpi-issue
    grep -q 'ac7da68984dee90bee0e581a3dd2af067ec824bd' tree/rpi-issue
    ln -s usr/lib tree/lib
    ln -s aarch64-linux-gnu/ld-linux-aarch64.so.1 tree/usr/lib/ld-linux-aarch64.so.1
    test -s tree/usr/include/stdio.h
    test -s tree/usr/lib/aarch64-linux-gnu/libc.so.6
    test -s tree/usr/include/aarch64-linux-gnu/asm/errno.h
    if [[ ! -d $sys ]]; then
        mv -T tree "$sys"
    else
        # Complete a T04a cache. Never replace an existing UAPI directory.
        cmp tree/rpi-issue "$sys/rpi-issue"
        [[ ! -e $sys/usr/lib/linux/uapi && ! -L $sys/usr/lib/linux/uapi ]] || { echo "Check partial sysroot $sys"; exit 1; }
        mkdir -p "$sys/usr/lib/linux"
        mv -T -n tree/usr/lib/linux/uapi "$sys/usr/lib/linux/uapi"
        test -s "$sys/usr/include/aarch64-linux-gnu/asm/errno.h"
    fi
fi
(cd "$sys"; sha256sum -c - <<'SUM'
f4d6c089d36883a134314a94d961316a8fb6c45305063f3b6bd387658fc8e6c1  usr/lib/aarch64-linux-gnu/libc.so.6
65ee8d2ac5b7e85ffa1a5a2f0cb8baa38084889ec30e5079ff57ab8b0922b051  usr/lib/aarch64-linux-gnu/Scrt1.o
e5094b40bd7ab3bea3a4e80a4071069882c2e9a4488ff2b1b03174352a0db0b1  usr/include/stdio.h
SUM
)
cd "$tmp"
cc=aarch64-linux-gnu-gcc-14
lib="$sys/usr/lib/aarch64-linux-gnu"
cat > probe.c <<'C'
#include <stdio.h>
#include <errno.h>
#include <stdint.h>
#include <unistd.h>
#if !defined(__aarch64__)
#error ARM64 required
#endif
int main(void){ printf("ELT C17 arm64 %zu\n", sizeof(void *)); return 0; }
C
"$cc" --sysroot="$sys" -std=c17 -Wall -Werror -nostdinc -isystem "$("$cc" -print-file-name=include)" \
    -isystem "$sys/usr/include/aarch64-linux-gnu" -isystem "$sys/usr/include" -nostdlib -pie \
    "$lib/Scrt1.o" "$lib/crti.o" probe.c "$lib/libc.so" -lgcc "$lib/crtn.o" -o probe-arm64
aarch64-linux-gnu-readelf -hld probe-arm64 > elf.txt
grep -q 'Machine:.*AArch64' elf.txt
grep -q 'Shared library: \[libc.so.6\]' elf.txt
{
    echo "$url.img.xz.sha256"
    cat "$root/evidence/os.sha256" "$sys/rpi-issue"
    (cd "$sys"; sha256sum usr/lib/aarch64-linux-gnu/{libc.so.6,Scrt1.o} usr/include/stdio.h)
    grep -E 'Class:|Machine:|interpreter:|Shared library:' elf.txt
    echo 'PASS: official image and C17 link against extracted Pi libc. No execution on Pi.'
} | tee "$root/evidence/sysroot.txt"
cp probe-arm64 "$root/evidence/"
if command -v qemu-aarch64 >/dev/null; then
    {
        qemu-aarch64 --version | sed -n '1p'
        qemu-aarch64 -L "$sys" probe-arm64
    } | tee "$root/evidence/qemu.txt"
fi
