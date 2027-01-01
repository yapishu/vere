"""Time just the replay interval on a private copy of a stopped checkpoint."""

import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import time


def replay(binary, seed, cpu, first, last):
    with tempfile.TemporaryDirectory() as tmp:
        pier = Path(tmp) / "trial"
        shutil.copytree(seed, pier)
        command = [
            "taskset", "-c", str(cpu), binary, "play", "-y",
            "--loom", "32", "-n", str(last), pier,
        ]
        begin = end = None
        tick = os.sysconf("SC_CLK_TCK")
        with subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT) as proc:
            stat = Path("/proc") / str(proc.pid) / "stat"

            def sample():
                now = time.monotonic()
                fields = stat.read_text().split()
                return now, int(fields[13]) + int(fields[14])

            for line in proc.stdout:
                if f"play: events {first}-{last} ".encode() in line:
                    begin = sample()
                if f"play ({last}): done ".encode() in line:
                    end = sample()
            if proc.wait() or not (begin and end):
                raise RuntimeError("replay failed or unexpected checkpoint")
        return dict(cpu=cpu, events=last-first+1,
                    wall_s=end[0]-begin[0], cpu_s=(end[1]-begin[1])/tick)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path)
    parser.add_argument("seed", type=Path)
    parser.add_argument("cpu", type=int)
    parser.add_argument("first", type=int)
    parser.add_argument("last", type=int)
    print(json.dumps(replay(**vars(parser.parse_args()))))
