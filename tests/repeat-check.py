#!/usr/bin/env python3
"""Exercise the repeat profiler against a shared graph and a visible hint."""
import argparse
from pathlib import Path
import runpy
import subprocess
import tempfile

read = runpy.run_path(str(Path(__file__).with_name("repeat-profile.py")))["read"]

GRAPH = """=/  a=stencil  [%full (sy ~[/one])]
=/  b=stencil  [%full (sy ~[/two])]
=/  c=stencil  [%full (sy ~[/three])]
=/  n=@  20
|-
?:  =(0 n)  ~(tap in (squash:musk a))
$(a [%half a b], b [%half b c], c [%half c a], n (dec n))
"""
LAZY = """=/  resolve
  |=  x=@ud
  ^-  (unit *)
  ~&  %forced
  [~ x]
=/  a=stencil  [%lazy 2 resolve]
=/  n=@  8
|-
?:  =(0 n)  (squash:musk a)
$(a [%half a a], n (dec n))
"""


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("stock", type=Path)
    cli.add_argument("profile", type=Path)
    args = cli.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        log = Path(tmp) / "eval.log"
        for source, depth, forced in [(GRAPH, 20, 0), (LAZY, 8, 256)]:
            base, prof = (subprocess.run([exe, "eval"], input=source.encode(),
                                         check=True, capture_output=True, timeout=60)
                          for exe in (args.stock, args.profile))
            if not base.stdout or base.stdout != prof.stdout:
                raise ValueError("eval products differ or are empty")
            if any(p.stderr.count(b"%forced") != forced for p in [base, prof]):
                raise ValueError("unexpected number of lazy evaluations")
            log.write_bytes(prof.stderr)
            totals, arms = read([log])
            arm = arms[414281671, 2]
            # Each lazy leaf recurses on its resolved stencil. Eval may
            # also invoke squash while compiling the resolver itself.
            minimum = 2 ** (depth + 1) - 1 + forced
            if totals["skipped"] or arm["calls"] < minimum:
                raise ValueError((totals, arm))
            if not forced and arm["calls"] != minimum:
                raise ValueError((totals, arm))
            if not 0 < arm["hits"] < arm["calls"] or arm["outside"]:
                raise ValueError(arm)
            print(depth, arm)


if __name__ == "__main__":
    main()
