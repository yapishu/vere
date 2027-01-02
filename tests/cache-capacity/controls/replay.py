"""Measure just the replay interval. Leave saved-event mug checks enabled."""

import json
import os
import subprocess
import time
import re
import sys
from pathlib import Path

assert Path.cwd() == Path("/work")
assert [
    i.partition(":")[0].strip()
    for i in Path("/proc/net/dev").read_text().splitlines()[2:]
] == ["lo"]
first, last = map(int, sys.argv[1:])
assert 0 < first <= last
cmd = ["/vere", "play", "-y", "--loom", "32", "-n", str(last), "/work/ship"]
begin = end = None


def sample():
    fields = Path(f"/proc/{p.pid}/stat").read_text().rsplit(")", 1)[1].split()
    status = Path(f"/proc/{p.pid}/status").read_text()
    return (
        time.monotonic(),
        int(fields[11]) + int(fields[12]),
        int(re.search(r"VmHWM:\s+(\d+)", status)[1]),
        int(fields[9]),
    )


with (
    subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT) as p,
    open("play.log", "wb") as log,
):
    for line in p.stdout:
        log.write(line)
        if f"play: events {first}-{last} ".encode() in line:
            begin = sample()
        if f"play ({last}): done ".encode() in line:
            end = sample()
        if b"mug mismatch" in line:
            raise RuntimeError("mug mismatch")
    assert p.wait() == 0 and begin and end
print(
    json.dumps(
        dict(
            events=last - first + 1,
            wall_s=end[0] - begin[0],
            cpu_s=(end[1] - begin[1]) / os.sysconf("SC_CLK_TCK"),
            peak_kib=end[2],
            major=end[3] - begin[3],
        )
    )
)
