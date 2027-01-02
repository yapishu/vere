# Compacting a replay history

The [ordered heap probe](../ordered/README.md) appends the new part of
each Arvo core in child-before-parent order. This test exports the arena
and root table from a 260,118-event replay and compacts them offline.
The 260,119 versions include the starting core. The input contains
69,082,295 records and takes 1,186.4 MiB with the table.

| Retained versions | Records | Total with roots | Median wall time | Peak RSS |
|---:|---:|---:|---:|---:|
| 18,000 | 21,309,167 | 476.8 MiB | 6.49 s | 47.9 MiB |
| 1 | 16,776,590 | 421.9 MiB | 6.12 s | 46.9 MiB |

Every pass finishes under 10 seconds and 200 MiB. Keeping 17,999 extra
versions costs **54.9 MiB**. These measurements cover compaction only.
Vere continues to use its normal snapshot. The probe exports at the end
of replay. It provides no durable history, recovery or live rollback.

## Checks

Every event passes the log's mug check. The initial core, every 65,536th
core and the final core match the in-memory history in full. Per-event
growth agrees with the independent count-only replay. For both retention
windows, the output size agrees with the probe's reachability count.
A separate checker traverses every retained root and compares cell
structure, references to shared records, direct atoms, mugs and every
indirect atom payload. Its peak RSS reaches 1.61 GiB.

The [packer](compact.c) uses the two reverse scans in the supplied
`heap-as-history.zip` prototype. The first marks live words and builds
a prefix count per 512 words. The second copies the live records and maps
old references to their new offsets by counting marked words. A skipped
atom can take the cursor below the input window. [The regression
test](large.py) exercises that case and a retained atom larger than two
windows. The input buffer grows for a large live atom.

[Timings](runs.csv) include three runs per size on the supplied `compact.c`
(SHA-256 `933173eec398d7deb83b2040c05f6c94047e80b17292dd52432fb0094f04c388`)
and three on this copy with exclusive output creation, extra checks and a
growing comparison stack. The table uses the supplied file. The driver
requests page eviction before each run and includes both output syncs.
It measures the checker separately. The CSV reports noun bytes, with
eight more bytes per root on disk. The host uses Linux x86-64, one pinned
i7-12700K core and disk-backed files. Other probes run on separate cores.

## Reproduce

Use only a private **disposable copy** of a stopped pier. The raw files
can retain deleted messages and old keys. Keep them and the logs private
and remove them after testing. The tools assume trusted little-endian
dumps with 32-bit nouns. Keep output outside the checkout.

Set `work` to a new private disk-backed directory, `copy` to the
disposable pier, `last` to the endpoint in its log, `count` to the number
of subsequent events and `cpu` to a free CPU. Use at least 17,999 events.
Run from a clean Vere checkout with Zig 0.15.2, GCC, GNU time and Python 3.

```bash
set -eu
umask 077
ulimit -c 0
test ! -e pkg/vere/history.h
git apply tests/ordered/history.patch
cp tests/ordered/history.h pkg/vere/history.h
git apply tests/history/export.patch
zig build -Dtarget=x86_64-linux-musl -Doptimize=ReleaseFast -Dno-lto=true -p "$work/bin"
git apply -R tests/history/export.patch
cmp tests/ordered/history.h pkg/vere/history.h && unlink pkg/vere/history.h
git apply -R tests/ordered/history.patch
U3_HISTORY="$work/events.csv" U3_HISTORY_ARENA=1 \
  U3_RAW_NOUNS="$work/nouns" U3_RAW_ROOTS="$work/roots" \
  "$work/bin/x86_64-linux-musl/urbit" play -y --loom 32 -n "$last" "$copy" \
  >"$work/log" 2>&1
python3 -B tests/ordered/growth.py "$work/events.csv" "$work/log" --events "$count"
gcc -O2 -Wall -Wextra -o "$work/compact" tests/history/compact.c
python3 -B tests/history/large.py "$work/compact"
python3 -B tests/history/bench.py "$work/compact" "$work/nouns" "$work/roots" \
  "$work/trials" --cpu "$cpu" --events "$count"
```
