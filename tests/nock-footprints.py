#!/usr/bin/env python3
"""Summarize access and value changes by axis on an instrumented replay."""

from collections import Counter
from pathlib import Path
import re
import sys

log = Path(sys.argv[1]).read_bytes()
if b"playback complete" not in log or b"mug mismatch" in log:
    raise ValueError("need a successful replay")
reads, writes, events = [], [], []
for event, axes in re.findall(rb"footprint (\d+)((?: \d+[rbw])+)", log):
    events.append(int(event))
    reads.append({int(a[:-1]) for a in axes.split() if a[-1:] in (b'r', b'b')})
    writes.append({int(a[:-1]) for a in axes.split() if a[-1:] in (b'w', b'b')})
if len(events) < 2 or events != list(range(events[0], events[-1] + 1)):
    raise ValueError("need consecutive pokes")

print("events", events[0], events[-1])
freq = Counter(a for r in reads for a in r)
changed = Counter(a for w in writes for a in w)
stable = sorted(a for a in freq if freq[a] * 2 >= len(events) and not changed[a])
print("distinct observed", len(freq), "distinct changed", len(changed))
print("observed in >= half and never changed", len(stable), stable[:12])
print("frequent changes", sorted(changed.items(), key=lambda p: (-p[1], -p[0].bit_length()))[:12])
print("depth, adjacent write/write overlaps, write/read overlaps")
for depth in (6, 10, 12, 14, 16):
    def overlaps(next_sets):
        return sum(any(a.bit_length() == depth + 1 for a in old & new)
                   for old, new in zip(writes, next_sets[1:]))
    print(depth, overlaps(writes), overlaps(reads))
