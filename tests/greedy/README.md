# Temporary memo cache on Groups and replay

The [Linux LTO test](layout/lto.md) measures the packed counter against
warm hits on Groups and replay. Each round includes all four interpreter
placements. See the [measurements](layout/lto.json) and [PR draft](submission.md).

The [test without LTO](layout/) compares two implementations of the counter.

See [the 30-call cutoff on top of warm hits](stacked.md) for Groups, Hits,
replay and constrained updates on the submission branch.

See the [unmodified Hoon comparison](upstream.md) for the standalone
cache effect and four rounds of replay. The [multi-desk comparison](desks.md)
measures the same policy on Jars, Hits, MCP, Harness and a Groups update.

Keep the **30-call cutoff with a packed counter** for further testing.
It uses 0.24% more instructions than stock on a 512-event sample and
stays within the 1% replay budget across three timed runs. GreedyDual
cuts another 6.9% off mean install time but costs 8.0 MiB more peak
worker memory. The target is at least 5% less time with at most 5 MiB
extra on each workload.

## Groups

Wall seconds from commit through activation / peak worker RSS in MiB.
Each row runs concurrently on distinct physical cores of one class on
a shared i7-12700K. The second install swaps the two candidate cores.
Compare within rows. Each worker has a 50,000-entry temporary cache.

| Workload | Stock | Packed 30 | GreedyDual |
|---|---:|---:|---:|
| Install, P cores | 159.05 / 327.2 | 129.48 / 325.2 | 121.04 / 333.6 |
| Install, P cores | — | 128.10 / 325.2 | 118.68 / 332.7 |
| Update, P cores | 132.93 / 426.5 | 101.73 / 426.7 | 93.48 / 428.7 |
| Update, E cores | — | 153.48 / 426.3 | 141.35 / 428.3 |

The first row gives an 18.6% time reduction for packed 30 versus stock.
The paired P-core update gives 23.5%. These measurements use the same
[Hoon 135 kernel and Groups desk](../squash/groups.md) in every column,
including the experimental separate arm in all three. They describe
one compilation workload. [Raw measurements](results.json) also include
a separate warm-bit control that refreshes hits in all tables.

All successful live trials check the 25 running agents and the init
scry. Serial Ford builds of all 25 agents produce byte-identical jams
across the three columns. This checks successful builds only. Changing
which answers survive can change diagnostics from effectful hints.

### Updates under memory pressure

Each trial uses a disk-backed copy, default 2 GiB loom and a 512 MiB
cgroup RAM limit with swap disabled. The scope includes Vere, the Python
driver and click. Packed 30 passes twice (115.50 and 100.25 s).
GreedyDual fails the first post-commit agent query with two OOM kills
in the scope. The counters do not identify the victims. On exchanged
cores it passes in 94.51 s. Two trials cannot establish a failure rate.

## Replay

Each round starts from copies of one stopped checkpoint. The builds
rotate across three P cores. Times cover just events 95,002 through
111,385, with mug checks enabled. All nine runs pass.

| Policy | Mean wall s | Mean CPU s | Wall vs stock |
|---|---:|---:|---:|
| Stock | 62.62 | 62.03 | — |
| 30, separate cell | 63.32 | 62.54 | +1.12% |
| 30, packed | 62.14 | 61.57 | −0.77% |

The small wall difference is within the spread of the stock runs.
Hardware counters are unavailable on this host. Callgrind 3.26.0
counts 38,298,445,626 guest instructions on stock and 38,389,840,966
on packed 30 for the first 512 events. This is one software count per
build on a shorter interval. The [count build](count.patch) uses a
portable CPU target, a 4 GiB LMDB map and eager paging to run under
Valgrind. Markers bracket playback and exclude startup and final save.

## Policies

[Packed 30](no-alloc.patch) uses the [admission policy](../admission)
with a 29-bit arm call counter above the two cache ID bits. A temporary
`~+` miss needs no extra cell. Cost wraps modulo 2²⁹. Below 30 calls
a result enters cold while there is room and gets declined at capacity.
Hits refresh cold entries at any depth in the temporary cache.

[GreedyDual](dual.patch) samples the next eight entries in HAMT sweep
order on a full bounded inner-road cache. It stores cost (one plus
elapsed calls) and priority in two extra cells per result so a hit can
renew priority at the current price plus the original cost. A tie or
loss raises the price by the incoming cost and skips insertion. A win
evicts the sampled minimum, raises the price to at least that priority
and inserts at the new price plus cost. Neither policy grows the table.

The [test](check.patch) compares 100,000 operations with a sorted-list
model using 64-bit priorities and also exercises equal mugs. The
prototype compares 31-bit priorities relative to the current price.
A hit at exactly zero after wrap skips renewal, and differences of
2³⁰ or more can misorder entries. Keep this implementation experimental.
Both policies pass hashtable, Nock and equality tests with 32- and
64-bit nouns.

## Reproduce

Use Linux x86-64, Zig 0.15.2 and a clean runtime checkout. The patches
apply temporarily during each build. Build serially from the repo root.
Use the [Groups setup](../play#reproduce) for the desk and stopped arm
piers. Set `out` to an absolute output directory and `seed` to a stopped
replay checkpoint with the corresponding log. Adjust event numbers for
your log. The private checkpoint and event log stay local.

```bash
for v in stock packed dual; do
  bash tests/greedy/build.sh "$out" "$v"
  bash tests/greedy/build.sh "$out" "$v" ford
done
for v in packed dual; do bash tests/greedy/build.sh "$out" "$v" check; done
bash tests/admission/build.sh "$out" a30
for v in stock a30 packed; do
  python3 -B tests/admission/replay.py "$out/$v/x86_64-linux-musl/urbit" \
    "$seed" 6 95002 111385
done
```

Use the [Groups and Ford commands](../play#reproduce) with variants
`stock packed dual`, cache size 50000 and unique output directories.
Run the update driver under `systemd-run --user --scope --collect -p
MemoryMax=512M -p MemorySwapMax=0` for the constrained trials.

For instruction counts install Valgrind headers or set
`VALGRIND_INCLUDE` to the directory containing `callgrind.h`. Use a
disposable copy for each run and a log that fits the reduced map.

```bash
for v in stock packed; do
  bash tests/greedy/build.sh "$out" "$v" count
  copy=$(mktemp -d "$out/count-copy.XXXXXXXX")
  cp -a "$seed" "$copy/pier"
  taskset -c 6 valgrind --tool=callgrind --vex-iropt-level=0 \
    --instr-atstart=no --callgrind-out-file="$out/$v.cg" \
    "$out/count$v/x86_64-linux-musl/urbit" play --no-demand -y \
    --loom 32 -n 95513 "$copy/pier"
  grep '^totals:' "$out/$v.cg"
done
```
