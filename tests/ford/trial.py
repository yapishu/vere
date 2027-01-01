"""Run the offline Ford probe and collect aggregate Linux memory."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import time


def batches(desk, mode):
    agents = re.findall(r"%([a-z0-9-]+)", (desk / "desk.bill").read_text())
    if mode == "serial":
        return [agents]
    if mode == "size":
        sizes = {a: (desk / "app" / (a + ".hoon")).stat().st_size for a in agents}
        groups = [[] for _ in range(4)]
        for a in sorted(agents, key=lambda a: -sizes[a]):
            min(groups, key=lambda g: sum(map(sizes.get, g))).append(a)
    else:
        # Static batch plan for tlon-apps 808ab970f9c1.
        groups = [
            "groups growl lanyard bait".split(),
            "chat contacts expose presence profile genuine dumb-proxy bark".split(),
            "channels channels-server grouper reel search logs".split(),
            "activity notify steward groups-ui metagrab buckets".split(),
        ]
    if sorted(sum(groups, [])) != sorted(agents):
        raise ValueError("desk.bill")
    return groups


def usage(pid):
    p = Path("/proc") / str(pid)
    kids = (p / "task" / str(pid) / "children").read_text().split()
    values = [0, 0]
    for proc in [str(pid), *kids]:
        lines = (Path("/proc") / proc / "smaps_rollup").read_text().splitlines()
        for line in lines:
            if line.startswith("Pss:"):
                values[0] += int(line.split()[1])
            if line.startswith("Rss:"):
                values[1] += int(line.split()[1])
    return values


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("vere", type=Path)
    cli.add_argument("seed", type=Path)
    cli.add_argument("directory", type=Path)
    cli.add_argument("mode", choices=("serial", "size", "imports", "warm"))
    cli.add_argument("cores", type=int, nargs="+")
    cli.add_argument("--notes", action="store_true", help="also compile Notes in the serial run")
    cli.add_argument("--name", default="groups", help="Clay desk name")
    args = cli.parse_args()
    if not re.fullmatch(r"[a-z][a-z0-9-]*", args.name):
        cli.error("invalid desk name")
    if args.name != "groups" and (args.mode != "serial" or args.notes):
        cli.error("other desks use serial mode without --notes")
    out = args.directory.resolve()
    groups = batches(args.seed / args.name, args.mode)
    if args.notes:
        if args.mode != "serial":
            cli.error("--notes requires serial mode")
        groups[0].append("notes")
    if len(groups) != len(set(args.cores)) or len(groups) != len(args.cores):
        raise ValueError("one CPU per worker")
    out.mkdir()
    shutil.copytree(args.seed, out / "zod")
    if args.mode == "warm":
        (out / "warm").touch()
    for i, (group, cpu) in enumerate(zip(groups, args.cores)):
        (out / f"batch{i}").write_text(f"{cpu} {' '.join(group)}\n")
    with (out / "run.log").open("w") as log:
        p = subprocess.Popen(
            ["taskset", "-c", str(args.cores[0]), args.vere.resolve(),
             "grab", "--no-demand", out / "zod"],
            cwd=out, stdout=log, stderr=subprocess.STDOUT, start_new_session=True,
            env=dict(os.environ, FORD_DESK=args.name, FORD_TRIAL=str(len(groups))))
        peak = [0, 0]
        try:
            limit = time.monotonic() + 720
            while True:
                if time.monotonic() > limit or p.poll() is not None:
                    raise RuntimeError(out / "run.log")
                mem = usage(p.pid)
                peak = list(map(max, peak, mem))
                if len(list(out.glob("done*"))) == len(groups):
                    break
                time.sleep(0.1)
            (out / "verify").touch()
            if p.wait(timeout=180):
                raise RuntimeError(out / "run.log")
        finally:
            if p.poll() is None:
                os.killpg(p.pid, signal.SIGKILL)
                p.wait()
    workers = [list(map(float, (out / f"done{i}").read_text().split()))
               for i in range(len(groups))]
    results = {}
    for name in sum(groups, []):
        file = out / name
        if file.stat().st_size == 0:
            raise ValueError(file)
        with file.open("rb") as f:
            results[name] = hashlib.file_digest(f, "sha256").hexdigest()
    stats = dict(mode=args.mode, cores=args.cores, batches=groups,
                 wall_s=max(w[0] for w in workers),
                 cpu_s=sum(w[1] for w in workers) + float((out / "parent").read_text()),
                 peak_pss_kib=peak[0], peak_rss_sum_kib=peak[1],
                 finish_s=[w[0] for w in workers])
    print(json.dumps(stats), flush=True)
    (out / "result.json").write_text(json.dumps(dict(**stats, outputs=results), indent=2)+"\n")


if __name__ == "__main__":
    main()
