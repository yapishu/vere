# Cold starts and demand paging

**Existing compaction has the biggest effect on cold startup here.**
With a 512 MiB reclaim threshold, the same Arvo core starts
in 39.34 s on the original layout, 2.90 s after pack and
2.58 s after meld. The compaction runs much earlier with ample
memory. Its cost is separate. Selectively evicting clean pages
during replay gives mixed results under pressure.

## Starting with a cold file cache

Each row opens a saved checkpoint at event 175,332 and exits
without playing another event. The two thresholds use separate
Linux cgroups with `memory.high` set to the given value and
swap disabled for that scope. This is a reclaim threshold. The
process can exceed it. Reads count process block input in decimal MB.

| Layout and advice | 512 MiB, s | Reads, MB | 768 MiB, s | Reads, MB |
|---|---:|---:|---:|---:|
| Original, default | 39.34 | 8,095 | 4.22 | 666 |
| Original, random | 13.00 | 496 | 12.19 | 468 |
| Original, adaptive | 18.54 | 1,673 | 3.72 | 666 |
| Packed, default | 2.90 | 352 | 2.82 | 352 |
| Melded, default | 2.58 | 305 | 2.62 | 305 |

Boot rebuilds an off-loom index of shared nouns in `u3m_sole_ream`.
The original 1,046 MB image incurs 155,724 major faults at 512 MiB
and 5,357 at 768 MiB. Reading ahead helps when those pages stay
resident. Under pressure the same walk repeatedly pulls data back
from disk.

* `random` requests `MADV_RANDOM` for the walk and restores
  `MADV_NORMAL` afterward. Leaving it on for every boot makes the
  768 MiB case almost three times slower.
* `adaptive` checks process block input every 256 table entries.
  Once the walk reads more than the image size, it requests random
  access for the rest of the walk. Both original-layout 512 MiB trials
  switch at entry 7,680. The second copy takes 15.79 s. Neither
  768 MiB trial switches. This heuristic can trigger late or miss
  a long walk inside one entry.
* [Boot measurements](boot.csv) include a second event boundary
  at 153,254 where default startup takes 39.08 s at 512 MiB
  and 4.36 s at 768 MiB. Each row is one run. The two latest
  original copies correspond to m0 and m3. Their serialized Arvo
  cores match. The packed and melded copies are a4 and a8.

## What compression would replace

The [resident compression experiment](resident.md) saves 145 MB
on atoms when the entire image is loaded eagerly. With demand
paging a successful save leaves the image backed by the checkpoint.
In the control, 14.6 MB of the image is anonymous immediately
before the last save and zero afterward. Retaining a 75 MB
compressed atom buffer would charge that memory even when Linux
can reclaim the original pages. These runs measure backing and
eviction costs. Compression with demand paging remains untested.

The first open of this epoch also canonicalizes persistent tables.
The dirty count rises from 3 to 39,405 loom pages across the
hashcons walk. Reopening after a save gives 1 before and 1 after.
The 624 MB of private snapshot pages on first open is a poor
estimate of the recurring cost.

## Replay

All sizes are decimal MB. RSS includes mapped file pages. Cache
counts resident pages of the checkpoint file via `mincore` on a
separate mapping. The columns overlap. Do not add them. RSS and
cache are taken after the last save, before verification. Reads
and wall time cover the 17,882 events after the test boundary,
including intermediate saves and excluding the final save.

The first two days start at event 94,998 and end at 131,176.
At 113,294 the probe optionally calls `u3m_pack` or `u3_meld_all`,
then saves. Both compacted variants have zero mapped image RSS
immediately after the save. The image shrinks from 1,046 MB to
665 MB with pack and 601 MB with meld. The process peaks at
940 MB for the control, 1,112 MB with pack and 1,219 MB with
meld. These peaks precede verification. Compaction on a host
already short of memory needs a separate peak-memory test.

| Action at the boundary | RSS | Cache | Reads | CPU, s |
|---|---:|---:|---:|---:|
| Save | 608 | 604 | 35 | 65.87 |
| Save, drop clean mappings | 528 | 603 | 35 | 65.19 |
| Save, drop mappings and cache | 425 | 451 | 467 | 65.68 |
| Pack and save | 611 | 675 | 16 | 64.48 |
| Pack, save and drop both | 420 | 363 | 370 | 65.04 |
| Meld and save | 567 | 611 | 16 | 64.83 |
| Meld, save and drop both | 380 | 324 | 330 | 64.93 |

A selective pass clears clean translations after boot with
`MADV_DONTNEED`, keeping the file cache warm. After 4,096 events
it inspects `/proc/self/pagemap` before saving and advises
`POSIX_FADV_DONTNEED` for consecutive runs of at least 128 KiB
without present or swapped pages. Page presence is a proxy for
recent use. Read-ahead and kernel eviction can change it.

| Interval and layout | Final RSS, keep → trim | Final cache, keep → trim | Reads, keep → trim | Seconds, keep → trim |
|---|---:|---:|---:|---:|
| Unconstrained, original | 765 → 486 | 999 → 414 | 34 → 118 | 119.01 → 119.63 |
| Unconstrained, packed | 641 → 348 | 675 → 257 | 33 → 101 | 116.05 → 117.58 |
| Unconstrained, melded | 567 → 305 | 613 → 225 | 33 → 96 | 114.34 → 115.53 |
| 512 MiB, original | 331 → 315 | 288 → 278 | 459 → 461 | 88.10 → 87.53 |
| 512 MiB, packed | 302 → 323 | 233 → 247 | 102 → 86 | 87.48 → 87.46 |
| 512 MiB, melded | 336 → 290 | 262 → 229 | 48 → 90 | 85.23 → 85.83 |

The two intervals contain different events. Compare across a
row. Linux already reclaims much of the cache in the constrained
case. There is no consistent throughput win from trimming. The
stronger reason to investigate startup is the cost of rebuilding
the index under pressure.

## Checks and reproduction

One offline pier, Linux x86-64, ext4 on NVMe, 4 KiB system pages,
32-bit nouns, i7-12700K, Zig 0.15.2. Replay jobs share the disk and
run on distinct performance cores. The boot timings run one at a
time on CPU 2 and can overlap other work. Small timing differences
are inconclusive. The experiment uses offline `play`. The patch is an opt-in probe for disposable copies.

[Replay samples](demand.csv) record `/proc/self/smaps`, `mincore`
and `getrusage`. `wall_s` starts at the first sample after boot.
CPU time, faults, peak RSS and 512-byte input blocks are cumulative
from process start. Subtract `after` from `end` for the measured
interval. `finish` includes the final save. Maintenance time covers
the optional compaction or selective eviction. Discard time covers
whole-image advice after saving.

| Trial | Events from → to | Boundary | Modes |
|---|---|---:|---|
| a | 94,998 → 131,176 | 113,294 | suffix gives the mode |
| r | 131,176 → 131,276 | none | restart each a copy |
| b | 131,276 → 153,254 | 135,372 | keep on 0/4/8, reset only on 1, trim on 2/6/10 |
| m | 153,254 → 175,232 | 157,350 | 512 MiB, keep on 0/4/8, trim on 3/6/10 |
| reopen | 175,232 → 175,332 | none | restart each m copy outside the scope |

The m0 and m3 trials start from copies of b0. The others continue
the corresponding b layout. Before each pressure run, both the
image and epoch data file have zero cached pages. Every replay
checks the mugs supplied by the log. At each of the a, r, b and
reopen endpoints, full Arvo core jams match byte for byte across
all variants. The m trials save and exit before serialization to
exclude verification from the pressure test. A separate run
triggers the adaptive switch, plays 100 events, saves, reopens
and plays 100 more. Its jam matches the control at 175,532. The
comparison covers the core. Allocator metadata and free space in
the image can differ.

Set `OUT` to a fresh absolute directory and `SOURCE` to a stopped
epoch copy with enough events. Use a disk-backed filesystem. Keep
all copies, logs and serialized cores private. Choose event numbers
for that epoch. The example uses the measured boundaries.

```sh
set -eu
umask 077
git apply tests/cold/demand.patch
cp tests/cold/demand.h pkg/vere/
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$OUT/build"
unlink pkg/vere/demand.h
git apply -R tests/cold/demand.patch
bin="$OUT/build/x86_64-linux-musl/urbit"

for mode in 0 1 2 4 6 8 10
do
  copy="$OUT/a$mode"
  test ! -e "$copy"
  cp -r "$SOURCE" "$copy"
  DEMAND_AT=113294 DEMAND_MODE=$mode DEMAND_JAM="$OUT/core$mode" \
    "$bin" play -fy --loom 32 -n 131176 -s 4096 "$copy" >"$OUT/a$mode.log" 2>&1
  cmp "$OUT/core0" "$OUT/core$mode"
done
```

Mode 0 keeps the mappings, 1 clears clean translations after a
save, and 2 also asks Linux to evict the image from cache. Modes 4 and 8 run
pack and meld before saving. Modes 6 and 10 add mode 2 to those
operations. Mode 3 runs the selective pass. Mode 7 only clears
clean translations at startup. For subsequent intervals, omit
`-f`, set the next boundary and use fresh output paths. For a
restart check use mode 0 and `DEMAND_AT=1` on a later checkpoint.
`-y` skips version rollover. The probe leaves dirty tracking on.

For cold startup, set `COPY` to a disposable checkpoint, `EVENT`
to its saved event number and `EPOCH` to its active epoch directory.
Repeat the cache step before every trial. Run `normal`, `random`
and `adaptive` at both thresholds. The measured trials also check
with `mincore` that both files leave the cache.

```sh
python3 - "$COPY/.urb/chk/image.bin" "$EPOCH/data.mdb" <<'PY'
import os, sys
for path in sys.argv[1:]:
    with open(path, 'rb') as f:
        os.fsync(f.fileno())
        os.posix_fadvise(f.fileno(), 0, 0, os.POSIX_FADV_DONTNEED)
PY
systemd-run --user --scope --collect -p MemoryHigh=512M -p MemorySwapMax=0 \
  /usr/bin/time -f '%e %U %S %I %F %R %M' env DEMAND_BOOT=adaptive \
  taskset -c 2 "$bin" play -y --loom 32 -n "$EVENT" "$COPY"
```
