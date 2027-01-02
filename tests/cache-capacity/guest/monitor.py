"""Keep guest-wide peak and stall measurements, including all helpers."""

import json
import subprocess
import sys
import time
from pathlib import Path

VM = Path("/proc/vmstat")
MEM = Path("/proc/meminfo")
BLOCK = Path("/sys/block/vdb/stat")


def metrics():
    v = {
        k: int(x)
        for k, x in (line.split() for line in VM.read_text().splitlines())
        if k
        in (
            "pswpin",
            "pswpout",
            "pgmajfault",
            "pgscan_direct",
            "pgscan_kswapd",
            "oom_kill",
            "workingset_refault_file",
        )
    }
    for line in MEM.read_text().splitlines():
        k, x, *_ = line.split()
        if k[:-1] in (
            "MemAvailable",
            "MemTotal",
            "AnonPages",
            "SwapTotal",
            "SwapFree",
            "Dirty",
            "Cached",
            "Shmem",
        ):
            v[k[:-1]] = int(x)
    v["SwapUsed"] = v["SwapTotal"] - v["SwapFree"]
    d = BLOCK.read_text().split()
    v["read"] = int(d[2]) * 512
    v["write"] = int(d[6]) * 512
    for resource in ["memory", "io"]:
        psi = Path("/proc/pressure") / resource
        if psi.exists():
            for line in psi.read_text().splitlines():
                v[resource + "_" + line.split()[0]] = int(line.rsplit("=", 1)[1])
    return v


def printdata(label, data):
    print(label, json.dumps(data, separators=(",", ":")), flush=True)


start = metrics()
assert (start["SwapTotal"] > 1000000) == Path("/dev/vdc").is_block_device()
printdata("GUEST_START", start)
p = subprocess.Popen(["/usr/bin/python3", "-B", "/scripts/run.py", *sys.argv[1:]])
peak = {}
rfile = Path("result.json")
mark = ""
deadline = time.monotonic() + 1500
while True:
    r = json.loads(rfile.read_text()) if rfile.exists() else {}
    phase = r.get("phase", "setup")
    m = metrics()
    if phase != mark:
        printdata("GUEST_MARK", [phase, m])
        mark = phase
    for scope in (phase, "all"):
        d = peak.setdefault(scope, {})
        for k in ("AnonPages", "SwapUsed", "Dirty", "MemAvailable"):
            f = min if k == "MemAvailable" else max
            d[k] = f(d.get(k, m[k]), m[k])
    if p.poll() is not None:
        break
    if time.monotonic() > deadline:
        p.kill()
        break
    time.sleep(0.15)
if rfile.exists():
    r = json.loads(rfile.read_text())
printdata("GUEST_JOB", r)
printdata("GUEST_PEAK", peak)
printdata("GUEST_END", metrics())
sys.exit(p.wait())
