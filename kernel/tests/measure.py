#!/usr/bin/env python3
"""Sample whole-system CPU/RAM and kernel module storage on the target, read-only."""
import subprocess
import time, csv, sys, statistics, math, platform
from pathlib import Path
from datetime import datetime, timezone

def sample():
    ticks = list(map(int, Path("/proc/stat").read_text().splitlines()[0].split()[1:9]))
    mem = {r.split(":")[0]:int(r.split()[1]) for r in Path("/proc/meminfo").read_text().splitlines()}
    return sum(ticks), ticks[3]+ticks[4], (mem["MemTotal"]-mem["MemAvailable"])/1024

def storage(image, moddir, release):
    if not image.is_file() or not moddir.is_dir() or moddir.name != release:
        sys.exit("Expected Image file and module directory named after the release")
    for kind, p in (("image",image.resolve()), ("modules",moddir.resolve())):
        if kind == "image":
            logical = subprocess.check_output(["stat","-c","%s","--",str(p)],text=True).strip()
        else:
            logical = subprocess.check_output(["du","-sb","--",str(p)],text=True).split()[0]
        allocated = subprocess.check_output(["du","-s","-B1","--",str(p)],text=True).split()[0]
        print("storage",release,kind,"logical_bytes",int(logical),"allocated_bytes",int(allocated),
              str(p),file=sys.stderr)

def main():
    if len(sys.argv)==5 and sys.argv[1]=="--storage":
        storage(Path(sys.argv[2]),Path(sys.argv[3]),sys.argv[4])
        return
    if platform.machine() != "aarch64":
        sys.exit("Run on the actual ARM64 target")
    board = Path("/proc/device-tree/model").read_bytes().decode().strip("\x00")
    if "Raspberry Pi 4 Model B" not in board:
        sys.exit("Expected Pi 4B")
    if len(sys.argv)!=4 or not sys.argv[1].isdigit() or not 2<=int(sys.argv[1])<=86400:
        sys.exit("Usage: python3 measure.py SECONDS WORKLOAD ACTUAL_IMAGE > results.csv")
    n = int(sys.argv[1])
    release=platform.release()
    print("machine",board,"release",release,"workload",sys.argv[2],file=sys.stderr)
    storage(Path(sys.argv[3]),Path("/lib/modules")/release,release)
    wr=csv.writer(sys.stdout)
    wr.writerow(["utc","kernel","workload","elapsed_s","cpu_busy_pct","ram_used_MiB"])
    old, idle, _=sample()
    start=time.monotonic()
    rows=[]
    for i in range(1,n+1):
        time.sleep(max(0,start+i-time.monotonic()))
        now,newidle,ram=sample()
        if now>old:
            cpu=100*(1-(newidle-idle)/(now-old))
            rows.append((cpu,ram))
            wr.writerow([datetime.now(timezone.utc).isoformat(),release,sys.argv[2],round(time.monotonic()-start,3),round(cpu,3),round(ram,2)])
        old,idle=now,newidle
    if not rows:
        sys.exit("No usable samples")
    for name,values in zip(("cpu_busy_pct","ram_used_MiB"),zip(*rows)):
        print(name,"n",len(values),"min",min(values),"median",statistics.median(values),
              "p95",sorted(values)[math.ceil(0.95*len(values))-1] if len(values)>=20 else "N/A",
              "max",max(values),"stddev",statistics.pstdev(values),file=sys.stderr)

if __name__=="__main__":
    main()
