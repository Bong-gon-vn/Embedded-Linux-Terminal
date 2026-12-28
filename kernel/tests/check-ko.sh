#!/usr/bin/env bash
# Check before loading. No insmod, no sudo, no changes on the Pi.
set -euo pipefail
export LC_ALL=C
[[ $# == 3 ]] || { echo 'Usage: bash check-ko.sh RELEASE BUTTONS.ko LCD.ko'; exit 2; }
rel=$1
shift
[[ $(uname -m) == aarch64 && $(uname -r) == "$rel" ]] || { echo 'FAIL expected live Pi kernel'; exit 1; }
here=$(cd "$(dirname "$0")" && pwd)
config=${M3_CONFIG:-"$here/.config"}
[[ -s $config ]] || { echo 'Missing .config from the approved kernel bundle'; exit 1; }
grep -Fxq "CONFIG_LOCALVERSION=\"${rel#6.18.65}\"" "$config" || { echo 'Wrong release config'; exit 1; }
for dev in buttons st7789; do
    ko=$(realpath "$1"); shift
    readelf -h "$ko" | grep -E 'Machine:.*AArch64'
    python3 "$here/m3_verify.py" module "$config" "$rel" "$dev" "$ko"
    python3 "$here/crc.py" "$here/Module.symvers" "$ko"
    sha256sum "$ko"
done
echo 'PASS metadata. Kernel loader and hardware still untested.'
