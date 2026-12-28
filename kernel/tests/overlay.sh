#!/usr/bin/env bash
set -euo pipefail
[[ $# == 2 ]] || exit 2
base=$(realpath "$1")
here=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$2"
cd "$2"
cp "$base" base.dtb
for dev in buttons lcd; do
    dtc -@ -I dts -O dtb -o "project-$dev.dtbo" "$here/../overlays/project-$dev-overlay.dts"
done
b=project-buttons.dtbo
l=project-lcd.dtbo
merge(){ local name=$1; shift; fdtoverlay -i base.dtb -o "$name.dtb" "$@"; python3 "$here/check-dt.py" "$name.dtb" "$name"; }
{
    sha256sum base.dtb "$b" "$l"
    python3 "$here/dtbo.py" base.dtb "$b" "$l"
    merge buttons "$b"
    merge lcd "$l"
    merge both "$b" "$l"
    merge reverse "$l" "$b"
    # Prove the check rejects a real conflict with SELECT (BCM24).
    cp both.dtb bad.dtb
    spi=$(fdtget bad.dtb /__symbols__ spi0)
    gpio=$(fdtget bad.dtb /__symbols__ gpio)
    fdtput -t u bad.dtb "$spi/lcd@0" reset-gpios "$(fdtget -tu bad.dtb "$gpio" phandle)" 24 1
    if python3 "$here/check-dt.py" bad.dtb both > rejected.txt 2>&1; then echo 'Conflict test failed'; exit 1; fi
    grep -Fq 'GPIO collision' rejected.txt
    echo 'PASS negative test: RESET=24 rejected. Offline only.'
    rm -f bad.dtb
} | tee checks.txt
