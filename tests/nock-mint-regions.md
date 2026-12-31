# Can mint reuse results across subject types?

A replay of a fake ~zod desk install includes 464,763 calls to the
`mint` jet. Vere hits its own cache on 234,184 calls. The remaining
230,579 bodies account for 273.98 seconds of instrumented time after
excluding overlaps. A shallow read mask finds 15,714 extra matches on
different subjects. **506 of these return a different product.** The
matches with agreeing product fingerprints cover just 0.21 seconds.
The result rules out using this particular mask for evaluation.

## Experiment

`U3_MINT_TRACE` instruments head, tail, cell and fragment access. Each
completed call records an interval of entry numbers, elapsed nanoseconds,
nested jet attempts and mugs of the five key fields and both results.
The subject type is split at binary depth four, stopping early at atoms.
The shallow shape is always retained. A bit marks the edge leading to
each piece if an instrumented operation reads it during this body or a
descendant. The median miss observes 4/7 of the pieces by count.

The stamps use two million address buckets. Aliasing can add reads.
An operation can also pass a whole subtree through unchanged, compare
pointers or inspect data outside these accessors. Unification can move
a read to a different representative. Most importantly, jets are opaque.
These masks approximate observations. They cannot certify a region of
Nock execution. All grouping uses 31-bit mugs, so counts are estimates.
No probe answers a call, changes a memo key or suppresses effects.

The script processes calls in entry order and inserts completed misses
only after their last descendant. It first tries the unbounded exact
five-field key. For the remaining calls, it keeps vet, goal, gene and
battery fixed, then checks the most recent eight entries with the same
shallow shape. Only the stored entry's mask selects the required pieces.
The first match wins. It compares type, formula and product mugs afterward.

| Screen on stock misses | Calls | Covered seconds |
|---|---:|---:|
| Same five fields | 7,123 | 0.398 |
| Different subject, ignore it completely | 119,695 | 33.318 |
| Different subject, any prior matching answer in hindsight | 78,864 | 12.281 |
| Different subject, stored mask matches | 15,714 | 0.603 |
| Mask matches and results agree | 15,208 | 0.210 |
| Mask matches and results differ | 506 | 0.399 |
| Mask and results agree, stored body tries no jet | 13 | 0.000059 |

The last row excludes stored bodies that try a nested jet. Of all
misses, 230,505 try a jet. A larger search of 64 entries yields 16,414
agreements and 508 disagreements. Times exclude nested duplicates
within each row, so different rows can overlap. Instrumentation costs
are included. The hindsight row assumes the desired product is already
known. It gives a ceiling for reusing constant answers under the four
fixed fields. A routing formula could instead produce a changing answer.

| Misses by syntax | Calls | Inputs | Masked keys | Products | Types | Formulas |
|---|---:|---:|---:|---:|---:|---:|
| All | 230,579 | 223,456 | 206,590 | 141,240 | 70,961 | 99,525 |
| %tsgr | 95,333 | 95,129 | 88,980 | 64,105 | 21,755 | 56,997 |
| %wing | 57,943 | 56,562 | 48,524 | 19,851 | 13,162 | 80 |
| %dbug | 34,764 | 32,076 | 31,928 | 29,082 | 18,138 | 27,051 |

A masked key includes the observed mask itself. The number of distinct
keys does not measure the rank of a function. The 80 formulas for
%wing suggest measuring how much time name resolution spends proving
the type and which successful and unsuccessful searches repeat.

## Relocation

The small Hoon test compiles the name x. The original slot is 1.
Prepending one unrelated binding as a cell moves it to 3, and two
move it to 7. The inferred type stays @ud. A wrapping %face named y
hides x. Prepending a shadowing x resolves to slot 2 with type noun.

For each distinct key in the desk trace, the script searches for the
same context with just the outer face removed or the cell tail as its
subject. It finds six face pairs, all with matching products. Four
are direct slots with unchanged axes. Of 579 cell pairs, all have
matching type mugs and 483 have matching product mugs. None has a
direct small slot on both sides. These pairs give no desk evidence
for a general slot rewrite. Composite formulas need a separate analysis.

## Reproduction

Use a disposable copy of an event-15 pier and the same event log.
The epoch file `.urb/log/0i0/data.mdb` has SHA-256
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`.
The fixture is external. The trace contains data-derived fingerprints
and belongs on a trusted machine.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_MINT_TRACE -p "$out"
bin="$out/x86_64-linux-musl/urbit"
cp -a "$seed15" "$out/pier"
"$bin" play -y -n 16 "$out/pier" >"$out/trace" 2>&1
python3 tests/mint-regions.py "$out/trace"
python3 tests/mint-regions.py --limit 64 "$out/trace"
"$bin" eval <tests/mint-relocation.hoon 2>"$out/slots.trace"
```

On an i7-12700K, Zig 0.15.2 x86-64 Linux musl with 32-bit nouns,
the traced install takes 303.40 seconds. Stock and traced replays
produce byte-identical event-16 rocks under stock `cram --yolo`.
The rock SHA-256 is
`ff875249d4d155c3aea0881767c056f119c1fc9ce440af1bba69646759361645`.
