#!/usr/bin/env python3
"""Compare two Vere builds on branching Nock calls. Pin the driver to one CPU."""

import argparse
import json
import resource
import statistics
import subprocess
import time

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


def cpu():
    usage = resource.getrusage(resource.RUSAGE_CHILDREN)
    return usage.ru_utime + usage.ru_stime


def evaluate(binary, source):
    before = cpu()
    start = time.monotonic()
    run = subprocess.run([binary, "eval"], input=source.encode(), capture_output=True,
                         timeout=60, check=True)
    elapsed = time.monotonic() - start
    return (run.stdout, run.stderr), dict(cpu=cpu() - before, wall=elapsed)


def compare(binaries, name, source, pairs):
    reference = None
    samples = []
    for i in range(pairs + 1):
        pair = {}
        for label in (("base", "candidate") if i % 2 else ("candidate", "base")):
            output, pair[label] = evaluate(binaries[label], source)
            if reference is None:
                reference = output
            if output != reference:
                raise ValueError(f"{name} changed product, error or hint output")
        if i:
            samples.append(pair)

    out, err = reference
    if name == "bail":
        if b"eval: bail: %exit" not in err:
            raise ValueError("expected %exit")
    elif not out or b"eval: bail:" in err:
        raise ValueError(f"{name} failed: {out!r} {err[-200:]!r}")
    if name == "context" and b"[123 456]" not in out:
        raise ValueError("expected a separate result for each context")
    if name == "hints" and err.count(b"%forced") != 256:
        raise ValueError("expected one log message for every leaf")
    if name == "shared" and not all(word in out for word in (b"one", b"two", b"three")):
        raise ValueError("expected all three blocks")

    delta = [100 * (p["candidate"]["cpu"] / p["base"]["cpu"] - 1) for p in samples]
    print(json.dumps(dict(case=name, median_cpu_change_pct=statistics.median(delta),
                          pairs=samples)), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base")
    parser.add_argument("candidate")
    parser.add_argument("--pairs", type=int, default=6)
    args = parser.parse_args()
    if args.pairs < 1:
        parser.error("need at least one pair")
    for name, source in [
        ("hints", LAZY),
        ("bail", LAZY.replace("[~ x]", "!!")),
        ("context", CONTEXT),
        ("shared", SHARED),
        ("tree", TREE),
        ("list", "(roll (gulf 1 500.000) add)\n"),
    ]:
        compare(vars(args), name, source, args.pairs if name in ("shared", "tree", "list") else 1)


if __name__ == "__main__":
    main()
