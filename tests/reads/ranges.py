"""Measure overlap among long calls, separating FAST checks from registration work."""
import argparse
import filecmp
import json
from pathlib import Path

import numpy as np

from report import COLUMNS, parse

TAGS = ('wish', 'print', 'fast', 'spin', 'loop', 'other', 'mine')
ALL = (1 << len(TAGS)) - 1
FAST = 1 << TAGS.index('fast')
MINE = 1 << TAGS.index('mine')
BRAN = (1816443593, 811107421)
ROW = np.dtype([(name, '<u8') for name in
                ('start', 'end', 'code', 'subject', 'answer', 'label', 'flags')])
KEY = np.dtype([('code', '<u8'), ('subject', '<u8')])
LIMITS = (65536, 1048576, 16777216)


def keys(rows):
    # Both the program and the subject must match by value.
    result = np.empty(len(rows), dtype=KEY)
    result['code'], result['subject'] = rows['code'], rows['subject']
    return result


def outer(rows, selected):
    """In completion order, a later matching ancestor starts before this call ends."""
    i = np.flatnonzero(selected)
    if len(i) < 2:
        return i
    after = np.minimum.accumulate(rows['start'][i[::-1]])[::-1]
    keep = np.r_[rows['end'][i[:-1]] <= after[1:], True]
    i = i[keep]
    assert np.all(rows['end'][i[:-1]] <= rows['start'][i[1:]])
    return i


def collect(path, controls, memos=False):
    measured = parse(path)
    assert list(measured) == [tuple(x.split()) for x in (path / 'plan').read_text().splitlines()]
    data = [list(map(int, line.split()[1:])) for line in (path / 'log').read_text().splitlines()
            if line.startswith('RANGES ')]
    counts = {}
    minimum = 1024 if memos else LIMITS[0]
    with (path / ('memos.bin' if memos else 'ranges.bin')).open('rb') as f:
        for ((rev, agent), row), (n, *tags) in zip(measured.items(), data, strict=True):
            ref, check = controls[rev, agent]
            assert all(row[k] == ref[k] for k in COLUMNS[1:])
            jam = f'{rev}-{agent}.jam'
            if not filecmp.cmp(path / jam, check / jam, shallow=False):
                raise ValueError(f'output differs for {jam}')
            counts.setdefault(rev, [0, 0, dict.fromkeys(TAGS, 0)])
            tally = counts[rev]
            tally[0] += n
            tally[1] += row['ops']
            for name, value in zip(TAGS, tags, strict=True):
                tally[2][name] += value
        for rev, (n, ops, tags) in counts.items():
            rows = np.fromfile(f, dtype=ROW, count=n)
            assert len(rows) == n and np.all(rows['end'] >= rows['start'] + minimum)
            i = offset = 0
            for ((v, _), row), (m, *_) in zip(measured.items(), data, strict=True):
                if v != rev:
                    continue
                assert np.all(rows['end'][i:i+m] <= row['ops'])
                for col in ('start', 'end'):
                    rows[col][i:i+m] += offset
                offset += row['ops']
                i += m
            assert i == n and offset == ops and np.all(rows['end'][1:] >= rows['end'][:-1])
            assert tags['mine'] <= tags['fast'] and np.all(rows['flags'] <= ALL)
            yield rev, rows, dict(ops=ops, rows=n, events=tags)
        assert not f.read(1)


def select(cost, eligible, size):
    """Use only the baseline, resolving ties in the key order from np.unique."""
    ids = np.flatnonzero(eligible)
    selected = eligible.copy()
    if len(ids) > size:
        cutoff = np.partition(cost[ids], -size)[-size]
        selected = eligible & (cost > cutoff)
        rest = size - int(selected.sum())
        ties = np.flatnonzero(eligible & (cost == cutoff))
        selected[ties[:rest]] = True
    assert selected.sum() == min(len(ids), size)
    return selected


def index(rows, result, limits=LIMITS, memos=False):
    k, i, inv = np.unique(keys(rows), return_index=True, return_inverse=True)
    ans = rows['answer'][i]
    conflict = np.zeros(len(k), dtype=bool)
    conflict[inv[ans[inv] != rows['answer']]] = True
    flags = np.zeros(len(k), dtype=np.uint8)
    cost = np.zeros(len(k), dtype=np.uint64)
    # Conservative across all observed large occurrences of the same key.
    np.bitwise_or.at(flags, inv, rows['flags'].astype(np.uint8))
    np.maximum.at(cost, inv, rows['end'] - rows['start'])
    result.update(keys=len(k), conflicts=int(conflict.sum()),
                  eligible={limit: int((~conflict & (cost >= limit)).sum()) for limit in limits})
    tables = {}
    if memos:
        # Body mugs identify the two memo hints in +bran:ut. The match
        # still uses the formula, entire subject and checked result.
        safe = ~conflict & ((flags & (ALL ^ FAST)) == 0)
        labels = rows['label'][i] >> 32
        bran = safe & np.isin(labels, BRAN)
        tables['bran'] = bran
        for size in (256, 1024, 4096):
            tables[f'longest_{size}'] = select(cost, safe, size)
            tables[f'bran_{size}'] = select(cost, bran, size)
        result['selected'] = {name: int(mask.sum()) for name, mask in tables.items()}
    return k, ans, conflict, flags, cost, tables


def coverage(rows, ids, selected, total, details=False):
    i = outer(rows, selected)
    cost = rows['end'][i] - rows['start'][i]
    ops = int(cost.sum())
    assert 0 <= ops <= total
    result = dict(ops=ops, percent=round(ops * 100 / total, 4), calls=len(i))
    if details and ops:
        # Attribute disjoint hits to keys, then rank them retrospectively.
        _, inv = np.unique(ids[i], return_inverse=True)
        by_key = np.sort(np.bincount(inv, weights=cost))[::-1]
        ranked = np.cumsum(by_key)
        result['keys'] = len(ranked)
        for p in (50, 90):
            result[f'keys_for_{p}pct_of_covered'] = int(np.searchsorted(ranked, ops*p/100)) + 1
        tags, inv = np.unique(rows['label'][i], return_inverse=True)
        by_site = np.bincount(inv, weights=cost)
        result['leaders'] = [dict(mug=int(tags[j]) >> 32, axis=int(tags[j]) & 0xffffffff,
                                  ops=int(by_site[j])) for j in np.argsort(-by_site)[:6]]
    return result


def compare(rows, base, result, limits=LIMITS):
    old, ans, conflict, flags, cost, tables = base
    new = keys(rows)
    # Make a baseline with no long calls act as an empty index.
    if len(old):
        ids = np.minimum(np.searchsorted(old, new), len(old) - 1)
        found = (old[ids] == new) & ~conflict[ids]
    else:
        ids = np.zeros(len(new), dtype=int)
        found = np.zeros(len(new), dtype=bool)
        ans = flags = cost = np.zeros(1, dtype=np.uint64)
        tables = {name: np.zeros(1, dtype=bool) for name in tables}
    hit = found & (ans[ids] == rows['answer'])
    result.update(matching_inputs=int(found.sum()), differing_outputs=int((found & ~hit).sum()))
    # Flag bit 2 is a FAST opcode. Bit 6 fires only in the registration path.
    masks = dict(no_tags=0, cached_fast=FAST, any_fast=FAST | MINE, unrestricted=ALL)
    observed = flags[ids] | rows['flags']
    lengths = rows['end'] - rows['start']
    if tables:
        clean = hit & ((observed & (ALL ^ FAST)) == 0)
        result['selected'] = {
            name: coverage(rows, ids, clean & mask[ids], result['ops'])
            for name, mask in tables.items()
        }
    result['cover'] = {}
    for limit in limits:
        eligible = hit & (cost[ids] >= limit) & (lengths >= limit)
        result['cover'][limit] = {
            name: coverage(rows, ids, eligible & ((observed & (ALL ^ allowed)) == 0),
                           result['ops'], name == 'cached_fast')
            for name, allowed in masks.items()
        }


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('ranges', type=Path)
    p.add_argument('control', nargs='+', type=Path)
    p.add_argument('--memos', action='store_true', help='analyze temporary memo misses')
    args = p.parse_args()
    controls = {k: (row, path) for path in args.control for k, row in parse(path).items()}
    results = {}
    limits = (1024, *LIMITS) if args.memos else LIMITS
    base = None
    for rev, rows, result in collect(args.ranges, controls, args.memos):
        if base is None:
            base = index(rows, result, limits, args.memos)
        else:
            compare(rows, base, result, limits)
        results[rev] = result
    print(json.dumps(results, indent=2))


if __name__ == '__main__':
    main()
