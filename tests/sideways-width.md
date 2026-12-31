# Where Vere can batch calls

The desk rebuild is the strongest real workload here. Calls to the same
program in groups of at least 16 account for 36.18% of profiled poke time.
Excluding frames with direct effects brings that to 27.58%. This warrants
a [bounded stencil fold experiment](https://github.com/yapishu/vere/blob/research/nock-sideways-fold/tests/sideways-fold.md).
The compiler and read workloads give little support for a general scheduler.

## Measurements

The columns give the largest group, the share of elapsed time in wide
groups, the share after filtering direct effects, and the share of VM
instructions in wide groups. Each percentage uses the entire corresponding
workload as its denominator. [Aggregate counters](sideways-width.json)
include native time and coverage.

| Workload | Peak calls | Wide time | Filtered time | Wide instructions |
|---|---:|---:|---:|---:|
| Desk rebuild, event 16 | 117,912 | 36.18% | 27.58% | 46.79% |
| Replay, events 17–143 | 1,042 | 4.67% | 3.06% | 6.18% |
| Compile bits | 757 | 7.57% | 5.24% | 9.83% |
| Compile list | 757 | 5.71% | 3.95% | 7.76% |
| Compile csv | 757 | 0.24% | 0.19% | 0.35% |
| Compile number-to-words | 757 | 0.38% | 0.30% | 0.50% |
| Five Clay peeks | 4 | 0% | 0% | 0% |
| Shared stencil, depth 20 | 1,048,576 | 64.58% | 50.57% | 94.78% |

These are estimates of available work. Instrumentation raises the rebuild
time to 641 s from about 264 s on stock. The VM timer includes tracking
costs. The denominator also includes scheduling bookkeeping between calls.
Using only accounted VM and native intervals gives 42.99% for the rebuild.
Repeated arguments can make a wide group collapse to a handful of distinct
calls. The timings alone cannot predict a speedup.

## What counts as independent

A shadow stack carries the earliest dispatch wave for each operand.
Entry starts at 1. A child starts one wave after the latest input or
controlling test. The return carries the latest completion in its subtree.
A pair remembers both fields, so projecting the original subject from
a pair with a sibling result need not wait for that result. Generic
edits, large axes and control dependencies surviving a join can serialize
extra work. Tail transfers start a separate call.

The grouping key is the interpreter invocation, bytecode program address
and wave. Each invocation from native code starts a separate schedule.
Timers pause across child calls. Native kick time excludes nested VM
invocations and stays out of the wide numerator. Calls from native code
directly into other native code remain opaque. The model estimates data
dependencies in the observed execution. It cannot establish that reordering
preserves exceptions, hints or external reads. The filtered column removes
time in frames directly executing hint, registration, memo or scry opcodes.
This filter does not propagate to callers.

Each invocation flushes partial groups at 262,144 distinct keys. The
rebuild has five such splits, which can undercount width. Other rows
have zero. A bail can leave frames unrecorded. Recorded instructions
cover all dispatched instructions in these samples. Set `U3_WIDTH_LOG=1`
only for small inputs to emit `width-call` records in completion order
with scope, id, parent, program, start wave, completion wave, exclusive
nanoseconds, instruction count and direct-effect flag. The first time a
group reaches 16, `width-program` reports the first 128 bytecode bytes
at most. Per-call logging distorts timings.

## Work per changed cell

After each successful replay poke and before releasing the old kernel,
walk corresponding positions and prune equal handles. Count a position
if the handles differ and at least one side is a cell. Repeated paths
count separately. Equal values with different addresses can count as
changes. The walk stops at 65,536 mismatched pairs including atoms.
This diagnostic runs outside the poke timer.

Of the 127 suffix events, 25 hit the cap. The other 102 have a median
of 228 VM instructions per changed cell position. The largest ratios
are leads for tracing, sensitive to small denominators and native work.

| Event | Card prefix | VM instructions | Cells | Instructions per cell |
|---|---|---:|---:|---:|
| 21 | %esse | 673,857 | 11 | 61,260 |
| 51 | %wake | 4,069,372 | 490 | 8,305 |
| 26 | %blew | 503,417 | 94 | 5,355 |
| 27 | %hail | 513,844 | 115 | 4,468 |

Event 17 (%prep) accounts for 21.9 ms of wide time in a 30.1 ms poke.
Dropping this one event brings the remaining suffix to 1.77% wide time.

## Reproduction

Use Zig 0.15.2, x86-64 Linux, 32-bit nouns, musl and ReleaseFast on
`b1a32152f3b718c5e1d4c5d50304fc2e132e83fd` plus this branch. The host is
an i7-12700K. The profiler compiles out by default. Use separate stock
and profile binaries. The Hoon library inputs are from
`urbit/urbit` at `5a187fededc4582a34fcd6055c67bb63e0917b94`.
Each input parses the library and mints 32 variants with distinct literal
suffixes. Time includes the enclosing eval gate, excluding CLI startup.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$out/base"
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_SIDEWAYS -p "$out/prof"
zig build nock-test jets-test soft-test -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_SIDEWAYS
prof="$out/prof/x86_64-linux-musl/urbit"
base="$out/base/x86_64-linux-musl/urbit"
script=tests/sideways-width.py
python3 "$script" --shared 20 > "$out/shared.hoon"
for lib in bits list csv number-to-words
do
  python3 "$script" --compile "$ARVO/lib/$lib.hoon" > "$out/$lib.hoon"
done
for src in "$out"/*.hoon
do
  "$base" eval < "$src" > "$src.base"
  "$prof" eval < "$src" > "$src.out" 2> "$src.log"
  cmp "$src.base" "$src.out"
  python3 "$script" --kind eval "$src.log"
done
```

The depth-12, 16 and 20 controls reach exactly 4,096, 65,536 and
1,048,576 calls. The depth-20 control also passes on 64-bit nouns.
The Nock, jets and soft tests pass on both widths.

Use disposable copies of a frozen fake ~zod log. The 143-event fixture
has SHA-256 `f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`
for `.urb/log/0i0/data.mdb`. It is external to this repository. Prepare
stock checkpoints with `play -y -f -n 15` and then `play -y -n 16` on
a copy. Run the profiler on fresh copies with `play -y -n 16` from 15
and `play -y -n 143` from 16, capturing stderr. Use
`python3 tests/sideways-width.py --kind play LOG` and add `--events`
for individual observations. Stock cram output matches byte for byte
at 16 and 143.

The five local fake-ship reads use `-t -L -X PATH -Y NAME -Z jam PIER`
on a disposable running-state copy with dedicated ports. The paths are
`/cx/base/sys/hoon/hoon`, `/cx/base/lib/list/hoon`, `/cx/base/lib/csv/hoon`,
`/cx/base/lib/number-to-words/hoon` and `/cy/base/lib`. Compare the
`.urb/put/NAME.jam` products against stock. All five match here.
Use `--kind peek` with the five logs to aggregate the peek intervals.
