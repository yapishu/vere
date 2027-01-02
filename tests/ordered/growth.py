"""Check a completed history replay and emit counts and sizes only."""
import argparse
import csv
import json
from pathlib import Path
import re
import statistics

DAY = 86400


def distribution(values):
    ordered = sorted(values)
    result = {"total": sum(values), "mean": round(statistics.mean(values), 2)}
    for p in (50, 90, 95, 99, 99.9, 100):
        result["p" + str(p)] = ordered[int((len(ordered)-1) * p / 100)]
    return result


def analyze(path, log, expected=None):
    with path.open() as stream:
        data = csv.reader(stream)
        if next(data) != "event,seconds,checked,cells,atoms,atom_bytes,fresh,plain_take,cache_take".split(","):
            raise ValueError("unknown history format")
        rows = [tuple(map(int, row)) for row in data]
    if not rows or (expected and len(rows) != expected):
        raise ValueError("unexpected event count")
    seconds, core, arena, fresh, taken, payload = [], [], [], [], [], []
    for i, (event, sec, checked, cells, atoms, size, new, plain, cache) in enumerate(rows):
        if event != rows[0][0] + i or checked != 1:
            raise ValueError("missing event or state check")
        if sec < (seconds[-1] if i else 0) or (not i and sec):
            raise ValueError("invalid relative time")
        if new > min(16*cells + size, plain + cache) or size < 16*atoms:
            raise ValueError("inconsistent copy counts")
        seconds.append(sec)
        fresh.append(new)
        taken.append(plain + cache)
        core.append(16*cells + size)
        payload.append(size - 12*atoms)
        arena.append(12*cells + size - 4*atoms + 8)
    text = log.read_text(errors="replace")
    if "playback complete" not in text or "mug mismatch" in text:
        raise ValueError("incomplete or divergent replay")
    cells, atoms, size = map(int, re.search(
        r"history: initial cells=(\d+) atoms=(\d+) atom_bytes=(\d+)", text).groups())
    base = 12*cells + size - 4*atoms
    exact = {int(i) for i in re.findall(r"history: exact comparison at (\d+) passed", text)}
    if exact != set(range(0, len(rows), 65536)) | {len(rows)}:
        raise ValueError("missing full comparison")
    live = {int(n): int(size) for n, size in re.findall(
        r"history: roots=(\d+) live_bytes=(\d+)", text)}
    if live[len(rows)+1] != base + sum(arena) - len(rows)*8:
        raise ValueError("retained bytes disagree with append counts")
    if list(sorted(live.values())) != [live[n] for n in sorted(live)]:
        raise ValueError("retaining fewer versions increases size")
    out = dict(events=len(rows), exact_comparisons=sorted(exact),
               base_object_bytes=base, live_object_bytes_by_roots=live,
               elapsed_seconds=seconds[-1], gross_take_bytes=distribution(taken),
               fresh_core_bytes=distribution(fresh), core_bytes=distribution(core),
               history_bytes=distribution(arena), atom_payload_bytes=distribution(payload))
    top = max(1, len(arena) // 100)
    out["top_one_pct_share"] = round(sum(sorted(arena)[-top:]) / sum(arena), 6)
    if seconds[-1] >= DAY:
        buckets = [0] * (1 + seconds[-1] // DAY)
        first = total = peak = max_events = 0
        for last, (t, b) in enumerate(zip(seconds, arena)):
            buckets[t // DAY] += b
            total += b
            while seconds[first] <= t - DAY:
                total -= arena[first]
                first += 1
            peak = max(peak, total)
            max_events = max(max_events, last + 1 - first)
        gaps = [b-a for a, b in zip(seconds, seconds[1:])]
        stop = next((i for i, gap in enumerate(gaps) if gap >= DAY), len(seconds)-1)
        prefix = buckets[:seconds[stop] // DAY]
        out["days"] = dict(elapsed_mean_bytes=sum(arena)*DAY//seconds[-1],
                           longest_gap_seconds=max(gaps), complete_days_before_gap=len(prefix),
                           median_before_gap_bytes=statistics.median(prefix) if prefix else None,
                           busiest_rolling_bytes=peak, busiest_rolling_events=max_events,
                           at_18000_events_bytes=sum(arena)*18000//len(arena))
    return out


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("csv", type=Path)
    p.add_argument("log", type=Path)
    p.add_argument("--events", type=int)
    args = p.parse_args()
    print(json.dumps(analyze(args.csv, args.log, args.events), indent=2))
