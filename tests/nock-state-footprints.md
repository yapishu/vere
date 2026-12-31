# Which parts of the kernel stay stable?

This replay probe asks two related questions. Where might a compiler
specialize frequently read values, and how often do neighboring events
touch the same state? On 127 consecutive pokes of one fake ship, 524
of 2,926 observed axes are read in at least half the events without
an observed value change. The first few include 2, 5, 7, 11, 14, 15,
23 and 29. These include code and enclosing contexts. Identifying
configuration data still needs a Hoon-level mapping.

The same trace has 71 distinct changed axes through depth 16. Axes
106 and 107 change on every poke. For each depth, the table counts
adjacent pairs out of 126 with at least one common axis at that depth.

| Depth | Both change it | First changes it, next reads it |
|---|---:|---:|
| 6 | 126 | 126 |
| 10 | 91 | 94 |
| 12 | 87 | 91 |
| 14 | 86 | 98 |
| 16 | 86 | 97 |

Coarse locks on the kernel would serialize all of these pairs at
depth 6. A deeper scan still sees substantial overlap. This trace
cannot certify independence or predict a parallel speedup.

## What the probe measures

During the soft poke, the probe marks which side of each home cell
is read through head, tail, cell decomposition and fragment access.
It compares the old and new kernel by noun equality before releasing
the old state. The log reports observed child axes (`r`), changed
subtrees (`w`), or both (`b`). It descends while both values are cells
and stops at depth 16. A change high in the tree can reflect just
one changed descendant. An unchanged write is invisible.

Direct memory reads can bypass the probes. A physical read can appear
at several axes through sharing. Routing, cache maintenance and
evaluation can all cause reads. The probe has no knowledge of which
reads affect the result. Deep entries below a shape change are absent
from the comparison. Stability applies only to this short fixture.

## Reproduction

Use a disposable copy of a frozen ~zod pier at event 16. The epoch
file `.urb/log/0i0/data.mdb` has SHA-256
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_STATE_FOOTPRINT -p "$out"
"$out/x86_64-linux-musl/urbit" play -y -n 143 "$copy_at_16" >"$out/play.log" 2>&1
python3 tests/nock-footprints.py "$out/play.log"
```

The run uses Zig 0.15.2, x86-64 Linux and 32-bit nouns. Replay passes
mug checks and stock `cram --yolo` gives byte-identical event-143
rocks for the instrumented and stock runs.
