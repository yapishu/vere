"""Summarize an offline PACK_ATOMS trace without exposing atom contents."""
from pathlib import Path
import sys


def allocation(size):
    if size <= 8192:
        return max(16, 1 << (size - 1).bit_length())
    return (size + 16383) // 16384 * 16384


def report(rows, threshold, mask):
    selected = [row for row in rows if row[0] >= threshold and not row[3] & mask]
    groups = {}
    raw = allocated = packed = expansion = duplicate = duplicate_bytes = 0
    smaller = warm = page_expansion = 0
    for size, compressed, group, access in selected:
        current = allocation(12 + size)
        cost = min(current, allocation(16 + compressed))
        raw += size
        allocated += current
        packed += cost
        if group in groups:
            duplicate += 1
            duplicate_bytes += current
            assert groups[group] == cost
        groups[group] = cost
        if cost < current:
            smaller += 1
            if access & 4:
                warm += 1
                expansion += current - cost
            if access & 12:
                page_expansion += current - cost
    print(f"min={threshold} mask={mask} count={len(selected)} raw={raw} "
          f"allocated={allocated} duplicates={duplicate} dedup_saving={duplicate_bytes} "
          f"smaller={smaller} packed={packed} saved={allocated-packed} "
          f"combined_saving={allocated-sum(groups.values())} "
          f"warm={warm} expansion={expansion} page_expansion={page_expansion}")


if __name__ == "__main__":
    rows = [tuple(map(int, line.split())) for line in Path(sys.argv[1]).read_text().splitlines()]
    for threshold in (1024, 4096, 16384, 65536, 1048576):
        for mask in (0, 1, 3):
            report(rows, threshold, mask)
