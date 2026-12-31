#!/usr/bin/env python3
"""Summarize U3_SIDEWAYS logs or emit a Hoon profile input on stdout."""

import argparse
import json
from pathlib import Path
import re
import statistics

ARMS = {"bits": "and", "csv": "parse", "list": "append", "number-to-words": "eng-us"}


def compile_input(path):
    atom = path.read_bytes()[::-1].hex().lstrip("0")
    value = ".".join(atom[max(0, i - 4):i] for i in reversed(range(len(atom), 0, -4)))
    return f"""=/  typ  p:!>(.)
=/  lib  (ream 0x{value})
=/  use  (ream '{ARMS[path.stem]}')
=/  run
  |=  i=@ud
  =/  gen=hoon  [%tsgr lib [use %sand %ud i]]
  (~(mule vi |) |.((~(mint ut typ) %noun gen)))
=/  work
  |.
  =/  i=@ud  32
  =/  sum=@  0
  |-
  ?:  =(i 0)  sum
  =/  res  (run i)
  ?>  ?=(%& -.res)
  $(i (dec i), sum (add sum (mug p.res)))
(mule work)
"""


def shared(depth):
    return f"""=/  a=stencil  [%full (sy ~[/one])]
=/  b=stencil  [%full (sy ~[/two])]
=/  c=stencil  [%full (sy ~[/three])]
=/  n=@  {depth}
|-
?:  =(0 n)  ~(tap in (squash:musk a))
$(a [%half a b], b [%half b c], c [%half c a], n (dec n))
"""


def records(paths, kind):
    rows = []
    for path in paths:
        row = None
        with path.open(errors="replace") as stream:
            for line in stream:
                match = re.search(r"width (play|eval|peek) (event=.*)", line)
                change = re.search(r"width-change (event=.*)", line)
                if match and match[1] == kind:
                    fields = dict(item.split("=") for item in match[2].split())
                    bins = [[int(x) for x in fields.pop(f"w{1 << i}").split(",")]
                            for i in range(6)]
                    row = {k: int(v) for k, v in fields.items()}
                    row.update(vm_ns=sum(b[2] for b in bins),
                               covered_ops=sum(b[3] for b in bins),
                               wide_ns=sum(b[2] for b in bins[4:]),
                               plain_ns=sum(b[4] for b in bins[4:]),
                               wide_ops=sum(b[3] for b in bins[4:]),
                               wide_calls=sum(b[1] for b in bins[4:]))
                    rows.append(row)
                if change and kind == "play":
                    values = dict(item.split("=") for item in change[1].split())
                    if row is None or row["event"] != int(values["event"]):
                        raise ValueError(f"unmatched change in {path}")
                    card = int(values["tag"], 16).to_bytes(4, "little").rstrip(b"\0")
                    row.update(card=card.decode("ascii", "replace"),
                               cells=int(values["cells"]), capped=int(values["capped"]))
                    row = None
    return rows


def report(rows):
    def total(field):
        return sum(row[field] for row in rows)

    def pct(n, d):
        return round(100 * total(n) / d, 4) if d else None

    elapsed = total("elapsed")
    report = dict(samples=len(rows), max_width=max(row["max"] for row in rows),
                  elapsed_ns=elapsed, splits=total("splits"),
                  instructions=total("instructions"), wide_calls=total("wide_calls"),
                  wide_pct=pct("wide_ns", elapsed), plain_pct=pct("plain_ns", elapsed),
                  native_pct=pct("native", elapsed),
                  wide_accounted_pct=pct("wide_ns", total("vm_ns") + total("native")),
                  wide_ops_pct=pct("wide_ops", total("instructions")),
                  coverage_pct=pct("covered_ops", total("instructions")))
    ratios = []
    for r in rows:
        if r.get("cells") and not r["capped"]:
            ratios.append(dict(event=r["event"], card=r["card"], cells=r["cells"],
                               ops=r["instructions"], ratio=r["instructions"] / r["cells"]))
    if ratios:
        report.update(usable_events=len(ratios),
                      median_ops_per_cell=statistics.median(x["ratio"] for x in ratios),
                      outliers=sorted(ratios, key=lambda x: x["ratio"], reverse=True)[:5])
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--compile", type=Path, metavar="LIB.hoon")
    group.add_argument("--shared", type=int, metavar="DEPTH")
    group.add_argument("--kind", choices=("play", "eval", "peek"))
    parser.add_argument("--events", action="store_true", help="emit individual records")
    parser.add_argument("logs", type=Path, nargs="*")
    args = parser.parse_args()
    if args.compile:
        if args.compile.stem not in ARMS:
            parser.error("choose a library from " + ", ".join(ARMS))
        print(compile_input(args.compile))
    elif args.shared is not None:
        if args.shared < 0:
            parser.error("depth must be nonnegative")
        print(shared(args.shared), end="")
    else:
        rows = records(args.logs, args.kind)
        if not rows:
            parser.error("no matching records")
        print(json.dumps(rows if args.events else report(rows), indent=2))


if __name__ == "__main__":
    main()
