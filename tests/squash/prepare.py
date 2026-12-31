#!/usr/bin/env python3
"""Compile +squash arms with stock Vere and check the observable differences."""
import argparse
import hashlib
from pathlib import Path
import re
import subprocess

REV = "e1503d28f5d9d0d5622d74eeb96d19e5c1b2ea56"
BASE = "68f2a1cc76bfbf58ef8c513081cc114aaadd601c1c0d01ef04c7065e3e0057b3"
FIRST = "7fcbf16fddea7af0704fde58977b55db126aa0b53887f9f598801c6db30c4089"
HERE = Path(__file__).resolve().parent
LAZY = """=/  resolve
  |=  x=@ud
  ^-  (unit *)
  ~&  %forced
  [~ x]
=/  a=stencil  [%full [~ ~ ~]]
=/  b=stencil  [%lazy 2 resolve]
~(tap in (run [%half a b]))
"""
SHARED = LAZY.split("~(tap")[0] + """=/  n=@  8
|-
?:  =(0 n)  (run b)
$(b [%half b b], n (dec n))
"""
CASES = {
    "sets": """=/  a=stencil  [%full (sy ~[/one])]
=/  b=stencil  [%full (sy ~[/two])]
~(tap in (run [%half a b]))
""",
    "mixed": """=/  resolve
  |=  x=@ud
  ^-  (unit *)
  ~&  [%forced x]
  [~ x]
=/  a=stencil  [%lazy 2 resolve]
=/  b=stencil  [%lazy 3 resolve]
=/  c=stencil  [%full (sy ~[/one /two])]
=/  d=stencil  [%half a [%half c c]]
~(tap in (run [%half d [%half d b]]))
""",
    "singleton": LAZY.replace("[%lazy 2 resolve]", "[%full [~ ~ ~]]"),
    "empty": LAZY.replace("[%full [~ ~ ~]]", "[%full ~]"),
    "blocked": LAZY,
    "crash": LAZY.replace("[~ x]", "!!"),
    "shared": SHARED,
}


def run(stock, source, jam=False):
    cmd = [stock, "eval"] + (["-j", "--loom", "32"] if jam else [])
    res = subprocess.run(cmd, input=source.encode(), capture_output=True,
                         timeout=180, check=True)
    if jam and not re.fullmatch(rb"(?:\\x[0-9a-f]{2})+", res.stdout):
        raise ValueError((res.stdout[:256], res.stderr[-512:]))
    return res.stdout, res.stderr


def literal(data):
    s = data[::-1].hex().lstrip("0")
    return "0x" + ".".join(s[max(0, i - 4):i] for i in reversed(range(len(s), 0, -4)))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("stock", type=Path)
    ap.add_argument("urbit", type=Path, help="urbit/urbit checkout containing the base revision")
    ap.add_argument("out", type=Path)
    args = ap.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    src = subprocess.check_output(["git", "-C", args.urbit, "show",
                                   REV + ":pkg/arvo/sys/hoon.hoon"])
    if hashlib.sha256(src).hexdigest() != BASE:
        raise ValueError("unexpected Hoon source")
    orig = args.out / "original.hoon"
    orig.write_bytes(src)
    reference = {}
    header = []
    for mode, patch in [("base", None), ("first", "early-exit"), ("pure", "memo-pure"), ("shared", "shared-probe")]:
        text = src
        if patch:
            text = subprocess.check_output(["patch", "-s", "-o", "-", orig,
                                            HERE / (patch + ".patch")])
        if mode == "first" and hashlib.sha256(text).hexdigest() != FIRST:
            raise ValueError("unexpected early-exit source")
        (args.out / (mode + ".hoon")).write_bytes(text)
        arm = text.split(b"  ++  squash\n", 1)[1].split(b"\n  --", 1)[0]
        gate = f"(slap !>(musk) (ream {literal(arm)}))"
        jam, _ = run(args.stock, "-:q:" + gate + "\n", jam=True)
        if not patch and jam != run(args.stock, "-:squash:musk\n", jam=True)[0]:
            raise ValueError("stock battery differs from the compiled reference")
        header.append(f'static const c3_y {mode}[] = "{jam.decode()}";')
        for name, case in CASES.items():
            out, err = run(args.stock, f"=/  run  !<($-(stencil (set block)) {gate})\n" + case)
            bail = b"eval: bail: %exit" in err
            logs = err.count(b"%forced")
            print(mode, name, "forced", logs, "exit", bail, out[:100])
            if bail != (name == "crash" and mode != "first") or (not bail and not out):
                raise ValueError("unexpected result")
            if mode == "base":
                reference[name] = out, err
            if mode in ("pure", "shared") and reference[name] != (out, err):
                raise ValueError(f"{mode} changes {name}")
            if name == "shared" and logs != 256:
                raise ValueError("wrong number of resolver calls")
            if name == "mixed" and logs != (1 if mode == "first" else 3):
                raise ValueError("unexpected mixed resolver count")
            if name == "blocked" and logs != int(mode != "first"):
                raise ValueError("unexpected blocked resolver count")
            if name == "sets" and (b"one" not in out or (b"two" in out) != (mode != "first")):
                raise ValueError("unexpected set union")
    (args.out / "squash_arms.h").write_text("\n".join(header) + "\n")


if __name__ == "__main__":
    main()
