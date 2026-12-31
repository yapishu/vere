#!/usr/bin/env python3
"""Compare three Vere builds on branching Nock calls. Pin the driver to one CPU."""

import argparse
import itertools
import json
import resource
import tempfile
import statistics
import subprocess
import time
from pathlib import Path

# The three different leaves require real set unions. Each generation
# allocates three branches and references the previous generation twice.
SHARED = """\
=/  a=stencil  [%full (sy ~[/one])]
=/  b=stencil  [%full (sy ~[/two])]
=/  c=stencil  [%full (sy ~[/three])]
=/  n=@  22
|-
?:  =(0 n)  ~(tap in (squash:musk a))
$(a [%half a b], b [%half b c], c [%half c a], n (dec n))
"""

TREE = """\
=/  gen
  |=  n=@
  ^-  stencil
  ?:  =(0 n)  [%full ~]
  [%half $(n (dec n)) $(n (dec n))]
(squash:musk (gen 18))
"""

# Both walks use the same battery and shared sample in one evaluation.
CONTEXT = """\
=/  walk
  |=  ctx=@ud
  |=  tyn=stencil
  ^-  @ud
  ?.  ?=([%half *] tyn)  ctx
  =/  x  $(tyn left.tyn)
  =/  y  $(tyn rite.tyn)
  ?:  =(x y)  x
  !!
=/  a=stencil  [%full ~]
=/  n=@  10
|-
?:  =(0 n)  [((walk 123) a) ((walk 456) a)]
$(a [%half a a], n (dec n))
"""

LAZY = """\
=/  resolve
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


def evaluate(binary, source):
    with tempfile.TemporaryFile() as timing:
        before = resource.getrusage(resource.RUSAGE_CHILDREN)
        start = time.monotonic()
        run = subprocess.run(
            ["/usr/bin/time", "-o", f"/dev/fd/{timing.fileno()}", "-f", "%M", binary, "eval"],
            input=source.encode(), capture_output=True, pass_fds=(timing.fileno(),),
            timeout=90, check=True,
        )
        elapsed = time.monotonic() - start
        after = resource.getrusage(resource.RUSAGE_CHILDREN)
        cpu = after.ru_utime + after.ru_stime - before.ru_utime - before.ru_stime
        timing.seek(0)
        return (run.stdout, run.stderr), dict(wall=elapsed, cpu=cpu, rss_kib=int(timing.read()))


def compare(binaries, name, source, runs, counters):
    samples = []
    reference = None
    orders = list(itertools.permutations(binaries))
    for i in range(-1, runs):
        row = {}
        for label in orders[i % len(orders)]:
            output, row[label] = evaluate(binaries[label], source)
            if reference is None:
                reference = output
            if output != reference:
                raise ValueError(f"{name} changed product, error or hints in {label}")
        if i >= 0:
            samples.append(row)
    out, err = reference
    if name == "bail":
        if b"eval: bail: %exit" not in err:
            raise ValueError("expected %exit")
    elif not out or b"eval: bail:" in err:
        raise ValueError(f"{name} failed: {out!r} {err[-200:]!r}")
    if name == "context" and b"[123 456]" not in out:
        raise ValueError("expected distinct results")
    if name == "hints" and err.count(b"%forced") != 256:
        raise ValueError("expected one hint per leaf")
    if name == "shared" and not all(word in out for word in (b"one", b"two", b"three")):
        raise ValueError("expected all three blocks")
    if counters:
        (test_out, test_err), _ = evaluate(counters, source)
        lines = test_err.splitlines(keepends=True)
        stats = [line for line in lines if line.startswith(b"fold batches=")]
        if (test_out, b"".join(line for line in lines if line not in stats)) != reference:
            raise ValueError(f"{name} changed output under counters")
        if bool(stats) != (name in ("shared", "tree", "uneven")):
            raise ValueError(f"{name} unexpected batch eligibility")
        if name == "shared" and b"duplicates=0 " in stats[-1]:
            raise ValueError("expected duplicate addresses")
        if name == "tree" and not any(b"last-width=1024" in row for row in stats):
            raise ValueError("expected a full frontier")
    median = {b: {key: statistics.median(row[b][key] for row in samples)
                  for key in ("wall", "cpu", "rss_kib")} for b in binaries}
    print(json.dumps(dict(case=name, median=median, runs=samples)), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("stock", "memo", "batch"):
        parser.add_argument(name, type=Path)
    parser.add_argument("--runs", type=int, default=6)
    parser.add_argument("--counters", type=Path, help="extra binary with U3_SIDEWAYS_STATS")
    args = vars(parser.parse_args())
    counters = args.pop("counters")
    runs = args.pop("runs")
    if runs < 1:
        parser.error("need at least one run")
    for name, source in [
        ("hints", LAZY),
        ("bail", LAZY.replace("[~ x]", "!!")),
        ("context", CONTEXT),
        ("uneven", SHARED.replace("[%half c a]", "[%half b [%half a [%full ~]]]").replace("22", "13")),
        ("large-sets", SHARED.replace("~[/one]", "~[/one /four]").replace("22", "11")),
        ("shared", SHARED),
        ("tree", TREE),
        ("list", "(roll (gulf 1 500.000) add)\n"),
    ]:
        count = runs if name in ("shared", "tree", "list") else 1
        compare(args, name, source, count, counters)


if __name__ == "__main__":
    main()
