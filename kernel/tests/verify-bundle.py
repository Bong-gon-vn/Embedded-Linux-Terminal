#!/usr/bin/env python3
"""Offline audit of a complete ELT kernel bundle. Never loads any module."""
import hashlib
import lzma
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
sys.dont_write_bytecode = True
from m3_verify import fragment_check, expected
from dtbo import tree, strings

def require(ok, label):
    if not ok:
        raise SystemExit("FAIL " + label)

def digest(path):
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda:stream.read(1024*1024), b""):
            h.update(chunk)
    return h.hexdigest()

def inspect_ko(path, release):
    data = lzma.open(path).read() if path.suffix == ".xz" else path.read_bytes()
    require(data[:6] == b"\x7fELF\x02\x01" and
            struct.unpack_from("<HH",data,16)==(1,183), "ELF " + str(path))
    match = re.search(rb"\x00vermagic=([^\x00]+)\x00", data)
    require(match and match[1].startswith(release.encode() + b" "), "vermagic " + str(path))
    return match[1].decode()

def main():
    if len(sys.argv)!=2:
        sys.exit("Usage: python3 verify-bundle.py EXTRACTED_KERNEL_BUNDLE")
    root=Path(sys.argv[1]).resolve(strict=True)
    os.chdir(root)
    for path in Path(".").rglob("*"):
        if path.is_symlink():
            require(not path.readlink().is_absolute() and path.resolve(strict=True).is_relative_to(root), "symlink "+str(path))
    subprocess.run(["sha256sum","--quiet","--check","SHA256SUMS"],check=True)
    meta=Path("meta")
    man=dict(row.split("=",1) for row in (meta/"manifest.txt").read_text().splitlines() if "=" in row)
    release=man["kernelrelease"]
    require(re.fullmatch(r"6\.18\.65-v8-elt-m3-[a-z0-9]+(-builtin)?",release), "release")
    require(man["arch"]=="arm64", "architecture")
    require(man["source"]=="5eafcb4f0fe5b158f2c91895d337cbe93bc55cdb", "source")
    fragment = meta/"pi4.fragment"
    fragment_check(fragment, meta/".config")
    if "fragment_sha256" in man:
        require(digest(fragment)==man["fragment_sha256"], "fragment hash")
    else:
        require(man["mode"]=="trial" and release=="6.18.65-v8-elt-m3-trial1" and
                digest(fragment)=="d2b4bc870b9bc933a8a59c1ce7eee3115322e9315e76c38458ce754bf71cb256",
                "unverified legacy fragment")
    require(digest(meta/".config")==man["config_sha256"], "config hash")
    require(digest(meta/"Module.symvers")==man["module_symvers_sha256"], "symbols hash")
    image=Path("boot/Image")
    dtb=Path("boot/bcm2711-rpi-4-b.dtb")
    with image.open("rb") as f:
        require(f.read(64)[56:60]==b"ARM\x64","ARM64 Image magic")
    require("raspberrypi,4-model-b" in strings(tree(dtb)["/"]["compatible"]),"Pi 4B DTB")
    stamp={row[66:]:row[:64] for row in (meta/".complete").read_text().splitlines()}
    if "fragment_sha256" in man:
        require(stamp.get("pi4.fragment")==man["fragment_sha256"], "cached fragment stamp")
    for path,orig in [(image,"arch/arm64/boot/Image"),(dtb,"arch/arm64/boot/dts/broadcom/"+dtb.name),(meta/".config",".config")]:
        require(digest(path)==stamp[orig],"build identity "+orig)
        print(path, path.stat().st_size, "bytes", stamp[orig])
    config=(meta/".config").read_text()
    require('CONFIG_LOCALVERSION="'+release[7:]+'"' in config, "config localversion")
    if man["mode"] in ("build","trial"):
        sdk=Path("sdk-x86_64")
        require((sdk/"include/config/kernel.release").read_text().strip()==release,"SDK release")
        for name in [".config","include/generated/utsrelease.h","include/generated/autoconf.h","Module.symvers"]:
            require(digest(sdk/name)==stamp[name], "SDK " + name)
        print("PASS SDK build identity")
    if man["mode"] in ("builtin","pack"):
        import dtbo
        ov=Path("boot/overlays")
        dtbo.run(dtb,ov/"project-buttons.dtbo",ov/"project-lcd.dtbo")
    if man["mode"]=="trial":
        require(not Path("boot/overlays").exists(),"isolation of proposed overlays")
        for dev in ["lcd","buttons"]:
            require(Path("offline-only/project-"+dev+".dtbo").is_file(),"draft overlay")
    lib=Path("lib/modules")/release
    files=set(p.relative_to(lib).as_posix() for p in (lib/"kernel").rglob("*.ko*") if p.is_file())
    order=(lib/"modules.order").read_text().splitlines()
    deps={row.split(":",1)[0] for row in (lib/"modules.dep").read_text().splitlines()}
    require(bool(files) and files==deps and len(files)==len(order),"module count / depmod")
    require({x.removesuffix(".xz") for x in files}==set(order),"modules.order")
    magics={inspect_ko(lib/name,release) for name in sorted(files)}
    require(len(magics)==1,"multiple module configurations")
    print("PASS",len(files),"modules, ELF64 AArch64 + modules.dep + modules.order")
    require(magics=={expected(meta/".config",release)}, "full vermagic mismatch")
    print("vermagic",magics.pop())
    print("PASS checksums and kernel bundle",release)

if __name__=="__main__":
    main()
