# Running the Groups read probe

Use Linux x86-64, 32-bit nouns, Zig 0.15.2, Python 3.12+, NumPy, PyYAML,
GNU time, taskset, patch, rsync and Urbit click. Start at the root of this
branch with clean runtime sources. Run builds serially. The build helper
applies its hooks temporarily and reverses them on exit. Use a disposable
fake ship throughout. Allow about 20 GiB of free memory for one full trace
and several GiB of disk space per series.

## Assemble the desk and build

Set `repos` to a directory with Git checkouts named `urbit`, `hits`, `jars`,
`mcp`, `landscape` and `tlon-apps`. The
[fixture helper](../ordered/fixtures.py) checks the [manifest](../ordered/results.json).
The 734-file Groups bundle uses tlon-apps `4cbb7afe2a13` and pinned dependencies.
The Admin series uses the two versions of `desk/app/groups.hoon` at
`240889998bb4` and `2731aed8fe52`.

```bash
set -eu
umask 077
ulimit -c 0
work=$(mktemp -d)
cpu=8
helper=475d1a6f6c59b7bcec6a531e17cdb4be3b4795e8
packed=c954bd121485f358aa6611cad1de552367131a70
git cat-file -e "$helper^{commit}" ||
  git fetch https://github.com/yapishu/vere.git research/nock-greedydual
git cat-file -e "$packed^{commit}" ||
  git fetch https://github.com/yapishu/vere.git perf/temporary-memo-admission
python3 -B tests/ordered/fixtures.py "$repos" "$work" --harness
helpers="$work/tests/squash"
git show "$helper:tests/squash/squash-pure-arm.patch" > "$helpers/squash-pure-arm.patch"
for policy in develop packed
do
  for mode in live plain count trace ranges
  do
    bash tests/reads/build.sh "$work/bin/$policy-$mode" "$mode" "$policy"
  done
done
read_binary() { printf '%s/bin/%s-%s/x86_64-linux-musl/urbit' "$work" "$1" "$2"; }
```

The live binary uses ReleaseFast with LTO. The plain binary adds only
the Ford driver. Count, trace and ranges use ReleaseFast without LTO.
An optional fourth build argument applies a local experimental patch
after selecting the policy and before adding any probe.
Counter timings include instrumentation. Their purpose is to verify work
and results. All trials use an 8 GiB loom, 4 MiB sand and default cache sizes.

## Make two kernels and two edit series

The kernel builder verifies both source digests. The arm digest is
`6b107363e18ea88f3fb049c2e17112001cf5ddbf4cf6d876f5f6fa9f26bf33d7`.
A brass pill made with `=cache |` gives a fresh seed. Stage stores inactive
revisions in Clay. Live installs the desk and makes each edit on an independent
copy of the installed ship.

```bash
live=$(read_binary develop live)
desk="$work/bundle/groups"
for kernel in stock arm
do
  root="$work/$kernel"
  mkdir "$root"
  taskset -c "$cpu" python3 -B "$helpers/boot.py" "$live" "$repos/urbit" "$root/kernel" --mode "$kernel"
  python3 -B "$helpers/groups.py" "$live" "$root/kernel/pier" "$desk" "$root/prep" "$cpu" prepare --sand 4
  taskset -c "$cpu" "$live" -F zod -B "$root/prep/zod/.urb/put/brass.pill" -l -x -t --no-dock -c "$root/fresh"
  for series in main admin
  do
    flag=()
    if [[ $series = admin ]]; then flag=(--role); fi
    python3 -B tests/reads/stage.py "$live" "$root/fresh" "$work" "$root/$series" "$cpu" "${flag[@]}"
  done
done
```

## Measure a series

Use the same shell. Set `kernel=stock policy=develop` for Develop,
`kernel=arm policy=develop` for Squash or `kernel=arm policy=packed` for
Stack. Run once with `series=main` and once with `series=admin` for each
combination. Choose a fresh output directory for repeats.

```bash
kernel=arm policy=packed series=main
root="$work/$kernel"
out="$root/$series-$policy"
pier="$root/$series/zod"
mkdir "$out"
revs=(2 3 4 5 6 7)
flag=()
if [[ $series = admin ]]; then revs=(2 3); flag=(--role); fi
python3 -B tests/reads/live.py "$(read_binary "$policy" live)" "$root/fresh" "$work" "$out/live" "$cpu" "${flag[@]}" > "$out/live.jsonl"
run_probe() {
  local bin=$1 name=$2
  shift 2
  python3 -B tests/reads/run.py "$(read_binary "$policy" "$bin")" "$pier" "$desk" "$out/$name" "$cpu" "${revs[@]}" --jam "$@"
}
run_probe count count
run_probe plain plain
run_probe trace trace
run_probe count kept --retain
python3 -B tests/reads/report.py "$out/trace" "$out/count" --plain "$out/plain" --retain "$out/kept" --live "$out/live.jsonl" --csv "$out/agents.csv" > "$out/results.json"
run_probe ranges ranges
run_probe ranges memos --memos
python3 -B tests/reads/ranges.py "$out/ranges" "$out/count" > "$out/ranges.json"
python3 -B tests/reads/ranges.py "$out/memos" "$out/count" --memos > "$out/memos.json"
python3 -B tests/reads/roads.py "$out/memos" > "$out/roads.json"
```

The published data includes retention, long-call and road measurements
only for the indicated series. For a quick smoke test use `revs=(2 3)`
and append `--agents logs` to each offline invocation. Omit `--live` when
reporting a partial series. Keep the raw files local.

## Checks

```bash
python3 -B tests/reads/test_reads.py
cp -r "$pier" "$out/self"
for sand in 0 4
do
  READS_TEST=1 U3_FORD_DESK=groups U3_FORD_SAND=$sand \
    "$(read_binary "$policy" trace)" grab --loom 33 --no-demand "$out/self"
done
READS_SEED=0x7386e412d9a35721 run_probe trace repeat
```

The self-test covers allocation reuse, atom resizing, in-place edits, branch
selection, dynamic tail calls, changed inputs with unchanged outputs and
local repeats. Compare every `COVER` line, all dispatch counts and the jam
files between seeds. Separate controls compare the full jam of type and
value for each request. Revisions can be reordered after revision 2 since
every child forks the same baseline. The Develop main trace runs in
order 2, 3, 5, 4, 7, 6. The others use numeric order.

## Reading the data

Each request is an offline Ford scry for an agent in desk order, plus Notes.
The driver clears the current road's temporary cache at the edit boundary
unless `--retain` is set. It keeps Ford warm. Nested roads have their own
lifetimes. The experiment covers compilation only. Live commit and activation
include other work.

[trace.patch](trace.patch) observes interpreter entry, Nock 2, interpreted
kicks and nested reentry. [trace.inc](trace.inc) folds child traces into the
parent, including tail transfers. When a parent matches, the counter reverts
to its value at entry and adds the full span. This counts the union of calls
without double charging. `ops` counts bytecode dispatches. `calls` under a
coverage metric counts the outer matching intervals. The size columns require
at least 64 or 1,024 dispatches per interval.

| Metric | Match against the first build |
|---|---|
| `whole` | Same program, full subject and result |
| `slots_result` | Same program, length, ordered observed inputs and result |
| `used_result` | Same as reads, omitting raw slot fetches until values reach operations |
| `combined` | Union of those three tests |
| `quiet` | Combined, excluding calls with tracked hints or scry |
| `slots`, `used` | Corresponding test without checking the final answer |
| `loose_result`, `output` | Relaxed diagnostics that can match across different inputs |
| `repeat` | Whole-input repeat already complete in this edit |
| `either` | Union of combined and repeat |

[values.inc](values.inc) fingerprints immutable program data and noun values.
A single 64-bit fingerprint can collide. The table stores every fingerprint,
without eviction. The observer includes slot values, primitive operands,
branch tests, formulas, memo keys, hint arguments and results. Native jets
are opaque. A jet hit includes its entire input core and output. A memo hit
includes its key and answer. The `outside` and `squash_ops` fields use
the original gate's formula mug only on Develop. The patched kernel has a
different gate. Reads of globals and effects inside native code are outside
this model. Fingerprint matches never drive execution.

[ranges.py](ranges.py) indexes whole calls of at least 65,536 dispatches
or temporary memo misses of at least 1,024. It rejects conflicting answers
and checks results. `cached_fast` allows fast-path registration checks and
excludes registration work, prints, scries and other tracked hints in both
builds. The filter cannot establish purity. Size-limited tables use only
baseline costs for selection. The key concentration statistics describe
the observed edit retrospectively.

[roads.py](roads.py) restricts the analysis to large `+bran:ut` matches.
It uses the two formula mugs 1816443593 and 811107421 to label the hint
sites in Hoon 135 and matches the formula, full subject and product by
fingerprint. The observer numbers every new child road to distinguish
address reuse. Same-road repeats require an earlier non-overlapping
match in the same request. `full` records 50,000 entries just before save.
