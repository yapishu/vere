#!/usr/bin/env python3
"""Screen completed mint calls for potential reuse. No cache decisions in Vere."""

import argparse
from collections import Counter, defaultdict, deque, namedtuple
from pathlib import Path
from statistics import median

Call = namedtuple("Call", "start end hit ns jets vet sut gol gen bat product typ "
                         "formula tag route base axis shape mask fields")


def parse(path):
    rows = []
    complete = False
    with path.open("rb") as log:
        for line in log:
            if b"mug mismatch" in line:
                raise ValueError("replay mismatch")
            complete |= b"playback complete" in line
            _, sep, data = line.partition(b"mint-view ")
            if sep:
                w = data.split()
                if len(w) != 35:
                    raise ValueError(f"bad mint row {data[:70]!r}")
                rows.append(Call(*map(int, w[:5]), *(int(x, 16) for x in w[5:14]),
                                 int(w[14]), int(w[15], 16), int(w[16]),
                                 int(w[17], 16), int(w[18], 16), tuple(w[19:])))
    if not complete or not rows:
        raise ValueError("need a completed replay with mint traces")
    rows.sort(key=lambda r: r.start)
    for i, r in enumerate(rows, 1):
        if i != r.start or not i <= r.end <= len(rows):
            raise ValueError(f"missing calls or bad interval at {i}")
    return rows


def context(r):
    return r.vet, r.gol, r.gen, r.bat


def region(r):
    return (context(r), r.shape, r.mask,
            tuple(x for i, x in enumerate(r.fields) if r.mask & (1 << i)))


def matches(old, new):
    # Only the stored mask may be used at lookup.
    return all(a == b or not (old.mask & (1 << i))
               for i, (a, b) in enumerate(zip(old.fields, new.fields)))


def relocate(rows):
    products = {(context(r), r.sut): r for r in rows}
    counts = defaultdict(Counter)
    for r in products.values():
        if not r.route:
            continue
        prev = products.get((context(r), r.base))
        if prev is None:
            continue
        c = counts[r.route]
        c["pairs"] += 1
        c["same-product"] += int(prev.product == r.product)
        c["same-type"] += int(prev.typ == r.typ)
        if prev.axis and r.axis:
            c["slot-pairs"] += 1
            expected = prev.axis
            if r.route == 3:
                expected += 1 << prev.axis.bit_length()
            if expected == r.axis:
                c["rebased"] += 1
                if prev.typ == r.typ:
                    c["rebased-and-same-type"] += 1
    for route in (1, 3):
        print("route", route, dict(counts[route]))


def screen(rows, limit):
    # Install completed misses only. An ancestor is unavailable to its children.
    active, exact, seen = [], set(), set()
    products = set()
    buckets = defaultdict(lambda: deque(maxlen=limit))
    totals, through, time = Counter(), Counter(), Counter()

    def record(name, r):
        totals[name] += 1
        if r.start > through[name]:
            time[name] += r.ns
            through[name] = r.end

    for r in rows:
        while active and active[-1].end < r.start:
            old = active.pop()
            key = context(old)
            exact.add((key, old.sut))
            seen.add(key)
            products.add((key, old.product, old.typ, old.formula))
            buckets[key, old.shape].appendleft(old)
        if r.hit:
            continue
        if active and r.end > active[-1].end:
            raise ValueError(f"crossing intervals at {r.start}")
        active.append(r)
        record("miss", r)
        key = context(r)
        if (key, r.sut) in exact:
            record("exact", r)
            continue
        if key not in seen:
            continue
        record("ignore-sut", r)
        # A hindsight ceiling for reusing a constant result. It cannot
        # decide a hit before the body runs.
        if (key, r.product, r.typ, r.formula) in products:
            record("oracle", r)
        for old in buckets[key, r.shape]:
            if matches(old, r):
                record("extra-mask", r)
                same = (r.typ, r.formula, r.product) == (old.typ, old.formula, old.product)
                record("same-result" if same else "wrong-result", r)
                if not old.jets:
                    record("jet-free-same" if same else "jet-free-wrong", r)
                break

    for name in ("miss", "exact", "ignore-sut", "oracle", "extra-mask", "same-result",
                 "wrong-result", "jet-free-same", "jet-free-wrong"):
        print(f"{name:16} {totals[name]:7}  {time[name] / 1e9:10.6f} s")


def stats(rows):
    misses = [r for r in rows if not r.hit]
    print("calls", len(rows), "stock hits", len(rows) - len(misses))
    print("misses with nested jet attempts", sum(r.jets > 0 for r in misses))
    print("median fraction of frontier touched",
          median(r.mask.bit_count() / sum(x != b"0" for x in r.fields) for r in misses))
    groups = defaultdict(list)
    for r in misses:
        groups[r.tag].append(r)
    print("syntax  misses  inputs  masks  products  types  formulas")
    for tag, group in [(None, misses), *sorted(groups.items(), key=lambda x: -len(x[1]))[:12]]:
        name = "all" if tag is None else repr(tag.to_bytes(4, "little").rstrip(b"\0"))
        print(name, len(group), len({(context(r), r.sut) for r in group}),
              len({region(r) for r in group}), len({r.product for r in group}),
              len({r.typ for r in group}), len({r.formula for r in group}))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--limit", type=int, default=8)
    args = parser.parse_args()
    if args.limit < 1:
        parser.error("--limit must be positive")
    calls = parse(args.log)
    stats(calls)
    screen(calls, args.limit)
    relocate(calls)
