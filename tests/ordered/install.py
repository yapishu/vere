"""Run paired installations using the pinned, patched fake-ship harness."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

DESKS = ("hits", "jars")
SIZES = (4, 2048)


def diagnose(trial, sand):
    rows = []
    for log in (trial / "zod/.urb/measure").glob("measure-*.log"):
        lines = log.read_text().splitlines()
        meta = dict(v.split("=", 1) for v in lines[0].split() if "=" in v)
        if (int(meta["word_bits"]) != 32 or int(meta["sand_mb"]) != sand or
                int(meta["page_bytes"]) * int(meta["pages"]) != 2**33):
            raise ValueError("wrong worker configuration")
        rows.extend([int(v) for v in line.split()[1:]] for line in lines if line.startswith("z "))
    if not rows or any(len(row) != 12 for row in rows):
        raise ValueError("missing or unexpected zone counters")
    counts = [sum(col) for col in zip(*rows)]
    if not counts[0] or counts[0] != sum(counts[5:9]) or counts[8] != counts[3] + counts[4]:
        raise ValueError("incomplete zone accounting")
    return dict(opened=counts[0], too_deep=counts[1], too_small=counts[2],
                filled_sand=counts[3], filled_counted=counts[4],
                max_nonfull_words=max(row[-1] for row in rows))


def trial(root, binary, out, mode, pair, name, sand, cpu):
    dest = out / f"{pair:02d}-{name}-{sand}"
    env = os.environ.copy()
    env.pop("U3_MEASURE", None)
    if mode == "diag":
        env["U3_MEASURE"] = "1"
    cmd = [sys.executable, "-B", root / "tests/squash/groups.py", binary,
           root / "kernel/pier", root / "bundle" / name, dest, str(cpu),
           "install", "--name", name, "--sand", str(sand)]
    result = json.loads(subprocess.check_output(cmd, env=env, timeout=180))
    result["pair"] = pair
    if mode == "diag":
        result.update(diagnose(dest, sand))
    else:
        shutil.rmtree(dest / "zod")
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("root", type=Path)
    p.add_argument("binary", type=Path)
    p.add_argument("mode", choices=["diag", "parallel", "same"])
    p.add_argument("cores", type=int, nargs="+")
    p.add_argument("--rounds", type=int)
    p.add_argument("--out", type=Path, help="new results directory")
    args = p.parse_args()
    ncpu = 2 if args.mode == "same" else 4
    if len(args.cores) != ncpu or len(set(args.cores)) != ncpu:
        p.error(f"pick {ncpu} distinct physical cores")
    rounds = args.rounds or {"diag": 1, "parallel": 16, "same": 20}[args.mode]
    root = args.root.resolve()
    out = args.out.resolve() if args.out else root / args.mode
    out.mkdir()
    with ThreadPoolExecutor(ncpu) as pool, (out / "raw.jsonl").open("w") as raw:
        for pair in range(rounds):
            if args.mode == "same":
                # Each pair shares a core. Reverse order every pair, swap
                # the two desks' cores after both orders have run.
                slots = [[(k, (pair + j + k) % 2, (k + pair // 2) % 2)
                          for k in range(2)] for j in range(2)]
            else:
                # Exchange cores within a desk and between desks.
                slots = [[(k, j, (k * 2 + j) ^ (pair % 4))
                          for k in range(2) for j in range(2)]]
            for batch in slots:
                jobs = [pool.submit(trial, root, args.binary.resolve(), out, args.mode,
                                    pair, DESKS[k], SIZES[j], args.cores[c])
                        for k, j, c in batch]
                for job in jobs:
                    result = job.result()
                    print(json.dumps(result), file=raw, flush=True)
                    print(pair, result["name"], result["sand"], round(result["wall_s"], 3))


if __name__ == "__main__":
    main()
