# Admission to Vere's temporary memo cache

At 50,000 entries, a cutoff of 30 calls saves **18.7%** on two Groups
installs and **21.3%** on one update. Peak worker RSS falls in all
three runs. The target is at least 15% off install for at most 5 MiB
extra. A cutoff of 100 is about as fast but costs 8 MiB on install.

The 30-call policy also slows a 16,384-event replay by 2.2%, above
the 1% budget. Keep this as an experiment. For the next test, try
starting the cost counter only once the table comes under pressure.
That leaves short events free of most of the bookkeeping.

## What gets evicted

The [trace](trace.patch) tracks every temporary insertion by its key-value
cell, records hits and retires the record on capacity eviction. The
stock replacement policy runs throughout. A new store starts a fresh
record even if a road reuses a cell address. Replacements and teardown
of a road do not count as capacity evictions. Totals include start-up
and helpers. [Measurements](results.json) contain aggregate counts.

| Workload | Evictions | Below 30 calls | Below 100 | Of those below 100, never hit |
|---|---:|---:|---:|---:|
| Install | 13,762,203 | 58.6% | 79.4% | 85.0% |
| Update | 13,869,451 | 58.7% | 79.7% | 85.2% |

The [counter](base.patch) measures bytecode arm calls in `_n_kick`
between a miss and its save in `~+` or a compiler jet. It counts nested
calls, wraps modulo 2³¹ and cannot measure time spent inside C jets.
The [policy](admit.patch) admits cheap answers cold until the table
fills, then declines them. Other answers enter warm. Hits warm an
entry at any depth. Stock only refreshes the warm bit at the root,
so the [warm-only control](warm.patch) isolates that change.
The policy only changes the temporary memo table. The [play jet](../play)
is absent.

## Groups

Each value gives wall seconds / peak worker MiB. Install uses performance
cores, update uses efficiency cores. Compare down each column. These
runs use the same kernel and compiled desk as the [cache size trials](../play).

| At 50,000 entries | Install | Update |
|---|---:|---:|
| Stock | 160.79 / 328.0 | 197.91 / 426.5 |
| Warm on hit | 156.00 / 324.9 | — |
| Below 30 | 128.50 / 325.3 | 155.79 / 382.3 |
| Below 100 | 128.40 / 336.2 | 152.90 / 428.5 |
| Below 300 | 139.35 / 346.7 | 166.11 / 445.7 |

In a second performance-core install, 30 saves 17.3% (153.46 to 126.98 s).
On efficiency cores, 100 saves 18.2% (238.94 to 195.56 s).
A separate performance-core update with only the warm-bit fix takes
113.19 s against 125.75 s. The large drop in update RSS at 30 is a
single observation. Each table holds the same maximum number of
entries, but the retained noun sizes vary.

| At 200,000 entries | Stock (s) | Cutoff (s) | Extra peak MiB |
|---|---:|---:|---:|
| Install, 30, efficiency cores | 175.52 | 163.94 | +21.1 |
| Update, 30 | 83.49 | 76.04 | +18.7 |
| Install, 100 | 118.18 | 112.34 | +37.4 |
| Update, 100, efficiency cores | 138.89 | 126.76 | +35.1 |

## Growth

The [growth experiment](grow.patch) starts at 50,000 with the 100-call
policy. A worker keeps 65,536 evicted mugs in a 256 KiB array, first
touched at capacity. It measures calls spent **recomputing** matching
keys. This avoids storing a cost alongside every live entry. The
counter clips overlapping work to avoid counting nested calls twice.
A hash collision can skew this estimate but cannot return a cached noun.
Switching tables discards the history.

If repeated work exceeds 5% over at least 200,000 calls, the limit
grows by 25% up to 500,000. Growth requires 128 MiB of contiguous free
loom plus 1 KiB per new slot. These are experimental estimates. They
do not bound retained bytes or account for the machine's RAM limit.

| Action | Stock (s) | Growth (s) | Less time | Extra peak MiB |
|---|---:|---:|---:|---:|
| Install | 157.15 | 109.92 | 30.1% | 48.4 |
| Update | 129.92 | 82.26 | 36.7% | 51.7 |

The largest observed limit is 372,525. The extra memory puts growth
outside the fixed-size target. The [pressure test](check.patch) starts
with a 256 MiB loom. The same sequence grows the limit to 62,500
with room available and holds it at 50,000 with about 31 MiB free.

### Ship memory limits

These runs use disk-backed copies. A hard cgroup limit covers the
driver, ship and click helpers together, with swap disabled. Each
case runs once. Peak worker RSS alone misses part of this load.

| Policy | Action | 512 MiB | 768 MiB |
|---|---|---:|---:|
| Growth | Install | 111.71 s | 110.45 s |
| Growth | Update | Incomplete at 301 s | 77.61 s |
| Stock | Update | Agent check fails | — |
| 30 | Update | 95.12 s | — |

At 512 MiB the growth run records over 626,000 major page faults
before the commit returns. Raising that scope to 768 MiB after 301 s
allows verification to finish at 303.14 s. The stock scope records
two OOM kills and the post-commit agent query fails. The 30-call run
passes with 2,112 major faults at the last sample and no OOM kills.
These are cgroup observations. They do not identify which processes
the kernel kills. Both growth runs reach a limit of 372,525, which
shows why free loom alone makes a poor growth signal.

## Replay and correctness

Each row compares paired means on a private copy of one event log
starting at 95,002. CPUs alternate within pairs. The [driver](replay.py)
times from the event range announcement through the last completed
batch, excluding checkpoint load. Event mug checks stay enabled.

| Policy | Events | Pairs | Stock (s) | Policy (s) | Change |
|---|---:|---:|---:|---:|---:|
| 30 | 4,096 | 4 | 14.569 | 14.732 | +1.12% |
| 100 | 4,096 | 4 | 14.154 | 14.289 | +0.95% |
| Growth | 4,096 | 4 | 15.039 | 15.044 | +0.04% |
| 30 | 16,384 | 2 | 61.093 | 62.433 | +2.19% |
| 100 | 16,384 | 2 | 62.073 | 62.723 | +1.05% |
| Growth | 16,384 | 2 | 61.928 | 63.369 | +2.33% |

The longer window includes the shorter one. Both longer pairs for
each policy favor stock. All three means exceed the 1% target, though
the 100-call cutoff is too close for a firm distinction. Repeats on
one checkpoint do not establish the cost across ships.

The live driver checks all 25 running agents and the Groups `/v4/init`
scry. Separate serial Ford builds compare the complete jams of the
24 desk.bill agents plus Notes against stock. All five variants match byte for byte.
The hashtable, Nock and equality tests pass for 30 and growth.
The benchmark covers successful compilations on one Hoon 135 kernel.
Changing the memoization of effectful hints can affect diagnostics.

## Reproduce

Use Linux x86-64, 32-bit nouns and Zig 0.15.2. From the repository
root set `out` to a new absolute directory and follow the
[Groups setup](../play#reproduce) through preparation of the stopped
`arm` piers. The [build script](build.sh) applies patches temporarily
to a clean runtime checkout. No runtime defaults change on this branch.

```bash
for variant in stock trace warm a30 a100 a300 grow; do
  bash tests/admission/build.sh "$out" "$variant"
done
bash tests/admission/build.sh "$out" grow check
bash tests/admission/build.sh "$out" a30 check

groups_run() {
  local variant=$1 cpu=$2 mode=$3 limit=$4 name=$5
  local pier="$out/arm/pier"
  if [[ $mode == install ]]; then pier="$out/arm/fresh"; fi
  python3 -B tests/squash/groups.py "$out/$variant/x86_64-linux-musl/urbit" \
    "$pier" "$desk" "$out/$name" "$cpu" "$mode" --temporary-cache-size "$limit"
}
mkdir -m 700 "$out/traces"
TOSS_DIR="$out/traces" groups_run trace 6 update 50000 probe-u
python3 -B tests/admission/trace.py "$out/traces"
groups_run stock 14 install 50000 ref &
groups_run a30 2 install 50000 candidate &
wait
TOSS_GROW_LOG=1 groups_run grow 8 update 50000 growth
```

Choose fresh names and trace directories for each run. The trace emits
32-bit records and needs about 600 MiB per trial. Keep it private.
Use separate physical cores of one class. Measurements use an i7-12700K
shared with other workloads. Wall time runs from commit through activation.
VmHWM covers the worker through activation. To constrain memory, run the
Python driver on disk in a `systemd-run --user --scope` with
`-p MemoryMax=512M -p MemorySwapMax=0`, then repeat at 768M.

For the [Ford comparison](../play#reproduce), build each binary with
`bash tests/admission/build.sh "$out" "$variant" ford` and use the
same staged inactive desk and `--notes` loop. For replay, use a stopped
copy with a checkpoint immediately before the first event, adjust
the event range and alternate cores between stock and candidate.

```bash
python3 -B tests/admission/replay.py "$out/a30/x86_64-linux-musl/urbit" \
  "$seed" 6 95002 99097
```
