# Naming a changing Arvo state

This experiment combines content names with incremental updates. It asks
what it costs to give the **saved kernel root** a stable SHA-256 digest
after every replayed event. It leaves ordinary mug checks, equality,
checkpoint format and consensus unchanged.

## Algorithm

An atom's digest covers byte 0 followed by its minimal little-endian
representation (zero has no payload). A cell's digest covers byte 1,
then the 32-byte head digest and the 32-byte tail digest in order.
Vere uses `urcrypt_shay` throughout. The address of a noun and the
amount of physical sharing don't enter the digest.

An iterative postorder walk stores a digest for each reachable boxed
noun. Subsequent walks stop at a cached noun. The home allocator
removes its index on release. A sweep, ream or compaction clears the
table. The table lives outside the loom, takes no noun references, and
can retain entries for live nouns that leave the root. There is no
persistent cache. This is a replay probe, with no authority to accept a
result or skip a check.

## Cost

Zig 0.15.2, x86-64 Linux musl, ReleaseFast without LTO, 32-bit nouns on
an i7-12700K. Three pairs on CPU 14 alternate order, while separate
validation jobs use other cores. Each run starts with a fresh copy of
the same frozen fake ~zod checkpoint at 16 and plays through 143.

| Trial | Stock wall, s | With names, s | Stock RSS, KiB | With names, KiB |
|---|---:|---:|---:|---:|
| 1 | 6.94 | 10.96 | 1,028,124 | 1,481,608 |
| 2 | 6.59 | 11.01 | 1,028,096 | 1,481,560 |
| 3 | 6.63 | 11.03 | 1,028,124 | 1,481,556 |

The initial 4,901,225 boxed nouns take about 2 seconds. Event 17 adds
3,783,870 names in about 2.15 seconds. Events 18–143 add only 45,672
names in total, with a median walk of about 34 microseconds and about
75 ms for all 126 walks. Walk time excludes allocator hooks, logging
and cache destruction. End-to-end replay **costs more** than stock.
The extra 443 MiB at peak makes a selective cache worth testing.

All 128 digests in each trial agree with independent fresh walks
of the same states. The fresh reference names 1,108,902,981 boxed
nouns across the 128 roots. The incremental walks name 8,730,767
(99.2% fewer). Trial 1 takes 4.225 s of walk time. The fresh walks
sum to 536.104 s across six concurrent processes. The two numbers
measure hashing work under different system load. The reference
shares the encoding implementation, so this checks reuse and cache
invalidation. Stock `cram --yolo` on trial 1 produces the same event-143
rock as stock replay. The event-143 kernel digest is
`1d528ccaafcf4372959f81c7cb4be39a360d8cd085f860cf2979e9f965333386`.

## Reproduction

Use a disposable copy per invocation. The log's epoch file
`.urb/log/0i0/data.mdb` has SHA-256
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`.
This fixture is external. Any comparable checkpoint with a sequential
poke workload can exercise the same comparison.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_STATE_DIGEST -p "$out"
bin="$out/x86_64-linux-musl/urbit"
cp -a "$seed16" "$out/inc"
cp -a "$seed16" "$out/ref"
"$bin" play -y -n 143 "$out/inc" >"$out/inc.log" 2>&1
U3_DIGEST_FRESH=0/1 "$bin" play -y -n 143 "$out/ref" >"$out/ref.log" 2>&1
python3 tests/check-state-digests.py "$out/inc.log" "$out/ref.log"
```

For parallel verification, use one fresh copy per remainder and set
`U3_DIGEST_FRESH` to `0/6` through `5/6`. Each process hashes only its
assigned roots with an empty cache. Pass all six reference logs to
the checker. A missing event, duplicate root, mug mismatch or
difference in digest fails the comparison.
