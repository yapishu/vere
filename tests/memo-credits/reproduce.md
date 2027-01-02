# Reproducing the memo eviction experiment

Use Linux x86-64, Zig 0.15.2 and a clean checkout. The
[Groups read probe](https://github.com/yapishu/vere/blob/f5eadc76a96a4fed3338b8a276a07dff1dbd90ed/tests/reads/reproduce.md)
lists the other tools and pins the fixture inputs. Use only disposable fake
ships for live runs. The replay needs a separate stopped checkpoint and
enough space for eight private copies plus their snapshot writes. Check
the per-user quota as well as free space. Keep raw ships, jams and logs
local. [tables.py](tables.py) checks and summarizes the published timings
without any of those inputs.

## Build

Start on this branch. Save the helpers and the runtime diff, then switch
to the probe revision in the same clean checkout. Run the builds serially.
Each invocation applies its hooks and reverses them on exit.

```bash
set -eu
umask 077
ulimit -c 0
work=$(mktemp -d)
here="$work/credits"
mkdir "$here"
candidate=$(git rev-parse HEAD)
git archive HEAD:tests/memo-credits | tar -xf - -C "$here"
packed=c954bd121485f358aa6611cad1de552367131a70
reads=f5eadc76a96a4fed3338b8a276a07dff1dbd90ed
helper=475d1a6f6c59b7bcec6a531e17cdb4be3b4795e8
git diff "$packed" "$candidate" -- pkg/noun > "$work/credits.patch"
git cat-file -e "$reads^{commit}" ||
  git fetch https://github.com/yapishu/vere.git research/nock-groups-reads
git cat-file -e "$helper^{commit}" ||
  git fetch https://github.com/yapishu/vere.git research/nock-greedydual
git switch --detach "$reads"
bash tests/reads/build.sh "$work/bin/develop-live" live develop
for mode in live plain count ranges trace
do
  bash tests/reads/build.sh "$work/bin/base-$mode" "$mode" packed
  bash tests/reads/build.sh "$work/bin/test-$mode" "$mode" packed "$work/credits.patch"
done
read_binary() { printf '%s/bin/%s-%s/x86_64-linux-musl/urbit' "$work" "$1" "$2"; }
dev=$(read_binary develop live)
base=$(read_binary base live)
testbin=$(read_binary test live)
```

The live binaries use ReleaseFast with LTO. Plain adds only the Ford
driver. Count, ranges and trace add counters and use `-Dno-lto=true`.
The live tests use 32-bit nouns, `--loom 33 --sand-zone 4` and the default
50,000 temporary entries unless a limit is specified.

## Fixtures and live checks

Use the same shell. Set `repos` as in the read probe. Follow its fixture
assembly and kernel commands with the existing `work`, `helper` and
`live="$dev"`. Keep both `stock` and `arm`, each with `fresh`, `main/zod`
and `admin/zod`. Compare the assembly manifest to [fixtures.json](data/fixtures.json).
The arm is the exact Hoon source from [#7477](https://github.com/urbit/urbit/pull/7477).

```bash
cpu=8
for kernel in arm stock
do
  k="$work/$kernel"
  prep=$base
  if [[ $kernel = stock ]]; then prep=$dev; fi
  python3 -B tests/reads/live.py "$prep" "$k/fresh" "$work" "$k/regular" "$cpu"
  python3 -B tests/reads/live.py "$base" "$k/fresh" "$work" "$k/role" "$cpu" --role
done
measure() {
  local k="$work/$1" label=$2 a=$3 b=$4 tree=$5
  shift 5
  python3 -B "$here/measure.py" "$a" "$b" "$tree" "$k/fresh" \
    "$k/regular" "$k/role" "$work/$label" "$@"
}
measure arm main-live "$base" "$testbin" "$work" --cores 2 4
measure stock plain-live "$base" "$testbin" "$work" --cores 10 14 \
  --rounds 2 --cases admin search shared install
measure stock desks "$base" "$testbin" "$work" --cores 6 8 --cases harness hits jars
measure arm docket "$base" "$testbin" "$work" --cores 6 8 --cases docket --rounds 8
python3 -B "$here/capacity.py" "$base" "$testbin" "$work" "$work/arm/role" "$work/capacity" 0
```

Each pair swaps physical cores on the next round. Each install starts on a
fresh copy. Updates fork the same stopped revision 2. The driver times the
commit through agent activation, checks the agent set and queries Groups
init. The capacity sweep puts each option in every position exactly once.

For peaks during the timed work, [rss.patch](rss.patch) resets the
high-water mark of the disposable worker just before the clock starts.
This Linux measurement excludes the earlier boot peak.

```bash
rss="$work/rss"
mkdir "$rss"
cp -r "$work/tests" "$rss/"
ln -s "$work/bundle" "$rss/bundle"
(cd "$rss" && git apply "$here/rss.patch")
python3 -B "$here/capacity.py" "$base" "$testbin" "$rss" "$work/arm/role" "$work/capacity-rss" 0
measure arm wide "$base" "$testbin" "$rss" --cores 10 14 --rounds 2 \
  --limits 200000 50000 --cases admin shared install
measure arm both-wide "$base" "$testbin" "$rss" --cores 6 8 --rounds 2 \
  --limits 200000 200000 --cases admin shared install
measure arm develop-arm "$dev" "$dev" "$rss" --cores 2 4 --limits 50000 200000 --cases admin
measure stock develop-stock "$dev" "$dev" "$rss" --cores 2 4 --rounds 2 \
  --limits 50000 200000 --cases admin
```

## Offline Ford

For each kernel and series, compare all 25 complete compiled vases per
revision. The first revision is common to every fork in that series. Arm
also gets read and temporary-miss traces. Allow about 20 GiB of memory for
one full read trace.

```bash
export PYTHONPATH="$PWD/tests/reads"
for kernel in arm stock
do
  for series in main admin
  do
    k="$work/$kernel"
    out="$k/$series-offline"
    mkdir "$out"
    revs=(2 3 4 5 6 7)
    if [[ $series = admin ]]; then revs=(2 3); fi
    run_probe() {
      local policy=$1 mode=$2
      shift 2
      python3 -B tests/reads/run.py "$(read_binary "$policy" "$mode")" \
        "$k/$series/zod" "$work/bundle/groups" "$out/$policy-$mode" "$cpu" \
        "${revs[@]}" --jam "$@"
    }
    for policy in base test
    do
      run_probe "$policy" count
      run_probe "$policy" plain
      if [[ $kernel = arm ]]; then
        run_probe "$policy" ranges --memos
        python3 -B tests/reads/ranges.py "$out/$policy-ranges" "$out/$policy-count" \
          --memos > "$out/$policy-hints.json"
        python3 -B tests/reads/roads.py "$out/$policy-ranges" > "$out/$policy-roads.json"
      fi
    done
    python3 -B "$here/check_vases.py" "$out/base-count" "$out/test-count" \
      "$out/base-plain" "$out/test-plain" > "$out/vases.json"
    if [[ $kernel = arm ]]; then
      run_probe test trace
      python3 -B tests/reads/report.py "$out/test-trace" "$out/test-count" \
        --plain "$out/test-plain" > "$out/reads.json"
      python3 -B "$here/where.py" "$out/base-ranges" "$out/test-ranges" > "$out/bran.json"
    fi
  done
done
```

For the threshold screen, repeat the arm main counter build with the shift
in `cost_w >> 14` set to 10 and 18. Compare the sums of `ops` by revision
and the jam files. In the live runs only the shift of 14 is used.

## Replay and placement

Use an offline copy of a stopped checkpoint. Set `seed` to its directory
and keep `TMPDIR` private. The shared driver runs `play -y --loom 32`
on a new copy per trial. The measured checkpoint starts at event 95,001.
For other inputs pass `--first` and `--last` to match the available log.
Run the placement build from the candidate with clean runtime sources.

```bash
seed=${seed:?set seed to a stopped offline checkpoint copy}
git show "$helper:tests/admission/replay.py" > "$work/replay.py"
git switch --detach "$candidate"
export TMPDIR="$work/private"
mkdir -m 700 "$TMPDIR"
python3 -B "$here/replays.py" "$work/replay.py" "$seed" "$base" "$testbin" \
  "$work/replay.jsonl" --cores 6 8
matrix="$work/placement"
bash "$here/placement.sh" "$matrix"
python3 -B "$here/replays.py" "$work/replay.py" "$seed" "$base" "$matrix/base-0" \
  "$work/baseline-replay.jsonl" --cores 2 4 --rounds 4
python3 -B "$here/replays.py" "$work/replay.py" "$seed" "$matrix/base-0" "$testbin" \
  "$work/matched-replay.jsonl" --cores 10 14 --rounds 4
python3 -B "$here/placement.py" "$matrix" "$work/replay.py" "$seed" --cores 0 2 4 6 8 10 12 14
cp "$matrix/times.jsonl" "$work/placement.jsonl"
python3 -B "$here/paired.py" "$matrix" "$rss" "$work/arm/fresh" \
  "$work/arm/regular" "$work/arm/role" "$work/stock/regular" "$work/aligned"
python3 -B "$here/tables.py" "$work/aligned/"*.jsonl
measure stock hits-repeat "$matrix/base-0" "$matrix/test-0" "$work" \
  --cores 2 4 --rounds 16 --cases hits &
repeat=$!
measure stock hits-self "$matrix/base-0" "$matrix/base-0" "$work" \
  --cores 10 14 --rounds 16 --cases hits &
control=$!
wait "$repeat"
wait "$control"
python3 -B "$here/tables.py" "$work/"*replay.jsonl "$work/placement.jsonl"
```

The published four-pair controls run concurrently on disjoint cores. The first
compares the parent to the parent with the GC marker and road union.
The second compares that control with the candidate. The control has no
code to allocate a credit array. It keeps the addresses of the interpreter,
allocator hot paths and `u3z_toss` aligned with the candidate on this build.

The matrix uses the same marker on both sides. It inserts 16, 32, 48 or
64 NOP bytes in the GC function. The measured shifts in `_n_burn` are
48, 64, 80 and 96 bytes. The assembler statement also affects compilation
of that function. [placement.py](placement.py) verifies the linked addresses
and a disassembly digest after normalizing symbol targets and relocations.
It checks 11,381 interpreter instructions here. Functions after the larger
`u3z_toss`, including `u3z_find`, can still move. Each of eight rounds runs
every binary once and each binary visits every physical core once.
[paired.py](paired.py) uses the same binaries for live checks. It assigns
a placement to each pair of physical cores, then swaps cores for the
second round. These workers also reset the peak after boot.

The [partial run](data/screen/partial-placement.json) contains the five
complete rounds of a separate attempt. A simultaneous counter run reports
a temporary filesystem quota error during its final snapshot write.
The replay driver reports failure in the sixth round without a more
specific cause. The results use the full eight-round rerun and a separate
successful install after freeing space.

## Counters and tests

The separate counter build reports one line per replay batch or live worker
task. Its timings are excluded. Run from the same clean candidate.

```bash
(
  git apply "$here/usage.patch"
  trap 'git apply --reverse "$here/usage.patch"' EXIT
  zig build -Doptimize=ReleaseFast -Dtarget=x86_64-linux-musl -Dno-lto=true -p "$work/bin/counts"
)
counter="$work/bin/counts/x86_64-linux-musl/urbit"
python3 -B "$here/usage.py" play "$counter" "$seed" 0
for limit in 50000 200000
do
  dest="$work/counts-$limit"
  mkdir "$dest"
  for case in admin shared install
  do
    desk="$work/bundle/groups"
    mode=update
    case "$case" in
      admin) src="$work/arm/role/r2/zod" ;;
      shared) src="$work/arm/regular/r2/zod"; desk="$work/arm/regular/desk-7" ;;
      install) src="$work/arm/fresh"; mode=install ;;
    esac
    python3 -B "$work/tests/squash/groups.py" "$counter" "$src" "$desk" \
      "$dest/$case" "$cpu" "$mode" --sand 4 --temporary-cache-size "$limit"
  done
  python3 -B "$here/usage.py" groups "$dest/admin" "$dest/shared" "$dest/install"
done
dest="$work/desk-counts"
mkdir "$dest"
for desk in hits jars harness
do
  python3 -B "$work/tests/squash/groups.py" "$counter" "$work/stock/regular/r2/zod" \
    "$work/bundle/$desk" "$dest/$desk" "$cpu" install --name "$desk" --sand 4
done
python3 -B "$here/usage.py" groups "$dest/hits" "$dest/jars" "$dest/harness"
for bits in false true
do
  dir="$work/suite-$bits"
  zig build test-bins -Dtarget=x86_64-linux-musl -Dno-lto=true \
    -Doptimize=ReleaseFast -Dvere64="$bits" -p "$dir"
  bash unit-tests.sh "$dir/bin"
done
```

Live counts cover one run per case and limit, including the worker's other
tasks. The busiest task is selected by number of temporary memo offers.
The published counters use cores 17 and 19 for the two limits.

For the [width check](data/roundtrip.json), use the 32-bit candidate to apply
the Admin fix. Start a copy of that result on a 64-bit candidate
(`-Dvere64=true -Dno-lto=true`) and apply the log edit. Return to the 32-bit
candidate and commit the unedited fixture. Reopen a copy on the parent and
apply the search edit. Check both migration messages, all 25 running agents
and Groups init at every step.
