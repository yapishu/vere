#!/usr/bin/env python3
"""Play a disposable local fixture and keep a fingerprint beside its checkpoint."""

import argparse
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("vere", type=Path)
    parser.add_argument("pier", type=Path)
    parser.add_argument("event", type=int)
    args = parser.parse_args()
    pier = args.pier.resolve(strict=True)
    note = pier / ".urb" / "chk" / "linear-replay.v1"
    env = os.environ.copy()
    env.pop("U3_LINEAR_START", None)
    if note.exists():
        env["U3_LINEAR_START"] = note.read_text(encoding="ascii").strip()

    snapshot = None
    complete = False
    cmd = [args.vere.resolve(strict=True), "play", "-y", "-n", str(args.event), pier]
    with subprocess.Popen(cmd, env=env, stderr=subprocess.PIPE) as proc:
        for line in proc.stderr:
            sys.stderr.buffer.write(line)
            if b"playback complete" in line:
                complete = True
            match = re.fullmatch(rb"linear snapshot=(v1-(\d+)-[a-f0-9]+-[a-f0-9]+-[a-f0-9]+)",
                                 line.strip())
            if complete and match and int(match[2]) == args.event:
                snapshot = match[1]
        if proc.wait():
            raise SystemExit(proc.returncode)
    if snapshot is None:
        raise SystemExit("no final fingerprint for the requested event")

    with tempfile.NamedTemporaryFile(dir=note.parent, delete=False) as tmp:
        tmp.write(snapshot + b"\n")
    os.replace(tmp.name, note)


if __name__ == "__main__":
    main()
