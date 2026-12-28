"""ELT Raspberry Pi 4 ARM64. Offline checks only. No insmod or writes."""
from pathlib import Path
import re
import subprocess
import sys

def require(ok, message):
    if not ok:
        raise SystemExit("FAIL " + message)

def fragment_check(fragment, config):
    actual = set(Path(config).read_text().splitlines())
    seen = set()
    for raw in Path(fragment).read_text().splitlines():
        line = raw.strip()
        if not line or (line.startswith("#") and not line.startswith("# CONFIG_")):
            continue
        m = re.fullmatch(r"(CONFIG_[A-Za-z0-9_]+)=(y|m|n)|# (CONFIG_[A-Za-z0-9_]+) is not set", line)
        require(m, "invalid fragment " + line)
        key = m[1] or m[3]
        require(key not in seen, "duplicate " + key)
        seen.add(key)
        if m[2] in ("y","m"):
            require(line in actual, "fragment mismatch " + line)
        else:
            require(not any(x.startswith(key + "=") and x != key+"=n" for x in actual),
                    "fragment mismatch " + line)
    require({"CONFIG_ARM64","CONFIG_SPI_BCM2835","CONFIG_MODVERSIONS"} <= seen, "incomplete fragment")

def expected(config, release):
    # Linux 6.18.65 include/linux/vermagic.h and arch/arm64/include/asm/vermagic.h.
    flags = set(Path(config).read_text().splitlines())
    def enabled(flag):
        return "CONFIG_" + flag + "=y" in flags
    require(enabled("ARM64") and enabled("MODULES"), "expected arm64 modules")
    require(not enabled("RANDSTRUCT") and not enabled("RANDSTRUCT_FULL") and
            not enabled("RANDSTRUCT_PERFORMANCE"), "unsupported RANDSTRUCT")
    parts = [release]
    if enabled("SMP"): parts.append("SMP")
    if enabled("PREEMPT_RT"): parts.append("preempt_rt")
    elif enabled("PREEMPT_BUILD"): parts.append("preempt")
    if enabled("MODULE_UNLOAD"): parts.append("mod_unload")
    if enabled("MODVERSIONS"): parts.append("modversions")
    return " ".join(parts + ["aarch64"])

def check_module(config, release, dev, ko):
    require(dev in ("buttons","st7789","probe"), "device")
    def field(name):
        return subprocess.check_output(["modinfo","-F",name,str(Path(ko).resolve())],text=True).splitlines()
    require(field("vermagic") == [expected(config,release)], "full vermagic mismatch")
    if dev != "probe":
        pattern = r"of:N[^:]*T[^:]*Celt," + dev + r"(?:C\*)?"
        require(any(re.fullmatch(pattern, x) for x in field("alias")), "exact OF compatible elt," + dev)
    print("PASS full vermagic and metadata", dev)

if __name__ == "__main__":
    if sys.argv[1:2] == ["fragment"] and len(sys.argv) == 4:
        fragment_check(*sys.argv[2:])
    elif sys.argv[1:2] == ["module"] and len(sys.argv) == 6:
        check_module(*sys.argv[2:])
    else:
        sys.exit("usage: m3_verify.py fragment FRAGMENT CONFIG | module CONFIG RELEASE DEVICE KO")
