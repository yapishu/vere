# Reading the measurements

Run `python3 -B tests/memo-credits/tables.py` from the repository root.
Positive savings mean less elapsed time. The summaries compare arithmetic
means. Each JSONL line is a single run. Times are in seconds, process peak
RSS in KiB. The live clock includes the commit and agent activation.

The parent includes the warm-bit fix and 30-call admission. The marker
control adds only the road union and GC mark to that parent. The arm is
Hoon 135 with `+squash-pure`. Stock here names unmodified Hoon 135.
Only files named `develop-*` use Vere without either cache PR.

| Timing series | Base | Test | Peak RSS window |
|---|---|---|---|
| arm, docket | Parent | Credits | Worker lifetime |
| stock, desks | Parent | Credits | Worker lifetime |
| wide | Parent 200k | Credits 50k | Update or install |
| both-wide | Parent 200k | Credits 200k | Update or install |
| develop-arm, develop-stock | Develop 50k | Develop 200k | Update |
| aligned-default, aligned-desks | Marker control | Credits | Update or install |
| aligned-wide | Marker control 200k | Credits 200k | Update or install |
| hits-repeat | Marker control | Credits | Worker lifetime |
| hits-self | Marker control | Same binary | Worker lifetime |
| replay | Parent | Credits | No RSS measurement |
| baseline-replay | Parent | Marker control | No RSS measurement |
| matched-replay, placement | Marker control | Credits | No RSS measurement |

Unspecified limits are 50k. The `desks` and `hits-*` series use stock Hoon.
`capacity.json` and `capacity-rss.json` give separate four-way sweeps with
lifetime and update-only peaks. The [screen](screen/) holds exploratory
measurements excluded from the main results.

The offline JSON files use revision 2 for the initial compile. In
`role-*`, revision 3 applies the Admin fix. In the main series, 3 through
7 are the search, log, comment, docket and shared edits. Each SHA-256
covers 25 compiled vases in desk order, each prefixed with its byte count
as a little-endian 64-bit integer. The checker also compares the bytes
directly. `ops` counts interpreter dispatches. The `-reads` files report
matching reads and answers as `trace[revision].cover.slots_result.percent`.
The `-bran` files count all outermost long misses in that arm. The
`-roads` files restrict the count to large matching calls.
