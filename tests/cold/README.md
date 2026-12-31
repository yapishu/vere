# Packing cold Arvo cells

See [cold starts and demand paging](demand.md) for the cost of
opening packed and melded checkpoints under memory pressure.
See [resident memory and replay time](resident.md) for the runtime
experiment, including cold atoms. The estimates below describe the
standalone cell layout solvers.

On one used pier, **437.53 MB of 668.28 MB** of allocated heap
(65.5%) sits on 4 KiB pages with no access over 24 hours of replay.
The first window covers 18,296 events. The next 17,882 events test
the same selection over a second day. The probe uses event time,
checks the event mugs supplied by the log and excludes startup.
These are decimal MB.

The layout model packs only cells reachable from the starting Arvo
core. A shared cell must start a block. Each block fits up to 31
cells, a 16-byte header including a breadth-first shape bitmap and
one word per leaf. Single cells cost 16 bytes. A bottom-up dynamic
program minimizes bytes plus 0.5 bytes per block visited, with one
lookup per eligible cell from its component root. The solver prices
each allocation at the next power of two, matching palloc size
classes. It discards child cost rows as it consumes them.

| Selection | Cells | Plain MB | Packed MB | Heap saving | Cells touched next day | Expansion MB |
|---|---:|---:|---:|---:|---:|---:|
| Untouched pages and slots | 7,973,921 | 127.58 | 57.83 | 10.4% | 61,971 | 1.33 |
| Untouched slots | 15,007,230 | 240.12 | 108.95 | 19.6% | 158,954 | 3.37 |

A slot counts as touched when a loom address conversion refers to
its 16-byte range, including reference count traffic. Conversions
can overcount reads and miss access through a cached pointer.
Page protection independently records loads and stores, including
unrelated cells in the same page. The allocator's initial free lists
and unused slots are excluded from the page byte totals. The slot
estimate is optimistic. Expansion charges the full difference for
every smaller block with a slot touch on day two, once per block.
It does not simulate edits or changes to sharing.

For the slot selection, rounding to 16 bytes gives 102.37 MB.
Optimizing only bytes with palloc gives 99.11 MB. The balanced
palloc run takes 1.72 s and peaks at 1,002,232 KiB including graph
and scratch on an i7-12700K. This peak alone exceeds the live heap.
The streaming model emits each completed component and recycles the
decision buffer. It uses 4,046,848 bytes of vector capacity plus
2,050,752 bytes of marks on this graph. The mapped input is 250.3
MiB. These solver runs discard output after checking each block.

| Selection | Solver | Peak KiB | Seconds | Packed MB | Forced cuts |
|---|---|---:|---:|---:|---:|
| Untouched slots | Full | 1,001,912 | 1.76 | 108.95 | 0 |
| Untouched slots | Stream | 266,420 | 1.79 | 105.21 | 10,213 |
| Untouched pages and slots | Full | 1,000,092 | 1.08 | 57.83 | 0 |
| Untouched pages and slots | Stream | 266,656 | 0.93 | 54.19 | 7,852 |

The full solver optimizes a weighted objective. Forced cuts reset
the lookup origin for each new component, so smaller output does
not establish a better optimum. The mean hop counts across these
components are not comparable. Each time is one observation.
The default emission target is 16,384 decisions with 4,096 frames.
Small pending subtrees can accumulate below the 256-cell emission
threshold. A separate hard bound on frames plus decisions is the
larger of four times the target and the maximum stack depth.

This is a capacity estimate. It excludes allocator page metadata,
fragmentation, side tables, lookup overhead and conversion costs.
Indirect atoms alone account for 254.49 MB of core payload including
their headers. They stay unchanged. The model checks every decoded
edge with opaque atom slots. It does not change the runtime noun
format or establish RSS or latency gains. An implementation needs
a way to expose interior cells to callers and handle refcounts,
mugs, sharing, mutation and snapshot traversal.

## Reproduce

Use Linux x86-64, 4 KiB pages, Zig 0.15.2 and 32-bit nouns. Use a
**disposable offline copy** of an epoch with an image and at least
48 hours of events. The probe takes over page faults, disables normal
dirty tracking for the measured pages and exits without saving.
Keep the graph and logs private. Set OUT to a fresh absolute directory
and COPY to the copy. The replay uses the epoch image, skips version
rollover with -y and retains event mug checks.

```sh
set -e
git apply tests/cold/replay.patch
cp tests/cold/atoms.h pkg/vere/pack-atoms.h
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$OUT/build"
git apply -R tests/cold/replay.patch
unlink pkg/vere/pack-atoms.h
PACK_ATOMS="$OUT/atoms" PACK_TRACE="$OUT/graph" "$OUT/build/x86_64-linux-musl/urbit" play -fy --no-demand --loom 32 "$COPY"
python3 tests/cold/atoms.py "$OUT/atoms"
g++ -std=c++17 -O3 tests/cold/blocks.cpp -o "$OUT/blocks"
python3 tests/cold/check.py "$OUT/blocks"
"$OUT/blocks" "$OUT/graph" 3 1 1
"$OUT/blocks" "$OUT/graph" 1 1 1
g++ -std=c++17 -O3 tests/cold/stream.cpp -o "$OUT/stream"
python3 tests/cold/check.py "$OUT/stream" 2>"$OUT/check.log"
python3 tests/cold/limits.py "$OUT/stream"
/usr/bin/time -f '%e s %M KiB' "$OUT/stream" "$OUT/graph" 3 1 1
/usr/bin/time -f '%e s %M KiB' "$OUT/stream" "$OUT/graph" 1 1 1
```

The graph consists of four native 32-bit words per node, in postorder.
The access mask selects exclusion bits (1 and 2 for slot and page on
day one, 4 and 8 on day two). Then come the reference count, head and
tail cell IDs, with -1 for atoms. The final two program arguments
select palloc rounding and twice the hop penalty. The small-forest
test enumerates every cut and checks the resulting size and block
count against the optimal choices.
