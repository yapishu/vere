"""Aggregate 32-bit temporary cache traces without exporting noun data."""

import argparse
import json
from pathlib import Path
import struct


def summarize(directory):
    counts = [dict(stores=0, reused=0, hits=0, evictions=0, evicted_without_hit=0)
              for _ in range(4)]
    for path in directory.glob("*.toss"):
        live = {}
        with path.open("rb") as source:
            while data := source.read(12 * 65536):
                for kind, entry, cost in struct.iter_unpack("=III", data):
                    if kind == 1:
                        bucket = (cost >= 30) + (cost >= 100) + (cost >= 300)
                        counts[bucket]["stores"] += 1
                        live[entry] = (bucket, False)
                    elif kind == 2:
                        bucket, hit = live.pop(entry)
                        counts[bucket]["evictions"] += 1
                        counts[bucket]["evicted_without_hit"] += int(not hit)
                    elif kind == 3:
                        bucket, hit = live[entry]
                        counts[bucket]["hits"] += 1
                        if not hit:
                            live[entry] = (bucket, True)
                            counts[bucket]["reused"] += 1
                    else:
                        raise ValueError(kind)
    if not sum(row["stores"] for row in counts):
        raise ValueError("empty trace")
    return dict(zip(["0-29", "30-99", "100-299", "300+"], counts))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    args = parser.parse_args()
    print(json.dumps(summarize(args.directory), indent=2))
