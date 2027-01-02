"""Run Harness installs or Ford builds in pairs on two separate physical cores."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

from install import diagnose

AGENTS = ["harness", "acp", "harness-tlon"]


def run(args, i, sand, cpu):
    target = args.out / f"{i:02d}-{sand}"
    env = os.environ.copy()
    for var in ("U3_MEASURE", "U3_FORD_PREFAULT", "U3_FORD_ONE"):
        env.pop(var, None)
    if args.mode == "ford":
        target.mkdir()
        pier = target / "zod"
        shutil.copytree(args.pier, pier)
        env.update(U3_FORD_DESK="harness", U3_FORD_SAND=str(sand))
        if args.prefault:
            env["U3_FORD_PREFAULT"] = "1"
        if args.one:
            env["U3_FORD_ONE"] = str(AGENTS.index(args.one))
        cmd = ["taskset", "-c", str(cpu), args.binary, "grab", "--loom", "33", pier]
        with (target / "log").open("w") as log:
            subprocess.run(cmd, cwd=target, env=env, stdout=log, stderr=subprocess.STDOUT,
                           timeout=900, check=True)
        text = (target / "log").read_text(errors="replace")
        line, = re.findall(r"^ford (.*)$", text, re.M)
        wall, user, system, minor, major, peak, full, large, _ = line.split()
        result = dict(name="harness", cpu=cpu, sand=sand, wall_s=float(wall),
                      user_s=float(user), sys_s=float(system), minflt=int(minor),
                      majflt=int(major), peak_kib=int(peak), filled_sand=int(full),
                      filled_counted=int(large), agents={})
        for line in re.findall(r"^agent (.*)$", text, re.M):
            name, elapsed, opened, fills, counted, words, deep, tiny = line.split()
            data = (target / name).read_bytes()
            if not data:
                raise ValueError(name)
            result["agents"][name] = dict(wall_s=float(elapsed), opened=int(opened),
                                          filled_sand=int(fills), filled_counted=int(counted),
                                          used_words=int(words), too_deep=int(deep),
                                          too_small=int(tiny), sha256=sha256(data).hexdigest())
        if list(result["agents"]) != ([args.one] if args.one else AGENTS):
            raise ValueError(result)
    else:
        if args.mode == "diag":
            env["U3_MEASURE"] = "1"
        cmd = [sys.executable, "-B", args.root / "tests/squash/groups.py", args.binary,
               args.pier, args.root / "bundle/harness", target, str(cpu), "install",
               "--name", "harness", "--sand", str(sand)]
        result = json.loads(subprocess.check_output(cmd, env=env, timeout=1500))
        if result["agents"] != 3:
            raise ValueError(result)
        if args.mode == "diag":
            result.update(diagnose(target, sand))
    result["pair"] = i
    if args.mode != "diag":
        shutil.rmtree(target / "zod")
    print(i, sand, round(result["wall_s"], 3), result.get("filled_sand"),
          result.get("filled_counted"), result.get("peak_kib", result.get("worker_peak_kib")),
          flush=True)
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("mode", choices=["diag", "live", "ford"])
    p.add_argument("root", type=Path)
    p.add_argument("binary", type=Path)
    p.add_argument("pier", type=Path)
    p.add_argument("out", type=Path)
    p.add_argument("cores", type=int, nargs=2)
    p.add_argument("--rounds", type=int, default=1)
    p.add_argument("--prefault", action="store_true")
    p.add_argument("--one", choices=AGENTS)
    args = p.parse_args()
    args.binary, args.root, args.pier, args.out = (
        x.resolve() for x in (args.binary, args.root, args.pier, args.out))
    args.out.mkdir()
    with ThreadPoolExecutor(2) as pool, (args.out / "raw.jsonl").open("w") as raw:
        for i in range(args.rounds):
            tasks = [pool.submit(run, args, i, s, args.cores[(k+i) % 2])
                     for k, s in enumerate((4, 2048))]
            for task in tasks:
                row = task.result()
                if args.mode == "ford":
                    for name in row["agents"]:
                        ref = (args.out / "00-4" / name).read_bytes()
                        if (args.out / f"{i:02d}-{row['sand']}" / name).read_bytes() != ref:
                            raise ValueError(f"{name} output mismatch")
                print(json.dumps(row), file=raw, flush=True)


if __name__ == "__main__":
    main()
