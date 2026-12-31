# Where does compilation time go?

The desk rebuild spends **89.8% of replay time inside the Hoon mint
jet**, including all its transitive work. Building Nock bytecode on
cache misses takes **0.029%**. These inclusive timers overlap. The high
value target for a reusable result is the Hoon compiler's work and its
inputs. Eliminating every bytecode compile could save at most about 82 ms
in this rebuild.

| Replay | Batch wall | Inside mint | Mint calls | Bytecode | Compiles |
|---|---:|---:|---:|---:|---:|
| Event 16 | 280.473 s | 251.988 s | 464,763 | 81.87 ms | 6,204 |
| Events 17–143 | 5.961 s | 2.011 s | 9,423 | 51.79 ms | 2,886 |

## A first test of stable names

At the end of replay, the census groups home-road programs by exact
formula, ignoring the location prefix. Mugs select buckets and noun
equality resolves collisions. This measures how much duplicated code
location alone accounts for within one snapshot.

| Through event | Keys | Prefixed | Distinct formulas | Opcode bytes | Duplicate bytes |
|---|---:|---:|---:|---:|---:|
| 16 | 9,557 | 951 | 9,519 | 849,350 | 326 |
| 143 | 2,886 | 742 | 2,882 | 419,290 | 56 |

Removing location from this cache offers little on this fixture.
The experiment leaves dispatch keys intact. SKA call-graph names
across upgrades are a separate question. Testing that hypothesis needs
compiler graphs from multiple versions plus matching input data.
Time inside mint includes its memo probes, nested evaluations and
other work such as shared tree walks. It cannot all be saved by
distributing compiled code.

## Reproduction and limits

Build with Zig 0.15.2 on x86-64 Linux. Use independent disposable
copies of a frozen fake pier with stock checkpoints at 15 and 16.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_COMPILE_CENSUS -p "$out"
"$out/x86_64-linux-musl/urbit" play -y -n 16 "$copy_at_15"
"$out/x86_64-linux-musl/urbit" play -y -n 143 "$copy_at_16"
```

These are single instrumented runs on an i7-12700K with 32-bit nouns.
The log's `.urb/log/0i0/data.mdb` SHA-256 is
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`.
Both replays pass mug checks and produce byte-identical rocks to stock
with stock `cram --yolo`. The monotonic batch timer excludes the
final census and save. The mint timer counts recursive entries once
at their outer boundary. A nonlocal exit can unbalance this counter.
Discard runs with nonzero `unclosed` (both here report zero). The
bytecode timer covers `_n_bite` on misses, excluding lookup, key
canonicalization and opening an existing senior program.
