# Cache admission with upstream Hoon

The packed 30-call policy saves 31.4 seconds on a Groups install and
37.3 seconds on an update. The install saves **11.5%**, below the 15%
target. The update saves **15.5%**. Neither needs extra peak worker
memory. These are single comparisons on one desk.

## Groups

All four builds use the unmodified [Arvo tree at e1503d28f5](https://github.com/urbit/urbit/tree/e1503d28f5d9d0d5622d74eeb96d19e5c1b2ea56)
and [Groups at 808ab970f9](https://github.com/tloncorp/tlon-apps/tree/808ab970f9c1380f9f811d7a6e5707f4cbd0345b/desk).
Each column uses copies of the same stopped fake zod, a 50,000-entry
temporary cache and otherwise default settings. All builds run
concurrently on separate P cores of a shared i7-12700K. Entries show
wall seconds from commit through activation and peak worker MiB.

| Runtime | Install | Update |
|---|---:|---:|
| Stock | 273.95 / 328.2 | 241.57 / 426.4 |
| Warm | 268.02 / 325.2 | 232.38 / 426.3 |
| Packed | 242.51 / 325.6 | 204.24 / 426.3 |
| Full | 250.92 / 325.6 | 213.40 / 426.3 |

Against Warm, Packed saves 9.5% on install and 12.1% on update.
Full saves 6.4% and 8.2%. The update replaces the bundled desk with
the assembled Groups release. These numbers measure a rebuild, with
no network transfer, personal data migration or ordinary chat traffic.

All eight trials reach 25 live agents and return the expected init scry.
Separate serial Ford runs produce byte-identical jams for all 25 agents
on Stock, Packed and Full. The monitoring process exits during the
comparison. The three workers complete independently and the files
match directly. No Ford timing or memory estimates enter the results.

## Replay

Each build replays events 95,002 through 111,385 with mug checks enabled
from a fresh copy of a private checkpoint. All 16 runs pass. Each build
runs once on each of four P cores. Host load varies between rounds.
[Measurements](upstream.json) include the individual runs, an initial
two-run Warm versus Full comparison and the agent digests.

| Runtime | Mean wall s | Mean CPU s | Wall vs stock |
|---|---:|---:|---:|
| Stock | 63.385 | 63.163 | — |
| Warm | 63.452 | 63.225 | +0.11% |
| Packed | 63.156 | 62.753 | −0.36% |
| Full | 64.257 | 63.915 | +1.38% |

Packed stays inside the 1% replay budget. The variation between rounds
is too large to claim a replay speedup. Full falls outside the budget
and saves less time on Groups. Packed remains the stronger candidate
for further testing on other desks.

## What changes

* **Stock** uses Vere develop at `b1a32152f3`.
* **Warm** [refreshes a hit at every HAMT depth](warm.patch) in every table.
* **Packed** uses [packed 30](README.md#policies). It refreshes deep hits
  in the temporary table only. Cheap results enter cold until capacity.
* **Full** adds [one admission check](at-capacity.patch) to Warm. All
  results enter normally until the temporary table fills. At capacity
  it skips results costing fewer than 30 calls. It uses the same packed
  timestamp as Packed.

Warm versus Full isolates admission at capacity. Packed versus Full also
changes which tables refresh hits, so that pair cannot isolate the effect
of inserting cheap results cold.

The [boundary test](admission-test.patch) checks admission below capacity,
rejection at 29 calls and acceptance at 30 across a packed counter wrap,
key and value ownership, and an unlimited table. Both policies pass the
hashtable, Nock and equality suites with 32- and 64-bit nouns.

## Reproduce

Use the [Groups preparation](../squash/groups.md#reproduce) with the
`stock` kernel only. Put the kernel fixtures under `$out/kernel` and
the runtimes under `$out/bin`. Build variants serially on Linux x86-64
with Zig 0.15.2 from the root of a clean runtime checkout.

```bash
for v in stock warm packed full; do
  bash tests/greedy/build.sh "$out/bin" "$v"
done
for v in packed full; do
  bash tests/greedy/build.sh "$out/bin" "$v" check
done
vere="$out/bin/stock/x86_64-linux-musl/urbit"
src="$out/kernel"
python3 -B tests/squash/boot.py "$vere" "$URBIT" "$src" --mode stock
python3 -B tests/squash/groups.py "$vere" "$src/pier" "$desk" "$src/prep" 14 prepare
"$vere" -F zod -B "$src/prep/zod/.urb/put/brass.pill" -l -x -t --no-dock -c "$src/fresh"

groups_trial() {
  local v=$1 mode=$2 cpu=$3 pier="$src/pier"
  if [[ $mode == install ]]; then pier="$src/fresh"; fi
  python3 -B tests/squash/groups.py "$out/bin/$v/x86_64-linux-musl/urbit" \
    "$pier" "$desk" "$out/$mode-$v" "$cpu" "$mode"
}
groups_trial stock update 0 &
groups_trial warm update 2 &
groups_trial packed update 4 &
groups_trial full update 12 &
wait
```

Repeat with `install` on CPUs 6, 8, 10 and 14 or choose available
physical cores of a single class. Use unique trial directories.
The [serial Ford check](../play#reproduce) uses the fresh upstream
pier, `--notes` and binaries built with
`bash tests/greedy/build.sh "$out/bin" "$v" ford`.

Use the [replay driver](../admission/replay.py) with the same stopped
seed and event range in every trial. Rotate stock, warm, packed and
full by one position on CPUs 0, 2, 4 and 12 after each round. The
private event log is separate from the fake ships running Groups.
