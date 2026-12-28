#!/usr/bin/env bash
# ELT M3 • Run on the x86_64 host, never on the Pi.
set -euo pipefail
export LC_ALL=C ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu-
export KBUILD_BUILD_USER=elt KBUILD_BUILD_HOST=m3 KBUILD_BUILD_VERSION=1
export KBUILD_BUILD_TIMESTAMP='2026-11-27 00:00:00 UTC'
unset MODLIB INSTALL_PATH INSTALL_MOD_PATH KCONFIG_CONFIG KBUILD_OUTPUT KBUILD_EXTMOD LOCALVERSION
fail(){ echo "M3: $*" >&2; exit 1; }
kernel=$(cd "$(dirname "$0")/.." && pwd -P)
root="$HOME/ELT"
commit=5eafcb4f0fe5b158f2c91895d337cbe93bc55cdb
src="$root/linux-source/$commit"
e="$root/evidence"
mode=${1:-help}
flavour=module
[[ $mode != builtin ]] || flavour=builtin
id=${M3_ID:-v1}
if [[ $mode == trial ]]; then
    id="trial${M3_ID:-vm1}"
elif [[ $id == trial* ]]; then
    fail 'trial* identifiers are reserved for offline builds.'
fi
[[ $id =~ ^[a-z0-9]{1,12}$ ]] || fail 'M3_ID must be 1-12 lowercase alphanumerics'
tag="-v8-elt-m3-$id"
if [[ $flavour == builtin ]]; then tag+="-builtin"; fi
release="6.18.65$tag"
out="$root/kernel-build/$release"
[[ $mode != review ]] || out="$root/kernel-build/review-$release"
dt=bcm2711-rpi-4-b.dtb
cc=aarch64-linux-gnu-gcc-14
jobs=${JOBS:-$(nproc)}
[[ $jobs =~ ^[1-9][0-9]*$ ]] || fail 'Invalid JOBS'
km(){ make -C "$src" O="$out" ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- CC="$cc" -j"$jobs" "$@"; }
config(){
    local fragment="${1:-$kernel/configs/pi4.fragment}" entry key
    mkdir -p "$out" "$e"
    km bcm2711_defconfig
    cp "$out/.config" "$out/pi4.base"
    while IFS= read -r entry; do
        case "$entry" in
            CONFIG_*=y) key=${entry#CONFIG_}; "$src/scripts/config" --file "$out/.config" -e "${key%=y}" ;;
            '# CONFIG_'*) key=${entry#*CONFIG_}; "$src/scripts/config" --file "$out/.config" -d "${key%% *}" ;;
            *) fail "Bad fragment: $entry" ;;
        esac
    done < "$fragment"
    "$src/scripts/config" --file "$out/.config" --set-str LOCALVERSION "$tag"
    if [[ $flavour == builtin ]]; then
        "$src/scripts/config" --file "$out/.config" -e ELT_BUTTONS -e ELT_ST7789
    fi
    km olddefconfig
    if grep -q "^CONFIG_MODULE_SIG_FORCE=y" "$out/.config"; then fail "Review signing policy before module tests"; fi
    while IFS= read -r entry; do
        if [[ $entry == CONFIG_* ]]; then
            grep -Fxq "$entry" "$out/.config" || fail "Kconfig dropped $entry"
        else
            key=${entry#\# }
            if grep -q "^${key%% *}=" "$out/.config"; then fail "$entry"; fi
        fi
    done < "$fragment"
    if [[ $flavour == builtin ]]; then
        for sym in ELT_BUTTONS ELT_ST7789; do grep -Fxq "CONFIG_$sym=y" "$out/.config" || fail "$sym"; done
    fi
    km include/config/kernel.release
    [[ $(km -s --no-print-directory kernelrelease) == "$release" ]] || fail 'Check LOCALVERSION and kernel release'
    python3 "$src/scripts/diffconfig" "$out/pi4.base" "$out/.config" > "$out/from-defconfig.txt"
    python3 "$src/scripts/diffconfig" "$e/stock-package.config" "$out/.config" > "$out/from-stock.txt"
    cat "$out/from-defconfig.txt"
    echo "PASS Kconfig $release"
}
case "$mode" in
review)
    [[ -s "$e/stock-pi4.dtb" ]] || fail 'Run kernel/build/start.sh first'
    config
    km "broadcom/$dt"
    cp "$out/.config" "$e/review.config"
    for file in from-stock.txt from-defconfig.txt; do cp "$out/$file" "$e/review-$file"; done
    bash "$kernel/tests/overlay.sh" "$e/stock-pi4.dtb" "$e/dt-stock"
    bash "$kernel/tests/overlay.sh" "$out/arch/arm64/boot/dts/broadcom/$dt" "$e/dt-source"
    exit ;;
help) echo 'm3.sh review | trial | build | drivers REPO | pack | builtin REPO'; exit ;;
esac
case "$mode" in trial|build|drivers|pack|builtin) ;; *) fail 'Unknown action. See help.';; esac
[[ $mode == trial || ${G1:-} == approved ]] || fail 'G1 is pending. Use review or offline trial.'
[[ $mode == trial || $mode == build || ${G2:-} == approved ]] || fail 'G2 confirmation needed for peripherals.'
if [[ $mode == builtin ]]; then
    [[ ${G3:-} == passed ]] || fail 'G3 requires baseline boot and rollback on Pi.'
    [[ ${G4:-} == passed && ${MODULE_TESTS:-} == passed ]] || fail 'G4 requires both external module tests on Pi.'
    [[ ${G5:-} == passed ]] || fail 'G5 requires the manual Pi demo before T18.'
fi
[[ $root != *[[:space:]]* && $root != *:* ]] || fail 'Use a path without spaces or colons'
mkdir -p "$root"/{kernel-build,artifacts,evidence}
exec 8>"$root/kernel-build/.lock"
flock -n 8 || fail 'A build is running'
[[ -s "$e/stock-package.config" ]] || fail 'Run kernel/build/start.sh'
if [[ $mode == drivers || $mode == builtin ]]; then
    repo=$(realpath "${2:?Supply path to team repo}")
    for dev in buttons st7789; do
        d="$repo/drivers/$dev"
        [[ -d "$d" && -n $(find "$d" -type f -name '*.c' -print -quit) ]] || fail "Missing C code in $d"
        [[ -f $d/Kbuild || -f $d/Makefile ]] || fail "Missing Kbuild or Makefile in $d"
    done
fi
if [[ $mode != trial ]]; then
    [[ $("$cc" --version | sed -n '1p') == *14.2.0-4ubuntu2~24.04.2* && $(aarch64-linux-gnu-ld --version | sed -n '1p') == *" 2.42"* ]] ||
        fail 'Toolchain differs from G1. Check GCC 14.2.0-4ubuntu2~24.04.2 / GNU ld 2.42.'
fi
if [[ $mode == builtin ]]; then
    src="$root/linux-source/$commit-$release"
    if [[ ! -f "$repo/drivers/buttons/Kbuild.builtin" || ! -f "$repo/drivers/st7789/Kbuild.builtin" ]]; then
        fail 'Check Kbuild.builtin for both real drivers first.'
    fi
    if [[ ! -d "$src" ]]; then
        archive="$root/downloads/linux-$commit.tar.gz"
        printf '70d4954deed19d7591de8664d69d69aebd6bc8db6234e2769877e53808b183a9  %s\n' "$archive" | sha256sum -c -
        temp=$(mktemp -d "$root/linux-source/.new.XXXXXXXX")
        trap 'rm -rf -- "$temp"' EXIT
        tar -xzf "$archive" -C "$temp" --strip-components=1 --no-same-owner
        touch "$temp/.elt-disposable"
        bash "$kernel/build/integrate.sh" "$temp" "$repo"
        mv -T "$temp" "$src"
        trap - EXIT
    else
        fail 'Built-in source already exists. Use a new M3_ID for a new driver snapshot.'
    fi
fi
image="$out/arch/arm64/boot/Image"
board="$out/arch/arm64/boot/dts/broadcom/$dt"
check_context(){
    local f
    for f in Module.symvers .config include/generated/{autoconf.h,utsrelease.h} include/config/kernel.release System.map modules.order modules.builtin; do
        [[ -s "$out/$f" ]] || fail "Missing $f. Need a full kernel build."
    done
    [[ $(cat "$out/include/config/kernel.release") == "$release" ]] || fail 'Wrong release'
    grep -Fq "\"$release\"" "$out/include/generated/utsrelease.h"
    [[ $(od -An -tx1 -j56 -N4 "$image" | tr -d ' \n') == 41524d64 ]] || fail 'Bad ARM64 Image'
    [[ $(fdtget "$board" / compatible) == *raspberrypi,4-model-b* ]] || fail 'Wrong board'
    [[ $("$cc" -dumpmachine) == aarch64-linux-gnu ]] || fail 'Wrong compiler'
    grep -Fq "CONFIG_CC_VERSION_TEXT=\"$("$cc" --version | head -1)\"" "$out/.config" || fail 'Wrong compiler version'
}
# Store the exact fragment used at configuration time. Never re-label an old build.
fragment="$kernel/configs/pi4.fragment"
check_inputs(){
    [[ -s "$out/pi4.fragment" ]] && cmp -s "$fragment" "$out/pi4.fragment" ||
        fail 'Fragment changed or old cache without input stamp. Choose a new M3_ID.'
    python3 "$kernel/tests/m3_verify.py" fragment "$out/pi4.fragment" "$out/.config"
}
if [[ $mode == trial || $mode == build || $mode == builtin ]]; then
    if [[ -f "$out/.complete" ]]; then
        echo "Using existing full build. Use a new M3_ID for changes."
    else
        mkdir -p "$out"
        cp "$fragment" "$out/pi4.fragment"
        config "$out/pi4.fragment"
        check_inputs
        target_dt=dtbs
        if [[ $mode == trial ]]; then target_dt="broadcom/$dt"; fi
        km Image modules "$target_dt" 2>&1 | tee "$out/build.log"
        check_context
        if [[ $mode == builtin ]]; then
            for dev in buttons st7789; do grep -F "kernel/drivers/elt/$dev/" "$out/modules.builtin" || fail "Missing built-in $dev"; done
        fi
        (cd "$out"; sha256sum pi4.fragment .config Module.symvers System.map include/generated/{autoconf.h,utsrelease.h} \
            arch/arm64/boot/Image "arch/arm64/boot/dts/broadcom/$dt" modules.{order,builtin} > .complete)
    fi
fi
check_inputs
check_context
grep -Eq '^[0-9a-f]{64}  pi4[.]fragment$' "$out/.complete" || fail 'Missing fragment stamp'
(cd "$out"; sha256sum -c .complete)
bundle=$(mktemp -d "$root/artifacts/.staging.XXXXXXXX")
trap 'rm -rf -- "$bundle"' EXIT
mkdir -p "$bundle/meta"
cp "$out"/{.config,from-*.txt,.complete} "$bundle/meta/"
cp "$out/pi4.fragment" "$bundle/meta/"
cp "$out"/{Module.symvers,include/generated/utsrelease.h,include/generated/autoconf.h} "$bundle/meta/"
echo "https://codeload.github.com/raspberrypi/linux/tar.gz/$commit" > "$bundle/meta/upstream.txt"
cp "$src/COPYING" "$bundle/meta/"
cp -r "$src/LICENSES" "$bundle/meta/"
if [[ $mode == builtin ]]; then
   (cd "$src"; find drivers/elt -type f -print0 | sort -z | xargs -0 sha256sum) > "$bundle/meta/driver-sources.sha256"
fi
{
    echo "kernelrelease=$release"
    echo "mode=$mode"
    echo "drivers=${M3_DRIVER_SET:-unspecified}"
    echo 'source_selection=commit snapshot (no moving branch)'
    echo 'defconfig=bcm2711_defconfig'
    echo "localversion=$tag"
    echo 'target=Raspberry Pi 4 Model B'
    echo 'source_tar_sha256=70d4954deed19d7591de8664d69d69aebd6bc8db6234e2769877e53808b183a9'
    echo "fragment_sha256=$(sha256sum "$out/pi4.fragment" | cut -d ' ' -f1)"
    echo "config_sha256=$(sha256sum "$out/.config" | cut -d ' ' -f1)"
    echo "module_symvers_sha256=$(sha256sum "$out/Module.symvers" | cut -d ' ' -f1)"
    grep -E '^(# )?CONFIG_(MODULE_SIG|MODVERSIONS)(=| )' "$out/.config"
    echo "KBUILD_BUILD_USER=$KBUILD_BUILD_USER"
    echo "KBUILD_BUILD_HOST=$KBUILD_BUILD_HOST"
    echo "KBUILD_BUILD_VERSION=$KBUILD_BUILD_VERSION"
    if [[ $mode == trial ]]; then echo "G1/G2 NOT APPROVED - LAB ONLY"; fi
    echo "source=$commit"
    echo "timestamp=$KBUILD_BUILD_TIMESTAMP"
    echo "arch=$ARCH"
    "$cc" --version | sed -n '1p'
    aarch64-linux-gnu-ld --version | sed -n '1p'
    make --version | sed -n '1p'
    dtc --version
    echo 'Hardware acceptance pending'
} > "$bundle/meta/manifest.txt"
if [[ $mode == drivers ]]; then
    mkdir "$bundle/ko"
    for dev in buttons st7789; do
        mod="$bundle/build/$dev"
        mkdir -p "$mod"
        python3 "$kernel/build/copy-driver.py" "$repo/drivers/$dev" "$mod"
        (cd "$mod"; find . -type f -print0 | sort -z | xargs -0 sha256sum) > "$bundle/meta/$dev-sources.sha256"
        km M="$mod" modules
        mapfile -t kos < <(find "$mod" -type f -name '*.ko')
        [[ ${#kos[@]} == 1 ]] || fail "Expected one module for $dev"
        ko=${kos[0]}
        aarch64-linux-gnu-readelf -h "$ko" | grep -E 'Machine:.*AArch64'
        python3 "$kernel/tests/m3_verify.py" module "$out/.config" "$release" "$dev" "$ko"
        python3 "$kernel/tests/crc.py" "$out/Module.symvers" "$ko"
        modinfo "$ko" > "$bundle/meta/$dev.txt"
        [[ ! -e "$bundle/ko/$(basename "$ko")" ]] || fail "Duplicate module name"
        cp "$ko" "$bundle/ko/"
    done
    [[ $(find "$bundle/ko" -name '*.ko' | wc -l) == 2 ]] || fail 'Duplicate .ko name'
    rm -rf -- "$bundle/build"
else
    mkdir -p "$bundle/boot"
    cp "$image" "$board" "$bundle/boot/"
    km modules_install MODLIB="$bundle/lib/modules/$release" INSTALL_MOD_PATH="$bundle" INSTALL_MOD_STRIP=1 DEPMOD=true > "$out/install.log"
    modules="$bundle/lib/modules/$release"
    [[ $(wc -l < "$modules/modules.order") -eq $(find "$modules/kernel" -type f -name '*.ko*' | wc -l) ]] || fail 'Module count mismatch'
    if [[ -L "$modules/build" ]]; then unlink "$modules/build"; fi
    depmod -b "$bundle" -F "$out/System.map" "$release"
    [[ -s "$modules/modules.dep" ]] || fail 'depmod failed'
    if [[ $mode == build || $mode == trial ]]; then
        # Keep the x86_64 host helpers for the team's x86_64 cross-build machines.
        sdk="$bundle/sdk-x86_64"
        (cd "$out"; srctree="$src" SRCARCH=arm64 CC=gcc HOSTCC=gcc sh "$src/scripts/package/install-extmod-build" "$sdk")
        rm -f -- "$sdk/scripts/mod/devicetable-offsets.s"
        cp "$out/.config" "$sdk/"
        cmp "$sdk/Module.symvers" "$out/Module.symvers"
        [[ -x "$sdk/scripts/mod/modpost" && -x "$sdk/scripts/basic/fixdep" ]] || fail 'Incomplete SDK'
    else
        bash "$kernel/tests/overlay.sh" "$board" "$out/dt-check"
        mkdir "$bundle/boot/overlays"
        cp "$out"/dt-check/project-*.dtbo "$bundle/boot/overlays/"
        cp "$out/dt-check/checks.txt" "$bundle/meta/"
    fi
fi
if [[ $mode == trial ]]; then
    bash "$kernel/tests/overlay.sh" "$board" "$out/dt-check"
    mkdir "$bundle/offline-only"
    cp "$out"/dt-check/{project-*.dtbo,checks.txt} "$bundle/offline-only/"
fi
if [[ -f "$out/modules.builtin" ]]; then cp "$out/modules.builtin" "$bundle/meta/"; fi
if [[ -d "$bundle/sdk-x86_64" ]]; then cp "$out/usr/gen_init_cpio" "$bundle/meta/"; fi
cp "$kernel/tests/"{check-pi.sh,check-ko.sh,measure.py,m3_verify.py,crc.py,dtbo.py,verify-bundle.py} "$bundle/meta/"
(cd "$bundle"
    find . -type f -print0 | sort -z > "$out/package-files"
    xargs -0 sha256sum < "$out/package-files" > SHA256SUMS
    sha256sum --quiet -c SHA256SUMS
)
if [[ $mode != drivers ]]; then python3 "$kernel/tests/verify-bundle.py" "$bundle"; fi
dest="$root/artifacts/$release-$mode-$(date -u +%Y%m%dT%H%M%SZ)"
mv -T "$bundle" "$dest"
trap - EXIT
printf '%s\n' "$dest" > "$root/artifacts/.last-$release-$mode.tmp"
mv -T "$root/artifacts/.last-$release-$mode.tmp" "$root/artifacts/.last-$release-$mode"
echo "Verified staging only: $dest"
