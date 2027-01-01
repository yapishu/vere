# Caching +play:ut on Hoon 135

Skip the [jet](jet.patch). At Vere's default cache size it doubles the
time to install Groups. The useful result is in the existing `-C` flag,
which controls how many entries the temporary memo table holds.

## Stock Vere

With `-C 500000`, a Groups install takes **33.4% less time** and
an update takes **40.6% less time**. These are means of two trials
per setting with CPU assignments reversed in the second trial.

| Action | Default 50,000 (s) | 500,000 (s) | Extra peak worker RSS |
|---|---:|---:|---:|
| Install | 147.75 | 98.36 | 78.4 MiB |
| Update | 122.69 | 72.92 | 78.8 MiB |

**Try `-C 200000` first for a Groups rebuild.** It captures about
three quarters of the time savings for 11–14 MiB extra peak worker
RSS in the second trial. The table below shows that trial and a
separate update on efficiency cores. Each cell gives seconds and
peak worker MiB.

| Entries | Install | Update | Update, efficiency cores |
|---:|---:|---:|---:|
| 50,000 | 144.09 / 328 | 117.48 / 426 | 192.81 / 426 |
| 100,000 | — | — | 163.90 / 426 |
| 200,000 | 106.85 / 339 | 81.04 / 440 | 133.97 / 440 |
| 500,000 | 95.86 / 406 | 69.96 / 505 | 117.99 / 528 |

The limit counts entries, so the memory cost depends on what a ship
caches. One desk on one kernel gives little guidance on routine events
or ships near their memory limit. The branch leaves defaults unchanged.

## The +play jet

`+play` computes the type of a Hoon expression. The jet looks up the
answer in `u3z_memo_toss` and runs the Hoon arm on a miss. The key
includes `sut`, `gen`, the battery and the `vet`, `fan` and `rib` fields.
Dropping the guards can change the result. For example, `+redo` can
return a different type when `fan` contains a matching hold.

| Action | Entries | Stock (s) | Jet (s) | Stock / jet peak worker RSS (MiB) |
|---|---:|---:|---:|---:|
| Install | 50,000 | 163.08 | 330.95 | 327 / 349 |
| Update | 50,000 | 128.08 | 312.84 | 427 / 447 |
| Update, efficiency cores | 500,000 | 124.85 | 138.93 | 505 / 480 |

The target is a 5% install time saving, with a stop below 2%. Even at
500,000 entries the jet costs 11% on the paired update. This rules out
the proposed use of the shared table on this workload. It leaves open
whether selective admission or a separate table can help.

The [raw data](results.json) includes two more default-size pairs
(`i2`, `u1`) that share cores with other tests. Excluding them from the
wall-time table makes little difference to the conclusion. Worker CPU
time rises from 155 to 330 seconds for install and 131 to 306 for update
in those pairs.

## Where the work goes

The temporary table also holds `+mint` results. When compiling
`sys/hoon.hoon`, only 5.6% of the 22.86 million `+play` calls hit at
the default limit. Increasing capacity cuts calls to 1.86 million.
This is consistent with evicting useful compiler entries. The counters
do not identify individual evictions.

| Limit | Stock bytecode dispatches | Jet dispatches | +play hits / calls |
|---:|---:|---:|---:|
| 50,000 | 2,217,201,879 | 15,674,653,486 | 1,274,405 / 22,858,452 |
| 500,000 | 1,828,698,439 | 1,823,447,894 | 126,739 / 1,860,722 |

The small examples mostly improve by this measure. Each percentage is
the change in dispatches with the jet relative to stock at the same
capacity. Negative means less work in the bytecode interpreter.

| Input | 50,000 | 500,000 |
|---|---:|---:|
| lib/csv | −5.40% | −5.40% |
| lib/number-to-words | −4.32% | −4.32% |
| lick | −8.11% | −8.11% |
| khan | −14.27% | −14.27% |
| behn | −10.71% | −12.06% |
| iris | −4.14% | −4.14% |
| dill | −7.61% | −10.91% |
| jael | +10.32% | −6.45% |

The simulator in `tabling.md` counts Nock steps with an unbounded
per-compile table and predicts a 41.4% reduction on CSV. Vere sees
639 hits in 12,758 calls there. The [counter](count.patch) measures
bytecode dispatches inside the outer `+mint`, excluding parsing and
startup. It misses the native cost of building and comparing keys.
Only uninstrumented binaries supply the Groups timings.

## Checks and scope

Both runtimes use [the same Groups desk and +squash-pure kernel](../squash/groups.md)
on a disposable fake zod. The reference runtime matches Vere
`b1a32152f3` (32-bit nouns, x86_64 Linux musl, Zig 0.15.2, ReleaseFast,
LTO off). Each pair runs concurrently on separate i7-12700K performance
cores unless marked otherwise. Other jobs share the host. Compare
within pairs.

Install starts with a fresh ship without Groups. Update starts with
the bundled desk running. The clock covers the Clay commit through
activation of all 25 agents. Every run also passes the `/v4/init` scry.
Peak RSS is the worker's Linux VmHWM through activation.

In a separate [Ford run](../ford/README.md) the two runtimes produce
byte-identical jams for the 24 agents in desk.bill and Notes at the
default limit. All nine single-file tests also match byte for byte
(type and formula) across runtimes and both limits. The eight small
cases use the supplied Hoon 135 pill and a Zuse subject. The kernel
test uses built-in ivory and a noun subject. A second check uses
built-in ivory for all nine. These checks cover successful compilations
only.

## Reproduce

From the repository root, set `out` to a new absolute directory and
follow the [Groups setup](../squash/groups.md#reproduce) to assemble
`desk`. Run `bash tests/play/build.sh "$out"` with a clean runtime
checkout. The script applies test patches temporarily and restores
the sources on exit. Set `vere="$out/stock/x86_64-linux-musl/urbit"`
and run the Groups pier preparation loop for `arm` only.

```bash
groups_trial() {
  local variant=$1 action=$2 cpu=$3 cap=$4 name=$5
  local seed="$out/arm/pier"
  if [[ $action == install ]]; then seed="$out/arm/fresh"; fi
  python3 -B tests/squash/groups.py "$out/$variant/x86_64-linux-musl/urbit" \
    "$seed" "$desk" "$out/$name" "$cpu" "$action" --temporary-cache-size "$cap"
}
groups_trial stock install 4 50000 base &
groups_trial play install 6 50000 jet &
wait
groups_trial stock update 8 50000 small &
groups_trial stock update 10 500000 large &
wait
```

Choose available cores and unique output names. To compare the agent
products, stage the fresh desk once and compile in desk.bill order.

```bash
python3 -B tests/squash/groups.py "$vere" "$out/arm/fresh" "$desk" "$out/stage" 4 stage
for variant in stock play; do
  python3 -B tests/ford/trial.py "$out/ford$variant/x86_64-linux-musl/urbit" \
    "$out/stage/zod" "$out/serial-$variant" serial 4 --notes
done
for name in $(grep -oE '%[a-z-]+' "$desk/desk.bill" | tr -d '%') notes; do
  cmp "$out/serial-stock/$name" "$out/serial-play/$name" || exit 1
done
```

The instrumented run needs `hoon135.pill` from the experiment archive.
The script checks its SHA-256. The built-in ivory check runs independently.

```bash
unzip -p computing-nock.zip hoon135.pill > "$out/hoon135.pill"
python3 -B tests/play/count.py "$out/capstock/x86_64-linux-musl/urbit" \
  "$out/capplay/x86_64-linux-musl/urbit" "$out/arm/pkg/arvo" "$out/hoon135.pill"
python3 -B tests/play/files.py "$out/arm/pkg/arvo" "$vere" "$out/play/x86_64-linux-musl/urbit"
```
