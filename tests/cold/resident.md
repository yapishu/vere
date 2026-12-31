# Packing resident memory during replay

**Atom compression saves 145 MB after a second day of replay.** It
accounts for most of the 192 MB available by compressing both kinds
of pages. Shaped cell blocks add 29 MB for about 0.2 seconds of work.
The total process peak stays unchanged. The probe runs only on
disposable copies. See [results](#results) for timing and scope.

## Cold atoms

The [48-hour replay](README.md) starts with 668.28 MB of allocated
heap. Of 254.49 MB in indirect atoms including headers, 217.26 MB
is word-aligned payload in 3,224 atoms of at least 4 KiB. Of those,
3,205 remain untouched through day one by both slot and page tests.
Their 216.70 MB of payload compresses to 74.44 MB (2.91×) with zlib
level 1, one stream per atom. All 4,737 tested atoms of at least
1 KiB round-trip byte for byte.

| Day-one cold atoms | Count | Estimated allocated MB | After compression MB | Saving MB |
|---|---:|---:|---:|---:|
| At least 1 KiB | 4,571 | 240.81 | 87.87 | 152.94 |
| At least 4 KiB | 3,205 | 236.49 | 85.98 | 150.51 |
| At least 16 KiB | 1,594 | 216.66 | 79.08 | 137.58 |
| At least 64 KiB | 684 | 176.78 | 65.63 | 111.15 |

The atom model uses palloc size classes, a 12-byte plain header and
a 16-byte compressed header, retaining plain storage on ties or
expansion. The 4 KiB selection has 27 extra copies by exact byte
comparison, worth 0.39 MB by themselves or an additional 0.12 MB
after compression. Three of the 3,175 atoms with allocation savings
show slot activity on day two. Expanding them costs 94,208 bytes.
[Aggregate results](atoms.txt) include thresholds, masks, duplicate
counts and day-two expansion. The private probe records lengths,
duplicate group IDs and access flags. CRC32 selects candidates for
full comparisons. No payload or checksum is in that trace.

## Runtime experiment

The offline Linux probe classifies the starting Arvo core and arms
4 KiB memory protection for one day. At event 113,294 it packs
untouched pages in memory. An access restores the original bytes at
the original address, including refcounts, cached mugs and allocator
data. The measured replay covers the next 17,882 events to 131,176.
Both days follow event timestamps. Startup and final verification
are outside the timings.

* Atom pages intersect a starting atom of at least 4 KiB. Adjacent
  cold pages share a zlib level 1 stream up to 64 KiB. Shared page
  boundaries, padding and truncating an atom at a hot page all
  differ from the per-atom estimate.
* A cell page contains at least 192 starting core cells and lies
  outside the atom selection. The block encoder grows breadth-first
  trees of 3–31 cells inside a single page, splitting at shared
  children. It stores the shape, root refcount, every mug, one byte
  per original slot and the leaf words. Remaining slots stay intact.
  This restriction avoids forwarding references. It prevents the
  larger savings available to a free-placement layout.
* A comparison encodes the same dense cell pages directly with
  zlib level 1, one stream per page. The plain arm retains pages
  that fail to shrink in either encoder.

Each region is checked by decoding and comparing all bytes before
the probe protects and discards the source pages. The output area
reserves virtual address space equal to the starting heap span and
touches it incrementally. The probe keeps compressed bytes even
after the source is restored. The largest excess of output over
source bytes already discarded is 13,816 bytes in the atom and
combined runs. This counts overlap only. It excludes work buffers,
classification maps, allocator overhead and page rounding.

## Results

| Selection | RSS saved after packing | RSS saved after day two | Packing (s) | Day two (s) | Control day two (s) |
|---|---:|---:|---:|---:|---:|
| Atom pages | 145.0 | 145.0 (11.5%) | 2.54 | 66.83 | 66.39 |
| Shaped cell blocks | 35.8 | 29.4 (2.3%) | 0.20 | 67.33 | 67.17 |
| Atom pages and shaped blocks | 180.8 | 174.3 (13.8%) | 2.69 | 66.81 | 67.17 |
| Atom pages and deflated cell pages | 198.4 | 191.9 (15.2%) | 5.65 | 66.80 | 67.17 |

All sizes in this table are decimal MB. Deltas compare to the
concurrent mode 0 control. The atom pair uses its own control. The
other three cases run together with a second control. Each pair of
trials swaps physical performance cores on an i7-12700K. Jobs overlap
with each other and other host activity. Two repeats do not resolve
small throughput differences. These numbers reflect one pier and
one pair of days.

The packed atom regions occupy 75.07 MB for 220.36 MB of input.
The cell encoder packs 6,611,997 cells in 647,726 blocks. Its
118.09 MB of source pages occupy 82.20 MB with slots and mugs, or
64.60 MB with direct page compression. Day two restores 31 atom
pages and 1,544 cell pages when those selections are enabled. The
output arena retains all compressed bytes throughout. The high-water
RSS before and after packing is identical in every instrumented
repeat. Peak RSS for the process is about 1.28 GB, reached before
packing. A separate mode 8 run retains ordinary snapshot fault
handling and ends at 1,259.62 MB after 66.53 s of day-two replay.

[Trial records](resident.csv) give Linux RSS in KiB, sizes in bytes,
clock times in seconds and restored page counts. The second round
adds high-water readings bracketing packing. The first atom pair
uses the atom-only probe. Every trial checks supplied event mugs
and produces an identical final jam of the entire Arvo core.
The standalone codec test exercises 10,000 synthetic pages with
shuffled addresses, shared children and external pointers under
AddressSanitizer and UndefinedBehaviorSanitizer.

## Scope and reproduction

The patch is a **single-threaded offline experiment**. The fault hook uses
Linux memory protection and a preallocated inflater. Production use
needs a safe fault path, concurrency handling, snapshot dirty tracking
and a policy for reclaiming compressed copies. It also needs a test
under normal demand paging. The experiment requires eager loading,
bypasses normal dirty tracking on measured pages and refuses saves.
The memory reduction concerns resident bytes. It gives the loom no
additional addressable space. Restoring every page while retaining its
compressed copy would raise RSS. The final full restoration and jam
are verification steps outside the memory and timing window.

Use the same Linux and Zig setup as the [layout model](README.md)
and a fresh **disposable** epoch copy per mode. Apply only the
resident patch for this experiment. Set OUT to an absolute directory
and SOURCE to an offline copy with the starting image and both days
of history. Keep all logs, piers and jam files private. The protocol
expects 4 KiB system pages, 32-bit nouns and sufficient Linux map
count headroom for the protected regions.

```sh
set -e
umask 077
git apply tests/cold/resident.patch
cp tests/cold/cold.h tests/cold/cell-codec.h pkg/vere/
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$OUT/build"
git apply -R tests/cold/resident.patch
unlink pkg/vere/cold.h
unlink pkg/vere/cell-codec.h
for n in 0 1 2 3 5 8
do
  test ! -e "$OUT/pier$n"
  cp -r "$SOURCE" "$OUT/pier$n"
  COLD_MODE=$n COLD_JAM="$OUT/state$n" "$OUT/build/x86_64-linux-musl/urbit" \
    play -fy --no-demand --loom 32 "$OUT/pier$n" >"$OUT/log$n" 2>&1
  cmp "$OUT/state0" "$OUT/state$n"
done
gcc -O2 -fsanitize=address,undefined -fno-sanitize-recover=all \
  tests/cold/codec-test.c -o "$OUT/codec-test"
"$OUT/codec-test"
```

Modes 0 and 8 give the measured control and ordinary snapshot fault
handling respectively. Bit 1 selects atom compression, bit 2 selects
shaped cell blocks and bit 4 selects direct cell-page compression.
The two cell encoders are mutually exclusive.
