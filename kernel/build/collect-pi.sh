#!/usr/bin/env bash
# M3/T04a: read-only Pi observation. No sudo, boot changes or module operations.
set -euo pipefail
[[ $# == 1 ]] || { echo "Usage: $0 NEW_EVIDENCE_DIR" >&2; exit 2; }
out=$1
mkdir -- "$out"
out=$(realpath "$out")
release=$(uname -r)
{
    printf 'UTC: '; date -u +%FT%TZ
    printf 'Machine: '; uname -m
    printf 'Release: %s\n' "$release"
    cat /proc/version
    grep -E '^(ID|VERSION_ID|PRETTY_NAME)=' /etc/os-release || true
    printf '\n--- Kernel packages ---\n'
    if command -v dpkg-query >/dev/null; then
        dpkg-query -W -f='${Package}\t${Version}\t${source:Package}\t${source:Version}\n' 'linux-image-*' 'linux-headers-*' 2>/dev/null || true
    fi
    printf '\n--- Stock config ---\n'
    if [[ -r "/boot/config-$release" ]]; then
        cp "/boot/config-$release" "$out/stock-kernel.config"
    elif [[ -r /proc/config.gz ]]; then
        gzip -dc /proc/config.gz > "$out/stock-kernel.config"
    fi
    if [[ -s "$out/stock-kernel.config" ]]; then
        (cd "$out"; sha256sum stock-kernel.config)
        grep -E '^CONFIG_(ARM64|ARCH_BCM2835|PREEMPT|MODULES|MODULE_UNLOAD|MODVERSIONS|MODULE_SIG|MODULE_SIG_FORCE|OF|OF_OVERLAY|GPIO_CDEV|GPIOLIB|SPI|SPI_BCM2835|EXT4_FS|USB_XHCI_HCD|BLK_DEV_INITRD|DEVTMPFS)=' "$out/stock-kernel.config" || true
    else echo 'MISSING'; fi
    printf '\n--- Stock header context ---\n'
    build="/lib/modules/$release/build"
    if [[ -d "$build" ]]; then
        printf 'Resolved headers: '; readlink -f "$build"
        for item in Makefile Module.symvers include/generated/autoconf.h include/generated/utsrelease.h; do
            if [[ -r "$build/$item" ]]; then
                (cd "$build"; sha256sum "$item")
            else printf '%s: MISSING\n' "$item"; fi
        done
    else echo 'MISSING'; fi
    printf '\n--- Root and boot mount (no device paths) ---\n'
    findmnt -n -o TARGET,FSTYPE --mountpoint / || true
    findmnt -n -o TARGET,FSTYPE --mountpoint /boot/firmware || true
    echo 'NOTE: comparison with source, boot and custom context remains a separate test.'
} | tee "$out/pi.txt"
