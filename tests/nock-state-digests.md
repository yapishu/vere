# Sparse columns for changing Arvo state

This replay experiment computes a SHA-256 name for the saved kernel
root at each event. It preserves the encoding of the dense column on
`research/nock-state-digests`. The sparse column saves about 368 MiB
of peak memory on the test log. An ordinary Vere build has no probe.

## What a column stores

An atom contributes SHA-256 of byte 0 followed by its minimal
little-endian bytes. A cell contributes SHA-256 of byte 1 followed
by the 32-byte head and tail digests, in that order.

An iterative postorder walk returns a value and a count of uncovered
cells. A cached child contributes zero uncovered cells. A newly visited
cell contributes one plus the two child counts. The walker stores a
result when the count reaches `U3_DIGEST_GAP` and resets the count to
zero. The default threshold is eight. At threshold one it stores every
boxed result. Larger thresholds still cache indirect atoms of 64 bytes
or more. It also keeps a 65,536-slot scratch table for the current walk,
keyed by noun and generation. Each scratch hit returns the original
count so that sharing within a walk leaves placement unchanged.

A 64-bit bitmap indexes a packed vector of results per 64 home
allocation units. A popcount gives the rank within the vector. Release
removes the corresponding entry. Ream, sweep, compaction and replay
completion discard the table. No cache owns a noun reference. A column
fixes two pure C callbacks and an atom argument for the cache lifetime.
Results are fixed-width data. The Nock test checks isolation using a
second fold that counts occurrences of a chosen atom, including repeated
paths through a shared node. Arbitrary Nock, effects and noun-valued
results are outside this experiment.

## Measurements

Zig 0.15.2, x86-64 Linux musl, ReleaseFast without LTO, 32-bit nouns on
an i7-12700K. Runs on CPU 12 use fresh copies of one frozen fake ~zod
checkpoint at event 16 and play through 143. Other validation jobs run
on separate cores. Timings include the full replay. The stock and dense
series alternate order. The sparse series runs separately.

| Build | Wall seconds across three trials | Median peak RSS, KiB | Extra MiB over stock |
|---|---|---:|---:|
| Stock develop b1a32152f3 | 6.79, 6.56, 6.30 | 1,028,104 | 0 |
| Dense SHA-256 000fe4022f | 10.68, 10.74, 11.77 | 1,481,592 | 442.9 |
| Sparse SHA-256, gap 8 | 11.33, 10.82, 10.46 | 1,104,376 | 74.5 |

At gap eight, extra peak RSS falls by 83%. Wall times are close to
dense replay. The dense probe inserts 8,730,767 values across 128
roots. The sparse probe inserts 1,488,194. Insertions count retained
values. They exclude recomputations inside gaps. The median of the
three median walk times rises from 34 to 72 microseconds. The median
total time inside the walker falls from 4.18 to 3.85 seconds, including
the large initial roots. These walk timers exclude release hooks and
teardown.

All three runs agree at every root with six disjoint reference replays
using the dense implementation and empty caches. The event-143 root
digest is `1d528ccaafcf4372959f81c7cb4be39a360d8cd085f860cf2979e9f965333386`.
Stock `cram --yolo` produces byte-identical rocks from trial one and
stock replay. The Nock, jets and soft tests pass with both noun widths.

## Reproduction

Use a disposable copy per invocation. The log's epoch file
`.urb/log/0i0/data.mdb` has SHA-256
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`.
This fixture is external. Any comparable checkpoint with a sequential
poke workload can exercise the same comparison.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_STATE_DIGEST -p "$out"
bin="$out/x86_64-linux-musl/urbit"
cp -a "$seed16" "$out/inc"
cp -a "$seed16" "$out/ref"
"$bin" play -y -n 143 "$out/inc" >"$out/inc.log" 2>&1
U3_DIGEST_GAP=1 U3_DIGEST_FRESH=0/1 "$bin" play -y -n 143 "$out/ref" >"$out/ref.log" 2>&1
python3 tests/check-state-digests.py "$out/inc.log" "$out/ref.log"
```

For parallel verification, use one fresh copy per remainder and set
`U3_DIGEST_FRESH` to `0/6` through `5/6`. Each process hashes only its
assigned roots with an empty cache. Pass all six reference logs to
the checker. A missing event, duplicate root, mug mismatch or
difference in digest fails the comparison.
