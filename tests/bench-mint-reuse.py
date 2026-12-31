#!/usr/bin/env python3
"""Run on a pinned CPU. Compare identical Hoon edit batches on two Vere builds."""

import argparse
import json
from pathlib import Path
import resource
from statistics import median
import subprocess
import time


# Compile on successive child roads, changing the suffix on every call.
# Keep the parsed module in the parent, as a build system can do.
def edits(prefix, arm, count, *, changing=False, local=False):
    body = "(~(mint ut typ) %noun gen)"
    run = f"[%.y {body}]" if local else f"(~(mule vi |) |.({body}))"
    gen = ("[%tsgr [lib %sand %ud i] [%$ 1]]" if changing
           else "[%tsgr lib [use %sand %ud i]]")
    return f"""=/  typ  p:!>(.)
=/  lib  (ream {prefix})
=/  use  (ream '{arm}')
=/  run
  |=  i=@ud
  =/  gen=hoon  {gen}
  {run}
=/  work
  |.
  =/  i=@ud  {count}
  =/  acc=(list @)  ~
  |-
  ?:  =(i 0)  acc
  =/  res  (run i)
  ?>  ?=(%& -.res)
  $(i (dec i), acc [(mug +.res) acc])
(~(mule vi |) work)
"""


# Compare the rendered products and failure traces too. Changing the
# subject changes the inferred type, even for identical Hoon syntax.
CONTEXT = """=/  lib  (ream '[. .]')
=/  leaf  (ream '.')
=/  run
  |=  [typ=type ast=hoon]
  =/  gen=hoon  [%tsgr lib ast]
  (~(mule vi |) |.((~(mint ut typ) %noun gen)))
=/  work
  |.
  :*  (run %noun leaf)
      (run %noun [%sand %ud 17])
      (run [%atom %ud ~] leaf)
      (run %noun [%limb %broken-suffix])
      (run %noun leaf)
  ==
(mule work)
"""


def cord(data):
    value = data[::-1].hex().lstrip("0")
    return "0x" + ".".join(value[max(0, i - 4):i] for i in reversed(range(len(value), 0, -4)))


def cpu():
    r = resource.getrusage(resource.RUSAGE_CHILDREN)
    return r.ru_utime + r.ru_stime


def evaluate(vere, src, stats):
    start, before = time.monotonic(), cpu()
    p = subprocess.run([vere, "eval"], input=src.encode(), capture_output=True,
                       check=True, timeout=120)
    sample = [round(cpu() - before, 6), round(time.monotonic() - start, 6)]
    err = p.stderr
    if stats:
        for mark in [b"mint miss", b"mint sibling", b"mint hit", b"mint verified"]:
            err = err.replace(mark + b"\n", b"")
    if b"eval: bail" in err or b"%.y" not in p.stdout:
        raise ValueError((p.stdout[:300], p.stderr[-300:]))
    return (p.stdout, err), sample, p.stderr


def check(args, name, src, pairs):
    ref = None
    samples = []
    for i in range(pairs + 1):
        times = {}
        for label in (("stock", "reuse") if i % 2 else ("reuse", "stock")):
            output, times[label], err = evaluate(getattr(args, label), src,
                                                 args.verify and label == "reuse")
            if ref is None:
                ref = output
            if output != ref:
                raise ValueError(f"{name} output or trace mismatch")
            if args.verify and label == "reuse":
                print(name, {m: err.count(("mint " + m).encode())
                             for m in ["miss", "sibling", "hit", "verified"]})
                if name in ("forward", "broken"):
                    if b"mint hit" in err:
                        raise ValueError(f"unexpected reuse in {name}")
                elif name != "context":
                    hits = 0 if name == "changing" else args.edits - 1
                    siblings = 0 if name == "local" else hits
                    if (err.count(b"mint verified") < args.edits or
                            err.count(b"mint hit") != hits or
                            err.count(b"mint sibling") != siblings):
                        raise ValueError(f"unexpected cache behavior in {name}")
        if i:
            samples.append(times)
    if name == "context" and not all(t in ref[0] for t in (b"broken-suffix", b"@ud", b"[* *]")):
        raise ValueError("expected distinct types and a failed suffix")
    if name == "broken" and ref[0].count(b"broken-prefix") < 2:
        raise ValueError("expected repeated prefix errors")
    if name not in ("context", "forward", "broken") and b"%.n" in ref[0]:
        raise ValueError(f"{name} compiler failure")
    if samples:
        delta = median(100 * (p["reuse"][0] / p["stock"][0] - 1) for p in samples)
        print(json.dumps(dict(case=name, edits=args.edits, cpu_change_pct=round(delta, 2),
                              pairs=samples)), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("stock")
    parser.add_argument("reuse")
    parser.add_argument("--libdir", type=Path, help="path to urbit/pkg/arvo/lib")
    parser.add_argument("--pairs", type=int, default=6)
    parser.add_argument("--edits", type=int, default=32)
    parser.add_argument("--verify", action="store_true", help="compare against a verification build")
    args = parser.parse_args()
    if not 2 <= args.edits <= 999 or args.pairs < 1:
        parser.error("use 2–999 edits and at least one pair")
    check(args, "context", CONTEXT, 0)
    check(args, "forward", CONTEXT.replace("(~(mule vi |) |.", "(mule |."), 0)
    check(args, "broken", CONTEXT.replace("[. .]", "[. broken-prefix]"), 0)
    lib = "'[" + " ".join(f"(add {i} {i + 1})" for i in range(120)) + "]'"
    cases = [("synthetic", edits(lib, ".", args.edits)),
             ("local", edits(lib, ".", args.edits, local=True)),
             ("changing", edits(lib, ".", args.edits, changing=True))]
    if args.libdir:
        for name, arm in [("csv", "parse"), ("number-to-words", "eng-us"),
                          ("bits", "and"), ("list", "append")]:
            data = (args.libdir / (name + ".hoon")).read_bytes()
            cases.append((name, edits(cord(data), arm, args.edits)))
    for name, src in cases:
        check(args, name, src, 0 if args.verify else args.pairs)


if __name__ == "__main__":
    main()
