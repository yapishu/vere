# Saving Vere’s shared-noun index

[Checkpoint IDs and live shutdown](image-id.md) covers reusable indexes,
the supported epoch range and the restart tests. The table below covers
the one-use modes. All builds here are for disposable copies only.

**A saved index cuts a cold start from 30.73 s to 4.32–4.37 s
with a 512 MiB reclaim threshold, including a full image check.**
That clears the 10 s target on this pier. At 768 MiB the walk
takes only 3.67 s. Reading the whole image to check the cache
costs almost all of the benefit there.

The probe saves both flat `soletab.h` tables after the final
successful `play` save. The next boot loads the offsets, reconstructs
the membership bitmap and skips `u3m_sole_ream` on a hit.
This is a Linux replay experiment on disposable copies. The normal
runtime build does not include the patch.

## Cold start

Each run starts with a cold checkpoint, event database and index,
then exits at the checkpoint event. Reads count process block input
in decimal MB, including startup work outside the index.

| Path | Event | 512 MiB, s | Reads, MB | 768 MiB, s | Reads, MB |
|---|---:|---:|---:|---:|---:|
| Ordinary walk | 95,000 | 30.73 | 7,345 | 3.67 | 660 |
| Index with image digest | 95,000 | 4.37, 4.32 | 1,396 | 3.60, 3.61 | 1,217 |
| Index with file metadata | 95,001 | 1.65, 2.13 | 487 | 1.71, 1.62 | 487 |

The image is 1,045.61 MB. The 90.71 MB index at 95,000 holds
14,421,695 cells and 35,402 atoms. A fresh walk finds one fewer cell
and two fewer atoms. Membership can extend beyond the current
persistent cache roots. At 103,396 the difference is 86 cells and
37 atoms. The process retains the loaded arrays as its working
tables. Even the metadata path reads substantially more than the
index file alone.
At a later checkpoint, event 107,593, the metadata-only cold
start takes 2.37 s at 512 MiB in a separate harness check.

## Replay and shutdown

All rows cover cold startup, 4,096 events, a checkpoint and exit
under the 512 MiB threshold. Compare across a row. Timings
include the index write where applicable.

| Events | Adaptive walk, s | Full check, s | Metadata, s | Exit policy |
|---|---:|---:|---:|---|
| 95,003–99,098 | 37.60 | 39.52 | 30.22 | Concurrent runs, all write a metadata index |
| 99,200–103,295 | 19.97 | 13.19 | 10.68 | Serial runs, all write a metadata index |
| 103,397–107,492 | 30.17 | 29.21 | 23.59 | Serial runs, each uses its own policy |

In the last row the walk has no index to write. The full check
costs 3.70 s to save and the metadata version costs 0.86 s.
Full checking comes within one second of the adaptive walk for
the complete cycle. The metadata version saves 6.58 s, about 22%.
These are single observations on different workloads. The first
row includes competition for disk access.

[Trial data](results.csv) give total elapsed time, CPU time,
512-byte input blocks, faults, peak RSS in KiB and the timings
of index initialization and writing. `index_bytes` for a walk
is the size its two tables would occupy in the file.

## What the checks cover

* The loader opens `sole.test`, unlinks it and syncs the directory
  before reading. The writer creates `sole.tmp` exclusively, writes
  and syncs it, renames it and syncs the directory. The temporary
  file is never a candidate for loading.
* Both modes check the image and executable device, inode, size
  and nanosecond change time, plus the event, heap bound, word
  width, cell count hint, mode and format. `full` also compares
  a digest of the image computed with sequential reads. It hashes
  each 1 MiB chunk with SHA-256 and hashes the list of digests.
  The checkpoint stays unchanged. `_find_home` requires all
  `fut_w` words to be zero.
* The header and both tables have separate checksums. The loader
  checks counts, distances, slot bounds and duplicate membership,
  and samples up to 32 stored mugs per table. A failed load
  discards partial marks and uses the walk. A zero size hint or a
  nonempty on-loom hashcons set also requires the walk.
* A miss with `SOLE_ADAPT=1` uses the [adaptive read-ahead
  experiment](../cold/demand.md). It switches to random access
  only after the walk reads more than the image size.
* Each replay row saves, reopens and plays 100 further events
  outside the timed window. The three full Arvo core jams agree
  byte for byte at 99,198, 103,395 and 107,592. The supplied
  event mugs agree throughout. Checkpoint allocator bytes and
  cache membership can differ.
* Six SIGKILL tests interrupt loading after unlink or writing
  with a partial file. Each restart walks. Truncation, header
  damage, payload damage and a stale file also cause a walk.
  The control at 99,399 agrees with two runs where unmodified
  Vere runs `pack` or `meld` at 99,199. Both maintenance runs
  leave an index for the same event but a different image.
  The loader rejects it, then accepts the new index at 99,299.
  The maintenance tests use temporary copies with the epoch
  version label set to the local build so the CLI opens them.
* With the index already loaded, `SOLE_MAINT=pack` and
  `SOLE_MAINT=meld` run maintenance immediately before saving.
  Both replacement indexes load at 99,449 and the two core jams
  match after another 50 events. The meld hook drops the memo cache.

**Scope.** The file metadata check cannot reliably identify every
rewrite. The [ID experiment](image-id.md) binds the index to a save. These
tests assume trusted local data and exclusive access. Checksums
do not authenticate the sidecar. Process kills do not simulate
power loss. The one-use modes cover offline playback.
Concurrent access, other platforms and other piers need separate validation.

## Reproduce

Use Linux x86-64 with 4 KiB system pages, 32-bit nouns and Zig
0.15.2. Measurements use an i7-12700K and ext4 on NVMe. The
cgroup `memory.high` value is a reclaim threshold. Swap is disabled
in the scope. Use fresh private copies of a stopped pier on a
disk-backed filesystem. Keep all copies, logs, indexes and jams
private. Set `OUT` to a fresh absolute directory and `SOURCE` to
an offline copy whose checkpoint is already in `.urb/chk`.
Choose the epoch and event numbers for that copy.

```sh
set -eu
umask 077
git apply tests/saved/image-id.patch
git apply tests/saved/sole.patch
cp tests/saved/sole-probe.h pkg/noun/
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$OUT/build"
unlink pkg/noun/sole-probe.h
git apply -R tests/saved/sole.patch
git apply -R tests/saved/image-id.patch
bin="$OUT/build/x86_64-linux-musl/urbit"
copy="$OUT/trial"
test ! -e "$copy"
cp -r "$SOURCE" "$copy"

SOLE_LOAD=full SOLE_SAVE=full "$bin" play -y --loom 32 -n 95000 "$copy"
python3 tests/saved/cold.py "$bin" "$copy" 0i94998 95000 full --high 512
python3 tests/saved/cold.py "$bin" "$copy" 0i94998 95000 walk --high 512
python3 tests/saved/recovery.py "$bin" "$copy" "$OUT/crashes" 95000
```

`cold.py` checks file residency with `mincore` before launching
the process in a fresh systemd user scope. For repeated cold starts,
retain a private copy of the index and copy it back only while the
image and binary are unchanged. Each `full` or `stat` load consumes one file.
`recovery.py` creates a separate copy and needs at least 1,025
further logged events. `SOLE_JAM` names a fresh file for a
verification run. Omit it from timed runs. `-y` skips version
rollover while retaining event mug checks.
