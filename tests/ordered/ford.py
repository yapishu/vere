"""Compare cold and prefaulted Ford scries on two inactive desk copies."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import shutil
import subprocess

AGENTS = {"hits": ("hits", "hits-fileserver"), "jars": ("s3-server",)}


def trial(binary, stage, out, name, cpu, sand, warm, pair):
    dest = out / f"{pair:02d}-{name}-{sand}-{int(warm)}"
    dest.mkdir()
    env = dict(os.environ, U3_FORD_DESK=name, U3_FORD_SAND=str(sand))
    env.pop("U3_FORD_PREFAULT", None)
    if warm:
        env["U3_FORD_PREFAULT"] = "1"
    pier = dest / "zod"
    shutil.copytree(stage / name / "zod", pier)
    with (dest / "log").open("w") as log:
        subprocess.run(["taskset", "-c", str(cpu), binary, "grab", "--loom", "33", pier],
                       stdout=log, stderr=subprocess.STDOUT, env=env, cwd=dest, check=True,
                       timeout=120)
    line, = re.findall(r"^ford (.*)$", (dest / "log").read_text(errors="replace"), re.M)
    wall, user, system, minor, major, peak, fills, counted, used = line.split()
    jams = {}
    for agent in AGENTS[name]:
        data = (dest / agent).read_bytes()
        if not data:
            raise ValueError(agent)
        if pair or warm or sand != 4:
            if data != (out / f"00-{name}-4-0" / agent).read_bytes():
                raise ValueError(f"{agent} output mismatch")
        jams[agent] = sha256(data).hexdigest()
    shutil.rmtree(pier)
    return dict(name=name, cpu=cpu, pair=pair, sand=sand, prefault=warm,
                wall_s=float(wall), user_s=float(user), sys_s=float(system),
                minflt=int(minor), majflt=int(major), peak_kib=int(peak), used_words=int(used),
                filled_sand=int(fills), filled_counted=int(counted), jams=jams)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("binary", type=Path)
    p.add_argument("stage", type=Path)
    p.add_argument("out", type=Path)
    p.add_argument("cores", nargs=2, type=int)
    p.add_argument("--rounds", type=int, default=16)
    args = p.parse_args()
    binary, stage, out = (x.resolve() for x in [args.binary, args.stage, args.out])
    out.mkdir()
    # Each desk cycles through all four combinations on one core.
    # Balance run position and predecessor. Trade cores after each block.
    combos = [(4, False), (2048, False), (4, True), (2048, True)]
    with ThreadPoolExecutor(2) as pool, (out / "raw.jsonl").open("w") as raw:
        for i in range(args.rounds):
            for shift in (0, 1, 3, 2):
                sand, warm = combos[(i + shift) % 4]
                tasks = [pool.submit(trial, binary, stage, out, name, args.cores[(k + i // 4) % 2],
                                     sand, warm, i) for k, name in enumerate(AGENTS)]
                for job in tasks:
                    row = job.result()
                    print(json.dumps(row), file=raw, flush=True)
                    print(i, row["name"], sand, int(warm), round(row["wall_s"], 4),
                          row["minflt"], row["filled_sand"], row["filled_counted"],
                          round(row["used_words"] / 262144, 1), flush=True)


if __name__ == "__main__":
    main()
