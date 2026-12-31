# How much saved state fits a packed list?

On a frozen 143-event ~zod log, fewer than 0.4% of distinct cells in
the Arvo state belong to proper lists of at least 32 direct atoms.
Packing these lists has little room to reduce this state's cell count.

| Event | Distinct cells | Byte lists | Direct atom lists | Direct share |
|---|---:|---:|---:|---:|
| 16 | 4,880,701 | 17,481 | 17,597 | 0.36% |
| 143 | 8,452,216 | 18,533 | 18,649 | 0.22% |

The opt-in census walks the live kernel root before and after replay,
without recursing on the C stack. It measures the union of spine cells
for each class. A shared tail counts once, including the last 31 cells.
Byte lists are a subset of direct-atom lists. Each reported maximum
saturates at 255. Small tuples that happen to fit the shape count too.
The measurement excludes caches, transient lists and the cost of
processing lists. Other workloads could have different distributions.

Build from this branch with Zig 0.15.2 on x86-64 Linux.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_LIST_CENSUS -p "$out"
"$out/x86_64-linux-musl/urbit" play -y -n 143 "$copy_at_16"
```

Use a disposable copy of a fake pier at event 16. The fixture's
`.urb/log/0i0/data.mdb` SHA-256 is
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`.
The 32-bit build completes the replay with mug checks enabled. Scratch
memory is four bytes per minimum allocation unit up to the home heap
watermark plus a traversal stack.
