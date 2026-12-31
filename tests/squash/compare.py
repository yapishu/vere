#!/usr/bin/env python3
"""Compare the same compiler inputs under stock and three +squash bodies."""
import argparse
import hashlib
import os
from pathlib import Path
import subprocess
import time
import tempfile

from prepare import REV, literal

EXPECTED = {
    "math": "3e83e35c2bbcab1079c1a44d63df7b25f752bfecf3e0591c210f636db17c8b3a",
    "hoon": "9958f9ace2c0687acffcdf2f60adb12d338dc87d64e646a965bccdfe15ad6668",
}
MUG = {"base": 414281671, "first": 66585633, "pure": 1701224301, "shared": 959216397}
CHAIN = """=/  force  |=(x=@ud ^-((unit *) [~ x]))
=/  a=stencil  [%lazy 2 force]
=/  n=@  DEPTH
|-
?:  =(0 n)  (squash:musk a)
$(a [%half a [%full ~]], n (dec n))
"""


def evaluate(exe, source, mode=None, jam=True):
    env = dict(os.environ)
    env.pop("U3_SQUASH", None)
    if mode:
        env["U3_SQUASH"] = mode
    cmd = [exe, "eval"] + (["-j", "--loom", "32"] if jam else [])
    # Multi-megabyte eval -j output can lose chunks on a pipe.
    with tempfile.TemporaryFile() as dest:
        proc = subprocess.run(cmd, env=env, input=source.encode(), stdout=dest,
                              stderr=subprocess.PIPE, check=True, timeout=180)
        dest.seek(0)
        result = dest.read()
    if not result or b"eval: bail" in proc.stderr:
        raise ValueError(proc.stderr[-512:])
    if mode and f"squash: compiling {mode} {MUG[mode]}".encode() not in proc.stderr:
        raise ValueError(f"{mode} failed to activate")
    if jam and not result.startswith(b"\\x"):
        raise ValueError("expected eval -j output")
    return result


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("stock", type=Path)
    cli.add_argument("probe", type=Path)
    cli.add_argument("urbit", type=Path)
    cli.add_argument("--only", choices=["chain", "math", "hoon"])
    args = cli.parse_args()
    if args.only in (None, "chain"):
        for depth in (128, 512, 1024):
            src = CHAIN.replace("DEPTH", f"{depth:,}".replace(",", "."))
            expected = evaluate(args.stock, src, jam=False)
            for mode in MUG:
                start = time.monotonic()
                value = evaluate(args.probe, src, mode, jam=False)
                if value != expected:
                    raise ValueError((depth, mode, value))
                print(depth, mode, round(time.monotonic() - start, 3), flush=True)
    for name, file in [("math", "lib/math.hoon"), ("hoon", "sys/hoon.hoon")]:
        if args.only and args.only != name:
            continue
        data = subprocess.check_output(["git", "-C", args.urbit, "show",
                                        REV + ":pkg/arvo/" + file])
        src = f"=/  src  {literal(data)}\n"
        if name == "math":
            src = "=/  typ  p:!>(.)\n" + src + "(~(mint ut typ) %noun (ream src))\n"
        else:
            src += "=/  res  (~(mint ut %noun) %noun (ream src))\nres\n"
        expected = evaluate(args.stock, src)
        digest = hashlib.sha256(expected).hexdigest()
        if digest != EXPECTED[name]:
            raise ValueError((name, "unexpected stock compiler output", digest))
        print(name, len(expected), digest, flush=True)
        for mode in ("first", "pure", "shared"):
            if expected != evaluate(args.probe, src, mode):
                raise ValueError((name, mode, "compiler mismatch"))
            print(name, mode, "ok", flush=True)


if __name__ == "__main__":
    main()
