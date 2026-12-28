#!/usr/bin/env bash
# Use only on a dedicated fresh source extraction.
set -euo pipefail
[[ $# == 2 ]] || exit 2
src=$(realpath "$1")
repo=$(realpath "$2")
dst="$src/drivers/elt"
[[ -e "$src/.elt-disposable" && ! -e "$dst" ]] || exit 2
mkdir "$dst"
for dev in buttons st7789; do
    sym=ELT_${dev^^}
    from="$repo/drivers/$dev"
    [[ -f "$from/Kbuild.builtin" ]] || { echo "Need $from/Kbuild.builtin (see kernel/M3.md)" >&2; exit 1; }
    grep -Eq '^[[:space:]]*obj-y[[:space:]]*\+=' "$from/Kbuild.builtin"
    python3 "$(dirname "$0")/copy-driver.py" "$from" "$dst/$dev"
    cp "$from/Kbuild.builtin" "$dst/$dev/Kbuild"
    # shellcheck disable=SC2016
    printf 'obj-$(CONFIG_%s) += %s/\n' "$sym" "$dev" >> "$dst/Makefile"
    printf 'config %s\n\tbool "ELT %s"\n\tdepends on OF && GPIOLIB && SPI=y\n\n' "$sym" "$dev" >> "$dst/Kconfig"
done
printf '\nsource "drivers/elt/Kconfig"\n' >> "$src/drivers/Kconfig"
printf '\nobj-y += elt/\n' >> "$src/drivers/Makefile"
