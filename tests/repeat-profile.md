# Where does Vere repeat an interpreted call?

The desk rebuild has one standout. Of 47.46 billion VM instructions,
20.45 billion (43.10%) run under an outermost repeated call to
`+squash:musk`. Only 5.66% run under any repeat outside the dynamic
extent of `+squash`. Spending a lookup on every kick looks expensive
for the opportunity that remains. Try targeted compiler changes first.

## Results

The unit is a dispatched bytecode instruction. The percentages use all
instructions in the row as their denominator. They describe potential
work, with no allowance for native time, cache costs or effects.

| Workload | VM instructions | Under a repeat | Outside squash, under a repeat | Attributed to open there | Attributed to play there |
|---|---:|---:|---:|---:|---:|
| Desk rebuild, event 16 | 47,457,130,672 | 48.99% | 5.66% | 0.83% | 0.35% |
| Events 17–143 combined | 52,612,459 | 15.96% | 15.96% | 3.15% | 1.23% |
| Compile csv | 566,306,478 | 10.79% | 10.79% | 3.13% | 1.21% |
| Compile number-to-words | 245,469,152 | 10.19% | 10.19% | 1.95% | 0.34% |
| Compile list | 10,172,174 | 18.03% | 18.03% | 2.32% | 0.98% |
| Compile bits | 8,024,691 | 20.42% | 20.42% | 2.91% | 1.14% |

### Event 16 leaders outside squash

| Formula mug | Axis | Identification | Repeat hits in all contexts | Instructions outside squash charged to this root |
|---:|---:|---|---:|---:|
| 883857292 | 10 | `+open:ap` | 2,345,509 | 391,872,828 |
| 796298675 | 46 | `%peg` gate construction | 31,371,028 | 282,053,745 |
| 1654712594 | 6102 | `%in` door construction | 367,524,885 | 245,713,887 |
| 1874445987 | 174591 | Unidentified | 209,345 | 203,662,056 |
| 1517683707 | 2 | `+play:ut` | 390,592 | 163,841,808 |

The rebuild has 2,221,441,243 interpreted kicks, 2,221,440,600 eligible
kicks, 1,572,592,794 repeat hits and 570,307,153 jet successes. Of
681,131,033 calls to `+squash`, 664,875,190 hit. Many repeat hits are
tiny constructors or children of other repeats. Even a perfect speedup
of a constructor leaves its caller's actual gate execution to do.
`+open:ap` is worth a focused look across compiles. Check identical
expansions and hint behavior before timing reuse. The entire 127-event
suffix contains about 0.11% as many instructions as event 16.

The synthetic controls are excluded from this ranking. The depth-20
shared stencil produces exactly 2,097,151 squash calls. The map and
sort loop in `vere/w-data.hoon` returns 4,400 and puts just 0.224% of
507,144,182 instructions under repeats. [Counts and selected arms](repeat-profile.json)
include both controls. The profiled rebuild costs 405.85 s and
650,540 KiB peak RSS. The profiler retains cores and changes allocation
and scheduling costs. Use a stock binary for timing optimizations.

## What a hit means

* The flag `U3_REPEAT_PROFILE` enables instrumentation of eval, replay
  and peek. Each entry to `_n_burn` from native code starts a fresh table.
  A successful jet only increments a counter. Generic Nock follows the
  call stack but does not qualify as a candidate.
* An interpreted kick must have a small axis and a core shaped like
  `[battery sample context]`. A hit requires the same program, axis and
  three noun handles as a completed call. The table retains the core
  through eviction or scope exit so freed addresses cannot masquerade
  as matches. A depth and frame token reject in-flight calls, including
  tail transfers until HALT. Every call still executes.
* The direct-mapped table grows from 8 to 1,024 entries. Eviction,
  different handles for equal nouns and native re-entry all lose hits.
  The per-interval group limit is 49,152. All measurements here have
  zero skipped calls due to that limit. Formula mugs and axes identify
  reporting groups and can collide. The hit test compares handles.
* `own` counts exclusive instructions. `repeated` counts the portion
  executed by hits. `outer` bills nested instructions once to the
  outermost repeat through return, including tail calls. `outside`
  removes instructions inside squash (formula mug 414281671, axis 2)
  even if the outer repeat starts elsewhere. Consequently subtracting
  the squash row alone gives a slightly different answer. Native
  callbacks have independent scopes. Failed evaluations can unwind
  before accounting completes. Analyze successful runs.
* `roots` counts outer repeats. Per-arm `jets` and `hints` count jet
  successes and observed wish, heck or slog operations under that root.
  Zero observed hints cannot establish purity. Raw arm rows only appear
  for groups with hits. Summed arm calls in multi-event logs omit
  intervals where that group has no hits. Header totals cover all calls.
  `scopes` in the report counts interval headers.

## Reproduce

Base Vere is `b1a32152f3b718c5e1d4c5d50304fc2e132e83fd`. The runs
use Zig 0.15.2 on an i7-12700K with 32-bit nouns. The Nock, jets, soft
and repeat checks also pass with `-Dvere64=true`.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$out/base"
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_REPEAT_PROFILE -p "$out/profile"
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_REPEAT_PROFILE nock-test jets-test soft-test
stock="$out/base/x86_64-linux-musl/urbit"
prof="$out/profile/x86_64-linux-musl/urbit"
python3 tests/repeat-check.py "$stock" "$prof"
```

Set `ARVO` to `pkg/arvo` at urbit/urbit
`5a187fededc4582a34fcd6055c67bb63e0917b94`. The [input generator](https://github.com/yapishu/vere/blob/1e986483d2493e83fea700c7c8d8657a2b9b4d2a/tests/sideways-width.py)
mints 32 variants per library. With that commit available locally, run

```sh
git show 1e986483d2493e83fea700c7c8d8657a2b9b4d2a:tests/sideways-width.py > "$out/gen.py"
for lib in bits list csv number-to-words
do
  python3 "$out/gen.py" --compile "$ARVO/lib/$lib.hoon" > "$out/$lib.hoon"
  "$stock" eval < "$out/$lib.hoon" > "$out/$lib.base"
  "$prof" eval < "$out/$lib.hoon" > "$out/$lib.out" 2> "$out/$lib.log"
  cmp "$out/$lib.base" "$out/$lib.out"
  python3 tests/repeat-profile.py --limit 8 "$out/$lib.log"
done
```

All four eval products match stock. For local identification only,
`U3_REPEAT_FORMULAS=1` prints small formulas at 4,096 hits. Keep those
logs private since formulas may contain literals from the input.

Use disposable copies of the external frozen fake ~zod log with
`.urb/log/0i0/data.mdb` SHA-256
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`.
Create stock checkpoints with `play -y -f -n 15` and, on a copy,
`play -y -n 16`. Profile fresh copies with `play -y -n 16` from 15 and
`play -y -n 143` from 16. Capture stderr for each and run
`python3 tests/repeat-profile.py LOG`. Use `--sort outer` to include
work under squash. Stock `cram --yolo` gives byte-identical jam files
for stock and profiled replay at both checkpoints.

| Event | SHA-256 of the jam |
|---:|---|
| 16 | `ff875249d4d155c3aea0881767c056f119c1fc9ce440af1bba69646759361645` |
| 143 | `e24577229d5aa9e2fd526c763af0c68d40f4e880593c83620325d61e383631f4` |
