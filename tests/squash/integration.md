# Testing +squash-pure:musk in a running kernel

[The Hoon patch](squash-pure-arm.patch) adds one arm to `musk`.
It asks whether the entire set of blocks can be computed without
executing a resolver. A successful result includes the full union.
Failure tells `+squash` to use its ordinary recursive walk. A successful
empty set is distinct from failure.

Vere's `~+` hint keys on the subject. The [local gate](shared-probe.patch)
captures the current root stencil. Two calls on different roots can
therefore miss even when they share a large subtree. The separate arm
takes just the subtree as its sample, with `musk` as its stable context.
The change adds a visible name and changes the battery layout of
`musk`. It preserves the sample and product of `+squash`.

## Source upgrades and boots

With the 4.6 bootstrap pill, the separate arm reduces the full upgrade
time by 27.8% on performance cores and 29.5% on efficiency cores.
Peak RSS on the performance cores is identical at 1,984,208 KiB.
The two Hoon probes cost almost exactly the same CPU time on that
workload (229.11 s for the separate arm and 229.09 s for the local
gate). Prefer the separate arm for its behavior across different roots.
The repository brass pill shows no meaningful speedup.

| Workload | Stock | Local gate | Separate arm |
|---|---:|---:|---:|
| 4.6 pill plus source upgrade, performance cores | 322.08 | 229.12 | 232.67 |
| 4.6 pill plus source upgrade, efficiency cores | 540.55 | — | 381.07 |
| Repository pill plus source upgrade | 172.65 | 171.55 | 172.96 |
| Repository pill, replay event 16 | 169.72 | — | 169.65 |
| Fresh boot from each kernel’s uncached brass pill | 84.69 | 85.11 | 86.14 |

The large workload installs 40 agents including the groups stack,
steward and notes. The repository pill covers a different userspace.
The 4.6 label identifies the bootstrap pill. Both workloads run on
the same Vere build with the same pinned kernel source. The 4.6 runs
use fresh logs and a source update. They are distinct from the frozen
event-16 replay in the [isolated experiment](README.md).

On the efficiency cores the arm uses 1,984,144 KiB peak RSS against
1,984,204 KiB for stock. Stock `urbit grab --gc-abort` succeeds on copies
of all four standard and large stock/arm piers. On the large fixture
the arm increases marked memory by 213,568 bytes (0.056%). The
post-upgrade heap check covers one snapshot per variant.

The host is an i7-12700K. Times are elapsed seconds and include process
startup. Comparisons within each row use separate pinned physical cores
running concurrently. Other activity can affect clocks. Each timed cell is
one measurement unless specified. The local gate and separate arm
run on CPU 10 and 4 in the performance-core upgrade, with stock on
CPU 8. The efficiency-core pair uses CPU 16 for stock and 18 for the
separate arm. [Raw results](integration.json)
include controls, CPU time, peak RSS and the separate synthetic timings.

All builds use the same uninstrumented 32-bit Vere, Zig 0.15.2,
ReleaseFast, x86_64-linux-musl and `-Dno-lto=true`. The runtime source
matches develop `b1a32152f3b718c5e1d4c5d50304fc2e132e83fd`.
The kernel source is [urbit/urbit e1503d28f5](https://github.com/urbit/urbit/tree/e1503d28f5d9d0d5622d74eeb96d19e5c1b2ea56).
The SHA-256 of `pkg/arvo/sys/hoon.hoon` is
`68f2a1cc76bfbf58ef8c513081cc114aaadd601c1c0d01ef04c7065e3e0057b3`
for stock and
`6b107363e18ea88f3fb049c2e17112001cf5ddbf4cf6d876f5f6fa9f26bf33d7`
for the separate arm. No interpreter substitution or forced cache flush
is active in these runs.

### Why fixture choice matters

The [frozen 143-event profile](https://github.com/yapishu/vere/blob/research/nock-repeat-profile/tests/repeat-profile.md)
attributes 43.10% of VM instructions in its event 16 to outermost
repeated squash calls. The stock source-upgrade log from the repository
brass pill has only 12,614,262 squash calls, including 12,086,672 hits.
Outermost repeats account for 372,567,509 of 27,371,925,940 instructions
(1.36%). This profile runs separately from the timing trials.
An event number alone does not identify a workload. The source upgrade
in the fresh logs also compiles Hoon and Arvo.

A control with just [the upstream !< expansion change](https://github.com/urbit/urbit/commit/d19f1dd4604d28067a4b15a0e1f2af2380813f09)
reversed takes 174.29 s with original squash and 165.24 s with the local
probe on the repository pill. Those two runs have different background
load. They do not establish a cause for the difference between fixtures.

## Integration checks

* Stock, local probe and separate arm each pass the same 608 tests in
  80 files. All three build 23 agents, 202 generators, 91 marks and
  84 threads. The sorted successful test and build paths match exactly.
  The checks follow the active steps in
  [test-fake-ship.nix](https://github.com/urbit/urbit/blob/e1503d28f5d9d0d5622d74eeb96d19e5c1b2ea56/nix/test-fake-ship.nix).
* Live equality checks compare the complete battery of each affected
  gate against source compiled with `slap` in the ship's own `musk`
  context. They pass before and after mass, pack, trim and meld. The
  separate-arm ship reports mugs `0x1f3a7209` and `0x4e1e544c` for
  `+squash` and `+squash-pure` respectively.
* Two disjoint sets produce both paths. A blocked left child still
  forces a logging right child once. A shared mixed tree logs fragments
  2, 2, 3 in order. A repeated lazy leaf logs 256 times. A crashing
  resolver still fails under `mule`. The helper returns failure without
  executing that resolver on either side. It returns a successful empty
  set for two empty full children.
* Each upgraded kernel produces an uncached brass pill with 544 user
  files. Fresh fake ships boot from these pills without `-A`. Live
  battery and effect checks pass again.
* Independent stock, local and separate-arm logs replay through event
  34. Each reconstructed Arvo noun equals its own direct boot state.
  Cold jet registration data differs in the cram files. The comparator
  decodes both files into a single hash-consing arena and compares the
  full Arvo references. It rejects the cross-kernel negative control.
  Separate boots have different timestamps and compiler code.

## Sharing across roots

Synthetic control on live ships. Each of 40 calls combines the same
balanced subtree with a different singleton on the right. The loop
sums the mugs of the returned sets. All 12 checksums match across
kernels. Median milliseconds over three path salts, measured by
`%bout` around the loop, exclude construction of the common tree and
the click client. The checksums detect regressions without proving
equality on every possible input.

| Roots | Leaves | Different leaf paths | Stock | Local gate | Separate arm |
|---:|---:|---:|---:|---:|---:|
| 1 | 2,048 | 2,048 | 6.639 | 7.110 | 6.275 |
| 40 | 2,048 | 2,048 | 231.721 | 319.752 | 6.406 |
| 40 | 8,192 | 8,192 | 1,435.364 | 2,296.698 | 36.101 |
| 40 | 8,192 | 4 | 194.343 | 4.561 | 3.482 |

The 39.8× speedup on 8,192 distinct leaves is for this loop only.
The local gate regresses on that case. Retained subjects, extra memo
traffic and evictions remain worth checking on long-lived real ships.

## Reproduce on Linux

Use Python 3.12+, GNU patch, GNU time, `click` with its `click-format`
helper, and OpenBSD netcat. `URBIT` points to a local urbit/urbit
checkout with the specified commit and the actual Git LFS file at
`bin/brass.pill`. The script verifies the source and pill hashes and
exports the linked packages. Use disposable fake ships only.

```sh
set -e
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$out/bin"
vere="$out/bin/x86_64-linux-musl/urbit"
mode=arm
src="$out/$mode"
python3 -B tests/squash/boot.py "$vere" "$URBIT" "$src" --mode "$mode"
python3 -B tests/squash/boot.py "$vere" "$URBIT" "$src-tests" --mode "$mode" --tests
```

Repeat for `stock` and `shared`. Use unique output directories.
For the larger upgrade add `--release "$PILL"` to the first command
with the local Vere 4.6 bootstrap pill, SHA-256
`f8b08c53dd6d0aa9c4f7654f0a7bcd11e94089222888a3c99c0a10eedcbb377b`.
The repository brass pill has SHA-256
`b4babd14e9f1acbdb421b3c31c215ee637ad6691b7e382b99c6fd8991e623708`.
Pin competing trials to separate physical cores with `taskset -c`.

Use a copy to keep the original boot log intact. The live checks need
a fresh combined log per run and a quiet test ship. The helper below
starts the copy on localhost and stops it after the checks.

```sh
verify_fake_ship() (
  set -e
  root=$1
  copy=$2
  shift 2
  cp -a "$root/pier" "$copy"
  "$vere" -t -L --no-dock -b 127.0.0.1 -p 47810 --http-port 47811 \
    --https-port 47812 "$copy" > "$copy.log" 2>&1 &
  pid=$!
  trap 'kill -TERM "$pid" 2>/dev/null || true' EXIT
  for i in $(seq 1 90)
  do
    if test -S "$copy/.urb/conn.sock"; then break; fi
    sleep 1
  done
  test -S "$copy/.urb/conn.sock"
  sleep 2
  python3 -B tests/squash/live.py "$vere" "$root" "$copy" "$copy.log" "$@"
  if [ "$#" -eq 0 ]; then
    python3 -B tests/squash/roots.py "$vere" "$copy" "$copy.log" > "$copy.json"
  fi
  kill -TERM "$pid"
  wait "$pid"
  trap - EXIT
)
verify_fake_ship "$src-tests" "$out/tests-$mode" --tests
verify_fake_ship "$src" "$out/roots-$mode"
verify_fake_ship "$src" "$out/build-$mode" --brass
"$vere" -F zod -B "$out/build-$mode/.urb/put/brass.pill" -l -x -t \
  --no-dock -c "$out/fresh-$mode"
```

For the 34-event repository-pill sample, compare boot and replay at
the same event. Check the final event with `urbit info` first since
startup events may vary. The second timed segment includes compilation
and the desk rebuild. Use the same binary for both crams.

```sh
replay="$out/replay-$mode"
mkdir -p "$replay/.urb"
cp -a "$src/pier/.urb/log" "$replay/.urb/"
"$vere" play -y -f -n 15 "$replay"
/usr/bin/time -f '%e %U %S %M' "$vere" play -y -n 16 "$replay"
"$vere" play -y -n 34 "$replay"
"$vere" cram --yolo "$src/pier"
"$vere" cram --yolo "$replay"
cc -O3 -Ipkg/ur -Iext/murmur3/vendor tests/squash/compare-rocks.c \
  pkg/ur/serial.c pkg/ur/bitstream.c pkg/ur/hashcons.c pkg/ur/stream.c \
  ext/murmur3/vendor/murmur3.c -o "$out/compare-rocks"
"$out/compare-rocks" "$src/pier/.urb/roc/34.jam" "$replay/.urb/roc/34.jam"
```
