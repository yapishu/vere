# Temporary memo admission on four more desks

The 30-call cutoff helps most on the Groups update. On MCP and Harness
it saves a few percent. On the two smallest installs it costs tens of
milliseconds. None of these comparisons clears the 15% install target.

| Live operation | Pairs | Stock s | Packed s | Time saved | Mean peak RSS change |
|---|---:|---:|---:|---:|---:|
| Jars install | 8 | 1.990 | 2.007 | −0.9% | +0.10 MiB |
| Hits install | 8 | 2.462 | 2.499 | −1.5% | +0.06 MiB |
| MCP install | 4 | 8.865 | 8.451 | 4.7% | −0.07 MiB |
| Harness install with bundled Groups | 4 | 93.248 | 87.833 | 5.8% | +0.71 MiB |
| Groups update | 1 | 230.025 | 199.024 | 13.5% | +0.32 MiB |
| Harness install with matched Groups | 2 | 71.741 | 65.951 | 8.1% | −0.02 MiB |

Packed wins each MCP pair and each Harness pair with bundled Groups.
On the bundled ship, Gall reports all Harness agents live but both
builds log a failed watch acknowledgment when Harness requests
`/v6/all` from Activity. The separate matched test uses copies of the
same stock ship after updating Groups to the revision containing Harness.
The Groups update also checks all 25 agents and the init scry.

## When the cutoff matters

In one serial Ford run per variant, all nine agents on the four new
desks produce byte-identical jams. The instrumented copies match too.
The probe compiles desk.bill in order on an inactive desk. Its counters
cover that batch. The live installation timings use separate builds.

| Desk | Stock evictions | Packed evictions | Saves declined | Fewer arm calls |
|---|---:|---:|---:|---:|
| Jars | 1,937 | 1,075 | 1,284 | 0.016% |
| Hits | 0 | 0 | 0 | 0% |
| MCP | 194,974 | 90,097 | 170,614 | 3.17% |
| Harness | 2,838,336 | 1,172,877 | 3,777,698 | 3.01% |

Hits peaks at 48,224 entries, below the limit. Both builds execute
8,534,370 arm calls. The other three desks reach 50,000. Jars saves
just 889 calls. Even on Harness, cutting evictions by 59% reduces
arm calls by only 3%.

Twelve more pairs each isolate Ford compilation on Jars and Hits, with
CPUs swapped after each pair. Jars averages 0.844 s on stock and 0.839 s
on Packed. Hits averages 1.225 s and 1.219 s, but Packed is slower in
ten pairs. The median paired change on Hits is 0.45% slower with one
8.84% win pulling the mean in the other direction. These runs give
little evidence of a compilation gain on small desks.

## Method

The [desk manifest and measurements](desks.json) include exact source
revisions, checksums, compiled output digests, per-run times, worker peak
RSS and diagnostic counts. Stock is the Vere runtime at `b1a32152f3`.
[Packed 30](README.md#policies) changes only temporary memoization.
Both run unmodified Arvo `e1503d28f5`, Hoon 135, with 32-bit nouns,
the default 2 GiB loom and 50,000 temporary entries.

Each live pair runs concurrently on separate physical P cores on
a shared i7-12700K. The variants trade cores after each pair.
Jars and Hits use a second set of cores for their last four pairs.
Other workloads overlap. Each run starts with a separate copy of the
stopped fake ship from the same source upgrade. The clock includes
Clay commit and agent activation through the first successful Gall
check. It excludes boot, mount, file transfer and network distribution.
Peak RSS is the worker's high-water mark through that check and includes
startup. Each pair contributes equally. Percentages compare mean times.

The [assembler](desks.py) reads only pinned git objects. It supplies
the missing `txt` mark on Jars and `hoon`, `kelvin`, `noun` and `txt`
marks on Hits from Arvo's `pkg/base-dev`. It omits an extensionless
license file from the Hits mount and a Git placeholder from Jars.
Neither change touches an agent. MCP, Harness and Groups use their
dependency manifests. The Harness fixture excludes integration tests.
Hits issues watches to an absent Pals agent on both builds. The live
check covers startup only. It does not exercise the UI or later events.

## Reproduce

Use Linux x86-64, Zig 0.15.2, Python 3.12+ with PyYAML, GNU time,
rsync and click. Set `out` to a new absolute scratch directory.
Set `repos` to a directory containing these local Git repositories
with the pinned commits and the objects named in the desk manifests.

* [jars](https://github.com/yapishu/jars) and [hits](https://github.com/bonbud-macryg/hits)
* [mcp](https://github.com/tloncorp/mcp) and [tlon-apps](https://github.com/tloncorp/tlon-apps)
* [urbit](https://github.com/urbit/urbit) and [landscape](https://github.com/tloncorp/landscape)

From the Vere root, build serially with clean runtime sources.

```bash
mkdir -m 700 "$out"
python3 -B tests/greedy/desks.py "$repos" "$out/desks" > "$out/manifest.json"
for v in stock packed; do
  for mode in live ford pressure; do
    bash tests/greedy/build.sh "$out/bin" "$v" "$mode"
  done
done
binary() { printf '%s/bin/%s/x86_64-linux-musl/urbit' "$out" "$1"; }
python3 -B tests/squash/boot.py "$(binary stock)" "$repos/urbit" "$out/kernel" --mode stock
seed="$out/kernel/pier"
trial() {
  local name=$1 v=$2 cpu=$3 mode=$4 tag=$5
  python3 -B tests/squash/groups.py "$(binary "$v")" "$seed" \
    "$out/desks/$name" "$out/$tag-$v" "$cpu" "$mode" --name "$name"
}
trial mcp stock 8 install mcp-1 &
trial mcp packed 10 install mcp-1 &
wait
```

Repeat with fresh tags and swapped CPUs for each desk. Use `update`
for Groups. To run Harness with the matching Groups revision, set
`seed` to the stock Groups update's stopped `zod` directory. Restore
the initial seed for the offline trials. Stage one inactive desk
per test and compare every product in desk.bill order.

```bash
name=mcp
trial "$name" stock 8 stage "$name-stage"
for v in fordstock fordpacked pressurestock pressurepacked; do
  python3 -B tests/ford/trial.py "$(binary "$v")" "$out/$name-stage-stock/zod" \
    "$out/$name-$v" serial 8 --name "$name"
  for agent in $(grep -oE '%[a-z0-9-]+' "$out/desks/$name/desk.bill" | tr -d %); do
    cmp "$out/$name-fordstock/$agent" "$out/$name-$v/$agent" || exit 1
  done
done
grep '^pressure ' "$out/$name-pressure"*/run.log
```

The diagnostic fields are temporary puts, capacity evictions, maximum
table occupancy, bytecode arm calls and declined saves. Counts cover
the full batch, including inner roads. A put can replace an entry.
The occupancy maximum applies to one table at a time.
