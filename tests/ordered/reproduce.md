# Running the measurements

Use Linux x86-64, Zig 0.15.2, Python 3.12+ with PyYAML, GNU time, patch, rsync and
Urbit’s `click`. Use separate physical
cores. The examples assume the P-core numbering of an i7-12700K. Work from
the Vere root with clean runtime sources. Each build applies its own patches
temporarily. Run builds one at a time.

## Fixtures and binaries

Set `repos` to a directory of Git repositories named `urbit`, `hits`, `jars`,
`tlon-apps`, `landscape` and `mcp`. The last three serve the Harness experiment.
The assembler reads local Git objects at the revisions in the
[manifest](results.json) and the desk dependency files. Symlinks to the local
dependency repositories work. Omit `--harness` to use just Hits and Jars.

The fixtures reuse four Python files from
[the benchmark helpers](https://github.com/yapishu/vere/tree/475d1a6f6c59b7bcec6a531e17cdb4be3b4795e8/tests).
Fetch that revision if absent. The boot helper checks the bootstrap pill in
`urbit/bin/brass.pill` and builds stock Arvo at `e1503d28f5`.

```bash
set -eu
umask 077
ulimit -c 0
work=$(mktemp -d)
bench=tests/ordered
git cat-file -e 475d1a6f6c59b7bcec6a531e17cdb4be3b4795e8^{commit} ||
  git fetch https://github.com/yapishu/vere.git research/nock-greedydual
python3 -B "$bench/fixtures.py" "$repos" "$work" --harness
for mode in live ford harness cells history
do
  bash "$bench/build.sh" "$work" "$mode"
done
ordered_binary() { printf '%s/bin/%s/x86_64-linux-musl/urbit' "$work" "$1"; }
live=$(ordered_binary live)
python3 -B "$work/tests/squash/boot.py" "$live" "$repos/urbit" "$work/kernel" --mode stock
```

## Live installs

The driver copies the stopped fake ship for each run. It uses the selected
CPU to assign separate local ports. The diagnostics save the copies and check
the worker's measurement log. Timed runs leave the output and delete only
the newly created trial copies. Each folder includes `raw.jsonl`.

```bash
python3 -B "$bench/install.py" "$work" "$live" diag 0 2 4 6
python3 -B "$bench/install.py" "$work" "$live" parallel 0 2 4 6
python3 -B "$bench/install.py" "$work" "$live" same 2 6
ready="$work/settled"
mkdir "$ready"
cp -r "$work/tests" "$work/bundle" "$ready/"
python3 -B "$bench/settle.py" "$live" "$work/kernel/pier" "$ready/kernel" 14
python3 -B "$bench/install.py" "$ready" "$live" diag 0 4 8 14
python3 -B "$bench/install.py" "$ready" "$live" same 4 8 --rounds 24
python3 -B "$bench/install.py" "$ready" "$live" same 4 8 --rounds 24 --out "$ready/repeat"
```

Check the settled logs for any further Landscape fetches. The second seed lets
the fake ship run idle for 20 seconds. Elapsed time alone cannot guarantee
completion on a different host.

For Harness, update Groups to the same source revision first. Verify the 25
agents and the init scry before using that stopped seed.

```bash
driver="$work/tests/squash/groups.py"
python3 -B "$driver" "$live" "$ready/kernel/pier" "$work/bundle/groups" \
  "$work/matched" 2 update --name groups --sand 4
python3 -B "$bench/harness.py" diag "$work" "$live" "$work/matched/zod" \
  "$work/harness-diag" 0 2
python3 -B "$bench/harness.py" live "$work" "$live" "$work/matched/zod" \
  "$work/harness-live" 0 2 --rounds 4
```

## Compile only

Stage each desk once with bundled Groups. Omit Harness commands when using
the small desks alone.
The offline probes use separate copies of each staged desk. They build agents
in desk.bill order via Clay's `%ca` scry and exit without saving. Each driver
compares every jammed vase against the first 4 MiB result for its series.

```bash
driver="$work/tests/squash/groups.py"
mkdir "$work/stage"
for name in hits jars harness
do
  seed="$work/kernel/pier"
  if [[ $name = harness ]]; then seed="$ready/kernel/pier"; fi
  python3 -B "$driver" "$live" "$seed" "$work/bundle/$name" \
    "$work/stage/$name" 8 stage --name "$name" --sand 4
done
python3 -B "$bench/ford.py" "$(ordered_binary ford)" "$work/stage" \
  "$work/ford-series" 2 6 --rounds 24
ordered_harness() {
  local binary=$1 tag=$2
  shift 2
  python3 -B "$bench/harness.py" ford "$work" "$(ordered_binary "$binary")" \
    "$work/stage/harness/zod" "$work/$tag" 6 14 "$@"
}
ordered_harness harness harness-ford --rounds 4
ordered_harness harness acp-cold --one acp --rounds 12
ordered_harness harness acp-warm --one acp --rounds 12 --prefault
ordered_harness cells harness-cells
for agent in harness acp harness-tlon
do
  for size in 4 2048
  do
    cmp "$work/harness-ford/00-4/$agent" "$work/harness-cells/00-$size/$agent"
  done
done
grep '^cells ' "$work"/harness-cells/00-*/log
python3 -B "$bench/paired.py" "$bench"/{install,ford,harness}.csv
```

The `cells` binary logs counted and sand allocations in that order. Use its
counts only. The prefault control writes one word per 4 KiB in selected
free ranges of the loom before timing. Check the residual minor faults on
each machine. This probe assumes a descending first road and an 8 GiB loom.

## Core history

Use only a private disposable copy of a stopped checkpoint with subsequent
logged events. The offline play command saves the resulting state. The CSV
contains event numbers, relative times and sizes. Keep it and the runtime log
private. Select a checkpoint and endpoint suitable for the local log.

```bash
history=$(ordered_binary history)
cp -a "$checkpoint" "$work/play"
U3_HISTORY="$work/history.csv" U3_HISTORY_ARENA=1 \
  "$history" play -y --loom 32 -n "$last" "$work/play" > "$work/play.log" 2>&1
python3 -B "$bench/growth.py" "$work/history.csv" "$work/play.log" --events "$count"
cp -a "$checkpoint" "$work/count"
U3_HISTORY="$work/count.csv" "$history" play -y --loom 32 -n "$last" \
  "$work/count" > "$work/count.log" 2>&1
cmp "$work/history.csv" "$work/count.csv"
```

The arena reserves an 8 GiB virtual region and touches it as records arrive.
The address table reserves one word per 16 bytes of loom. Full comparisons
use another such table temporarily. These are research costs. The arena aborts
on overflow or an out-of-loom relocation. The report checks continuity, state
checks, full comparisons and agreement between append totals and the reverse
walk. For the stock snapshot control use two more copies, `U3_MEASURE=1`,
`play -y --loom 32 -s 1024` or `-s 16384`, and the same 16,384-event endpoint.
The fourth field on each `S` line counts patch pages. Exclude empty final saves.
