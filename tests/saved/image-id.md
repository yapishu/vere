# Skipping the home-road hashcons rebuild on cold boot

Upstream `develop` keeps the home-road hashcons set off the loom
([#1133](https://github.com/urbit/vere/pull/1133)) in compact atom and
cell tables ([#1167](https://github.com/urbit/vere/pull/1167)). That
keeps the tables out of snapshot patches, but leaves Vere rebuilding
them at boot. Vere 4.6 has no such boot-time rebuild.

On the test pier at `memory.high=512M`,
[`u3m_sole_ream`](../../pkg/noun/manage.c#L4699) takes **29.77 of 30.09 s**
on cold boot. As Vere walks jet state, bytecode keys and memo caches,
it repeatedly faults the same pages back in. The process reads 7.32 GB to open
a 1.05 GB image.

The prototype saves both tables at graceful shutdown. On a hit, Vere
reads the 91 MB index sequentially, reconstructs the membership bitmap
and skips `u3m_sole_ream`. **Cold boot takes 1.87 s** and reads 487 MB.
The baseline here is the ordinary rebuild on the same branch.

## Why the index needs a checkpoint ID

The tables store loom offsets. Both `pack` and `meld` can invalidate
those offsets without advancing the event number. Checking
[file identity and timestamps](README.md) also rules out reuse after
copying a matching image and index to another machine.

The patch gives each eligible `u3m_save` a fresh 128-bit random ID
in the home road. The index carries the same ID. Boot checks it on a
page Vere already reads and falls back to the ordinary walk on a miss.

**Use disposable pier copies.** The patches leave the checkpoint and
bytecode versions unchanged. An unpatched build can reject a stamped
image at the reserved-word downgrade check.

## Measurements

The benchmarks start from copies of one pier at event 95,001. The 1,045,610,496-byte
image has a 90,710,928-byte index covering 14,421,711 cells and 35,402
atoms. Each startup-only `play` run starts with the image, LMDB and index evicted
from the page cache and exits at the checkpoint event, before replay.
The cgroup uses `memory.high` with swap disabled.

| Reclaim threshold | Walk | File metadata | Checkpoint ID | ID minus metadata |
|---|---:|---:|---:|---:|
| 512 MiB | 30.09 s | 1.84 s | 1.87 s | +0.03 s |
| 768 MiB | 4.22 s | 1.62 s | 1.67 s | +0.05 s |

The two index columns are medians of five alternating trials per mode.
ID validation stays within the 0.20 s target relative to file metadata
at both thresholds. Each walk is a single run on a copy of the ID
checkpoint. The 512 MiB trials include other disk activity.
Individual starts range from 0.82 to 6.76 s across the two modes.
[Trial data](image-id.csv) include every observation. The [setup](README.md#reproduce)
uses Linux x86-64, 32-bit nouns and one pinned CPU.

### Startup, 4,096 events, save and exit

| Path | Wall time | Index or walk | Index write |
|---|---:|---:|---:|
| Adaptive walk | 31.37 s | 9.20 s | — |
| File metadata | 26.51 s | 0.41 s | 0.93 s |
| Checkpoint ID | 25.36 s | 0.41 s | 0.95 s |

Here the baseline is an [adaptive walk](../cold/demand.md). It still
rebuilds the index, but asks Linux to stop reading ahead once the walk
has read more than the size of the image.

Each row runs once at 512 MiB from 95,002 through 99,097.
The ID run saves 6.01 s (19%) against adaptive read-ahead. The
difference between the two indexed runs is larger than the difference
in their measured load and write costs. Treat their total times as
comparable. After reopening and replaying another 100 events, all
three Arvo core jams match byte for byte at 99,197. Event mug checks
stay enabled.

## Behavior

* The active epoch must report Vere 4.4 or newer and the experiment
  must be enabled. An excluded epoch skips both index operations.
  A save with the experiment off, an unavailable size hint or failed
  entropy clears the ID. A zero ID cannot load an index.
* The epoch label identifies the epoch creator. It cannot establish
  which binaries subsequently opened the image. Only use copies whose
  writers respect the reserved-word downgrade check or update the ID.
  An unsupported writer can silently retain a stale ID. The label
  filter alone cannot protect that case.
* `u3m_save` draws into a stack buffer and copies the ID into the home
  road before collecting dirty pages. The ID and the image participate
  in the same checkpoint operation. The other road fields keep their
  offsets. A fresh walk from a 4.6 checkpoint takes 6.52 s with the
  files in memory. No bytecode flush is required.
* The loader moves `sole.test` to `sole.try`, syncs the directory and
  validates the ID, image size, event, heap bound, size hint, index
  format and table checksums. It restores the name on success.
  The index format must change when table layout or hashing changes.
  The checks assume exclusive access and trusted local files.
  The ID does not detect image corruption.
* The live worker writes the index after the checkpoint on graceful
  exit. Periodic saves invalidate it. A kill after a periodic save
  leaves a miss until a new index is written. `SOLE_ADAPT=1` enables
  adaptive read-ahead on a miss.

## Checks

| Operation | Result |
|---|---|
| Copy image and index together | Hit |
| Swap in another save at 95,001 | Walk |
| Truncate index, flip header bit or flip payload bit | Walk in each case |
| SIGKILL during load | Walk at 95,001 |
| SIGKILL after load, before save | Hit at 95,001 |
| SIGKILL after patch pages, before control record | Hit at 95,001 |
| SIGKILL after patch sync, before applying it | Walk at 95,002 |
| Restore the stale index after either `pack` or `meld` | Walk, then hit on the replacement. Core jams match a walk at 95,102 |
| Open stamped copy with 4.6 | Downgrade refusal, identical image bytes |
| Run probe on an epoch labeled 4.3 | No index read or write, zero ID on save |
| Three graceful exits of a local fake ship | Writes at 71, 94 and 137. Hits at 71 and 94 |

The fake ship uses a 31.22 MB index on tmpfs. Writing it takes 72–74 ms
and loading takes 97–100 ms. These times cover index work alone.
The SIGKILL tests exercise process death. Power loss and long-running
live workloads remain untested.

## Reproduce

Use the [build instructions](README.md#reproduce) through the copy
step. Set `PILL` to a local brass pill. Change the epoch and event
numbers to fit the copy. Choose a checkpoint with at least 1,024
more events after the save. Keep the logs and copies private.

```sh
SOLE_LOAD=id SOLE_SAVE=id "$bin" play -y --loom 32 -n 95001 "$copy"
python3 tests/saved/cold.py "$bin" "$copy" 0i94998 95001 id --high 512
python3 tests/saved/cold.py "$bin" "$copy" 0i94998 95001 id --high 768
python3 tests/saved/live.py "$bin" "$PILL" "$OUT/live"
```

To time the full cycle, run the following on a fresh indexed copy.
For the metadata control, seed the copy with `stat` instead of `id` and
keep it in place. For `adaptive`, use another copy without `sole.test`.
The cycle writes a checkpoint. Reserve another 100 logged events to
check the core jam after reopening.

```sh
python3 tests/saved/cold.py "$bin" "$copy" 0i94998 95001 id --high 512 --replay 4096
SOLE_LOAD=id SOLE_JAM="$OUT/after.jam" "$bin" play -y --loom 32 -n 99197 "$copy"
```

The interruption test uses a separate binary with two deterministic
kill points in the checkpoint writer. It creates four copies. Use the
indexed source at 95,001 before advancing it in the cycle test.

```sh
git apply tests/saved/image-id.patch
git apply tests/saved/sole.patch
git apply tests/saved/interrupt.patch
cp tests/saved/sole-probe.h pkg/noun/
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$OUT/kill"
unlink pkg/noun/sole-probe.h
git apply -R tests/saved/interrupt.patch
git apply -R tests/saved/sole.patch
git apply -R tests/saved/image-id.patch
python3 tests/saved/interrupt.py "$OUT/kill/x86_64-linux-musl/urbit" \
  "$copy" "$OUT/interrupt" 95001
```
