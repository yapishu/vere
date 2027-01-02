"""Compare live Groups tasks with the sampler, the detailed observer and no instrumentation."""

import json
import os
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

D = Path(os.environ["CAPACITY_LAB"]).resolve()
P = D / "pc"


def driver():
    source = (D / "work/tests/squash/groups.py").read_text()
    assert source.count("start = time.monotonic()") == 1
    assert source.count("return dict(name=name, sand=") == 1, "apply install.patch"
    source = source.replace(
        "return dict(name=name, sand=",
        "return dict(start_ns=round(start*1e9),end_ns=round(end*1e9),name=name,sand=",
    )
    out = P / ("timed-" + str(os.getpid()) + ".py")
    out.write_text(source)
    return out


def read(path):
    # The worker logs one vector of counters and a vector of PCs per task.
    fmt = struct.Struct("<16Q")
    with open(path, "rb") as f:
        while hdr := f.read(fmt.size):
            meta = fmt.unpack(hdr)
            data = f.read(meta[2] * 16)
            assert len(data) == meta[2] * 16
            yield meta, data


def summarize(job, info):
    t0, t1 = info["start_ns"], info["end_ns"]
    total = [0] * 16
    outside = 0
    for m, data in read(job / "tasks.bin"):
        start, end, n, full, bad, depth, calls, cap, *stats = m
        assert end >= start and cap == info["limit"] and full == 0
        if t0 <= start and end <= t1:
            assert bad == depth == 0, (bad, depth, n)
            for i in range(2, len(m)):
                if i in [7, 13]:
                    total[i] = max(total[i], m[i])
                else:
                    total[i] += m[i]
        elif end > t0 and start < t1:
            outside += n
    assert total[2] > 1000 and outside == 0, (total, outside)
    keys = [
        "samples",
        "dropped",
        "unmatched",
        "pending",
        "calls",
        "max_limit",
        "misses",
        "hits",
        "offers",
        "skips",
        "evictions",
        "largest_cache",
        "ops",
        "reserved",
    ]
    info.update(dict(zip(keys, total[2:])))
    info["straddle"] = outside
    return info


def measure(binary, version, case, cpu, sample, iteration, cap):
    job = P / f"{version}-{case}-{cap}-{iteration}"
    if (job / "summary.json").exists():
        return
    job.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(
        prefix="vere-capacity-profile-", dir=os.environ.get("TMPDIR", "/tmp")
    ) as tmp:
        local = Path(tmp)
        input_ship = D / ("arm/fresh" if case == "install" else "arm/installed/zod")
        desk = D / "work/bundle" / ("groups" if case == "install" else "shared")
        args = [
            "python3",
            "-B",
            driver(),
            binary,
            input_ship,
            desk,
            local / "trial",
            str(cpu),
            "install" if case == "install" else "update",
            "--sand",
            "4",
            "--temporary-cache-size",
            str(cap),
        ]
        env = os.environ.copy()
        env.pop("U3_PC_FILE", None)
        if version != "plain":
            env.update(U3_PC_FILE=str(job / "tasks.bin"), U3_PC_US=str(sample))
        print("begin", job.name, flush=True)
        out = subprocess.check_output(args, env=env)
        info = json.loads(out)
        info.update(
            limit=cap, version=version, sample_us=sample, case=case, iteration=iteration
        )
        (job / "timing.json").write_text(json.dumps(info))
        if version != "plain":
            summarize(job, info)
        if version in ("pc", "axes"):
            assert info["misses"] == info["evictions"] == info["ops"] == 0
        assert info["agents"] == 25 and info["init"] == "[0 %avow 0 %noun 0 0]"
        (job / "summary.json").write_text(json.dumps(info, indent=2))
        print(
            "end",
            job.name,
            round(info["wall_s"], 2),
            round(info["worker_cpu_s"], 2),
            flush=True,
        )
        shutil.copyfile(local / "trial/ship.log", job / "ship.log")


if __name__ == "__main__":
    mode = sys.argv[1]
    cpu = int(sys.argv[2])
    exe = D / "packed" if mode == "plain" else P / mode
    cap = int(sys.argv[3])
    for i in map(int, sys.argv[4:]):
        for case in ("shared", "install") if i % 2 else ("install", "shared"):
            measure(exe, mode, case, cpu, 1700 if i % 2 else 2700, i, cap)
