"""Find repeated large +bran memo misses in a single temporary cache lifetime."""
import argparse
import json
from pathlib import Path

import numpy as np

from ranges import ALL, BRAN, FAST, LIMITS, ROW, outer
from report import parse


def windows(path):
    rows = []
    size = None
    with (path / 'memos.bin').open('rb') as stream:
        for line in (path / 'log').read_text().splitlines():
            fields = line.split()
            if not fields:
                continue
            if fields[0] == 'WINDOW':
                rows.append(tuple(map(int, fields[1:])))
            if fields[0] == 'RANGES':
                size = int(fields[1])
            if fields[0] == 'READS':
                assert size is not None
                r = np.fromfile(stream, dtype=ROW, count=size)
                assert len(r) == size
                large = r[(r['end'] - r['start']) >= LIMITS[-1]]
                assert len(large) == len(rows)
                for row, (start, end, mug, *_rest) in zip(large, rows, strict=True):
                    assert (start, end, mug) == (row['start'], row['end'], row['label'] >> 32)
                yield fields[1], fields[2], large, rows
                rows, size = [], None
        assert not rows and size is None and not stream.read(1)


def analyze(path):
    measured = parse(path)
    assert list(measured) == [tuple(x.split()) for x in (path / 'plan').read_text().splitlines()]
    first = next(iter(measured))[0]
    seen = set()
    totals = {}
    for rev, agent, large, info in windows(path):
        keep = np.zeros(len(large), dtype=bool)
        keys = []
        for j, row in enumerate(large):
            key = tuple(int(row[name]) for name in ('code', 'subject', 'answer'))
            keys.append(key)
            if info[j][2] not in BRAN or int(row['flags']) & (ALL ^ FAST):
                continue
            if rev == first:
                seen.add(key)
            else:
                keep[j] = key in seen
        if rev == first:
            continue
        t = totals.setdefault(rev, dict(ops=0, calls=0, covered=0, repeats=0,
                                      repeated_ops=0, full=0, roads=set(), keys=set(), agents={}))
        t['ops'] += measured[rev, agent]['ops']
        # Count only non-overlapping matching computations. Never rely on
        # entries from a skipped inner call, another request or a sibling road.
        local = set()
        for j in outer(large, keep):
            start, end, mug, depth, epoch, size, _ = info[j]
            road = (agent, depth, epoch)
            t['roads'].add(road)
            t['keys'].add(keys[j])
            t['calls'] += 1
            t['covered'] += end - start
            t['full'] += int(size == 50000)
            t['agents'][agent] = t['agents'].get(agent, 0) + 1
            if (road, keys[j]) in local:
                t['repeats'] += 1
                t['repeated_ops'] += end - start
            local.add((road, keys[j]))
    for t in totals.values():
        t['roads'] = len(t['roads'])
        t['keys'] = len(t['keys'])
        assert 0 <= t['repeated_ops'] <= t['covered'] <= t['ops']
        for k in ('covered', 'repeated_ops'):
            t[k + '_pct'] = round(100 * t[k] / t['ops'], 4)
    return totals


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('memos', type=Path)
    print(json.dumps(analyze(cli.parse_args().memos), indent=2))
