"""Measure the outer +mint in each single-file compilation using the supplied pill."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

from files import FILES, literal

PILL = "43d25ca07b01d00a59729c642d32c4d288020effaa75777a60d4262298cdb6e3"
ROW = rb"mint ops=(\d+) cpu=([\d.]+) calls=(\d+) hits=(\d+) mug=(\w+)"


def trial(exe, pill, size, expr):
    cmd = [exe, "eval", "-j", "--loom", "32"]
    if pill:
        cmd.extend(["-J", pill])
    with tempfile.TemporaryFile() as dest:
        proc = subprocess.run(
            cmd,
            input=expr.encode(),
            stdout=dest,
            stderr=subprocess.PIPE,
            env=dict(os.environ, PLAY_CAP=str(size)),
            check=True,
            timeout=600,
        )
        dest.seek(0)
        data = dest.read()
    rows = re.findall(ROW, proc.stderr)
    if len(rows) != 2 or not data.startswith(b"\\x") or b"eval: bail" in proc.stderr:
        raise ValueError(proc.stderr[-500:])
    ops, cpu, calls, hits, mug = rows[-1]
    return data, dict(
        ops=int(ops),
        cpu_s=float(cpu),
        calls=int(calls),
        hits=int(hits),
        mug=mug.decode(),
    )


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("reference", type=Path)
    cli.add_argument("candidate", type=Path)
    cli.add_argument("arvo", type=Path)
    cli.add_argument("pill", type=Path)
    cli.add_argument("--skip-kernel", action="store_true")
    args = cli.parse_args()
    if hashlib.sha256(args.pill.read_bytes()).hexdigest() != PILL:
        raise ValueError("unexpected pill")
    out = {}
    for name in FILES:
        text = (args.arvo / (name + ".hoon")).read_bytes()
        if name == "sys/hoon":
            if args.skip_kernel:
                continue
            pill = None
            expr = f"=/  typ  %noun\n(~(mint ut typ) %noun (ream {literal(text)}))\n"
        else:
            pill = args.pill
            expr = f"""=/  typ  -:!>(..zuse)
=/  txt=@  {literal(text)}
=/  g  (scan (trip txt) (full (ifix [gay gay] tall:(vang & /a))))
(~(mint ut typ) %noun g)
"""
        row = out[name] = {}
        expected = None
        for size in [50000, 500000]:
            pair = row[size] = {}
            for mode, exe in [("base", args.reference), ("play", args.candidate)]:
                data, pair[mode] = trial(exe, pill, size, expr)
                if expected is None:
                    expected = data
                    row["escaped_jam_sha256"] = hashlib.sha256(data).hexdigest()
                if data != expected:
                    raise ValueError((name, size, mode, "different type or formula"))
            assert pair["play"]["hits"] > 0
        print(json.dumps({name: row}), flush=True)


if __name__ == "__main__":
    main()
