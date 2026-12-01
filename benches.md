# Vere runtime benchmarks by commit

Review branch `review/noun-runtime` through [d7e3c33be3](https://github.com/yapishu/vere/commit/d7e3c33be3002d3591b964452d8f2719628bfcee) · latest comparison [develop 8737fb2e2e](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8) · 1 December 2026 · [Commit index](#commit-index)

Metagrab classifies eight large HTTP error responses in **35.6–53.1% less time on the 32-bit loom and 44.2–63.7% less on 64-bit** than the preceding review. Computing the tape length of the deployed Hoon source takes **17.0% and 24.1% less time**, respectively. [d7e3c33be3](https://github.com/yapishu/vere/commit/d7e3c33be3002d3591b964452d8f2719628bfcee) · [Measurements](#change-d7e3c33be3)

Metagrab extracts metadata from six Tlon HTML pages in **27.0% less time on the 32-bit loom and 22.1% less on 64-bit** than the preceding review. Excluding the largest page saves **33.2% and 28.8%**. The full 32-bit review takes **6.274 ms** for all six, down from **41.886 ms on develop**. [6392fd5dd6](https://github.com/yapishu/vere/commit/6392fd5dd65ca44c58a4d2cdac244640d4c7db4e) · [Measurements](#change-6392fd5dd6)

Metagrab classifies six HTTP 200 responses in **72.1% / 69.0% less time** than the preceding review on the 32- and 64-bit looms. Excluding the largest page still saves **37.6% / 38.5%**. [0c31bfd2a1](https://github.com/yapishu/vere/commit/0c31bfd2a1309ba1cbe2ac4baeea9dc960fd6ea1) · [Measurements](#change-0c31bfd2a1)

Notify builds 64 mixed forms in **32.6% / 30.6% less time** than the preceding review on the 32- and 64-bit looms. Printing 128 parsed URLs takes **27.3% / 22.1% less time**. Building one signed notification request takes 1.9% less time on the 32-bit loom and 1.7% more on the 64-bit loom. [3159c27c7b](https://github.com/yapishu/vere/commit/3159c27c7b848441fe58c3da14ba2d0a00f86f0e) · [Measurements](#change-3159c27c7b)

Classifying eight distinct large HTTP error bodies with Metagrab takes **18.2–27.5% less time on the 32-bit loom** and **3.9–7.6% less on 64-bit** than the preceding review. The range covers a marker at the start, at the end and absent. On a single large response the change is mixed. [836a2720c6](https://github.com/yapishu/vere/commit/836a2720c6d67b3f8567b7998b73d6005601e281) · [Returning a cell to a partially free page](#change-836a2720c6)

Dojo renders the CSV library’s syntax tree at 80 columns in **46.3% / 46.4% less time** than the preceding review on the 32- and 64-bit looms. Printing 128 paths from the base desk, including their type and value description, takes **16.9% / 14.2% less time**. [8ba06eaf03](https://github.com/yapishu/vere/commit/8ba06eaf03bff4385427a96e3515340276c77d6d) · [Streaming fragments into a rendered list](#change-8ba06eaf03)

Describing and printing the CSV library’s syntax tree in Dojo takes **22.8% / 20.8% less time** than the preceding review on the 32- and 64-bit looms. Matching the typed CSV value alone takes **41.7% / 39.5% less time**. The complete operation on the 32-bit review takes **74.0% less time than develop**. [b85afc12d4](https://github.com/yapishu/vere/commit/b85afc12d4ccd61ba2bcbdcc5dc5ab60353181cd) · [Rejecting a tuple at its first literal](#change-b85afc12d4)

Dojo renders the CSV library’s syntax tree at 80 columns in **68.6% / 66.0% less time** than the preceding review on the 32- and 64-bit looms. Including the work to describe the tree, the reductions are **29.7% / 29.8%**. The full 32-bit review takes **66.2% less time than develop** on that combined operation. [c7ed6f4806](https://github.com/yapishu/vere/commit/c7ed6f480692e01ef6b889c0c73d430cdfc373f4) · [Rendering a tree of list fragments](#change-c7ed6f4806)

Indenting 128 tapes to varying depths takes **84.9% / 82.9% less time** than the preceding review on the 32- and 64-bit looms. Dojo renders the syntax tree of Eyre’s `+find-channel-mode` at 32 columns in **17.3% / 13.4% less time**, or **42.5% less time than develop** on 32-bit. [b4bf553f1d](https://github.com/yapishu/vere/commit/b4bf553f1d4922b94a0494fdf6728f22d9de5060) · [Building a counted list prefix](#change-b4bf553f1d)

Parsing the Hoon source takes **16.7% / 15.0% less time** than the preceding review on the 32- and 64-bit looms. Parsing Zuse takes **17.3% / 16.9% less time**. The 32-bit review parses Hoon in **61.5% less time than develop**. [d7141e020a](https://github.com/yapishu/vere/commit/d7141e020a8ead5d8999ca6847e1aad3b106b593) · [Rejecting a parser at its first character](#change-d7141e020a)

Metagrab expands an absolute link across 57 base URLs in **15.3% / 7.3% less time** than the preceding review on the 32- and 64-bit looms. The 32-bit review takes **74.0% less time than develop** on this batch. [6d97f982a6](https://github.com/yapishu/vere/commit/6d97f982a62cce167e171709b3c01024421083bc) · [Parser timings and ship memory](#change-6d97f982a6)

Metagrab expands a link across 57 base URLs in **15.2% / 24.4% less time for relative links** and **16.1% / 13.7% less time for absolute links** than the preceding review on the 32- and 64-bit looms. The 32-bit release takes **64.4% less time than develop** on the relative batch. [8900826734](https://github.com/yapishu/vere/commit/8900826734d1fb37abe23c1d146c13cbdce19c92) · [Application timings and ship memory](#change-8900826734)

Metagrab expands relative links across 57 base URLs in **18.5% / 19.4% less time** than the preceding review on the 32- and 64-bit looms. On the 32-bit loom the full review takes **59.8% less time than develop**. [2daa7b204a](https://github.com/yapishu/vere/commit/2daa7b204aeee4dc87690f7233737f57b260b1cd) · [Application timings and ship memory](#change-2daa7b204a)

HTTP utilities parses 60 request targets in **13.1% / 16.2% less time** than the preceding review on the 32- and 64-bit looms. Metagrab expands an absolute link against 57 base URLs in **13.5% / 10.5% less time**. A single absolute link takes **7.3% / 4.1% less time**. [17e4938451](https://github.com/yapishu/vere/commit/17e49384514f9ab9d5e1e4bd027a598a61413563) · [Application timings, single requests and ship memory](#change-17e4938451)

Parsing 128 mixed-case HTTPS URLs takes **14.9% / 14.9% less time** on the 32- and 64-bit looms than on the preceding review. Tlon’s Metagrab expands a relative link against 57 base URLs in **8.6% / 6.1% less time**. [Implementation e375b392f2](https://github.com/yapishu/vere/commit/e375b392f2b60382a9e89575e43a51813bfd069d) · [Measurements](#change-e375b392f2)

Harness message-history search takes **75.3% / 73.6% less time** for an absent term on the 32- and 64-bit looms. A common term takes **56.0% / 54.1% less time** than the preceding review. [Implementation a1a7de2b0c](https://github.com/yapishu/vere/commit/a1a7de2b0cb2d599a3dd375c99ee4b51add25e85) · [History pages, HTTP and tape workloads](#change-a1a7de2b0c)

On 128 lines, case-insensitive Channels search takes **26.9–38.8% less time** than the preceding review. The public DM matcher searches 128 formatted stories in **25.8–38.6% less time**. Both ranges cover hits, misses and the two loom widths. [Implementation 68730d6f00](https://github.com/yapishu/vere/commit/68730d6f00c6cac58d169c7ca81b841e811b1ff7) · [Byte ranges, search timings and memory](#change-68730d6f00)

Case-insensitive Channels search over 128 public text lines takes **11.1–14.1% less time** than the preceding review across hits, misses and the two loom widths. Searching 128 formatted direct-message stories takes **10.7–13.3% less time**. [Implementation 3c9ac11b47](https://github.com/yapishu/vere/commit/3c9ac11b475616e05cb3f24b9a668d0a71be6e47) · [Search timings and ship memory](#change-3c9ac11b47)

On a Kelvin 135 checkpoint saved by the preceding review, searching 100 notes for an absent term takes **53.1% less time**. A term found in 85 notes takes **23.1% less time**. Both runs use the compiled search gate on the saved pier. [Implementation e7146598bc](https://github.com/yapishu/vere/commit/e7146598bc8fb709d1f1489a282d6fe4ac58e2a4) · [Note search timings and memory](#change-e7146598bc)

On two Kelvin 135 fake ship boots, decoding 256 complete Tlon Presence actions takes **44.8–45.0% less time** on the 32-bit review stack than on develop. King and worker together use **61.8–62.2 MiB less PSS**. The preceding review takes within 1.3% of the merged review time on this workload. [Merge](https://github.com/yapishu/vere/commit/7d869d09ecb94e97e54fae2b0c66fafaebf9db2a) · [Presence timings and memory](#change-7d869d09ec)

On the merged develop allocator, the object reader takes 2.63 ms for 256 Contacts records versus 3.36 ms with the reader bypassed and 24.36 ms on develop. The matched reader adds 0.16 MiB of ship PSS on this 32-bit workload. [58c0580af4](https://github.com/yapishu/vere/commit/58c0580af4bc0610dba28b56646941232b6a6379) · [Merged timings and memory](#change-58c0580af4)

Across the two loom widths, decoding 256 Contacts records takes **20.5–21.1% less time** than the preceding review. Tlon Presence decodes 256 three-field display objects in **36.5–52.3% less time**. [a0ce98b324](https://github.com/yapishu/vere/commit/a0ce98b324b75eff5bbd6be71b05ca4ed31fbc5f) · [Object decoder timings and allocations](#change-a0ce98b324)

Parsing dates and grouped numbers reduces the time to decode 256 five-field Contacts records by **70.6–73.9%** against the preceding review across the two loom widths. Hooks decodes 256 January schedules in **83.5–85.0% less time**. [d909ec3395](https://github.com/yapishu/vere/commit/d909ec33952ba61fa92bdc7c88ed1f0d1d452c48) · [9b88e70d5c](https://github.com/yapishu/vere/commit/9b88e70d5c5935c584aac55890e4f49460af4540) · [Application timings and memory](#change-9b88e70d5c)

Gora sorts and renders 256 ticket rows in **88.4–89.3% less time** than the preceding review across the two loom widths. Buckets encodes 512 request responses with varying expiry dates in **94.6–94.9% less time**. [7e21a5a5e5](https://github.com/yapishu/vere/commit/7e21a5a5e5395f06f3191ffaa08c5f91ea362a43) · [Date printing and allocation counts](#change-7e21a5a5e5)

On Clay-compiled application code, Steward’s original `on-peek` serves a 25-run page from 4,096 mixed records in **44.8–51.7% less time** than the preceding review across the two loom widths. Searching a 4,096-note notebook takes **85.3–86.8% less time**. [a4d67756b0](https://github.com/yapishu/vere/commit/a4d67756b001b962733c21eaca1cbc6219433548) · [f9c25132a9](https://github.com/yapishu/vere/commit/f9c25132a9bf92bea1bb25c9cd599e95a364233e) · [128bd38b0f](https://github.com/yapishu/vere/commit/128bd38b0f1ac430cbf873b9352a3f4e3617fc56) · [Application timings and allocations](#change-128bd38b0f)

A complete Steward cron page over 4,096 mixed run records takes **18.9–24.1% less time** than the preceding review across the two loom widths. It allocates **35,460 fewer noun cells** on the 32-bit loom. [6b616102b9](https://github.com/yapishu/vere/commit/6b616102b9971177e36c7f36e2242ba8716db145) · [Passing literal samples directly to jet workers](#change-6b616102b9)

Two changes to record sorting cut the time to search a 4,096-note notebook in Tlon Notes by **38.8–42.3%** against the preceding review. Recognizing the order after one comparison saves **27.0–28.5%**. Sorting note IDs by digit saves another **16.2–19.3%**. [38c249ab67](https://github.com/yapishu/vere/commit/38c249ab675d164ef432944d222a9b88caed6d6a) · [e6b5fb3f0c](https://github.com/yapishu/vere/commit/e6b5fb3f0cbbe4d5ef73c0eb8947ea8a21ae0a0d) · [Search, ticket and pagination benchmarks](#change-38c249ab67)

Tlon Notes searches a 4,096-note notebook with a 100-note budget in **65.3–72.9% less time** than the preceding review across the two loom widths. Sorting 1,024 Gora ticket records by timestamp takes **78.4–79.2% less time**. [bb0dcc3045](https://github.com/yapishu/vere/commit/bb0dcc3045006f1bd931ec90b90821f10c98381a) · [Sorting records by a verified numeric field](#change-bb0dcc3045)

Selecting peers with the public Serval tracker formula takes **14.8–20.5% less time at 16 peers** and **45.1–45.5% less at 256 peers** than on the preceding review across the two loom widths. [6f32a9df58](https://github.com/yapishu/vere/commit/6f32a9df58763aa0ff20d7ec19d43ff4a2bb99de) · [Computing mug-order sort keys once per element](#change-6f32a9df58)

Sorting 540 paths from the base desk by mug takes **14.0–17.5% less time** than on the preceding review across the two loom widths. Sorting 4,096 type keys takes **13.7–17.1% less time**. [4bd5eee711](https://github.com/yapishu/vere/commit/4bd5eee7117e0acc8e5cea30f0e62d8894b73b14) · [Reading the mug before walking a noun](#change-4bd5eee711)

A batch of 12,288 field lookups through previously expanded types takes **11.1–11.9% less time** than on the preceding review across the two loom widths. The recorded 32-bit desk rebuild allocates **6,593,118 fewer memo-key cells**. [8fd3108da3](https://github.com/yapishu/vere/commit/8fd3108da319f03b79aff2f6eb6052ad3cffd053) · [Matching type expansions through shared subtrees](#change-8fd3108da3)

On 15 unions reconstructed from recorded compiler inputs, `+wrap:ut` takes **20.3–22.9% less time** and `+take:ut` takes **13.6–16.7% less time** than on the preceding review across the two loom widths. [e5b8c42f9b](https://github.com/yapishu/vere/commit/e5b8c42f9b4e05c34567ddc260684afbf9889f8f) · [Reusing edited cores in mapped gate calls](#change-e5b8c42f9b)

Complete Clay directory and hash reads take **19.3–26.4% less time** than on the preceding review across the two loom widths. The captured filter itself takes **85.3–86.5% less time**. [25f84fd0f1](https://github.com/yapishu/vere/commit/25f84fd0f1c44efd911f93ba1974cea913e37d3d) · [Comparing path prefixes in Clay reads](#change-25f84fd0f1)

Packing the 164,363-byte Lull source tape into an atom takes **49.2–51.3% less time** than on the preceding review across the two loom widths. [185b68afdf](https://github.com/yapishu/vere/commit/185b68afdf84064c15407afa8fc1472f4fca9826) · [Packing byte tapes into atoms](#change-185b68afdf)

Resolving 99 channel citations from the public Tlon fixture takes **37.8–39.1% less time** than on the preceding review across the two loom widths. Scanning the mapped characters directly allocates **71,064 fewer noun cells**. [efe3344192](https://github.com/yapishu/vere/commit/efe3344192f155125b44ccac2beba9cb481f1a53) · [Scanning mapped character parsers](#change-efe3344192)

Resolving channel citations for 10 posts and 89 replies from the public Tlon fixture takes **41.3–45.0% less time** than on the preceding review across the two loom widths. The conversion allocates **34,968 fewer noun cells** across the 99 citations. [1e1bdb5bed](https://github.com/yapishu/vere/commit/1e1bdb5bed95dd6188d10d2a207dc12f23721c4b) · [Grouping digits in arithmetic folds](#change-1e1bdb5bed)

Decoding 256 fresh Metagrab header lists takes **22.6–27.9% less time** than on the preceding review. A complete parse of one 8,192-digit base-32 atom takes **59.8–86.6% less time** across the two loom widths. [b1e57a4e9f](https://github.com/yapishu/vere/commit/b1e57a4e9ff5840c7ab877d2757e53f7518d1700) · [Packing power-of-two digit folds](#change-b1e57a4e9f)

Reading the URL, headers and method from 256 fresh Metagrab reply wires takes **83.1–84.4% less time** than on the preceding review across the two loom widths. For 58 URLs taken from Tlon desk source, reading the same fields takes **63.5–66.2% less time**. [8a0e14cd39](https://github.com/yapishu/vere/commit/8a0e14cd39064a2ed73462580e6f4499ba16fbbf) · [Reading text from reply wires and search paths](#change-8a0e14cd39)

Building 256 Metagrab request cards for fresh URLs takes **99.1% less time** than on the preceding review on both loom widths. A recorded event that formats 72 text atoms takes **69% less worker CPU** across 12 paired replays. [20831563ab](https://github.com/yapishu/vere/commit/20831563ab699efa87961ac68555335895e5633f) · [Text atoms in request paths](#change-20831563ab)

Encoding a fresh set of 512 planets as JSON text takes **96% less time** than on the preceding review on both loom widths. Including creation of the set from numeric ship IDs saves **90–91%**. [2e8563c027](https://github.com/yapishu/vere/commit/2e8563c027af2b52f88ceaf112972d995a16c935) · [Ship names in Groups JSON](#change-2e8563c027)

Expanding captured tagged unions takes **29.7–55.6% less time** on the two loom widths than on the primitive-mold commit. The desk rebuild handles 17,482 union expansions in C and allocates **31,530,335 fewer cells**. [240617678a](https://github.com/yapishu/vere/commit/240617678a52f3a173560c947ac1581a2b8e2e90) · [Tagged unions and choice molds](#change-240617678a)

Expanding primitive molds from the compiler capture takes **66.3–82.2% less time** than on the preceding review. The desk rebuild allocates 4,230,757 fewer cells. [d45fbab1d5](https://github.com/yapishu/vere/commit/d45fbab1d5c28a99fa5ee639250d99ecbba42187) · [Primitive mold samples](#change-d45fbab1d5)

Inferring the types of 32 freshly named record molds takes **49.7–56.5% less time** on the two loom widths in a live Kelvin 135 Dojo. The desk rebuild uses the shared traversal 90,320 times and allocates **13,255,343 fewer cells** (0.94%). [41c03924fa](https://github.com/yapishu/vere/commit/41c03924fa99c55fd49cda571b2b36290c152163) · [Mold samples and normalizers](#change-41c03924fa)

Expanding mold references and builder applications takes **81.1% less time on the 32-bit loom and 79.2% less on the 64-bit loom** than on the preceding review. Among 2,048 expansions drawn from a full desk rebuild, including other mold forms, one pass takes **12.9% less time** and expansion to a fixed point takes **18.2% less time**. The complete desk event allocates 4,476,544 fewer cells. [83b775254a](https://github.com/yapishu/vere/commit/83b775254a3add02a660573b0c69b49745a0f861) · [Indirect mold factories](#change-83b775254a)

Passing two sample fields straight to a registered jet takes **22.5–31.6% less time on the 32-bit loom and 18.6–32.5% less on the 64-bit loom** across seven live workloads of 65,536 records. A Kelvin 135 desk rebuild takes this path 7,489,011 times and allocates 21,917,410 fewer cells (1.53%). [Implementation 0acd3925a0](https://github.com/yapishu/vere/commit/0acd3925a02f2f27d7e474878856a7cebcdbddab) · [Paired samples in Nock gate calls](#change-0acd3925a0)

Checking 512 parsed numeric subject compositions takes **29.4% less time on the 32-bit loom and 28.3% less on the 64-bit loom** than on the preceding review. Inside a Kelvin 135 desk rebuild, the same 42,542 composed reads take 155.2 → 10.6 ms of worker CPU. [Implementation 60e709ec40](https://github.com/yapishu/vere/commit/60e709ec40fc38450374293f7f9a9c37a9003cf5) · [Wet-gate slot compositions](#change-60e709ec40)

Compiling 128 applied wet gates that contain an equality-based conditional takes **14.8–16.1% less time** than on the preceding review in a live Kelvin 135 Dojo on two loom widths. The three-build comparison on the 32-bit loom measures 13.759 ms on develop, 4.306 ms on the preceding review and 3.810 ms with this change. [d396e4afac](https://github.com/yapishu/vere/commit/d396e4afacd5b0f196bcb15819e0467010b3365b) · [Conditionals in wet-gate type checking](#change-d396e4afac)

Compiling 128 applied wet gates with two local bindings takes **10.1–11.6% less time** than on the preceding review across three live Kelvin 135 fake-ship comparisons. Checking 512 two-push expressions directly takes **39–40% less time** on both loom widths in the signed-build comparison. [Implementation 4396b0e69d](https://github.com/yapishu/vere/commit/4396b0e69d28ef103a6372e327079e1d422eac9c) · [Wet-gate subject pushes](#change-4396b0e69d)

Checking 1,024 deferred type references takes **16.6% less time on the 32-bit loom and 15.8% less on the 64-bit loom** than on the preceding review. Checking two levels of deferred types takes **20.1% and 19.5% less time**. Whole Hoon, Lull, and Zuse compiler timings show no repeatable gain. [c5e8382dda](https://github.com/yapishu/vere/commit/c5e8382dda54b8dd9dde8e4a2d942bef785b57ec) · [Nesting checks on deferred types](#change-c5e8382dda)

Inferring the types of 1,024 parsed Hoon assertions takes **1.000 ms** on review, **2.385 ms** on the preceding review and **9.453 ms** on develop. Across four live fake-ship sessions on two loom widths, eight passes over 205 conditionals from real compiler events take **52.0–72.2% less time** than on the preceding review. A full desk rebuild takes 59.450 → 59.365 s in separate single-core pairs. [949a0ecc46](https://github.com/yapishu/vere/commit/949a0ecc46bad451f636047b333ede7ee1303a2a) · [Conditional type inference](#change-949a0ecc46)

When a compiler expression pushes a value and then selects it, Vere can infer its type directly. In three live fake-ship sessions, expanding 205 type legs built from captured compiler expressions takes **24.9–42.6% less time** than on the preceding review. Batches of 1,024 legs with three intervening pushes take **56.0–65.9% less time**. [6594be857f](https://github.com/yapishu/vere/commit/6594be857f7ae845854fafc8f0131225a5a0a5e7) · [Type projection measurements](#change-6594be857f)

On a Kelvin 135 desk rebuild, Vere handles **10,164 more edits through union types** in C. A sample of those compiler calls takes **90.8% less CPU time** than the Hoon body. In live Dojo batches of 2,048 writes through unions, the reduction is **89.9–92.4%** against the preceding review. [57bbb81289](https://github.com/yapishu/vere/commit/57bbb8128949b35024d0a2082a29b1c0bcf0b159) · [Union type edits](#change-57bbb81289)

On a Kelvin 135 desk rebuild, `+toss` makes **2,570,958 fewer noun cells** across 1,061,912 compiler calls (25.1% fewer). On sampled calls from that event, editing a field that keeps its arm list takes **51.5–52.1% less CPU time**. The other successful edits take **16.5–16.8% less CPU time**. [f9b3bd1a3d](https://github.com/yapishu/vere/commit/f9b3bd1a3ddc435e3f49d87fe79f64ffaafd3717) · [Type edit measurements](#change-f9b3bd1a3d)

On a Kelvin 135 desk rebuild, comparing the repeated type leg in a `+rest` memo key once reduces sampled lookup time by **17.6–19.2%** in two runs. Expanding the same 2,048 field types four times in a live Dojo takes **15.7–18.6% less time** than on the preceding review. [23f8e099c2](https://github.com/yapishu/vere/commit/23f8e099c2ce584c376c5648025683b6d46728ad)

Replaying compiler arm lookups on the four chapter trees with the most node visits during a Kelvin 135 Lull compilation takes **66.3–76.2% less CPU time** than on the preceding review. In the full desk rebuild, sampled time per `+loot` call falls **33.3%**. The shared table fits in existing page padding. [3e86f94e6c](https://github.com/yapishu/vere/commit/3e86f94e6c763d1fa3fcf5ddd4238f54fcadf5dc)

On a Kelvin 135 desk rebuild, Vere reuses 1,678,724 of 7,904,207 compiler arm lookups. Sampled time per lookup falls **30.6%** against the preceding review. A live batch of 1,664 successful lookups takes **22.5–26.7% less time** across three Dojo sessions. [1ee5e52f79](https://github.com/yapishu/vere/commit/1ee5e52f791add12f72701cfd8bdd74cbb5c6a25)

Across three live Kelvin 135 Dojo sessions, composing 12,288 tree paths with `+peg` takes **29.8–33.3% less time** than on the preceding review. Adding the same pairs takes **27.9–29.0% less time**. The paths come from a desk rebuild and two compiler events. [212cc4421a](https://github.com/yapishu/vere/commit/212cc4421a39e9a7177b6dcf607b84e98a90c4a6)

On the 21.8 MB noun captured inside a Kelvin 135 receive event, computing the Nock mug takes **49.8% less CPU time** than on the preceding review. Decoding and mugging eight 32 KiB source chunks in a live Dojo takes **26–38% less time** across three runs. [4356a1207d](https://github.com/yapishu/vere/commit/4356a1207d1fbaa35dc4ff284a28b82b821955fc)

On a Kelvin 135 fake ~zod, assembling byte fields without copying a complete input atom cuts worker CPU time **7.6–11.2% across six receive events** in two comparisons against the preceding review. Replay peak RSS falls by **20.5–20.6 MiB**. Joining 4,841 Lull source lines in a live Dojo takes **26–28% less time** across two runs. [8c7f4c5f28](https://github.com/yapishu/vere/commit/8c7f4c5f28eb4665727fc30eeb330741dfaf0fce)

On six jam streams captured inside Kelvin 135 `%receive` events, decoding the payloads takes **39.4% less CPU time on the first pass and 49.1% less on repeated passes** than on the preceding review. [fee2af07ea](https://github.com/yapishu/vere/commit/fee2af07eaa8bbb3c5bb091c658c2ee405bc54cc)

On a Kelvin 135 fake ~zod, promoting 104.5 MB of large atoms from six `%receive` events takes **28.3% less CPU time** than on the preceding review. The largest of those events takes **8.0–8.5% less CPU time** across two series. [401377c8f2](https://github.com/yapishu/vere/commit/401377c8f25aec755ed96e87e4f88634e5829cec)

On Kelvin 135, compiling Lull from two fixed starting checkpoints takes **13.5–18.0% less time** than on the preceding review. A separate three-binary comparison measures **8.3% less time**. A child road counts nested memo lookups to identify results that are expensive to recompute. It gives those entries up to four additional CLOCK passes. [3b5be6d26c](https://github.com/yapishu/vere/commit/3b5be6d26cf933987d88921837d0622319f3cb00)

In two live Kelvin 135 Dojos, Hoon’s prettyprinter escapes the 4,841 lines of its Lull source as yarns in **19.3–20.7% less time** than on the preceding review. Building a set from the line hashes takes **13.6–14.1% less time**. The desk rebuild passes the set or map and its key directly through **14,373,316** nested door calls. [0bb2d1f40c](https://github.com/yapishu/vere/commit/0bb2d1f40cc982a098b46ee28ba7ebe873ef67d6)

Sorting the first 4,096 Lull source bytes in a live Dojo takes **99.5% less time** than on the preceding review. Extracting and sorting acknowledgement numbers from a synthetic 4,096-entry map with the Ames expression takes **59.0–60.4% less time**, including construction of the key set. [34bf418767](https://github.com/yapishu/vere/commit/34bf41876735e32201d0e21aa1e71e8a311f6b06)

The Kelvin 135 desk rebuild passes sample fields directly through **12,427,146** literal gates, avoiding **24,854,292 temporary gate cells**. In two live Dojos, reading the first branch and remaining path of axes sampled from the rebuild takes **30.4–31.6% less time** than on the preceding review. [472cfcaa1c](https://github.com/yapishu/vere/commit/472cfcaa1c1ac39e407b7d6049ae4ec66b0a495b)

In two live Kelvin 135 Dojos, summing the Lull source byte list with `+roll` and `+add` takes **44.1–45.4% less time** than on the preceding review. Sorting the first 4,096 bytes with `+lth` takes **60.4–61.1% less time**. [e3a773afcc](https://github.com/yapishu/vere/commit/e3a773afcc96febed06a36e149f05bf8355527d3)

In two live Kelvin 135 Dojos, applying a runtime-selected Nock formula to 4,842 Lull source lines takes **19.9–20.1% less time** to identify blank lines and **19.3–24.6% less time** to read the text field from each record. The desk rebuild avoids **13,181,957 temporary bytecode-cache keys**. [daf1081039](https://github.com/yapishu/vere/commit/daf1081039610cbcffec8c1cb6769db0399e2dbe)

On the Vere source manifest, updating all 1,329 entries in the path-to-blob map takes **28.0% less time on the 32-bit loom and 20.3% less on the 64-bit loom** than on the preceding review. In a live Kelvin 135 Dojo, building a map from Lull source chunks takes **15.8% less time** and updating its values takes **12.2% less time**. [211fe35281](https://github.com/yapishu/vere/commit/211fe3528138bfb808ffa6a72bee48f518b9cde0)

In two live Kelvin 135 Dojos, 4,096 checks against the universal noun type take **15.2–15.5% less time** than on the preceding review. A mixed batch of 140 captured compiler queries takes **7.9–9.1% less time**. The desk rebuild executes the optimized core construction and registration sequence **17,771,407 times**. [3277005f80](https://github.com/yapishu/vere/commit/3277005f8084981efa84ee55f32b4d0dac305035)

Across two live Kelvin 135 Dojos, inferring types for 85 distinct named expressions captured during compilation takes **44.1–44.8% less time** than on the preceding review. The event-16 desk rebuild constructs **2,208,055 fewer noun cells** and takes 66.00 s versus 65.84 s. [79dd3b90f8](https://github.com/yapishu/vere/commit/79dd3b90f84a88ba240e00e65efd11dae3fdf48b)

In two live Kelvin 135 Dojos, expanding 2,048 distinct type legs takes **31.1–35.5% less time** than on the preceding review for literal atoms, casts and field reads. With 2,048 legs already active, the cast batch takes **17.5–21.4% less time**. The event-16 desk rebuild expands **580,031** legs on cache misses. [bb44c08e87](https://github.com/yapishu/vere/commit/bb44c08e8718237f86f56c4eb30bcd633e82b2fd)

In two live Kelvin 135 Dojos, type inference on casts captured during Hoon, Lull and Zuse compilation takes **25.6–26.5% less time** than on the preceding review. Compiling 4,096 distinct casts to an atom mold with `+mint` takes **14.9–18.5% less time**. The event-16 desk rebuild reaches the new cases **798,153 times**. [6008a021a6](https://github.com/yapishu/vere/commit/6008a021a68f1be1f7ecb60adad68ef256fc801d)

Resolving wings in the Kelvin 135 event-16 desk rebuild avoids **24,880,615 temporary cell allocations**. Its 2.30 million single-axis lookups use **16.4% fewer ticks per sampled call**. In two live Dojos, 4,096 one-axis lookups take **5.2–8.1% less time** and four-axis lookups take **23.0–28.9% less time** than the preceding review. [6c6fe6ce10](https://github.com/yapishu/vere/commit/6c6fe6ce10b3ac166814abaaabfb28290b8842ad) · [c8cf33d0e9](https://github.com/yapishu/vere/commit/c8cf33d0e91902710d6d469c81daccf5fe70fedf)

On literals captured during Hoon, Lull and Zuse compilation, inferring their types in a live Dojo takes **20.3–22.2% less time** than on the preceding review. The desk rebuild takes this path **657,089 times**. [26e40d60b2](https://github.com/yapishu/vere/commit/26e40d60b2a678f26e76f8d20830d7cffcfe3b55)

In two live Kelvin 135 Dojos, 16,384 calls alternating between addition and multiplication with new operands take **37.5–42.0% less time** than on the preceding review. Applying four different character parser rules takes **17.7–19.5% less time**. Building jet-location checks directly eliminates **10,247,276 temporary cell allocations** in the event-16 desk rebuild. [68a187db4e](https://github.com/yapishu/vere/commit/68a187db4ebb4ceb2e35d53f2c0cbee1fb8b9d05) · [e613545fa2](https://github.com/yapishu/vere/commit/e613545fa2790f8d49cb0e8266e5dc964140a4f8)

In two live Kelvin 135 Dojos, 2,048 parser calls that match the last of 32 alternatives take **13.6–13.7% less time** than on the preceding review. A loop of 32,768 integer calculations takes **10.1–10.2% less time**. The event-16 desk rebuild avoids **16,403,984 temporary cell allocations**. [87bcd429bb](https://github.com/yapishu/vere/commit/87bcd429bb89b82149630829e1144ba2ec43793e)

Across two live Kelvin 135 Dojos, appending an empty list to 32 lists of 4,096 items takes **30.6–35.6% less time** than on the preceding review. The event-16 desk rebuild avoids **2,440,381 list cell allocations** across `+scag` and `+weld`. [b851065784](https://github.com/yapishu/vere/commit/b8510657843b062fc0374f0b6473a0f899d04531)

The Kelvin 135 event-16 desk rebuild avoids **5,224,903 pair allocations** across 5,455,359 calls to `+cell` and `+face`. Keeping 8,192 distinct results alongside their inputs costs **50% less additional noun storage** on both loom widths. [fba3eac77a](https://github.com/yapishu/vere/commit/fba3eac77a583e912b51ad64d6c868bcbf00b217)

In two live Kelvin 135 Dojos, merging pairs of single-key edits to the same 4,096-key set takes **65.2–67.7% less time** than on the preceding review. Merging two 256-key sets with 128 common keys takes **32.8–36.6% less time**. Retaining the 16 merged revisions adds **928 bytes** on the default loom, down from **2,097,888 bytes** with the inputs still live. [f7071de521](https://github.com/yapishu/vere/commit/f7071de521d054cd14113739542a000f010ca99c)

In two live Kelvin 135 Dojos, building 64 type unions with 256 alternatives each takes **87.6–87.9% less time** than on the preceding review. Constructing 8,192 singleton unions takes **22.3–32.2% less time**. [1ca92b8bb5](https://github.com/yapishu/vere/commit/1ca92b8bb5f76104d4ce765ebaec845b571a6112)

In two live Kelvin 135 Dojos, subtracting a 64-literal union from a 256-literal union takes **99.4–99.5% less time** than on the preceding review. Removing one literal from the 256-literal union takes **89.2–89.5% less time**. [a4a9e833c1](https://github.com/yapishu/vere/commit/a4a9e833c1889ffb2f520700797234f17709d027)

In two live Kelvin 135 Dojos, intersecting 256 tagged records with a 64-way union takes **79.2–79.8% less time on hits** and **80.8–81.8% less on misses** than on the preceding review. Intersecting a 16-way union with a 12-way union takes **56.2–57.0% less time**. [08ca6c937d](https://github.com/yapishu/vere/commit/08ca6c937dc25bc38b7cfde25b28999cad4b7213)

In two live Kelvin 135 Dojos, comparing 6,144 saved floating-point values with the math library’s `+all-close` takes **79.3–81.1% less time** than on the preceding review. Sole computes the undo records for 256 possible deletions in an 8,192-character buffer in **86.5–87.1% less time**. [9eeefbb66f](https://github.com/yapishu/vere/commit/9eeefbb66f73082da21f06e9a6fbacaa94b47139)

In a live Kelvin 135 Dojo, evaluating 512 fresh formulas that parse decimal text with `+slaw` takes **12.5–15.2% less time** than on the preceding review across two boots. Each formula includes its own request ID. [b7457d5253](https://github.com/yapishu/vere/commit/b7457d5253a5a74956afc395bfe28b825a63646b)

In a live Kelvin 135 Dojo, classifying 32,768 Hoon expressions by 32 rune tags takes **10.9–15.0% less time** than on the preceding review across two boots. Compiling 51 case-bearing formulas captured from Hoon, Lull and Zuse emits **10.8% fewer bytecode bytes** on both loom widths. [9a5e8f5185](https://github.com/yapishu/vere/commit/9a5e8f5185623e463c539d6902b39a074c5b2818)

A Hoon fixed-point scan over 65,536 source bytes takes **25.5–28.3% less time** than on the preceding review across two boots. Repeatedly expanding 128 captured Hoon compiler inputs to a fixed point takes **8.0–10.8% less time**. In real Hoon, Lull and Zuse compilations, the sampled comparison and its continuation use **25.5–30.0% fewer cycles**. [7deaab1acb](https://github.com/yapishu/vere/commit/7deaab1acbd1288615aaa01a4fc8ab05b4b3f4fc)

Comparing two copies of the first 65,536 bytes of the ship’s Hoon source in a live Dojo takes **20.5–35.3% less time** than on the preceding review across three field layouts and two boots. Cold replay executes **8.73 million** eligible pairs of Nock 10 edits. [e8c7e899d0](https://github.com/yapishu/vere/commit/e8c7e899d03c5f327a0d6e42a9a91eeb79049c4a)

Writing the existing field back with Nock 10 takes **47.9% less time** on a 32-bit loom across 364 field positions in decoded ship events. Writing a fixed replacement to those positions takes **2.2% less time**. [008e675a30](https://github.com/yapishu/vere/commit/008e675a3079540428b4e3d81cd06d48c91aefa3)

In a running Kelvin 135 Dojo, reconstructing a cell from axes 14 and 15 of 32,768 generated records takes **22.1–25.3% less time** across two boots. On the 141 ship records with those fields, the compiled Nock read takes **31.2% less time** on the 32-bit loom. [8f9a769e5c](https://github.com/yapishu/vere/commit/8f9a769e5cee8b4567625761b3a8cb9b61a88741)

Across two live Kelvin 135 fake ~zod boots, comparing 20,000 pairs of integers with `+mor` takes **15.5–19.4% less time** than on the preceding review. Maps and sets use this gate to order nodes by heap priority. [237752965a](https://github.com/yapishu/vere/commit/237752965a54e0c4ccaa4c3d102a4c87797c74d9)

During Hoon, Lull and Zuse compilation, searching for a battery in the jet registry takes **20.2–25.7% less time** than on the preceding review. A search skips child roads with zero registered batteries. [bddf8ae0dc](https://github.com/yapishu/vere/commit/bddf8ae0dcc0529a3844578fb4660ba26cc957b0)

In real Hoon, Lull and Zuse compiler calls, constructing a tuple of quoted heads on the current subject takes **31.7–34.2% less time** than on the preceding review. Cold replay executes the instruction **256.6 million times**. [0ed82ca73a](https://github.com/yapishu/vere/commit/0ed82ca73ac6bf14f93d0b45a6208ba353e8ca49)

In cold replay, 1,189 outermost calls that collect blocking paths for partial Nock evaluation take **1.01 s** of worker CPU, down from **5.15 s** on the preceding review (80.5% less). In a running Dojo, partial evaluation of a 500-layer shared stencil takes **0.127 ms**, down from **7.676 ms**. [23f81a0172](https://github.com/yapishu/vere/commit/23f81a0172cc03f50be8740233abce33347112a3)

In self-hosted Hoon compilation, the type intersection gate `+fuse` takes **63.1% less CPU time** than on the preceding review. Intersecting 256 records with a 64-way tagged union in Dojo takes **90.2–90.5% less time on hits** across two boots. [bb13666ea0](https://github.com/yapishu/vere/commit/bb13666ea04126c243f501a4211fe44e87537d1c)

In a running Dojo, 512 subtype checks against a 128-alternative tagged union take **26.4–27.9% less time on hits** and **26.9–30.8% less on misses** than on the preceding review across two boots. [76ff110c0d](https://github.com/yapishu/vere/commit/76ff110c0d44e47518a15ef6f4c52d05b2a370a0)

Checking 2,048 strict subtype relations in a running Dojo takes **59.6–61.1% less time** on named cell fields and **48.8–50.0% less time** on two-alternative unions than on the preceding review across two boots. [c752c28e72](https://github.com/yapishu/vere/commit/c752c28e72b0b893ff214089eb9e839d92817b9f)

When `+redo` copies field names onto 2,048 distinct cell types in a running Dojo, checking a named atom field directly takes **88.8–89.7% less time** than the preceding review across two boots. [9c79576c45](https://github.com/yapishu/vere/commit/9c79576c45d22767e728b97ce090363b92f8b6c2)

In a running Dojo, refurbishing 2,048 distinct held types takes **72.1–72.2% less time** than the preceding review across two boots. During self-hosted Hoon, Lull and Zuse compilation, time inside `+redo` falls **14.2–18.9%**. [fce5bc4826](https://github.com/yapishu/vere/commit/fce5bc4826ce2d16a732777453a5e8147cc99db4)

Editing the sample and two argument fields of a resolved gate 24,576 times in a running Dojo takes **23.9–28.7% less time** than the preceding review across two boots. On 96 calls to `+toss` sampled from three compilers, the median total takes **14.1% less time**. [9be192a0ee](https://github.com/yapishu/vere/commit/9be192a0ee1214cf3d447014815789e0df140341)

Computing both branch types for 768 parsed field tests in a live Dojo takes **37.6–38.3% less time** than the preceding review across two boots. Replaying 96 type tests sampled from three compilers takes **63.2–63.9% less time** on a 32-bit loom. [f5bfb46909](https://github.com/yapishu/vere/commit/f5bfb46909a3ce47f89947a3e1f60c46d1620327)

Computing both subject types for 768 parsed predicates in a live Dojo takes **33.8–34.0% less time** than the preceding review across two boots. Replaying 96 calls sampled during Hoon, Lull and Zuse compilation takes **15.7–16.3% less time** on a 32-bit loom. [f38a0997ef](https://github.com/yapishu/vere/commit/f38a0997efe41630eaf005ce5ce4466dc3d5604f)

Expanding both stages of 1,536 parsed gate calls takes **65.2–67.3% less time** than the preceding review across two live Dojo boots. A position-based sample of 76 calls to the macro expander during Hoon, Lull and Zuse compilation takes **24.8–27.2% less time** on a 32-bit loom. [e39bbbe331](https://github.com/yapishu/vere/commit/e39bbbe331472f252b818d96ab3cce81852178d4)

Inferring types for 82 calls sampled during Hoon, Lull and Zuse compilation takes **36.8–37.4% less time** than the preceding review on a 32-bit loom. Across two live Dojo boots, selecting Azimuth library arms takes **73.6–74.8% less time** and selecting the battery arm of `+turn` takes **69.7–70.2% less time**. [4d63ed61e7](https://github.com/yapishu/vere/commit/4d63ed61e780b2f558500bd5ef54de2756f591de)

Across two Kelvin 135 fake ~zod boots, scanning leading spaces on 11,383 Clay and Lull source lines takes **28.1–29.1% less time** than the preceding review. A full match on 25,000 lowercase letters takes **91.1–91.2% less time**. [1b502dc345](https://github.com/yapishu/vere/commit/1b502dc34587aeff54cfbc5113ac1daadeb407d9)

Across two live Kelvin 135 fake ~zod boots, `+ream` takes **14.4–14.5% less time** to parse Clay and **14.0% less time** to parse Lull than the preceding review. Both workloads parse the complete source file. [3c0ed69633](https://github.com/yapishu/vere/commit/3c0ed696331df29829b7959400cb1c78c9e38168)

On an x86-64 CPU with SHA instructions, Clay page hashing takes **74.8–75.0% less time** and the complete Ames packet round-trip test takes **20.6–20.9% less time** than the preceding review, across two live fake ~zod boots. [9d47dd576c](https://github.com/yapishu/vere/commit/9d47dd576caaceb26116044fc1523f7422edb4dc)

Calling `+sham` on the noun behind the largest salted hash in cold replay takes **51.1 ms** in a live Dojo, down from **55.5 ms** on the preceding review and **65.9 ms** on develop. Reading its 20.8 MiB message in place also saves **19.3 MiB** of peak RSS across the full replay. [c7aab99a51](https://github.com/yapishu/vere/commit/c7aab99a513337f5fa8472a877054008e9fc4948)

On two live Kelvin 135 boots, deterministic draws using inputs from successful Eyre logins take **23.7–24.2% less time** than the preceding review. Generating an 8 MiB atom reduces peak process RSS from **37.2 to 8.9 MiB** on a 32-bit loom and **49.2 to 8.8 MiB** on a 64-bit loom. [7f16135a2d](https://github.com/yapishu/vere/commit/7f16135a2d7c37e92245aaf0a52b5172e2537aff)

Tagging 12,251 prebuilt singleton lists takes **22.3–24.9% less time** and tagging singleton sets takes **19.5–21.3% less time** than on the preceding review across two live Dojo boots. Inside the Hoon compiler, 52,152 calls to the captured set gate take **28.7% less time**, saving a few milliseconds per compile. [0c171e9479](https://github.com/yapishu/vere/commit/0c171e94798b61f9e66b9050b4615465d448ab67)

On 24 complete Arvo file revisions, two source-annotated Clay map gates take **30.1–36.6% less time** across two live Dojo boots. During three desk changes, time inside all 147 map calls falls by **16.8–19.4%** across two replay series. [78c2194073](https://github.com/yapishu/vere/commit/78c2194073d5c2c2e16c52738f42eb2407ddb974)

Finding added and removed paths between complete Arvo and Vere revisions takes **14.8–31.7% less time** than on the preceding review across eight live Dojo workloads and two independent boots. Combined king and worker PSS after the comparisons stays within **0.7 MiB** of the preceding review. [0aebc87353](https://github.com/yapishu/vere/commit/0aebc873537ea5dc79c04a734e902550c88f9a17)

In two live Kelvin 135 Dojos, batches of map deletions captured from cold replay take **27.5–29.2% less time** when the key exists and **43.7–44.1% less time** when it is absent, against the preceding review. Across 806 repeated file removals, the map and set jets each return the original root every time. Ship PSS after the file workloads is within **0.8 MiB** of the preceding review. [52bac63838](https://github.com/yapishu/vere/commit/52bac63838d4036cc0793f2837f7f126a980a2f2)

Reusing a private core for prepared native calls cuts the time to sort 8,192 atoms by **22.5–23.6%** and to fold over the Lull source by **27.7–27.8%** against the preceding review. Resident ship PSS after the workloads rises by **2.0–2.7 MiB**. [56b5327a55](https://github.com/yapishu/vere/commit/56b5327a5511c2087cdc8783dc5ae9b242686f6b)

At `136deb1539`, the review stack reduces cold replay of the Kelvin 135 fake ~zod through event 143 from **331.21 to 114.06 seconds** and self-hosted Hoon compilation from **12.720 to 4.717 seconds**. Across 30 real application revisions, the two `+loss` commits at that revision cut time in the subsequence operation by **20.8%** and time in the complete Clay text diff by **4.8%**. The same two commits measured 1.0% slower on cold replay. [c45cfd8d75](https://github.com/yapishu/vere/commit/c45cfd8d752db1a63486c055eb7068f19452e218) · [136deb1539](https://github.com/yapishu/vere/commit/136deb15399dc0a52024ab31b00cb98ae9968362)

[Sharing home arm lookups](#change-3e86f94e6c) · [Compiler arm lookups](#change-1ee5e52f79) · [Gate calls with pair fields](#change-212cc4421a) · [Hashing wide noun leaves](#change-4356a1207d) · [Atom field assembly](#change-8c7f4c5f28) · [Wide atom decoding](#change-fee2af07ea) · [Atom promotion](#change-401377c8f2) · [Cost-aware memo eviction](#change-3b5be6d26c) · [Nested door calls](#change-0bb2d1f40c) · [Numeric sorting](#change-34bf418767) · [Literal gate samples](#change-472cfcaa1c) · [Prepared gate arguments](#change-e3a773afcc) · [Program cache keys](#change-daf1081039) · [Map and set insertion](#change-211fe35281) · [Literal core registration](#change-3277005f80) · [Named type inference](#change-79dd3b90f8) · [Type leg expansion](#change-bb44c08e87) · [Cast and mold inference](#change-6008a021a6) · [Wing resolution](#change-c8cf33d0e9) · [Atom literal types](#change-26e40d60b2) · [Alternating gate calls](#change-e613545fa2) · [Jet-location checks](#change-68a187db4e) · [Direct jet arguments](#change-87bcd429bb) · [List prefixes and concatenation](#change-b851065784) · [Cell and face type construction](#change-fba3eac77a) · [Persistent set union](#change-f7071de521) · [Type union construction](#change-1ca92b8bb5) · [Atom union subtraction](#change-a4a9e833c1) · [Tagged union intersections](#change-08ca6c937d) · [Positional list reads](#change-9eeefbb66f) · [Bytecode emission](#change-b7457d5253) · [Literal case dispatch](#change-9a5e8f5185) · [Bound value comparisons](#change-7deaab1acb) · [Paired field edits](#change-e8c7e899d0) · [Shared edit paths](#change-008e675a30) · [Checked cell projections](#change-8f9a769e5c) · [Integer hashing](#change-237752965a) · [Jet registry search](#change-bddf8ae0dc) · [Literal subject prefixes](#change-0ed82ca73a) · [Shared tree folds](#change-23f81a0172) · [Type intersection](#change-bb13666ea0) · [Tagged record alternatives](#change-76ff110c0d) · [Strict subtype checks](#change-c752c28e72) · [Named field emptiness](#change-9c79576c45) · [Held type expansion](#change-fce5bc4826) · [Anonymous type edits](#change-9be192a0ee) · [Literal type tests](#change-f5bfb46909) · [Predicate refinement](#change-f38a0997ef) · [Gate call expansion](#change-e39bbbe331) · [Field and arm types](#change-4d63ed61e7) · [Character runs](#change-1b502dc345) · [Native gate dispatch](#change-3c0ed69633) · [Hardware SHA-256](#change-9d47dd576c) · [Hashing atom storage](#change-c7aab99a51) · [Deterministic bit generation](#change-7f16135a2d) · [Short-lived gates](#change-0c171e9479) · [Prepared noun constructors](#change-78c2194073) · [Map and set difference](#change-0aebc87353) · [Map and set deletion](#change-52bac63838) · [Prepared native gate calls](#change-56b5327a55) · [Replay and compilers at `136deb1539`](#tip-totals) · [Boot, memory and public programs](#broader-snapshot) · [Real moon](#real-moon) · [Commit index](#commit-index) · [Measurement notes](#measurement-notes)

<a id="tip-totals"></a>

## Replay and compilers at `136deb1539`

Each timing below has three trials per executable. Compiler rows use the recorded Dojo evaluation timer. Replay rows use whole-command wall time. The last column uses the medians from this comparison. The preceding review already contains the bounded edit frontier.

| Workload | Develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) | Previous review [d5f8811878](https://github.com/yapishu/vere/commit/d5f88118788c2856a452fe81ed2c5bf636550a29) | Review [136deb1539](https://github.com/yapishu/vere/commit/136deb15399dc0a52024ab31b00cb98ae9968362) | Less time vs develop | Change vs previous review |
|---|---:|---:|---:|---:|---:|
| Cold replay through event 143 | 331.210 s | 112.890 s | 114.060 s | 65.6% | 1.0% longer |
| Checkpoint replay through event 249 | 1.810 s | 1.270 s | 1.270 s | 29.8% | level |
| Compile Hoon | 12.720 s | 4.946 s | 4.717 s | 62.9% | 4.6% less |
| Compile Prelude | 9.728 s | 2.909 s | 3.016 s | 69.0% | 3.7% longer |
| Compile Zuse | 4.045 s | 1.538 s | 1.563 s | 61.4% | 1.6% longer |

A breakpoint recorded zero calls to the changed jet during all three compiles and the short checkpoint replay. The compiler variation in the last column therefore supplies no evidence for a compiler gain from these two commits. The cold trials rotated across three physical cores while other jobs ran on the host.

In the same campaign, peak RSS for a mostly distinct 160,000-item native diff was **31.89 MiB on develop, 17.88 MiB on previous review and 16.59 MiB at the tip**. The live ships after all 49 revision pairs held **287.48, 286.52 and 287.27 MiB PSS** in the first boot and **285.20, 284.79 and 285.26 MiB** in the second. The working memory of one diff and the resident size of a whole ship are separately measured.

**Product checks.** Both loom widths reproduced the ordered canonical jam for 791,348 `+loss` input pairs, including ties and colliding mugs. Eight native test executables passed on both widths. The audits matched develop’s canonical length and SHA-256 for the bootstrap core, 138 cold-replay products, 17 checkpoint products and 10 recorded Dojo products, totaling 35.68 GB per width. Develop reopened the candidate’s checkpoint and reproduced its stored product at event 295.

<a id="broader-snapshot"></a>

## Boot, resident memory, serialization and public Nock programs

This broader Kelvin 135 comparison pins review at [8629d8e655](https://github.com/yapishu/vere/commit/8629d8e655c925204df56a6015231032394918a3) and develop at [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b). It supplies the boot and memory figures for that revision. A fresh fake ship boots from the same 207 MiB local pill and runs to a checked Dojo reply. Cold replay reconstructs from a log without a checkpoint. Restart opens a saved checkpoint. The OS file cache was warm. Full replay has one timed pair in this series.

**Elapsed time**

| Workload | Upstream develop | Review branch | Change | Runs per build |
|---|---:|---:|---:|---:|
| Fresh ~zod from a local pill to a checked Dojo reply | 43.48 s | 25.58 s | 41.2% less | 5 |
| Restart saved ~zod to a checked reply | 2.13 s | 1.37 s | 35.4% less | 3 |
| Replay the event log through event 143, without a checkpoint | 342.03 s | 163.22 s | 52.3% less | 1 |
| Replay events 233–249 from a checkpoint | 1.96 s | 1.57 s | 20.1% less | 8 |
| Compile Hoon from parsed source | 12.67 s | 5.78 s | 54.3% less | 3 |
| Compile Lull from parsed source | 10.29 s | 5.14 s | 50.1% less | 3 |
| Parse Lull from source text | 293.0 ms | 226.7 ms | 22.6% less | 9 |
| Export checkpoint (cram) | 12.31 s | 3.71 s | 69.9% less | 3 |
| Import checkpoint (queu) | 6.11 s | 2.18 s | 64.3% less | 3 |
| Deduplicate checkpoint (meld) | 5.28 s | 5.10 s | 3.4% less | 3 |
| Hoon +jam across 143 ship event records | 3.597 s | 0.460 s | 87.2% less | 3 |
| Hoon +cue across the same records | 3.817 s | 0.294 s | 92.3% less | 3 |
| Encode the same records for the event log, including mugs | 3.535 s | 0.476 s | 86.5% less | 3 |

**Memory**

| Measurement | Upstream develop | Review branch | Change | Runs per build |
|---|---:|---:|---:|---:|
| Fresh boot, peak king + worker PSS | 2,463.2 MiB | 1,861.6 MiB | 24.4% less | 5 |
| Idle after fresh boot, king + worker PSS | 696.5 MiB | 534.3 MiB | 23.3% less | 5 |
| Idle after checkpoint restart, king + worker PSS | 215.3 MiB | 215.9 MiB | 0.3% more | 3 |
| Full replay, peak RSS | 1,145.2 MiB | 835.9 MiB | 27.0% less | 1 |
| Checkpoint export, peak RSS | 4,403.5 MiB | 848.0 MiB | 80.7% less | 3 |
| Checkpoint import, peak RSS | 3,396.4 MiB | 664.5 MiB | 80.4% less | 3 |
| Checkpoint deduplication, peak RSS | 766.1 MiB | 765.9 MiB | 0.0% less | 3 |

**Public Nock programs in a live ship**

| Program × calls per timed batch | Upstream develop | Review branch | Change | Runs per build |
|---|---:|---:|---:|---:|
| ackermann × 1 | 634.44 ms | 25.77 ms | 95.9% less | 7 |
| add × 2 | 47.73 ms | 0.35 ms | 99.3% less | 7 |
| bigslot × 64 | 16.41 ms | 1.28 ms | 92.2% less | 7 |
| dec × 8,000 | 41.00 ms | 2.64 ms | 93.6% less | 7 |
| factorial × 512 | 88.98 ms | 30.54 ms | 65.7% less | 7 |
| fibonacci × 256 | 39.34 ms | 17.57 ms | 55.3% less | 7 |
| mmul × 16 | 15.67 ms | 5.38 ms | 65.7% less | 7 |

<a id="real-moon"></a>

## Real moon at an earlier review revision

A saved comparison of the same moon pier pins review at [783265084f](https://github.com/yapishu/vere/commit/783265084f58ee9361c9b4b094168dfbcee3067e) and develop at [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b). The full window covers events 94,999 through 355,119, with one full-epoch sample per compared executable. Process wall time fell **36.4%**, while peak RSS rose **2.5%**. The post-roll ext4 snapshot row uses the subsequent open. The complete epoch, shorter event window and snapshot operation have different starting states.

| Workload | Develop | Review | Change vs develop |
|---|---:|---:|---:|
| Complete epoch, process wall | 1,541.76 s | 980.51 s | 36.4% less |
| Complete epoch, event loop | 1,532.82 s | 975.67 s | 36.3% less |
| Complete epoch, peak RSS | 1,278.04 MiB | 1,310.15 MiB | 2.5% more |
| 16,384 events, process wall | 71.31 s | 46.38 s | 35.0% less |
| 16,384 events, event loop | 63.05 s | 41.26 s | 34.6% less |
| 16,384 events, peak RSS | 896.12 MiB | 920.96 MiB | 2.8% more |
| Same snapshot load afterward, ext4 | 8.41 s | 6.10 s | 27.5% less |
| Clean restart to checked Dojo reply, ext4 | 2.86 s | 1.07 s | 62.7% less |

<a id="measurement-notes"></a>

## Measurement notes

- **Incremental** compares a candidate with the preceding review configuration in its saved campaign. **Multiple commits** means the reported result covers all listed changes together. Intermediate build results appear where the report supplies them.
- **Historical component controls** measure techniques before consolidation into the first review commits. **Cumulative** compares a whole review tree with the named upstream revision. Early campaigns used develop [697fc95ddd](https://github.com/urbit/vere/commit/697fc95ddd5fb787e1f71d8a383a2587f1538c94). The merge brought in [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b).
- Reported percentages retain each campaign’s statistic. Some use the median of paired reductions, which can differ from the percentage change between the two displayed medians. Keep each percentage with its own baseline. Adding percentages across commits or multiplying results from different fixtures gives an invalid branch total.
- Peak RSS covers one process over its lifetime unless the table specifies otherwise. PSS apportions shared pages and the ship measurements often sum king and worker. Allocation counters, loom reservation and retained noun sizes measure other quantities.
- The ledger reproduces selected saved tables, with the original build labels, units and sign conventions. Workloads range from individual native calls through whole replay. Each comparison names its baseline.

<a id="commit-index"></a>

## Commit index

The index follows the review stack in first-parent order. Each benchmark section links back to the commits it measures. Changes measured together share a section.

| Commit | Change | Measurement |
|---|---|---|
| [696a08825a](https://github.com/yapishu/vere/commit/696a08825aed2fc0f2aacad7000092964e7331e2) | index jam reads and encode shared subtrees once | [Historical component controls](#change-696a08825a) |
| [f19b814606](https://github.com/yapishu/vere/commit/f19b81460633720681ad9127cbe971b1c1a0381f) | share comparisons and build canonical collections in bulk | [Historical component controls](#change-f19b814606) |
| [8dc2cd5bf5](https://github.com/yapishu/vere/commit/8dc2cd5bf5df6ee9672cd3c5f0ab2ae20c4249a6) | share subject paths and evaluate eligible folds over shared nouns | [Historical component and cumulative controls](#change-8dc2cd5bf5) |
| [6438085868](https://github.com/yapishu/vere/commit/6438085868268f98b8581170ca83355c38519929) | reuse gate-builder results on the current road | [Review integration](#change-6438085868) |
| [6539f8c340](https://github.com/yapishu/vere/commit/6539f8c3400e1f737a904002b3491c9ed1caaa5e) | match nested patterns directly on jammed nouns | [Multiple commits](#change-6539f8c340) |
| [7b3ed7d66e](https://github.com/yapishu/vere/commit/7b3ed7d66e0447dbfc0176bd93ee2cdfc726913e) | include jam search in the standard binary | [Multiple commits](#change-6539f8c340) |
| [e5713418e5](https://github.com/yapishu/vere/commit/e5713418e53abe406acae750427efa25456d0522) | cite published techniques beside their implementations | [Documentation only](#change-e5713418e5) |
| [08b2c5a143](https://github.com/yapishu/vere/commit/08b2c5a143038793a50cfc062ff63b6a3411e518) | preserve shared branches when uniting noun maps | [Multiple commits, distinct operations](#change-08b2c5a143) |
| [41c63206f0](https://github.com/yapishu/vere/commit/41c63206f0aeb975e9e3505e0b80a415fa023793) | index matching positions directly in longest common subsequence | [Multiple commits, distinct operations](#change-08b2c5a143) |
| [ed501841e1](https://github.com/yapishu/vere/commit/ed501841e135b47cf9146caa17f38fd1a1064977) | copy ordinary JSON string bytes in runs | [Multiple commits, distinct operations](#change-08b2c5a143) |
| [e89ef1269b](https://github.com/yapishu/vere/commit/e89ef1269b9e85360a62fa0bbfc60289613ec8b6) | stream unions of comparable noun maps in key order | [Focused operation](#change-e89ef1269b) |
| [6d26b65b43](https://github.com/yapishu/vere/commit/6d26b65b43c0789197183f1b3452bfca17aad098) | reconstruct dense longest common subsequences in bit stripes | [Focused variant](#change-6d26b65b43) |
| [e07a7bdb9b](https://github.com/yapishu/vere/commit/e07a7bdb9b52dfc03228bfb9948efe0268bf7a8f) | resolve structural wings directly in k137 fond | [Incremental](#change-e07a7bdb9b) |
| [8c48ac70c1](https://github.com/yapishu/vere/commit/8c48ac70c1d4ce5033854e2088993f0877e07041) | resolve k137 names across forks and completed holds | [Incremental](#change-8c48ac70c1) |
| [603faab90f](https://github.com/yapishu/vere/commit/603faab90fbe33a00a37ddab6077725b1f48f0df) | split noun maps and sets along a single search path | [Incremental](#change-603faab90f) |
| [322ced7dd8](https://github.com/yapishu/vere/commit/322ced7dd8306988ee66ceda3b9dfe5132ba5d78) | intersect ordered noun maps and sets in one pass | [Incremental](#change-322ced7dd8) |
| [caca1a40cf](https://github.com/yapishu/vere/commit/caca1a40cfabfb831f24a3a87e6ff261e95dc273) | remember expensive equalities between ancestor nouns | [Multiple commits](#change-caca1a40cf) |
| [159dde26aa](https://github.com/yapishu/vere/commit/159dde26aa0c44e78ee79c32887161c18eaa7a82) | compare a bound value directly with a context field | [Multiple commits](#change-caca1a40cf) |
| [d1e1003f99](https://github.com/yapishu/vere/commit/d1e1003f99e0d4e101175acf82c2f65e75c34e9d) | track completed comparisons by their two cell handles | [Multiple commits](#change-d1e1003f99) |
| [3b100e8e1f](https://github.com/yapishu/vere/commit/3b100e8e1fc8bb15d9a0388c898c5e42189ffe1b) | reuse proven ancestor subtrees during equality | [Multiple commits](#change-d1e1003f99) |
| [529457f1a7](https://github.com/yapishu/vere/commit/529457f1a71d84f8f07c2594f20f734c9169222b) | Merge upstream develop into review/noun-runtime | [Merge and cumulative comparison](#change-529457f1a7) |
| [f0ab6c67e8](https://github.com/yapishu/vere/commit/f0ab6c67e8798df9de5d003559f9e0829ed9c9d7) | reuse registered parent locations within a child road | [Incremental](#change-f0ab6c67e8) |
| [8f4a9e8641](https://github.com/yapishu/vere/commit/8f4a9e8641fd2b8ab646d7ba8cc62840a1b16a11) | specialize short field lists in native jet wrappers | [Incremental](#change-8f4a9e8641) |
| [3b0f67d360](https://github.com/yapishu/vere/commit/3b0f67d360aee67a6f205a4b7d1631008b0d4fd4) | skip repeated registry misses for a locked battery | [Incremental](#change-3b0f67d360) |
| [bdfc084e4d](https://github.com/yapishu/vere/commit/bdfc084e4d6154a56e10e05cda39de18bc89d1a8) | carry key and heap order through map and set validation | [Incremental](#change-bdfc084e4d) |
| [79827ef5ed](https://github.com/yapishu/vere/commit/79827ef5edbb42d855e87f0454730ba20291f7a0) | project map keys while checking tree order | [Incremental](#change-79827ef5ed) |
| [caaf13c9fc](https://github.com/yapishu/vere/commit/caaf13c9fc063a5826603f4f5ac6892c619878dc) | carry type pairs through structural nest checks | [Incremental](#change-caaf13c9fc) |
| [e90b8c5efb](https://github.com/yapishu/vere/commit/e90b8c5efb54253daa05db6be8a2f2cdf5731183) | filter hashcons probes with spare slot bits | [Incremental](#change-e90b8c5efb) |
| [6194f5f2c2](https://github.com/yapishu/vere/commit/6194f5f2c2f57d57604ce8887f7c4eff8f58e345) | retain hashcons fingerprints on wide looms | [Incremental](#change-6194f5f2c2) |
| [aa4bb8c2c5](https://github.com/yapishu/vere/commit/aa4bb8c2c52bb133432d36c6904f089bd7253501) | carry treap ranks and share branches through point inserts | [Incremental](#change-aa4bb8c2c5) |
| [76e0b84755](https://github.com/yapishu/vere/commit/76e0b84755e36040b47e26c5fd15f7144dce0d91) | carry search hashes and borrow native map values | [Incremental](#change-76e0b84755) |
| [42715575b4](https://github.com/yapishu/vere/commit/42715575b403900f79b870cf4043b9bbe398ab2f) | refurbish faces along structural type paths | [Incremental](#change-42715575b4) |
| [1a78049be3](https://github.com/yapishu/vere/commit/1a78049be3f12e8bab981b8271a842e965ba79f2) | resolve structural wings in Kelvin 135 | [Multiple commits](#change-1a78049be3) |
| [4247fa8a74](https://github.com/yapishu/vere/commit/4247fa8a7409b75323daf1fbe24cf56622510e35) | build an arm axis only when the search finds its name | [Multiple commits](#change-1a78049be3) |
| [25b8c4aae9](https://github.com/yapishu/vere/commit/25b8c4aae992cff21ef82c85c99d50701bb9ea0c) | refurbish recursive types through completed hold expansions | [Incremental](#change-25b8c4aae9) |
| [c553aef0c2](https://github.com/yapishu/vere/commit/c553aef0c27b733910595776a84d29ecace9f1bc) | edit the type at a resolved wing for single-arm calls | [Incremental](#change-c553aef0c2) |
| [a4fe1e6b6b](https://github.com/yapishu/vere/commit/a4fe1e6b6bfaf8a0f7e7dfc569594bff1ecc2784) | project type axes through forks and return natural wing matches | [Incremental](#change-a4fe1e6b6b) |
| [45a6ba3fa2](https://github.com/yapishu/vere/commit/45a6ba3fa2ab3ba70fb8a19e0cebb8c57244acf9) | deduplicate checkpoint cells by their canonical children | [Incremental](#change-45a6ba3fa2) |
| [c480f3d8d8](https://github.com/yapishu/vere/commit/c480f3d8d8a4e78de5c7fe762e4e724dd267c46d) | copy full loom words when exporting indirect atoms | [Multiple commits, including a correctness fix](#change-c480f3d8d8) |
| [33bfbb2f82](https://github.com/yapishu/vere/commit/33bfbb2f8219285d593c82ecd9ec4b14312bda6a) | index jam positions by cell ID for dense traversals | [Multiple commits, including a correctness fix](#change-c480f3d8d8) |
| [e958e6a74c](https://github.com/yapishu/vere/commit/e958e6a74c059728d3428a9bcba3ea570534adf0) | intern cells by their canonical child handles | [Multiple commits, including an ownership fix](#change-e958e6a74c) |
| [b9f0ab3163](https://github.com/yapishu/vere/commit/b9f0ab3163c5210e732dca6f9d2ecfc7b6e10a26) | release duplicate atom buffers during interning | [Multiple commits, including an ownership fix](#change-e958e6a74c) |
| [64f3b3be29](https://github.com/yapishu/vere/commit/64f3b3be29fa1f6f1cfa2597900d445eb6157595) | filter dictionary entries by backreference targets | [Multiple commits, distinct paths](#change-64f3b3be29) |
| [a70aee1c00](https://github.com/yapishu/vere/commit/a70aee1c0041eee7731aaea2374963dfa2aa7b5f) | cue event records directly from the log buffer | [Multiple commits, distinct paths](#change-64f3b3be29) |
| [d15af74f1b](https://github.com/yapishu/vere/commit/d15af74f1b8c75c402a0fe8b20ec6736bad76aa0) | filter jam class probes with spare hash table bits | [Multiple commits](#change-d15af74f1b) |
| [832e82e86c](https://github.com/yapishu/vere/commit/832e82e86cd3b22b547597037404a03b729e6f54) | pack canonical jam directly into its destination | [Multiple commits](#change-d15af74f1b) |
| [b0d1d5a303](https://github.com/yapishu/vere/commit/b0d1d5a303d2057931604d8f77f3026033adf442) | identify adjacent parent classes by their postorder IDs | [Incremental](#change-b0d1d5a303) |
| [20dfb283a2](https://github.com/yapishu/vere/commit/20dfb283a22944a6cdf13d5a6106c23ce5dd35c4) | infer adjacent parent handles during cell interning | [Multiple commits with an intermediate build](#change-20dfb283a2) |
| [0d31704e9c](https://github.com/yapishu/vere/commit/0d31704e9c481debbac3f22424fae5fd5abfe62d) | grow the three cell arrays independently | [Multiple commits with an intermediate build](#change-20dfb283a2) |
| [8ec3b987b1](https://github.com/yapishu/vere/commit/8ec3b987b1b22b6c9fe0169f03c7aaf0bcd56c01) | reuse arena mugs when rebuilding the loom | [Multiple commits with an intermediate build](#change-20dfb283a2) |
| [81d8dc1c7b](https://github.com/yapishu/vere/commit/81d8dc1c7ba40ac20ada33ed46c34984652bddaa) | preserve integer width when interning atom bytes | [Multiple commits with an intermediate build](#change-20dfb283a2) |
| [c1e8742808](https://github.com/yapishu/vere/commit/c1e8742808cf951a2eedb63161c2b29e547e54aa) | discard unused loom pages when replacing the home road | [Multiple commits with intermediate builds](#change-c1e8742808) |
| [f41e4d8954](https://github.com/yapishu/vere/commit/f41e4d895477936d5aab373339a2b7f90bdb4869) | write the rock before rebuilding the loom | [Multiple commits with intermediate builds](#change-c1e8742808) |
| [ca7f073484](https://github.com/yapishu/vere/commit/ca7f0734842b8e52519e054062387851044a4874) | release evacuated atom pages during checkpoint export | [Multiple commits with intermediate builds](#change-c1e8742808) |
| [5c28ff0672](https://github.com/yapishu/vere/commit/5c28ff06723b1b2adc7cac29dfda646cea4400cf) | check that a failed rock write restores shared atoms | [Multiple commits with intermediate builds](#change-c1e8742808) |
| [d3fccfaa24](https://github.com/yapishu/vere/commit/d3fccfaa24c1aa92f6fe0ec0990c52d38f1d4051) | split and concatenate byte strings in atom buffers | [Incremental](#change-d3fccfaa24) |
| [8629d8e655](https://github.com/yapishu/vere/commit/8629d8e655c925204df56a6015231032394918a3) | build byte lists in batches from the road cell cache | [Incremental](#change-8629d8e655) |
| [6702faad73](https://github.com/yapishu/vere/commit/6702faad73a79a8c68b8584b7428f57329c8b4c4) | reverse atom bytes directly in swp and rev | [Incremental](#change-6702faad73) |
| [487f06c938](https://github.com/yapishu/vere/commit/487f06c9388bddbba66e9cf62ef508edcb8612bb) | split newline-terminated cords with the shared byte scanner | [Incremental](#change-487f06c938) |
| [ad0fcb22d4](https://github.com/yapishu/vere/commit/ad0fcb22d46b552e2c9249365c9b5da0e9c53d81) | prefetch hash-cons buckets while walking checkpoint cells | [Incremental](#change-ad0fcb22d4) |
| [93fc95a579](https://github.com/yapishu/vere/commit/93fc95a579c558d6a1ae61a325e0e56b8032b19f) | build checkpoint hash-cons tables in home-bucket order | [Incremental](#change-93fc95a579) |
| [e4a3c6800a](https://github.com/yapishu/vere/commit/e4a3c6800afc16fd074cd39fc7348bc3b666fd66) | compare the first differing noun fields for aor and dor | [Multiple commits with a registration-only control](#change-e4a3c6800a) |
| [60c01815cd](https://github.com/yapishu/vere/commit/60c01815cd1d010518fde21eea049fab937bc1f7) | sort verified noun orders with normalized prefixes | [Multiple commits with a registration-only control](#change-e4a3c6800a) |
| [d9a65c37d2](https://github.com/yapishu/vere/commit/d9a65c37d23cfc6f8af7e7c89518fa73259efb63) | compare equal shared noun graphs in a single walk | [Multiple commits with a registration-only control](#change-e4a3c6800a) |
| [d1bab7c2e9](https://github.com/yapishu/vere/commit/d1bab7c2e9a34fba7d5b560b513aed10546f8f9a) | compile axis edits in a compressed binary trie | [Incremental](#change-d1bab7c2e9) |
| [a56b375a03](https://github.com/yapishu/vere/commit/a56b375a0320e4389e80a462cf0c7e27f84974d1) | build private JSON object maps by treap splitting | [Incremental](#change-a56b375a03) |
| [6de113961a](https://github.com/yapishu/vere/commit/6de113961a19eaf2873d3bbdaf9ac5eeb88f1cd8) | scan buffered ASCII strings and whitespace in runs | [Incremental](#change-6de113961a) |
| [783265084f](https://github.com/yapishu/vere/commit/783265084f58ee9361c9b4b094168dfbcee3067e) | advance the cache clock through occupied HAMT children | [Incremental](#change-783265084f) |
| [091cd3074c](https://github.com/yapishu/vere/commit/091cd3074c57dce5835240fb4c5c02ea5cdf29e5) | reap inherited programs only when a jet site changes | [Incremental](#change-091cd3074c) |
| [09b3f06281](https://github.com/yapishu/vere/commit/09b3f062811c3cb43bb13c91877dba953c1da4f1) | merge dense batches into populated maps and sets | [Incremental](#change-09b3f06281) |
| [e402da877a](https://github.com/yapishu/vere/commit/e402da877aefc62970777aca019682a672c76501) | refurbish recursive list types in one pass | [Incremental](#change-e402da877a) |
| [4942a7dd88](https://github.com/yapishu/vere/commit/4942a7dd88b550fb5238227631410fa46563acb9) | share field reads when mapping records with turn | [Incremental](#change-4942a7dd88) |
| [cc0ddf6b53](https://github.com/yapishu/vere/commit/cc0ddf6b5371203dc514b5ba63bd046fd913273a) | batch independent reads when flattening large maps and sets | [Incremental](#change-cc0ddf6b53) |
| [030e24f609](https://github.com/yapishu/vere/commit/030e24f60944239fc4eb9528b43663a1839e146d) | construct terminal protected cue results on the receiving road | [Multiple commits with a parser-only control](#change-030e24f609) |
| [6b1dea57d2](https://github.com/yapishu/vere/commit/6b1dea57d284c925e30d525f85d3ce938423de48) | specialize the cue reader for each constructor and close cells inline | [Multiple commits with a parser-only control](#change-030e24f609) |
| [d6eee3e8bb](https://github.com/yapishu/vere/commit/d6eee3e8bb79a24ccfd270acd1395c4f2b8e9d87) | scan plain JSON string spans and write the exact output atom | [Incremental](#change-d6eee3e8bb) |
| [3421967e39](https://github.com/yapishu/vere/commit/3421967e396930a4da3b8feae6cc14cb3d2e8b45) | combine cell mugs directly from their two words | [Incremental](#change-3421967e39) |
| [4d116b0a7d](https://github.com/yapishu/vere/commit/4d116b0a7d62697eba2067bc4d38b44fa51748d0) | carry the mugged memo key from lookup to save | [Incremental](#change-4d116b0a7d) |
| [16525ae06c](https://github.com/yapishu/vere/commit/16525ae06c4848a5d638c54694a3252f8a53aba4) | compose noun axes directly in the result words | [Incremental](#change-16525ae06c) |
| [de20d1d452](https://github.com/yapishu/vere/commit/de20d1d452fa57671c5725a8b22185f2f2034df7) | materialize field axes only when a name resolves | [Incremental](#change-de20d1d452) |
| [3ba5984dea](https://github.com/yapishu/vere/commit/3ba5984dea65c33f29384f2e034d23dd48a923dc) | move transient memo lookups past cheap decisions | [Incremental](#change-3ba5984dea) |
| [cdff69c001](https://github.com/yapishu/vere/commit/cdff69c0015084d46b442f962ed77876092b98dc) | reclaim transient memo entries in groups | [Incremental](#change-cdff69c001) |
| [e833fce569](https://github.com/yapishu/vere/commit/e833fce56986cbf6d7f280ec8b984ec33f2d865b) | use memo dependencies to set CLOCK insertion priority | [Incremental](#change-e833fce569) |
| [4f095fdad7](https://github.com/yapishu/vere/commit/4f095fdad7171b3cdb5aff18bc7c081fe8109778) | grow packed hash trie nodes in place | [Incremental](#change-4f095fdad7) |
| [d5f8811878](https://github.com/yapishu/vere/commit/d5f88118788c2856a452fe81ed2c5bf636550a29) | find canonical loss along bounded edit frontiers | [Incremental](#change-d5f8811878) |
| [c45cfd8d75](https://github.com/yapishu/vere/commit/c45cfd8d752db1a63486c055eb7068f19452e218) | count both loss inputs while validating their spines | [Multiple commits](#change-c45cfd8d75) |
| [136deb1539](https://github.com/yapishu/vere/commit/136deb15399dc0a52024ab31b00cb98ae9968362) | index loss occurrence chains by integer position | [Multiple commits](#change-c45cfd8d75) |
| [56b5327a55](https://github.com/yapishu/vere/commit/56b5327a5511c2087cdc8783dc5ae9b242686f6b) | reuse private cores across prepared native calls | [Incremental](#change-56b5327a55) |
| [52bac63838](https://github.com/yapishu/vere/commit/52bac63838d4036cc0793f2837f7f126a980a2f2) | rebuild only the treap path changed by deletion | [Incremental](#change-52bac63838) |
| [0aebc87353](https://github.com/yapishu/vere/commit/0aebc873537ea5dc79c04a734e902550c88f9a17) | pass treap partitions directly through difference | [Incremental](#change-0aebc87353) |
| [78c2194073](https://github.com/yapishu/vere/commit/78c2194073d5c2c2e16c52738f42eb2407ddb974) | prepare one-hole constructors for repeated gate calls | [Incremental](#change-78c2194073) |
| [0c171e9479](https://github.com/yapishu/vere/commit/0c171e94798b61f9e66b9050b4615465d448ab67) | prepare short-lived gates without building their fallback | [Incremental](#change-0c171e9479) |
| [7f16135a2d](https://github.com/yapishu/vere/commit/7f16135a2d7c37e92245aaf0a52b5172e2537aff) | write og digest blocks directly into the result atom | [Incremental](#change-7f16135a2d) |
| [c7aab99a51](https://github.com/yapishu/vere/commit/c7aab99a513337f5fa8472a877054008e9fc4948) | hash shax and shas messages directly from the atom | [Incremental](#change-c7aab99a51) |
| [9d47dd576c](https://github.com/yapishu/vere/commit/9d47dd576caaceb26116044fc1523f7422edb4dc) | use Nettle SHA-256 instructions on capable CPUs | [Incremental](#change-9d47dd576c) |
| [098f8b36a5](https://github.com/yapishu/vere/commit/098f8b36a597257b1898e15034416b019386c94b) | include the pinned Nettle licenses and cross-target SHA checks | [SHA-256](#change-9d47dd576c) |
| [3c0ed69633](https://github.com/yapishu/vere/commit/3c0ed696331df29829b7959400cb1c78c9e38168) | reuse native gate dispatch along registered parent axes | [Incremental](#change-3c0ed69633) |
| [1b502dc345](https://github.com/yapishu/vere/commit/1b502dc34587aeff54cfbc5113ac1daadeb407d9) | scan character runs in stir and share matched tapes | [Incremental](#change-1b502dc345) |
| [4d63ed61e7](https://github.com/yapishu/vere/commit/4d63ed61e780b2f558500bd5ef54de2756f591de) | infer types directly from resolved wings | [Incremental](#change-4d63ed61e7) |
| [e39bbbe331](https://github.com/yapishu/vere/commit/e39bbbe331472f252b818d96ab3cce81852178d4) | expand gate call arguments and edits in one pass | [Incremental](#change-e39bbbe331) |
| [f38a0997ef](https://github.com/yapishu/vere/commit/f38a0997efe41630eaf005ce5ce4466dc3d5604f) | return the subject type directly for non-refining predicates | [Incremental](#change-f38a0997ef) |
| [f5bfb46909](https://github.com/yapishu/vere/commit/f5bfb46909a3ce47f89947a3e1f60c46d1620327) | refine literal type tests along the resolved subject path | [Incremental](#change-f5bfb46909) |
| [9be192a0ee](https://github.com/yapishu/vere/commit/9be192a0ee1214cf3d447014815789e0df140341) | check and rebuild anonymous type edits in one traversal | [Incremental](#change-9be192a0ee) |
| [fce5bc4826](https://github.com/yapishu/vere/commit/fce5bc4826ce2d16a732777453a5e8147cc99db4) | expand subject holds inside the active redo traversal | [Incremental](#change-fce5bc4826) |
| [9c79576c45](https://github.com/yapishu/vere/commit/9c79576c45d22767e728b97ce090363b92f8b6c2) | test emptiness beneath faces and hints | [Incremental](#change-9c79576c45) |
| [c752c28e72](https://github.com/yapishu/vere/commit/c752c28e72b0b893ff214089eb9e839d92817b9f) | check strict subtyping with the compiler’s failure continuation | [Incremental](#change-c752c28e72) |
| [76ff110c0d](https://github.com/yapishu/vere/commit/76ff110c0d44e47518a15ef6f4c52d05b2a370a0) | share the fixed record tag across subtype checks against a union | [Incremental](#change-76ff110c0d) |
| [bb13666ea0](https://github.com/yapishu/vere/commit/bb13666ea04126c243f501a4211fe44e87537d1c) | intersect type trees and resume recursive checks in the Hoon trap | [Incremental](#change-bb13666ea0) |
| [23f81a0172](https://github.com/yapishu/vere/commit/23f81a0172cc03f50be8740233abce33347112a3) | evaluate two-state folds over shared subtrees with bounded storage | [Incremental](#change-23f81a0172) |
| [0ed82ca73a](https://github.com/yapishu/vere/commit/0ed82ca73ac6bf14f93d0b45a6208ba353e8ca49) | compile literal prefixes of the Nock subject | [Incremental](#change-0ed82ca73a) |
| [bddf8ae0dc](https://github.com/yapishu/vere/commit/bddf8ae0dcc0529a3844578fb4660ba26cc957b0) | skip empty child registries when locating a battery | [Incremental](#change-bddf8ae0dc) |
| [237752965a](https://github.com/yapishu/vere/commit/237752965a54e0c4ccaa4c3d102a4c87797c74d9) | hash scalar atoms from their significant words | [Incremental](#change-237752965a) |
| [8f9a769e5c](https://github.com/yapishu/vere/commit/8f9a769e5cee8b4567625761b3a8cb9b61a88741) | reuse cells reconstructed from sibling slots | [Incremental](#change-8f9a769e5c) |
| [008e675a30](https://github.com/yapishu/vere/commit/008e675a3079540428b4e3d81cd06d48c91aefa3) | borrow shared paths while editing a field | [Incremental](#change-008e675a30) |
| [e8c7e899d0](https://github.com/yapishu/vere/commit/e8c7e899d03c5f327a0d6e42a9a91eeb79049c4a) | release the subject before applying paired field edits | [Incremental](#change-e8c7e899d0) |
| [7deaab1acb](https://github.com/yapishu/vere/commit/7deaab1acbd1288615aaa01a4fc8ab05b4b3f4fc) | compare a bound value before constructing the subject cell | [Incremental](#change-7deaab1acb) |
| [9a5e8f5185](https://github.com/yapishu/vere/commit/9a5e8f5185623e463c539d6902b39a074c5b2818) | compile literal case arms directly into a jump table | [Incremental](#change-9a5e8f5185) |
| [b7457d5253](https://github.com/yapishu/vere/commit/b7457d5253a5a74956afc395bfe28b825a63646b) | emit instructions in execution order and resolve forward branches in place | [Incremental](#change-b7457d5253) |
| [9eeefbb66f](https://github.com/yapishu/vere/commit/9eeefbb66f73082da21f06e9a6fbacaa94b47139) | index repeated positional reads of ancestor lists | [Incremental](#change-9eeefbb66f) |
| [08ca6c937d](https://github.com/yapishu/vere/commit/08ca6c937dc25bc38b7cfde25b28999cad4b7213) | select viable tagged records before intersecting a union | [Incremental](#change-08ca6c937d) |
| [a4a9e833c1](https://github.com/yapishu/vere/commit/a4a9e833c1889ffb2f520700797234f17709d027) | subtract atom unions with a single literal index | [Incremental](#change-a4a9e833c1) |
| [1ca92b8bb5](https://github.com/yapishu/vere/commit/1ca92b8bb5f76104d4ce765ebaec845b571a6112) | normalize short type unions directly and batch bare alternatives | [Incremental](#change-1ca92b8bb5) |
| [f7071de521](https://github.com/yapishu/vere/commit/f7071de521d054cd14113739542a000f010ca99c) | carry split set roots through union until a subtree is needed | [Incremental](#change-f7071de521) |
| [fba3eac77a](https://github.com/yapishu/vere/commit/fba3eac77a583e912b51ad64d6c868bcbf00b217) | retain the sample pair in cell and face types | [Incremental](#change-fba3eac77a) |
| [b851065784](https://github.com/yapishu/vere/commit/b8510657843b062fc0374f0b6473a0f899d04531) | share complete small prefix requests and concatenations with an empty suffix | [Incremental](#change-b851065784) |
| [87bcd429bb](https://github.com/yapishu/vere/commit/87bcd429bb89b82149630829e1144ba2ec43793e) | pass sample operands directly to registered jet workers | [Incremental](#change-87bcd429bb) |
| [68a187db4e](https://github.com/yapishu/vere/commit/68a187db4ebb4ceb2e35d53f2c0cbee1fb8b9d05) | fill jet-location checks directly in verification order | [Incremental](#change-68a187db4e) |
| [e613545fa2](https://github.com/yapishu/vere/commit/e613545fa2790f8d49cb0e8266e5dc964140a4f8) | reuse resolved workers across alternating gate calls | [Incremental and combined](#change-e613545fa2) |
| [26e40d60b2](https://github.com/yapishu/vere/commit/26e40d60b2a678f26e76f8d20830d7cffcfe3b55) | infer the types of fixed and open atom literals | [Incremental](#change-26e40d60b2) |
| [6c6fe6ce10](https://github.com/yapishu/vere/commit/6c6fe6ce10b3ac166814abaaabfb28290b8842ad) | reuse numeric wings as their resolved paths | [Incremental](#change-6c6fe6ce10) |
| [c8cf33d0e9](https://github.com/yapishu/vere/commit/c8cf33d0e91902710d6d469c81daccf5fe70fedf) | start wing lookup directly on its subject | [Incremental](#change-c8cf33d0e9) |
| [6008a021a6](https://github.com/yapishu/vere/commit/6008a021a68f1be1f7ecb60adad68ef256fc801d) | infer cast and base mold types from their selected expression | [Incremental](#change-6008a021a6) |
| [bb44c08e87](https://github.com/yapishu/vere/commit/bb44c08e8718237f86f56c4eb30bcd633e82b2fd) | expand type legs in their compiler context | [Incremental](#change-bb44c08e87) |
| [79dd3b90f8](https://github.com/yapishu/vere/commit/79dd3b90f84a88ba240e00e65efd11dae3fdf48b) | infer named types from their child expression | [Incremental](#change-79dd3b90f8) |
| [3277005f80](https://github.com/yapishu/vere/commit/3277005f8084981efa84ee55f32b4d0dac305035) | bind literal subjects directly into registered cores | [Incremental](#change-3277005f80) |
| [211fe35281](https://github.com/yapishu/vere/commit/211fe3528138bfb808ffa6a72bee48f518b9cde0) | compare pivot hashes during map and set insertion | [Incremental](#change-211fe35281) |
| [daf1081039](https://github.com/yapishu/vere/commit/daf1081039610cbcffec8c1cb6769db0399e2dbe) | find compiled programs before allocating cache keys | [Program lookup and live Nock evaluation](#change-daf1081039) |
| [e3a773afcc](https://github.com/yapishu/vere/commit/e3a773afcc96febed06a36e149f05bf8355527d3) | pass pair samples directly to prepared native workers | [Incremental](#change-e3a773afcc) |
| [472cfcaa1c](https://github.com/yapishu/vere/commit/472cfcaa1c1ac39e407b7d6049ae4ec66b0a495b) | pass a selected field through a literal gate to its sample worker | [Incremental](#change-472cfcaa1c) |
| [34bf418767](https://github.com/yapishu/vere/commit/34bf41876735e32201d0e21aa1e71e8a311f6b06) | sort numeric samples by their verified atom order | [Numeric sorting](#change-34bf418767) |
| [0bb2d1f40c](https://github.com/yapishu/vere/commit/0bb2d1f40cc982a098b46ee28ba7ebe873ef67d6) | pass fields through nested literal doors to their worker | [Live sets, maps and prettyprinting](#change-0bb2d1f40c) |
| [3b5be6d26c](https://github.com/yapishu/vere/commit/3b5be6d26cf933987d88921837d0622319f3cb00) | give costly transient memo entries extra clock passes | [Compiler and replay measurements](#change-3b5be6d26c) |
| [401377c8f2](https://github.com/yapishu/vere/commit/401377c8f25aec755ed96e87e4f88634e5829cec) | copy promoted atom payloads in bulk | [Receive events and atom promotion](#change-401377c8f2) |
| [fee2af07ea](https://github.com/yapishu/vere/commit/fee2af07eaa8bbb3c5bb091c658c2ee405bc54cc) | decode wide atom payloads a word at a time | [Cue and receive events](#change-fee2af07ea) |
| [8c7f4c5f28](https://github.com/yapishu/vere/commit/8c7f4c5f28eb4665727fc30eeb330741dfaf0fce) | retain whole atom fields and assemble octets directly | [Receive events and live byte assembly](#change-8c7f4c5f28) |
| [4356a1207d](https://github.com/yapishu/vere/commit/4356a1207d1fbaa35dc4ff284a28b82b821955fc) | hash independent wide leaves during one mug walk | [Noun mugs and receive events](#change-4356a1207d) |
| [212cc4421a](https://github.com/yapishu/vere/commit/212cc4421a39e9a7177b6dcf607b84e98a90c4a6) | pass a checked pair field to a registered native worker | [Live gate calls and compiler events](#change-212cc4421a) |
| [1ee5e52f79](https://github.com/yapishu/vere/commit/1ee5e52f791add12f72701cfd8bdd74cbb5c6a25) | reuse arm lookups on ancestor chapter trees | [Compiler and live arm lookup timings](#change-1ee5e52f79) |
| [3e86f94e6c](https://github.com/yapishu/vere/commit/3e86f94e6c763d1fa3fcf5ddd4238f54fcadf5dc) | share home arm lookups in page padding | [Captured compiler work and complete ship timings](#change-3e86f94e6c) |
| [23f8e099c2](https://github.com/yapishu/vere/commit/23f8e099c2ce584c376c5648025683b6d46728ad) | compare the repeated leg of a type expansion key once | [Compiler lookups and live type expansion](#change-23f8e099c2) |
| [f9b3bd1a3d](https://github.com/yapishu/vere/commit/f9b3bd1a3ddc435e3f49d87fe79f64ffaafd3717) | reuse the enclosing type and arm list on an unchanged gate argument edit | [Desk allocation counts and live edits](#change-f9b3bd1a3d) |
| [57bbb81289](https://github.com/yapishu/vere/commit/57bbb8128949b35024d0a2082a29b1c0bcf0b159) | check the write and edit union alternatives in one traversal | [Compiler and live union edits](#change-57bbb81289) |
| [6594be857f](https://github.com/yapishu/vere/commit/6594be857f7ae845854fafc8f0131225a5a0a5e7) | project a pushed type directly during hold expansion | [Compiler type projections](#change-6594be857f) |
| [949a0ecc46](https://github.com/yapishu/vere/commit/949a0ecc46bad451f636047b333ede7ee1303a2a) | infer branches together when a condition preserves the subject type | [Conditional type inference](#change-949a0ecc46) |
| [c5e8382dda](https://github.com/yapishu/vere/commit/c5e8382dda54b8dd9dde8e4a2d942bef785b57ec) | check deferred types during Kelvin 135 nesting | [Nesting checks on deferred types](#change-c5e8382dda) |
| [4396b0e69d](https://github.com/yapishu/vere/commit/4396b0e69d28ef103a6372e327079e1d422eac9c) | check wet subject pushes without rebuilding the syntax tree | [Wet-gate subject pushes](#change-4396b0e69d) |
| [d396e4afac](https://github.com/yapishu/vere/commit/d396e4afacd5b0f196bcb15819e0467010b3365b) | check both wet conditional arms under an unchanged subject | [Conditionals in wet-gate type checking](#change-d396e4afac) |
| [60e709ec40](https://github.com/yapishu/vere/commit/60e709ec40fc38450374293f7f9a9c37a9003cf5) | read wet-gate slot compositions directly from both types | [Numeric slot compositions in wet-gate checks](#change-60e709ec40) |
| [0acd3925a0](https://github.com/yapishu/vere/commit/0acd3925a02f2f27d7e474878856a7cebcdbddab) | pass two sample fields directly to the registered jet | [Paired samples in Nock gate calls](#change-0acd3925a0) |
| [83b775254a](https://github.com/yapishu/vere/commit/83b775254a3add02a660573b0c69b49745a0f861) | expand indirect molds in the Kelvin 135 open jet | [Indirect mold factories](#change-83b775254a) |
| [41c03924fa](https://github.com/yapishu/vere/commit/41c03924fa99c55fd49cda571b2b36290c152163) | build a mold sample and its normalizer in one traversal | [Mold samples and normalizers](#change-41c03924fa) |
| [d45fbab1d5](https://github.com/yapishu/vere/commit/d45fbab1d5c28a99fa5ee639250d99ecbba42187) | share primitive mold samples with their normalizers | [Primitive mold samples](#change-d45fbab1d5) |
| [240617678a](https://github.com/yapishu/vere/commit/240617678a52f3a173560c947ac1581a2b8e2e90) | build union guards and normalizers together | [Tagged unions and choice molds](#change-240617678a) |
| [2e8563c027](https://github.com/yapishu/vere/commit/2e8563c027af2b52f88ceaf112972d995a16c935) | write ship names directly into a cord | [Ship names in Groups JSON](#change-2e8563c027) |
| [20831563ab](https://github.com/yapishu/vere/commit/20831563ab699efa87961ac68555335895e5633f) | escape text atoms directly into path segments | [Text atoms in request paths](#change-20831563ab) |
| [8a0e14cd39](https://github.com/yapishu/vere/commit/8a0e14cd39064a2ed73462580e6f4499ba16fbbf) | parse text path segments directly from the cord | [Reading text from reply wires and search paths](#change-8a0e14cd39) |
| [b1e57a4e9f](https://github.com/yapishu/vere/commit/b1e57a4e9ff5840c7ab877d2757e53f7518d1700) | pack power-of-two digit folds into one atom | [Packing power-of-two digit folds](#change-b1e57a4e9f) |
| [1e1bdb5bed](https://github.com/yapishu/vere/commit/1e1bdb5bed95dd6188d10d2a207dc12f23721c4b) | group arithmetic digit folds into machine words | [Grouping digits in arithmetic folds](#change-1e1bdb5bed) |
| [efe3344192](https://github.com/yapishu/vere/commit/efe3344192f155125b44ccac2beba9cb481f1a53) | scan mapped character runs in stir | [Scanning mapped character parsers](#change-efe3344192) |
| [185b68afdf](https://github.com/yapishu/vere/commit/185b68afdf84064c15407afa8fc1472f4fca9826) | pack byte tapes in one traversal | [Packing byte tapes into atoms](#change-185b68afdf) |
| [25f84fd0f1](https://github.com/yapishu/vere/commit/25f84fd0f1c44efd911f93ba1974cea913e37d3d) | fuse resolved prefix comparisons in list filters | [Comparing path prefixes in Clay reads](#change-25f84fd0f1) |
| [e5b8c42f9b](https://github.com/yapishu/vere/commit/e5b8c42f9b4e05c34567ddc260684afbf9889f8f) | reuse edited cores across mapped gate calls | [Reusing edited cores in mapped gate calls](#change-e5b8c42f9b) |
| [8fd3108da3](https://github.com/yapishu/vere/commit/8fd3108da319f03b79aff2f6eb6052ad3cffd053) | use shared subtrees to match type expansion keys | [Matching type expansions through shared subtrees](#change-8fd3108da3) |
| [4bd5eee711](https://github.com/yapishu/vere/commit/4bd5eee7117e0acc8e5cea30f0e62d8894b73b14) | start the mug traversal only for uncached cells | [Reading the mug before walking a noun](#change-4bd5eee711) |
| [6f32a9df58](https://github.com/yapishu/vere/commit/6f32a9df58763aa0ff20d7ec19d43ff4a2bb99de) | compute mug sort keys once per list element | [Computing mug-order sort keys once per element](#change-6f32a9df58) |
| [bb0dcc3045](https://github.com/yapishu/vere/commit/bb0dcc3045006f1bd931ec90b90821f10c98381a) | sort records by a verified numeric field | [Sorting records by a verified numeric field](#change-bb0dcc3045) |
| [38c249ab67](https://github.com/yapishu/vere/commit/38c249ab675d164ef432944d222a9b88caed6d6a) | resolve a record sort from its first comparison | [Recognizing the field order after one comparison](#change-38c249ab67) |
| [e6b5fb3f0c](https://github.com/yapishu/vere/commit/e6b5fb3f0cbbe4d5ef73c0eb8947ea8a21ae0a0d) | distribute record sorts by the digits of direct atom fields | [Sorting direct atom fields by digit](#change-e6b5fb3f0c) |
| [6b616102b9](https://github.com/yapishu/vere/commit/6b616102b9971177e36c7f36e2242ba8716db145) | pass literal samples directly to verified jet workers | [Passing literal samples directly to jet workers](#change-6b616102b9) |
| [a4d67756b0](https://github.com/yapishu/vere/commit/a4d67756b001b962733c21eaca1cbc6219433548) | reuse the cells of unshared diagnostic frames | [Reusing cells from popped trace frames](#change-a4d67756b0) |
| [f9c25132a9](https://github.com/yapishu/vere/commit/f9c25132a9bf92bea1bb25c9cd599e95a364233e) | recognize source-annotated numeric field comparisons | [Sorting through literal source positions](#change-f9c25132a9) |
| [128bd38b0f](https://github.com/yapishu/vere/commit/128bd38b0f1ac430cbf873b9352a3f4e3617fc56) | verify deep library paths by their leading axis bits | [Verifying deep library paths](#change-128bd38b0f) |
| [7e21a5a5e5](https://github.com/yapishu/vere/commit/7e21a5a5e5395f06f3191ffaa08c5f91ea362a43) | print absolute dates from Gregorian era coordinates | [Printing absolute dates from Gregorian eras](#change-7e21a5a5e5) |
| [d909ec3395](https://github.com/yapishu/vere/commit/d909ec33952ba61fa92bdc7c88ed1f0d1d452c48) | read absolute dates in Gregorian era coordinates | [Reading dates as Gregorian day and clock offsets](#change-d909ec3395) |
| [9b88e70d5c](https://github.com/yapishu/vere/commit/9b88e70d5c5935c584aac55890e4f49460af4540) | pack grouped hexadecimal and base-32 digits into noun words | [Packing grouped hexadecimal and base-32 literals](#change-9b88e70d5c) |
| [a0ce98b324](https://github.com/yapishu/vere/commit/a0ce98b324b75eff5bbd6be71b05ca4ed31fbc5f) | decode object tuples through verified map and field gates | [Reading object tuples through verified field gates](#change-a0ce98b324) |
| [52aa5f5ff7](https://github.com/yapishu/vere/commit/52aa5f5ff79f175eb9c7903550323779507ecc76) | merge the upstream sand allocator | [Merged allocator comparison](#change-58c0580af4) |
| [58c0580af4](https://github.com/yapishu/vere/commit/58c0580af4bc0610dba28b56646941232b6a6379) | keep borrowed lookups outside the current road and its sand | [Borrowing nouns across roads with sand allocation](#change-58c0580af4) |
| [62e0f21112](https://github.com/yapishu/vere/commit/62e0f21112e75fb546c360a0d5e0fc54a241445b) | check sand-backed tree keys and arm table placement | [Road ownership tests](#change-58c0580af4) |
| [7d869d09ec](https://github.com/yapishu/vere/commit/7d869d09ecb94e97e54fae2b0c66fafaebf9db2a) | merge upstream sand accounting | [Presence decoding with upstream sand accounting](#change-7d869d09ec) |
| [e7146598bc](https://github.com/yapishu/vere/commit/e7146598bc8fb709d1f1489a282d6fe4ac58e2a4) | recognize bounded byte searches at program entry | [Searching consecutive byte windows in atoms](#change-e7146598bc) |
| [3c9ac11b47](https://github.com/yapishu/vere/commit/3c9ac11b475616e05cb3f24b9a668d0a71be6e47) | stream atom blocks through verified split, map and pack calls | [Mapping fixed-width atom blocks without temporary lists](#change-3c9ac11b47) |
| [68730d6f00](https://github.com/yapishu/vere/commit/68730d6f00c6cac58d169c7ca81b841e811b1ff7) | translate byte intervals through verified arithmetic gates | [Translating verified byte ranges in Nock callbacks](#change-68730d6f00) |
| [a1a7de2b0c](https://github.com/yapishu/vere/commit/a1a7de2b0cb2d599a3dd375c99ee4b51add25e85) | share unchanged tape tails under verified byte guards | [Mapping byte ranges over noun lists and sharing the unchanged suffix](#change-a1a7de2b0c) |
| [e375b392f2](https://github.com/yapishu/vere/commit/e375b392f2b60382a9e89575e43a51813bfd069d) | follow verified parser choices on the original input | [Following ordered character parsers on one input](#change-e375b392f2) |
| [17e4938451](https://github.com/yapishu/vere/commit/17e49384514f9ab9d5e1e4bd027a598a61413563) | construct sampled gates through resolved interpreted arms | [Constructing sampled gates through interpreted arms](#change-17e4938451) |
| [2daa7b204a](https://github.com/yapishu/vere/commit/2daa7b204aeee4dc87690f7233737f57b260b1cd) | reuse the interpreted first binding of a gate builder | [Reusing the first interpreted binding of a gate builder](#change-2daa7b204a) |
| [8900826734](https://github.com/yapishu/vere/commit/8900826734d1fb37abe23c1d146c13cbdce19c92) | resume an interpreted gate builder at its final call | [Resuming an interpreted gate builder at its final call](#change-8900826734) |
| [6d97f982a6](https://github.com/yapishu/vere/commit/6d97f982a62cce167e171709b3c01024421083bc) | pass the remaining input to a parser sequence | [Following a character parser into a sequence](#change-6d97f982a6) |
| [d7141e020a](https://github.com/yapishu/vere/commit/d7141e020a8ead5d8999ca6847e1aad3b106b593) | reject a composite parser at its starting position | [Rejecting a parser at its first character](#change-d7141e020a) |
| [b4bf553f1d](https://github.com/yapishu/vere/commit/b4bf553f1d4922b94a0494fdf6728f22d9de5060) | construct the prefix of a decrement-and-cons loop | [Building a counted list prefix](#change-b4bf553f1d) |
| [c7ed6f4806](https://github.com/yapishu/vere/commit/c7ed6f480692e01ef6b889c0c73d430cdfc373f4) | join the fragments of a recursive tree rendering once | [Rendering a tree of list fragments](#change-c7ed6f4806) |
| [b85afc12d4](https://github.com/yapishu/vere/commit/b85afc12d4ccd61ba2bcbdcc5dc5ab60353181cd) | reject a tuple when its first literal cannot match | [Rejecting a tuple at its first literal](#change-b85afc12d4) |
| [8ba06eaf03](https://github.com/yapishu/vere/commit/8ba06eaf03bff4385427a96e3515340276c77d6d) | stream tree renderings through a bounded fragment buffer | [Streaming fragments into a rendered list](#change-8ba06eaf03) |
| [836a2720c6](https://github.com/yapishu/vere/commit/836a2720c6d67b3f8567b7998b73d6005601e281) | return a counted cell directly to a partially free page | [Returning a cell to a partially free page](#change-836a2720c6) |
| [3159c27c7b](https://github.com/yapishu/vere/commit/3159c27c7b848441fe58c3da14ba2d0a00f86f0e) | classify byte inputs of singleton list maps | [Classifying byte inputs of a list map](#change-3159c27c7b) |
| [0c31bfd2a1](https://github.com/yapishu/vere/commit/0c31bfd2a1309ba1cbe2ac4baeea9dc960fd6ea1) | consume bounded character parses in one span | [Consuming bounded character parses in one span](#change-0c31bfd2a1) |
| [6392fd5dd6](https://github.com/yapishu/vere/commit/6392fd5dd65ca44c58a4d2cdac244640d4c7db4e) | scan characters shared by verified parser alternatives | [Scanning repeated parser alternatives one byte at a time](#change-6392fd5dd6) |
| [d7e3c33be3](https://github.com/yapishu/vere/commit/d7e3c33be3002d3591b964452d8f2719628bfcee) | release full pages of unshared list cells together | [Returning a full page of unshared list cells](#change-d7e3c33be3) |

## Measurements by change

<a id="change-696a08825a"></a>

### Index jam reads and encode shared subtrees once

**Historical component controls.** The exact-size encoder cut Hoon jam across 143 events from 3,306.1 to 1,185.5 ms. In separate comparisons, word decoding cut the pier decoder from 411.33 to 361.83 ms and the page directory cut a read of axes 2 and 14 from 175.99 to 99.24 ms. Each comparison has its own starting build.

- [696a08825a](https://github.com/yapishu/vere/commit/696a08825aed2fc0f2aacad7000092964e7331e2) — noun: index jam reads and encode shared subtrees once

**Real event records**

| Workload | Upstream develop | Branch | Candidate | Less vs branch | Less vs develop |
|---|---:|---:|---:|---:|---:|
| Hoon slab, 143 records (ms) | 3,012.9 | 3,306.1 | 1,185.5 | +64.1% | +60.7% |
| Hoon slab, other 142 (ms) | 112.5 | 108.6 | 46.6 | +57.1% | +58.6% |
| Hoon slab, process peak RSS (MiB) | 1,707.4 | 1,108.5 | 820.0 | +26.0% | +52.0% |
| IPC buffer, 143 records (ms) | 2,774.6 | 3,058.6 | 1,165.7 | +61.9% | +58.0% |
| IPC buffer, other 142 (ms) | 114.2 | 115.8 | 50.7 | +56.2% | +55.6% |
| IPC buffer, process peak RSS (MiB) | 1,455.4 | 856.6 | 819.9 | +4.3% | +43.7% |

**Inside a running ship**

| Workload | Upstream develop | Branch | Candidate | Less vs branch | Less vs develop |
|---|---:|---:|---:|---:|---:|
| List of 80,000 consecutive atoms (ms) | 25.069 | 24.590 | 10.819 | +56.0% | +56.8% |
| 80,000 distinct pairs (ms) | 51.151 | 51.008 | 26.889 | +47.3% | +47.4% |
| 80,000 records with 1,984 possible values (ms) | 16.447 | 15.639 | 12.591 | +19.5% | +23.4% |
| 80,000 references to one record (ms) | 12.384 | 12.727 | 7.298 | +42.7% | +41.1% |
| One MiB atom inside a pair (ms) | 0.247 | 0.259 | 0.226 | +12.7% | +8.5% |
| 20,000 separate two-atom messages (ms) | 12.901 | 11.680 | 6.824 | +41.6% | +47.1% |

**Compiler, replay and memory**

| Workload | Upstream develop | Branch | Candidate | Less vs branch | Less vs develop |
|---|---:|---:|---:|---:|---:|
| Hoon compile (s) | 23.11 | 16.93 | 17.31 | -2.2% | +25.1% |
| Prelude compile (s) | 24.20 | 17.41 | 17.66 | -1.4% | +27.0% |
| Checkpoint replay, first series (s) | 11.97 | 11.52 | 12.60 | -9.4% | -5.3% |
| Checkpoint replay, second series (s) | 8.36 | 8.32 | 7.98 | +4.1% | +4.6% |
| Cold replay, one observation (s) | 439.84 | 337.32 | 332.82 | +1.3% | +24.3% |
| Resumed ship PSS (MiB) | 274.6 | 276.1 | 275.6 | +0.2% | -0.4% |
| Worker peak RSS (MiB) | 228.5 | 229.9 | 229.7 | +0.1% | -0.5% |

**Stored event corpus**

| All 143 records, ms | Upstream develop | Branch before | Candidate | Less time vs branch | Less time vs develop |
| --- | ---: | ---: | ---: | ---: | ---: |
| Registered Nock cue gate | 2,531.93 | 512.10 | 477.82 | 6.7% | 81.1% |
| Pier decoder | 2,061.62 | 411.33 | 361.83 | 12.0% | 82.4% |
| Two event fields | 2,147.26 | 239.01 | 192.96 | 19.3% | 91.0% |

**Real event records**

| Median elapsed, ms | Upstream develop | Branch before | Directory | Time vs branch | Faster trials vs branch |
| --- | ---: | ---: | ---: | ---: | ---: |
| Timestamp and event tag, axes 2 and 14 | 2,371.96 | 175.99 | 99.24 | 43.6% less | 6/6 |
| Reusable pier decoder | 2,407.53 | 393.88 | 323.19 | 17.9% less | 5/6 |
| Registered Nock `+cue` gate | 3,281.86 | 517.33 | 433.22 | 16.3% less | 6/6 |

**Real event records**

| Median peak process RSS, MiB | Upstream develop | Branch before | Directory | RSS vs branch |
| --- | ---: | ---: | ---: | ---: |
| Timestamp and event tag, axes 2 and 14 | 1,372.6 | 314.4 | 303.5 | 3.5% less |
| Reusable pier decoder | 1,372.6 | 656.3 | 645.4 | 1.7% less |
| Registered Nock `+cue` gate | 1,105.5 | 958.8 | 947.2 | 1.2% less |

<a id="change-f19b814606"></a>

### Share comparisons and build canonical collections in bulk

**Historical component controls.** The bulk builder cut construction of a set of 20,000 atoms from 14.188 to 0.620 ms. Comparing equal lists of 120,000 atoms fell from 26.555 to 3.178 ms against the parent of the equality change. The report also counts peak allocated bytes for the collection jobs.

- [f19b814606](https://github.com/yapishu/vere/commit/f19b81460633720681ad9127cbe971b1c1a0381f) — noun: share comparisons and build canonical collections in bulk

**Live ship operations**

| Workload, ms | Develop | Starting branch | Final | Less time vs develop |
| --- | ---: | ---: | ---: | ---: |
| Build a set of 20,000 atoms | 13.633 | 14.188 | 0.62 | 95.5% |
| Build a map of 20,000 pairs | 16.064 | 17.102 | 0.755 | 95.3% |
| Build a map from 20,000 pairs with 257 keys | 7.622 | 8.289 | 0.689 | 91.0% |
| Extract 20,000 atom keys | 15.059 | 14.46 | 2.119 | 85.9% |
| Extract 20,000 two-atom keys | 13.191 | 12.521 | 2.288 | 82.7% |
| Extract 256 keys | 0.103 | 0.096 | 0.024 | 76.7% |
| Build an eight-pair map | 0.007 | 0.008 | 0.006 | 14.3% |
| Build from 20,000 copies of one pair | 0.574 | 0.631 | 0.099 | 82.8% |

**Live ship operations**

| Workload, ms | Develop | Parent of equality change | Final | Less time vs develop |
| --- | ---: | ---: | ---: | ---: |
| Equal lists of 120,000 atoms | 25.805 | 26.555 | 3.178 | 87.7% |
| Same 120,000 atoms with one extra tail element | 3.448 | 3.966 | 2.138 | 38.0% |
| Equal lists of 120,000 two-atom records | 71.951 | 65.794 | 14.255 | 80.2% |
| Equal lists of 256 atoms | 0.003 | 0.003 | 0.003 | 0.0% |

**Memory**

| Operation | Develop peak bytes | Starting branch peak bytes | Final peak bytes |
| --- | ---: | ---: | ---: |
| Build a set of 20,000 atoms | 1,589,072 | 1,589,072 | 966,480 |
| Build a map of 20,000 pairs | 1,589,072 | 1,589,072 | 966,480 |
| Build a map from 20,000 pairs with 257 keys | 999,248 | 999,248 | 327,680 |
| Extract 20,000 atom keys | 638,800 | 638,800 | 524,112 |
| Equal lists of 120,000 atoms | 4,911,792 | 4,911,792 | 512 |
| Equal lists of 120,000 two-atom records | 8,926,288 | 8,926,288 | 2,304,032 |

<a id="change-8dc2cd5bf5"></a>

### Share subject paths and evaluate eligible folds over shared nouns

**Historical component and cumulative controls.** The finite-fold experiment cut whole cold replay by 27.8% and 28.0% in two pairs that exchanged cores. Peak RSS grew 0.8 MiB. A separate subject-path experiment cut full replay by 1.2% and took 7.8% longer on 96 group and channel reads. The signed review tree also has an end-to-end comparison covering the first three commits together. Its HTTP row used an earlier integrated executable.

- [8dc2cd5bf5](https://github.com/yapishu/vere/commit/8dc2cd5bf5df6ee9672cd3c5f0ab2ae20c4249a6) — nock: share subject paths and evaluate eligible folds over shared nouns

**Evaluating two-state folds on shared noun trees**

| Cold replay | Control CPU | Fold CPU | Branch control | Fold | Less time | Peak RSS, control / fold |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 12 | 4 | 308.01 s | 222.48 s | 27.8% | 1,085.1 / 1,085.9 MiB |
| 2 | 4 | 12 | 295.60 s | 212.95 s | 28.0% | 1,085.1 / 1,085.9 MiB |

**Other workloads**

| Workload | Branch control | Fold |
|---|---:|---:|
| Compile Hoon | 17.74 s | 17.45 s |
| Compile Prelude | 18.39 s | 18.08 s |
| Synthetic shared tree, 16 direct merges | 120.57 ms | 0.30 ms |
| Synthetic shared tree, 16 curried merges | 266.22 ms | 0.83 ms |
| Synthetic tree, merge outside the two-state domain | 100.25 ms | 99.52 ms |

**Compiled paths through a Nock subject**

| Workload | Upstream develop | Branch control | Compiled projections | Less time vs. branch |
|---|---:|---:|---:|---:|
| Compile Hoon | 23.23 s | 17.09 s | 17.17 s | -0.4% |
| Compile Prelude | 23.77 s | 17.12 s | 17.21 s | -0.5% |
| Cold replay through event 143 | 443.90 s | 280.68 s | 277.37 s | +1.2% |
| 96 populated group and channel reads | 1.848 s | 1.354 s | 1.460 s | -7.8% |

**What sharing saves**

| Envelope axis | Tag, branch | Tag, candidate | Less time | Nested heads, branch | Nested heads, candidate | Less time |
|---|---:|---:|---:|---:|---:|---:|
| 6 | 12.1 ns | 11.5 ns | 5.3% | 20.4 ns | 12.9 ns | 36.6% |
| 30 | 14.9 ns | 13.4 ns | 10.2% | 22.1 ns | 14.4 ns | 34.9% |
| 510 | 20.7 ns | 17.9 ns | 13.7% | 30.9 ns | 18.3 ns | 40.7% |

**Vere runtime benchmarks**

| Workload | Upstream develop | Optimized | Change in elapsed time |
|---|---:|---:|---:|
| Cold replay through event 143 | 405.63 s | 193.99 s | 52.2% lower |
| Compile Hoon | 22.55 s | 15.99 s | 29.1% lower |
| Compile Prelude | 23.26 s | 16.40 s | 29.5% lower |
| Resume and replay events 233–249 | 1.310 s | 1.356 s | 3.5% higher |
| 96 authenticated group and channel reads | 1.845 s | 1.411 s | 23.5% lower |

<a id="change-6438085868"></a>

### Reuse gate-builder results on the current road

**Review integration.** The saved integration run measures four compiler pairs. The table uses median wall seconds and median process peak RSS. The ordinary review binary and the integrated gate-builder binary produced the same recorded compiler digests.

- [6438085868](https://github.com/yapishu/vere/commit/6438085868268f98b8581170ca83355c38519929) — nock: reuse gate-builder results on the current road

**Gate-builder integration**

| Workload | Pairs | Review wall, s | Integrated wall, s | Less wall time | Review peak RSS, MiB | Integrated peak RSS, MiB |
|---|---:|---:|---:|---:|---:|---:|
| Hoon | 4 | 17.040 | 16.190 | 5.0% | 118.21 | 94.16 |
| Prelude | 4 | 17.225 | 16.855 | 2.1% | 115.52 | 90.99 |

<a id="change-6539f8c340"></a>

### Searching compressed event logs for nested patterns

**Multiple commits.** The first change implements structural matching over jam. The second puts the search in the standard binary. Seven patterns over 143 log records took 446.81 ms with ordinary cue plus matching and 100.63 ms with integrated search. The packaging change has no independent timing.

- [6539f8c340](https://github.com/yapishu/vere/commit/6539f8c3400e1f737a904002b3491c9ed1caaa5e) — noun: match nested patterns directly on jammed nouns
- [7b3ed7d66e](https://github.com/yapishu/vere/commit/7b3ed7d66e0447dbfc0176bd93ee2cdfc726913e) — vere: include jam search in the standard binary

Stack parent before this group is [6438085868](https://github.com/yapishu/vere/commit/6438085868268f98b8581170ca83355c38519929).

**Integrated jam search**

| Event corpus, seven patterns | Trials per build | Review cue and matcher, ms | Integrated direct search, ms | Less wall time | Cue / direct peak RSS, MiB |
|---|---:|---:|---:|---:|---:|
| Events 1–143 | 8 | 446.81 | 100.63 | 77.5% | 533.24 / 141.37 |
| Same epoch without the largest event | 8 | 38.51 | 7.13 | 81.5% | 63.60 / 9.18 |
| Events 144–249 | 8 | 4.06 | 1.63 | 59.9% | 1.38 / 0.38 |

<a id="change-e5713418e5"></a>

### Cite published techniques beside their implementations

**Documentation only.** Adds references beside the implementations. No runtime performance claim.

- [e5713418e5](https://github.com/yapishu/vere/commit/e5713418e53abe406acae750427efa25456d0522) — noun: cite published techniques beside their implementations

<a id="change-08b2c5a143"></a>

### Shared map unions, indexed subsequences and JSON string runs

**Multiple commits, distinct operations.** In commit order, a one-edit map union took 77.6% less time, a Vere source diff took 74.9% less, and JSON encoding of 49 posts took 46.2% less. These operation timings use a build containing all three jets. Interleaved map union took 2.9% longer. The map driver retaining 16 versions fell from 33.42 to 4.02 MiB peak RSS.

- [08b2c5a143](https://github.com/yapishu/vere/commit/08b2c5a143038793a50cfc062ff63b6a3411e518) — jets: preserve shared branches when uniting noun maps
- [41c63206f0](https://github.com/yapishu/vere/commit/41c63206f0aeb975e9e3505e0b80a415fa023793) — jets: index matching positions directly in longest common subsequence
- [ed501841e1](https://github.com/yapishu/vere/commit/ed501841e135b47cf9146caa17f38fd1a1064977) — jets: copy ordinary JSON string bytes in runs

**Native operations in median CPU milliseconds per call**

| Workload | Develop | Review | Candidate | Less vs develop | Less vs review |
|---|---:|---:|---:|---:|---:|
| map / same | 0.8188 | 0.8103 | 0.1795 | +78.1% | +77.8% |
| map / one-edit | 0.8106 | 0.7973 | 0.1786 | +78.0% | +77.6% |
| map / separate | 0.9452 | 0.9435 | 0.3965 | +58.0% | +58.0% |
| map / interleaved | 45.4041 | 45.9080 | 47.2217 | -4.0% | -2.9% |
| map / small | 0.0800 | 0.0905 | 0.0804 | -0.5% | +11.2% |
| lcs / vere-source | 12.2760 | 12.3427 | 3.1038 | +74.7% | +74.9% |
| lcs / repeated | 10.5647 | 10.5218 | 4.4394 | +58.0% | +57.8% |
| lcs / sparse-edits | 11.7189 | 11.7239 | 0.7563 | +93.5% | +93.5% |
| json / 49-posts | 0.0593 | 0.0609 | 0.0328 | +44.8% | +46.2% |
| json / 8-posts | 0.0099 | 0.0101 | 0.0054 | +45.3% | +46.2% |
| json / groups | 0.0076 | 0.0079 | 0.0046 | +39.9% | +41.6% |
| json / plain | 0.7003 | 0.6973 | 0.0990 | +85.9% | +85.8% |
| json / sparse-escapes | 0.7264 | 0.7342 | 0.1103 | +84.8% | +85.0% |
| json / dense-escapes | 0.7761 | 0.7528 | 0.7240 | +6.7% | +3.8% |

**Peak process RSS in MiB**

| Workload | Develop | Review | Candidate | Less vs develop | Less vs review |
|---|---:|---:|---:|---:|---:|
| maps | 33.69 | 33.42 | 4.02 | +88.1% | +88.0% |
| lcs | 23.97 | 23.89 | 13.24 | +44.8% | +44.6% |

**Whole workloads**

| Workload | Develop | Review | Candidate | Less vs develop | Less vs review |
|---|---:|---:|---:|---:|---:|
| Compile hoon (s) | 22.17 | 14.95 | 14.77 | +33.4% | +1.2% |
| Compile prelude (s) | 22.88 | 15.25 | 15.35 | +32.9% | -0.6% |
| Authenticated HTTP, 49 posts (ms) | 19.92 | 16.25 | 15.77 | +20.8% | +2.9% |
| Authenticated HTTP, Eight posts (ms) | 15.02 | 11.79 | 11.59 | +22.8% | +1.7% |
| Authenticated HTTP, Group list (ms) | 19.96 | 14.81 | 14.60 | +26.8% | +1.4% |

<a id="change-e89ef1269b"></a>

### Stream unions of comparable noun maps in key order

**Focused operation.** Streaming map union cut the measured unions from events 14 and 16 by 83.0% and 92.1%. Fully interleaved input benefited most in the shape tests. The benchmark records eligible calls so the times can be interpreted in proportion to their frequency.

- [e89ef1269b](https://github.com/yapishu/vere/commit/e89ef1269b9e85360a62fa0bbfc60289613ec8b6) — jets: stream unions of comparable noun maps in key order

**How often map union streams**

| Event | Left keys | Right keys | Overlap | Side switches among unshared keys | Review ms | Streaming ms | Paired reduction |
|---|---|---|---|---|---|---|---|
| 14 | 624 | 129 | 28 | 178 | 0.2015 | 0.0344 | 83.0% |
| 16 | 490 | 803 | 76 | 521 | 0.9164 | 0.0716 | 92.1% |

**How often map union streams**

| Map fixture | Review ms | Streaming candidate ms | Paired reduction | Pair range |
|---|---|---|---|---|
| interleaved | 46.9571 | 3.9827 | 91.9% | +89.0% to +93.0% |
| half-overlap | 33.5249 | 33.2553 | 1.5% | -0.1% to +40.5% |
| one-edit | 0.2633 | 0.2465 | 7.1% | +3.0% to +15.8% |
| small | 0.0805 | 0.0787 | 0.8% | -9.2% to +13.0% |
| skew-384 | 1.3071 | 1.2961 | 0.9% | -0.2% to +4.6% |
| vere-files | 0.6181 | 0.0701 | 88.5% | +87.6% to +88.8% |

<a id="change-6d26b65b43"></a>

### Reconstruct dense longest common subsequences in bit stripes

**Focused variant.** The dense subsequence algorithm with the overlap check cut the Vere source diff by 57.2%. Clay source took 1.0% longer and disjoint repeated values took 0.6% longer. Use the overlap-check column for the integrated algorithm.

- [6d26b65b43](https://github.com/yapishu/vere/commit/6d26b65b43c0789197183f1b3452bfca17aad098) — jets: reconstruct dense longest common subsequences in bit stripes

**Thread CPU for the dense subsequence jet. Absolute milliseconds refer to the overlap-check comparison**

| Fixture | Research vs review | With overlap check vs review | Review ms¹ | With check ms¹ |
|---|---:|---:|---:|---:|
| Clay source diff | -0.3% | -1.0% | 3.1433 | 3.1764 |
| Vere source diff | +59.4% | +57.2% | 3.0110 | 1.2893 |
| Disjoint repeated values | -15.5% | -0.6% | 0.2650 | 0.2670 |
| Sparse edits | +0.0% | -0.4% | 0.7584 | 0.7595 |
| Repeated symbols | +89.6% | +89.0% | 4.3182 | 0.4757 |

<a id="change-e07a7bdb9b"></a>

### Resolve structural wings directly in k137 fond

**Incremental.** Kelvin 137 structural wing resolution cut Hoon and Prelude compiler evaluation by paired medians of 10.3% and 12.0%. The ranges in the table show run-to-run spread.

- [e07a7bdb9b](https://github.com/yapishu/vere/commit/e07a7bdb9b52dfc03228bfb9948efe0268bf7a8f) — jets: resolve structural wings directly in k137 fond

Stack parent before this change is [6d26b65b43](https://github.com/yapishu/vere/commit/6d26b65b43c0789197183f1b3452bfca17aad098).

**Timing**

| Workload | Pairs | Review s | Research s | Paired reduction | Pair range | Review peak MiB | Research peak MiB |
|---|---:|---:|---:|---:|---:|---:|---:|
| Hoon | 9 | 15.697 | 14.646 | 10.3% | 0.2% to 27.3% | 94.25 | 94.36 |
| Prelude | 9 | 16.469 | 14.290 | 12.0% | 9.0% to 22.7% | 91.09 | 91.19 |
| Clay | 2 | 168.115 | 160.975 | 4.2% | 1.6% to 6.8% | 418.39 | 418.59 |

**Timing**

| Compiler series | Workload | Pairs | Paired reduction | Pair range |
|---|---|---:|---:|---:|
| Alternating | hoon | 5 | 9.7% | 0.2% to 17.0% |
| Alternating | prelude | 5 | 12.0% | 9.0% to 18.9% |
| Synchronized | hoon | 4 | 11.8% | 3.4% to 27.3% |
| Synchronized | prelude | 4 | 12.5% | 11.8% to 22.7% |

<a id="change-8c48ac70c1"></a>

### Resolve k137 names across forks and completed holds

**Incremental.** Resolving names across forks and completed holds cut Hoon time by 7.7% and Prelude by 8.8% on Kelvin 137. The complete Clay desk-install event saw a much smaller change.

- [8c48ac70c1](https://github.com/yapishu/vere/commit/8c48ac70c1d4ce5033854e2088993f0877e07041) — jets: resolve k137 names across forks and completed holds

Stack parent before this change is [e07a7bdb9b](https://github.com/yapishu/vere/commit/e07a7bdb9b52dfc03228bfb9948efe0268bf7a8f).

**Review and candidate**

| Workload | Pairs | Control s | Candidate s | Paired reduction | Pair range | Control peak MiB | Candidate peak MiB |
|---|---:|---:|---:|---:|---:|---:|---:|
| hoon | 10 | 14.285 | 13.362 | 7.7% | -6.9% to 18.6% | 94.29 | 94.60 |
| prelude | 10 | 14.705 | 13.541 | 8.8% | -6.3% to 34.9% | 91.12 | 91.43 |
| Clay event 16 | 2 | 168.885 | 167.105 | 1.0% | 0.1% to 2.0% | 418.89 | 419.25 |

<a id="change-603faab90f"></a>

### Split noun maps and sets along a single search path

**Incremental.** Splitting the Arvo path map took 41.6% less time and splitting the corresponding set took 38.7% less. These are path-list operations.

- [603faab90f](https://github.com/yapishu/vere/commit/603faab90fbe33a00a37ddab6077725b1f48f0df) — jets: split noun maps and sets along a single search path

Stack parent before this change is [8c48ac70c1](https://github.com/yapishu/vere/commit/8c48ac70c1d4ce5033854e2088993f0877e07041).

**Direct splits for noun maps and sets**

| Keys | Manifest operation | Review µs | Candidate µs | Less time | Paired range |
| --- | --- | ---: | ---: | ---: | ---: |
| Path list | Arvo, map-split | 0.880 | 0.515 | 41.6% | 39.7–42.2% |
| Path list | Arvo, set-split | 0.837 | 0.511 | 38.7% | 37.7–40.0% |
| Path list | Arvo removals, map-difference | 207.879 | 107.245 | 48.2% | 47.0–49.7% |
| Path list | Arvo removals, set-difference | 194.378 | 109.101 | 44.1% | 43.1–45.1% |
| Path list | Arvo, map-split | 0.786 | 0.457 | 41.6% | 41.0–43.2% |
| Path list | Arvo, set-split | 0.750 | 0.445 | 40.6% | 34.8–42.6% |
| Path list | Arvo additions, map-difference | 209.993 | 92.227 | 56.0% | 55.3–56.8% |
| Path list | Arvo additions, set-difference | 198.497 | 94.976 | 52.4% | 51.5–53.0% |
| Path list | Vere, map-split | 0.962 | 0.592 | 38.6% | 37.7–40.5% |
| Path list | Vere, set-split | 0.941 | 0.594 | 37.1% | 34.9–38.3% |
| Path list | Vere removals, map-difference | 86.725 | 23.825 | 72.5% | 71.6–73.0% |
| Path list | Vere removals, set-difference | 53.027 | 23.375 | 55.5% | 52.5–57.3% |
| Flat cord | Arvo, map-split | 0.949 | 0.568 | 40.3% | 37.8–41.4% |
| Flat cord | Arvo, set-split | 0.900 | 0.538 | 39.9% | 38.0–41.5% |
| Flat cord | Arvo removals, map-difference | 177.166 | 97.976 | 45.0% | 44.0–46.9% |
| Flat cord | Arvo removals, set-difference | 164.177 | 95.456 | 41.7% | 40.1–46.1% |
| Flat cord | Vere, map-split | 0.993 | 0.600 | 39.4% | 37.8–39.9% |
| Flat cord | Vere, set-split | 0.949 | 0.580 | 38.8% | 37.1–39.6% |
| Flat cord | Vere removals, map-difference | 144.033 | 38.250 | 73.5% | 72.7–74.2% |
| Flat cord | Vere removals, set-difference | 75.442 | 31.404 | 59.0% | 53.4–61.4% |
| Flat cord | Arvo, map-split | 0.865 | 0.511 | 41.4% | 39.8–51.4% |
| Flat cord | Arvo, set-split | 0.813 | 0.485 | 40.3% | 39.5–40.6% |
| Flat cord | Arvo additions, map-difference | 166.749 | 80.974 | 51.5% | 49.5–54.6% |
| Flat cord | Arvo additions, set-difference | 155.938 | 79.124 | 49.4% | 47.7–50.2% |
| Flat cord | Vere, map-split | 0.972 | 0.589 | 39.6% | 37.1–39.8% |
| Flat cord | Vere, set-split | 0.933 | 0.576 | 38.6% | 36.6–42.9% |
| Flat cord | Vere additions, map-difference | 131.819 | 42.608 | 67.9% | 66.8–69.0% |
| Flat cord | Vere additions, set-difference | 69.345 | 34.104 | 50.3% | 40.7–54.2% |

<a id="change-322ced7dd8"></a>

### Intersect ordered noun maps and sets in one pass

**Incremental.** A bulk-edit path intersection benefited inside a running ship. The entire first commit event measured 193.521 versus 193.739 ms. The isolated intersection and full-event timings show how much of the operation was on the critical path.

- [322ced7dd8](https://github.com/yapishu/vere/commit/322ced7dd8306988ee66ceda3b9dfe5132ba5d78) — jets: intersect ordered noun maps and sets in one pass

Stack parent before this change is [603faab90f](https://github.com/yapishu/vere/commit/603faab90fbe33a00a37ddab6077725b1f48f0df).

**Inside a running ship**

| Workload | Review µs | Candidate µs | Less time, paired | Paired range |
| --- | ---: | ---: | ---: | ---: |
| First commit, 321 × 5 paths | 6.018 | 4.527 | +24.9% | +22.0 to +30.8% |
| Bulk edit, 337 × 326 paths | 84.236 | 24.574 | +70.8% | +69.7 to +72.2% |
| Single edit, 1 × 390 paths | 1.254 | 0.463 | +61.2% | +22.6 to +80.3% |
| Bulk edit, ancillary 6 × 6 map | 0.453 | 0.766 | -69.4% | -194.8 to -11.9% |

**Inside a running ship**

| Workload | Review ms | Candidate ms | Less time, paired | Paired range |
| --- | ---: | ---: | ---: | ---: |
| Complete first commit event | 193.521 | 193.739 | +0.1% | -3.7 to +3.1% |
| Complete bulk commit event | 202.289 | 201.755 | +0.1% | -1.5 to +2.3% |
| Complete single-edit event | 38.298 | 37.540 | +1.8% | -0.4 to +5.9% |

**Revision manifests**

| Workload | Review µs | Candidate µs | Less time, paired | Paired range |
| --- | ---: | ---: | ---: | ---: |
| Arvo, 455 upserts × 671 old paths | 372.056 | 26.049 | +93.0% | +92.3 to +93.6% |
| Vere, 65 upserts × 1,306 old paths | 80.840 | 54.081 | +33.1% | +29.7 to +33.9% |
| Arvo, complete maps | 553.083 | 29.476 | +94.7% | +94.2 to +94.9% |
| Arvo, complete sets | 356.372 | 28.748 | +91.9% | +90.9 to +92.4% |
| Vere, complete maps | 363.788 | 63.684 | +82.5% | +82.1 to +83.0% |
| Vere, complete sets | 167.820 | 61.744 | +63.1% | +62.6 to +63.9% |
| Vere, map and a persistent one-key edit | 69.122 | 3.470 | +95.0% | +94.7 to +95.1% |
| Arvo, map union | 57.873 | 57.726 | -0.9% | -23.7 to +7.6% |
| Vere, map union | 91.145 | 94.106 | -3.2% | -5.1 to -1.8% |

**Whole runtime and memory**

| Workload | Review s | Candidate s | Less time, paired | Paired range |
| --- | ---: | ---: | ---: | ---: |
| Hoon compile | 12.228 | 12.355 | -1.2% | -4.0 to -0.7% |
| Prelude compile | 13.004 | 13.332 | -2.1% | -2.6 to +0.1% |
| Cold replay to event 143 | 226.06 | 220.81 | +2.4% | +1.1 to +3.6% |

<a id="change-caca1a40cf"></a>

### Ancestor equality and bound-field comparisons

**Multiple commits.** Remembering expensive ancestor comparisons and comparing bound fields directly reduced normalization of a restored Lull AST from 206.083 s to 0.205 s. Resident normalization fell from 18.575 to 15.528 ms. These are distinct operations with very different starting costs.

- [caca1a40cf](https://github.com/yapishu/vere/commit/caca1a40cfabfb831f24a3a87e6ff261e95dc273) — noun: remember expensive equalities between ancestor nouns
- [159dde26aa](https://github.com/yapishu/vere/commit/159dde26aa0c44e78ee79c32887161c18eaa7a82) — nock: compare a bound value directly with a context field

Stack parent before this group is [322ced7dd8](https://github.com/yapishu/vere/commit/322ced7dd8306988ee66ceda3b9dfe5132ba5d78).

**Running ships**

| Live Dojo workload | Develop | Previous review | New review | Less time vs previous review |
|---|---:|---:|---:|---:|
| Resident mold over the full lull.hoon AST | 25.376 ms | 18.575 ms | 15.528 ms | 16.4% |
| Restored mold over a small parsed gate | 194.013 ms | 122.625 ms | 6.010 ms | 95.1% |
| Restored mold over the full lull.hoon AST | 344.798 s | 206.083 s | 0.205 s | 99.9% |

**Standalone Nock evaluation**

| Restored input | Develop | Previous review | New review | Less time vs previous review |
|---|---:|---:|---:|---:|
| mold-lull | 38,240.4 ms | 24,733.4 ms | 125.9 ms | 99.5% |
| mold-map | 1,971.0 ms | 1,346.7 ms | 16.3 ms | 98.8% |

**Whole workloads**

| Workload | Trials per build | Previous review median | New review median | Median paired time reduction |
|---|---:|---:|---:|---:|
| Compile Hoon | 6 | 12.85 s | 12.99 s | 0.9% |
| Compile Prelude | 6 | 12.81 s | 12.80 s | 0.8% |
| Clay events 285–297, worker time | 8 | 523.18 ms | 527.83 ms | 0.6% |
| Cold replay to 143, whole process | 2 | 210.16 s | 207.24 s | 1.4% |

<a id="change-d1e1003f99"></a>

### Completed cell pairs and equality of ancestor subtrees

**Multiple commits.** Tracking completed cell pairs and reusing proven ancestor subtrees reduced the restored Lull parser from 23,948.94 to 681.62 ms against the pre-merge review control. Upstream also changed equality during this period. The next entry gives the like-for-like post-merge result.

- [d1e1003f99](https://github.com/yapishu/vere/commit/d1e1003f99e0d4e101175acf82c2f65e75c34e9d) — noun: track completed comparisons by their two cell handles
- [3b100e8e1f](https://github.com/yapishu/vere/commit/3b100e8e1fc8bb15d9a0388c898c5e42189ffe1b) — noun: reuse proven ancestor subtrees during equality

Stack parent before this group is [159dde26aa](https://github.com/yapishu/vere/commit/159dde26aa0c44e78ee79c32887161c18eaa7a82).

**Earlier review baseline**

| Workload | Previous review | Equality commits | Reduction |
|---|---:|---:|---:|
| Resident parser | 310.51 ms | 312.53 ms | -0.7% |
| Restored parser, lull.hoon | 23,948.94 ms | 681.62 ms | +97.2% |
| Restored parser, small input | 416.54 ms | 79.61 ms | +80.9% |
| Restored mold, lull AST | 227.66 ms | 23.52 ms | +89.7% |
| Standalone lull parser peak RSS | 479.0 MiB | 62.3 MiB | +87.0% |

<a id="change-529457f1a7"></a>

### Merge upstream develop into review/noun-runtime

**Merge and cumulative comparison.** The second parent brings in the newer develop baseline. Against that upstream tree the merged branch took 283.67 versus 309.97 ms for the restored Lull parser and 17.22 versus 22.89 ms for the restored mold. These reductions cover the stack through the merge.

- [529457f1a7](https://github.com/yapishu/vere/commit/529457f1a71d84f8f07c2594f20f734c9169222b) — Merge upstream develop into review/noun-runtime

**Merged review against current develop**

| Workload | Current develop | Merged review | Reduction |
|---|---:|---:|---:|
| Resident parser, before restored calls | 314.10 ms | 284.36 ms | +9.5% |
| Resident mold on the lull AST | 22.76 ms | 16.60 ms | +27.1% |
| Restored mold on the lull AST | 22.89 ms | 17.22 ms | +24.8% |
| Restored parser, small input | 3.88 ms | 3.06 ms | +21.0% |
| Restored parser, lull.hoon | 309.97 ms | 283.67 ms | +8.5% |

**Merged review against current develop**

| Workload | Current develop | Merged review | Reduction |
|---|---:|---:|---:|
| Standalone parser, lull.hoon | 851.56 ms | 662.13 ms | +22.2% |
| Standalone parser, lib/map.hoon | 75.09 ms | 56.35 ms | +24.9% |
| Standalone parser, small input | 32.89 ms | 27.17 ms | +17.4% |
| Compile Hoon | 20.49 s | 14.94 s | +27.1% |
| Compile Prelude | 20.76 s | 13.83 s | +33.4% |
| Cold replay through event 143 | 342.64 s | 211.84 s | +38.2% |

**Merged review against current develop**

| Workload | Current develop | Merged review | Reduction |
|---|---:|---:|---:|
| Standalone lull parser peak RSS | 121.8 MiB | 60.9 MiB | +50.0% |
| Live ship PSS after the full restored parse | 192.6 MiB | 204.7 MiB | -6.3% |
| Compiler peak RSS, Hoon | 113.2 MiB | 91.8 MiB | +18.9% |
| Cold replay peak RSS | 1,145.0 MiB | 1,021.2 MiB | +10.8% |

<a id="change-f0ab6c67e8"></a>

### Reuse registered parent locations within a child road

**Incremental.** Reusing registered jet parents in child roads cut the resident parser from 286.38 to 228.52 ms across both live series. The Hoon compiler gained 3.0%.

- [f0ab6c67e8](https://github.com/yapishu/vere/commit/f0ab6c67e8798df9de5d003559f9e0829ed9c9d7) — jets: reuse registered parent locations within a child road

Stack parent before this change is [529457f1a7](https://github.com/yapishu/vere/commit/529457f1a71d84f8f07c2594f20f734c9169222b).

**Live Dojo, both series**

| Workload | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| resident | 303.01 ms | 286.38 ms | 228.52 ms | +20.2% | +24.6% |
| restored-lull | 302.69 ms | 286.49 ms | 227.40 ms | +20.6% | +24.9% |
| resident-mold | 21.94 ms | 16.62 ms | 15.81 ms | +4.8% | +27.9% |

**Standalone evaluation**

| Workload | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| compile-hoon | 18.55 s | 12.05 s | 11.69 s | +3.0% | +37.0% |
| compile-prelude | 19.12 s | 12.11 s | 11.74 s | +3.1% | +38.6% |

<a id="change-8f4a9e8641"></a>

### Specialize short field lists in native jet wrappers

**Incremental.** Specializing short wrapper field lists cut 100,000 bit-mask operations by 19.0%, parsing Hoon source by 8.4%, and whole Hoon compilation by 2.3% in this series.

- [8f4a9e8641](https://github.com/yapishu/vere/commit/8f4a9e8641fd2b8ab646d7ba8cc62840a1b16a11) — noun: specialize short field lists in native jet wrappers

Stack parent before this change is [f0ab6c67e8](https://github.com/yapishu/vere/commit/f0ab6c67e8798df9de5d003559f9e0829ed9c9d7).

**Running ships**

| Workload | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| 100,000 bit masks | 13.070 ms | 11.053 ms | 8.955 ms | +19.0% | +31.5% |
| 100,000 set membership queries | 28.104 ms | 23.281 ms | 21.041 ms | +9.6% | +25.1% |
| Parse sys/lull.hoon | 304.528 ms | 235.902 ms | 223.246 ms | +5.4% | +26.7% |
| Format 4,096 ship names | 28.236 ms | 27.723 ms | 26.192 ms | +5.5% | +7.2% |
| 100,000 bit slices | 12.236 ms | 10.163 ms | 10.299 ms | -1.3% | +15.8% |

**Compiler and parser**

| Workload | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| Compile Hoon | 18.402 s | 11.587 s | 11.319 s | +2.3% | +38.5% |
| Compile Prelude | 19.381 s | 11.695 s | 11.420 s | +2.4% | +41.1% |

**Compiler and parser**

| Workload | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| Parse sys/hoon.hoon | 3077.184 ms | 1626.426 ms | 1490.049 ms | +8.4% | +51.6% |
| Parse sys/lull.hoon | 781.238 ms | 535.035 ms | 512.148 ms | +4.3% | +34.4% |
| Small parser workload | 8.880 ms | 8.652 ms | 8.817 ms | -1.9% | +0.7% |

<a id="change-3b0f67d360"></a>

### Skip repeated registry misses for a locked battery

**Incremental.** Skipping repeated registry misses on locked batteries cut Hoon compile from 11.97 to 11.22 s. The live dispatch tests and ship-memory table show its effect under other call patterns.

- [3b0f67d360](https://github.com/yapishu/vere/commit/3b0f67d360aee67a6f205a4b7d1631008b0d4fd4) — jets: skip repeated registry misses for a locked battery

Stack parent before this change is [8f4a9e8641](https://github.com/yapishu/vere/commit/8f4a9e8641fd2b8ab646d7ba8cc62840a1b16a11).

**Live Dojo**

| Workload | develop | review | clean | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| resident | 319.19 ms | 221.90 ms | 209.71 ms | +5.5% | +34.3% |
| restored-lull | 316.42 ms | 233.53 ms | 211.29 ms | +9.5% | +33.2% |
| resident-mold | 22.22 ms | 16.69 ms | 15.24 ms | +8.7% | +31.4% |
| tree-dispatch | 345.96 ms | 246.12 ms | 199.98 ms | +18.7% | +42.2% |
| build-fold | 71.69 ms | 56.50 ms | 47.56 ms | +15.8% | +33.7% |
| map-fold | 36.41 ms | 28.64 ms | 23.40 ms | +18.3% | +35.7% |
| sum | 56.74 ms | 44.83 ms | 39.00 ms | +13.0% | +31.3% |

**Standalone compilers and parsers**

| Workload | develop | review | clean | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| compile-hoon | 19.44 s | 11.97 s | 11.22 s | +6.3% | +42.3% |
| compile-prelude | 20.18 s | 11.63 s | 11.36 s | +2.4% | +43.7% |

**Ship memory in MiB, summed across king and worker**

| Stage | Measure | Develop | Review | Candidate | Change vs review |
|---|---|---:|---:|---:|---:|
| prepared | Rss | 192.96 | 205.91 | 206.25 | +0.34 |
| prepared | Pss | 189.01 | 202.13 | 202.47 | +0.34 |
| prepared | Pss_Anon | 90.60 | 94.31 | 94.62 | +0.32 |
| after-work | Rss | 196.77 | 208.37 | 208.72 | +0.35 |
| after-work | Pss | 192.82 | 204.59 | 204.95 | +0.35 |
| after-work | Pss_Anon | 93.29 | 95.91 | 96.26 | +0.35 |

<a id="change-bdfc084e4d"></a>

### Carry key and heap order through map and set validation

**Incremental.** Carrying key and heap order cut validation of a 120,000-key map by 36.4%. Against upstream validator functions, validation of 24 captured resident Clay trees fell from 108.1 to 39.5 µs per batch (63.5%). Decoding, validating and releasing them saved 9.6%.

- [bdfc084e4d](https://github.com/yapishu/vere/commit/bdfc084e4d6154a56e10e05cda39de18bc89d1a8) — jets: carry key and heap order through map and set validation

Stack parent before this change is [3b0f67d360](https://github.com/yapishu/vere/commit/3b0f67d360aee67a6f205a4b7d1631008b0d4fd4).

**Live Dojo medians in milliseconds**

| Workload | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
| --- | ---: | ---: | ---: | ---: | ---: |
| Validate map, 120,000 atom keys | 17.490 | 17.316 | 11.012 | 36.4% | 37.0% |
| Validate set, 120,000 atom keys | 9.356 | 8.424 | 5.665 | 32.8% | 39.5% |
| Extract keys, 120,000 atom keys | 112.992 | 24.580 | 18.169 | 26.1% | 83.9% |
| Extract keys, 20,000 cell keys | 11.085 | 2.644 | 2.123 | 19.7% | 80.8% |
| Extract keys, 256 atom keys | 0.096 | 0.025 | 0.017 | 32.0% | 82.3% |
| Build map from 120,000 pairs and extract keys | 224.028 | 26.412 | 18.523 | 29.9% | 91.7% |

**Captured Clay trees in microseconds per batch of 24, using the upstream validator as control**

| Workload | Control | Candidate | Less time |
| --- | ---: | ---: | ---: |
| Resident trees | 108.1 | 39.5 | 63.5% |
| Decode, validate and release | 602.4 | 544.3 | 9.6% |

**Whole workloads**

| Workload | Review s | Candidate s | Less time | Review peak MiB | Candidate peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| Hoon compile | 11.126 | 11.044 | +0.7% | 91.48 | 91.52 |
| Prelude compile | 11.280 | 11.296 | -0.1% | 88.78 | 88.82 |
| Cold replay through event 143 | 205.89 | 205.89 | +0.0% | 1021.21 | 1020.83 |

<a id="change-79827ef5ed"></a>

### Project map keys while checking tree order

**Incremental.** Extracting 120,000 atom keys fell from 17.737 to 11.387 ms. The retained path-data test on Arvo saved 16.9%.

- [79827ef5ed](https://github.com/yapishu/vere/commit/79827ef5edbb42d855e87f0454730ba20291f7a0) — jets: project map keys while checking tree order

Stack parent before this change is [bdfc084e4d](https://github.com/yapishu/vere/commit/bdfc084e4d6154a56e10e05cda39de18bc89d1a8).

**Live Dojo medians in milliseconds**

| Workload | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
| --- | ---: | ---: | ---: | ---: | ---: |
| Extract 120,000 atom keys | 112.019 | 17.737 | 11.387 | +35.8% | +89.8% |
| Extract 20,000 cell keys | 10.981 | 2.111 | 1.559 | +26.1% | +85.8% |
| Extract 256 atom keys | 0.100 | 0.021 | 0.017 | +19.0% | +83.0% |
| Build a 120,000-entry map and extract keys | 228.136 | 18.443 | 16.193 | +12.2% | +92.9% |
| Extract and traverse all keys | 116.686 | 22.782 | 15.591 | +31.6% | +86.6% |
| Extract and test 50,000 memberships | 145.228 | 43.243 | 38.056 | +12.0% | +73.8% |
| Traverse a retained key set | 3.771 | 4.432 | 4.621 | -4.3% | -22.5% |
| Test 50,000 memberships on a retained set | 37.740 | 31.864 | 33.194 | -4.2% | +12.0% |
| Validate map only | 16.453 | 10.505 | 10.799 | -2.8% | +34.4% |
| Validate set only | 9.215 | 5.419 | 5.834 | -7.7% | +36.7% |

**Repository and Clay path projections in microseconds**

| Input | Previous projection | Candidate | Less time |
| --- | ---: | ---: | ---: |
| Arvo | 69.25 | 57.56 | 16.9% |
| Vere | 146.10 | 119.36 | 18.3% |
| Clay | 175.60 | 143.92 | 18.0% |

**Whole workloads**

| Workload | Previous review s | Candidate s | Review peak RSS MiB | Candidate peak RSS MiB |
| --- | ---: | ---: | ---: | ---: |
| Hoon compile | 11.457 | 11.137 | 91.49 | 91.75 |
| Prelude compile | 11.653 | 11.321 | 88.80 | 89.05 |
| Cold replay, pair 1 | 233.23 | 229.76 | 1020.80 | 1021.07 |
| Cold replay, pair 2 | 186.41 | 189.77 | 1020.80 | 1021.07 |

<a id="change-caaf13c9fc"></a>

### Carry type pairs through structural nest checks

**Incremental.** Checking a Hoon union against 117 arms took 40.8% less time. Complete Hoon compile saved 3.1%. Ship PSS after type queries rose from 171.66 to 173.49 MiB.

- [caaf13c9fc](https://github.com/yapishu/vere/commit/caaf13c9fc063a5826603f4f5ac6892c619878dc) — jets: carry type pairs through structural nest checks

Stack parent before this change is [79827ef5ed](https://github.com/yapishu/vere/commit/79827ef5edbb42d855e87f0454730ba20291f7a0).

**Structural type checks in +nest**

| Live Dojo workload | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| Hoon union against each of its 117 arms | 20.62 ms | 17.32 ms | 10.26 ms | +40.8% | +50.3% |
| Original Hoon type against the 117 arms | 20.60 ms | 17.14 ms | 10.11 ms | +41.0% | +50.9% |
| Each arm against the whole Hoon union | 10.06 ms | 8.05 ms | 7.67 ms | +4.8% | +23.8% |
| 234 queries against a 117-way tagged union | 26.24 ms | 22.94 ms | 6.21 ms | +72.9% | +76.3% |
| 234 queries against an 8-way tagged union | 2.56 ms | 2.25 ms | 0.65 ms | +71.2% | +74.6% |

**Structural type checks in +nest**

| Complete compiler evaluation | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| Hoon | 18.70 s | 11.39 s | 11.04 s | +3.1% | +40.9% |
| Prelude | 19.34 s | 11.61 s | 11.29 s | +2.7% | +41.6% |

**Structural type checks in +nest**

| Memory | Develop | Previous review | Candidate |
|---|---:|---:|---:|
| Live ship PSS after Hoon type queries | 168.02 MiB | 171.66 MiB | 173.49 MiB |
| Hoon compile peak RSS | 113.12 MiB | 91.49 MiB | 91.61 MiB |
| Prelude compile peak RSS | 110.74 MiB | 88.80 MiB | 88.92 MiB |

**Structural type checks in +nest**

| Same-core cold replay | Previous review | Candidate |
|---|---:|---:|
| Wall time | 165.55 s | 165.31 s |
| User + system CPU time | 160.10 s | 159.72 s |
| Peak RSS | 1020.92 MiB | 1015.57 MiB |

<a id="change-e90b8c5efb"></a>

### Filter hashcons probes with spare slot bits

**Incremental.** Hash table fingerprints reduced checkpoint table rebuild time by 20.2% and 16.4% in the two restore cases. Full cold replay took 179.290 versus 182.605 s, a 1.8% slowdown.

- [e90b8c5efb](https://github.com/yapishu/vere/commit/e90b8c5efb54253daa05db6be8a2f2cdf5731183) — noun: filter hashcons probes with spare slot bits

Stack parent before this change is [caaf13c9fc](https://github.com/yapishu/vere/commit/caaf13c9fc063a5826603f4f5ac6892c619878dc).

**Checkpoint restore and first event**

| Metric | Previous review | Candidate | Reduction |
|---|---|---|---|
| Table rebuild | 1,533.500 ms | 1,224.000 ms | +20.2% |
| Full command elapsed | 1.765 s | 1.455 s | +17.6% |
| Full command CPU | 1.755 s | 1.450 s | +17.4% |
| Peak RSS | 238.779 MiB | 238.691 MiB | +0.0% |
| Box comparisons | 7,185,590 | 3,704,779 | +48.4% |

**Checkpoint restore and first event**

| Metric | Previous review | Candidate | Reduction |
|---|---|---|---|
| Table rebuild | 777.500 ms | 650.000 ms | +16.4% |
| Full command elapsed | 0.815 s | 0.680 s | +16.6% |
| Full command CPU | 0.810 s | 0.680 s | +16.0% |
| Peak RSS | 181.102 MiB | 181.098 MiB | +0.0% |
| Box comparisons | 2,198,320 | 143,903 | +93.5% |

**Compilers and cold replay**

| Metric | Previous review | Candidate | Reduction |
|---|---|---|---|
| Full cold replay elapsed | 179.290 s | 182.605 s | -1.8% |
| CPU | 179.025 s | 182.420 s | -1.9% |
| Peak RSS | 1,015.625 MiB | 1,015.449 MiB | +0.0% |

<a id="change-6194f5f2c2"></a>

### Retain hashcons fingerprints on wide looms

**Incremental.** Keeping fingerprints on wide looms improved restores across multiple loom reservations. Elapsed time and memory depend on reserved size and actual high offsets. The compiler and full replay controls include regressions.

- [6194f5f2c2](https://github.com/yapishu/vere/commit/6194f5f2c2f57d57604ce8887f7c4eff8f58e345) — noun: retain hashcons fingerprints on wide looms

Stack parent before this change is [e90b8c5efb](https://github.com/yapishu/vere/commit/e90b8c5efb54253daa05db6be8a2f2cdf5731183).

**Checkpoint and first event**

| Loom | Checkpoint | Review rebuild ms | Candidate rebuild ms | Reduction | Review whole s | Candidate whole s | Reduction |
|---|---|---|---|---|---|---|---|
| 32-bit / 2 GiB | 232 | 1,738.5 | 1,647 | +5.3% | 1.985 | 1.905 | +4.0% |
| 32-bit / 2 GiB | 240 | 945.5 | 878.5 | +7.1% | 0.99 | 0.92 | +7.1% |
| 64-bit / 2 GiB | 232 | 1,678 | 1,765.5 | -5.2% | 2.355 | 2.46 | -4.5% |
| 64-bit / 2 GiB | 240 | 667.5 | 636 | +4.7% | 0.7 | 0.67 | +4.3% |
| 64-bit / 64 GiB | 232 | 1,941.5 | 1,633 | +15.9% | 2.65 | 2.3 | +13.2% |
| 64-bit / 64 GiB | 240 | 704 | 676 | +4.0% | 0.74 | 0.715 | +3.4% |
| 64-bit / 128 GiB | 232 | 1,870 | 1,552.5 | +17.0% | 2.57 | 2.225 | +13.4% |
| 64-bit / 128 GiB | 240 | 717 | 599 | +16.5% | 0.755 | 0.635 | +15.9% |

**Checkpoint and first event**

| Loom | Checkpoint | Review comparisons | Candidate comparisons | Review RSS MiB | Candidate RSS MiB |
|---|---|---|---|---|---|
| 32-bit / 2 GiB | 232 | 3,704,779 | 3,597,922 | 241.453 | 241.314 |
| 32-bit / 2 GiB | 240 | 143,903 | 76,252 | 183.047 | 182.992 |
| 64-bit / 2 GiB | 232 | 3,559,176 | 3,480,631 | 531.906 | 531.922 |
| 64-bit / 2 GiB | 240 | 75,715 | 41,739 | 318.461 | 318.457 |
| 64-bit / 64 GiB | 232 | 8,576,098 | 3,559,176 | 532.391 | 532.404 |
| 64-bit / 64 GiB | 240 | 2,192,589 | 75,715 | 318.93 | 318.926 |
| 64-bit / 128 GiB | 232 | 8,576,098 | 3,559,176 | 532.891 | 532.904 |
| 64-bit / 128 GiB | 240 | 2,192,589 | 75,715 | 319.555 | 319.551 |

**Compiler times in seconds, with cold replay time and memory labeled by row**

| Workload | Develop | Previous review | Candidate | Reduction vs review |
|---|---|---|---|---|
| hoon | 19.851 | 11.064 | 11.296 | -2.1% |
| prelude | 19.827 | 12.288 | 12.268 | +0.2% |
| Cold elapsed s | 317.91 | 174.66 | 176.68 | -1.2% |
| Cold CPU s | 317.85 | 174.64 | 176.63 | -1.1% |
| Peak RSS MiB | 1,145.211 | 1,015.477 | 1,015.453 | +0.0% |

<a id="change-aa4bb8c2c5"></a>

### Carry treap ranks and share branches through point inserts

**Incremental.** Point insertion into a fresh Arvo map took 19.8% less time on the default loom. The retained map versions used 313.0 versus 298.2 KiB. Empty set insertion took longer in the replay call breakdown.

- [aa4bb8c2c5](https://github.com/yapishu/vere/commit/aa4bb8c2c52bb133432d36c6904f089bd7253501) — jets: carry treap ranks and share branches through point inserts

Stack parent before this change is [6194f5f2c2](https://github.com/yapishu/vere/commit/6194f5f2c2f57d57604ce8887f7c4eff8f58e345).

**Point insertions on real manifests**

| Loom bits | Fixture | Tree | Put sequence | Previous ms | Candidate ms | Less time |
|---|---|---|---|---|---|---|
| 32 | arvo | map | fresh | 0.581 | 0.466 | 19.8% |
| 32 | arvo | map | update | 0.488 | 0.372 | 23.8% |
| 32 | arvo | set | fresh | 0.552 | 0.455 | 17.6% |
| 32 | arvo | set | update | 0.460 | 0.256 | 44.4% |
| 32 | vere | map | fresh | 1.319 | 1.083 | 17.9% |
| 32 | vere | map | update | 1.021 | 0.281 | 72.5% |
| 32 | vere | set | fresh | 1.263 | 1.067 | 15.5% |
| 32 | vere | set | update | 1.050 | 0.279 | 73.4% |
| 64 | arvo | map | fresh | 0.572 | 0.448 | 21.6% |
| 64 | arvo | map | update | 0.484 | 0.364 | 24.9% |
| 64 | arvo | set | fresh | 0.543 | 0.424 | 21.9% |
| 64 | arvo | set | update | 0.456 | 0.246 | 45.9% |
| 64 | vere | map | fresh | 1.327 | 1.062 | 20.0% |
| 64 | vere | map | update | 1.059 | 0.291 | 72.6% |
| 64 | vere | set | fresh | 1.341 | 1.088 | 18.9% |
| 64 | vere | set | update | 1.070 | 0.277 | 74.1% |

**Retained versions**

| Loom bits | Fixture | Tree | Previous KiB | Candidate KiB | Less live memory |
|---|---|---|---|---|---|
| 32 | arvo | map | 313.0 | 298.2 | 4.7% |
| 32 | arvo | set | 215.7 | 167.8 | 22.2% |
| 32 | vere | map | 603.5 | 364.0 | 39.7% |
| 32 | vere | set | 494.5 | 244.8 | 50.5% |
| 64 | arvo | map | 523.1 | 493.6 | 5.6% |
| 64 | arvo | set | 398.8 | 303.1 | 24.0% |
| 64 | vere | map | 1,046.4 | 567.3 | 45.8% |
| 64 | vere | set | 914.2 | 414.6 | 54.6% |

**Calls inside Vere**

| Workload | Jet | Input tree | Calls sampled per run | Previous ns/call | Candidate ns/call | Less sampled time |
|---|---|---|---|---|---|---|
| Cold replay | in | empty | 42913 | 37.3 | 50.9 | -35.8% |
| Cold replay | in | nonempty | 60931 | 384.3 | 210.4 | 45.2% |
| Cold replay | in | all | 103844 | 240.9 | 144.5 | 40.0% |
| Cold replay | by | empty | 2943 | 126.1 | 169.3 | -33.7% |
| Cold replay | by | nonempty | 97 | 642.5 | 329.8 | 49.1% |
| Cold replay | by | all | 3040 | 142.6 | 174.4 | -21.8% |
| Hoon | in | empty | 3425 | 38.7 | 50.9 | -28.1% |
| Hoon | in | nonempty | 1962 | 442.0 | 167.9 | 61.4% |
| Hoon | in | all | 5387 | 186.9 | 93.5 | 48.8% |
| Hoon | by | empty | 208 | 129.7 | 160.1 | -23.5% |
| Hoon | by | nonempty | 6 | 666.3 | 260.2 | 62.2% |
| Hoon | by | all | 214 | 141.6 | 163.0 | -15.1% |
| Prelude | in | empty | 3773 | 40.0 | 45.6 | -14.2% |
| Prelude | in | nonempty | 2019 | 458.6 | 180.7 | 60.0% |
| Prelude | in | all | 5792 | 185.8 | 93.6 | 49.6% |
| Prelude | by | empty | 209 | 101.6 | 151.2 | -48.8% |
| Prelude | by | nonempty | 10 | 530.9 | 218.0 | 60.7% |
| Prelude | by | all | 219 | 120.5 | 155.2 | -28.8% |

<a id="change-76e0b84755"></a>

### Carry search hashes and borrow native map values

**Incremental.** The set-hit workload took 13.9% less time. Map lookups in the fresh Arvo fixture saved 23.8%. The Hoon compiler took 0.7% longer.

- [76e0b84755](https://github.com/yapishu/vere/commit/76e0b84755e36040b47e26c5fd15f7144dce0d91) — jets: carry search hashes and borrow native map values

Stack parent before this change is [aa4bb8c2c5](https://github.com/yapishu/vere/commit/aa4bb8c2c52bb133432d36c6904f089bd7253501).

**Live Dojo**

| 50,000 queries | Develop ms | Review ms | Candidate ms | Less vs review | Less vs develop | Paired wins |
| --- | --- | --- | --- | --- | --- | --- |
| set-hits | 39.34 | 35.80 | 30.82 | 13.9% | 21.7% | 7/9 |
| set-misses | 44.12 | 38.70 | 34.37 | 11.2% | 22.1% | 7/9 |
| map-hits | 51.77 | 48.81 | 43.07 | 11.8% | 16.8% | 8/9 |
| map-misses | 58.49 | 54.68 | 45.34 | 17.1% | 22.5% | 9/9 |
| cell-key-map | 57.42 | 58.54 | 47.36 | 19.1% | 17.5% | 9/9 |
| one-entry-misses | 11.32 | 7.43 | 6.76 | 9.1% | 40.3% | 9/9 |

**Repository path lookups**

| Loom and keys | Paths | Operation | Review ns/query | Candidate ns/query | Less time |
| --- | --- | --- | --- | --- | --- |
| 32 fresh | arvo | Map get | 262.1 | 199.7 | 23.8% |
| 32 fresh | arvo | Map membership | 248.5 | 179.2 | 27.9% |
| 32 fresh | arvo | Set membership | 245.3 | 170.9 | 30.3% |
| 32 fresh | arvo | Consuming map get | 267.7 | 191.2 | 28.6% |
| 32 fresh | vere | Map get | 426.8 | 371.7 | 12.9% |
| 32 fresh | vere | Map membership | 405.7 | 351.8 | 13.3% |
| 32 fresh | vere | Set membership | 396.6 | 344.3 | 13.2% |
| 32 fresh | vere | Consuming map get | 431.8 | 361.8 | 16.2% |
| 32 warm | arvo | Map get | 132.4 | 60.4 | 54.4% |
| 32 warm | arvo | Map membership | 126.4 | 50.2 | 60.3% |
| 32 warm | arvo | Set membership | 117.5 | 44.6 | 62.1% |
| 32 warm | arvo | Consuming map get | 138.6 | 56.4 | 59.3% |
| 32 warm | vere | Map get | 151.6 | 96.3 | 36.5% |
| 32 warm | vere | Map membership | 142.3 | 69.7 | 51.0% |
| 32 warm | vere | Set membership | 129.8 | 62.8 | 51.6% |
| 32 warm | vere | Consuming map get | 158.9 | 82.8 | 47.9% |
| 64 warm | arvo | Map get | 130.9 | 55.8 | 57.3% |
| 64 warm | arvo | Map membership | 131.8 | 43.9 | 66.7% |
| 64 warm | arvo | Set membership | 126.5 | 46.4 | 63.4% |
| 64 warm | arvo | Consuming map get | 136.6 | 52.2 | 61.8% |
| 64 warm | vere | Map get | 154.8 | 94.3 | 39.1% |
| 64 warm | vere | Map membership | 144.4 | 73.2 | 49.3% |
| 64 warm | vere | Set membership | 138.6 | 74.1 | 46.6% |
| 64 warm | vere | Consuming map get | 161.0 | 83.4 | 48.2% |

**Compiler and replay**

| Compile | Develop s | Review s | Candidate s | Less vs review | Less vs develop | Peak MiB, develop/review/candidate |
| --- | --- | --- | --- | --- | --- | --- |
| hoon | 19.22 | 10.94 | 11.01 | -0.7% | 42.7% | 113.1 / 91.6 / 91.7 |
| prelude | 19.63 | 11.59 | 11.46 | 1.1% | 41.6% | 110.8 / 88.8 / 88.8 |

<a id="change-42715575b4"></a>

### Refurbish faces along structural type paths

**Incremental.** Refurbishing faces on 1,024 distinct paired record types fell from 8.367 to 0.393 ms. Inclusive time for the measured calls inside cold replay fell 3.3%.

- [42715575b4](https://github.com/yapishu/vere/commit/42715575b403900f79b870cf4043b9bbe398ab2f) — jets: refurbish faces along structural type paths

Stack parent before this change is [76e0b84755](https://github.com/yapishu/vere/commit/76e0b84755e36040b47e26c5fd15f7144dce0d91).

**Ordinary Dojo and complete compiler jobs**

| Workload | Develop | Previous review | Candidate | Less time vs review |
|---|---:|---:|---:|---:|
| 1,024 distinct paired record types | 11.261 ms | 8.367 ms | 0.393 ms | +95.3% |
| 1,024 overlapping field-name stacks | 6.533 ms | 4.885 ms | 0.360 ms | +92.6% |
| Parse the complete Lull source | 311.038 ms | 221.557 ms | 210.390 ms | +5.0% |
| Compile Hoon | 20.995 s | 11.611 s | 11.517 s | +0.8% |
| Compile Prelude | 21.504 s | 11.732 s | 11.973 s | -2.1% |

**Actual calls inside compilation and replay**

| Enclosing job | All calls | Review time inside redo | Candidate time inside redo | Less time |
|---|---:|---:|---:|---:|
| Cold | 573,200 | 30.829 s | 29.824 s | +3.3% |
| Hoon | 44,686 | 3.972 s | 3.894 s | +2.0% |
| Prelude | 48,010 | 4.462 s | 4.352 s | +2.5% |

<a id="change-1a78049be3"></a>

### Kelvin 135 wing resolution and native arm search

**Multiple commits.** Together the Kelvin 135 field resolver and deferred arm-axis construction cut self-hosted Hoon compilation from 8.44 to 6.50 s and cold replay from 188.90 to 163.11 s. Searching for 512 absent names fell from 274 to 176 µs.

- [1a78049be3](https://github.com/yapishu/vere/commit/1a78049be3f12e8bab981b8271a842e965ba79f2) — jets: resolve structural wings in Kelvin 135
- [4247fa8a74](https://github.com/yapishu/vere/commit/4247fa8a7409b75323daf1fbe24cf56622510e35) — jets: build an arm axis only when the search finds its name

Stack parent before this group is [42715575b4](https://github.com/yapishu/vere/commit/42715575b403900f79b870cf4043b9bbe398ab2f).

**Ship workloads**

| Workload | Upstream develop | Previous review | Review | Less time vs previous review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| Compile the ship’s Hoon source | 11.08 s | 8.44 s | 6.50 s | 22.9% | 41.3% |
| Compile the ship’s Lull source | 8.74 s | 6.98 s | 5.28 s | 24.4% | 39.6% |
| Compile the CSV library with a fresh subject | 52.33 ms | 40.89 ms | 28.71 ms | 29.8% | 45.1% |
| Search eight chapters for 512 absent names | 263.5 µs | 274.0 µs | 176.0 µs | 35.8% | 33.2% |
| Resolve 13 compiler field names | 83.0 µs | 67.5 µs | 22.0 µs | 67.4% | 73.5% |
| Cold bootstrap and replay through event 143 | 325.58 s | 188.90 s | 163.11 s | 13.7% | 49.9% |

<a id="change-25b8c4aae9"></a>

### Refurbish recursive types through completed hold expansions

**Incremental.** Reusing completed hold expansions cut compiler evaluation of a running ship’s Hoon source from 6.390 to 5.687 s. The Kelvin 137 fixture supplies a separate comparison.

- [25b8c4aae9](https://github.com/yapishu/vere/commit/25b8c4aae992cff21ef82c85c99d50701bb9ea0c) — jets: refurbish recursive types through completed hold expansions

Stack parent before this change is [4247fa8a74](https://github.com/yapishu/vere/commit/4247fa8a7409b75323daf1fbe24cf56622510e35).

**Recursive type refurbishment in Vere**

| Workload | Develop | Previous review | Candidate | Less time vs previous | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| Compile the running ship’s Hoon source | 11.106 s | 6.390 s | 5.687 s | 11.0% | 48.8% |
| Compile the running ship’s Lull source | 8.856 s | 5.364 s | 5.072 s | 5.5% | 42.7% |
| Name fields of 1,024 two-variant types | 6.278 ms | 4.502 ms | 0.571 ms | 87.3% | 90.9% |
| Expand and name 1,024 deferred types | 11.559 ms | 7.954 ms | 1.385 ms | 82.6% | 88.0% |
| Name 1,024 ordinary records | 11.256 ms | 0.386 ms | 0.390 ms | -1.0% | 96.5% |
| Join 1,024 overlapping name stacks | 6.523 ms | 0.363 ms | 0.363 ms | 0.0% | 94.4% |
| Cold bootstrap and replay through event 143 | 316.77 s | 149.20 s | 147.63 s | 1.1% | 53.4% |

**Shipped Kelvin 137 compiler inputs**

| Compiler | Previous review | Candidate | Less time |
|---|---:|---:|---:|
| Hoon | 10.721 s | 10.083 s | 5.9% |
| Prelude | 10.848 s | 10.017 s | 7.7% |

<a id="change-c553aef0c2"></a>

### Edit the type at a resolved wing for single-arm calls

**Incremental.** Editing at a resolved wing cut the live Hoon compile from 5.862 to 5.347 s, an 8.8% reduction.

- [c553aef0c2](https://github.com/yapishu/vere/commit/c553aef0c27b733910595776a84d29ecace9f1bc) — jets: edit the type at a resolved wing for single-arm calls

Stack parent before this change is [25b8c4aae9](https://github.com/yapishu/vere/commit/25b8c4aae992cff21ef82c85c99d50701bb9ea0c).

**Editing an arm's sample type in Vere**

| Workload | Develop | Previous review | Candidate | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| Compile Hoon in Dojo | 10.843 s | 5.862 s | 5.347 s | 8.8% | 50.7% |
| Compile Lull in Dojo | 8.814 s | 5.198 s | 4.499 s | 13.4% | 49.0% |
| Edit 1,024 gate samples | 5.1035 ms | 3.1970 ms | 0.3330 ms | 89.6% | 93.5% |
| Resolve 1,024 anonymous limbs | 0.6115 ms | 0.5365 ms | 0.2125 ms | 60.4% | 65.2% |
| Cold boot and replay through event 143 | 316.19 s | 144.45 s | 136.71 s | 5.4% | 56.8% |

<a id="change-a4fe1e6b6b"></a>

### Project type axes through forks and return natural wing matches

**Incremental.** Projecting 127 axes of the add gate type fell from 118.5 to 31.5 µs. The whole Hoon compiler fixture improved by 2.8%.

- [a4fe1e6b6b](https://github.com/yapishu/vere/commit/a4fe1e6b6bfaf8a0f7e7dfc569594bff1ecc2784) — jets: project type axes through forks and return natural wing matches

Stack parent before this change is [c553aef0c2](https://github.com/yapishu/vere/commit/c553aef0c27b733910595776a84d29ecace9f1bc).

**Compiler type projections and wing lookup**

| Workload | Develop | Previous review | Candidate | Less time vs review |
|---|---:|---:|---:|---:|
| 127 axes of the add gate type | 151.5 µs | 118.5 µs | 31.5 µs | 73.4% |
| 256 record projections | 148.0 µs | 109.0 µs | 42.0 µs | 61.5% |
| 256 four-way union projections | 676.0 µs | 519.0 µs | 163.5 µs | 68.5% |
| 256 named record fields | 439.0 µs | 86.5 µs | 57.0 µs | 34.1% |
| Live self-hosted Hoon | 10.898 s | 4.990 s | 4.844 s | 2.9% |
| Live Lull compile | 8.578 s | 4.372 s | 4.358 s | 0.3% |
| Cold replay through event 143 | 317.12 s | 140.59 s | 138.45 s | 1.5% |

**Compiler fixtures**

| Fixture | Previous review | Candidate | Change from review | Peak RSS, previous / candidate |
|---|---:|---:|---:|---:|
| Hoon | 9.491 s | 9.224 s | 2.8% less time | 91.57 / 92.11 MiB |
| Prelude | 9.645 s | 9.445 s | 2.1% less time | 88.72 / 89.27 MiB |

<a id="change-45a6ba3fa2"></a>

### Deduplicate checkpoint cells by their canonical children

**Incremental.** Deduplicating cells by canonical children cut event-232 melt from 3.50 to 2.82 s. The report also measures meld and peak process RSS.

- [45a6ba3fa2](https://github.com/yapishu/vere/commit/45a6ba3fa2ab3ba70fb8a19e0cebb8c57244acf9) — vere: deduplicate checkpoint cells by their canonical children

Stack parent before this change is [a4fe1e6b6b](https://github.com/yapishu/vere/commit/a4fe1e6b6bfaf8a0f7e7dfc569594bff1ecc2784).

**Release measurements**

| Event | Command | Develop | Prior review | Signed | Time saved vs review | Time saved vs develop | RSS develop / review / signed |
|---:|---|---:|---:|---:|---:|---:|---:|
| 232 | melt | 3.73 s | 3.50 s | 2.82 s | 19.4% | 24.4% | 607.93 / 606.50 / 606.45 |
| 232 | meld | 5.17 s | 4.80 s | 4.14 s | 13.8% | 19.9% | 821.34 / 818.63 / 818.54 |
| 249 | melt | 3.10 s | 2.98 s | 2.32 s | 22.1% | 25.2% | 606.66 / 606.71 / 606.75 |
| 249 | meld | 4.48 s | 4.26 s | 3.54 s | 16.9% | 21.0% | 766.06 / 766.10 / 765.96 |

<a id="change-c480f3d8d8"></a>

### Full-width atom export and dense jam position indexing

**Multiple commits, including a correctness fix.** The first commit preserves full loom words when exporting indirect atoms. The second indexes dense jam positions by cell ID. Event-232 cram used about 2.20 GiB versus 4.30 GiB before. The individual effect of the full-word fix is correctness on the wider loom.

- [c480f3d8d8](https://github.com/yapishu/vere/commit/c480f3d8d8a4e78de5c7fe762e4e724dd267c46d) — noun: copy full loom words when exporting indirect atoms
- [33bfbb2f82](https://github.com/yapishu/vere/commit/33bfbb2f8219285d593c82ecd9ec4b14312bda6a) — ur: index jam positions by cell ID for dense traversals

Stack parent before this group is [45a6ba3fa2](https://github.com/yapishu/vere/commit/45a6ba3fa2ab3ba70fb8a19e0cebb8c57244acf9).

**Whole-command timings**

| Fixture | Build | Runs | Wall | User CPU | Peak RSS |
|---|---|---:|---:|---:|---:|
| 232 | develop | 3 | 9.47 s | 6.80 s | 4.300 GiB |
| 232 | review | 3 | 9.14 s | 6.55 s | 4.299 GiB |
| 232 | signed | 3 | 6.50 s | 4.90 s | 2.201 GiB |
| 249 | develop | 3 | 8.81 s | 6.32 s | 4.300 GiB |
| 249 | review | 3 | 8.68 s | 6.13 s | 4.300 GiB |
| 249 | signed | 3 | 6.11 s | 4.56 s | 2.202 GiB |
| wide | fixed64 | 4 | 9.76 s | 7.05 s | 4.203 GiB |
| wide | signed64 | 4 | 7.09 s | 5.43 s | 2.119 GiB |

**Encoder and sparse inputs**

| Input | Invocation | Review | Candidate | Less time |
|---|---|---:|---:|---:|
| 232 rock | One-shot | 4290.9 ms | 750.9 ms | 82.5% |
| 232 rock | First on handle | 4126.1 ms | 681.6 ms | 83.5% |
| 232 rock | Second on handle | 2015.1 ms | 662.3 ms | 67.1% |
| Hoon result | One-shot | 27.8 ms | 8.7 ms | 68.7% |
| Hoon result | First on handle | 29.1 ms | 8.4 ms | 71.2% |
| Hoon result | Second on handle | 17.8 ms | 7.9 ms | 55.7% |

<a id="change-e958e6a74c"></a>

### Arena interning and ownership of duplicate atom buffers

**Multiple commits, including an ownership fix.** Canonical child-handle interning reduced event-232 checkpoint export wall time by 31.7% and peak RSS by 26.0% across this series. The second commit releases allocations when the arena already contains the same atom.

- [e958e6a74c](https://github.com/yapishu/vere/commit/e958e6a74c059728d3428a9bcba3ea570534adf0) — ur: intern cells by their canonical child handles
- [b9f0ab3163](https://github.com/yapishu/vere/commit/b9f0ab3163c5210e732dca6f9d2ecfc7b6e10a26) — ur: release duplicate atom buffers during interning

Stack parent before this group is [33bfbb2f82](https://github.com/yapishu/vere/commit/33bfbb2f8219285d593c82ecd9ec4b14312bda6a).

**Complete rock export**

| Fixture | Build | Runs | Wall | User CPU | Peak RSS |
|---|---|---:|---:|---:|---:|
| Event 232 | develop | 3 | 9.25 s | 6.75 s | 4.300 GiB |
| Event 232 | review | 3 | 6.44 s | 4.85 s | 2.201 GiB |
| Event 232 | release | 3 | 4.40 s | 3.30 s | 1.628 GiB |
| Event 249 | develop | 3 | 8.46 s | 6.03 s | 4.300 GiB |
| Event 249 | review | 3 | 5.95 s | 4.46 s | 2.201 GiB |
| Event 249 | release | 3 | 3.96 s | 2.91 s | 1.629 GiB |
| Event 232, wide | review64 | 4 | 6.83 s | 5.21 s | 2.119 GiB |
| Event 232, wide | release64 | 4 | 4.90 s | 3.69 s | 1.531 GiB |

**Complete rock export**

| Fixture | Less wall time vs previous review | Less peak RSS vs previous review |
|---|---:|---:|
| 232 | 31.7% | 26.0% |
| 249 | 33.4% | 26.0% |
| wide | 28.2% | 27.8% |

**Cell construction and lookup**

| Table | Build from empty | Repeat lookups |
|---|---:|---:|
| Published bucket table | 3.063 s | 1.842 s |
| Linear probing by mug | 1.893 s | 1.391 s |
| Mug plus fingerprint | 1.354 s | 1.041 s |
| Ordered handles | 1.305 s | 0.458 s |
| Ordered handles plus fingerprint, rotation mixer | 1.031 s | 0.227 s |
| Ordered handles plus fingerprint, production mixer | 1.021 s | 0.226 s |

**Independent off-loom decoder**

| Input | Previous review | Candidate | Less time |
|---|---:|---:|---:|
| rock | 9876.6 ms | 6501.1 ms | 34.2% |

<a id="change-64f3b3be29"></a>

### Backreference filtering and decoding from the event log buffer

**Multiple commits, distinct paths.** Filtering backreference targets cut off-loom event-232 rock decode from 5.7820 to 1.8200 s and peak RSS from 4,339.1 to 853.0 MiB. The direct log-buffer change also affects disk sifting. Its end-to-end result measures the integrated build.

- [64f3b3be29](https://github.com/yapishu/vere/commit/64f3b3be29fa1f6f1cfa2597900d445eb6157595) — cue: filter dictionary entries by backreference targets
- [a70aee1c00](https://github.com/yapishu/vere/commit/a70aee1c0041eee7731aaea2374963dfa2aa7b5f) — disk: cue event records directly from the log buffer

Stack parent before this group is [b9f0ab3163](https://github.com/yapishu/vere/commit/b9f0ab3163c5210e732dca6f9d2ecfc7b6e10a26).

**Backreference filtering and borrowed event records**

| Workload | Develop seconds | Previous review seconds | Release seconds | Less time vs review | Previous review peak MiB | Release peak MiB |
|---|---:|---:|---:|---:|---:|---:|
| Off-loom ur_cue, event-232 rock | 7.7608 | 5.7820 | 1.8200 | 68.5% | 4339.1 | 853.0 |
| Off-loom ur_cue, 143 events | 2.9477 | 2.4327 | 0.8003 | 67.1% | 1783.4 | 564.4 |
| u3_disk_sift, 143 LMDB records | — | 0.3086 | 0.2544 | 17.6% | 724.6 | 534.8 |
| Reusable u3s_cue_xeno_with, 143 events | — | 0.2761 | 0.2707 | 2.0% | 493.5 | 493.3 |
| One-shot u3s_cue_xeno, 143 events | — | 0.2812 | 0.2627 | 6.6% | 493.5 | 471.8 |
| u3s_cue_atom, 143 events | — | 0.2488 | 0.2482 | 0.2% | 685.1 | 684.9 |
| 1M two-byte messages, reusable pier decoder | — | 0.0544 | 0.0544 | -0.1% | — | — |
| 1M two-byte messages, reusable ur decoder | — | 0.0609 | 0.0533 | 12.3% | — | — |
| Complete event-232 rock import | 4.9900 | 2.3100 | 2.2900 | 0.9% | 773.4 | 684.9 |
| Complete checkpoint replay, events 233–249 | 1.5300 | 1.3100 | 1.3000 | 0.8% | 239.0 | 238.9 |

**Synthetic input shapes**

| Mode | Shape | Previous review ms | Release ms | Previous review peak MiB | Release peak MiB |
|---|---|---:|---:|---:|---:|
| xeno | unique | 7.71 | 7.79 | 20.9 | 20.9 |
| xeno | hot | 13.51 | 13.42 | 20.9 | 20.9 |
| xeno | spread | 20.26 | 20.09 | 20.9 | 20.9 |
| xeno | blob | 1.76 | 1.68 | 20.9 | 20.9 |
| once | unique | 7.76 | 7.86 | 20.9 | 20.9 |
| once | hot | 13.55 | 12.58 | 20.9 | 20.9 |
| once | spread | 20.37 | 23.10 | 20.9 | 20.9 |
| once | blob | 1.79 | 1.74 | 20.9 | 20.9 |

<a id="change-d15af74f1b"></a>

### Jam probe fingerprints and direct event-record output

**Multiple commits.** Jam probe fingerprints and packing into the destination reduced event-record encoding from 796.4 to 542.9 ms across 143 records. Persisting the events includes additional work and saved 7.4%.

- [d15af74f1b](https://github.com/yapishu/vere/commit/d15af74f1b8c75c402a0fe8b20ec6736bad76aa0) — noun: filter jam class probes with spare hash table bits
- [832e82e86c](https://github.com/yapishu/vere/commit/832e82e86cd3b22b547597037404a03b729e6f54) — noun: pack canonical jam directly into its destination

Stack parent before this group is [a70aee1c00](https://github.com/yapishu/vere/commit/a70aee1c0041eee7731aaea2374963dfa2aa7b5f).

**Jam class lookup and direct event serialization**

| Workload | Develop | Previous review | Release | Less vs review | Less vs develop |
|---|---:|---:|---:|---:|---:|
| Event record encoding, ms | 2581.5 | 796.4 | 542.9 | 31.8% | 79.0% |
| Other 142 records excluding the largest, ms | 81.33 | 47.65 | 38.24 | 19.7% | 53.0% |
| Hoon jam, ms | 2495.5 | 730.6 | 536.1 | 26.6% | 78.5% |
| IPC jam, ms | 2339.5 | 754.1 | 568.9 | 24.6% | 75.7% |
| 200,000 two-atom event records, ms | 31.89 | 17.16 | 10.75 | 37.3% | 66.3% |
| Two LMDB write batches, encoding and commit, s | 4.559 | 2.734 | 2.531 | 7.4% | 44.5% |
| LMDB transactions alone, s | 1.981 | 1.925 | 1.988 | -3.3% | -0.3% |
| Peak event encoder RSS, MiB | 1193.9 | 965.3 | 775.9 | 19.6% | 35.0% |
| Peak Hoon encoder RSS, MiB | 1030.4 | 801.8 | 802.2 | -0.0% | 22.1% |
| Peak IPC encoder RSS, MiB | 1045.6 | 775.5 | 775.9 | -0.0% | 25.8% |
| Peak full persist harness RSS, MiB | 1489.4 | 1260.7 | 1071.2 | 15.0% | 28.1% |
| Small interactive log records, µs/record | 0.991 | 0.463 | 0.322 | 30.6% | 67.6% |
| Complete replay of events 233–249, s | 1.49 | 1.31 | 1.29 | 1.5% | 13.4% |
| Complete replay peak RSS, MiB | 249.0 | 238.7 | 238.9 | -0.1% | 4.1% |

<a id="change-b0d1d5a303"></a>

### Identify adjacent parent classes by their postorder IDs

**Incremental.** Inferring adjacent parent classes cut encoding of the same 143 records from 560.6 to 368.0 ms, a further 34.4% against this run’s preceding review.

- [b0d1d5a303](https://github.com/yapishu/vere/commit/b0d1d5a303d2057931604d8f77f3026033adf442) — jam: identify adjacent parent classes by their postorder IDs

Stack parent before this change is [832e82e86c](https://github.com/yapishu/vere/commit/832e82e86cd3b22b547597037404a03b729e6f54).

**Postorder parent classes in jam**

| Workload | Develop | Previous review | New review | Less vs review | Less vs develop |
|---|---:|---:|---:|---:|---:|
| 143 event records, ms | 2832.6 | 560.6 | 368.0 | 34.4% | 87.0% |
| Other 142 records excluding the largest, ms | 81.65 | 38.97 | 34.64 | 11.1% | 57.6% |
| Hoon jam, ms | 2702.1 | 564.1 | 367.8 | 34.8% | 86.4% |
| IPC jam, ms | 2538.0 | 571.6 | 379.5 | 33.6% | 85.0% |
| 200,000 two-atom messages, ms | 31.96 | 10.76 | 10.23 | 4.9% | 68.0% |
| Encode and commit two LMDB batches, s | 4.497 | 2.109 | 2.151 | -2.0% | 52.2% |
| LMDB transactions alone, s | 1.871 | 1.542 | 1.788 | -15.9% | 4.5% |
| Event encoder peak RSS, MiB | 1193.8 | 775.6 | 775.7 | -0.0% | 35.0% |
| Hoon encoder peak RSS, MiB | 1030.3 | 801.9 | 802.0 | -0.0% | 22.2% |
| IPC encoder peak RSS, MiB | 1045.6 | 775.6 | 775.7 | -0.0% | 25.8% |
| Full persistence harness peak RSS, MiB | 1489.2 | 1070.9 | 1071.0 | -0.0% | 28.1% |
| Interactive records, µs per record | 0.965 | 0.300 | 0.287 | 4.2% | 70.2% |
| Complete replay of events 233–249, s | 1.57 | 1.31 | 1.32 | -0.8% | 15.9% |
| Complete replay peak RSS, MiB | 249.0 | 238.7 | 238.9 | -0.1% | 4.1% |

**Synthetic shapes**

| Workload | Develop | Previous review | New review | Less vs review | Less vs develop |
|---|---:|---:|---:|---:|---:|
| deep (ms) | — | 9.36 | 5.66 | 39.5% | — |
| distinct (ms) | 63.44 | 15.70 | 12.70 | 19.1% | 80.0% |
| duplicates (ms) | 54.11 | 15.37 | 10.50 | 31.7% | 80.6% |
| fanout (ms) | 79.52 | 21.51 | 19.18 | 10.8% | 75.9% |
| balanced (ms) | 43.18 | 12.14 | 8.68 | 28.5% | 79.9% |
| dag (ms) | — | 14.92 | 10.30 | 31.0% | — |

<a id="change-20dfb283a2"></a>

### Arena cell storage, reuse of mugs and integer width

**Multiple commits with an intermediate build.** On event 232, adjacent parent handles and independent array growth took export from 4.36 to 3.70 s. Reusing arena mugs took it to 3.37 s. Group peak RSS fell from 1,666.8 to 1,555.1 MiB. The last commit preserves integer width.

- [20dfb283a2](https://github.com/yapishu/vere/commit/20dfb283a22944a6cdf13d5a6106c23ce5dd35c4) — ur: infer adjacent parent handles during cell interning
- [0d31704e9c](https://github.com/yapishu/vere/commit/0d31704e9c481debbac3f22424fae5fd5abfe62d) — ur: grow the three cell arrays independently
- [8ec3b987b1](https://github.com/yapishu/vere/commit/8ec3b987b1b22b6c9fe0169f03c7aaf0bcd56c01) — noun: reuse arena mugs when rebuilding the loom
- [81d8dc1c7b](https://github.com/yapishu/vere/commit/81d8dc1c7ba40ac20ada33ed46c34984652bddaa) — ur: preserve integer width when interning atom bytes

Stack parent before this group is [b0d1d5a303](https://github.com/yapishu/vere/commit/b0d1d5a303d2057931604d8f77f3026033adf442).

**Checkpoint export**

| Checkpoint | Trials per build | Previous review | New review | Less wall time | Previous / new peak RSS |
|---|---:|---:|---:|---:|---:|
| Event 232, 32-bit | 5 | 4.360 s | 3.370 s | 22.7% | 1,666.8 / 1,555.1 MiB |
| Event 232, 64-bit | 4 | 4.875 s | 3.865 s | 20.7% | 1,567.7 / 1,455.9 MiB |
| Event 249, 32-bit | 4 | 3.830 s | 2.900 s | 24.3% | 1,667.6 / 1,556.0 MiB |

**Off-loom ur library**

| Workload | Previous review | New review | Less time | Previous / new peak RSS |
|---|---:|---:|---:|---:|
| 143 event records | 0.909 s | 0.533 s | 41.3% | 577.5 / 521.1 MiB |
| Entire rock | 2.041 s | 1.074 s | 47.4% | 853.0 / 734.0 MiB |
| 2M distinct two-atom pairs | 239.144 ms | 184.866 ms | 22.7% | 79.8 / 80.3 MiB |
| 2M draws from a bounded pair set | 243.014 ms | 222.459 ms | 8.5% | 79.8 / 80.3 MiB |
| 2M-cell list | 216.094 ms | 42.177 ms | 80.5% | 79.8 / 39.9 MiB |
| 2M-cell list with shared heads | 216.845 ms | 42.445 ms | 80.4% | 79.8 / 39.9 MiB |
| 2M mixed cell constructions | 223.886 ms | 74.085 ms | 66.9% | 79.8 / 43.8 MiB |
| 20,000 independent one-cell arenas | 3.821 ms | 4.180 ms | -9.4% | 21.5 / 21.5 MiB |

<a id="change-c1e8742808"></a>

### Peak memory during checkpoint export

**Multiple commits with intermediate builds.** The event-232 peak in exploratory stages was 1,555.0 MiB initially, 1,191.9 after discarding the empty loom, 998.0 after writing the rock before rebuilding, and 848.1 after releasing evacuated atom pages. The final five-run comparison measured 1,554.9 to 848.0 MiB with the same 3.720 s elapsed. The fourth commit tests restoration after a failed write.

- [c1e8742808](https://github.com/yapishu/vere/commit/c1e8742808cf951a2eedb63161c2b29e547e54aa) — noun: discard unused loom pages when replacing the home road
- [f41e4d8954](https://github.com/yapishu/vere/commit/f41e4d895477936d5aab373339a2b7f90bdb4869) — noun: write the rock before rebuilding the loom
- [ca7f073484](https://github.com/yapishu/vere/commit/ca7f0734842b8e52519e054062387851044a4874) — noun: release evacuated atom pages during checkpoint export
- [5c28ff0672](https://github.com/yapishu/vere/commit/5c28ff06723b1b2adc7cac29dfda646cea4400cf) — vere: check that a failed rock write restores shared atoms

Stack parent before this group is [81d8dc1c7b](https://github.com/yapishu/vere/commit/81d8dc1c7ba40ac20ada33ed46c34984652bddaa).

**Full commands**

| Checkpoint and command | Trials per build | Previous / new peak RSS | Less peak RSS | Previous / new wall time |
|---|---:|---:|---:|---:|
| Event 232, 32-bit cram | 5 | 1,554.9 / 848.0 MiB | 45.5% | 3.720 / 3.720 s |
| Event 232, 64-bit cram | 4 | 1,455.7 / 993.5 MiB | 31.8% | 4.895 / 4.930 s |
| Event 249, 32-bit cram | 4 | 1,555.8 / 848.1 MiB | 45.5% | 3.655 / 3.575 s |
| Event 232, 32-bit cram with --no-demand | 3 | 1,584.9 / 1,046.9 MiB | 33.9% | 4.400 / 4.530 s |
| Event 232, 32-bit queu | 3 | 684.7 / 663.8 MiB | 3.1% | 2.720 / 2.790 s |
| Event 232, 32-bit queu with --no-demand | 3 | 1,067.0 / 813.9 MiB | 23.7% | 2.730 / 2.790 s |

<a id="change-d3fccfaa24"></a>

### Split and concatenate byte strings in atom buffers

**Incremental.** Splitting lines in atom buffers fell from 258.0 to 193.5 µs. The source’s boot, replay and serialization totals cover the entire stack through this point.

- [d3fccfaa24](https://github.com/yapishu/vere/commit/d3fccfaa24c1aa92f6fe0ec0990c52d38f1d4051) — jets: split and concatenate byte strings in atom buffers

Stack parent before this change is [5c28ff0672](https://github.com/yapishu/vere/commit/5c28ff06723b1b2adc7cac29dfda646cea4400cf).

**Contribution of the byte-string change**

| Operation on the 164,363-byte Lull source | Develop | Previous review | New review | Reduction vs previous review |
|---|---:|---:|---:|---:|
| Split lines | 237.0 µs | 258.0 µs | 193.5 µs | 25.0% |
| Join lines | 763.5 µs | 660.5 µs | 542.0 µs | 17.9% |
| Tape to cord | 2,041.5 µs | 2,311.5 µs | 1,796.5 µs | 22.3% |
| Line tape round trips | 3,248.5 µs | 2,632.5 µs | 2,247.0 µs | 14.6% |

<a id="change-8629d8e655"></a>

### Build byte lists in batches from the road cell cache

**Incremental.** Batching cell allocation for byte lists cut conversion of Lull to a tape from 397 to 248 µs. The broader cumulative benchmark for this revision appears above.

- [8629d8e655](https://github.com/yapishu/vere/commit/8629d8e655c925204df56a6015231032394918a3) — noun: build byte lists in batches from the road cell cache

Stack parent before this change is [d3fccfaa24](https://github.com/yapishu/vere/commit/d3fccfaa24c1aa92f6fe0ec0990c52d38f1d4051).

**Kelvin 135 byte-list construction**

| Workload | Develop, µs | Previous review, µs | Candidate, µs | Less time vs previous |
|---|---:|---:|---:|---:|
| trip Lull | 378.0 | 397.0 | 248.0 | 37.5% |
| trip CSV | 5.0 | 6.0 | 5.0 | 16.7% |
| trip individual lines | 526.0 | 556.0 | 378.0 | 32.0% |
| line round trips | 3,046.0 | 2,251.0 | 2,126.0 | 5.6% |
| trip tiny cords | 186.0 | 191.0 | 175.0 | 8.4% |
| scow numbers | 1,606.0 | 1,373.0 | 1,220.0 | 11.1% |
| parse Lull | 292,987.0 | 229,123.0 | 226,696.0 | 1.1% |

<a id="change-6702faad73"></a>

### Reverse atom bytes directly in swp and rev

**Incremental.** Direct byte reversal cut the Lull workload from 592 to 31 µs, a 94.8% reduction.

- [6702faad73](https://github.com/yapishu/vere/commit/6702faad73a79a8c68b8584b7428f57329c8b4c4) — jets: reverse atom bytes directly in swp and rev

Stack parent before this change is [8629d8e655](https://github.com/yapishu/vere/commit/8629d8e655c925204df56a6015231032394918a3).

**Byte reversal in Vere on Kelvin 135**

| Workload (median µs) | Develop | Previous review | Review | Less time vs previous review |
|---|---:|---:|---:|---:|
| reverse Lull | 553 | 592 | 31 | 94.8% |
| reverse fixed width Lull | 564 | 637 | 32 | 95.0% |
| SHA-256 standard file digest | 900 | 948 | 392 | 58.6% |
| SHA-512 standard file digest | 765 | 816 | 251 | 69.2% |
| length-aware SHA-256 file digest | 930 | 981 | 401 | 59.1% |
| line digests | 5,456 | 5,239 | 4,083 | 22.1% |
| cord to SHA-256 standard integer | 1,452 | 1,543 | 406 | 73.7% |
| double SHA-256 on 32-byte messages | 19,199 | 18,215 | 15,037 | 17.4% |
| Base64 encode 4 KiB | 1,517 | 1,519 | 1,497 | 1.4% |
| direct shax control | 364 | 363 | 361 | 0.6% |
| reverse zero-padded addresses | 1,097 | 1,052 | 839 | 20.2% |

<a id="change-487f06c938"></a>

### Split newline-terminated cords with the shared byte scanner

**Incremental.** The shared scanner cut splitting Lull source into lines from 406 to 186 µs. The native table includes memory on large inputs.

- [487f06c938](https://github.com/yapishu/vere/commit/487f06c9388bddbba66e9cf62ef508edcb8612bb) — jets: split newline-terminated cords with the shared byte scanner

Stack parent before this change is [6702faad73](https://github.com/yapishu/vere/commit/6702faad73a79a8c68b8584b7428f57329c8b4c4).

**Unix line splitting on Kelvin 135**

| Workload | Develop (µs) | Previous review (µs) | Review (µs) | Less time vs previous review |
|---|---:|---:|---:|---:|
| split Lull source | 409 | 406 | 186 | 54.2% |
| split Hoon source | 1,148 | 1,135 | 532 | 53.1% |
| split Zuse source | 582 | 579 | 261 | 54.9% |
| split and rejoin Lull | 1,817 | 1,625 | 1,385 | 14.8% |
| split 4,096 seven-byte lines | 113 | 110 | 54 | 50.9% |
| split 4,096 empty lines | 27 | 27 | 15 | 44.4% |
| split 32 8-KiB lines | 348 | 342 | 54 | 84.2% |
| rejoin Lull control | 1,341 | 1,190 | 1,175 | 1.3% |

**Unix line splitting on Kelvin 135**

| Native workload | Previous review (ms) | Review (ms) | Previous peak RSS (MiB) | Review peak RSS (MiB) |
|---|---:|---:|---:|---:|
| 32 MiB, LF every 8,192 bytes | 55.15 | 15.20 | 81.55 | 81.55 |
| 4 MiB, LF every 8 bytes | 19.55 | 12.28 | 29.52 | 29.52 |
| 1 MiB, LF every 1 bytes | 10.08 | 6.30 | 18.58 | 18.58 |

<a id="change-ad0fcb22d4"></a>

### Prefetch hash-cons buckets while walking checkpoint cells

**Incremental.** Prefetching checkpoint hash-cons buckets cut a caught-up restart from 0.928 to 0.854 s over nine quiet rounds.

- [ad0fcb22d4](https://github.com/yapishu/vere/commit/ad0fcb22d46b552e2c9249365c9b5da0e9c53d81) — noun: prefetch hash-cons buckets while walking checkpoint cells

Stack parent before this change is [487f06c938](https://github.com/yapishu/vere/commit/487f06c9388bddbba66e9cf62ef508edcb8612bb).

**Checkpoint hash-cons table rebuild on Kelvin 135**

| Median | Develop | Previous review | Review head | Reduction vs previous review |
|---|---:|---:|---:|---:|
| Caught-up restart, 9 quiet rounds | 1.097 s | 0.928 s | 0.854 s | 8.0% |
| Rebuild within that restart | 556.00 ms | 460.00 ms | 338.00 ms | 26.5% |
| Memory at checked reply | 225.28 MiB | 218.38 MiB | 218.95 MiB | -0.3% |
| Saved checkpoint, events 233–249, 8 quiet rounds | 1.420 s | 1.215 s | 1.050 s | 13.6% |
| Peak RSS for those 17 events | 249.02 MiB | 238.67 MiB | 238.89 MiB | -0.1% |
| Caught-up restart, 9 rounds alongside other suites | 1.325 s | 1.099 s | 0.917 s | 16.5% |
| Rebuild within that restart | 732.00 ms | 607.00 ms | 430.00 ms | 29.2% |
| Memory at checked reply | 225.29 MiB | 218.34 MiB | 218.62 MiB | -0.1% |
| Launch at 233, catch up and answer in Dojo, 9 rounds | 1.458 s | 1.349 s | 1.165 s | 13.6% |
| Replay events 234–249, 12 rounds | 0.805 s | 0.800 s | 0.650 s | 18.8% |
| Peak RSS for those 16 events | 197.22 MiB | 190.15 MiB | 190.36 MiB | -0.1% |
| Saved checkpoint, events 233–249, 8 rounds | 1.845 s | 1.550 s | 1.275 s | 17.7% |
| Caught-up restart, 64-bit loom, 7 rounds | — | 1.250 s | 1.068 s | 14.6% |
| Memory at that 64-bit reply | — | 379.16 MiB | 379.55 MiB | -0.1% |
| Replay events 234–249, 64-bit loom, 9 rounds | — | 0.890 s | 0.720 s | 19.1% |
| Peak RSS for that 64-bit replay | — | 334.04 MiB | 334.48 MiB | -0.1% |
| Caught-up restart, two-build confirmation, 8 quiet rounds | — | 0.927 s | 0.853 s | 8.0% |
| Rebuild within that two-build confirmation | — | 463.50 ms | 339.50 ms | 26.8% |
| Event-233 checkpoint, two-build confirmation, 8 quiet rounds | — | 0.660 s | 0.540 s | 18.2% |

<a id="change-93fc95a579"></a>

### Build checkpoint hash-cons tables in home-bucket order

**Incremental.** Rebuilding tables in home-bucket order took another 20.4% off a caught-up restart, from 0.839 to 0.668 s. The log-only controls show the effect when no saved table is rebuilt.

- [93fc95a579](https://github.com/yapishu/vere/commit/93fc95a579c558d6a1ae61a325e0e56b8032b19f) — noun: build checkpoint hash-cons tables in home-bucket order

Stack parent before this change is [ad0fcb22d4](https://github.com/yapishu/vere/commit/ad0fcb22d46b552e2c9249365c9b5da0e9c53d81).

**Kelvin 135 checkpoint rebuild**

| Median | Develop | Previous review | Review | Change vs develop | Change vs previous | Runs per build |
|---|---:|---:|---:|---:|---:|---:|
| Restart caught-up ship at event 249 | 1.082 s | 0.839 s | 0.668 s | 38.3% less | 20.4% less | 9 |
| Rebuild within that restart | 542.0 ms | 335.0 ms | 161.0 ms | 70.3% less | 51.9% less | 9 |
| King and worker PSS at reply | 225.2 MiB | 218.7 MiB | 219.3 MiB | 2.6% less | 0.3% more | 9 |
| Reopen event 233 and play events 234–249 | 0.630 s | 0.540 s | 0.370 s | 41.3% less | 31.5% less | 10 |
| Peak RSS on that replay | 197.2 MiB | 190.3 MiB | 190.5 MiB | 3.4% less | 0.1% more | 10 |
| Checkpoint at event 232, play 233–249 | 1.380 s | 1.030 s | 1.035 s | 25.0% less | 0.5% more | 8 |
| Peak RSS for checkpoint replay | 249.0 MiB | 238.8 MiB | 238.8 MiB | 4.1% less | 0.0% more | 8 |
| Restart a checkpoint after its first pill boot | — | 0.855 s | 0.652 s | — | 23.7% less | 7 |
| Restart a checkpoint after compiling Lull | — | 0.838 s | 0.671 s | — | 20.0% less | 7 |
| Restart with a planted duplicate | — | 0.836 s | 0.904 s | — | 8.2% more | 7 |
| King and worker PSS on duplicate | — | 218.7 MiB | 218.9 MiB | — | 0.1% more | 7 |
| Restart with an unmugged root | — | 0.848 s | 0.840 s | — | 1.0% less | 7 |
| King and worker PSS on unmugged root | — | 218.7 MiB | 219.1 MiB | — | 0.2% more | 7 |
| 64-bit loom, restart event 249 | — | 0.883 s | 0.702 s | — | 20.5% less | 7 |
| 64-bit king and worker PSS at reply | — | 379.7 MiB | 380.0 MiB | — | 0.1% more | 7 |
| 64-bit loom, reopen 233 and play through 249 | — | 0.640 s | 0.460 s | — | 28.1% less | 8 |
| 64-bit replay peak RSS | — | 334.4 MiB | 334.6 MiB | — | 0.1% more | 8 |

**Log-only control**

| Pair | Previous review wall | Review wall | Previous review user CPU | Review user CPU |
|---|---:|---:|---:|---:|
| 1 | 148.55 s | 146.63 s | 147.69 s | 145.94 s |
| 2 | 142.29 s | 144.74 s | 141.69 s | 143.98 s |

<a id="change-e4a3c6800a"></a>

### Noun ordering, verified sorting and equal shared graphs

**Multiple commits with a registration-only control.** The complete Clay root listing took 4.603 ms before this group, 2.154 ms with the registration-only build and 1.984 ms on the integrated build. The middle column measures the benefit already available by registering the existing implementation. The full result includes first-difference ordering, verified sort and shared-graph comparison.

- [e4a3c6800a](https://github.com/yapishu/vere/commit/e4a3c6800afc16fd074cd39fc7348bc3b666fd66) — jets: compare the first differing noun fields for aor and dor
- [60c01815cd](https://github.com/yapishu/vere/commit/60c01815cd1d010518fde21eea049fab937bc1f7) — jets: sort verified noun orders with normalized prefixes
- [d9a65c37d2](https://github.com/yapishu/vere/commit/d9a65c37d23cfc6f8af7e7c89518fa73259efb63) — jets: compare equal shared noun graphs in a single walk

Stack parent before this group is [93fc95a579](https://github.com/yapishu/vere/commit/93fc95a579c558d6a1ae61a325e0e56b8032b19f).

**Noun ordering on Kelvin 135**

| Median | Develop | Previous review | Registration alone | Review | Change vs previous | Change vs registration |
|---|---:|---:|---:|---:|---:|---:|
| Complete Clay root file listing | 6.082 ms | 4.603 ms | 2.154 ms | 1.984 ms | 56.9% less | 7.9% less |
| Complete Clay lib file listing | 1.974 ms | 1.393 ms | 1.095 ms | 1.080 ms | 22.5% less | 1.4% less |
| Clay base paths, alphabetical | 3.529 ms | 2.733 ms | 0.303 ms | 0.138 ms | 95.0% less | 54.5% less |
| Clay library paths, alphabetical | 0.430 ms | 0.341 ms | 0.050 ms | 0.029 ms | 91.5% less | 42.0% less |
| Clay base paths, numeric noun order | 0.245 ms | 0.284 ms | 0.284 ms | 0.124 ms | 56.3% less | 56.3% less |
| Lull source lines, alphabetical | 47.293 ms | 33.582 ms | 0.541 ms | 0.120 ms | 99.6% less | 77.8% less |
| Clay path records, numeric noun order | 0.275 ms | 0.349 ms | 0.347 ms | 0.154 ms | 55.9% less | 55.6% less |
| Listed paths, already ordered | 71.915 ms | 53.530 ms | 4.054 ms | 0.070 ms | 99.9% less | 98.3% less |
| Listed paths, reverse order | 72.136 ms | 53.477 ms | 3.944 ms | 0.122 ms | 99.8% less | 96.9% less |
| Sort and format Clay paths | 3.918 ms | 3.014 ms | 0.581 ms | 0.411 ms | 86.4% less | 29.3% less |
| Full Lull source lines | 365.430 ms | 258.637 ms | 4.344 ms | 0.708 ms | 99.7% less | 83.7% less |
| Custom comparator control | 3.983 ms | 3.076 ms | 0.642 ms | 0.604 ms | 80.4% less | 5.9% less |
| Atom comparator control | 2.057 ms | 2.203 ms | 2.190 ms | 2.210 ms | 0.3% more | 0.9% more |

**Memory**

| PSS | Develop | Previous review | Registration alone | Review | Change vs previous | Change vs registration |
|---|---:|---:|---:|---:|---:|---:|
| King and worker PSS after sorting %base paths | 258.45 MiB | 252.38 MiB | 252.09 MiB | 252.64 MiB | 0.1% more | 0.2% more |
| King and worker PSS after sorting the Lull source | 258.45 MiB | 252.38 MiB | 252.09 MiB | 252.64 MiB | 0.1% more | 0.2% more |

<a id="change-d1bab7c2e9"></a>

### Compile axis edits in a compressed binary trie

**Incremental.** Replaying 205,042 actual compiler calls to the axis-edit builder fell from 363.85 to 6.86 ms. Whole self-hosted Hoon compile took 4.709 versus 4.493 s, a 4.6% saving.

- [d1bab7c2e9](https://github.com/yapishu/vere/commit/d1bab7c2e9a34fba7d5b560b513aed10546f8f9a) — jets: compile axis edits in a compressed binary trie

Stack parent before this change is [d9a65c37d2](https://github.com/yapishu/vere/commit/d9a65c37d23cfc6f8af7e7c89518fa73259efb63).

**Compiler axis edits on Kelvin 135**

| Workload | Develop | Previous review | Candidate | Change vs previous review |
|---|---:|---:|---:|---:|
| self-hosted-hoon | 10.546 s | 4.709 s | 4.493 s | 4.6% less |
| compile-lull | 8.394 s | 4.240 s | 3.939 s | 7.1% less |

**Compiler axis edits on Kelvin 135**

| Workload | Develop | Previous review | Candidate | Change vs previous review |
|---|---:|---:|---:|---:|
| self-hosted-hoon | 283.68 MiB | 279.66 MiB | 280.16 MiB | 0.2% more |
| compile-lull | 285.94 MiB | 288.51 MiB | 289.03 MiB | 0.2% more |

**Calls from the real compiler workload**

| Loom | Calls | Hoon battery | Native jet | Reduction |
|---|---:|---:|---:|---:|
| 32-bit | 205,042 | 363.85 ms | 6.86 ms | 98.1% less |
| 64-bit | 205,042 | 355.26 ms | 7.28 ms | 98.0% less |

<a id="change-a56b375a03"></a>

### Build private JSON object maps by treap splitting

**Incremental.** Building private JSON object maps by splitting reduced live decode of 27 documents from 9.749 to 8.601 ms. PSS at the corpus reply rose from 230.67 to 231.12 MiB.

- [a56b375a03](https://github.com/yapishu/vere/commit/a56b375a0320e4389e80a462cf0c7e27f84974d1) — jets: build private JSON object maps by treap splitting

Stack parent before this change is [d1bab7c2e9](https://github.com/yapishu/vere/commit/d1bab7c2e9a34fba7d5b560b513aed10546f8f9a).

**Live gate time in milliseconds, default 32-bit loom**

| Workload | Develop | Previous review | Review | Change vs previous review |
|---|---:|---:|---:|---:|
| all 27 documents | 11.415 | 9.749 | 8.601 | 11.8% less |
| init | 5.287 | 4.376 | 3.500 | 20.0% less |
| groupsInit | 2.528 | 2.248 | 2.099 | 6.6% less |
| contactsDirectory | 0.737 | 0.640 | 0.614 | 4.1% less |
| openapi | 0.374 | 0.329 | 0.320 | 2.7% less |
| channelPosts | 0.279 | 0.251 | 0.249 | 0.8% less |
| activityInitFeeds | 0.104 | 0.092 | 0.096 | 4.3% more |
| pins | 0.006 | 0.006 | 0.006 | 0.0% less |
| decode and encode group initialization | 4.243 | 3.405 | 3.326 | 2.3% less |

**Summed king and worker PSS at corpus reply in MiB**

| Workload | Develop | Previous review | Review | Change vs previous review |
|---|---:|---:|---:|---:|
| all 27 documents | 231.00 | 230.67 | 231.12 | 0.2% more |

<a id="change-6de113961a"></a>

### Scan buffered ASCII strings and whitespace in runs

**Incremental.** Scanning plain bytes in runs reduced live parse of the same source JSON by a further 46.2%. Compact versions of the documents saw a 41.1% reduction.

- [6de113961a](https://github.com/yapishu/vere/commit/6de113961a19eaf2873d3bbdaf9ac5eeb88f1cd8) — pdjson: scan buffered ASCII strings and whitespace in runs

Stack parent before this change is [a56b375a03](https://github.com/yapishu/vere/commit/a56b375a0320e4389e80a462cf0c7e27f84974d1).

**Source JSON in a running ship**

| Workload | Develop | Previous review | Review | Less time vs develop | Change vs previous review |
|---|---:|---:|---:|---:|---:|
| all 27 documents | 11.458 ms | 8.648 ms | 4.655 ms | 59.4% less | 46.2% less |
| init | 5.315 ms | 3.515 ms | 1.690 ms | 68.2% less | 51.9% less |
| groupsInit | 2.556 ms | 2.120 ms | 1.191 ms | 53.4% less | 43.8% less |
| contactsDirectory | 0.740 ms | 0.623 ms | 0.381 ms | 48.5% less | 38.8% less |
| openapi | 0.377 ms | 0.323 ms | 0.198 ms | 47.5% less | 38.7% less |
| channelPosts | 0.278 ms | 0.252 ms | 0.135 ms | 51.4% less | 46.4% less |
| activityInitFeeds | 0.105 ms | 0.097 ms | 0.049 ms | 53.3% less | 49.5% less |
| pins | 0.007 ms | 0.008 ms | 0.007 ms | 0.0% less | 12.5% less |
| decode and encode group initialization | 4.318 ms | 3.568 ms | 2.608 ms | 39.6% less | 26.9% less |

**Compact JSON in a running ship**

| Workload | Develop | Previous review | Review | Less time vs develop | Change vs previous review |
|---|---:|---:|---:|---:|---:|
| all 27 documents | 10.220 ms | 7.354 ms | 4.331 ms | 57.6% less | 41.1% less |
| init | 4.977 ms | 3.174 ms | 1.607 ms | 67.7% less | 49.4% less |
| groupsInit | 2.176 ms | 1.711 ms | 1.079 ms | 50.4% less | 36.9% less |
| contactsDirectory | 0.627 ms | 0.516 ms | 0.345 ms | 45.0% less | 33.1% less |
| openapi | 0.287 ms | 0.239 ms | 0.173 ms | 39.7% less | 27.6% less |
| channelPosts | 0.216 ms | 0.192 ms | 0.116 ms | 46.3% less | 39.6% less |
| activityInitFeeds | 0.081 ms | 0.076 ms | 0.041 ms | 49.4% less | 46.1% less |
| pins | 0.007 ms | 0.008 ms | 0.007 ms | 0.0% less | 12.5% less |
| decode and encode group initialization | 3.907 ms | 3.062 ms | 2.541 ms | 35.0% less | 17.0% less |

**Retained ship memory**

| Build | Before decode | With all decoded documents held |
|---|---:|---:|
| develop, 32-bit loom | 221.26 MiB | 255.52 MiB |
| previous review, 32-bit loom | 220.91 MiB | 255.68 MiB |
| review, 32-bit loom | 220.93 MiB | 255.70 MiB |
| previous review, 64-bit loom | 381.92 MiB | 402.48 MiB |
| review, 64-bit loom | 381.88 MiB | 402.44 MiB |

<a id="change-783265084f"></a>

### Advance the cache clock through occupied HAMT children

**Incremental.** Advancing the clock through occupied children cut puts in the 512-entry table by 41.8%. Fake-ship cold replay took 142.94 versus 142.19 s, a 0.5% reduction.

- [783265084f](https://github.com/yapishu/vere/commit/783265084f58ee9361c9b4b094168dfbcee3067e) — noun: advance the cache clock through occupied HAMT children

Stack parent before this change is [6de113961a](https://github.com/yapishu/vere/commit/6de113961a19eaf2873d3bbdaf9ac5eeb88f1cd8).

**Occupied-child traversal for bounded Vere caches**

| Full workload, median | Develop | Previous review | Review | Reduction vs previous |
|---|---:|---:|---:|---:|
| Full log through event 143 | 327.690 s | 142.940 s | 142.190 s | 0.5% |
| Full log, user CPU | 322.530 s | 142.280 s | 141.530 s | 0.5% |
| Full log, peak RSS | 1145.164 MiB | 835.613 MiB | 835.762 MiB | -0.0% |
| compile-lull | 9.783 s | 4.481 s | 4.442 s | 0.9% |
| self-hosted-hoon | 12.412 s | 5.126 s | 5.089 s | 0.7% |

**Eviction and trimming**

| Workload | Previous review | Review | Less time |
|---|---:|---:|---:|
| 32-bit 512-entry table, put | 5.587 ms | 3.254 ms | 41.8% |
| 32-bit 512-entry table, half | 0.025 ms | 0.010 ms | 58.9% |
| 32-bit 512-entry table, rest | 0.026 ms | 0.009 ms | 67.6% |
| 32-bit 16,384-entry table, put | 31.265 ms | 19.766 ms | 36.8% |
| 32-bit 16,384-entry table, half | 0.884 ms | 0.356 ms | 59.7% |
| 32-bit 16,384-entry table, rest | 0.771 ms | 0.271 ms | 64.8% |
| 32-bit 200,000-entry table, put | 181.972 ms | 113.447 ms | 37.7% |
| 32-bit 200,000-entry table, half | 21.692 ms | 8.535 ms | 60.7% |
| 32-bit 200,000-entry table, rest | 11.722 ms | 6.169 ms | 47.4% |
| 64-bit 512-entry table, put | 5.676 ms | 3.341 ms | 41.1% |
| 64-bit 512-entry table, half | 0.025 ms | 0.010 ms | 59.0% |
| 64-bit 512-entry table, rest | 0.026 ms | 0.009 ms | 67.0% |
| 64-bit 16,384-entry table, put | 30.256 ms | 19.714 ms | 34.8% |
| 64-bit 16,384-entry table, half | 0.868 ms | 0.357 ms | 58.8% |
| 64-bit 16,384-entry table, rest | 0.755 ms | 0.279 ms | 63.0% |
| 64-bit 200,000-entry table, put | 208.321 ms | 153.669 ms | 26.2% |
| 64-bit 200,000-entry table, half | 23.946 ms | 13.742 ms | 42.6% |
| 64-bit 200,000-entry table, rest | 15.554 ms | 11.533 ms | 25.8% |
| event232, ford, phase 1 | 5.496 ms | 5.546 ms | -0.9% |
| event232, ford, phase 2 | 26.242 ms | 29.247 ms | -11.5% |
| event232, per, phase 1 | 12.491 ms | 13.198 ms | -5.7% |
| event232, per, phase 2 | 23.364 ms | 28.726 ms | -22.9% |
| json, ford, phase 1 | 10.448 ms | 10.319 ms | 1.2% |
| json, ford, phase 2 | 39.325 ms | 41.578 ms | -5.7% |
| json, per, phase 1 | 30.867 ms | 29.007 ms | 6.0% |
| json, per, phase 2 | 50.012 ms | 50.746 ms | -1.5% |
| wide232, ford, phase 1 | 6.387 ms | 5.560 ms | 13.0% |
| wide232, ford, phase 2 | 31.221 ms | 32.619 ms | -4.5% |
| wide232, per, phase 1 | 12.996 ms | 13.285 ms | -2.2% |
| wide232, per, phase 2 | 27.421 ms | 27.590 ms | -0.6% |

**Repeated snapshot trims on dedicated cores**

| Fixture | Cache | Phase | Previous P-core | Review P-core | Change | Previous E-core | Review E-core | Change |
|---|---|---|---:|---:|---:|---:|---:|---:|
| event232 | ford | 1 | 5.549 ms | 4.727 ms | 14.8% | 7.216 ms | 6.067 ms | 15.9% |
| event232 | ford | 2 | 26.737 ms | 25.718 ms | 3.8% | 36.860 ms | 34.318 ms | 6.9% |
| event232 | per | 1 | 11.456 ms | 11.108 ms | 3.0% | 14.970 ms | 14.794 ms | 1.2% |
| event232 | per | 2 | 23.790 ms | 22.716 ms | 4.5% | 31.695 ms | 31.173 ms | 1.6% |
| json | ford | 1 | 9.284 ms | 8.122 ms | 12.5% | 13.689 ms | 12.377 ms | 9.6% |
| json | ford | 2 | 32.769 ms | 32.232 ms | 1.6% | 44.592 ms | 44.862 ms | -0.6% |
| json | per | 1 | 26.348 ms | 26.568 ms | -0.8% | 39.958 ms | 40.702 ms | -1.9% |
| json | per | 2 | 42.412 ms | 42.108 ms | 0.7% | 60.731 ms | 62.307 ms | -2.6% |
| wide232 | ford | 1 | 5.403 ms | 4.708 ms | 12.9% | 7.060 ms | 6.387 ms | 9.5% |
| wide232 | ford | 2 | 27.371 ms | 27.169 ms | 0.7% | 33.538 ms | 35.034 ms | -4.5% |
| wide232 | per | 1 | 11.026 ms | 10.375 ms | 5.9% | 13.820 ms | 13.839 ms | -0.1% |
| wide232 | per | 2 | 22.259 ms | 22.640 ms | -1.7% | 29.020 ms | 30.184 ms | -4.0% |

<a id="change-091cd3074c"></a>

### Reap inherited programs only when a jet site changes

**Incremental.** Reaping inherited programs only when a jet site changes cut the measured moon replay loop from 38.59 to 37.55 s. Self-hosted Hoon compilation saved 5.5%.

- [091cd3074c](https://github.com/yapishu/vere/commit/091cd3074c57dce5835240fb4c5c02ea5cdf29e5) — nock: reap inherited programs only when a jet site changes

Stack parent before this change is [783265084f](https://github.com/yapishu/vere/commit/783265084f58ee9361c9b4b094168dfbcee3067e).

**Moon**

| Measure | Develop | Previous review | New review | Reduction vs previous |
|---|---:|---:|---:|---:|
| Replay event loop | 59.90 s | 38.59 s | 37.55 s | +2.7% |
| Whole replay command | 68.00 s | 43.68 s | 42.61 s | +2.4% |
| Peak process RSS | 896.12 MiB | 920.97 MiB | 920.97 MiB | +0.0% |

**Other workloads**

| Measure | Previous review | Candidate | Reduction |
|---|---:|---:|---:|
| Self-hosted Hoon compile | 5.309 s | 5.015 s | +5.5% |
| Lull compile | 4.453 s | 4.337 s | +2.6% |
| Cold ~zod replay, wall time | 140.840 s | 137.200 s | +2.6% |
| Cold ~zod replay, user CPU | 140.210 s | 136.490 s | +2.7% |
| Cold ~zod replay, peak RSS | 835.762 MiB | 835.406 MiB | +0.0% |

<a id="change-09b3f06281"></a>

### Merge dense batches into populated maps and sets

**Incremental.** Dense batch updates cut the live set workload by 83.1%. A single change in the Clay workload took 1.1% longer. The table separates batch sizes.

- [09b3f06281](https://github.com/yapishu/vere/commit/09b3f062811c3cb43bb13c91877dba953c1da4f1) — jets: merge dense batches into populated maps and sets

Stack parent before this change is [091cd3074c](https://github.com/yapishu/vere/commit/091cd3074c57dce5835240fb4c5c02ea5cdf29e5).

**Running Clay**

| Desk revisions | Develop ms | Previous review ms | Candidate ms | Less time vs review |
|---:|---:|---:|---:|---:|
| 1 | 2.372 | 1.757 | 1.776 | -1.1% |
| 5 | 5.325 | 3.317 | 3.057 | 7.8% |
| 17 | 14.540 | 8.889 | 7.753 | 12.8% |

**Live Dojo batch operations**

| Operation | Develop µs | Previous review µs | Candidate µs | Less time vs review |
|---|---:|---:|---:|---:|
| set-dense | 16,330.5 | 10,441.0 | 1,763.5 | 83.1% |
| map-dense | 18,207.0 | 15,231.0 | 2,181.5 | 85.7% |
| set-unchanged | 12,395.5 | 4,799.0 | 1,307.5 | 72.8% |
| map-unchanged | 12,714.5 | 4,665.5 | 1,509.0 | 67.7% |
| set-repeated | 6,959.5 | 3,751.5 | 601.5 | 84.0% |
| set-sparse | 55.5 | 39.5 | 40.0 | -1.3% |
| set-256 | 285.5 | 177.5 | 177.0 | 0.3% |
| set-2048 | 2,057.5 | 987.5 | 987.0 | 0.1% |
| set-tiny | 14.0 | 12.0 | 11.5 | 4.2% |
| compiler-arm-map | 5.0 | 4.0 | 4.0 | 0.0% |

**Peak memory**

| Loom and operation | Previous review MiB | Candidate MiB |
|---|---:|---:|
| 32 set | 16.27 | 16.27 |
| 32 map | 26.38 | 16.27 |
| 64 set | 28.54 | 16.12 |
| 64 map | 49.95 | 16.12 |

<a id="change-e402da877a"></a>

### Refurbish recursive list types in one pass

**Incremental.** Refurbishing recursive list types in one pass cut the HTML entity module compile from 12.159 to 0.102 s. This is a specific real module that spent heavily on these types.

- [e402da877a](https://github.com/yapishu/vere/commit/e402da877aefc62970777aca019682a672c76501) — jets: refurbish recursive list types in one pass

Stack parent before this change is [09b3f06281](https://github.com/yapishu/vere/commit/09b3f062811c3cb43bb13c91877dba953c1da4f1).

**Refurbishing recursive list types in Vere**

| Workload | Previous review | Candidate | Reduction |
|---|---:|---:|---:|
| HTML entity module, seconds | 12.159 | 0.102 | +99.2% |
| Cold replay to event 143, seconds | 123.45 | 116.46 | +5.7% |
| Self-hosted Hoon compile, seconds | 4.522 | 4.417 | +2.3% |
| Lull compile, seconds | 3.803 | 3.832 | -0.7% |
| Post-HTML compile king + worker PSS, MiB | 298.2 | 275.7 | +7.6% |
| Cold replay peak process RSS, MiB | 835.7 | 835.6 | +0.0% |

<a id="change-4942a7dd88"></a>

### Share field reads when mapping records with turn

**Incremental.** Shared field reads cut the notes-members query with 128 members by 28.0%. Self-hosted Hoon compilation took 4.269 versus 4.389 s.

- [4942a7dd88](https://github.com/yapishu/vere/commit/4942a7dd88b550fb5238227631410fa46563acb9) — jets: share field reads when mapping records with turn

Stack parent before this change is [e402da877a](https://github.com/yapishu/vere/commit/e402da877aefc62970777aca019682a672c76501).

**Fake ship application queries**

| Query body (µs) | Develop | Previous review | Candidate | Less time vs review |
|---|---:|---:|---:|---:|
| Notes members, 128 | 11.0 | 12.5 | 9.0 | 28.0% |
| Notes invites, 128 | 12.5 | 11.0 | 8.5 | 22.7% |
| Notes members, 8,192 | 489.5 | 381.0 | 242.0 | 36.5% |
| Notes invites, 8,192 | 558.5 | 498.0 | 318.5 | 36.0% |
| Notes published, 8,192 | 695.0 | 604.0 | 490.0 | 18.9% |
| Captured event tag, 8,192 | 238.5 | 236.0 | 73.0 | 69.1% |

**Record transformations**

| Row transformation (µs) | Develop | Previous review | Candidate | Less time vs review |
|---|---:|---:|---:|---:|
| Six fields reordered | 5,604.5 | 5,277.0 | 3,934.5 | 25.4% |
| Sparse fields | 4,485.5 | 4,120.5 | 3,209.0 | 22.1% |
| Repeated fields | 5,691.5 | 4,948.0 | 3,469.5 | 29.9% |
| Rebuild sibling record | 4,801.0 | 4,842.0 | 2,504.5 | 48.3% |
| Fields and literals | 5,889.5 | 5,253.5 | 3,462.5 | 34.1% |
| One field | 4,072.5 | 2,492.0 | 2,477.5 | 0.6% |

**Compiler and replay**

| Workload | Previous review | Candidate |
|---|---:|---:|
| self-hosted-hoon | 4.269 s | 4.389 s |
| compile-lull | 3.805 s | 3.680 s |

<a id="change-cc0ddf6b53"></a>

### Batch independent reads when flattening large maps and sets

**Incremental.** Overlapping independent reads cut flattening the member map from 214 to 83 µs. A control with 2,048 independently built tiny maps took 1.8% longer.

- [cc0ddf6b53](https://github.com/yapishu/vere/commit/cc0ddf6b5371203dc514b5ba63bd046fd913273a) — jets: batch independent reads when flattening large maps and sets

Stack parent before this change is [4942a7dd88](https://github.com/yapishu/vere/commit/4942a7dd88b550fb5238227631410fa46563acb9).

**Live fake ships**

| Workload (µs) | Develop | Previous review | New review | Less time vs previous review |
|---|---:|---:|---:|---:|
| Read member map | 214.0 | 214.0 | 83.0 | 61.2% |
| Read invite map | 233.0 | 283.0 | 92.0 | 67.5% |
| Read published map | 301.0 | 295.0 | 97.0 | 67.1% |
| Notes members query body | 459.0 | 237.0 | 122.0 | 48.5% |
| Notes invites query body | 521.0 | 301.0 | 150.0 | 50.2% |
| Notes published query body | 689.0 | 450.0 | 274.0 | 39.1% |
| Read 65,536-entry map | 2,012.0 | 2,238.0 | 677.0 | 69.7% |
| Read 65,536-entry set | 2,091.0 | 1,690.0 | 595.0 | 64.8% |
| Read 128-entry member map | 4.0 | 4.0 | 4.0 | 0.0% |

**Input lifetime and downstream work**

| Workload (µs) | Previous review | New review | Less time |
|---|---:|---:|---:|
| 2,048 separately built seven-entry maps | 793.0 | 807.0 | -1.8% |
| 2,048 reads of a 32-entry map | 453.0 | 412.0 | 9.1% |
| Read and count the returned list | 271.0 | 139.0 | 48.7% |
| Read and jam the returned list | 2,091.0 | 1,992.0 | 4.7% |
| Read a freshly built 8,192-entry map | 202.0 | 189.0 | 6.4% |
| Build and read the map | 853.0 | 828.0 | 2.9% |

<a id="change-030e24f609"></a>

### Protected cue on the receiving road and reader specialization

**Multiple commits with a parser-only control.** For a protected cue of an 8,192-entry map, previous review took 572 µs, parser-only took 502 µs and the full receiving-road construction took 447 µs. The step from parser-only to full was 10.9%. A small valid protected message took 15 versus 16 µs.

- [030e24f609](https://github.com/yapishu/vere/commit/030e24f60944239fc4eb9528b43663a1839e146d) — noun: construct terminal protected cue results on the receiving road
- [6b1dea57d2](https://github.com/yapishu/vere/commit/6b1dea57d284c925e30d525f85d3ce938423de48) — noun: specialize the cue reader for each constructor and close cells inline

Stack parent before this group is [cc0ddf6b53](https://github.com/yapishu/vere/commit/cc0ddf6b5371203dc514b5ba63bd046fd913273a).

**Live Dojo**

| Workload | Develop µs | Previous review µs | Candidate µs | Less than review | Less than develop |
|---|---|---|---|---|---|
| Small valid message | 19 | 15 | 16 | -6.7% | 15.8% |
| Small invalid message | 17 | 15 | 15 | 0.0% | 11.8% |
| 8,192-entry map | 3,348 | 560 | 445 | 20.5% | 86.7% |
| 65,536-entry map | 44,431 | 4,715 | 3,703 | 21.5% | 91.7% |
| 65,536-item list | 15,289 | 1,436 | 1,106 | 23.0% | 92.8% |
| Hoon source syntax tree | 14,500 | 2,630 | 2,097 | 20.3% | 85.5% |
| Lull source syntax tree | 20,565 | 2,264 | 1,779 | 21.4% | 91.3% |

**Live Dojo**

| Workload | Develop µs | Previous review µs | Candidate µs | Less than review | Less than develop |
|---|---|---|---|---|---|
| Ordinary cue of map | 44,809 | 3,074 | 2,711 | 11.8% | 93.9% |
| Ordinary cue of list | 14,556 | 1,033 | 874 | 15.4% | 94.0% |
| Ordinary cue of Hoon syntax tree | 13,377 | 1,806 | 1,626 | 10.0% | 87.8% |
| Ordinary cue of Lull syntax tree | 19,611 | 1,544 | 1,366 | 11.5% | 93.0% |
| Return map entries | 3,092 | 1,520 | 1,594 | -4.9% | 48.4% |
| Return scalar list | 4,221 | 2,808 | 2,761 | 1.7% | 34.6% |
| Return record list | 3,154 | 2,128 | 2,125 | 0.1% | 32.6% |

**Live Dojo**

| King + worker after the last Dojo round | Develop | Previous review | Candidate |
|---|---|---|---|
| PSS, MiB | 236.0 | 210.2 | 211.2 |
| Anonymous PSS, MiB | 122.7 | 124.9 | 126.0 |

**Protected cue in microseconds per call**

| Protected workload | Previous review | Parser change alone | Parser and direct construction | Incremental saving from construction |
|---|---|---|---|---|
| 8,192-entry map | 572 | 502 | 447 | 10.9% |
| 65,536-entry map | 4,666 | 4,456 | 3,774 | 15.3% |
| 65,536-item list | 1,500 | 1,341 | 1,069 | 20.3% |
| Hoon source syntax tree | 2,756 | 2,582 | 2,210 | 14.4% |
| Lull source syntax tree | 2,388 | 2,229 | 2,010 | 9.8% |

<a id="change-d6eee3e8bb"></a>

### Scan plain JSON string spans and write the exact output atom

**Incremental.** Encoding the 27 documents separately fell from 5.590 to 4.215 ms, a 24.6% saving. The report includes small JSON primitives and ship memory alongside the corpus.

- [d6eee3e8bb](https://github.com/yapishu/vere/commit/d6eee3e8bb79a24ccfd270acd1395c4f2b8e9d87) — jets: scan plain JSON string spans and write the exact output atom

Stack parent before this change is [6b1dea57d2](https://github.com/yapishu/vere/commit/6b1dea57d284c925e30d525f85d3ce938423de48).

**Live gate timings**

| Workload | Develop ms | Previous review ms | New review ms | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| 27 documents, separate encodes | 7.835 | 5.590 | 4.215 | 24.6% | 46.2% |
| Tlon init | 3.292 | 1.964 | 1.425 | 27.4% | 56.7% |
| Groups init | 1.796 | 1.507 | 1.122 | 25.5% | 37.5% |
| Contacts directory | 0.550 | 0.446 | 0.378 | 15.4% | 31.4% |
| Notes OpenAPI | 0.215 | 0.159 | 0.141 | 11.4% | 34.8% |
| Channel posts | 0.171 | 0.111 | 0.100 | 9.9% | 41.3% |
| Activity init feeds | 0.076 | 0.045 | 0.044 | 3.3% | 42.1% |
| Pins | 0.008 | 0.008 | 0.007 | 12.5% | 12.5% |
| Decode and re-encode groups init | 4.337 | 2.622 | 2.522 | 3.8% | 41.8% |
| Two complete corpora in one array | 15.515 | 10.282 | 7.383 | 28.2% | 52.4% |
| Eight init documents in one array | 18.480 | 7.672 | 5.712 | 25.5% | 69.1% |
| Two init documents in one array | 5.043 | 2.405 | 1.851 | 23.0% | 63.3% |
| Sixteen groups init documents in one array | 18.593 | 10.828 | 8.387 | 22.5% | 54.9% |

**Live gate timings**

| Entry shape | Develop ms | Previous review ms | New review ms | Less time vs review | Less time vs develop |
|---|---:|---:|---:|---:|---:|
| boolean | 0.822 | 0.879 | 0.873 | 0.7% | -6.2% |
| empty-array | 0.740 | 0.761 | 0.770 | -1.2% | -4.1% |
| empty-object | 0.944 | 1.061 | 0.949 | 10.6% | -0.6% |
| nested | 2.456 | 2.505 | 2.377 | 5.1% | 3.2% |
| null | 0.983 | 0.992 | 0.912 | 8.0% | 7.2% |
| number | 0.883 | 0.973 | 0.887 | 8.8% | -0.5% |

**Memory and native controls**

| Measurement | Develop MiB | Previous review MiB | New review MiB |
|---|---:|---:|---:|
| before, Rss | 224.18 | 222.97 | 223.48 |
| before, Pss | 217.52 | 216.71 | 216.83 |
| before, Pss_Anon | 79.11 | 67.30 | 67.36 |
| after, Rss | 254.32 | 252.52 | 253.04 |
| after, Pss | 247.66 | 246.29 | 246.38 |
| after, Pss_Anon | 85.99 | 73.75 | 73.82 |

<a id="change-3421967e39"></a>

### Combine cell mugs directly from their two words

**Incremental.** Combining cell mugs directly cut hashing a fresh 100,000-item list by 29.9%. Hashing all 143 recorded events took 14.9% less time on the default loom.

- [3421967e39](https://github.com/yapishu/vere/commit/3421967e396930a4da3b8feae6cc14cb3d2e8b45) — noun: combine cell mugs directly from their two words

Stack parent before this change is [d6eee3e8bb](https://github.com/yapishu/vere/commit/d6eee3e8bb79a24ccfd270acd1395c4f2b8e9d87).

**Running ships**

| Workload | Develop ms | Previous review ms | New review ms | Less time vs previous review | Measured rounds |
|---|---:|---:|---:|---:|---:|
| Mug a fresh 100,000-item list | 2.118 | 2.063 | 1.446 | 29.9% | 14 |
| Mug 65,536 fresh three-field records | 5.365 | 3.987 | 2.889 | 27.5% | 14 |
| Mug the Hoon syntax tree | 2.304 | 2.209 | 1.839 | 16.7% | 14 |
| Mug the Lull syntax tree | 2.425 | 2.277 | 1.750 | 23.2% | 14 |
| Read cached records mug | 0.001 | 0.001 | 0.001 | 0.0% | 14 |
| Construct and mug 65,536 records | 15.319 | 12.459 | 11.430 | 8.3% | 14 |
| Call the memoized gate 40,000 times | 8.694 | 8.264 | 7.185 | 13.1% | 14 |
| Cue and mug 65,536 records | 62.524 | 6.514 | 5.322 | 18.3% | 14 |
| 20,000 successful map lookups, fresh pair keys | 10.969 | 7.771 | 7.699 | 0.9% | 12 |
| 20,000 unsuccessful map lookups, fresh pair keys | 10.950 | 7.864 | 7.840 | 0.3% | 12 |
| 20,000 successful map lookups, reused keys | 9.917 | 6.772 | 6.732 | 0.6% | 12 |
| Compile CSV library | 63.183 | 25.439 | 24.790 | 2.6% | 12 |

**Recorded events and memory**

| Loom and workload | Previous review ms | New review ms | Less time |
|---|---:|---:|---:|
| 32-bit, all 143 | 129.83 | 110.53 | 14.9% |
| 32-bit, without largest | 15.61 | 14.90 | 4.5% |
| 64-bit, all 143 | 165.73 | 138.47 | 16.4% |
| 64-bit, without largest | 17.76 | 16.58 | 6.7% |

**Recorded events and memory**

| Build | Before PSS MiB | Holding PSS MiB | Holding RSS MiB |
|---|---:|---:|---:|
| develop | 215.34 | 228.10 | 235.11 |
| review | 214.98 | 228.49 | 235.02 |
| candidate32-urbit | 214.97 | 228.49 | 234.91 |

<a id="change-4d116b0a7d"></a>

### Carry the mugged memo key from lookup to save

**Incremental.** Carrying the mugged memo key from lookup to save cut 20,000 distinct memoized additions from 5.099 to 4.139 ms. The full Hoon compile saved 1.0%.

- [4d116b0a7d](https://github.com/yapishu/vere/commit/4d116b0a7d62697eba2067bc4d38b44fa51748d0) — nock: carry the mugged memo key from lookup to save

Stack parent before this change is [3421967e39](https://github.com/yapishu/vere/commit/3421967e396930a4da3b8feae6cc14cb3d2e8b45).

**Running ships**

| Workload | Develop ms | Previous review ms | Candidate ms | Less time vs previous review |
|---|---:|---:|---:|---:|
| 20,000 distinct memoized additions | 6.096 | 5.099 | 4.139 | 18.8% |
| 20,000 pairs visited twice | 9.249 | 7.628 | 6.661 | 12.7% |
| One pair visited 40,000 times | 5.467 | 4.404 | 4.176 | 5.2% |
| 40,000 additions without a memo hint | 4.336 | 3.627 | 3.451 | 4.9% |
| Compile CSV library | 67.853 | 28.533 | 27.372 | 4.1% |

**Compiling and replaying**

| Workload | Develop ms | Previous review ms | Candidate ms | Less time vs previous review |
|---|---:|---:|---:|---:|
| Self-hosted Hoon compilation | 11509.325 | 4840.277 | 4791.655 | 1.0% |
| Lull compilation | 9328.094 | 4232.693 | 4211.748 | 0.5% |

**Mechanism and independent checks**

| Workload | Review ms | Carry key ms | Carry key and fill mugs ms |
|---|---:|---:|---:|
| 20,000 distinct memoized additions | 4.373 | 3.903 | 3.558 |
| 20,000 pairs visited twice | 6.714 | 6.207 | 5.672 |
| One pair visited 40,000 times | 4.127 | 3.939 | 3.689 |
| 40,000 additions without a memo hint | 3.119 | 3.095 | 3.020 |
| Compile CSV library | 23.460 | 23.593 | 23.375 |

<a id="change-16525ae06c"></a>

### Compose noun axes directly in the result words

**Incremental.** Direct axis composition cut the native random sample of 45,986 real replay calls by 16.0%. Building a fresh mixed path 12,000 steps long inside Dojo took 21.8% less.

- [16525ae06c](https://github.com/yapishu/vere/commit/16525ae06c4848a5d638c54694a3252f8a53aba4) — jets: compose noun axes directly in the result words

Stack parent before this change is [4d116b0a7d](https://github.com/yapishu/vere/commit/4d116b0a7d62697eba2067bc4d38b44fa51748d0).

**Recorded replay inputs**

| Recorded inputs | Sample size | Previous review ns | New review ns | Less time |
|---|---:|---:|---:|---:|
| Random sample of replay calls | 45,986 | 15.06 | 12.65 | 16.0% |
| Runs of 64 consecutive calls | 46,336 | 10.23 | 8.09 | 20.9% |
| Both inputs fit a 31-bit atom | 31,199 | 4.13 | 4.22 | -2.1% |
| Prefix over 64 bits plus one direction | 11,986 | 37.19 | 29.56 | 20.5% |
| Suffix over 64 bits (six calls) | 6 | 22.69 | 5.55 | 75.5% |

**Live Dojo**

| Workload | Develop ms | Previous review ms | New review ms | Less time |
|---|---:|---:|---:|---:|
| 12,000-step mixed path | 2.482 | 1.854 | 1.450 | 21.8% |
| 24,000 short joins | 2.504 | 1.911 | 1.875 | 1.8% |
| 24,000 wide prefixes plus one step | 3.199 | 2.813 | 2.495 | 11.3% |
| 24,000 one-step prefixes plus wide suffixes | 3.172 | 2.592 | 2.248 | 13.3% |
| Hoon compiler +tend | 1.740 | 1.258 | 1.087 | 13.7% |
| Ames +unroll on a spine | 1.744 | 1.560 | 1.486 | 4.7% |
| Ames +unroll on a balanced tree | 6.465 | 5.753 | 5.631 | 2.1% |
| Parse axis syntax with +ven | 4.694 | 2.429 | 2.346 | 3.4% |
| Compile a 384-field tuple test with +fish | 0.430 | 0.325 | 0.329 | -1.1% |
| Read and parse CSV library | 10.819 | 7.245 | 7.375 | -1.8% |
| Compile CSV library | 62.648 | 24.402 | 23.778 | 2.6% |
| Compile Hoon | 11182.963 | 4670.917 | 4655.440 | 0.3% |
| Compile Lull | 9086.584 | 3919.954 | 3966.437 | -1.2% |

<a id="change-de20d1d452"></a>

### Materialize field axes only when a name resolves

**Incremental.** Deferring field axes cut resolving all 384 names in the live test from 41.1695 to 0.6345 ms. Full Hoon compilation took 0.7% longer in this series.

- [de20d1d452](https://github.com/yapishu/vere/commit/de20d1d452fa57671c5725a8b22185f2f2034df7) — jets: materialize field axes only when a name resolves

Stack parent before this change is [16525ae06c](https://github.com/yapishu/vere/commit/16525ae06c4848a5d638c54694a3252f8a53aba4).

**Compile and execute Hoon source**

| Fields selected | Develop ms | Previous review ms | New review ms | Less time |
|---|---:|---:|---:|---:|
| 12 | 0.1320 | 0.0460 | 0.0440 | 4.3% |
| 96 | 4.0080 | 2.6460 | 0.2650 | 90.0% |
| 384 | 60.9470 | 41.7130 | 1.3960 | 96.7% |

**Named lookup on a live ship**

| Lookup workload | Develop ms | Previous review ms | New review ms | Less time |
|---|---:|---:|---:|---:|
| All 384 fields | 57.6995 | 41.1695 | 0.6345 | 98.5% |
| 384 absent names | 118.5295 | 83.8490 | 1.1500 | 98.6% |
| All 384 fields over a core | 58.2550 | 40.4690 | 0.6455 | 98.4% |
| 13 underlying chapter arms | 3.9700 | 2.7585 | 0.0325 | 98.8% |
| 32 distinct underlying door arms | 9.6435 | 6.5055 | 0.0660 | 99.0% |
| First field repeated 384 times | 0.4250 | 0.0825 | 0.0810 | 1.8% |

**Whole compilers and replay**

| Compile | Develop ms | Previous review ms | New review ms | Less time |
|---|---:|---:|---:|---:|
| Hoon | 11148.2475 | 4625.1545 | 4655.6700 | -0.7% |
| Lull | 8712.0305 | 4083.0960 | 3979.8545 | 2.5% |

<a id="change-3ba5984dea"></a>

### Move transient memo lookups past cheap decisions

**Incremental.** Moving transient memo lookups past cheap decisions cut 4,096 small distinct types through +bran from 6.088 to 4.389 ms. The source uses signed change in elapsed time, where negative means faster.

- [3ba5984dea](https://github.com/yapishu/vere/commit/3ba5984dea65c33f29384f2e034d23dd48a923dc) — nock: move transient memo lookups past cheap decisions

Stack parent before this change is [de20d1d452](https://github.com/yapishu/vere/commit/de20d1d452fa57671c5725a8b22185f2f2034df7).

**Live Dojo times in milliseconds**

| Case | Upstream develop | Prior review | Candidate | Time change vs prior review |
|---|---:|---:|---:|---:|
| 4,096 distinct small types through +bran:ut | 9.107 | 6.088 | 4.389 | -27.9% |
| 128 types with the Zuse type as their tail through +bran:ut | 0.261 | 0.181 | 0.156 | -13.8% |
| 4,096 cheap arms | 0.774 | 0.522 | 0.105 | -79.9% |
| 4,096 mixed cheap/expensive arms | 1.004 | 0.706 | 0.493 | -30.2% |
| 4,096 repeated cheap arms | 0.566 | 0.407 | 0.100 | -75.4% |
| 4,096 repeated expensive arms | 0.590 | 0.454 | 0.464 | +2.2% |
| 12,000 eight-cell constructions, distinct inputs | — | 2.192 | 0.623 | -71.6% |
| 12,000 eight-cell constructions, repeated input | — | 1.143 | 0.607 | -46.9% |
| 18-way switch across all tags | — | 1.668 | 1.680 | +0.7% |
| 18-way switch, repeated expensive last arm | — | 1.187 | 1.181 | -0.5% |
| 18-way switch, distinct expensive last-arm inputs | — | 2.602 | 2.616 | +0.5% |
| Ship-name formatting, distinct | 36.038 | 27.006 | 27.067 | +0.2% |
| Ship-name formatting, repeated | 13.500 | 10.441 | 10.544 | +1.0% |
| Date formatting, repeated | 17.609 | 13.821 | 13.982 | +1.2% |
| CSV parsing | 8.088 | 5.452 | 5.500 | +0.9% |
| Self-hosted Hoon compilation | 11046.208 | 4822.872 | 4711.314 | -2.3% |
| Prelude compilation | 8660.770 | 4049.722 | 4161.712 | +2.8% |

**Fake-ship replay**

| Bootstrap through event 143 | Trials | Wall s | User CPU s | Peak RSS MiB |
|---|---:|---:|---:|---:|
| develop | 1 | 329.56 | 326.46 | 1145.16 |
| review | 3 | 114.21 | 110.73 | 835.38 |
| candidate32-urbit | 3 | 116.22 | 112.71 | 835.61 |

<a id="change-cdff69c001"></a>

### Reclaim transient memo entries in groups

**Incremental.** Reclaiming transient memo entries in groups cut Hoon time by 8.6% and Prelude by 11.8%. Same-core median cold replay saved 7.1%. Two alternating pairs gave 2.9%. Peak replay RSS was essentially level.

- [cdff69c001](https://github.com/yapishu/vere/commit/cdff69c0015084d46b442f962ed77876092b98dc) — noun: reclaim transient memo entries in groups

Stack parent before this change is [3ba5984dea](https://github.com/yapishu/vere/commit/3ba5984dea65c33f29384f2e034d23dd48a923dc).

**Reclaiming transient memo entries on a fake ~zod**

| Workload | Upstream develop | Previous review | New review | Reduction vs previous review |
|---|---:|---:|---:|---:|
| All outer +bran calls in cold replay, thread CPU | — | 17.59 s | 12.46 s | 29.1% |
| 36 matched outer +bran calls, thread CPU | — | 15.61 s | 10.92 s | 30.1% |
| Hoon compilation | 10.98 s | 4.63 s | 4.23 s | 8.6% |
| Prelude compilation | 8.64 s | 4.05 s | 3.57 s | 11.8% |
| Cold replay through event 143, same-core median | 311.73 s | 114.27 s | 106.17 s | 7.1% |
| Cold replay through event 143, signed three-way | 311.73 s | 114.27 s | 102.71 s | 10.1% |
| Cold replay through event 143, two alternating pairs | — | 112.06 s | 108.85 s | 2.9% |
| Cold replay peak RSS, signed three-way | 1145.10 MiB | 835.48 MiB | 835.41 MiB | 0.0% |

<a id="change-e833fce569"></a>

### Use memo dependencies to set CLOCK insertion priority

**Incremental.** Changing CLOCK insertion priority cut Prelude by 21.2% and cold replay by 2.6%. Hoon took 1.9% longer and short checkpoint replay took 3.3% longer.

- [e833fce569](https://github.com/yapishu/vere/commit/e833fce56986cbf6d7f280ec8b984ec33f2d865b) — noun: use memo dependencies to set CLOCK insertion priority

Stack parent before this change is [cdff69c001](https://github.com/yapishu/vere/commit/cdff69c0015084d46b442f962ed77876092b98dc).

**Memo insertion priority on a Kelvin 135 fake ~zod**

| Workload | Develop | Previous review | Candidate | Less time vs review | Peak RSS on review → candidate |
|---|---:|---:|---:|---:|---:|
| Compile Prelude | 9.631 s | 3.838 s | 3.026 s | +21.2% | 226.7 → 228.3 MiB |
| Compile Hoon | 12.195 s | 4.614 s | 4.701 s | -1.9% | 216.4 → 216.8 MiB |
| Compile Zuse | 3.750 s | 1.620 s | 1.591 s | +1.8% | 225.5 → 227.4 MiB |
| Compile Arvo | 0.657 s | 0.322 s | 0.320 s | +0.6% | 211.9 → 211.8 MiB |
| Compile the CSV library | 0.057 s | 0.022 s | 0.022 s | -0.7% | 213.5 → 213.3 MiB |
| Cold replay through event 143 | 323.430 s | 112.785 s | 109.800 s | +2.6% | 835.4 → 835.2 MiB |
| Replay events 233–249 | 2.765 s | 1.800 s | 1.860 s | -3.3% | 241.8 → 241.7 MiB |

<a id="change-4f095fdad7"></a>

### Grow packed hash trie nodes in place

**Incremental.** Growing packed hash-trie nodes in place cut the 6,000-item regular-edit diff by 10.9%. Full Prelude compilation saved 0.9%.

- [4f095fdad7](https://github.com/yapishu/vere/commit/4f095fdad7171b3cdb5aff18bc7c081fe8109778) — noun: grow packed hash trie nodes in place

Stack parent before this change is [e833fce569](https://github.com/yapishu/vere/commit/e833fce56986cbf6d7f280ec8b984ec33f2d865b).

**Recorded ship workloads**

| Workload | Develop | Previous review | Candidate | Less time vs previous review | Peak RSS in MiB, review → candidate |
|---|---:|---:|---:|---:|---:|
| Compile Prelude | 10.287 s | 2.952 s | 2.926 s | +0.9% | 228.3 → 228.5 |
| Compile Hoon | 12.896 s | 4.531 s | 4.526 s | +0.1% | 216.8 → 216.9 |
| Compile Zuse | 4.102 s | 1.617 s | 1.600 s | +1.1% | 227.4 → 227.5 |
| Compile Arvo | 0.709 s | 0.320 s | 0.319 s | +0.3% | 211.9 → 212.1 |
| Compile the CSV library | 0.062 s | 0.021 s | 0.021 s | +0.3% | 213.3 → 213.6 |
| Replay events 233–249 | 2.090 s | 1.185 s | 1.190 s | -0.4% | 241.7 → 241.7 |
| Cold replay through 143 | 335.670 s | 108.235 s | 107.560 s | +0.6% | 835.2 → 835.5 |

**Longest common subsequence inside Dojo**

| Two input lists | Develop | Previous review | Candidate | Less time vs previous review |
|---|---:|---:|---:|---:|
| 6,000 distinct IDs, every 37th changed | 7.755 ms | 0.699 ms | 0.623 ms | +10.9% |
| 6,000 distinct IDs, every 37th changed (second boot) | 7.899 ms | 0.709 ms | 0.616 ms | +13.1% |
| 30,000 distinct IDs, every 37th changed | 51.264 ms | 4.104 ms | 3.219 ms | +21.6% |
| 30,000 distinct IDs, every 37th changed (second boot) | 51.144 ms | 4.048 ms | 3.277 ms | +19.0% |
| 6,000 IDs repeating over 17 and 23 values | 28.453 ms | 4.266 ms | 4.213 ms | +1.2% |
| One line deleted from the ship’s Clay source | 11.188 ms | 2.047 ms | 1.942 ms | +5.1% |

**Cache operations and Nock**

| Workload | Previous review | Candidate | Less time |
|---|---:|---:|---:|
| Fill a 512-entry table | 0.029 ms | 0.027 ms | +6.1% |
| Insert/evict 65,536 keys in a 512-entry table | 6.596 ms | 5.893 ms | +10.7% |
| Fill a 16,384-entry table | 1.292 ms | 0.970 ms | +24.9% |
| Insert/evict 131,072 keys in a 16,384-entry table | 19.260 ms | 15.906 ms | +17.4% |
| Fill a 200,000-entry table | 20.859 ms | 15.460 ms | +25.9% |
| Insert/evict 400,000 keys in a 200,000-entry table | 100.862 ms | 84.419 ms | +16.3% |
| Eval a Nock memo with 1 increment | 47.090 ms | 48.634 ms | -3.3% |
| Eval a Nock memo with 512 increments | 96.512 ms | 88.579 ms | +8.2% |
| LCS of two revisions of /sys/arvo | 0.494 ms | 0.471 ms | +4.6% |
| LCS of two revisions of /sys/lull | 1.785 ms | 1.733 ms | +2.9% |
| LCS of 6,000 mostly equal unique IDs | 0.799 ms | 0.695 ms | +13.0% |
| LCS of overlapping, repeating lists | 0.476 ms | 0.485 ms | -1.9% |
| LCS of disjoint, repeating lists | 0.295 ms | 0.287 ms | +2.5% |

<a id="change-d5f8811878"></a>

### Find canonical loss along bounded edit frontiers

**Incremental.** A bounded edit frontier cut the native corpus of 30 core source revisions by 89.5%. The live one-line Clay subsequence fell from 1.982 to 0.071 ms. A 6,000-ID test with regularly spaced changes took 0.6% longer.

- [d5f8811878](https://github.com/yapishu/vere/commit/d5f88118788c2856a452fe81ed2c5bf636550a29) — jets: find canonical loss along bounded edit frontiers

Stack parent before this change is [4f095fdad7](https://github.com/yapishu/vere/commit/4f095fdad7171b3cdb5aff18bc7c081fe8109778).

**Inside Dojo**

| Workload | Develop, ms | Previous review, ms | Candidate, ms | Less time vs review |
|---|---:|---:|---:|---:|
| 6,000 IDs, every 37th replaced | 7.737 | 0.612 | 0.616 | -0.6% |
| 30,000 IDs, every 37th replaced | 51.459 | 3.216 | 3.216 | -0.0% |
| Clay source, delete one line, LCS | 11.028 | 1.965 | 0.066 | +96.7% |
| Clay source, move one block, LCS | 11.027 | 1.970 | 0.079 | +96.0% |
| Complete %txt patch, delete one line | 13.883 | 3.811 | 1.867 | +51.0% |
| Complete %txt patch, move one block | 14.059 | 3.779 | 1.891 | +50.0% |

**Git source revisions**

| Workload | Develop, ms, sum | Previous review, ms, sum | Candidate, ms, sum | Less time vs review |
|---|---:|---:|---:|---:|
| 30 revisions of Arvo, Clay, Hoon, Lull and Zuse | 637.923 | 117.924 | 12.387 | +89.5% |
| 30 revisions of six other vanes | 402.219 | 77.228 | 4.141 | +94.6% |
| 30 held-out application and library revisions | 38.280 | 5.038 | 2.389 | +52.6% |

**Memory under a single replacement in two separately allocated lists of distinct atoms**

| IDs | Develop peak MiB | Previous review peak MiB | Candidate peak MiB |
|---:|---:|---:|---:|
| 6,000 | 2.85 | 2.59 | 2.08 |
| 30,000 | 7.46 | 5.02 | 3.00 |
| 160,000 | 32.41 | 18.05 | 8.00 |

**One-line patch stages measured in their own Dojo calls**

| Workload | Develop, ms | Previous review, ms | Candidate, ms | Less time vs review |
|---|---:|---:|---:|---:|
| lcs-only | 11.099 | 1.982 | 0.071 | +96.4% |
| construct-with-known-lcs | 2.716 | 1.913 | 1.857 | +3.0% |
| apply-precomputed-patch | 0.220 | 0.192 | 0.202 | -4.9% |
| end-to-end-construction | 14.017 | 3.885 | 1.895 | +51.2% |

<a id="change-c45cfd8d75"></a>

### List validation and position indexes for +loss

**Multiple commits.** Counting both input spines and indexing occurrence chains by position together reduced live +loss on 30 adjacent app revisions from 1.744 to 1.382 ms. The complete Clay text diff took 8.861 versus 8.435 ms. On 160,000 mostly distinct items peak process RSS fell from 17.88 to 16.59 MiB.

- [c45cfd8d75](https://github.com/yapishu/vere/commit/c45cfd8d752db1a63486c055eb7068f19452e218) — jets: count both loss inputs while validating their spines
- [136deb1539](https://github.com/yapishu/vere/commit/136deb15399dc0a52024ab31b00cb98ae9968362) — jets: index loss occurrence chains by integer position

Stack parent before this group is [d5f8811878](https://github.com/yapishu/vere/commit/d5f88118788c2856a452fe81ed2c5bf636550a29).

**Inside a live ship**

| Workload | Develop, ms | Previous review, ms | Signed candidate, ms | Less vs review |
|---|---:|---:|---:|---:|
| 30 adjacent application revisions, +loss | 23.369 | 1.744 | 1.382 | +20.8% |
| Same 30 revisions, complete Clay %txt diff | 33.404 | 8.861 | 8.435 | +4.8% |
| 19 wider application/library revision pairs, +loss | 16.501 | 1.700 | 1.381 | +18.8% |
| Same 19 pairs, complete Clay %txt diff | 24.720 | 7.356 | 6.965 | +5.3% |
| 6,000 distinct IDs with regular replacements | 7.932 | 0.633 | 0.401 | +36.7% |
| 30,000 distinct IDs with regular replacements | 55.181 | 3.312 | 2.180 | +34.2% |
| Clay source with one line deleted, +loss | 11.552 | 0.072 | 0.044 | +38.9% |
| Clay source with adjacent blocks swapped, +loss | 11.788 | 0.081 | 0.060 | +25.9% |
| Clay one-line edit, complete text-patch expression | 14.354 | 1.940 | 1.905 | +1.8% |
| Clay block move, complete text-patch expression | 14.432 | 1.970 | 1.925 | +2.3% |
| Two disjoint 6,000-item lists | 7.987 | 0.496 | 0.296 | +40.4% |
| 6,000 items drawn from two small alphabets | 174.457 | 5.103 | 4.994 | +2.1% |
| 1,000 separate four-item diffs | 0.852 | 0.431 | 0.312 | +27.6% |

**Native source-file corpus**

| Workload | Develop, ms | Previous review, ms | Signed candidate, ms | Less vs review |
|---|---:|---:|---:|---:|
| 30 core source revisions | 1,049.697 | 20.279 | 18.272 | +9.9% |
| 30 vane revisions | 630.544 | 5.831 | 5.753 | +1.3% |
| 30 application/library revisions | 60.196 | 3.853 | 3.295 | +14.5% |
| 19 wider application/library pairs | 45.184 | 3.917 | 3.279 | +16.3% |
| 19 additional application/library revisions | 9.733 | 0.493 | 0.382 | +22.6% |

**Memory**

| Workload | Develop, MiB | Previous review, MiB | Signed candidate, MiB | Less vs review |
|---|---:|---:|---:|---:|
| Disjoint, eight distinct values per side, 160000 | 9.61 | 8.13 | 8.08 | +0.6% |
| Disjoint, eight distinct values per side, 30000 | 3.10 | 3.13 | 3.08 | +1.6% |
| Disjoint, eight distinct values per side, 6000 | 1.90 | 2.20 | 2.16 | +2.1% |
| Mostly distinct, 160000 | 31.89 | 17.88 | 16.59 | +7.2% |
| Mostly distinct, 30000 | 7.28 | 4.99 | 4.82 | +3.3% |
| Mostly distinct, 6000 | 2.73 | 2.59 | 2.45 | +5.4% |

**Memory**

| Workload | Develop, MiB PSS | Previous review, MiB PSS | Signed candidate, MiB PSS | Less vs review |
|---|---:|---:|---:|---:|
| Resident ships after the 49 patch pairs, first boot | 287.48 | 286.52 | 287.27 | -0.3% |
| Resident ships after the 49 patch pairs, second boot | 285.20 | 284.79 | 285.26 | -0.2% |
| Resident ships after the shape tests, first boot | 191.95 | 177.75 | 178.00 | -0.1% |
| Resident ships after the shape tests, second boot | 191.64 | 178.21 | 177.98 | +0.1% |

**Compiler and replay**

| Workload | Develop, s | Previous review, s | Signed candidate, s | Less vs review |
|---|---:|---:|---:|---:|
| Compile Prelude | 9.728 | 2.909 | 3.016 | -3.7% |
| Compile Hoon | 12.720 | 4.946 | 4.717 | +4.6% |
| Compile Zuse | 4.045 | 1.538 | 1.563 | -1.6% |
| Checkpoint replay through event 249 | 1.810 | 1.270 | 1.270 | +0.0% |
| Cold replay through event 143 | 331.210 | 112.890 | 114.060 | -1.0% |

<a id="change-56b5327a55"></a>

### Reuse private cores across prepared native gate calls

A list jet such as `+sort`, `+roll` or `+turn` can prepare its gate once. When that gate calls a native jet, Vere reuses the two cells holding the battery, sample and context while it owns both cells exclusively. A jet that retains either cell keeps its ordinary noun, and the next call gets a fresh core. Each call evaluates the jet with the current sample.

- [56b5327a55](https://github.com/yapishu/vere/commit/56b5327a5511c2087cdc8783dc5ae9b242686f6b) — jets: reuse private cores across prepared native calls

**Live Kelvin 135 Dojo.** Each column gives the medians from two independent fake-`~zod` boots, in order. Each boot has one warm-up and 13 timed rounds per executable. All three builds take turns on the same core. The timer covers the list operation. After each evaluation the driver checks the SHA-256 of the ordered jammed result.

| Workload | Develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b), ms | Previous review [136deb1539](https://github.com/yapishu/vere/commit/136deb15399dc0a52024ab31b00cb98ae9968362), ms | Review [56b5327a55](https://github.com/yapishu/vere/commit/56b5327a5511c2087cdc8783dc5ae9b242686f6b), ms | Less time vs previous review |
|---|---:|---:|---:|---:|
| Sort 8,192 atoms with `+lth` | 2.470 / 2.434 | 2.534 / 2.440 | 1.935 / 1.892 | 23.6% / 22.5% |
| Sum the Lull source byte tape with `+roll` and `+add` | 3.316 / 3.049 | 3.473 / 3.224 | 2.507 / 2.330 | 27.8% / 27.7% |
| Hash each Lull source line with `+mug` | 0.240 / 0.194 | 0.211 / 0.195 | 0.170 / 0.156 | 19.4% / 20.0% |
| Join 45,986 sampled axis pairs with `+peg` | 2.300 / 2.117 | 2.204 / 2.131 | 1.939 / 2.110 | 12.0% / 1.0% |
| Join 46,336 axis pairs from consecutive runs with `+peg` | 1.787 / 1.895 | 2.055 / 1.735 | 1.495 / 1.505 | 27.3% / 13.3% |
| Compare the 45,986 pairs with `+gth` | 1.553 / 1.247 | 1.848 / 1.388 | 1.198 / 1.193 | 35.2% / 14.0% |
| Add the 45,986 pairs with `+add` | 2.093 / 1.843 | 2.336 / 2.094 | 1.842 / 2.020 | 21.1% / 3.5% |
| Read warm mugs for the 45,986 pairs | 1.537 / 1.389 | 1.389 / 1.281 | 1.217 / 1.030 | 12.4% / 19.6% |
| Join sampled pairs through a Hoon wrapper around `+peg` | 6.214 / 5.834 | 5.588 / 4.970 | 4.958 / 4.706 | 11.3% / 5.3% |
| Join consecutive pairs through the same wrapper | 5.868 / 5.517 | 4.514 / 4.532 | 4.484 / 4.372 | 0.7% / 3.5% |

The sort input is `(turn (gulf 1 8.192) mug)`. The fold and line workloads use the running ship’s Lull source. The axis pairs come from the event-143 cold replay, sampled both uniformly and in consecutive runs. All 92,322 axis joins match an independent integer calculation. The last two rows use an interpreted wrapper and give a control for variation between boots.

**Memory.** At the end of the two runs, combined king and worker PSS measured 285.40 / 287.17 MiB on develop, 242.07 / 242.51 MiB on the preceding review, and 244.79 / 244.53 MiB on this commit.

**Replay.** Four cold-replay pairs through event 143, with the two builds exchanging cores, took a median 112.35 s on the preceding review and 112.62 s with core reuse. Peak RSS measured 835.35 and 835.34 MiB respectively. The comparison used a pre-commit build of the same runtime change. A separate instrumented run counted 74,630 native calls among 33,874,137 prepared calls during cold replay (0.22%), and 79 among 1,104,362 during Hoon compilation.

On a checkpoint replay of events 144–153, nine timed pairs against develop took 1.913 s versus 1.311 s for the whole command (31.5% less), with peak RSS of 247.04 versus 221.25 MiB. A separate nine-pair comparison against the preceding review took 1.240 s versus 1.305 s (5.2% longer), with peak RSS of 221.37 versus 221.25 MiB. Each binary had a warm-up on a disposable copy of the same fake ship. These wall times exclude the first-open version roll.

**Compilers.** Each build replays the same recorded Dojo evaluation from a copy of the same checkpoint, rotating build order on one core. The table gives the median evaluation time after a warm-up and three timed runs per build.

| Workload | Develop, s | Previous review, s | Review, s | Change vs previous review |
|---|---:|---:|---:|---:|
| Compile Hoon | 11.419 | 4.222 | 4.405 | 4.3% longer |
| Compile Lull | 8.967 | 2.705 | 2.710 | 0.2% longer |
| Compile Zuse | 3.612 | 1.480 | 1.465 | 1.1% less |

**Correctness.** Eight native test executables pass on both loom widths, including tests for a jet that retains the core, payload or sample and a jet that punts to Nock. Develop also opens a checkpoint saved by the signed build at event 294 and replays event 295. On each loom width the replay audit matches develop’s canonical byte lengths and SHA-256 hashes for the bootstrap core, 138 cold-replay products and 17 checkpoint products (33.28 GB per width). The audited noun library and the signed build’s noun library differ only in debug metadata and assertion source line numbers.

<a id="change-52bac63838"></a>

### Delete keys from persistent maps and sets

When the key is absent, `(~(del by m) key)` and `(~(del in s) key)` return the original root. On a hit, the jet joins the two child treaps by priority and copies the ancestors whose child changes. A single stack holds both search and join paths. The measurements compare this commit with develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) and the preceding review [be2f5d242a](https://github.com/yapishu/vere/commit/be2f5d242a05dca1d1dfaaab9bf53b039db2b5f2) (runtime [56b5327a55](https://github.com/yapishu/vere/commit/56b5327a5511c2087cdc8783dc5ae9b242686f6b)).

- [52bac63838](https://github.com/yapishu/vere/commit/52bac63838d4036cc0793f2837f7f126a980a2f2) — jets: rebuild only the treap path changed by deletion

**Calls from cold replay.** A Kelvin 135 fake `~zod` replay through event 143 makes 2,011 nonempty map deletions. The key is absent 1,014 times. Both set deletions find their key. The sample below comprises 50 input trees, keys and expected results captured by call position. Each live Dojo batch evaluates the indicated group 64 times. The timer covers the Hoon operation, including its list traversal. Each timed result matches develop by SHA-256 of the complete jammed noun. Each pair of figures gives the medians for two independent boots, with one warm-up and 11 timed trials per build on each boot.

| Calls per live batch | Develop, µs | Previous review, µs | Review, µs | Less time vs previous review |
|---|---:|---:|---:|---:|
| 26 absent map keys × 64 | 623 / 618 | 587 / 575 | 328 / 324 | 44.1% / 43.7% |
| 22 present map keys × 64 | 523 / 508 | 489 / 483 | 346 / 350 | 29.2% / 27.5% |
| 2 present set members × 64 | 48 / 48 | 37 / 37 | 35 / 35 | 5.4% / 5.4% |

An isolated native run measures the same 26 misses at 495 → 47 ns per call on the 32-bit loom and 440 → 46 ns on the 64-bit loom. The 24 hits take 414 → 366 ns and 373 → 310 ns respectively. Each median covers 12 timed trials after warm-up, alternating the two implementations in the same binary.

**Removal of versioned files.** Starting at Arvo `5a187feded` and Vere `baf98ea9c3`, take the 24 most recent first-parent revisions in each repository with deletions under `pkg/arvo/` or `pkg/`, respectively. Count renames as deletion and addition. Build a set of file paths and a map from path to Git object ID using the parent tree. Apply each revision’s deletions in Git order, then repeat them against the remaining collection. Both implementations produce the exact canonical jam of a collection rebuilt independently from the surviving paths.

The live runs use the largest removal in each corpus. Arvo `3ce1c00105` removes 294 of 688 paths. Vere `b339b5067a` removes 160 of 452. The three builds rotate on one core. Each column shows the medians from two independent boots, each with one warm-up and 11 timed trials. Every timed output has the same digest across builds and boots.

| Live Dojo batch | Develop, µs | Previous review, µs | Review, µs | Less time vs previous review |
|---|---:|---:|---:|---:|
| Arvo, map, present | 218 / 223 | 203 / 192 | 167 / 189 | 17.7% / 1.6% |
| Arvo, set, present | 210 / 216 | 180 / 185 | 161 / 155 | 10.6% / 16.2% |
| Arvo, map, already absent | 203 / 203 | 168 / 167 | 99 / 97 | 41.1% / 41.9% |
| Arvo, set, already absent | 189 / 184 | 168 / 166 | 94 / 89 | 44.0% / 46.4% |
| Vere, map, present | 128 / 122 | 116 / 118 | 110 / 101 | 5.2% / 14.4% |
| Vere, set, present | 124 / 117 | 111 / 104 | 99 / 101 | 10.8% / 2.9% |
| Vere, map, already absent | 106 / 110 | 105 / 112 | 72 / 63 | 31.4% / 43.8% |
| Vere, set, already absent | 106 / 102 | 102 / 113 | 59 / 60 | 42.2% / 46.9% |

Each native sweep covers all 24 revisions in one repository, totaling 478 file deletions for Arvo and 328 for Vere. The old and new deletion functions run in the same binary. Each trial averages 45 sweeps, with alternating execution order, one warm-up and nine measured trials.

| Native sweep | 32-bit loom, previous → review, µs | Less time | 64-bit loom, previous → review, µs | Less time |
|---|---:|---:|---:|---:|
| Arvo, map, present | 303.4 → 266.6 | 12.1% | 309.2 → 269.5 | 12.8% |
| Arvo, set, present | 310.6 → 261.1 | 15.9% | 312.0 → 263.2 | 15.6% |
| Arvo, map, already absent | 283.4 → 28.8 | 89.9% | 283.5 → 28.8 | 89.9% |
| Arvo, set, already absent | 291.1 → 26.1 | 91.0% | 290.5 → 26.4 | 90.9% |
| Vere, map, present | 199.8 → 177.4 | 11.2% | 181.3 → 160.0 | 11.8% |
| Vere, set, present | 207.3 → 170.3 | 17.8% | 187.2 → 155.3 | 17.1% |
| Vere, map, already absent | 180.3 → 17.5 | 90.3% | 166.9 → 16.5 | 90.1% |
| Vere, set, already absent | 187.5 → 16.3 | 91.3% | 171.1 → 15.0 | 91.2% |

**Memory.** All 806 repeated deletions return their input root for both maps and sets. For each collection type, the sum of newly reachable cells across those calls falls from 17,650 to zero. Successful removals produce 16,528 newly reachable cells on either implementation. These are per-call counts of cells reachable only from the output. Combined king and worker PSS after the two file-history runs is 277.88 / 276.84 MiB on develop, 216.88 / 216.35 MiB on the preceding review, 216.51 / 217.14 MiB on this commit.

**Whole-ship controls.** Four pairs of cold replays exchange physical cores on successive runs. Median wall time is 109.065 s on the preceding review and 109.895 s on this commit (0.8% longer). The range across the four trials is 105.13–119.04 s and 106.26–113.61 s respectively. Peak RSS is 835.49 and 835.28 MiB. Other workloads run concurrently on separate cores.

Nine pairs of checkpoint replays over events 144–153 measure 1.308 → 1.399 s wall time against the preceding review (6.9% longer) and 1.812 → 1.312 s against develop (27.6% less) in a separate series. Each binary has a warm-up on a disposable copy before timing. The three compiler controls below and checkpoint events 233–249 make zero calls to either deletion jet. Compiler times are medians of three measured evaluations per build after warm-up.

| Compiler | Develop, s | Previous review, s | Review, s |
|---|---:|---:|---:|
| Hoon | 12.425 | 4.909 | 4.874 |
| Lull | 9.329 | 3.007 | 3.032 |
| Zuse | 3.763 | 1.540 | 1.563 |

**Correctness.** Eight native test suites pass on each loom width. Differential tests against the original implementation match all 26,553 successful products and 13,055 exits per width, including malformed trees and structurally unequal keys with the same mug. On each width the bootstrap core, 138 cold-replay products and 17 checkpoint products match develop in canonical length and SHA-256 (33,279,069,693 bytes per width). Develop opens a checkpoint saved by this build at event 294 and replays event 295.

<a id="change-0aebc87353"></a>

### Pass treap partitions directly through difference

For `(~(dif by a) b)` and `(~(dif in a) b)`, a matching root key exposes the two child trees directly. A split below the root hands its two results to the recursive calls separately. A sole surviving branch becomes the result. The public `+bif` gate uses the same search and returns its ordinary pair. The comparison uses develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) and the preceding review [76be11f6aa](https://github.com/yapishu/vere/commit/76be11f6aaa37a8cbb7e9efa371a54202c2dfe3d) (runtime [52bac63838](https://github.com/yapishu/vere/commit/52bac63838d4036cc0793f2837f7f126a980a2f2)).

- [0aebc87353](https://github.com/yapishu/vere/commit/0aebc873537ea5dc79c04a734e902550c88f9a17) — jets: pass treap partitions directly through difference

**Complete file revisions in a live Dojo.** Use the parent and child Git trees for Arvo `3ce1c00105` under `pkg/arvo/` and Vere `b339b5067a` under `pkg/`. A set holds file paths as lists of components. A map associates each path with its Git object ID. Each batch takes the indicated difference 32 times. The driver independently checks the complete result against Git, including the values on the surviving keys. SHA-256 over each ordered batch of jammed results agrees across all three builds. The table gives medians in µs from two independent Kelvin 135 fake-`~zod` boots. Each boot has one warm-up and 11 timed rounds per build in rotating order on the same core.

| 32 differences | Develop, µs | Previous review, µs | Review, µs | Less time vs previous review |
|---|---:|---:|---:|---:|
| Arvo, map, removals | 1301 / 1352 | 1170 / 1265 | 961 / 1016 | 17.9% / 19.7% |
| Arvo, map, additions | 1198 / 1256 | 858 / 873 | 680 / 679 | 20.7% / 22.2% |
| Arvo, set, removals | 1245 / 1213 | 1192 / 1187 | 974 / 969 | 18.3% / 18.4% |
| Arvo, set, additions | 1057 / 1102 | 890 / 891 | 608 / 623 | 31.7% / 30.1% |
| Vere, map, removals | 845 / 854 | 747 / 749 | 636 / 638 | 14.9% / 14.8% |
| Vere, map, additions | 806 / 798 | 603 / 598 | 453 / 449 | 24.9% / 24.9% |
| Vere, set, removals | 770 / 786 | 794 / 751 | 618 / 625 | 22.2% / 16.8% |
| Vere, set, additions | 714 / 744 | 583 / 603 | 434 / 452 | 25.6% / 25.0% |

**Native file-history sweeps.** Take the 24 most recent first-parent commits with deletions under each source prefix, starting at Arvo `5a187feded` and Vere `baf98ea9c3`, with rename detection off. Construct the complete parent and child collections independently. Both directions match the canonical jam of the paths computed by literal filename comparison. Times are µs per sweep of 24 revision pairs. Both loom widths take turns on the same core after replay and compilation finish. Each median covers nine timed trials after warm-up, averaging 18 sweeps per trial and alternating the old and new functions.

| Native sweep | 32-bit previous → review, µs | Less time | 64-bit previous → review, µs | Less time |
|---|---:|---:|---:|---:|
| Arvo, map, removals | 496.9 → 436.6 | 12.1% | 559.4 → 493.4 | 11.8% |
| Arvo, map, additions | 490.8 → 422.1 | 14.0% | 547.3 → 477.3 | 12.8% |
| Arvo, set, removals | 484.1 → 418.1 | 13.6% | 523.6 → 468.0 | 10.6% |
| Arvo, set, additions | 478.8 → 404.8 | 15.5% | 518.1 → 454.3 | 12.3% |
| Vere, map, removals | 334.7 → 287.5 | 14.1% | 369.9 → 319.6 | 13.6% |
| Vere, map, additions | 328.3 → 278.4 | 15.2% | 360.6 → 312.1 | 13.4% |
| Vere, set, removals | 330.4 → 277.2 | 16.1% | 352.0 → 306.7 | 12.9% |
| Vere, set, additions | 323.5 → 271.5 | 16.1% | 343.1 → 295.4 | 13.9% |

Across both directions and all 48 revisions, the preceding difference implementation allocates 3,263 intermediate partition-pair cells for maps and the same number for sets. This commit allocates zero such cells. Standalone native `+bif` trials split the same parent trees at 12 evenly spaced present keys, 12 absent keys and the root key. The reductions across projects, key groups and collection types span 9.2–29.6% on the two loom widths.

**Clay.** A new desk receives 320 numbered text files and a probe file. The bulk commit edits 240 numbered files and the probe, removes 32 files and adds 96. The third commit changes just the probe. Each commit is checked by reading its probe back through Clay. The 53-event window makes 13 calls with a nonempty right operand. A timer around the registered difference gates measures the original arguments during replay, once per call. The median sum over all 13 calls is 114.7 µs on the preceding review and 96.8 µs on this commit (15.6% less, one warm-up and 14 timed replays per build in alternating order). In a separate nine-replay comparison, median wall time for all 53 events is 1.90 s on develop, 1.01 s on the preceding review and 0.97 s on this commit. The time saved inside the measured gates is about 18 µs per replay.

**Memory and cold replay.** Combined king and worker PSS after the two file-history Dojo runs is 278.98 / 278.81 MiB on develop, 222.01 / 221.47 MiB on the preceding review, 221.63 / 222.15 MiB on this commit. Peak process RSS in the 53-event desk replay is 305.18 MiB, 317.17 MiB, 317.04 MiB respectively. Four cold replays through event 143 exchange cores between the preceding review and candidate. Median wall time is 114.500 → 114.465 s and peak RSS is 835.35 → 835.35 MiB. This cold replay has ten calls with a nonempty right operand. Other benchmarks run concurrently on separate cores.

**Compiler controls.** Each compiler replay makes 12 map-difference calls with an empty right operand and zero set-difference calls. The table gives the median Dojo evaluation time after one warm-up and three timed trials per build, replaying the same recorded expression on each build.

| Compiler | Develop, s | Previous review, s | Review, s |
|---|---:|---:|---:|
| Hoon | 12.731 | 4.818 | 4.940 |
| Lull | 9.692 | 3.125 | 3.159 |
| Zuse | 3.930 | 1.747 | 1.699 |

**Correctness.** Eight native suites pass on each loom width. A differential test for split and difference matches 49,792 successful products and 34,010 exits per width, including malformed trees, hash collisions and unbalanced search paths. On both widths, the bootstrap core, 138 cold-replay products and 17 checkpoint products match develop in canonical length and SHA-256 (33,279,069,693 bytes per width). The signed 32-bit build also matches upstream on every product from the 53 desk events (12,708,297,167 bytes). Develop opens the checkpoint this build writes at event 300 and replays events 301–302.

<a id="change-78c2194073"></a>

### Prepare one-hole constructors for repeated gate calls

Vere recognizes a gate that selects one field of its sample and builds a noun around it. Gate preparation records the field axis and the fixed siblings on the path to that field. Each call fills the hole with its own input. The path can contain up to 16 cells. At each level the fixed sibling can sit on either side and can be a literal or a field of the gate’s battery or lexical environment. A missing field takes the ordinary Nock path and reports the original source locations. The comparison uses develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) and the preceding review [1610b3c303](https://github.com/yapishu/vere/commit/1610b3c303afcee661859b028d098903ad522eff) (runtime [0aebc87353](https://github.com/yapishu/vere/commit/0aebc873537ea5dc79c04a734e902550c88f9a17)).

- [78c2194073](https://github.com/yapishu/vere/commit/78c2194073d5c2c2e16c52738f42eb2407ddb974) — jets: prepare one-hole constructors for repeated gate calls

**Clay gates in a running ship.** Take the 24 most recent first-parent Arvo commits with deletions under `pkg/arvo/` starting at `5a187feded`, with rename detection off. In chronological order, build one map from each resulting Git tree, keyed by path components with the hexadecimal blob ID as its value. The 24 maps contain 12,251 entries in total. Apply `+run:by` to each with the gate from `+tako-ford` or the changed-file gate at Clay line 1958. The canonical jam of each benchmark battery equals the bytes captured from that gate during desk replay. The control applies the same value constructor without source annotations. Each number is the median of 18 timed evaluations after one warm-up in a fresh Kelvin 135 fake `~zod`. The three builds rotate on one core. The ordered batch products agree by SHA-256.

| Workload on 24 revisions | Develop, µs | Previous review, µs | Review, µs | Time vs previous review |
|---|---:|---:|---:|---:|
| Clay `+tako-ford` | 1,061 / 953 | 1,062.5 / 1,032 | 743 / 685 | 30.1% less / 33.6% less |
| Clay changed-file gate | 1,003 / 963 | 1,068 / 1,099.5 | 709 / 697 | 33.6% less / 36.6% less |
| Unannotated control | 814 / 752 | 738 / 719.5 | 712 / 659 | 3.5% less / 8.4% less |

During two additional boots with concurrent compiler builds, the unannotated control ranges from 12.4% longer to 5.6% less time on review.

Combined king and worker PSS after these workloads is 272.36 / 272.39 MiB on develop, 213.59 / 213.59 MiB on previous review, 212.26 / 212.24 MiB on review.

**Captured values.** Three `+turn` workloads apply a gate twice to the same 12,251 entries with a different captured value on the second pass. They construct `[owner path]`, `[hash new]` and `[[%sand hash] owner]` respectively. These exercise left, right and nested captures. Each median covers 18 evaluations after one warm-up. All three builds return the same ordered products.

| Two passes over all entries | Develop, µs | Previous review, µs | Review, µs | Time vs previous review |
|---|---:|---:|---:|---:|
| Fixed left sibling | 1,017.5 | 983 | 442 | 55.0% less |
| Fixed right sibling | 1,033 | 960.5 | 543 | 43.5% less |
| Nested constructor | 1,156 | 1,074.5 | 610 | 43.2% less |

**Three desk changes in replay.** The 53 events cover creation of a desk, a bulk edit with additions and deletions, and a one-file edit. Identical timers around the public map jets record 140 nonempty `+run:by` and seven nonempty `+urn:by` calls per replay. Fourteen calls use the first Clay battery and six use the second. Each table entry is the median sum of durations per replay. The series contain 15 and 17 replays per build.

| Time inside the public map calls | Previous review, ms | Review, ms |
|---|---:|---:|
| All `+run:by` | 1.832 / 1.762 | 1.413 / 1.300 |
| All `+urn:by` | 0.561 / 0.536 | 0.565 / 0.561 |
| Combined | 2.390 / 2.305 | 1.989 / 1.858 |

Across 12 replays per uninstrumented binary, the median event interval is 966.188 / 707.937 / 695.025 ms on develop, previous review and review, respectively. Whole-command wall time is 2.064 / 1.046 / 1.013 s. Each build opens its own prepared copy of the same checkpoint before timing.

**Cold replay and compiler controls.** For cold replay through event 143, four paired trials exchange cores between the two builds. Median wall time is 107.22 → 108.71 s and peak RSS is 835.50 → 835.19 MiB. The three-build compiler comparison rotates the order over three trials. A second series alternates the two review builds over six trials. Each compiler time is the recorded Dojo evaluation in seconds.

| Compiler | Develop | Previous review | Review | Previous review / review, second series |
|---|---:|---:|---:|---:|
| Hoon | 11.408 | 4.961 | 4.652 | 4.556 / 4.652 |
| Lull | 9.746 | 3.245 | 3.024 | 2.958 / 2.994 |
| Zuse | 3.668 | 1.709 | 1.643 | 1.588 / 1.585 |

Separate invocation counts give 54,596 direct constructions for 53,915 prepared constructors in the Hoon compiler replay, 19,095 for 17,477 in Lull and 14,190 for 13,879 in Zuse. The desk replay records 14,965 direct constructions for 3,310 prepared constructors.

**Correctness.** Eight native suites pass on each loom width. In 8,500 differential cases, all 4,735 successful products and all 3,765 exits, including their source traces, match the full Nock evaluator. Develop and both review loom widths produce byte-identical traces. The bootstrap core, 138 cold-replay products and 17 checkpoint products match develop in canonical length and SHA-256 on both widths (33,279,069,693 bytes per width). All 53 additional desk-event products match develop on the 32-bit loom (12,708,342,437 bytes). Develop opens the checkpoint written by review at event 300 and replays events 301–302.

<a id="change-0c171e9479"></a>

### Prepare short-lived gates without building their fallback

Vere can execute a prepared gate by selecting a field, running a program on the sample, or filling a noun constructor. For an unregistered gate with one of these entry points, it can defer looking up the full Nock program until a call needs it. A constructor with one fixed sibling stores that noun and the field axis directly in the existing call site. Map and set traversals retain the nouns they need across calls. A traversal that borrows interior pointers resolves a constructor’s fallback before borrowing, since program lookup can unify equal nouns. The site has the same size and lifetime as on the preceding review. The preceding review is [9ddd3b8720](https://github.com/yapishu/vere/commit/9ddd3b872069f763ac43933244c05ef54a6030e3) and develop is [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b).

- [0c171e9479](https://github.com/yapishu/vere/commit/0c171e94798b61f9e66b9050b4615465d448ab67) — jets: prepare short-lived gates without building their fallback

**Short traversals in a running ship.** The inputs are the 12,251 path and blob-ID pairs from the same 24 Arvo revisions as the Clay constructor test. The first two rows map the gate `|=(r=[path @t] [%ktcl r])` across 12,251 singleton lists or sets constructed before timing. Its battery also occurs in the compiler. The next three rows include singleton construction in the timed expression. The last two controls amortize preparation over more rows. Each pair of numbers gives the medians from two fresh Kelvin 135 fake ~zod boots. Each boot uses one warm-up and 18 timed Dojo evaluations per build and workload, rotating the three binaries on one core. SHA-256 of the ordered jam product agrees for every evaluation. [Revision selection and map construction](#change-78c2194073).

| Workload | Develop, µs | Previous review, µs | Review, µs | Time vs previous review |
|---|---:|---:|---:|---:|
| Tag prebuilt singleton lists | 2,545.5 / 2,587 | 2,252.5 / 2,283 | 1,750.5 / 1,714.5 | 22.3% less / 24.9% less |
| Tag prebuilt singleton sets | 3,540 / 3,592 | 2,776.5 / 2,798 | 2,236 / 2,201 | 19.5% less / 21.3% less |
| Build and tag singleton lists | 4,698 / 4,741.5 | 3,810 / 3,838 | 3,317.5 / 3,286 | 12.9% less / 14.4% less |
| Build and tag singleton sets | 9,631.5 / 9,704.5 | 7,018 / 7,039.5 | 6,404.5 / 6,343.5 | 8.7% less / 9.9% less |
| Tag singleton lists with a captured value | 3,886 / 3,900 | 3,194 / 3,260.5 | 2,654.5 / 2,622 | 16.9% less / 19.6% less |
| Map one list with a captured value | 563 / 521 | 256.5 / 229.5 | 264.5 / 224.5 | 3.1% longer / 2.2% less |
| Clay `+tako-ford` across 24 maps | 873 / 820.5 | 571.5 / 503.5 | 575.5 / 482.5 | 0.7% longer / 4.2% less |

An additional boot during concurrent replay measures 23.1% less time on the prebuilt lists and 20.2% less on the prebuilt sets. The long-list and Clay controls in that boot take 4.8% longer and 10.4% longer, respectively.

Combined king and worker PSS after the full sequence is 272.61 / 272.59 MiB on develop, 213.54 / 213.84 MiB on previous review, 213.95 / 213.55 MiB on review.

**Inside the compiler.** Identical timers surround each public jet invocation, including preparation and traversal. The table gives the median sum per replay over six alternating trials on each review build. The set gate pairs each sample with a lexical value. Other `+turn` rows show the literal `%ktcl` gate and a larger sample expression.

| Compiler and public jet | Calls per replay | Previous review, ms | Review, ms | Less time |
|---|---:|---:|---:|---:|
| Hoon, captured `+run:in` | 52,152 | 8.984 | 6.408 | 28.7% |
| Hoon, `%ktcl` `+turn` | 1,840 | 0.671 | 0.533 | 20.6% |
| Hoon, larger `+turn` | 84,165 | 34.520 | 33.286 | 3.6% |
| Lull, captured `+run:in` | 13,594 | 2.986 | 2.148 | 28.1% |
| Lull, `%ktcl` `+turn` | 4,294 | 1.158 | 1.007 | 13.0% |
| Lull, larger `+turn` | 65,137 | 26.007 | 24.622 | 5.3% |
| Zuse, captured `+run:in` | 13,086 | 2.449 | 1.683 | 31.2% |
| Zuse, `%ktcl` `+turn` | 862 | 0.267 | 0.207 | 22.5% |
| Zuse, larger `+turn` | 30,095 | 12.902 | 11.911 | 7.7% |

**Whole compiler and replay controls.** For each binary, replay prepares its own checkpoint immediately before the timed events. Four trials per binary rotate the order on one core. Times are the median recorded Dojo evaluations.

| Compiler | Develop, s | Previous review, s | Review, s | Time vs previous review |
|---|---:|---:|---:|---:|
| Hoon | 11.909 | 4.627 | 4.974 | 7.5% longer |
| Lull | 9.594 | 3.106 | 3.063 | 1.4% less |
| Zuse | 3.642 | 1.603 | 1.616 | 0.9% longer |

A second Hoon series alternates the two review binaries for ten trials each. The median is 4.732 s on previous review and 4.725 s on review (0.2% less). The short-gate savings are only a few milliseconds of this complete job.

Four paired cold replays rebuild the ship through event 143 and exchange cores between trials. Median wall time is 115.11 s on previous review and 115.87 s on review (0.7% longer). Median peak RSS is 835.22 and 835.35 MiB, respectively.

**Correctness.** Eight native suites pass on each loom width. Both ways of preparing a gate match develop byte for byte across 4,735 successful products and 3,765 exits, including source traces, on both widths. The bootstrap core, 138 cold replay products and 17 checkpoint products match develop’s canonical jam lengths and SHA-256 on each width (33,279,069,693 bytes per width). All six events in the three compiler windows also match develop on the 32-bit loom (1,439,791,403 bytes). Develop opens the checkpoint review writes at event 294 and replays event 295.

**Wet-gate profile.** Two separately timed compiler replays on the preceding review record 42,363 wet entries to the `+fire:ut` callback during self-hosted Hoon compilation. Of its 7,432 direct calls to `+mull`, 1,253 hit the memo table and 6,179 miss. The miss bodies account for 1.090 / 1.091 s in the instrumented runs, with time in nested prepared gates charged separately. This measures where compilation spends time. An optimization would still need to show how much of that work it can avoid.

<a id="change-7f16135a2d"></a>

### Generate deterministic bits in the output atom

`+raw:og` writes each 256-bit block into its position in the output atom and keeps the previous digest in a fixed buffer. After mixing the seed, remaining width and previous digest, the SHA input ends at its highest nonzero byte.

- [7f16135a2d](https://github.com/yapishu/vere/commit/7f16135a2d7c37e92245aaf0a52b5172e2537aff) — jets: write og digest blocks directly into the result atom

Twenty successful local logins to a Kelvin 135 fake ~zod each invoke `+raw:og` three times for 128 bits with a 32-byte seed. The first row replays the 60 inputs in order 64 times. Each build also reproduces all 60 recorded draws individually. The remaining rows use `(turn (gulf 1 2.048) shax)` for seeds or, for the single large draw, `(~(raw og 0x3141.5926.5358.9793) 8.388.608)`. Dojo times exclude seed construction and result hashing. Each boot warms once and rotates three builds on one physical core for eight measured trials. Columns show the first boot’s medians.

| Workload | Develop | Previous review | Review | Less time vs previous review, two boots |
|---|---:|---:|---:|---:|
| 3,840 draws from recorded Eyre login inputs | 3.754 ms | 3.676 ms | 2.805 ms | 23.7–24.2% |
| 2,048 Eyre session-key expressions | 2.957 ms | 2.761 ms | 2.375 ms | 12.2–14.0% |
| 2,048 Eyre eauth-token expressions | 3.314 ms | 2.787 ms | 2.430 ms | 12.8–14.5% |
| 2,048 Ames jitter expressions | 4.489 ms | 3.895 ms | 3.292 ms | 15.0–15.5% |
| 2,048 draws of 128 bits | 2.002 ms | 1.890 ms | 1.508 ms | 17.1–20.2% |
| 2,048 draws of 513 bits | 3.732 ms | 3.607 ms | 2.784 ms | 19.4–22.8% |
| One 1 MiB draw | 15.380 ms | 14.989 ms | 9.793 ms | 33.3–34.7% |

Median loopback HTTP login time over 80 requests per build goes from 2.04 to 2.07 ms in one boot pair and 1.96 to 1.96 ms in the other. The log-only cold replay through event 143 makes zero calls to this generator.

In two series run on their own, the Ames packet round-trip tests take 8.6–8.7% less time for `+data` and 7.6–7.8% less for `+all`. Each test uses 96 cases and 12 measured trials per build. With other ship workloads running, the complete test ranges from 7.7% faster to 39.2% slower.

Generating an 8 MiB atom from seed `0x53.4f21` in a fresh process gives the following medians over six alternating runs per build. RSS covers the process. The timer covers the generator call. All results match the same independent SHA-256 digest.

| Loom | Previous review, ms | Review, ms | Previous peak RSS | Review peak RSS |
|---|---:|---:|---:|---:|
| 32-bit | 131.6 | 79.9 | 37.2 MiB | 8.9 MiB |
| 64-bit | 133.1 | 80.4 | 49.2 MiB | 8.8 MiB |

**Correctness.** Both loom widths match an independent SHA-256 implementation of the Hoon recurrence byte for byte on 5,039 seed and width combinations. Cases include seed and width cancellation, partial bytes and blocks, and seeds wider than the digest. Both widths pass eight native suites and match develop’s canonical lengths and SHA-256 hashes for the bootstrap core and 155 replay products. All 34 further event products in a recorded session containing two HTTP logins also match develop on both widths.

<a id="change-c7aab99a51"></a>

### Hash atom storage directly in +shax and +shas

Cold replay through event 143 calls `+shas` with the salt `%sham` on messages of 1,417,051 and 21,780,543 bytes. Both are canonical jams. The table times `(sham noun)` on those exact cued inputs in a Kelvin 135 fake ~zod. Each median covers six measured Dojo evaluations per build after warmup, rotating build order on one core.

- [c7aab99a51](https://github.com/yapishu/vere/commit/c7aab99a513337f5fa8472a877054008e9fc4948) — jets: hash shax and shas messages directly from the atom

| Message in the salted hash | Develop | Previous review [a25b3bc11f](https://github.com/yapishu/vere/commit/a25b3bc11f9bf4b1d68d6de9c74d4a403f7b2271) | Review | Time vs previous review |
|---|---:|---:|---:|---:|
| 1.35 MiB | 3.80 ms | 3.41 ms | 3.29 ms | 3.6% less |
| 20.77 MiB | 65.85 ms | 55.52 ms | 51.12 ms | 7.9% less |

For the larger message, `+shas` alone takes 7.1–10.5% less time over two independent boots. After the hash batches, combined king and worker PSS falls from 354.0–354.3 to 336.3–336.7 MiB. In a fresh native process, peak RSS for one call falls from 42.7 to 21.7 MiB on the 32-bit loom and from 42.5 to 21.8 MiB on the 64-bit loom (12 trials each). A synthetic message of the same width can be prepared in Dojo with `=msg (bex 174.244.336)` and timed with `~>(%bout (shas %sham msg))`.

Across 24 Hoon source files sampled by size from the mounted base desk, four passes through Clay's `+page-to-lobe` take 5.34 ms versus 5.59 ms on previous review. Hashing 4,096 small atoms with `+sham` takes 3.10 ms versus 3.07 ms.

During the 20.77 MiB call in an instrumented cold replay, worker RSS grows by 19.24 MiB on previous review and by 0 KiB on review, measured at entry and immediately after hashing. Four paired cold replays swap cores between trials. Median wall time and peak RSS are 109.58 s and 835.3 MiB on previous review and 110.47 s and 816.0 MiB on review.

Both loom widths match Python `hashlib` on all 1,482 `+shax` and `+shas` cases, including empty messages, wide salts and the same atom passed as salt and message. Eight native suites pass on each width. The bootstrap core and all 155 replay products match develop’s canonical jam lengths and SHA-256 hashes (33,279,069,693 bytes per width).

<a id="change-9d47dd576c"></a>

### Select hardware SHA-256 compression in Nettle

The first compression call selects a routine using the host CPU features. SHA-224 and SHA-256 share this routine. Vere ships assembly generated from Nettle's pinned implementation and selects its C compressor on CPUs without the instructions. [Nettle x86-64 source](https://github.com/gnutls/nettle/blob/nettle_4.0_release_20260205/x86_64/sha_ni/sha256-compress-n.asm) · [Nettle AArch64 source](https://github.com/gnutls/nettle/blob/nettle_4.0_release_20260205/arm64/crypto/sha256-compress-n.asm)

- [9d47dd576c](https://github.com/yapishu/vere/commit/9d47dd576caaceb26116044fc1523f7422edb4dc) — build: use Nettle SHA-256 instructions on capable CPUs
- [098f8b36a5](https://github.com/yapishu/vere/commit/098f8b36a597257b1898e15034416b019386c94b) — upstream license texts and cross-target SHA verification

The table shows median Dojo time from the first of two independent Kelvin 135 fake ~zod boots on an i7-12700K. Each case warms once. Builds rotate on one physical core for seven to twelve measured evaluations per boot. All builds return the same checked products.

| Workload | Develop | Previous review [f9be5a706c](https://github.com/yapishu/vere/commit/f9be5a706c43db24f0656b5c4393e35225451fb8) | Review | Less time vs previous review, two boots |
|---|---:|---:|---:|---:|
| `+sham` on the noun with a 20.77 MiB jam from cold replay | 59.95 ms | 48.91 ms | 12.73 ms | 71.1–74.0% |
| Clay `+page-to-lobe`, four passes over 24 base desk source files | 5.57 ms | 5.30 ms | 1.32 ms | 74.8–75.0% |
| `+sham` on 4,096 small atoms | 3.95 ms | 2.98 ms | 2.08 ms | 30.1–30.3% |
| Ames `+all:test`, 96 packet round-trip cases | 34.57 ms | 29.83 ms | 23.68 ms | 20.6–20.9% |

The portable `x86_64-linux-musl` binaries also run on the same physical CPU. The large `+sham` call takes 63.42 ms on the previous review and 17.64 ms on review. The complete Ames test takes 27.03 and 20.75 ms. The Dojo expression for Ames is ``` ~(all test:ames `@uvJ``@`0x3141.5926 96) ```.

Successful loopback Eyre logins take 2.31 versus 2.27 ms in one boot pair and 2.14 versus 2.13 ms in another (80 requests per build). In eight alternating compiler trials, Hoon takes 5.18 versus 5.28 s, Lull 3.32 versus 3.35 s and Zuse 1.79 s on both. A four-trial series gives a larger Hoon difference (7.10 versus 5.25 s) that does not repeat.

Four paired cold replays through event 143 overlap other workloads. They take 120.81 s on previous review and 121.77 s on review, with peak RSS of 816.1 and 816.2 MiB. Two further pairs after the hash audits finish take 97.64 s and 97.28 s, respectively. Builds exchange cores between pairs.

Both loom widths pass eight native suites and 5,352 hash-jet cases. The bootstrap core and 155 replay products match develop’s canonical lengths and SHA-256 on each width. All six compiler-window products match on the 32-bit loom. SHA-224 and SHA-256 match Python’s `hashlib` for 1,178 byte strings on the physical x86-64 host and under x86-64 and AArch64 emulation. The portable Vere jets suite passes under AArch64 emulation and with SHA masked on x86-64. The Nettle library and a program calling its public hash API cross-link for all nine supported target combinations.

Across the nine targets, the SHA assembly produces three distinct machine-code sequences after linking. Linux, FreeBSD and macOS have identical compression instructions on each architecture. Windows x86-64 has a different calling convention. A Linux harness executes all three sequences, using the Microsoft ABI for the Windows code and QEMU for AArch64. Each matches Python’s SHA-224 and SHA-256 on a further 1,178 inputs, including empty inputs, every byte length through 512 and a 1 MiB + 1 byte message.

A further 9,216 compression calls per instruction sequence compare all eight state words and the returned input pointer with pinned Nettle C. Inputs vary the initial state, round constants, all 64 byte offsets and block counts from zero through seventeen. The Windows test calls the extracted COFF machine code using the Microsoft x64 ABI. The committed assembly regenerates byte for byte from the pinned source, and the three license files match the originals.

<a id="change-3c0ed69633"></a>

### Reuse native gate dispatch along registered parent axes

When C calls a Hoon gate, Vere can recognize the battery and follow the registered axes to its enclosing core. Each hit checks the batteries along that path and the identity of the enclosing core. A registry change invalidates the table. Every call executes the gate with its current sample. This uses the guarded dispatch technique from [Hölzle, Chambers and Ungar](https://bibliography.selflanguage.org/pics.html).

- [3c0ed69633](https://github.com/yapishu/vere/commit/3c0ed696331df29829b7959400cb1c78c9e38168) — jets: specialize native gate dispatch along registered parent axes

Two Kelvin 135 fake ~zod boots per build use the same checkpoint and installed sources. Each case warms once and runs seven more times. Builds rotate on one physical core. The Dojo timer covers the parse, and the harness hashes the entire parsed noun after the timer stops. The table gives median times from the first boot and the percentage reduction from the preceding review in each boot. A negative percentage is a slowdown.

| Workload | Develop | Previous review [098f8b36a5](https://github.com/yapishu/vere/commit/098f8b36a597257b1898e15034416b019386c94b) | Review | Less time, boot 1 | Less time, boot 2 |
|---|---:|---:|---:|---:|---:|
| Clay vane, full source | 460.31 ms | 296.79 ms | 254.12 ms | 14.4% | 14.5% |
| Lull, full source | 298.76 ms | 192.18 ms | 165.24 ms | 14.0% | 14.0% |
| Comma-separated list of 2,000 decimal numbers | 7.47 ms | 4.93 ms | 4.30 ms | 12.8% | 12.2% |
| Map library, full source | 20.60 ms | 14.29 ms | 13.59 ms | 4.9% | 11.1% |
| 80,000 spaces with `(star ace)` | 5.91 ms | 3.93 ms | 3.91 ms | 0.5% | −0.1% |
| 25,000 letters with `(star low)` | 1.90 ms | 1.22 ms | 1.23 ms | −0.9% | −0.1% |
| 25,000 letters with `+stir` and an addition gate | 3.88 ms | 2.92 ms | 2.89 ms | 1.0% | 0.4% |

To reproduce the Clay case in Dojo, bind `=src .^(@t %cx /~zod/base/1/sys/vane/clay/hoon)` and evaluate `(shax (jam ~>(%bout (ream src))))`. For Lull, use `/sys/lull/hoon` on the same desk revision. Two more boots during concurrent replay audits give Clay reductions of 14.0–14.1% and Lull reductions of 11.4–19.9%.

After all seven workloads, combined king and worker PSS is 183.5 MiB in both boots on review and 183.8 and 183.7 MiB on the preceding review. The two concurrent runs use 1.1 and 1.0 MiB more on review. The 64-entry table occupies 3.5 KiB on a 32-bit loom and 7 KiB on a 64-bit loom and is allocated on demand in a child road.

In five alternating trials on one core, median Hoon compilation time rises from 3.92 to 3.97 s and Lull from 2.59 to 2.61 s. Zuse takes 1.43 s on both builds. In six trials during the other workloads, Hoon takes 4.50 versus 4.70 s, Lull 3.03 versus 2.98 s and Zuse 1.71 versus 1.64 s, in previous-review and review order. Two paired cold replays through event 143 exchange cores and take 105.85 s on previous review and 105.06 s on review, with median peak RSS of 816.20 and 816.23 MiB.

Eight native suites pass on each loom width. A focused test changes which jet registration applies to a live gate and checks each resulting product. On both widths the bootstrap core and all 155 replay products match develop’s canonical jam lengths and SHA-256 hashes (33,279,069,693 bytes per width). All six Hoon, Lull and Zuse compiler-window products match develop on the 32-bit loom. Develop also opens the checkpoint saved by review at event 241 and replays events 242–249.

<a id="change-1b502dc345"></a>

### Scan character runs and share the result of +star

The native `+stir` jet scans a run directly when the prepared parser selects `+just`, `+shim` or a byte-valued `+mask`. It tracks the line and column while scanning. For `+star`, each result is the matched character paired with the remaining results. A full match can therefore return the input tape itself. A partial match copies the prefix up to the first rejected character. Custom reducers receive every matched character in reverse order, as in Hoon. [Krishnaswami and Yallop on specializing parser combinators](https://doi.org/10.1145/3314221.3314625)

- [1b502dc345](https://github.com/yapishu/vere/commit/1b502dc34587aeff54cfbc5113ac1daadeb407d9) — jets: scan single-character runs in stir and share matched tapes

Each build opens a copy of the same Kelvin 135 fake ~zod checkpoint. The table shows median Dojo time from the first of two independent boots. Each case warms once and runs seven times with the builds rotating on one physical core. Each timed call is followed by a SHA-256 check of the entire jammed product. Percentages are the reduction in elapsed time against the preceding review. Negative values indicate a slowdown.

| Workload | Develop | Previous review [9040ac2869](https://github.com/yapishu/vere/commit/9040ac2869315d77aec8b01d4fba6ea98d82069c) | Review | Less time, boot 1 | Less time, boot 2 |
|---|---:|---:|---:|---:|---:|
| Azimuth RPC `+enkebab`, 2,048 method names | 18.68 ms | 12.60 ms | 11.00 ms | 12.7% | 12.5% |
| Leading spaces on 11,383 Clay and Lull source lines | 19.22 ms | 13.68 ms | 9.70 ms | 29.1% | 28.1% |
| `(star ace)`, 80,000 spaces | 5.92 ms | 3.92 ms | 0.37 ms | 90.6% | 90.8% |
| `(star low)`, 25,000 letters | 1.91 ms | 1.24 ms | 0.11 ms | 91.2% | 91.1% |
| `+stir` with an addition gate, 25,000 letters | 3.88 ms | 2.91 ms | 2.12 ms | 27.0% | 29.3% |
| Comma-separated list of 2,000 formatted numbers | 7.46 ms | 4.31 ms | 3.96 ms | 8.2% | 6.7% |
| Hood’s `+tape-to-tanks` grammar on the complete Clay and Lull source text | 185.90 ms | 133.29 ms | 126.94 ms | 4.8% | 4.2% |
| `+ream`, complete Clay source | 458.51 ms | 254.42 ms | 251.91 ms | 1.0% | 0.9% |
| `+ream`, complete Lull source | 301.55 ms | 164.56 ms | 163.32 ms | 0.8% | 1.0% |
| Zuse `+stud:chrono:userlib`, 256 UTC date strings | 26.22 ms | 13.87 ms | 13.86 ms | 0.1% | -0.1% |
| `+slaw %da`, 512 date strings | 21.75 ms | 11.76 ms | 11.80 ms | -0.4% | 0.3% |

In Dojo, `=az -build-file /=base=/lib/azimuth-roll-rpc/hoon` loads the installed RPC library. The timed expression is `(turn methods enkebab:az)` over 256 repetitions of `getPoint`, `getDns`, `getNaiveState`, `getRefresh`, `getSpawned`, `setManagementProxy`, `transferPoint` and `configureKeys`. For the character benchmark, bind `=pad (reap 80.000 ' ')` and evaluate `(shax (jam ~>(%bout ((star ace) [[1 1] pad]))))`. A third boot during concurrent audits measures 7.9% less time for the RPC gate and 26.8% less for indentation.

An isolated native call starts with a million spaces on its input tape. Each median covers three fresh processes. A full match returns the input list itself on review. Appending an exclamation mark to the input forces the parser to produce a separate prefix. Both builds return the same characters, final position and remainder.

| Million-character parse | 32-bit loom, previous review | 32-bit loom, review | 64-bit loom, previous review | 64-bit loom, review |
|---|---:|---:|---:|---:|
| Full match, peak process RSS | 40.3 MiB | 17.5 MiB | 78.3 MiB | 32.4 MiB |
| Partial match, peak process RSS | 40.3 MiB | 32.8 MiB | 78.3 MiB | 63.0 MiB |

Across the two quiet boots, combined king and worker PSS after the eleven parser workloads is 247.4–247.7 MiB on previous review and 247.4–247.6 MiB on review. With a million-character input already in a live ship, median additional worker peak RSS is 4 KiB on each build across three fresh boots.

In two paired cold replays through event 143, the builds exchange cores between pairs. Median wall time is 110.81 s versus 112.97 s, with peak RSS of 816.23 versus 816.21 MiB. The hash audits run concurrently. Five alternating compiler trials on one core after the audits give these median times.

| Full compilation | Previous review | Review |
|---|---:|---:|
| Hoon | 3.999 s | 3.985 s |
| Lull | 2.609 s | 2.617 s |
| Zuse | 1.446 s | 1.449 s |

With other workloads active, five additional trials give 4.76 versus 4.76 s for Hoon, 3.12 versus 3.14 s for Lull, and 1.67 versus 1.71 s for Zuse, in previous-review and review order.

Eight native suites pass on each loom width. A differential run of 4,608 parser and reducer combinations on each build and width gives 3,822 products, 786 errors and 1,389 ordered log messages. Their complete canonical bytes match across the four runs. The cases cover newlines, a nonempty initial accumulator, improper tapes, atom and cell tokens, wide positions, and a reducer that emits a log on every call. The bootstrap core and 155 replay products match develop’s canonical jam lengths and SHA-256 (33,279,069,693 bytes per width). Six compiler-window products match develop on the 32-bit loom. Develop opens the checkpoint saved by review at event 241 and replays events 242–249.

<a id="change-4d63ed61e7"></a>

### Infer the type of a field or arm from its resolved wing

Kelvin 135 `+play` opens a field expression into a wing lookup with an empty edit list. The jet uses `+peek` for an axis and `+fond` for a wing. A leg supplies its type directly. A dry arm yields a hold in its gold context. A wet arm uses the original payload when `+redo` can return it directly. Edits, synthetic ports and complex payload changes go through Hoon. [Hoon wing evaluation](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9199-L9222) · [Arm types](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9563-L9590)

- [4d63ed61e7](https://github.com/yapishu/vere/commit/4d63ed61e780b2f558500bd5ef54de2756f591de) — jets: infer types directly from resolved wings

Each build opens a copy of the same Kelvin 135 fake ~zod checkpoint. Each workload warms once, then runs seven times in rotating build order on one physical core. Times in µs are medians from the first of two independent boots. The Dojo timer covers the traversal and type inference. The full ordered results are hashed after the timer stops.

| Live Dojo workload | Develop | Previous review | Review | Less time vs previous review, two boots |
|---|---:|---:|---:|---:|
| 1,408 field and tuple expressions on `date` | 14,000 | 1,689 | 947 | 43.9% / 42.7% |
| 144 selections of nine Azimuth RPC library arms | 440 | 202 | 51 | 74.8% / 73.6% |
| 144 selections of the battery arm of `+turn` | 671 | 262 | 78 | 70.2% / 69.7% |
| 144 wet arm selections on a constructed core | 472 | 222 | 42 | 81.1% / 81.6% |
| 144 arm selections on a union of wet and dry cores | 843 | 299 | 105 | 64.9% / 64.8% |
| 16 missing fields on `date`, including error construction | 2,698 | 1,585 | 1,488 | 6.1% / 6.9% |

The date workload uses 11 parsed expressions, including `d.t` and `[y m d.t]`, repeated 128 times. The Azimuth expressions select nine public arms of `/lib/azimuth-roll-rpc/hoon`, 16 times each. The `+turn` workload infers the type of `$` in the standard-library gate. Combined king and worker PSS after the workloads is 247.2 and 247.1 MiB on review, versus 245.9 and 246.9 MiB on its parent.

**Compiler calls sampled by position.** Capture the complete gate core and its expected type starting at entry 2,653 of `+play`, then every 41,047 eligible entries, with a limit of 32 per compiler window. This yields 32 Hoon, 32 Lull and 18 Zuse calls. For each input run eight batches of 48 evaluations in a live worker, check the product against the capture and exclude the first batch from timing. Sum by round over all 82 inputs and take the median. In two series with reversed build order, the previous 32-bit review takes 16.60 and 16.75 ms. Review takes 10.40 and 10.59 ms on the 32-bit loom and 10.69 and 11.09 ms on the 64-bit loom. The 32-bit reductions are **37.4% and 36.8%**. These timings use warm calls and exclude capture and decoding.

**Whole compilations.** Five trials per build and compiler run the recorded Dojo commands from copies of the checkpoint immediately before each compilation. The three builds rotate on one core. The table gives median compile times in seconds.

| Compiler | Develop | Previous review | Review | Less time vs previous review |
|---|---:|---:|---:|---:|
| Hoon | 11.151 | 4.362 | 4.067 | 6.8% |
| Lull | 8.736 | 2.881 | 2.645 | 8.2% |
| Zuse | 3.700 | 1.543 | 1.472 | 4.6% |

In five additional trials on a second core with the review builds in reverse order, Hoon takes 4.542 and 4.347 s, Lull 2.975 and 2.889 s, and Zuse 1.603 and 1.563 s. The reductions are 4.3%, 2.9% and 2.5%. Across the three compilers, median peak process RSS in the three-build series differs by at most 0.2 MiB between review builds.

**Type and error comparisons.** In a separate worker, every type the jet returns while compiling Hoon, Lull and Zuse is also computed by the original Hoon arm, with the new jet disabled throughout the reference evaluation. All 443,590 Hoon, 195,340 Lull and 113,216 Zuse comparisons agree by noun equality. The live Dojo also checks 23 expressions on five subject types, 528 combinations of wings and core types, and 108 wet-arm selections that vary the payload and reference independently. The ordered types and error tanks match develop by canonical jam digest on both loom widths. Eight native test suites pass on each width. The jets suite also passes on each width under AArch64 emulation.

Full cold replay through event 143 takes 109.01 and 101.53 s on the preceding review, and 105.03 and 98.42 s on review. The two binaries exchange physical cores between pairs. The hash audits run concurrently on separate cores. Median peak RSS rounds to 816.2 MiB for both builds.

On each loom width the bootstrap core, 138 cold-replay products and 17 checkpoint products match develop in canonical jam length and SHA-256 (33,279,069,693 bytes). All six compiler-window products also match on each width (1,439,791,403 bytes). Develop opens the checkpoint review writes at event 241 and replays events 242–249.

<a id="change-e39bbbe331"></a>

### Expand gate call arguments and edits

In Kelvin 135, `+open:ap` expands a gate call in two steps. The first assigns each argument its Nock axis in the sample. The second places each edit under the original subject, which occupies slot 3 after the gate is pushed. The runtime builds each result list from head to tail and uses `+peg` for arbitrary-width axes. The gate expression, wing and argument count come from the input. [Kelvin 135 expansion rules](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L8507-L8527)

- [e39bbbe331](https://github.com/yapishu/vere/commit/e39bbbe331472f252b818d96ab3cce81852178d4) — jets: expand gate call arguments and edits in one pass

**Running Dojo.** Parse 12 calls using `+ream` and expand each to `%cnsg`. The inputs call `add`, `shax`, `turn`, `weld`, `put:by:m`, `murn`, `peg`, `levy`, `rap`, `spin`, `cut` and `malt` with one to three arguments. Repeat the input list 128 times for each expansion workload. The source-text workload repeats the 12 strings 32 times and includes parsing and all expansion steps through `%cntr`. Each build opens a copy of the same fake ~zod checkpoint. The three builds rotate on one physical core for a warm-up and seven timed evaluations per boot. The table gives first-boot median times and the time reduction on each boot. Hashing the complete ordered output follows the timer. All builds return the same digest for each workload on both boots.

| Dojo workload | Develop | Previous review [ce5cd198aa](https://github.com/yapishu/vere/commit/ce5cd198aa31d23989d9f02404a2e22a62c7456e) | Review | Less time vs previous review, two boots |
|---|---:|---:|---:|---:|
| Lay out 1,536 argument lists | 1.204 ms | 0.753 ms | 0.293 ms | 61.1% / 61.5% |
| Lower 1,536 edit lists | 1.243 ms | 0.981 ms | 0.290 ms | 70.4% / 69.7% |
| Expand both stages of 1,536 calls | 2.575 ms | 1.778 ms | 0.618 ms | 65.2% / 67.3% |
| Parse and expand 384 calls from source | 40.144 ms | 23.037 ms | 22.639 ms | 1.7% / 0.8% |

After the final source workload, combined king and worker PSS is 122.6 and 123.1 MiB on the preceding review and 123.2 and 123.5 MiB on review.

**Calls sampled from the compiler.** Capture the complete macro door and expected result at entry 11,711 and every 30,011 entries thereafter, up to 32 per compiler window. This yields 32 Hoon, 31 Lull and 13 Zuse calls, including other macro forms. For each input, time eight batches of 48 evaluations in a live worker. Each batch checks the result against the capture. Exclude the first batch and take the median of the seven round totals across all 76 inputs. Two series reverse the order of the 32-bit builds. The preceding review takes 0.650 and 0.590 ms. Review takes 0.473 and 0.443 ms. The 64-bit build also reproduces all 76 expected products.

**Whole compilations.** The first series rotates three builds on one core over four trials. Replay hash audits run on other cores. The second series alternates the two review builds on one core for five trials after the audits finish. Each trial restores the checkpoint immediately before the recorded Dojo compilation. Times are medians in seconds.

| Compiler | Develop | Previous review | Review | Previous review, second series | Review, second series |
|---|---:|---:|---:|---:|---:|
| Hoon | 11.324 | 4.339 | 4.392 | 3.668 | 3.573 |
| Lull | 9.597 | 2.986 | 2.845 | 2.458 | 2.398 |
| Zuse | 3.611 | 1.571 | 1.507 | 1.380 | 1.343 |

Full cold replay through event 143 takes 109.27 and 110.45 s on the preceding review and 110.33 and 103.56 s on review. The builds exchange cores between pairs. Peak RSS rounds to 816.2 MiB for the preceding review and 816.2 MiB for review.

**Correctness.** On each loom width, the native expansion and the original Hoon arm agree on all 172,468 accepted calls in Hoon compilation, 131,320 in Lull and 61,694 in Zuse. An additional 2,408 comparisons per width cover zero through 300 arguments, compound wings and multiword sample axes. Eight native suites pass on each width. The jets suite also passes on each width under AArch64 emulation. The bootstrap core, 138 cold-replay event products and 17 checkpoint event products match develop by canonical jam length and SHA-256 (33,279,069,693 bytes per width). All six compiler-window products also match develop on each width (1,439,791,403 bytes). Develop opens the candidate checkpoint at event 241 and replays events 242–249.

<a id="change-f38a0997ef"></a>

### Return the subject type directly for non-refining predicates

Hoon calls `+gain` and `+lose` to find the subject type on each side of a conditional. Their shared gate `+chip` can return the original type for predicates such as equality, an ordinary gate call or a field read. The Kelvin 135 jet recognizes these expressions through source-location wrappers. Type tests and logical combinations continue through the Hoon arm. [Kernel definition](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9755-L9774)

- [f38a0997ef](https://github.com/yapishu/vere/commit/f38a0997efe41630eaf005ce5ce4466dc3d5604f) — jets: return the subject type directly for non-refining predicates

In a live fake ~zod, parse 12 predicates with `+ream`, including equality, atom and cell tests, negation, ordinary gate calls and a pair. For each predicate, evaluate both `(~(gain ut %noun) gen)` and `(~(lose ut %noun) gen)`. The first workload repeats the parsed list 64 times. The second repeats the source strings eight times and includes parsing. Each boot rotates all three builds on one physical core, warms once, and checks the SHA-256 of the jam of every complete result list. Times are medians of seven trials on the first boot. The last column gives the change on both independently restored ships.

| Running Dojo | Develop | Previous review [b684e4d7a0](https://github.com/yapishu/vere/commit/b684e4d7a0345c82fd1f5089a4145103b17415d8) | Review | Time vs previous review, two boots |
|---|---:|---:|---:|---:|
| Refine both branches of 768 parsed predicates | 2.836 ms | 1.448 ms | 0.959 ms | 33.8% less / 34.0% less |
| Parse 96 predicates and refine both branches | 11.367 ms | 6.665 ms | 6.594 ms | 1.1% less / 0.8% less |

Sample every 3,001st `+chip` entry during Hoon compilation, every 2,957th during Lull and every 877th during Zuse, beginning halfway through each interval. Capture 32 complete cores and their original Hoon products from each compiler. This includes calls that need actual type refinement. In a running worker, evaluate each of the 96 cores 24 times per batch and check its product. Cue and product checks sit outside the timer. Across three alternating comparisons on one core, the median total for the 2,304 evaluations is 3.946 ms on the previous review and 3.327 ms on review. The individual comparisons save 15.7–16.3%.

| Whole compilation, four rotated trials | Develop | Previous review | Review |
|---|---:|---:|---:|
| Hoon | 10.362 s | 3.559 s | 3.553 s |
| Lull | 8.197 s | 2.400 s | 2.374 s |
| Zuse | 3.377 s | 1.331 s | 1.319 s |

Combined king and worker PSS during the source workload is 124.6 and 124.2 MiB on the previous review and 124.2 and 124.6 MiB on review. Two cold replays through event 143 take 108.97 and 116.98 s on the previous review and 113.64 and 104.52 s on review. The builds exchange cores between pairs. Peak RSS is 816.2 and 816.2 MiB, respectively.

On each loom width, the jet and the original Hoon arm return equal nouns on all 45,798 accepted calls in Hoon compilation, 72,088 in Lull and 14,990 in Zuse. Another 1,782 combinations of predicate shape, subject and polarity cover malformed argument lists, nested locations, type tests and non-boolean polarities. The jet accepts 804 and punts on the other 978. All accepted products agree with Hoon. Eight native suites pass on both loom widths, and the jets suite passes on both under AArch64 emulation. The bootstrap core, 138 cold-replay products and 17 checkpoint products match develop by canonical jam length and SHA-256 on each width (33,279,069,693 bytes). All six compiler-window products match on each width (1,439,791,403 bytes). Develop resumes the review checkpoint at event 241 and replays events 242–249.

<a id="change-f5bfb46909"></a>

### Refine a field tested against a literal atom

For a test such as `?=(~ xs)`, Kelvin 135's `+chip` computes the subject type that holds when the test succeeds or fails. The jet resolves the field, follows its path through the subject and rebuilds the enclosing types on return. It distributes the test over unions and reads an expansion of a recursive type only when `+rest` has one on the current road. A cycle, missing expansion or exhausted traversal budget returns control to the Hoon gate. Each call computes the requested polarity. This is an instance of occurrence typing, where testing a field narrows its type within the enclosing subject. [Hoon definition](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9755-L9774) · [Tobin-Hochstadt and Felleisen, ICFP 2010](https://www2.ccs.neu.edu/racket/pubs/icfp10-thf.pdf)

- [f5bfb46909](https://github.com/yapishu/vere/commit/f5bfb46909a3ce47f89947a3e1f60c46d1620327) — jets: refine literal type tests along the resolved subject path

A fake ~zod Dojo evaluates `+gain` and `+lose` on a subject containing two lists, a unit and an atom. The twelve predicates include null and numeric literals, atom and cell tests, named fields and the whole subject. The parsed workload repeats them 64 times. The source workload parses each string on every evaluation. Each boot starts from the same checkpoint, warms once and rotates three binaries on one physical core for seven measured trials. Every result list agrees by canonical jam digest.

| Running Dojo | Develop | Previous review [1c1402dc04](https://github.com/yapishu/vere/commit/1c1402dc049842d6e6b3daf20c90b80e80d5a8c3) | Review | Change vs previous review, two boots |
|---|---:|---:|---:|---:|
| Refine both branches of 768 parsed field tests | 6.824 ms | 3.358 ms | 2.096 ms | 37.6% less / 38.3% less |
| Parse 96 field tests and refine both branches | 10.458 ms | 6.310 ms | 6.084 ms | 3.6% less / 3.4% less |

Sample the outer `%wtts` form at entry to `+chip` at intervals of 1,401 calls in the Hoon compiler, 563 in Lull and 347 in Zuse, starting halfway through each interval. Capture 32 gate cores and their original Hoon results per compiler. Evaluate each captured core 24 times per batch in a worker. Across three alternating comparisons, the median for all 2,304 calls is **12.423 ms on the previous review and 4.535 ms on review**, with 63.2–63.9% less elapsed time. The timer excludes cue and result comparison. Both loom widths reproduce all 96 captured results.

| Whole compilation, four rotated trials | Develop | Previous review | Review | Change vs previous review |
|---|---:|---:|---:|---:|
| Hoon | 10.552 s | 3.620 s | 3.318 s | 8.3% less |
| Lull | 8.331 s | 2.376 s | 2.225 s | 6.4% less |
| Zuse | 3.449 s | 1.366 s | 1.288 s | 5.7% less |

Combined king and worker PSS during the source workload is 211.4 and 211.2 MiB on the previous review and 211.2 and 211.2 MiB on review. Two cold replays through event 143, with the builds exchanging cores during concurrent audits, take 111.63 and 121.64 s on the previous review and 121.63 and 105.89 s on review. The highest RSS across these replays is 816.22 MiB on the previous review and 816.14 MiB on review. Across the three compiler windows, median peak RSS increases by 0.2–0.6 MiB.

A diagnostic worker compares each handled literal test directly with the original `+chip` body during all three compiles. All 58,040 results agree on each loom width. A further 5,280 comparisons per width cover both polarities across numeric literals, auras, named and positional fields, unions, annotations and recursive types. Eight native suites pass on both loom widths. The AArch64 jets suite passes under emulation on both. The bootstrap core and 155 replay products match develop's canonical lengths and SHA-256 over 33,279,069,693 bytes per width. The six compiler-window products match over another 1,439,791,403 bytes per width. Develop resumes the checkpoint saved by review after event 241 and replays through 249.

<a id="change-9be192a0ee"></a>

### Check and rebuild anonymous type edits in one traversal

When Hoon expands a gate call, it addresses each argument by an axis followed by an anonymous limb. In a single-arm `+toss`, Vere follows that axis, checks write access to core payloads, and rebuilds the enclosing type on return. The walk preserves the face at the selected field and the hints above it. Holds, forks and paths that need the compiler's full access check use the ordinary wing lookup. Each call uses the current subject and replacement type. The intermediate wing match and its noun path disappear from the supported case. [Hoon gate-call expansion](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L8507-L8519) · [Wadler, *Deforestation*](https://doi.org/10.1016/0304-3975(90)90147-A)

- [9be192a0ee](https://github.com/yapishu/vere/commit/9be192a0ee1214cf3d447014815789e0df140341) — jets: check and rebuild anonymous type edits in one traversal

**Running Dojo.** Starting from the type of `add`, expand the hold to obtain its core. Apply `+toss` to the sample and its two argument fields at axes 6, 12 and 13, repeating the three edits 8,192 times. Each edit starts from the same type. The second row passes the original hold. The third runs `+play` on 2,048 parsed calls to the gate. Each build boots twice from independent copies of the same Kelvin 135 fake ~zod checkpoint. Builds rotate on one physical core for a warm-up and eleven measured trials. The timer covers evaluation. The complete ordered result is jammed and hashed after timing, and all three digests agree in each comparison.

| Workload | Develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b), ms | Previous review [8300a5d7b2](https://github.com/yapishu/vere/commit/8300a5d7b2b0d794ca45f44185e77e6a95c38183), ms | Review, ms | Change vs previous review |
|---|---:|---:|---:|---|
| 24,576 edits of the resolved gate | 175.840 / 172.642 | 11.233 / 9.912 | 8.011 / 7.547 | 28.7% / 23.9% less |
| Same edits of the original hold | 235.297 / 222.582 | 148.040 / 144.014 | 150.020 / 142.099 | 1.3% more / 1.3% less |
| Infer the type of 2,048 parsed calls | 73.141 / 65.828 | 9.807 / 8.176 | 8.772 / 8.429 | 10.6% less / 3.1% more |

After the last workload, combined king and worker PSS is 131.3 MiB on the preceding review across both boots, 131.6 / 131.5 MiB on this change and 166.5 / 166.6 MiB on develop.

**Compiler inputs.** Record 32 single-arm `+toss` cores and the original Hoon results from each of three compilations. Sample every 2,701st call in Hoon, every 953rd in Lull and every 697th in Zuse, beginning halfway through each interval. The sample includes wings that need the existing lookup. In each restored worker, replay each captured call through Nock in eight batches of 24. Discard the first batch and sum the per-call medians. Across six rounds alternating the run order, the median time for all 96 calls is 37.61 µs on the preceding review and 32.30 µs on this change, a 14.1% reduction. All six paired rounds favor the change, with reductions from 3.5% to 19.6%. Both loom widths return the recorded outputs.

**Whole compilations.** The first series rotates three release binaries through four trials each while replay audits run. Two further series compare the signed review binaries on one physical core. The first alternates their order over six trials. The second runs each compiler workload on three binaries in all six orders, including a separate traversal prototype. The table gives the signed revisions in both comparisons. Each timed run starts from a copy of its pre-compile checkpoint. Whole compiler times vary across series.

| Workload | Develop / preceding review / review, s | First follow-up, preceding → review, s | Second follow-up, preceding → review, s |
|---|---:|---:|---:|
| Hoon | 12.219 / 4.224 / 4.330 | 3.686 → 3.826 | 3.497 → 3.452 |
| Lull | 9.339 / 2.645 / 2.513 | 2.462 → 2.503 | 2.329 → 2.326 |
| Zuse | 3.802 / 1.565 / 1.439 | 1.383 → 1.370 | 1.337 → 1.333 |

Cold replay through event 143 swaps cores between the two builds. The preceding review takes 99.12 / 116.39 s and this change takes 100.03 / 106.64 s. Peak process RSS is 816.1 / 816.3 MiB for the two builds.

**Correctness.** A diagnostic worker compares each edit handled by the new walk with the original Hoon `+toss` during full Hoon, Lull and Zuse compilation. All 119,810 / 80,262 / 46,264 products agree on each loom width. Those are 92.4%, 85.9% and 91.1% of the respective single-arm calls. A generated matrix exercises 6,048 combinations per width, including faces, hints, voids, forks, holds, core access modes and large axes. All 816 directly handled combinations agree with Hoon. The other 5,232 go through the existing lookup.

Eight native test suites pass on each loom width. Both widths match develop on the canonical lengths and SHA-256 digests for the bootstrap core and all 155 cold and checkpoint replay products (33.28 GB), and for all six compiler-window event products (1.44 GB). Develop resumes the checkpoint written by the candidate at event 241 and replays through event 249.

<a id="change-fce5bc4826"></a>

### Expand held types inside the active redo traversal

Hoon’s `+redo` copies field names from a reference type onto a subject type. When a subject hold needs expansion, the registered `+dext` arm calls the compiler’s `+repo` with the current recursion environment and diagnostic frame. The traversal continues with the expansion and restores the original hold when the result equals that expansion. The local arm checks its complete entry subject and reuses the compiler’s existing memo table. [Hoon hold rule](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10723-L10738)

- [fce5bc4826](https://github.com/yapishu/vere/commit/fce5bc4826ce2d16a732777453a5e8147cc99db4) — jets: expand subject holds inside the active redo traversal

**Running Dojo.** Each input contains a hold whose gene returns a cell type with a distinct atom. The reference gives the atom field a name. The repeated-input control reuses the first pair 2,048 times. The HTML workload compiles the parsed HTML entity table against Zuse. Each binary starts from a copy of the same Kelvin 135 fake ~zod checkpoint. Evaluation runs serially on one physical core in rotating order. The timer excludes hashing, and the complete ordered result has the same jam digest on every build. The two boots contribute seven and eight trials after warm-up. [HTML entity module](https://github.com/tloncorp/tlon-apps/blob/1bf1036c8f0ce1e9256cd75821f17dee069c6d56/desk/lib/de-html/entities.hoon)

| Workload | Develop, ms | Previous review, ms | Review, ms | Change vs previous review |
|---|---:|---:|---:|---:|
| 2,048 distinct holds | 24.941 | 16.708 / 16.852 | 4.660 / 4.679 | 72.1% less / 72.2% less |
| 2,048 identical inputs | 0.692 | 0.487 / 0.526 | 0.456 / 0.460 | 6.4% less / 12.5% less |
| Compile HTML entity table | 20,795.899 | 110.313 / 106.792 | 104.865 / 105.962 | 4.9% less / 0.8% less |

Median combined king and worker PSS after the HTML workload is 312.6 MiB on develop, 244.4 / 244.9 MiB on the preceding review and 244.9 / 245.6 MiB on this change.

**Compiler replays.** Each release binary prepares its own checkpoint immediately before each recorded Dojo command. Five rotating trials compare all three binaries. Eight additional paired trials alternate the two review revisions on one physical core. A separate six-round series measures thread CPU from the public `+redo` memo lookup through completion, subtracting nested `+redo` invocations to count each interval once. The whole-compiler columns use the uninstrumented binaries.

| Compiler | CPU inside `+redo`, previous → review, ms | Change in `+redo` | Whole compiler, develop / previous / review, s | Paired whole compiler, previous → review, s | Change in paired trials |
|---|---:|---:|---:|---:|---:|
| Hoon | 1,167.9 → 1,001.8 | 14.2% less | 12.244 / 3.973 / 3.891 | 3.634 → 3.479 | 4.3% less |
| Lull | 252.4 → 210.6 | 16.5% less | 9.743 / 2.740 / 2.689 | 2.368 → 2.344 | 1.0% less |
| Zuse | 257.4 → 208.7 | 18.9% less | 3.993 / 1.559 / 1.411 | 1.352 → 1.304 | 3.6% less |

In a separate six-round CPU measurement on another physical core, Hoon takes 15.2% less time inside `+redo`, Lull 16.4% less and Zuse 16.4% less.

Cold replay from bootstrap through event 143 swaps cores between two rounds. The preceding review takes 107.10 / 107.11 seconds and this revision takes 109.94 / 105.82 seconds. Median peak process RSS is 816.2 and 816.1 MiB, respectively.

**Saved ships.** The preceding review compiles the HTML module and saves its ship. Each release reopens a copy and recompiles the persisted source on the same core. Across eleven alternating trials after warm-up the median is 107.166 ms on the preceding review and 105.367 ms on this revision, with the same digest. The local arm retains the registration name stored in the checkpoint. In the other direction, develop reopens a checkpoint written by this revision and completes events 242–249.

**Correctness.** On each loom width, the native local arm and the original Hoon battery agree on all 11,825 accepted calls during Hoon compilation, 4,899 during Lull and 3,636 during Zuse. A separate 6,144-case comparison runs each input on independent child roads and checks the complete returned noun, including 4,224 error traces. The cold-expansion path runs in all 4,224 exits and 384 successful cases. Inputs include active holds, faces, hints, forks, failing genes in both fields and an inherited diagnostic frame.

Eight native suites pass on both loom widths. Each width matches develop’s canonical jam lengths and SHA-256 digests for the bootstrap core and all 155 replay products (33.28 GB), as well as all six compiler-window products (1.44 GB).

<a id="change-9c79576c45"></a>

### Type emptiness under faces and hints

Hoon’s `+redo` copies field names from a reference type onto the subject. When the reference is a union, it tests which alternatives overlap the subject. Field names and diagnostic hints leave the set of possible nouns unchanged. The runtime follows these wrappers to test whether the underlying primitive type is empty and keeps the complete reference for constructing the result. For an unresolved payload it looks up the original type in the compiler’s existing nesting table. [Hoon nesting rule](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10460-L10477)

- [9c79576c45](https://github.com/yapishu/vere/commit/9c79576c45d22767e728b97ce090363b92f8b6c2) — jets: look through faces and hints when checking type emptiness

**Running Dojo.** Each ship starts from a copy of the same Kelvin 135 fake ~zod checkpoint. Each of the 2,048 subjects is a cell with a distinct singleton atom in its head. Its reference is a union of two cells with named tails. One workload puts a singleton atom inside the named field and the other puts a union of two atoms there. Each release runs on the same physical core in rotating order within a boot. The two boots contribute nine and six trials per build after warm-up. Develop runs in the second boot. The Dojo timer excludes hashing. Each full result has the same jam digest across builds and boots. [HTML compiler input](https://github.com/tloncorp/tlon-apps/blob/1bf1036c8f0ce1e9256cd75821f17dee069c6d56/desk/lib/de-html/entities.hoon)

| Workload | Develop, ms | Previous review, ms | Review, ms | Change vs previous review |
|---|---:|---:|---:|---:|
| Named atom field | 25.472 | 12.945 / 12.776 | 1.329 / 1.429 | 89.7% less / 88.8% less |
| Named union field | 33.328 | 21.278 / 21.922 | 21.129 / 22.838 | 0.7% less / 4.2% more |
| Compile HTML entity table | 19,365.470 | 98.856 / 95.234 | 94.229 / 98.001 | 4.7% less / 2.9% more |

A third boot runs during fixture migration. Its named-field median is 23.469 ms on the preceding review and 2.130 ms on this revision (90.9% less).

Median combined king and worker PSS after the HTML command is 312.5 MiB on develop, 243.8 / 247.8 MiB on the preceding review and 243.8 / 246.4 MiB on this revision. The wrapper walk uses existing traversal state.

**Compiler replays.** Each release prepares a checkpoint just before each compiler command. Five trials rotate all three builds and six further trials alternate the two review revisions. The whole-compiler timings use release binaries. A separate six-trial comparison times thread CPU inside the public `+redo` call and counts nested calls once.

| Compiler | Whole compiler, develop / previous / review, s | Paired whole compiler, previous → review, s | Change in paired trials | CPU inside `+redo`, previous → review, ms | Change in `+redo` |
|---|---:|---:|---:|---:|---:|
| Hoon | 11.919 / 3.775 / 3.622 | 3.674 → 3.435 | 6.5% less | 1,095.6 → 1,017.1 | 7.2% less |
| Lull | 10.181 / 2.588 / 2.544 | 2.428 → 2.416 | 0.5% less | 240.8 → 221.8 | 7.9% less |
| Zuse | 4.007 / 1.401 / 1.394 | 1.380 → 1.379 | within 0.1% | 241.2 → 231.7 | 3.9% less |

Cold replay through event 143 takes 96.38 / 92.56 seconds on the preceding review and 98.18 / 92.82 seconds on this revision in two core-swapped rounds. Median peak process RSS is 816.0 and 816.1 MiB, respectively.

**Correctness.** On each loom width the native local arm and its original Hoon battery agree on 10,820 calls in Hoon, 4,773 in Lull and 3,423 in Zuse. Of these, 1,245, 177 and 385 calls reach wrapped-type emptiness checks. A separate 4,096-case comparison on independent child roads covers one to eight nested faces and hints, atoms, cells, unions, holds and empty types. The wrapper walk runs in 2,304 of these cases. The two paths agree on every returned noun, including 1,472 error traces.

Eight native suites pass on both widths. Each width matches develop’s canonical jam length and SHA-256 for the bootstrap core and all 155 replay products (33.28 GB) and six compiler-window products (1.44 GB). Develop reopens the checkpoint saved by this revision at event 241 and completes events 242–249.

<a id="change-c752c28e72"></a>

### Strict subtype checks

Hoon’s `+nest` can return a boolean or raise `nest-fail` with the expected and supplied types. Its compiled arm pushes the structural verdict onto the subject, returns yes on success and executes a separate formula on failure. Vere recognizes that instruction sequence. A strict check uses the structural walker and runs the compiler’s failure formula on the exact child core where the check fails. When trying alternatives in the subject union, Hoon asks for a boolean from each alternative. The walker carries that choice into the child. [Hoon decision and diagnostic](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10410-L10457)

- [c752c28e72](https://github.com/yapishu/vere/commit/c752c28e72b0b893ff214089eb9e839d92817b9f) — jets: resume strict nesting failures in the Hoon continuation

**Running Dojo.** Each of the three subtype workloads checks 2,048 independently constructed type pairs with the strict flag set. For singleton atom type A containing integer i and B containing i+1, the cell workload checks whether a cell containing named fields of type A fits a cell with a noun head and an unsigned-atom tail. The union workload checks whether A fits the union of A and B. The flat control checks A against the noun type. A fourth workload compiles the Tlon HTML entity table. All three binaries reproduce the jam digest of each complete result. Within each boot the releases run serially on one physical core in rotating order. Timings exclude hashing and the first trial. The first boot compares the two review revisions over eight measured trials. The second boot compares all three revisions over six. Paired values in the table follow that order.

| Workload | Develop, ms | Preceding review, ms | Review, ms | Change vs preceding review |
|---|---:|---:|---:|---:|
| Named cells | 5.005 | 3.957 / 4.018 | 1.601 / 1.564 | 59.6% less / 61.1% less |
| Unions | 4.144 | 3.002 / 2.982 | 1.538 / 1.490 | 48.8% less / 50.0% less |
| Noun and atom | 1.171 | 0.973 / 0.937 | 0.831 / 0.799 | 14.6% less / 14.7% less |
| Compile HTML entity table | 19,339.993 | 101.195 / 96.909 | 101.275 / 98.372 | 0.1% more / 1.5% more |

Combined king and worker PSS after the HTML command is 311.9 MiB on develop, 245.3 / 244.8 MiB on the preceding review and 245.6 / 245.0 MiB on this revision. The check uses the existing nesting memo table.

**Application sources.** Four other unmodified Tlon libraries each compile against Zuse on the same fake-ship checkpoint. The timer covers `+mint` on the parsed source. Six paired trials and five additional three-way trials follow warm-up. Paired values follow that order. Each compiled type and formula has the same jam digest on every build. [Tlon library sources](https://github.com/tloncorp/tlon-apps/tree/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib)

| Library | Develop, ms | Preceding review, ms | Review, ms | Change vs preceding review |
|---|---:|---:|---:|---:|
| `mop-extensions` | 15.880 | 5.705 / 5.624 | 5.618 / 5.777 | 1.5% less / 2.7% more |
| `sparse` | 9.031 | 3.394 / 3.463 | 3.385 / 3.451 | 0.3% less / 0.3% less |
| `tiny` | 65.526 | 23.518 / 24.375 | 23.200 / 23.217 | 1.4% less / 4.8% less |
| `unicode` | 213.777 | 56.641 / 56.854 | 55.217 / 56.721 | 2.5% less / 0.2% less |

**Compiler replays.** Each release prepares its own checkpoint immediately before each recorded compiler command. Five trials rotate all three releases and six trials alternate the two review revisions. Self-hosted Hoon takes 1.0% less time in the paired series and 3.0% more time in the three-way series. A separate six-trial comparison times thread CPU inside top-level nesting jet invocations. Whole-compiler rows use uninstrumented releases.

| Compiler | Whole compiler, develop / preceding / review, s | Paired whole compiler, preceding → review, s | Change in paired trials | CPU inside nesting, preceding → review, ms | Change inside nesting |
|---|---:|---:|---:|---:|---:|
| Hoon | 11.262 / 3.434 / 3.535 | 3.547 → 3.510 | 1.0% less | 1,065.9 → 990.2 | 7.1% less |
| Lull | 8.929 / 2.386 / 2.307 | 2.486 → 2.461 | 1.0% less | 561.7 → 543.5 | 3.2% less |
| Zuse | 3.596 / 1.327 / 1.286 | 1.395 → 1.370 | 1.8% less | 330.9 → 310.9 | 6.0% less |

Cold replay through event 143 takes 101.66 / 99.91 / 97.25 / 107.21 seconds on the preceding review and 109.93 / 99.42 / 96.53 / 90.93 seconds on this revision. Other validation jobs share sibling hardware threads during those runs. Two further rounds on a separate pair of physical cores take 85.93 / 85.28 seconds on the preceding review and 85.68 / 84.46 seconds on this revision. The builds swap cores in each pair of rounds. Across all six rounds, median peak process RSS is 816.1 and 816.2 MiB, respectively.

**Compiler call samples.** A counting pass covers each complete compiler window. A second pass selects 64 evenly spaced nesting calls and a separate 64 evenly spaced strict calls per compiler. Each input runs five times per implementation on independent child roads with alternating order. The table sums the median time for each case on the 32-bit loom. It includes road entry and return. The two sample groups can overlap.

| Compiler | All calls, preceding → review, ms | Change | Strict calls, preceding → review, ms | Change |
|---|---:|---:|---:|---:|
| Hoon | 0.114 → 0.099 | 13.5% less | 8.875 → 8.923 | 0.5% more |
| Lull | 0.100 → 0.084 | 16.0% less | 0.861 → 0.848 | 1.5% less |
| Zuse | 0.995 → 0.957 | 3.8% less | 3.220 → 3.201 | 0.6% less |

**Correctness.** Both loom widths match the preceding review on the complete results of the independently sampled calls. The 64-bit compiler windows execute two additional nesting calls each. A second 64-bit pass locates all 384 positions sampled on the 32-bit loom by input mug and repeats the comparison there. A separate 4,096-case comparison on each width covers strict and boolean checks, first and later alternatives, holds, faces, hints, active recursion sets and nested cell failures. All 3,010 normal returns and 1,086 error traces agree. Half the inputs also run the original Hoon arm directly. The other half warm the same road with a boolean check before invoking the gate.

Eight native suites pass on both loom widths. Each width reproduces develop’s canonical jam length and SHA-256 for the bootstrap core and 155 replay products (33.28 GB), and all six compiler-window products (1.44 GB). Develop reopens the checkpoint saved by this revision at event 241 and completes events 242–249.

<a id="change-76ff110c0d"></a>

### Tagged record alternatives

When Hoon checks whether a record fits a union, each alternative sees the same record and its tag. Vere reads that tag once and shares the common suffix of each nesting memo key. For different singleton tags, the runtime checks the memo entries for the record and its head in their original order. A cached positive head still requires checking the tails. This order matters when a loose check precedes a strict check on the same road. Both can see the first check’s memo entries. [76ff110c0d](https://github.com/yapishu/vere/commit/76ff110c0d44e47518a15ef6f4c52d05b2a370a0)

Sharing the fixed tag test draws on Maranget’s treatment of repeated tests in pattern matching. Hoon’s ordered traversal and memoized judgments also determine which failures a caller sees. [Compiling Pattern Matching to Good Decision Trees](https://moscova.inria.fr/~maranget/papers/ml05e-maranget.pdf) · [Hoon nesting rules](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10410-L10457)

**Running Dojo.** Each command checks 512 records against a union of tagged records with noun payloads. Hits cycle through the tags. Misses use tags outside the union. Every query carries its own singleton payload type. Two independent Kelvin 135 fake ~zod boots provide eight measured paired trials and six three-way trials, respectively. Each series warms once and rotates releases on the same core. All three releases return the same jam digest for each result list. Absolute times below use the three-way series.

| Alternatives and outcome | Develop, ms | Preceding review, ms | Review, ms | Less time vs preceding review, two boots |
|---|---:|---:|---:|---:|
| 4, hit | 2.052 | 0.570 | 0.558 | 2.0–2.4% |
| 32, hit | 8.757 | 2.170 | 1.672 | 22.4–22.9% |
| 128, hit | 34.951 | 8.090 | 5.830 | 26.4–27.9% |
| 128, miss | 115.729 | 26.627 | 18.418 | 26.9–30.8% |

Median combined king and worker PSS after the miss workload is 137.8 MiB on develop, 124.6 MiB on the preceding review and 123.4 MiB on this revision. The paired series gives 124.6 and 123.1 MiB, respectively.

**Compiler replays.** A counter records 94,705 visits with mismatched singleton tags among 233,332 alternative visits in self-hosted Hoon, 6,910 in Lull and 58 in Zuse. The Hoon run finds an existing verdict for 13,260 of those records and for 62,398 more of their heads. The table reports median uninstrumented command times from five three-way rotations and two paired series of six and eight trials. Each release prepares its own checkpoint immediately before the compiler command.

| Compiler | Develop, s | Preceding review, s | Review, s | Paired preceding → review, s (six / eight trials) |
|---|---:|---:|---:|---:|
| Hoon | 11.398 | 3.476 | 3.691 | 3.365 → 3.336 / 3.160 → 3.075 |
| Lull | 8.958 | 2.451 | 2.411 | 2.355 → 2.310 / 2.181 → 2.195 |
| Zuse | 3.626 | 1.313 | 1.335 | 1.299 → 1.313 / 1.225 → 1.223 |

Self-hosted Hoon takes 6.2% more time in the three-way comparison, 0.8% less in the six paired trials and 2.7% less in the eight paired trials. Whole-compiler timing shows no consistent improvement across these runs.

In a separate six-trial comparison, a thread CPU timer covers subject-union checks with a fixed singleton tag on the supplied record and alternatives on both sides of the union tree’s root. The timer subtracts nested union visits. Another six-trial comparison times complete top-level nesting calls, including recursive work.

| Compiler | Timed union calls | Union CPU, preceding → review, ms | Change | All nesting CPU, preceding → review, ms |
|---|---:|---:|---:|---:|
| Hoon | 3,740 | 215.27 → 207.18 | 3.8% less | 990.41 → 982.62 |
| Lull | 193 | 9.20 → 8.94 | 2.8% less | 547.37 → 540.63 |
| Zuse | 5 | 0.02 → 0.02 | 1.2% less | 315.86 → 310.53 |

Timing just the alternative checks whose singleton tags differ gives Hoon 84.01 → 73.46 ms (12.6% less time over 94,705 visits), Lull 7.03 → 6.76 ms (6,910 visits), Zuse 0.08 → 0.08 ms (58 visits). Each check is bracketed by two thread CPU timer reads. The figures are six-trial medians. Classification of the fixed tag and each alternative occurs outside the timer in both builds.

A second pass captures evenly spaced real calls with fixed tags on a 32-bit loom. Each sample runs five times per revision on fresh child roads, in alternating order. The table sums per-input medians and includes road entry and return. Small and large unions are sampled independently.

| Compiler | Calls with 1–7 alternatives | Preceding → review, ms | Calls with 8+ alternatives | Preceding → review, ms |
|---|---:|---:|---:|---:|
| Hoon | 64 | 45.819 → 45.877 | 64 | 78.593 → 78.249 |
| Lull | 64 | 17.480 → 17.938 | 64 | 43.114 → 43.301 |
| Zuse | 64 | 22.184 → 22.378 | 0 | — |

Five measured trials after warm-up compile four unchanged Tlon libraries against Zuse in Dojo. Median times on the preceding review and this revision are `mop-extensions` 5.68 → 5.53 ms, `sparse` 3.28 → 3.39 ms, `tiny` 22.69 → 22.58 ms, `unicode` 54.50 → 54.93 ms. The compiled types and formulas have matching jam digests. [Tlon library sources](https://github.com/tloncorp/tlon-apps/tree/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib)

Cold replay through event 143 takes 106.34 / 100.26 seconds on the preceding review and 97.75 / 99.01 seconds on this revision. The builds exchange cores between the two rounds. Median peak process RSS is 816.2 and 816.4 MiB, respectively. Other verification jobs run on the host during these measurements.

**Correctness.** On each loom width, 288 compiler union calls sampled across Hoon, Lull and Zuse return the same complete products in five independent child-road trials per revision. Another 4,096 cases on each width compare 2,641 normal returns and 1,455 errors, including complete error nouns. These cover zero and indirect tags, different auras, nested holds, malformed trees, the recursion boundary, active recursion sets and entries already present in the nesting memo. 640 inputs request a second strict check on the same road, 3,584 start with a seeded verdict, and 384 also run the original Hoon arm.

Eight native suites pass on each loom width. Both widths reproduce develop’s canonical jam lengths and SHA-256 for the bootstrap core and 155 replay products (33.28 GB) and all six compiler-window products (1.44 GB). Develop reopens this revision’s saved checkpoint at event 241 and completes events 242–249.

<a id="change-bb13666ea0"></a>

### Type intersection

Hoon uses `+fuse` to compute the type common to two descriptions of a noun. On Kelvin 135, Vere intersects atoms and cell fields directly, distributes over unions in traversal order, and preserves field names and hints. The walker calls the supplied compiler’s `+repo` arm to expand cores and holds. It carries Hoon’s recursion set through those expansions. When the walker encounters a repeated pair, an unrecognized form or its recursion bound, it resumes the original Hoon trap with both types and the current set. The public gate uses its ordinary memo entry. [bb13666ea0](https://github.com/yapishu/vere/commit/bb13666ea04126c243f501a4211fe44e87537d1c) · [Hoon intersection rules](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9621-L9658)

The structural approach draws on the use of tree-language intersection in type checking. Here the result also preserves the exact Hoon type noun, including its field names and union representation. [Hosoya and Pierce, *Regular expression pattern matching for XML*](https://doi.org/10.1017/S0956796802004410)

**Live Dojo.** On Kelvin 135 fake ~zods, the timer covers applying `+fuse` to prebuilt input pairs. Each query supplies its own singleton payload type. A 64-way hit selects one matching tag and a miss selects none. In the union-against-union case, twelve of sixteen tags match. Each held type expands to a tagged record. The gate returns a list of types. The workload checks the expected products, then hashes each timed result outside the timer. Absolute medians use six three-way trials after warm-up. Eight paired trials on a separate boot give the second incremental comparison. Releases rotate on one physical core in each series.

| Intersections per command | Develop, ms | Preceding review, ms | Review, ms | Less time vs preceding review, two boots |
|---|---:|---:|---:|---:|
| 256 records against 4 alternatives, hit | 1.089 | 0.790 | 0.156 | 80.3–80.7% |
| 256 records against 64 alternatives, hit | 13.389 | 9.958 | 0.974 | 90.2–90.5% |
| 256 records against 64 alternatives, miss | 13.370 | 9.969 | 0.989 | 90.0–90.1% |
| 128 pairs of 16-way and 12-way unions | 20.663 | 16.038 | 1.980 | 87.5–87.7% |
| 512 held types against records | 1.397 | 0.971 | 0.700 | 28.0–29.9% |

After the held-type command, median combined king and worker PSS is 136.9 MiB on develop, 122.3 MiB on the preceding review and 121.8 MiB on this revision.

**Compiler replays.** Instrumented builds time the outermost `+fuse` jet calls on one core over six alternating trials. Release builds separately time the complete recorded compiler commands. Each build prepares a checkpoint immediately before the command. Five trials rotate all three releases. Two further series alternate the two review builds for six and eight trials.

| Compiler | Calls to `+fuse` | Gate CPU, preceding → review, ms | Less gate time | Whole command, develop / preceding / review, s | Paired whole command, preceding → review, s |
|---|---:|---:|---:|---:|---:|
| Hoon | 10,433 | 195.13 → 72.08 | 63.1% | 11.946 / 3.935 / 3.658 | 3.639 → 3.338 / 3.253 → 3.088 |
| Lull | 7,461 | 34.10 → 30.18 | 11.5% | 9.766 / 2.583 / 2.664 | 2.397 → 2.467 / 2.276 → 2.234 |
| Zuse | 2,323 | 17.45 → 16.29 | 6.6% | 3.823 / 1.405 / 1.408 | 1.373 → 1.324 / 1.268 → 1.264 |

The complete self-hosted Hoon command takes 5.1–8.3% less time than the preceding review across the three series. Lull and Zuse each move in both directions.

Median peak process RSS for the self-hosted Hoon compile is 217.0 MiB on develop, 217.6 MiB on the preceding review and 217.6 MiB on this revision.

During Hoon compilation, five intersections exceed a traversal bound of 2,048 nodes or 48 levels. A counting pass identifies all five by their call positions and input mugs (31-bit noun hashes). Timing only those positions in six alternating trials gives **62.75 → 9.64 ms** in total (84.6% less). Four distinct innermost `+mint` calls enclose the five intersections. A separate six-trial run times those complete compiler calls and gives **75.07 → 20.36 ms** (72.9% less). Both releases see the same input and product mugs at the measured `+mint` positions.

A broader sample takes 48 evenly spaced public memo misses with a hold or hint against a cell, and 48 other misses, from each compiler. Each actual call runs three times on independent child roads per implementation, with rotating order. Summed per-input medians on the 32-bit loom are 55.18 ms on the preceding review and 52.80 ms on this revision (4.3% less). These times include road entry, cold expansion and return.

For four unmodified Tlon libraries compiled against Zuse, the median of six live `+mint` trials after warm-up is `mop-extensions` 5.94 → 6.16 ms, `sparse` 3.63 → 3.59 ms, `tiny` 25.12 → 24.26 ms, `unicode` 57.89 → 59.98 ms, in preceding-review and current-review order. Each compiled type and formula has the same jam digest. [Tlon sources](https://github.com/tloncorp/tlon-apps/tree/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib)

| Cold fake ~zod replay through event 143 | Develop | Preceding review | Review |
|---|---:|---:|---:|
| Wall time, core 1 | 320.54 s | 85.47 s | 83.72 s |
| Wall time, core 2 | 304.00 s | 90.17 s | 94.22 s |
| Median peak process RSS | 1145.1 MiB | 816.3 MiB | 816.4 MiB |

Against the preceding review, cold wall time is 2.0% less on the first core and 4.5% more on the second. The full review stack takes 73.9% and 69.0% less time than develop on the same two cores.

Each replay starts from its own copy of the same frozen event log without a checkpoint. Each physical core runs all three binaries, in opposite orders. An earlier pair of core-swapped runs overlaps linking and verification jobs. Those wall times are 212.99 / 180.03 seconds on the preceding review and 112.82 / 176.51 seconds on this revision.

**Correctness.** On both 32- and 64-bit looms, each of the 288 sampled compiler calls matches both the preceding review and direct evaluation of the Hoon arm on complete products. A further 4,096 cases per width match on 3,338 normal returns and 758 errors, including complete error nouns and observed memo values. These cover disjoint heads with failing tails, indirect atoms, faces, hints, unions, malformed trees, recursive holds, altered `+repo` arms and the native depth boundary. The 512 unseeded cases also run the original Hoon arm. The other 3,584 seed existing `+fuse` or `+rest` entries.

Eight native suites pass on each loom width. Each width reproduces develop’s canonical jam length and SHA-256 for the bootstrap core and all 155 replay products (33.28 GB) and all six compiler-window products (1.44 GB). Develop reopens the checkpoint saved at event 241 and completes events 242–249.

<a id="change-23f81a0172"></a>

### Shared tree folds

The partial Nock interpreter tracks which paths block a result. Its `+squash:musk` gate visits a binary stencil and combines the sets of blockers at its leaves. One stencil captured during cold replay has **46,433 distinct branches** and depth 450. Expanding each occurrence separately visits **10,477,595 nodes**. Many paths lead to the same cell. [Hoon stencil fold](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7202-L7211)

Vere evaluates recognized two-state folds directly over this shared structure. It computes the sixteen possible binary truth tables together. It then proves how the gate merges each of the four possible pairs of leaf values and selects the corresponding result. A bounded postorder walk remembers child pairs that multiple paths can reach, including pairs held on older allocation roads. A hit grants more traversal work. Once the table reaches 4,096 entries, a new generation reuses the same storage. Each scan starts a fresh generation. A second distinct nonzero leaf, an opaque operation or a traversal limit returns control to ordinary Nock. [23f81a0172](https://github.com/yapishu/vere/commit/23f81a0172cc03f50be8740233abce33347112a3) · [Lohrey and Maneth, *The complexity of tree automata and XPath on grammar-compressed trees*](https://doi.org/10.1016/j.tcs.2006.07.024)

**Cold replay through event 143.** Instrumented builds time the outermost recognized `%half` calls to `+squash:musk`. The timer measures worker-thread CPU, including ordinary Nock execution when a fold defers. Input and result mugs are recorded outside the timer. In a separate replay, the SHA-256 of every observed battery’s canonical jam matches that of the gate evaluated by name in Dojo. All four pairs of replays agree on the ordered inputs and results for **1,189 calls**. The builds exchange physical cores between trials.

| Outermost fold CPU | Preceding review, s | Review, s | Less time |
|---|---:|---:|---:|
| Median of four replays | 5.153 | 1.005 | 80.5% |

Uninstrumented releases replay the complete frozen Kelvin 135 fake ~zod from bootstrap on two physical cores in opposite build orders. Median wall time is **335.00 / 97.22 / 95.94 s** for develop / preceding review / this revision. Peak process RSS is **1145.1 / 816.4 / 816.3 MiB** in the same order. A separate series starts both reviews together, exchanges cores each round and gives **93.33 → 90.39 s** (3.2% less). This revision finishes first in all four pairs. Median peak RSS in the paired series is **816.5 → 816.3 MiB**. Other verification jobs run on the host.

**Live Dojo.** Each command folds a prebuilt stencil. A shared layer attaches the same depth-10 subtree to another branch. The result must equal the expected singleton set, and the canonical jam digest is checked outside the timer. Six trials after warm-up rotate three binaries on one core. Eight trials on a second boot compare the two reviews.

| Stencil | Develop, ms | Preceding review, ms | Review, ms | Less time vs preceding review, two boots |
|---|---:|---:|---:|---:|
| Balanced, depth 6 | 0.0310 | 0.0160 | 0.0140 | 10.3–12.5% |
| Balanced, depth 14 | 5.8125 | 0.7360 | 0.6705 | 8.9–12.2% |
| 300 shared layers | 103.7025 | 1.6815 | 0.0715 | 95.5–95.7% |
| 500 shared layers | 177.1420 | 4.7715 | 0.0980 | 97.9–98.2% |

After the 500-layer command, median combined king and worker PSS is 133.7 / 119.9 / 121.7 MiB in the three-way run and 123.5 / 121.7 MiB for the two reviews in the paired run. The fold table and traversal stack together reserve 76 KiB on the 32-bit loom and 144 KiB on the 64-bit loom. The preceding table reserves 96 and 128 KiB respectively.

**Partial Nock evaluation.** A second live workload evaluates the identity formula `[0 1]` against a partial subject using `+araw:musk`, then uses `+abet:musk` to return the complete value or the list of blocking paths. Both builds reproduce the expected result for each input, including a union of two different block sets and a leaf that forces a thunk. The timer covers both gate calls. Values are medians of seven paired trials after warm-up. [Partial Nock result normalization](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L6740-L6775)

| Input stencil | Preceding review, ms | Review, ms | Less time |
|---|---:|---:|---:|
| Balanced, depth 14 | 1.066 | 0.918 | 13.9% |
| 300 shared layers | 2.758 | 0.115 | 95.8% |
| 500 shared layers | 7.676 | 0.127 | 98.3% |
| 300 shared layers plus a second block set | 2.748 | 0.119 | 95.7% |
| 500 layers of empty blocks | 1.038 | 0.033 | 96.8% |
| 300 shared layers plus a resolved lazy leaf | 2.722 | 0.124 | 95.4% |

**Compilers.** Five trials rotate the release binaries on one core, from each build’s own checkpoint immediately before the command. Times cover the recorded Dojo evaluation.

| Compiler | Develop, s | Preceding review, s | Review, s | Change vs preceding review |
|---|---:|---:|---:|---:|
| Self-hosted Hoon | 11.910 | 3.308 | 3.375 | 2.0% more |
| Lull | 9.605 | 2.326 | 2.317 | 0.4% less |
| Zuse | 3.882 | 1.357 | 1.342 | 1.1% less |

**Correctness.** On each loom width, twenty shared tree shapes captured during cold replay supply 640 full-root comparisons against an independent bottom-up evaluator and 2,560 smaller comparisons against scalar Nock. These cover all sixteen binary truth tables in direct and curried gates. Another 131,077 calls alternate products across the generation boundary, and 48 cross-road cases exercise depths immediately around the 1,024-frame limit. Eight native suites pass on each loom width.

Both widths reproduce develop’s canonical jam lengths and SHA-256 hashes for the bootstrap core and 155 replay products (33.28 GB) and six compiler-window products (1.44 GB). Develop reopens a checkpoint saved by this revision at event 241 and completes events 242–249.

<a id="change-0ed82ca73a"></a>

### Compile literal subject prefixes

A Hoon gate builder often returns `[battery sample context]` with a quoted battery, a quoted default sample and the calling subject as context. The Nock compiler recognizes programs that prepend up to sixteen quoted heads to the subject. It stores the heads in construction order and emits one instruction. The interpreter builds the cells in pairs and can return the product of a soft arm call directly to its caller. A literal `%fast` hint still runs at its own registration site. Computed heads, other hints and effects use ordinary Nock. The general technique of combining interpreter instructions is described by Casey, Ertl and Gregg. [0ed82ca73a](https://github.com/yapishu/vere/commit/0ed82ca73ac6bf14f93d0b45a6208ba353e8ca49) · [Optimizing indirect branch prediction accuracy in virtual machine interpreters](https://doi.org/10.1145/1286821.1286828)

**Frequency.** The instruction executes 256,596,346 times during event evaluation in cold replay through event 143, including 245,499,406 two-head constructions. It executes 8,237,136 times during the self-hosted Hoon window, 6,550,818 during Lull and 4,440,362 during Zuse. Counts come from separate instrumented builds. Each evaluation uses the current subject.

**Calls inside the compilers.** The first timer starts after ordinary kick dispatch selects a soft arm and stops when its constructed noun is back on the caller’s stack. It samples one in 1,021 non-tail soft calls and retains literal constructors. A second timer starts before kick dispatch and stops at the next arm call, after the caller replaces the sample. This second measurement covers the construction, caller field read and sample edit in 5,368 Hoon, 3,953 Lull and 3,114 Zuse sequences per trial. The ordered sample ordinals and input and output mugs agree between builds. The table gives the median of per-trial median timestamp-counter ticks on the same x86-64 core, across four and six paired trials respectively.

| Compiler | Constructor samples per trial | Construction, ticks before → after | Less time | Through sample replacement, ticks before → after | Less time |
|---|---:|---:|---:|---:|---:|
| Self-hosted Hoon | 8,037 | 237 → 161 | 32.1% | 332 → 298.5 | 10.1% |
| Lull | 6,438 | 230 → 157 | 31.7% | 338 → 305 | 9.8% |
| Zuse | 4,362 | 219 → 144 | 34.2% | 297 → 268 | 9.8% |

**Whole workloads.** Five release trials rotate the binaries on one core from checkpoints prepared by each binary immediately before the command. A second series alternates the two reviews for ten paired trials. The Dojo timer covers the whole evaluation.

| Complete compiler command | Develop, s | Preceding review, s | Review, s | Change, three builds | Change, paired reviews |
|---|---:|---:|---:|---:|---:|
| Self-hosted Hoon | 12.164 | 3.450 | 3.431 | 0.5% less | 2.9% less |
| Lull | 9.859 | 2.493 | 2.620 | 5.1% more | 5.3% less |
| Zuse | 3.832 | 1.318 | 1.329 | 0.9% more | 2.2% less |

Cold fake ~zod replay through event 143 takes **95.28 → 86.37 s** (9.4% less) across three paired trials in alternating order on one core. Upstream develop takes 347.37 s in a separate three-core rotation. Median peak RSS is 1145.0 MiB on develop, 816.3 MiB on the preceding review and 816.4 MiB on this revision.

**Live Dojo.** Each case warms once and runs seven timed trials per boot on one core. The first boot rotates develop and both reviews. The second compares the two reviews in reverse initial order. The timer ends before hashing the complete product. The closure workload closes its door on a fixed context because the interactive Dojo subject differs between ships. The file-history workloads use 24 Arvo revisions. All 12,251 successful path lookups also match the Git blob identifiers row by row.

| Live Dojo workload | Develop, ms | Preceding review, ms | Review, ms | Change, first boot | Change, second boot |
|---|---:|---:|---:|---:|---:|
| Build 8,192 closures on a captured atom | 0.619 | 0.397 | 0.400 | 0.8% more | flat |
| Build 8,192 map lookup gates | 1.013 | 0.653 | 0.596 | 8.7% less | 11.4% less |
| Apply 8,192 map lookup gates | 1.847 | 1.000 | 0.895 | 10.5% less | 7.6% less |
| Look up 12,251 Arvo paths | 4.439 | 2.680 | 2.595 | 3.2% less | 2.8% less |
| Test membership of 12,251 paths | 4.419 | 2.961 | 2.582 | 12.8% less | 7.7% less |
| Look up 12,251 absent paths | 5.080 | 3.065 | 3.261 | 6.4% more | 5.3% less |
| Count changed entries across 23 revision pairs | 4.650 | 2.909 | 3.014 | 3.6% more | 0.2% less |
| Parse complete Clay source | 508.065 | 264.437 | 272.227 | 2.9% more | 2.0% less |
| Parse complete Lull source | 327.951 | 175.055 | 167.340 | 4.4% less | 3.7% less |

After comparing adjacent revisions, median combined king and worker PSS is 214.8 → 214.2 MiB on the first boot and 212.6 → 212.8 MiB on the second.

**Correctness.** Eight native suites pass on each loom width. A scalar-Nock comparison checks 4,988 products per width across literal binds, literal cells and mixed spines, including lengths sixteen and seventeen. Another 32 evaluations alternate virtual namespaces while constructing a noun with a scry. The bootstrap core and 155 replay products reproduce develop’s canonical jam lengths and SHA-256 hashes (33.28 GB), as do six compiler-window products (1.44 GB) on both widths. Develop reopens a checkpoint saved by this revision at event 241 and completes events 242–249. A bytecode version change causes each reader to rebuild saved programs when switching binaries.

<a id="change-bddf8ae0dc"></a>

### Search child roads for registered batteries

Vere searches the cold jet registry for a core’s battery to find its registered location. A child road with zero entries advances directly to its parent. A populated road gets the usual lookup, so the nearest registration wins. Each search reads the current entry count. A miss on every child reaches the home registry. [bddf8ae0dc](https://github.com/yapishu/vere/commit/bddf8ae0dcc0529a3844578fb4660ba26cc957b0)

**Compiler traces.** Across three Kelvin 135 fake ~zod compiler commands, 48–57% of sampled runtime hash-table lookups go to empty tables. A common registry search visits three empty child roads on the way to a populated ancestor. The table below times the complete battery search, sampling every 63rd call during event evaluation. The builds agree on the ordered battery mugs and hit or miss at all sampled positions. Ticks are x86-64 timestamp-counter readings. Each trial divides total ticks by sampled searches. The table gives medians across seven paired trials, with percentage reductions calculated within each pair.

| Compiler | Sampled searches | Hits | Preceding review, ticks | Review, ticks | Less time |
|---|---:|---:|---:|---:|---:|
| Self-hosted Hoon | 15,669 | 1,018 | 234.1 | 175.4 | 25.7% |
| Lull | 14,552 | 449 | 214.6 | 167.6 | 20.9% |
| Zuse | 9,448 | 814 | 202.4 | 162.1 | 20.2% |

During cold replay through event 143, the same instrumentation samples 619,848 registry searches, including 170,110 hits. The sampled searches take 8.6% less time across three pairs.

**Road depth.** The public site-registration check probes 1,024 prehashed batteries 128 times, with equal numbers of hits and misses in the home registry. Hashless mode isolates the cold registry. Each row gives median milliseconds for 131,072 checks across eight alternating pairs, holding the batteries and the home registry fixed. In the populated-child control, each child holds a registration for a different battery.

| Child roads above home | Preceding, 32-bit | Review, 32-bit | Paired change | Preceding, 64-bit | Review, 64-bit | Paired change |
|---|---:|---:|---:|---:|---:|---:|
| Home only | 0.960 | 1.030 | 6.7% more | 1.028 | 1.065 | 4.5% more |
| One empty | 1.511 | 1.134 | 25.2% less | 1.529 | 1.149 | 25.1% less |
| Three empty | 2.386 | 1.307 | 45.4% less | 2.354 | 1.289 | 45.3% less |
| Five empty | 3.301 | 1.433 | 56.7% less | 3.246 | 1.393 | 57.4% less |
| Three populated | 2.408 | 2.469 | 1.9% more | 2.354 | 2.405 | 2.1% more |

**Whole compilers.** Six rounds rotate develop and both review release binaries on one physical core. Each binary starts from its own checkpoint immediately before the command. Seven further pairs compare the two review binaries on the same core after the other replay measurements finish. The timing columns are medians in seconds. The last two columns give the median within-pair change for each series.

| Compiler | Develop, s | Preceding review, s | Review, s | Six rounds | Seven further pairs |
|---|---:|---:|---:|---:|---:|
| Self-hosted Hoon | 11.342 | 3.302 | 3.367 | 2.4% more | 0.2% less |
| Lull | 9.160 | 2.367 | 2.340 | 1.3% less | 0.5% less |
| Zuse | 3.615 | 1.324 | 1.328 | 0.5% less | 0.4% less |

**Cold replay and memory.** Four pairs of release binaries replay the same fake ~zod log through event 143 without a checkpoint, rotating between two physical cores. Median wall time is 88.82 s on the preceding review and 88.57 s on this revision. The median within-pair change is 0.7% more. Peak RSS is 816.1 and 816.4 MiB respectively. The search adds no fields to the road, table or noun.

**Products.** Nested-road tests give the same battery three different hook products. Lookup selects the innermost registration, finds the parent after a deletion and finds the home registration through empty children. Both loom widths pass eight native suites and match develop’s canonical jam lengths and SHA-256 hashes for the bootstrap core and 155 replay event products (33.28 GB), plus six compiler-window products (1.44 GB). Develop opens the candidate’s checkpoint at event 241 and completes events 242–249.

<a id="change-237752965a"></a>

### Hash scalar atoms from their significant words

**Incremental.** Vere hashes a direct atom or an explicit word with MurmurHash3 using its numerical value and significant byte count. The runtime and off-loom noun arena use the same word mixing and zero-hash retry. This uses no per-noun storage. [237752965a](https://github.com/yapishu/vere/commit/237752965a54e0c4ccaa4c3d102a4c87797c74d9)

**Live Dojo.** Three release ships rotate on a single core. Each boot warms once and runs ten measured trials. The timer surrounds the Hoon gate and the complete products agree across builds by SHA-256 of jam. The table gives medians in milliseconds on the default 32-bit loom. The preceding review includes [bddf8ae0dc](https://github.com/yapishu/vere/commit/bddf8ae0dcc0529a3844578fb4660ba26cc957b0).

| Workload | Develop | Preceding review | This revision | Change vs preceding | Second boot |
|---|---:|---:|---:|---:|---:|
| Hash 20,000 integers | 0.383 | 0.279 | 0.270 | 3.1% less | 9.7% less |
| Compare 20,000 integer pairs with `+mor` | 0.714 | 0.604 | 0.486 | 19.4% less | 15.5% less |
| Look up 20,000 integer keys | 10.289 | 7.182 | 6.870 | 4.3% less | 0.1% less |
| Build a map of 20,000 entries | 13.511 | 0.732 | 0.709 | 3.1% less | 9.6% less |
| Build a set of 20,000 integers | 12.597 | 0.586 | 0.553 | 5.6% less | 7.5% less |
| Compile the CSV library | 60.973 | 17.245 | 16.854 | 2.3% less | 0.4% less |
| Parse the complete Clay source | 463.545 | 240.220 | 244.011 | 1.6% more | 5.3% more |

At the Clay reply, combined king and worker PSS is 188.6 → 188.6 MiB on the first boot and 186.7 → 187.2 MiB on the second.

**Inside the compiler.** Six rotating trials sample every 127th call to `u3r_mug` in the compiler events. Summed cycles for sampled direct atoms fall 31.0% in Hoon, 30.0% in Lull and 31.5% in Zuse. Across all sampled noun shapes, the paired median reductions are 7.6%, 9.3% and 12.7%. The ordered samples agree on input category and result. Complete event times over six separate uninstrumented trials are 3.342 → 3.327 s for Hoon, 2.427 → 2.406 s for Lull and 1.343 → 1.355 s for Zuse. On develop the corresponding times are 11.489, 9.150 and 3.763 s.

**Replay and records.** Four paired cold replays through event 143 take 89.94 → 90.25 s median wall time and 816.4 → 816.3 MiB peak RSS. Hashing the decoded nouns of 143 event records takes 120.6 → 121.2 ms on the 32-bit loom and 161.0 → 151.4 ms on the 64-bit loom. Decoding 27 Tlon JSON documents takes 4.63 → 4.64 ms and 4.64 → 4.24 ms respectively. Each corpus uses ten measured trials on one core after warm-up.

On two 64-bit Dojo boots, 20,000 `+mor` comparisons take 11.0% and 10.2% less time. Direct integer hashing ranges from 14.4% more time to 5.1% less. Map construction ranges from 12.3% less to 13.8% more. The comparison gate gives the repeatable gain on this width.

**Correctness.** The release scalar hash matches the byte routine for all 4,294,967,296 32-bit values and 16 million additional samples at 40, 48, 56 and 64 bits. A separate boundary and retry comparison passes under ASan/UBSan, on 32-bit x86, and under AArch64 and big-endian s390x emulation. Eight native suites pass per loom width. Each width reproduces develop’s canonical jam length and SHA-256 for the bootstrap, 155 replay products and six compiler-window products (34.72 GB). Develop opens the checkpoint from event 241 and completes events 242–249.

<a id="change-8f9a769e5c"></a>

### Reuse cells reconstructed from sibling slots

When a Nock formula constructs a pair by reading the head and tail of one cell, Vere projects their parent, checks that it is a cell and returns it. This removes the second walk and the pair allocation. The check preserves the Nock exit when the parent is an atom. The compiler applies the rule to positive direct sibling axes in head–tail order. This is the product η-law with a runtime cell check. [8f9a769e5c](https://github.com/yapishu/vere/commit/8f9a769e5cee8b4567625761b3a8cb9b61a88741) · [Surjective pairing](https://groups.seas.harvard.edu/courses/cs152/2024sp/lectures/sld15-curryhoward.pdf)

**Ship event records.** Of 143 jammed inputs, 141 contain both requested fields. Each release driver decodes the record once, checks both returned fields against independent slot reads and executes the compiled formula 16,384 times on that noun. The table gives median nanoseconds per evaluation over seven trials with rotating binary order. Decoding and compilation are outside the timer.

| Nock axes | Preceding review, 32-bit | Review, 32-bit | Change | Preceding review, 64-bit | Review, 64-bit | Change |
|---|---:|---:|---:|---:|---:|---:|
| 14 and 15, event tag and payload | 14.23 | 9.79 | 31.2% less | 14.47 | 9.74 | 32.7% less |
| 2 and 3, root cell | 13.87 | 5.36 | 61.3% less | 13.99 | 5.68 | 59.4% less |
| 15 and 14, reversed fields | 14.28 | 14.24 | 0.3% less | 14.55 | 14.69 | 0.9% more |
| 2 and 14, timestamp and tag | 14.55 | 14.57 | 0.1% more | 14.56 | 14.41 | 1.0% less |

**Compiler calls.** A probe counts the cell check during Hoon, Lull and Zuse compilation. At every 509th eligible field read immediately before the check, it compiles the matching two-slot formula both ways. Both programs run on the same live subject. The probe alternates timing order and verifies both returned fields on every call. Four trials agree on the ordered sample axes and parent mugs. The last column gives the median reduction in summed cycles for those sampled evaluations.

| Compiler | Cell checks | Sampled reads per trial | Less time in the sampled Nock reads |
|---|---:|---:|---:|
| Self-hosted Hoon | 480,933 | 909 | 31.6% |
| Lull | 478,630 | 896 | 30.5% |
| Zuse | 219,956 | 418 | 32.4% |

Across six release trials with bytecode rebuilt on both sides before timing, complete compiler evaluations take 2.926 → 2.932 s for Hoon, 2.121 → 2.108 s for Lull and 1.190 → 1.181 s for Zuse.

A separate four-trial release comparison rotates all three binaries on one core. Each binary prepares its own checkpoint before timing. The last column measures the cumulative review stack.

| Complete compiler command | Develop | Preceding review | Review | Less time vs develop |
|---|---:|---:|---:|---:|
| Self-hosted Hoon | 11.367 s | 3.185 s | 3.119 s | 72.6% |
| Lull | 9.123 s | 2.258 s | 2.249 s | 75.3% |
| Zuse | 3.684 s | 1.287 s | 1.234 s | 66.5% |

**Live Dojo.** Each boot processes 32,768 generated records with a compiled Nock loop, with one warm-up and eight measured trials on one core. On the first boot, projecting axes 14 and 15 takes 6.871 ms on develop, 6.611 ms on the preceding review and 4.937 ms on this revision. The second boot takes 8.099 → 6.312 ms. At the final reply of the eight-workload sequence, median combined king and worker PSS is 179.2 → 179.1 MiB on the first boot and 177.4 → 177.6 MiB on the second. All timed Dojo products match by SHA-256 of their canonical jam.

**Cold replay.** Four paired replays through event 143 rotate the reviews between two cores. Median wall time is 87.07 → 83.23 s, process CPU time in user mode is 83.65 → 82.56 s and peak RSS is 816.2 → 816.0 MiB. One upstream develop run of the same fixture takes 330.81 s and 1144.7 MiB peak RSS. Other benchmark jobs run concurrently.

**Correctness.** Eight native suites pass on each loom width. The Nock compiler suite checks 17,020 cases, including cell and atom parents at the root, short axes and literal-table boundaries. Twelve Dojo failures match develop’s complete jammed error nouns, including nested hints up to 1,024 frames. Each width matches develop’s canonical lengths and SHA-256 for the bootstrap, 155 replay products and six compiler-window products (34.72 GB). Develop reopens the saved checkpoint at event 241 and completes events 242–249.

<a id="change-008e675a30"></a>

### Borrow shared paths while editing a field

[008e675a30](https://github.com/yapishu/vere/commit/008e675a3079540428b4e3d81cd06d48c91aefa3) against [dd5abbf008](https://github.com/yapishu/vere/commit/dd5abbf0081c0d8d35a0d445609af7f94c11db0b). Nock 10 edits uniquely held cells on the current child road in place. When the final word of the axis enters a shared cell, the edit borrows its descendants and compares the leaf to the replacement by noun identity. If they match, it returns the shared subtree directly. A different replacement copies the path and retains each untouched sibling once. The C stack is bounded by one axis word on both loom widths.

**Compiled Nock on ship records.** Of 143 decoded events, 141 contain one or more fields at axes 14, 15, 28, 29, 30, 31, 59, 62 or 125. The harness compiles a Nock 10 formula for each axis and performs 4,096 edits per record and field. Each result is checked against an independently rebuilt noun before timing. Times are median totals over six alternating trials for all 364 record-and-field combinations. Decoding and compilation are outside the timer.

| Loom | Replacement | Preceding review | Review | Less time |
|---|---|---:|---:|---:|
| 32-bit | Existing field | 48.41 ms | 25.24 ms | 47.9% |
| 32-bit | Literal 42 | 43.03 ms | 42.08 ms | 2.2% |
| 64-bit | Existing field | 44.01 ms | 23.50 ms | 46.6% |
| 64-bit | Literal 42 | 40.65 ms | 39.34 ms | 3.2% |

**Observed use.** Cold replay through event 143 executes 95,370,961 general edits, excluding the specialized instructions for axes 2, 3 and 6. Sampling every 127th general edit finds the replacement already present in 12.9% of cold-replay edits, 14.7% in Hoon compilation, 15.0% in Lull and 18.0% in Zuse. Timing every 521st edit within the compiler evaluation gives 4.8%, 4.4% and 6.2% fewer cycles respectively across six rotating trials. These per-operation measurements include the timestamp overhead.

**Live Dojo.** Each run edits the same field on 32,768 distinct generated records. With one warm-up and eight measured trials on each of two fresh fake ~zod boots, writing back the value at axis 59 takes 25.8% and 22.5% less time than on the preceding review. Writing a different value at that axis takes 4.4% and 4.3% longer. Median combined king and worker PSS after the last command is 194.9 → 194.6 MiB and 194.1 → 193.1 MiB. The complete products match by canonical jam SHA-256 across binaries.

**Whole compilers.** Five release trials rotate the three builds on one core, with a checkpoint prepared by each build. A second seven-trial comparison starts the two review binaries from identical copies of a common checkpoint. Other benchmark jobs run concurrently.

| Compiler | Develop | Preceding review | Review | Common checkpoint, preceding → review |
|---|---:|---:|---:|---:|
| Self-hosted Hoon | 12.132 s | 3.600 s | 3.232 s | 3.173 → 3.200 s |
| Lull | 9.465 s | 2.360 s | 2.202 s | 2.309 → 2.229 s |
| Zuse | 3.778 s | 1.343 s | 1.280 s | 1.254 → 1.228 s |

**Cold replay.** Four paired runs rotate the two review builds between cores. Median wall time is 91.43 → 88.38 s, worker user CPU is 88.56 → 87.73 s and peak RSS is 816.0 → 815.8 MiB. One upstream develop run takes 331.94 s and 1145.0 MiB peak RSS.

**Correctness.** Nine native suites pass per loom width. A separate comparison checks 2,880 edits per width on the home road and two nested roads, including retained subtrees, cached mugs, equal but separately allocated replacements, and axes up to 384 bits deep. Fifteen invalid Dojo edits match develop's complete error nouns. Both loom widths match develop on 162 canonical lengths and SHA-256 digests over 34.72 GB of bootstrap, replay and compiler products. Develop reopens the candidate checkpoint at event 241 and completes events 242–249.

<a id="change-e8c7e899d0"></a>

### Release the subject before applying paired field edits

[e8c7e899d0](https://github.com/yapishu/vere/commit/e8c7e899d03c5f327a0d6e42a9a91eeb79049c4a) against [d79e271b09](https://github.com/yapishu/vere/commit/d79e271b09d0c646edc07e3402b248f4cee9eb29). Two nested Nock 10 edits read their replacements from the original subject. The outer edit writes into the result of the inner edit. Vere recognizes a slot target and replacements drawn from slots or quotes, with all axes in the range 1–65,535. It reads the first replacement, checks its destination, then reads the second. If the subject is consumed, Vere releases it before applying the edits in order, allowing uniquely owned cells to be updated in place. The rule handles overlapping destinations and a second replacement that reads the field just overwritten. The optimization draws on last-use reference counting. [Reinking et al., Perceus](https://doi.org/10.1145/3453483.3454032)

**Live Dojo.** A compiled Nock loop compares the heads of two tapes and advances both fields for every matching byte. Each tape contains the first 65,536 bytes of the ship’s Hoon source. With the tapes at axes 28 and 59, the loop advances them with `[10 [59 0 119] 10 [28 0 57] 0 1]`. One tape has an additional sentinel, which the harness checks after timing. A second loop advances two integer lists without comparing their heads. Each fresh Kelvin 135 fake ~zod runs one warm-up and eight timed trials per layout on a single core. The table gives median milliseconds.

| Loop and field axes | Develop | Preceding review | Review | Less time vs preceding | Second boot, preceding → review |
|---|---:|---:|---:|---:|---:|
| Compare bytes, 6 and 30 | 5.022 | 3.807 | 2.986 | 21.6% | 3.708 → 2.949 |
| Compare bytes, 28 and 59 | 7.226 | 4.942 | 3.604 | 27.1% | 5.113 → 3.308 |
| Compare bytes, 29 and 62 | 7.204 | 5.021 | 3.583 | 28.6% | 4.905 → 3.623 |
| Advance lists, 6 and 30 | 4.138 | 2.768 | 2.357 | 14.8% | 2.778 → 2.313 |
| Advance lists, 28 and 59 | 6.198 | 4.043 | 2.675 | 33.8% | 3.981 → 2.679 |
| Advance lists, 29 and 62 | 6.111 | 4.077 | 2.849 | 30.1% | 4.017 → 2.824 |

In the single-list control, the biggest change is a 5.4% slowdown at axis 6 on the first boot. The same case is 1.0% slower on the second boot. Median combined king and worker PSS after the last command is 173.2 → 172.3 MiB on the first boot and 173.2 → 172.5 MiB on the second.

**Compiler use.** Cold replay through event 143 executes 8,733,736 eligible edit pairs. Self-hosted Hoon, Lull and Zuse execute 581,276, 422,113 and 207,512 respectively in their two-event windows. Sampling every 127th pair across five rotating trials gives 12.9%, 12.3% and 5.7% fewer cycles inside the paired edit. Each sample includes timestamp overhead and matches the control on ordinal, formula mug and result mug.

**Alternative using existing bytecode.** A compiler-only version reads an unchanged field from the first edit’s product when it can prove that the field survives the write. On a third boot, this version advances the lists at axes 6 and 30 in 1.742 ms, against 2.237 ms with the paired instruction. When each list advances from the other list’s previous value, the times are 2.665 and 2.129 ms respectively. In a separate five-trial comparison on the same sampled compiler edits, the paired instruction saves 17.5%, 18.2% and 14.3% of cycles against ordinary bytecode in Hoon, Lull and Zuse. The compiler-only version saves 7.1%, 8.7% and 6.7%.

**Whole compilers.** Five trials rotate three release binaries on one core. A second seven-trial comparison rotates the two reviews on another core. Each build prepares its own checkpoint outside the timer. Other benchmark jobs run concurrently.

| Compiler | Develop | Preceding review | Review | Second series, preceding → review |
|---|---:|---:|---:|---:|
| Self-hosted Hoon | 11.930 s | 3.323 s | 3.288 s | 3.229 → 3.264 s |
| Lull | 9.528 s | 2.499 s | 2.408 s | 2.400 → 2.330 s |
| Zuse | 3.977 s | 1.339 s | 1.336 s | 1.314 → 1.295 s |

A four-build comparison that also runs the compiler-only and combined variants gives 2.758 → 2.793 s for Hoon, 1.992 → 2.029 s for Lull and 1.131 → 1.135 s for Zuse between the preceding review and the paired instruction. The incremental whole-compiler effect varies between series.

**Cold replay.** Four paired runs rotate both review builds between cores. Median elapsed time is 90.61 → 90.56 s, user CPU is 89.80 → 89.64 s and peak RSS is 815.6 → 815.7 MiB. One upstream develop run takes 336.52 s and 1145.0 MiB peak RSS.

**Correctness.** Eight native suites pass per loom width, including 17,085 Nock compiler cases. An independent scalar Nock evaluator checks a further 4,096 pairs on each width with both shared inputs and freshly allocated edit paths. Thirty-two live Dojo evaluations agree with develop on the complete result or error, including hints and scries. Both loom widths reproduce develop’s 162 canonical lengths and SHA-256 hashes across 34.72 GB of bootstrap, replay and compiler products. Develop reopens the saved checkpoint at event 241 and completes events 242–249.

<a id="change-7deaab1acb"></a>

### Compare a bound value before constructing its subject cell

[7deaab1acb](https://github.com/yapishu/vere/commit/7deaab1acbd1288615aaa01a4fc8ab05b4b3f4fc) against [58d33e1efd](https://github.com/yapishu/vere/commit/58d33e1efd078e7d5c95faaa9d96f916fd16bd7a). Nock 8 evaluates a value and binds it to the subject. When Nock 6 immediately compares that value with a field of the resulting pair, the interpreter can compare the two stack operands directly. A branch that needs the pair constructs it. A branch that selects or unpacks its components can use their existing references. The compiler recognizes a comparison of slot 2 with any slot from 2 through 65,535 when the binding consumes the incoming subject. The binding runs once and only the selected branch runs. [Stadler, Würthinger and Mössenböck, *Partial Escape Analysis and Scalar Replacement for Java*](https://doi.org/10.1145/2544137.2544157)

**Live Dojo.** The scan reads the first 65,536 bytes of the ship’s Hoon source and stops at an appended sentinel. A Hoon trap binds the next list and repeats until it equals the current list. The direct scan tests the sentinel at the head. The macro workloads call the Kelvin 135 arm `+open:ap` on every expression. One applies it once, and the other repeats until the expression stops changing, as `+chip:ut` does. Each boot rotates releases on one core. Times are median milliseconds after one warm-up. The harness compares complete jam digests after timing. [Kelvin 135 compiler loop](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9753-L9775)

| Workload | Develop | Preceding review | Review | Second boot, preceding → review |
|---|---:|---:|---:|---:|
| Fixed-point scan | 4.290 | 3.111 | 2.232 | 3.027 → 2.256 |
| Direct scan | 3.233 | 1.494 | 1.528 | 1.588 → 1.536 |
| Parsed expressions, one expansion | 0.995 | 0.375 | 0.364 | 0.367 → 0.366 |
| Parsed expressions, expand to a fixed point | 5.417 | 1.806 | 1.546 | 1.661 → 1.547 |
| Compiler inputs, one expansion | 1.651 | 0.624 | 0.609 | 0.626 → 0.635 |
| Compiler inputs, expand to a fixed point | 5.001 | 1.706 | 1.522 | 1.696 → 1.561 |

The parsed workload repeats 12 expressions 256 times. The compiler workload repeats 128 distinct inputs from self-hosted Hoon compilation 32 times. Sampling takes every 251st open call, accepts expressions with at most 96 noun nodes and at most 16 bytes per atom, and retains the first 128 distinct jams. Inputs are prepared before timing. The parsed workload has seven timed trials on the first boot and nine on the second. The other rows have nine on each boot.

Across three field layouts in a direct Nock version of the fixed-point scan, median time falls from 2.475 to 1.707 ms at axis 6, 3.005 to 2.260 ms at axis 29 and 3.298 to 2.448 ms at axis 59. A Hoon gate that compares and normalizes two fields of 65,536 records takes 0.1% more time on mixed-case source bytes and 1.4% more on the second boot. On the source-level scan boots, combined king and worker PSS after the final record workload is 182.3 → 180.8 MiB and 182.3 → 180.7 MiB.

**Compiler use.** Cold replay through event 143 executes 13,146,012 bound comparisons. A separate run samples every 251st matching guard and measures through the next tail call or return at the original stack depth. Five trials match each completed sample on ordinal, input mug and output mug.

| Compiler | Bound comparisons | Sampled continuations per trial | Net cells saved in sample | Fewer cycles in sampled continuations |
|---|---:|---:|---:|---:|
| Self-hosted Hoon | 1,118,831 | 4,458 | 4,448 | 25.5% |
| Lull | 794,779 | 3,167 | 3,164 | 26.5% |
| Zuse | 374,568 | 1,493 | 1,490 | 30.0% |

Timing complete interpreted arm calls that contain a matching guard gives 1.5% fewer inclusive cycles in Hoon, 0.6% more in Lull and 1.1% fewer in Zuse.

| Complete compiler command | Develop | Preceding review | Review | Second series, preceding → review |
|---|---:|---:|---:|---:|
| Self-hosted Hoon | 12.063 s | 3.146 s | 3.149 s | 3.088 → 3.092 s |
| Lull | 9.382 s | 2.440 s | 2.322 s | 2.237 → 2.200 s |
| Zuse | 3.582 s | 1.230 s | 1.249 s | 1.216 → 1.208 s |

Five trials rotate three binaries on one core. Six further paired trials rotate the two review binaries on another core. Each build prepares its own checkpoint before timing. Other benchmark jobs run on the machine.

**Cold replay.** Two four-pair series exchange the review binaries between physical cores. Median elapsed time is 83.41 → 87.66 s and 81.65 → 83.09 s. User CPU is 82.00 → 85.85 s and 80.67 → 79.72 s. The first control starts while the candidate is building. Both binaries are ready before the second series. Peak RSS is 815.7 → 815.7 MiB and 815.7 → 815.8 MiB. One develop run takes 301.69 s and 1145.0 MiB.

**Correctness.** Both loom widths pass eight native suites, including 17,126 Nock compiler cases. A separate scalar-Nock comparison checks 2,820 products and 1,276 expected failures on each width. Thirty-two live Dojo results and errors, including failing, blocked and skipped scries, match develop. Both widths reproduce develop’s canonical length and SHA-256 for the bootstrap core, 155 replay products and six compiler-window products over 34.72 GB per width. Develop reopens the checkpoint written by review at event 241 and completes events 242–249.

<a id="change-9a5e8f5185"></a>

### Compile literal case arms directly into a jump table

[9a5e8f5185](https://github.com/yapishu/vere/commit/9a5e8f5185623e463c539d6902b39a074c5b2818) against [3b2245e849](https://github.com/yapishu/vere/commit/3b2245e84923bee9253e1b5c5c36ee887338c794). A sequence of Nock 6 tests can compare one subject field against several literal tags. The compiler emits the branch bodies and resolves their destinations from cumulative byte positions. The interpreter reads a short subject axis directly and can test the parent for cellhood before selecting its head or tail. Duplicate tags keep their first arm. Tables contain keys and instruction addresses. Each call selects an arm from its current subject. [Maranget, *Compiling Pattern Matching to Good Decision Trees*](https://moscova.inria.fr/~maranget/papers/ml05e-maranget.pdf)

**Live Dojo.** A Hoon gate tests the head of a cell against rune tags and returns the matching category. The input repeats 128 distinct expressions captured during self-hosted Hoon compilation 256 times. The 4-, 16- and 32-way gates use the most frequent rune tags in the capture. Each fresh fake ship prepares its inputs before timing. The first boot rotates three releases for nine measured trials and the second rotates the two review releases for thirteen. Complete output jams match across builds.

| Alternatives | Develop | Preceding review | Review | Second boot, preceding → review |
|---|---:|---:|---:|---:|
| 4 | 3.089 ms | 1.553 ms | 1.446 ms | 4.817 → 4.642 ms |
| 16 | 4.930 ms | 1.570 ms | 1.507 ms | 4.859 → 4.786 ms |
| 32 | 5.835 ms | 1.667 ms | 1.417 ms | 5.020 → 4.472 ms |

Combined king and worker PSS measured after the 32-way classifier is 126.6 → 126.8 MiB and 126.6 → 127.0 MiB. Expanding 4,096 captured expressions to a fixed point with `+open:ap` takes 3.181 → 3.238 ms on one boot and 2.372 → 2.333 ms on another.

**Bytecode compilation.** The corpus consists of 51 distinct executed arm formulas containing an indexed decision during self-hosted Hoon, Lull or Zuse compilation. Each fresh process decodes the formulas and verifies their mugs before timing one cold `u3n_find` per formula. Medians cover 21 alternating trials. Retained program bytes come from marking the compiled programs and their reachable literals on the child road. The source formulas live on the parent road. During assembly the compiler holds one temporary loom word per instruction for byte offsets and releases the array after emitting the program.

| Loom | Compilation CPU, preceding → review | Less time | Bytecode bytes | Retained program bytes |
|---|---:|---:|---:|---:|
| 32-bit | 3.046 → 2.644 ms | 13.2% | 45,412 → 40,492 | 343,120 → 334,032 |
| 64-bit | 3.650 → 3.178 ms | 12.9% | 45,412 → 40,492 | 437,792 → 430,624 |

Cold replay through event 143 executes 81,099,435 indexed decisions during event evaluation. The two-event self-hosted Hoon, Lull and Zuse windows execute 4,199,106, 2,950,686 and 1,628,215. A separate five-trial run samples every 127th eligible head call to `+open:ap`. Complete interpreted calls on `%tsgl`, `%tsls`, `%cncl` and `%wing` use 7.8%, 10.3% and 9.9% fewer cycles across the three windows, with 3,695, 2,503 and 1,202 matched samples per trial. Each pair agrees on ordinal, tag, input mug and output mug.

**Whole compilers.** Six trials rotate three release builds on one core. A second seven-trial series rotates the review pair on another core. Each binary uses its own prepared checkpoint. Other benchmark jobs run concurrently.

| Compiler | Develop | Preceding review | Review | Second series, preceding → review |
|---|---:|---:|---:|---:|
| Self-hosted Hoon | 11.661 s | 3.162 s | 3.098 s | 2.988 → 2.980 s |
| Lull | 9.386 s | 2.277 s | 2.328 s | 2.200 → 2.113 s |
| Zuse | 3.722 s | 1.286 s | 1.246 s | 1.199 → 1.188 s |

**Cold replay.** Two four-pair series exchange the review builds between cores. Elapsed time is 87.78 → 90.13 s and 75.81 → 75.45 s. Peak RSS is 815.8 → 815.8 MiB and 815.8 → 815.8 MiB. One develop run takes 317.88 s and 1145.0 MiB.

**Correctness.** Eight native suites pass on each loom width, including 17,150 Nock compiler cases. A separate scalar evaluator checks 2,597 further products and 1,499 expected exits on each width. All 96 live Dojo results and errors match develop, including selected, skipped and blocked scries. Both loom widths reproduce develop’s 162 canonical lengths and SHA-256 hashes for 34.72 GB of bootstrap, replay and compiler products. Develop reopens the candidate’s checkpoint at event 241 and completes events 242–249.

<a id="change-b7457d5253"></a>

### Emit Nock instructions in a flat buffer

Vere emits instructions in execution order into one growable buffer on the compiling road. A forward branch records its instruction position. Once its target is known, the compiler fills in the skip. All exits from a literal case share a destination and form a temporary list in the pending jump slots. The assembler reads the buffer backwards to assign byte offsets and literal indexes. It releases the buffer when the program is complete. [Implementation](https://github.com/yapishu/vere/commit/b7457d5253a5a74956afc395bfe28b825a63646b) · [Preceding review](https://github.com/yapishu/vere/commit/32f94ddb00481df5819768ed4da62c58ba6ecb00) · [Wirth, *Compiler Construction*, pp. 63–65](https://people.inf.ethz.ch/wirth/CompilerConstruction/CompilerConstruction2.pdf#page=18)

**Live Dojo.** Each timed batch calls `+mink` 512 times. Fresh formulas carry a distinct request ID in their result. The parser and formatter use the Kelvin 135 gate batteries of `+slaw` and `+scot`. The classifier reads the subject tag, selects a literal arm and returns the default on a miss. The repeated-formula control applies a single eight-arm formula to 512 subjects. Each fake ship constructs the formulas before timing and hashes the full list of results afterward. On each boot the builds rotate on one core. Medians exclude one warm-up and cover eleven measured trials on the first boot and ten on the second.

| Workload | Develop | Preceding review | Review | Second boot, preceding → review |
|---|---:|---:|---:|---:|
| Parse decimal text with `+slaw` | 21.886 ms | 16.234 ms | 13.771 ms | 16.198 → 14.181 ms |
| 4-arm classifier | 1.430 ms | 1.243 ms | 1.136 ms | 1.272 → 1.226 ms |
| 16-arm classifier | 4.501 ms | 2.393 ms | 2.100 ms | 2.580 → 2.179 ms |
| 32-arm classifier | 10.737 ms | 3.858 ms | 3.214 ms | 3.962 → 3.344 ms |
| Repeated formula | 0.668 ms | 0.638 ms | 0.638 ms | 0.640 → 0.663 ms |
| Format hexadecimal atoms with `+scot` | 6.736 ms | 5.383 ms | 5.349 ms | 5.404 → 5.554 ms |
| Reverse three-element lists with `+flop` | 1.538 ms | 1.497 ms | 1.480 ms | 1.488 → 1.488 ms |

Summed king and worker PSS after the parser batch is 157.8 → 157.4 MiB, then 159.3 → 158.0 MiB on the two boots.

**Cold bytecode compilation.** One corpus contains 901 distinct formulas sampled from bytecode cache misses during cold replay and Hoon, Lull and Zuse compilation. The capture samples every fifth new program, skips serialized formulas over 2 MiB and stops at roughly 64 MiB per run. A separate corpus contains 51 case-bearing arm formulas captured during compiler evaluation. Each fresh process decodes and checks all source mugs on the parent road, then measures CPU time for one cold `u3n_find` per formula on a child road. Each row gives the median over fifteen alternating trials per build. The heap column measures child-road heap growth across the batch. The 64-bit test of 901 formulas reserves a 2 GiB loom to hold all decoded inputs.

| Formulas | Loom | Preceding review | Review | Less time | Child-road heap, preceding → review |
|---|---:|---:|---:|---:|---:|
| 901 ship formulas | 32-bit | 3.776 ms | 2.670 ms | 29.3% | 768 → 640 KiB |
| 901 ship formulas | 64-bit | 4.895 ms | 3.216 ms | 34.3% | 1,088 → 896 KiB |
| 51 case-bearing arms | 32-bit | 2.611 ms | 1.487 ms | 43.1% | 496 → 416 KiB |
| 51 case-bearing arms | 64-bit | 4.373 ms | 2.503 ms | 42.8% | 736 → 576 KiB |

**Whole workloads.** The two-event self-hosted Hoon, Lull and Zuse windows compile 170, 238 and 352 new Nock programs respectively. Each release starts with the same prepared checkpoint. Two seven-trial series alternate builds on different cores. Each cell gives full compilation time in seconds, preceding review → review.

| Compiler | First series | Second series |
|---|---:|---:|
| Hoon | 2.998 → 2.932 | 3.087 → 3.097 |
| Lull | 2.161 → 2.116 | 2.216 → 2.219 |
| Zuse | 1.233 → 1.199 | 1.233 → 1.208 |

The change in median peak RSS is under 0.1 MiB in each of the three first-series compiler windows.

Four paired cold replays through event 143 exchange the two review builds between cores. Median process wall time is 84.56 → 82.72 s. Median peak RSS is 815.8 → 815.7 MiB. Other jobs run concurrently.

**Correctness.** The two review revisions emit identical bytecode, literal pools, memo descriptors, call axes and registration counts for every captured formula on both loom widths. The 901-formula stream has 66,032 instruction bytes and the 51-formula stream has 40,492. All timed Dojo product digests match develop. Eight native suites pass on each loom, including 17,214 scalar Nock comparison cases with 64 combinations of nested memo branches and subjects. Both widths reproduce develop’s 162 canonical lengths and SHA-256 hashes across 34.72 GB of bootstrap, replay and compiler products. Develop reopens the candidate’s checkpoint at event 241 and completes events 242–249.

<a id="change-9eeefbb66f"></a>

### Index repeated positional reads of ancestor lists

The `+snag` and `+slag` jets use the most recent position and up to 32 evenly spaced suffixes per list. A forward scan can continue from the previous read. A reverse or random read starts at the nearest saved position preceding its target. The first lookup walks normally. A second lookup at offset 128 or greater on the same ancestor list can build an index. The spacing doubles when all 32 positions fill. Each child road holds two indices, costing 288 bytes on the 32-bit loom and 576 bytes on the 64-bit loom. Ancestor nouns outlive the child, so the index borrows the suffixes without retaining references. Following a list’s tails is a special case of a level ancestor query. [Implementation](https://github.com/yapishu/vere/commit/9eeefbb66f73082da21f06e9a6fbacaa94b47139) · [Preceding review](https://github.com/yapishu/vere/commit/8c438ab8d4eee4f5e22ab04879f28c01a81c94d0) · [Develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Bender and Farach-Colton, *The Level Ancestor Problem Simplified*](https://www3.cs.stonybrook.edu/~bender/newpub/2004-level.pdf)

**Live Dojo.** The ship’s math library compares a scalar float with every element of a list using successive calls to `+snag`. Sole’s `+inverse` recovers the character at a deletion position to construct an undo record. The Sole batches query 256 positions in the same saved buffer. The source-line batches read 512 positions in the ship’s 14,452-line Hoon source. Each of two fake ~zod boots rotates the three release builds on one core. The two series run in sequence after the replay and build jobs finish. Times are milliseconds, with the median over eight trials after one warm-up. Each trial checks the SHA-256 of the complete jammed product outside the timer. [Math gate](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/lib/math.hoon#L308-L317) · [Sole undo gate](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/base-dev/lib/sole.hoon#L80-L88)

| Workload | Develop | Preceding review | Review | Second boot, preceding → review |
|---|---:|---:|---:|---:|
| Math, all 6,144 values match | 34.523 | 33.416 | 6.314 | 31.063 → 6.420 |
| Math, one mismatch after 6,144 matches | 33.767 | 32.636 | 6.348 | 32.524 → 6.348 |
| Sole undo, 1,024-character buffer | 0.357 | 0.298 | 0.141 | 0.296 → 0.145 |
| Sole undo, 8,192-character buffer | 1.683 | 1.585 | 0.214 | 1.651 → 0.213 |
| Source lines, random order | 4.992 | 5.122 | 0.294 | 5.410 → 0.298 |
| Source lines, reverse order | 9.870 | 10.019 | 0.382 | 10.129 → 0.390 |
| Source suffixes, stride of 257 | 5.207 | 5.239 | 0.392 | 5.244 → 0.434 |
| Math, construct a fresh list inside the call | 33.206 | 30.843 | 30.820 | 30.834 → 38.899 |
| One read at offset 96 from each of 512 lists | 0.400 | 0.362 | 0.357 | 0.494 → 0.598 |

Lists constructed on the evaluating road use the scalar walk. The single fresh-list and one-read controls vary between boots. In two further boots under concurrent load, fresh-list medians are 32.486 → 32.856 and 32.338 → 32.867 ms. A separate series measures eight fresh lists in one timed call at 247.485 → 247.166 ms and eight single-read batches at 2.011 → 2.060 ms (twelve measured trials each). Summed king and worker PSS after the batches is 233.5 → 233.0 MiB on the first boot and 233.3 → 233.1 MiB on the second.

**Whole workloads.** In five alternating runs of each compiler from the same checkpoint, median time is 2.591 → 2.586 s for Hoon, 1.902 → 1.884 s for Lull and 1.081 → 1.082 s for Zuse. A separate seven-run series with concurrent work measures 3.023 → 3.020, 2.165 → 2.296 and 1.208 → 1.214 s respectively. Four cold replays per build exchange cores. Median wall time through event 143 is 81.36 → 81.33 s and peak RSS is 815.7 → 815.6 MiB. Other jobs run concurrently. An instrumented `%base` rebuild records 330,917 list-jet calls and zero long ancestor-list reads.

**Correctness.** Both loom widths pass eight native suites and 138,645 independent suffix checks covering shared roots, forward and reverse reads, mixed roots, improper tails and positions past the end. Both reproduce develop’s 162 canonical lengths and SHA-256 hashes across 34.72 GB of bootstrap, replay and compiler products. The live checks confirm that `+snag` exits at the end and `+slag` returns `~` at and past the end. Develop reopens the candidate’s event-241 checkpoint and completes events 242–249.

<a id="change-08ca6c937d"></a>

### Select viable tagged records before intersecting a union

When `+fuse` intersects a tagged record with a union, Vere discards alternatives it can prove have an empty intersection. Two different singleton tags have an empty intersection. Vere also checks that intersecting the payloads must succeed because one is `%noun` or both are the same noun handle. A payload that can expand a hold or raise an error still runs. Selection checks the shape of the entire tree before evaluating an alternative, preserves `+tap` order and compares arbitrary atom tags by value. The native walk keeps the surviving alternatives in a temporary list. Trees beyond its recursion bound use the ordinary traversal. [Implementation](https://github.com/yapishu/vere/commit/08ca6c937dc25bc38b7cfde25b28999cad4b7213) · [Preceding review](https://github.com/yapishu/vere/commit/d1469675edd6465c834be9b64b660813ce6cfa61) · [Develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Gill, Launchbury and Peyton Jones, *A Short Cut to Deforestation*](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/07/deforestation-short-cut.pdf)

**Live Dojo.** Each query intersects two prebuilt types on a Kelvin 135 fake ~zod. The timer covers evaluation. SHA-256 of the complete jammed result agrees across builds. Times are medians in milliseconds after one warm-up and ten measured rounds per boot on the default loom.

| Workload | Develop, first boot | Preceding review | Tagged selection | Second boot, preceding → selection |
|---|---:|---:|---:|---:|
| 4 alternatives, 256 queries | 1.060 | 0.141 | 0.105 | 0.144 → 0.114 |
| 64 alternatives, 256 hits | 13.074 | 0.970 | 0.196 | 0.966 → 0.201 |
| 64 alternatives, 256 misses | 13.098 | 0.970 | 0.176 | 0.966 → 0.185 |
| 16 alternatives against 12, 128 queries | 19.769 | 1.854 | 0.796 | 2.019 → 0.885 |
| 512 held types | 1.384 | 0.592 | 0.597 | 0.621 → 0.643 |

A further boot rotates both loom widths and 32-bit develop on the same core for fifteen measured rounds. On the wide loom, 64-way hits take 1.012 → 0.252 ms and misses take 0.956 → 0.195 ms. The held-type control takes 0.669 → 0.666 ms. Median combined king and worker PSS on this boot is 123.7 → 122.8 MiB on the default loom and 159.0 → 158.7 MiB on the wide loom. Selection introduces no persistent index or per-noun storage.

**Real compilers.** Five rotating trials time each complete command on the default loom. Two separate five-trial series measure worker CPU inside the `+fuse` jet and inside outermost union intersections with a tagged record operand. The times for these nested operations overlap.

| Workload | Whole command, develop / preceding / selection, s | CPU in `+fuse`, preceding → selection, ms | Tagged union calls | CPU in those calls, preceding → selection, ms |
|---|---:|---:|---:|---:|
| Hoon | 11.099 / 3.115 / 3.059 | 59.14 → 57.80 | 550 | 23.55 → 23.12 |
| Lull | 8.778 / 2.184 / 2.148 | 24.92 → 25.39 | 56 | 0.14 → 0.14 |
| Zuse | 3.581 / 1.209 / 1.207 | 12.85 → 12.80 | 13 | 0.21 → 0.20 |

Four uninstrumented cold replays per review revision exchange cores. Median wall time through event 143 is 86.91 → 84.72 s and peak RSS is 815.6 → 815.6 MiB.

**Correctness.** In a diagnostic worker the evaluator intersects each skipped alternative and compares the selected list against ordinary `+tap` order. All 183,810 skipped alternatives in the event-16 desk rebuild, 25,478 in Hoon, 15 in Lull and 36 in Zuse produce `%void`. On each loom width, eight native suites pass and the two review evaluators agree on all 1,280 generated products, including 171 complete error nouns. Cases cover separately allocated long tags, equal and unequal payloads, holds, malformed trees and trees deeper than the bounded selection walk. Both widths reproduce develop’s 162 canonical lengths and SHA-256 hashes over 34.72 GB of replay and compiler products. Develop reopens the checkpoint written at event 241 and replays through event 249.

<a id="change-a4a9e833c1"></a>

### Subtract atom unions with a single literal index

For unions of atom types, Kelvin 135 `+crop` can decide each subtraction by literal equality. An open reference atom removes every atom type. A finite list of literals leaves an open subject atom intact. Vere collects reference literals in a temporary hash table, tests each subject alternative and builds the canonical set of survivors in bulk. The table uses full atom equality and is released after the call. A single reference atom needs no table. Equal unions immediately produce `%void`. When the bounded walk encounters an unsupported alternative or exhausts its budget, Vere evaluates the original gate. [Implementation](https://github.com/yapishu/vere/commit/a4a9e833c1889ffb2f520700797234f17709d027) · [Preceding review](https://github.com/yapishu/vere/commit/b2127bb9bd1265cd4058963c202a51446ef827b7) · [Develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Kelvin 135 `+crop`](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9124-L9176) · [Graefe, *Query Evaluation Techniques for Large Databases*, §5](https://people.eecs.berkeley.edu/~adj/cs262/papers/graefe.pdf)

Each live fake ~zod evaluates the same prebuilt types. The timer covers subtraction. The complete jammed result has the same SHA-256 across all binaries and boots. Times are median milliseconds after one warm-up and ten measured rounds per boot.

| Workload | Develop, first boot | Preceding review | Indexed subtraction | Second boot, preceding → indexed |
|---|---:|---:|---:|---:|
| 256-alternative union minus one literal, 256 queries | 28.490 | 21.986 | 2.312 | 21.587 → 2.325 |
| One literal minus a 64-alternative union, 256 queries | 4.949 | 3.550 | 0.444 | 3.548 → 0.435 |
| 256-alternative union minus 64 alternatives, 12 queries | 59.988 | 43.944 | 0.246 | 42.889 → 0.208 |
| Open atom minus one literal, 256 queries | 0.154 | 0.117 | 0.075 | 0.116 → 0.071 |
| Cell type minus cell type, 256 queries | 0.816 | 0.597 | 0.557 | 0.534 → 0.526 |

On a 64-bit loom, the 12 union differences take 36.099 → 0.277 ms. The cell control takes 0.578 → 0.570 ms. Median combined king and worker PSS is 123.5 → 123.2 MiB on the first default-loom boot and 160.4 → 160.5 MiB on the wide loom.

Five rotating trials on one physical core measure whole commands on the default loom after the replay runs finish. Separate instrumented trials time public `+crop` calls where both operands are tagged `%atom` or `%fork`, including memo hits and mixed unions. A further five-trial series measures the evaluator after a memo miss in this group using the x86 timestamp counter.

| Workload | Whole command, develop / preceding / indexed, s | Calls in that group | CPU in those calls, preceding → indexed, ms | Misses | Timestamp ticks per missed evaluation, preceding → indexed |
|---|---:|---:|---:|---:|---:|
| Hoon | 10.348 / 2.579 / 2.578 | 2,730 | 1.630 → 1.477 | 465 | 1,951 → 1,139 |
| Lull | 8.174 / 1.873 / 1.884 | 5,151 | 5.125 → 4.309 | 1,766 | 1,499 → 304 |
| Zuse | 3.403 / 1.080 / 1.075 | 81 | 0.078 → 0.058 | 69 | 1,676 → 794 |

During the event-16 desk rebuild the fast path handles 86,706 cache misses, including 82,771 atom-against-atom calls. The largest traversed atom union in this rebuild has 12 alternatives. The 256-literal Dojo workload measures scaling. Four uninstrumented cold replays per review revision exchange physical cores. Median wall time through event 143 is 90.56 → 90.77 s and peak RSS is 815.6 → 816.0 MiB.

A diagnostic worker runs the original gate battery on every handled miss in the desk rebuild and checks full noun equality. Both loom widths agree with the battery on 768 generated cases, including 120 complete error nouns. Cases cover different auras, broad atoms, separately allocated long literals, duplicate alternatives, malformed and deep trees, and empty unions. Both widths pass eight native suites and reproduce develop’s 162 canonical lengths and SHA-256 hashes over 34.72 GB of replay and compiler products per width. Develop reopens the checkpoint written at event 241 and replays through event 249.

<a id="change-1ca92b8bb5"></a>

### Construct type unions directly

Kelvin 135 `+fork` collects a list of types into a set, discards `%void`, flattens nested unions and returns the only member when one remains. Vere returns a lone type directly, including when a pair contains `%void` or two references to the same noun. A lone nested union still goes through set normalization. For a proper list of three or more bare alternatives, the existing Cartesian-tree builder sorts the keys and closes each node once. Longer lists containing nested unions or voids use the ordinary set operations in list order. [Implementation](https://github.com/yapishu/vere/commit/1ca92b8bb5f76104d4ce765ebaec845b571a6112) · [Preceding review](https://github.com/yapishu/vere/commit/c8286a47b4b197f2fa447e842d043a78ccdef540) · [Develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Kelvin 135 `+fork`](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7249-L7264) · [Davoodi, Raman and Satti, *On Succinct Representations of Binary Trees*](https://arxiv.org/abs/1410.4963)

Each live fake ~zod maps the public `+fork` gate over prebuilt lists. Times are median milliseconds across ten measured rounds after one warm-up, with binary order rotating on a single core. Each complete jammed output has the same SHA-256 across boots, binaries and loom widths.

| Workload | Develop, first boot | Preceding review | Direct construction | Second boot, preceding → direct |
|---|---:|---:|---:|---:|
| 64 lists of 256 distinct literal types | 5.046 | 3.808 | 0.474 | 3.882 → 0.471 |
| 8,192 singletons | 0.383 | 0.307 | 0.238 | 0.300 → 0.203 |
| 8,192 pairs with one void type | 0.377 | 0.347 | 0.233 | 0.401 → 0.294 |
| 8,192 pairs of the same type | 0.411 | 0.344 | 0.307 | 0.386 → 0.280 |
| 8,192 pairs of distinct literals | 1.016 | 0.834 | 0.734 | 0.789 → 0.730 |
| 4,096 literal types paired with a nested union | 1.256 | 1.277 | 1.117 | 1.380 → 1.223 |

On the wide loom the 64 large unions take 4.830 → 0.906 ms. Median combined king and worker PSS on the first default-loom boot is 129.8 → 130.2 MiB and on the wide loom is 177.9 → 178.3 MiB. The builder releases its temporary storage when the call returns.

Five rotating trials on one physical core measure each complete compiler command. Seven separate paired trials count calls and sum x86 timestamp ticks spent inside `+fork` for the command event. A diagnostic worker evaluates both implementations on every call in the event-16 desk rebuild. All 3,759,796 results agree.

| Workload | Whole command, develop / preceding / direct, s | Calls to `+fork` | Million ticks inside `+fork`, preceding → direct | Fewer ticks |
|---|---:|---:|---:|---:|
| Hoon | 10.441 / 2.580 / 2.581 | 425,455 | 342.81 → 285.11 | 16.8% |
| Lull | 8.241 / 1.889 / 1.880 | 248,076 | 96.17 → 79.55 | 17.3% |
| Zuse | 3.375 / 1.082 / 1.078 | 116,698 | 39.82 → 36.74 | 7.7% |

Four cold replays per review revision exchange physical cores. Median wall time through event 143 is 83.75 → 82.44 s and peak RSS is 816.0 → 815.7 MiB.

On each loom width, eight native suites pass and the two review implementations agree on all 3,072 generated inputs, including 848 complete error nouns. Cases cover malformed list tails and nested unions, separately allocated equal values, and distinct keys with the same hash and tree priority. Both widths reproduce develop’s 162 canonical lengths and SHA-256 hashes over 34.72 GB of replay and compiler products per width. Develop reopens the checkpoint written at event 241 and replays through event 249.

<a id="change-f7071de521"></a>

### Carry split set roots through union

Kelvin 135 `+uni:in` splits the lower-priority root, merges one side, then merges the remainder. In the event-16 desk rebuild, 8,272,015 of 10,698,429 splits remove a branch that is already empty. Vere carries a key, its two children and its ordering hashes through the merge. When both result branches are the original children, the union can return the input subtree by reference. The first 16 pending operations fit in a fixed array. Deeper unions spill onto the road stack. A shared subtree still gets the shape checks the gate requires. Hash ties use a read-only comparison in `+dor` order because a key can itself contain a tree the union is borrowing. [Implementation](https://github.com/yapishu/vere/commit/f7071de521d054cd14113739542a000f010ca99c) · [Preceding review](https://github.com/yapishu/vere/commit/e61e985b72d0323c8c979e45b5e86a35410cdb73) · [Develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Kelvin 135 `+uni:in`](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L1396-L1414) · [Blelloch and Reid-Miller, *Fast Set Operations Using Treaps*](https://www.cs.cmu.edu/~scandal/papers/treaps-spaa98.pdf)

Each live fake ~zod invokes the public gate on prebuilt sets. Times are median milliseconds over ten measured rounds after one warm-up. Binary order rotates on a single core. The complete jammed outputs have identical SHA-256 hashes across builds, boots and loom widths.

| Workload | Develop, first boot | Preceding review | Borrowed roots | Second boot, preceding → borrowed |
|---|---:|---:|---:|---:|
| 16 pairs of single-key edits of the same 4,096-key set | 1.885 | 1.729 | 0.559 | 1.650 → 0.575 |
| 32 pairs of 256-key sets with 128 common keys | 3.522 | 3.219 | 2.163 | 3.244 → 2.057 |
| 128 pairs of 16-key sets with 8 common keys | 0.518 | 0.491 | 0.348 | 0.438 → 0.335 |
| 512 present singleton keys on the left of a 4,096-key set | 0.586 | 0.547 | 0.367 | 0.519 → 0.392 |
| 512 absent singleton keys on the left | 0.963 | 0.902 | 0.649 | 0.912 → 0.665 |
| 512 absent singleton keys on the right | 0.962 | 0.877 | 0.671 | 0.868 → 0.649 |
| 256 unions of the same 4,096-key set with itself | 0.097 | 0.069 | 0.065 | 0.066 → 0.065 |

On the wide loom, merging the edited sets takes 2.112 → 0.786 ms and merging the half-overlapping 256-key sets takes 3.842 → 2.705 ms. Median combined king and worker PSS is 124.1 → 122.9 MiB on the first default-loom boot and 162.3 → 160.2 MiB on the wide loom.

A native retention test keeps the input sets and every union result live. Vere’s heap marker visits the inputs first, then counts the additional loom words reachable from the result roots. Both implementations run in fresh processes with the same input construction and the same allocator. The table reports bytes of additional reachable noun storage.

| Retained outputs | 32-bit loom, preceding → borrowed | 64-bit loom, preceding → borrowed |
|---|---:|---:|
| 16 unions of two revisions | 2,097,888 → 928 | 4,195,776 → 1,856 |
| 512 unions with present singleton keys | 234,176 → 87,296 | 468,352 → 174,592 |
| 512 unions with absent singleton keys | 310,944 → 277,376 | 621,888 → 554,752 |

Five rotating trials time each complete compiler command. Seven separate paired trials count public set-union calls and sum their x86 timestamp ticks during the command event.

| Workload | Whole command, develop / preceding / borrowed, s | Set unions | Million ticks in set union, preceding → borrowed | Fewer ticks |
|---|---:|---:|---:|---:|
| Hoon | 10.523 / 2.631 / 2.614 | 106,799 | 125.65 → 78.16 | 37.8% |
| Lull | 8.301 / 1.910 / 1.921 | 16,904 | 17.14 → 12.53 | 26.9% |
| Zuse | 3.406 / 1.091 / 1.090 | 9,288 | 4.60 → 3.65 | 20.7% |

Four paired cold replays exchange physical cores between revisions. The hash audits and other qualification jobs overlap these trials. Median wall time through event 143 is 84.290 → 83.815 s and peak RSS is 815.5 → 815.7 MiB.

All 891,859 set unions in the desk rebuild match the preceding implementation. On each loom width, eight native suites pass. The two implementations agree on 8,192 generated unions, including 1,762 complete error nouns. The read-only comparator agrees with `+dor` in both directions on 8,192 additional noun pairs, including independently allocated shared graphs. Both widths reproduce develop’s 162 canonical lengths and SHA-256 hashes over 34.72 GB of replay and compiler products per width. Develop reopens the checkpoint written at event 241 and replays through event 249.

<a id="change-fba3eac77a"></a>

### Reuse the sample pair in cell and face types

The sample to `+cell` is `[head tail]`. Its non-void result is `[%cell head tail]`, so its tail can point directly at the sample. The same holds for `+face`. The native gates retain the pair and allocate only the outer tagged cell. In the event-16 desk rebuild, `+cell` constructs 3,845,581 tagged types in 4,023,798 calls, and `+face` constructs 1,379,322 in 1,431,561 calls. Every product matches the preceding implementation. [Implementation](https://github.com/yapishu/vere/commit/fba3eac77a583e912b51ad64d6c868bcbf00b217) · [Preceding review](https://github.com/yapishu/vere/commit/282daab7ad86586d934aef4d5a8ce21d76e7995f) · [Develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Kelvin 135 gate definitions](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7222-L7247)

Each live fake ~zod applies the public gate 16,384 times per workload. Times are median milliseconds over 12 measured rounds after one warm-up. Binary order rotates on a single core per boot. The complete jammed result hashes agree across all builds and boots.

| Workload | Develop, first boot | Preceding review | Shared pair | Second boot, preceding → shared | Wide loom, preceding → shared |
|---|---:|---:|---:|---:|---:|
| `+cell`, resident input pairs | 1.014 | 0.593 | 0.601 | 0.683 → 0.577 | 1.435 → 1.478 |
| `+face`, resident input pairs | 0.527 | 0.299 | 0.250 | 0.286 → 0.268 | 0.866 → 0.721 |
| `+cell`, construct each input inside the loop | 5.378 | 3.424 | 3.370 | 3.435 → 3.361 | 4.532 → 4.737 |
| `+cell`, `%void` tail | 0.509 | 0.305 | 0.282 | 0.298 → 0.292 | 0.437 → 0.431 |

A native heap walk marks the inputs, then counts the extra bytes reachable from 8,192 distinct results. Each gate gives the same counts. After the caller releases the inputs, the tagged cell and its payload pair remain reachable in both implementations.

| Storage reachable from the results | 32-bit loom, preceding → shared, bytes | 64-bit loom, preceding → shared, bytes |
|---|---:|---:|
| Additional storage with inputs live | 262,144 → 131,072 | 524,288 → 262,144 |
| Total storage after inputs are released | 655,360 → 655,360 | 1,310,720 → 1,310,720 |

Median combined king and worker PSS during the Dojo trials is 133.3 → 134.1 MiB on the first boot, 132.9 → 134.4 MiB on the second and 176.1 → 179.6 MiB on the wide loom.

Five rotating trials time each complete compiler command. Seven separate paired trials time the same pseudorandom sample of calls in both implementations. The x86 timestamp counter spans the constructor and the release of its core for about 1 in 32 calls.

| Workload | Whole command, develop / preceding / shared, s | Pair allocations avoided | `+cell` ticks per call, preceding → shared | `+face` ticks per call, preceding → shared |
|---|---:|---:|---:|---:|
| Hoon | 10.507 / 2.612 / 2.619 | 516,723 | 144.0 → 129.8 | 145.7 → 124.5 |
| Lull | 8.294 / 1.908 / 1.896 | 305,314 | 147.5 → 126.2 | 167.5 → 131.1 |
| Zuse | 3.411 / 1.101 / 1.088 | 148,889 | 150.5 → 128.4 | 161.4 → 135.9 |

Four paired cold replays exchange physical cores between review revisions. Median wall time through event 143 is 82.66 → 78.72 s and peak RSS is 815.4 → 815.9 MiB. Other qualification jobs overlap these trials.

On each loom width, eight native suites pass and the two implementations agree on 16,384 generated calls, including 5,464 complete error nouns. Both widths reproduce develop’s 162 canonical lengths and SHA-256 hashes across 34.72 GB of replay and compiler products per width. Develop reopens the checkpoint written at event 241 and replays through event 249.

<a id="change-b851065784"></a>

### Share short list prefixes and concatenations with an empty suffix

When the right list is empty, `+weld` validates the left spine and retains its root. When `+scag` requests at most sixteen items, a fixed array holds the heads as Vere walks the input (64 bytes on the default loom, 128 bytes on the wide loom). If the list ends within that request, the gate retains its root. Larger requests go directly to the streaming copy loop. A partial prefix inspects only the requested part of its input. [Implementation](https://github.com/yapishu/vere/commit/b8510657843b062fc0374f0b6473a0f899d04531) · [Preceding review](https://github.com/yapishu/vere/commit/366a14ccc49798fc19a9091a52a24e39903d8058) · [Develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Kelvin 135 `+scag`](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L626-L631) · [Kelvin 135 `+weld`](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L734-L740) · [Okasaki, *Persistence*](https://www.cambridge.org/core/books/abs/purely-functional-data-structures/persistence/BEB36D6BF24898A7CA3A188DA5C35ED1)

In the event-16 desk rebuild, `+scag` takes a complete nonempty list in 750,080 of 1,509,229 calls. All 750,080 full-list calls request at most sixteen items. Sharing their inputs avoids 2,292,126 cell allocations. `+weld` avoids another 148,255 cells in 123,940 nonempty left lists with an empty suffix. A differential build checks the product of every one of the 2,881,871 calls against the preceding code.

Each live fake ~zod invokes the public gates on prebuilt lists after the compiler, replay and hash-audit jobs finish. Times are median milliseconds over twelve measured rounds after one warm-up, with binary order rotating on one physical core per boot. The complete jammed result has the same SHA-256 across builds and widths.

| Public Dojo workload, ms | Develop, first boot | Preceding review | Shared lists | Second boot, preceding → shared | Wide loom, preceding → shared |
|---|---:|---:|---:|---:|---:|
| 4,096 eight-item lists, take eight | 0.624 | 0.504 | 0.463 | 0.517 → 0.462 | 1.220 → 1.286 |
| 4,096 sixteen-item lists, take sixteen | 1.365 | 1.231 | 1.166 | 1.222 → 1.173 | 1.357 → 1.367 |
| 4,096 seventeen-item lists, take seventeen | 1.011 | 0.861 | 0.844 | 0.971 → 0.854 | 2.203 → 2.217 |
| 4,096 eight-item lists, take seven | 0.623 | 0.495 | 0.503 | 0.496 → 0.505 | 1.194 → 1.324 |
| 32 lists of 4,096 items, take all | 0.653 | 0.656 | 0.654 | 0.646 → 0.683 | 1.488 → 1.488 |
| Same lists, request 8,192 | 0.645 | 0.666 | 0.662 | 0.662 → 0.693 | 1.488 → 1.607 |
| Same lists, drop the last item | 0.648 | 0.676 | 0.662 | 0.686 → 0.650 | 1.995 → 2.127 |
| Same lists, take half | 0.341 | 0.317 | 0.331 | 0.402 → 0.339 | 1.033 → 0.769 |
| 4,096 sixteen-item lists, append an empty list | 1.377 | 1.351 | 1.150 | 1.464 → 1.145 | 1.375 → 1.169 |
| 32 lists of 4,096 items, append an empty list | 0.637 | 0.755 | 0.524 | 0.803 → 0.517 | 1.768 → 1.311 |
| Same lists, append sixteen items | 0.643 | 0.759 | 0.763 | 0.775 → 0.754 | 1.761 → 1.749 |

On the two default-loom boots, taking all eight items takes 8.2–10.7% less time than on the preceding review. Taking seven of the eight takes 1.5–1.9% more time. On the wide loom those same two workloads take 5.5% and 10.8% more time, respectively. Each full eight-item input can be shared. Each seven-item prefix needs new result cells.

Calling the native 32-bit gate helper directly on a home-road list and releasing the result takes 223.8 → 14.2 ns for a full sixteen-item prefix and 101.8 → 99.5 ns for eight items from the same size list. Each figure is the median of seven timed batches of 2,048 calls after one warm-up.

For each native retention measurement, 32 distinct input lists and all 32 results stay live. The heap marker counts input storage first, then counts the extra bytes reachable from the result roots. Releasing the inputs leaves equal result sizes on both revisions.

| Additional reachable bytes with inputs held | 32-bit loom, preceding → shared | 64-bit loom, preceding → shared |
|---|---:|---:|
| Take all sixteen | 8,192 → 0 | 16,384 → 0 |
| Take all seventeen | 8,704 → 8,704 | 17,408 → 17,408 |
| Take all 4,096 | 2,097,152 → 2,097,152 | 4,194,304 → 4,194,304 |
| Append an empty list to 4,096 items | 2,097,152 → 0 | 4,194,304 → 0 |

Median combined king and worker PSS across the eight common Dojo workloads is 135.9 → 137.6 MiB on the first default-loom boot, 136.0 → 137.4 MiB on the second and 185.5 → 186.0 MiB on the wide loom.

Five rotating trials time each complete compiler command. A differential run counts the cells shared in every call. After the other workloads finish, separate paired trials on one core time a deterministic sample of about 1 in 32 list calls. The table reports the median of seven per-build averages in x86 timestamp ticks.

| Compiler | Complete command, develop / preceding / shared, s | List cells avoided | `+scag` ticks per call, preceding → shared | `+weld` ticks per call, preceding → shared |
|---|---:|---:|---:|---:|
| Hoon | 11.829 / 3.270 / 3.346 | 52,300 | 97.5 → 81.5 | 98.4 → 86.1 |
| Lull | 9.169 / 2.280 / 2.254 | 11,662 | 124.5 → 85.2 | 106.5 → 91.9 |
| Zuse | 3.818 / 1.297 / 1.303 | 11,162 | 112.4 → 90.1 | 106.2 → 100.6 |

Four paired runs exchange physical cores between revisions. Median user CPU time for the desk rebuild is 67.01 → 67.06 s and median wall time is 68.28 → 67.31 s. Cold replay through event 143 takes 87.12 → 86.48 s wall time with peak RSS of 815.7 → 815.7 MiB. Other qualification jobs overlap these measurements.

On each loom width, eight native suites pass and the develop, preceding and current jet bodies, exercised in the same noun runtime, agree on all 16,384 generated calls, including 5,299 complete error nouns. Cases cover malformed list tails on both sides of the cut, direct and indirect counts, shared inputs and arbitrary suffixes. Both widths reproduce develop’s 162 canonical lengths and SHA-256 hashes over 34.72 GB of replay and compiler products per width. Develop opens the checkpoint written at event 241 and replays through event 249.

<a id="change-87bcd429bb"></a>

### Pass sample operands directly to registered jet workers

When a Nock program sets a gate's sample and immediately calls its arm, Vere can pass the sample to the jet's existing C function. When the program also constructs the sample pair, Vere can pass its head and tail separately. The call site verifies the battery and its registered parent at axis 7, which survives the edit at axis 6. Twenty-eight wrappers for parsing, lists, units, arithmetic and hashing accept this calling convention. The assembler marks the relevant instructions. A resolved site with no applicable worker switches to the ordinary instruction of the same width. A later jet registration still takes effect through ordinary dispatch. Each call evaluates its body and callbacks in the active namespace. The x86-64 executable adds 19,696 bytes across 1,231 static jet-arm arrays and 672 bytes for the worker descriptors. Switching bytecode versions rebuilds the saved programs. [Implementation](https://github.com/yapishu/vere/commit/87bcd429bb89b82149630829e1144ba2ec43793e) · [Preceding review](https://github.com/yapishu/vere/commit/7e9d148b1922b4f62d4f4307391482edd659c803) · [Develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Gill and Hutton, *The Worker/Wrapper Transformation*](https://doi.org/10.1017/S0956796809007175) · [Shannon, *Specializing Adaptive Interpreter*](https://peps.python.org/pep-0659/)

An instrumented release executes the same recorded events with either calling convention. Counts cover cell constructions in the VM instructions that pair two operands or edit axis 6. A sample edit allocates zero, one or two cells depending on ownership of the gate and payload. A second counter records completed calls by argument layout. The two counts agree on all 23,332,189 direct calls in the desk rebuild.

| Workload | Calls with an existing sample | Calls with separate fields | Cell allocations at pair and sample-edit instructions, boxed → direct | Fewer cells |
|---|---:|---:|---:|---:|
| Desk rebuild | 9,865,658 | 13,466,531 | 258,792,999 → 242,389,015 | 16,403,984 |
| Hoon | 240,286 | 275,329 | 10,426,000 → 10,150,587 | 275,413 |
| Lull | 72,248 | 163,052 | 8,904,936 → 8,741,804 | 163,132 |
| Zuse | 53,838 | 87,197 | 5,204,776 → 5,117,500 | 87,276 |

Each live Kelvin 135 fake ~zod runs twelve measured rounds after one warm-up. The executables rotate on one core per boot. Choice and sequence parsers receive 2,048 one-based column positions. Each alternative is a one-character `+just` parser combined with `+pose`. In the 32-way case the characters are `bcdefghijklmnopqrstuvwxyz123456a`. Input `a` matches last, `b` matches first and `!` misses. The source rows run `+ream` on the complete Clay or Lull source from the ship's base desk. The list rows make 8,192 public gate calls. The timer covers the expression, and every complete result agrees by SHA-256 of its jam across builds and widths.

| Public Dojo workload, ms | Develop | Preceding review | Direct calls | Second boot, preceding → direct | Wide loom, preceding → direct |
|---|---:|---:|---:|---:|---:|
| Three alternatives, match last | 1.744 | 0.606 | 0.572 | 0.607 → 0.576 | 0.615 → 0.582 |
| Three alternatives, miss | 1.706 | 0.570 | 0.548 | 0.571 → 0.553 | 0.572 → 0.543 |
| Eight alternatives, match last | 4.466 | 2.313 | 1.998 | 2.305 → 2.000 | 2.350 → 2.019 |
| Eight alternatives, miss | 4.404 | 2.261 | 1.940 | 2.253 → 1.938 | 2.275 → 1.927 |
| Sixteen alternatives, match last | 8.709 | 4.949 | 4.336 | 4.955 → 4.317 | 5.040 → 4.338 |
| Sixteen alternatives, miss | 8.627 | 4.896 | 4.238 | 4.892 → 4.231 | 4.928 → 4.208 |
| 32 alternatives, match last | 17.259 | 10.368 | 8.957 | 10.377 → 8.957 | 10.473 → 9.004 |
| 32 alternatives, miss | 17.119 | 10.252 | 8.775 | 10.303 → 8.755 | 10.293 → 8.752 |
| 32 alternatives, match first | 0.386 | 0.269 | 0.265 | 0.269 → 0.266 | 0.282 → 0.273 |
| Two parsers in sequence, match both | 1.161 | 0.388 | 0.369 | 0.388 → 0.372 | 0.398 → 0.385 |
| Parse the complete Clay source | 459.983 | 234.625 | 226.856 | 233.968 → 226.349 | 238.875 → 229.797 |
| Parse the complete Lull source | 298.193 | 150.828 | 146.731 | 151.011 → 147.322 | 154.907 → 149.924 |
| Concatenate two singleton lists | 1.040 | 0.618 | 0.555 | 0.596 → 0.568 | 0.635 → 0.581 |
| Map increment over singleton lists | 1.720 | 1.571 | 1.557 | 1.576 → 1.573 | 1.617 → 1.558 |
| Filter singleton lists | 2.417 | 1.642 | 1.545 | 1.655 → 1.559 | 1.645 → 1.512 |

Median combined king and worker PSS after these workloads is 183.1 → 182.9 MiB on the first boot, 183.0 → 182.9 MiB on the second and 200.8 → 200.6 MiB on the wide loom.

Two further default-loom boots run nine independent workloads on 32,768 elements. For the arithmetic row, map `|=(i=@ (mul (add i 981) (mix 591 i)))` over `(gulf 0 32.767)`. For the hash row, map `|=(i=@ (mod (mug i) 17))` over the same list. The block extraction uses `(cut 2 [1 2] (cat 3 i i))`. Two processes use the identical preceding binary. All four ships take turns on the same core for thirteen measured rounds after one warm-up.

| Dojo workload, ms | Develop, first boot | First boot, review copy 1 / review copy 2 / direct | Second boot, review copy 1 / review copy 2 / direct |
|---|---:|---:|---:|
| Multiply a sum and a bitwise XOR | 9.280 | 5.944 / 5.947 / 5.342 | 5.976 / 5.961 / 5.369 |
| Reduce a mug modulo 17 | 6.037 | 3.917 / 3.906 / 3.650 | 3.922 / 3.917 / 3.651 |
| Compare a stored mug with a fresh mug | 3.378 | 2.338 / 2.343 / 2.256 | 2.335 / 2.337 / 2.253 |
| Reverse a 32,768-item list | 0.133 | 0.138 / 0.141 / 0.142 | 0.145 / 0.138 / 0.147 |
| Compose each axis with axis 5 | 3.294 | 2.532 / 2.518 / 2.402 | 2.538 / 2.534 / 2.404 |
| Concatenate and extract two blocks | 7.589 | 5.136 / 5.161 / 5.335 | 5.204 / 5.170 / 5.401 |
| Measure concatenated atoms | 6.972 | 4.440 / 4.450 / 4.687 | 4.464 / 4.458 / 4.698 |
| Remove the leading axis step | 3.058 | 2.225 / 2.236 / 2.173 | 2.235 / 2.224 / 2.194 |
| Compute SHA-256 of each atom | 8.554 | 3.628 / 3.667 / 3.607 | 3.661 / 3.666 / 3.620 |

Two bit-operation loops take longer than on the preceding review. Extracting two blocks after concatenation takes 3.8–3.9% more time across the two boots. Measuring the length of a concatenated atom takes 5.2–5.6% more time.

Five trials per build time each complete compiler command. The first series rotates develop and both review revisions while other qualification jobs run. The second alternates the two review revisions on the same core after the other benchmarks finish. Each executable uses a checkpoint prepared with its bytecode version before timing.

| Complete compiler command, s | Develop / preceding / direct | Quiet run, preceding → direct |
|---|---:|---:|
| Hoon | 11.636 / 3.089 / 3.147 | 2.578 → 2.550 |
| Lull | 9.129 / 2.222 / 2.253 | 1.880 → 1.897 |
| Zuse | 3.653 / 1.302 / 1.318 | 1.090 → 1.082 |

Four paired runs exchange cores between revisions while other qualification jobs run. Desk rebuild wall time is 70.56 → 69.74 s and peak RSS is 357.1 → 348.0 MiB. Cold replay through event 143 takes 89.56 → 89.17 s wall time and 88.75 → 88.03 s of user CPU with peak RSS of 815.6 → 815.7 MiB.

Eight native suites pass on each loom width. The compiler and jets suites also pass under AArch64 emulation on both widths. A differential test of all 28 wrappers compares 8,295 products, 6,041 complete errors and 1,656 ordered callback messages. Develop, preceding review and both loom widths agree byte for byte. The same list gate runs 256 times under alternating virtual namespaces, observing the active scry result on all 1,024 callback invocations. Both widths match develop’s 162 canonical lengths and SHA-256 hashes over 34.72 GB of replay and compiler products per width. Develop opens the checkpoint written at event 241 and replays through event 249.

<a id="change-68a187db4e"></a>

### Build jet-location checks directly

Vere checks a registered core by following parent axes and comparing batteries. The location describes the entire path before Vere walks the core. Counting its dynamic steps gives the exact size of the verification array. One walk over the core fills the array in the order the verifier reads it. [68a187db4e](https://github.com/yapishu/vere/commit/68a187db4ebb4ceb2e35d53f2c0cbee1fb8b9d05)

Counters on the preceding and current runtimes record the same finder and parent-step totals. Each step on the preceding runtime constructs a pair and a temporary list cell. The final column counts calls served by the alternating-worker table in the following commit.

| Workload | Finders built | Dynamic parent steps | Temporary cells avoided | Alternate worker hits |
|---|---:|---:|---:|---:|
| Event-16 desk rebuild | 2,564,997 | 5,123,638 | 10,247,276 | 0 |
| Hoon | 305 | 266 | 532 | 0 |
| Lull | 657 | 718 | 1,436 | 0 |
| Zuse | 7,908 | 7,920 | 15,840 | 0 |

The finder-only control uses the preceding runtime with just the direct construction change. In the second changing-operand Dojo run, alternating addition and multiplication takes 2.950 / 2.489 ms on the preceding and finder-only builds. The second character-rule run takes 1.659 / 1.476 ms.

<a id="change-e613545fa2"></a>

### Resolve alternating native gates on the calling road

A Nock call site can invoke several registered gates in succession. When the battery has one registration path at axis 7, the battery and parent determine its location for every sample. A child road remembers up to sixteen such resolutions while the registry and hashless setting stay current. Every hit installs the selected location through ordinary kick dispatch and runs the jet with the current sample and namespace. Each active child road uses 384 extra bytes on the default loom or 768 on the wide loom. [e613545fa2](https://github.com/yapishu/vere/commit/e613545fa2790f8d49cb0e8266e5dc964140a4f8)

In a running Kelvin 135 Dojo, prepare a list of 16,384 gates and their arguments outside the timer. For index `i` from 0 through 16,383, the two arguments are `i + 84` and `i mod 31`. Map a gate call over that list. The four-way order rotates through `add`, `mul`, `mix` and `sub`. The irregular order selects `(mod (mug i) 4)`. Each executable takes turns on the same core. The table gives medians of fourteen rounds after warm-up, in milliseconds. The canonical digest of the complete result agrees in every round.

| Changing operands | Develop | Preceding review | Both changes | Second boot, review / finders / both | Wide loom, review / both |
|---|---:|---:|---:|---:|---:|
| One gate | 0.976 | 0.600 | 0.615 | 0.588 / 0.575 / 0.588 | 0.755 / 0.746 |
| Two alternating gates | 3.936 | 2.813 | 1.758 | 2.950 / 2.489 / 1.712 | 2.739 / 1.855 |
| Four rotating gates | 4.070 | 3.060 | 1.911 | 2.971 / 2.635 / 1.879 | 3.429 / 2.975 |
| Four gates in irregular order | 3.574 | 2.740 | 1.815 | 2.732 / 2.380 / 1.806 | 2.453 / 2.138 |

The character workload calls the public parsers `just`, `shim`, `mask` and `easy` on 8,192 one-character inputs with distinct column positions. The Hoon parser workload uses `ace`, `dem`, `hex` and `alf`. The full-source workloads time `ream` on the ship’s Clay and Lull source. Parser-rule medians use thirteen rounds after warm-up. Full-source medians use eleven rounds after warm-up.

| Dojo workload, ms | Develop | Preceding | Both changes | Second boot, preceding / both |
|---|---:|---:|---:|---:|
| Interleave character rules | 3.586 | 1.556 | 1.252 | 1.659 / 1.366 |
| Interleave Hoon rules | 14.024 | 6.273 | 5.832 | 6.260 / 5.783 |
| Repeat one character rule | 0.603 | 0.453 | 0.452 | 0.462 / 0.434 |
| Parse complete Clay | 500.827 | 266.791 | 267.140 | 249.767 / 244.536 |
| Parse complete Lull | 325.767 | 168.793 | 167.149 | 158.882 / 157.402 |

A separate instrumented build counts successful alternate resolutions inside the timed expression. Three measured rounds agree exactly. The table serves 16,380 calls in the alternating pair, 16,379 in the four-gate rotation, 12,277 in the irregular sequence and zero in the single-gate loop. It serves 4,093 calls in the mixed character parser workload and zero in the mixed Hoon parser workload. The desk and compiler counts above also record zero hits. The idea of remembering more than one dispatch target follows Hölzle, Chambers and Ungar. [Polymorphic inline caches](https://bibliography.selflanguage.org/pics.html)

Median combined king and worker PSS across the changing-operand workloads is 124.5 → 124.5 MiB on the first default-loom boot, 124.6 → 124.3 MiB on the second and 166.4 → 166.9 MiB on the wide loom.

Five paired trials per build time complete compiler commands on one physical core.

| Compiler command, s | Preceding review | Both changes |
|---|---:|---:|
| Hoon | 2.959 | 2.942 |
| Lull | 2.142 | 2.162 |
| Zuse | 1.244 | 1.249 |

The desk rebuild uses two runs per executable and cold replay through event 143 uses four. The builds exchange cores between paired trials. Other qualification jobs run concurrently. Wall time, user CPU time and peak RSS are separate measurements.

| Workload | Wall, review → both, s | User CPU, review → both, s | Peak RSS, review → both, MiB |
|---|---:|---:|---:|
| Desk rebuild | 74.00 → 70.46 | 66.30 → 67.46 | 348.1 → 348.3 |
| Cold replay | 80.33 → 81.45 | 79.66 → 80.03 | 815.7 → 815.8 |

Eight native suites pass on both loom widths. The compiler and jets suites also pass under AArch64 emulation on both widths. Develop, preceding review and both candidate widths reproduce the same byte stream for 2,560 alternating-call products, 64 complete errors and 3,584 ordered callback messages across changing scry namespaces. Repeating the default-loom comparison with Nock tracing, CPU profiling and RAM debugging enabled individually and together also yields the same trace. Adding an overlapping registration at axis 6 after warming a gate at axis 7 reproduces develop’s selection for both call orders. Both widths match all 162 upstream canonical lengths and SHA-256 hashes over 34.72 GB of replay and compiler products per width. Develop opens the checkpoint saved by the candidate at event 241 and replays through event 249.

<a id="change-26e40d60b2"></a>

### Infer the types of atom literals directly

Kelvin 135 `+play:ut` gives a fixed atom literal a singleton type containing its aura and value. An ordinary unfixed atom literal carries only the aura. An unfixed null has the singleton value zero. The jet constructs those types directly. Boolean literals with an unfixed value, invalid nulls and cell-valued literals use the Hoon gate. The change adds no persistent state. [26e40d60b2](https://github.com/yapishu/vere/commit/26e40d60b2a678f26e76f8d20830d7cffcfe3b55) · [Preceding runtime](https://github.com/yapishu/vere/commit/e613545fa2790f8d49cb0e8266e5dc964140a4f8) · [Kelvin 135 literal type rules](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10548-L10555)

An instrumented runtime counts each call by literal kind. The compiler rows cover the compilation event alone. The final column includes every literal passed back to Hoon.

| Workload | Literal calls | Fixed atoms handled | Unfixed atoms handled | Evaluated by Hoon |
|---|---:|---:|---:|---:|
| Desk rebuild | 666,936 | 525,920 | 131,169 | 9,847 |
| Hoon | 61,154 | 45,206 | 14,729 | 1,219 |
| Lull | 50,748 | 37,941 | 11,621 | 1,186 |
| Zuse | 26,909 | 11,640 | 15,055 | 214 |

In the compiler workloads, each of Hoon, Lull and Zuse supplies sixteen captured expressions of each literal kind. The desk supplies 32 of each kind. The ship evaluates each input list 32 times, preserving the captured values and their order. A separate workload alternates fixed and unfixed unsigned literals over the integers 1 through 4,096. The `+mint` cases use the same inputs with subject and goal `%noun`. The timer covers the gate calls and list traversal. Every build returns the same SHA-256 of the full jammed product after timing.

Each boot rotates release binaries on one core. Times are median milliseconds after one warm-up, with eleven measured rounds on each default-loom boot and seven on the wide loom.

| Live workload, ms | Develop | Preceding | Review | Second boot, preceding / review | Wide loom, preceding / review |
|---|---:|---:|---:|---:|---:|
| Fixed atom literals | 0.436 | 0.310 | 0.224 | 0.304 / 0.244 | 0.291 / 0.246 |
| Unfixed atom literals | 0.409 | 0.296 | 0.232 | 0.295 / 0.241 | 0.283 / 0.236 |
| Mixed literals from the compilers | 0.830 | 0.590 | 0.470 | 0.613 / 0.477 | 0.569 / 0.460 |
| Mixed literals from the desk rebuild | 0.580 | 0.420 | 0.333 | 0.475 / 0.336 | 0.392 / 0.322 |
| 4,096 distinct literals | 1.146 | 0.842 | 0.654 | 0.855 / 0.678 | 0.826 / 0.681 |
| Mint the mixed compiler literals | 1.235 | 0.901 | 0.922 | 0.916 / 0.904 | 0.933 / 0.948 |
| Mint 4,096 distinct literals | 6.037 | 4.310 | 4.039 | 4.147 / 3.967 | 4.574 / 3.968 |

Eight alternating trials per build start the compiler windows from identical checkpoints on one core. The cold replay uses four paired trials with exchanged cores. The replay timings overlap validation jobs.

| Workload | Preceding | Review | Peak RSS, preceding / review |
|---|---:|---:|---:|
| Compile Hoon | 3.095 s | 3.099 s | 216.8 / 216.9 MiB |
| Compile Lull | 2.218 s | 2.239 s | 228.0 / 228.1 MiB |
| Compile Zuse | 1.256 s | 1.234 s | 226.9 / 227.0 MiB |
| Cold replay through event 143 | 84.32 s | 84.33 s | 815.6 / 816.2 MiB |

Both loom widths pass eight native suites. Develop and review agree on 903 generated literal types, including values around powers of two through 128 bits and literals containing nested cells. Both widths reproduce develop’s four expected failures and five successes for the null and boolean checks. The bootstrap core, 155 replay products and six compiler-window products match develop’s canonical jam lengths and SHA-256 across 34,718,861,096 bytes per width. Develop reopens a checkpoint written by review at event 241 and replays through 249.

<a id="change-6c6fe6ce10"></a>
<a id="change-c8cf33d0e9"></a>

### Resolve wings directly from the subject and reuse numeric paths

A numeric wing lists axes in the same order as the vein that `+fond:ut` returns. Vere reads the axes from right to left, passing each projected type to the next step. A successful lookup retains the original wing as its vein. The existing 16-limb stack holds the direct axes across projections through a fork. [Numeric wing implementation](https://github.com/yapishu/vere/commit/6c6fe6ce10b3ac166814abaaabfb28290b8842ad) · [Kelvin 135 wing resolution](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L9372-L9397) · [Gill, Launchbury and Peyton Jones, *A Short Cut to Deforestation*](https://doi.org/10.1145/165180.165214)

A wing that contains a name or another kind of limb starts directly on the subject. After the first lookup, the port owns the type and vein for the next step. This removes three allocations at entry. [Starting subject implementation](https://github.com/yapishu/vere/commit/c8cf33d0e91902710d6d469c81daccf5fe70fedf) · [Preceding runtime](https://github.com/yapishu/vere/commit/26e40d60b2a678f26e76f8d20830d7cffcfe3b55)

The desk rebuild has 2,296,733 nonempty wings made entirely of direct axes. Of these, 2,296,162 have one axis and 571 have two. The numeric implementation removes five cell allocations per successful step and three additional allocations when the lookup punts. On the other 4,560,259 nonempty wings, starting directly on the subject removes three allocations apiece. Each instrumented release times every seventeenth lookup. The timing columns give median x86 timestamp-counter ticks per call over four runs, including punts.

| Workload | Nonempty numeric wings | Cells avoided, numeric wings | Cells avoided, other wings | Single-axis ticks, preceding → review | All lookup ticks, preceding → review |
|---|---:|---:|---:|---:|---:|
| Hoon | 183,057 | 889,494 | 1,683,867 | 233.6 → 188.5 | 1488.9 → 1423.9 |
| Lull | 289,660 | 1,397,201 | 950,214 | 235.4 → 195.1 | 1108.6 → 1053.6 |
| Zuse | 81,597 | 401,569 | 556,647 | 237.1 → 177.5 | 1060.5 → 960.6 |
| Desk rebuild | 2,296,733 | 11,199,838 | 13,680,777 | 299.1 → 250.0 | 1368.0 → 1311.8 |

Each live workload resolves 4,096 prebuilt wings against a named record type. Release binaries rotate on the same core. The default loom has one warm-up and nine measured rounds per boot. The wide loom has one warm-up and seven measured rounds. Each command checks the digest of the complete list of results.

| Live Dojo, ms | Develop | Preceding | Review | Second boot, preceding / review | Wide loom, preceding / review |
|---|---:|---:|---:|---:|---:|
| One axis | 5.762 | 0.631 | 0.598 | 0.639 / 0.587 | 0.694 / 0.655 |
| Two axes | 8.101 | 0.711 | 0.624 | 0.729 / 0.601 | 0.817 / 0.695 |
| Four axes | 11.631 | 0.922 | 0.710 | 0.925 / 0.658 | 1.403 / 0.913 |

With 4,096 distinct input wings still live, the collector measures the additional storage reachable from their results. On the default loom this falls from 320 to 192 KiB for one axis, from 448 to 192 KiB for two axes, and from 704 to 192 KiB for four axes. These sizes double on the wide loom. Once the inputs are released, both builds retain the same number of bytes in the results. Median combined king and worker PSS is 125.5 → 124.4 MiB and 124.4 → 125.5 MiB on the default loom and 160.6 → 159.9 MiB on the wide loom.

Seven alternating trials per build time each complete compiler event. Three cold replays per build rotate across three physical cores alongside the numeric-only implementation. The cold replay ranges are 80.91–90.68 s on the preceding review and 83.02–89.01 s on review.

| Workload | Preceding | Review | Peak RSS, preceding / review |
|---|---:|---:|---:|
| Compile Hoon | 3.016 s | 2.996 s | 216.9 / 216.7 MiB |
| Compile Lull | 2.187 s | 2.164 s | 228.2 / 228.1 MiB |
| Compile Zuse | 1.192 s | 1.180 s | 227.2 / 227.0 MiB |
| Cold replay through event 143 | 85.37 s | 87.07 s | 816.2 / 815.8 MiB |

Eight native suites pass on each loom width. The preceding runtime and review agree on all 7,218,549 complete lookup results and punts during the desk rebuild. Both builds on both widths emit byte-identical traces for 32,768 generated cases, including forks, malformed wings, zero axes and lengths on either side of the native limit. Six live Dojo comparisons cover named and missing compiler arms, mixed wings and numeric selections through `+fond`, `+find` and `+play`. Both widths reproduce develop’s 162 canonical lengths and SHA-256 hashes across 34,718,861,096 bytes of replay and compiler products. Develop reopens review’s checkpoint at event 241 and replays through event 249.

<a id="change-6008a021a6"></a>

### Infer cast and base mold types directly

In Kelvin 135, `+play:ut` infers several forms from one child under the original subject. For example, the left operand of `^-` supplies its result type. A Hoon expression that invokes raw Nock has type `%noun`. For an atom or null base mold, Vere derives the type of its default expression directly. The universal and flag molds go through Hoon’s expansion. The jet reads at most two wrappers per attempt so that Hoon can retry at successive children in linear time. The result uses the current subject and expression on every call. [6008a021a6](https://github.com/yapishu/vere/commit/6008a021a68f1be1f7ecb60adad68ef256fc801d) · [Preceding runtime](https://github.com/yapishu/vere/commit/c8cf33d0e91902710d6d469c81daccf5fe70fedf) · [Kelvin 135 type inference](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10535-L10592) · [Base mold expansion](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L7695-L7722) · [Wadler and Hughes, *Projections for Strictness Analysis*](https://homepages.inf.ed.ac.uk/wadler/topics/strictness-analysis.html)

An instrumented release compares every newly handled result with execution of the Hoon arm on the same core. The base mold column includes both direct and wrapped expressions.

| Compiler workload | Newly handled calls | Through a wrapper | Base molds |
|---|---:|---:|---:|
| Hoon | 52,827 | 32,626 | 7,816 |
| Lull | 45,691 | 30,642 | 1,287 |
| Zuse | 19,242 | 13,338 | 1,826 |
| Desk rebuild | 798,153 | 504,081 | 16,213 |

In four shuffled Lull compilations, adding direct results for the universal and void molds to the wrapper and leaf cases takes 2.764 s, up from 2.204 s. In a separate five-round comparison, handling the universal mold only at the root still takes 2.754 s, versus 2.092 s with Hoon expanding it. In the Lull event, the preceding review records 26,766 misses in `+mint` and 34,375 in `+mull`. The shortcut raises those counts to 34,584 and 45,000. Review records 25,588 and 33,166.

Live Dojo batches repeat captured expressions 32 times. The three compilers supply 43 base mold samples (13 distinct) and 48 cast samples (10 distinct). The desk supplies 16 of each (6 distinct molds and 9 distinct casts). The direct-leaf workload has 38 samples and two distinct expressions. Generated workloads use 4,096 different literal operands. Each column gives a median over thirteen timed rounds after one warm-up. Binaries alternate on the same physical core and check the full product digest outside the timer.

| Live Dojo, ms | Develop | Preceding review | Review | Second boot, preceding / review | Wide loom, preceding / review |
|---|---:|---:|---:|---:|---:|
| Base molds from Hoon, Lull and Zuse | 1.572 | 0.799 | 0.641 | 0.788 / 0.634 | 0.764 / 0.616 |
| Base molds from the desk rebuild | 0.565 | 0.288 | 0.223 | 0.291 / 0.224 | 0.279 / 0.219 |
| Casts from Hoon, Lull and Zuse | 0.607 | 0.336 | 0.247 | 0.332 / 0.247 | 0.319 / 0.260 |
| Casts from the desk rebuild | 0.211 | 0.115 | 0.092 | 0.116 / 0.090 | 0.112 / 0.093 |
| Direct leaves from Hoon, Lull and Zuse | 0.369 | 0.212 | 0.192 | 0.214 / 0.190 | 0.205 / 0.198 |
| 4,096 distinct casts to the universal mold | 4.747 | 2.302 | 2.074 | 2.293 / 2.102 | 2.342 / 2.202 |
| 4,096 distinct casts to an atom mold | 4.310 | 2.132 | 0.640 | 2.103 / 0.649 | 2.381 / 1.148 |
| 4,096 distinct casts to a null atom mold | 4.418 | 2.146 | 0.646 | 2.121 / 0.640 | 2.255 / 1.002 |
| 4,096 distinct casts to the null mold | 4.359 | 2.215 | 0.732 | 2.235 / 0.707 | 2.166 / 0.764 |
| Compile the 4,096 atom casts with `+mint` | 14.635 | 8.241 | 7.010 | 8.372 / 6.820 | 8.633 / 7.357 |
| Compile the 4,096 universal casts with `+mint` | 14.325 | 8.449 | 8.058 | 8.166 / 7.883 | 8.106 / 7.924 |
| 4,096 distinct casts to a raw Nock result | 1.690 | 1.050 | 0.780 | 0.990 / 0.777 | 1.243 / 1.259 |
| Four nested wrappers around the raw Nock result | 3.525 | 1.570 | 1.245 | 1.531 / 1.270 | 1.628 / 1.732 |
| Compile the 4,096 raw Nock casts with `+mint` | 10.738 | 6.776 | 6.638 | 6.754 / 6.682 | 6.919 / 6.731 |

On the wide loom the generated four-wrapper raw Nock case takes 1.732 ms on review and 1.628 ms on the preceding review. The captured compiler casts take 0.260 ms and 0.319 ms, respectively.

Sixteen calls through 512, 2,048 and 8,192 nested wrappers around a flag mold take 0.540 / 0.567, 5.043 / 5.141 and 17.461 / 17.823 ms respectively (preceding / review). Median combined king and worker PSS across the live workloads is 126.1 / 126.6 MiB and 126.1 / 126.5 MiB on the two default-loom boots and 167.7 / 167.7 MiB on the wide loom.

Eight alternating runs per review binary time each compiler command after the other measurements finish. Develop runs each command three times on the same core, from checkpoints prepared by develop so its bytecode cache is warm. Four runs per build time each replay workload, rotating binaries across the same two physical cores. The desk starts at event 15 and plays event 16.

| Workload, s | Develop | Preceding review | Review | Peak RSS, preceding / review, MiB |
|---|---:|---:|---:|---:|
| Compile Hoon | 10.278 | 2.530 | 2.564 | 216.7 / 216.8 |
| Compile Lull | 8.233 | 1.869 | 1.778 | 228.1 / 228.0 |
| Compile Zuse | 3.377 | 1.073 | 1.076 | 227.0 / 227.1 |
| Cold replay through event 143 | — | 85.060 | 85.255 | 815.5 / 815.9 |
| Desk rebuild at event 16 | — | 67.860 | 67.705 | 348.2 / 348.4 |

Eight native suites pass on each loom width. Live comparisons with develop cover selected and discarded operands, subject-dependent wings, Hoon error tangs, nonstandard input shapes and 256 nested wrappers. Both widths match develop’s canonical lengths and SHA-256 hashes for 162 replay and compiler products totaling 34,718,861,096 bytes per width. Develop reopens the review checkpoint at event 241 and replays through event 249.

<a id="change-bb44c08e87"></a>

### Expand type legs in their compiler context

A held type records the subject type and Hoon expression needed to expand it. On a Kelvin 135 `+rest` miss, Vere checks the current set of active legs, adds the new leg, and passes the updated compiler context to its `+play` gate. An active leg enters the Hoon cycle arm, which produces the `rest-loop` diagnostic. The jet uses the existing `+rest` memo key and lookup order. [Hoon definition](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10823-L10830) · [Runtime implementation](https://github.com/yapishu/vere/commit/bb44c08e8718237f86f56c4eb30bcd633e82b2fd)

Each live batch runs in a fake ~zod Dojo. Binaries alternate on one physical core, and the driver compares SHA-256 of the complete jammed result outside the timer. Each entry is the median of eleven rounds after one warm-up. Field reads use the same expression under 2,048 different subject types. The gate rows apply the same parsed Hoon gate under 128 different subject types.

| Live Dojo, ms | Develop | Preceding review | Review | Second boot, preceding / review |
|---|---:|---:|---:|---:|
| 2,048 literal atoms | 2.131 | 1.136 | 0.746 | 1.130 / 0.748 |
| 2,048 casts | 3.809 | 1.148 | 0.740 | 1.161 / 0.749 |
| 2,048 subject fields | 4.454 | 1.214 | 0.836 | 1.201 / 0.826 |
| 2,048 casts, 2,048 active legs | 5.629 | 2.586 | 2.133 | 2.762 / 2.170 |
| 128 gate expressions | 1.064 | 0.394 | 0.379 | 0.400 / 0.380 |
| 128 casts around gate expressions | 0.244 | 0.074 | 0.052 | 0.079 / 0.051 |

In a separate instrumented worker, the timer starts on a cache miss and stops at the first matching `+play` call with the same gene and subject type. It samples every eighth miss when no other sample is active. The cell count records calls to `u3i_cell` over that same interval. Each run samples the same number of misses and reaches the matching `+play` on every sample. Compiler rows use four runs per path and the desk row uses two.

| Workload | Total misses | Sampled misses | Before `+play`, preceding / review, ms | Cell constructions, preceding / review |
|---|---:|---:|---:|---:|
| Hoon | 43,206 | 4,855 | 4.69 / 3.63 | 41,240 / 36,406 |
| Lull | 22,907 | 2,818 | 2.88 / 2.34 | 25,229 / 21,563 |
| Zuse | 15,867 | 1,909 | 1.86 / 1.52 | 16,816 / 14,518 |
| Desk rebuild | 580,031 | 70,313 | 64.55 / 52.68 | 608,584 / 530,964 |

The desk makes 2,263,528 requests. Preparation accounts for 2.5% of the time inside the preceding review’s sampled misses. Including `+play`, the same sampled calls construct 33,044,448 / 33,074,000 cells (preceding / review). Median combined king and worker PSS across the live batches is 144.3 / 144.4 MiB on the first boot and 145.1 / 145.2 MiB on the second.

Each compiler command runs seven times per review binary and three times on develop, interleaved on one physical core from checkpoints with warm bytecode. Cold replay through event 143 uses three runs per review binary and one on develop. Desk rebuilds use four runs per review binary starting from event 15. The review binaries swap physical cores between replay trials. Peak RSS is for the replay process.

| Workload, s | Develop | Preceding review | Review | Peak RSS, preceding / review, MiB |
|---|---:|---:|---:|---:|
| Compile Hoon | 10.420 | 2.540 | 2.542 | 216.7 / 216.6 |
| Compile Lull | 8.315 | 1.796 | 1.774 | 228.0 / 227.7 |
| Compile Zuse | 3.374 | 1.078 | 1.071 | 227.0 / 227.5 |
| Cold replay through event 143 | 332.77 | 82.05 | 80.86 | 815.8 / 815.8 |
| Desk rebuild at event 16 | — | 63.32 | 63.13 | 348.4 / 348.1 |

Eight native suites pass on each loom width. For 512 inputs per width, the running jet and direct evaluation of the Hoon arm agree on the full results returned by `+mule`, including error tangs. The two loom widths also agree with develop. The cases cover fresh and active legs, mixed membership, malformed trees and genes, and both settings of the compiler’s vet flag. Each width matches develop’s canonical lengths and SHA-256 hashes for 162 replay and compiler products totaling 34,718,861,096 bytes. Develop resumes the checkpoint saved at event 241 and replays through event 249.

<a id="change-79dd3b90f8"></a>

### Infer named types from their child expression

In Kelvin 135, `^=` with a term name expands to a composition that infers the child’s type and attaches a face. Vere’s `+play` jet applies `+face` directly when it can infer the child within its three-step budget. A compound skin or an unsupported child goes through Hoon with the original expression, preserving its diagnostics. A bare `%tune` uses the same face constructor. This eliminates the intermediate syntax tree in the term case, an instance of the idea behind deforestation. [Hoon expansion](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L8248-L8254) · [Hoon type inference](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10556-L10571) · [Wadler, Deforestation](https://homepages.inf.ed.ac.uk/wadler/topics/deforestation.html) · [Runtime implementation](https://github.com/yapishu/vere/commit/79dd3b90f84a88ba240e00e65efd11dae3fdf48b)

The captured batch repeats 85 distinct compiler inputs 32 times under the noun subject type. All 85 occur in Zuse, 30 also occur in Hoon, 27 in Lull and 31 in the event-16 desk rebuild. Each generated batch has 2,048 distinct inputs. Each entry is the median of ten timed rounds after one warm-up. Binaries alternate on one physical core and the driver compares the SHA-256 of each complete jammed product outside the timer.

| Live Dojo, ms | Develop | Preceding review | Review | Second boot, preceding / review | 64-bit loom, preceding / review |
|---|---:|---:|---:|---:|---:|
| Captured compiler expressions | 4.461 | 1.620 | 0.894 | 1.599 / 0.893 | 1.657 / 0.973 |
| Named atom literals | 5.066 | 2.519 | 1.256 | 2.607 / 1.280 | 2.912 / 1.760 |
| Three nested names | 11.722 | 4.763 | 2.619 | 4.700 / 2.612 | 5.329 / 3.131 |
| Bare face constructors | 1.839 | 1.448 | 1.219 | 1.579 / 1.186 | 1.847 / 1.677 |
| Name after a literal (`%tsgr`) | 2.633 | 1.845 | 1.407 | 1.812 / 1.514 | 2.652 / 1.634 |
| Reversed composition (`%tsgl`) | 3.868 | 2.276 | 1.540 | 2.418 / 1.665 | 2.560 / 1.863 |
| Named casts | 5.492 | 2.764 | 1.518 | 2.885 / 1.634 | 3.062 / 1.863 |
| Compile named literals with `+mint` | 8.404 | 4.666 | 4.763 | 4.751 / 4.755 | 5.674 / 5.615 |

For 16 expressions with 2,048 nested names each, the median rises from 17.486 to 18.089 ms. Median combined king and worker PSS across the live batches is 224.2 / 224.3 MiB on the first boot, 224.3 / 224.7 MiB on the second, and 238.4 / 238.1 MiB on the wide loom (preceding / review).

In an instrumented worker, every 64th successful call in each expression category also runs the Hoon arm with the preceding jet available for recursive calls. The worker compares the complete noun products and alternates which path it times first. The timings below sum thread CPU time over those samples in a run. Compiler rows take the median of four runs and the desk row takes the median of two. A separate pair of workers counts noun cells constructed across the whole workload, including bulk constructors and road promotion.

| Workload | Eligible calls | Calls checked per run | Sampled CPU, Hoon arm / review, ms | Fewer cells across workload |
|---|---:|---:|---:|---:|
| Hoon | 105,794 | 1,655 | 1.878 / 0.569 | 812,945 |
| Lull | 27,091 | 425 | 0.820 / 0.298 | 123,258 |
| Zuse | 21,340 | 335 | 0.399 / 0.109 | 171,010 |
| Desk rebuild | 517,297 | 8,084 | 10.198 / 3.307 | 2,208,055 |

Each compiler command runs seven times per review binary and three times on develop, interleaved on one physical core from checkpoints with warm bytecode. The replay medians use four paired runs per review binary with two physical core assignments. Each accepted pair spends at least 98% of its wall time on user CPU in both runs. Develop runs cold replay once. RSS is the median process peak.

| Workload, s | Develop | Preceding review | Review | Peak RSS, preceding / review, MiB |
|---|---:|---:|---:|---:|
| Compile Hoon | 10.374 | 2.528 | 2.539 | 216.6 / 216.8 |
| Compile Lull | 8.253 | 1.776 | 1.787 | 227.8 / 227.8 |
| Compile Zuse | 3.405 | 1.072 | 1.071 | 227.5 / 227.5 |
| Cold replay through event 143 | 325.49 | 85.05 | 85.98 | 815.7 / 815.9 |
| Desk rebuild at event 16 | — | 65.84 | 66.00 | 347.9 / 348.2 |

Eight native suites pass on each loom width on x86-64. The AArch64 jets suite also passes on both loom widths under emulation. For 1,024 inputs per width, the jet and direct Hoon evaluation agree on the full results of `+mule`, including error tangs. Both widths match develop’s canonical lengths and SHA-256 hashes for 162 replay and compiler products totaling 34,718,861,096 bytes per width. Develop resumes the review checkpoint saved at event 241 and replays through event 249.

<a id="change-3277005f80"></a>

### Bind literal subjects directly into registered cores

Nock 8 can bind a literal to its subject and immediately register the resulting core with a literal `%fast` hint. Vere recognizes one or two consecutive bindings in the existing bytecode. It constructs the core directly, registers it at the original site and continues at the next instruction. `+nest:ut` uses both forms when it enters its subtype worker. That worker receives the complete core and performs its usual memo lookups and failure handling. [3277005f80](https://github.com/yapishu/vere/commit/3277005f8084981efa84ee55f32b4d0dac305035) · [Preceding review eb99dec7d4](https://github.com/yapishu/vere/commit/eb99dec7d4b43f4a3364ab97e13915f30de38129)

Each row gives median elapsed milliseconds across ten measured rounds after one warm-up on each of two fake ~zod boots. The three binaries rotate on one physical core per boot. Jam and SHA-256 run outside the timed expression and check each result. The mixed batch repeats 140 distinct, size-bounded queries from Hoon, Lull, Zuse and the desk rebuild 16 times, preserving the strictness argument.

| Workload | Develop, boots A / B (ms) | Preceding review (ms) | This change (ms) | Less time vs preceding |
|---|---:|---:|---:|---:|
| 4,096 distinct atom types against `%noun` | 1.6705 / 1.6710 | 1.2090 / 1.1940 | 1.0220 / 1.0125 | 15.2–15.5% |
| 4,096 record types against themselves | 2.0895 / 2.0950 | 1.4980 / 1.4640 | 1.3245 / 1.3035 | 11.0–11.6% |
| 4,096 record types against their named form | 4.3765 / 4.4425 | 2.0925 / 2.0265 | 1.8580 / 1.8565 | 8.4–11.2% |
| 4,096 record types against a cell of two nouns | 5.9900 / 5.9520 | 2.1180 / 2.0980 | 1.9670 / 1.9220 | 7.1–8.4% |
| 41 captured universal or identical-type queries × 16 | 0.3325 / 0.3300 | 0.2530 / 0.2530 | 0.2325 / 0.2285 | 8.1–9.7% |
| 140 captured mixed queries × 16 | 1.1815 / 1.1655 | 0.8885 / 0.8825 | 0.8185 / 0.8025 | 7.9–9.1% |

The event-16 desk rebuild takes the one-binding path 9,131,594 times and the two-binding path 8,639,813 times. Median combined king and worker PSS across the live batches is 141.9 / 141.9 MiB on develop, 123.0 / 126.3 MiB on the preceding review, and 123.2 / 126.6 MiB on this change.

In a separate desk rebuild, the instrumented interpreter randomly chooses the ordinary or combined instructions for every eligible sequence. It times one in 257 with the x86 timestamp counter. Across 69,150 samples, mean time for one binding is 214.0 → 159.3 ticks (25.6% less), and for two bindings it is 246.3 → 144.8 ticks (41.2% less). The interval starts after recognizing the sequence and ends when registration returns. Timer overhead is included.

The compiler rows use five alternating trials on identical pre-command checkpoints. Replay rows give wall-clock medians across three paired trials on rotating cores. Independent workloads run concurrently.

| Workload | Preceding review (s) | This change (s) |
|---|---:|---:|
| Self-hosted Hoon | 3.167 | 3.119 |
| Lull | 2.257 | 2.224 |
| Zuse | 1.397 | 1.316 |
| Desk rebuild, event 16 | 71.140 | 70.090 |
| Cold replay through event 143 | 91.450 | 88.310 |

The three cold replay pairs take 91.45 / 96.51, 91.76 / 88.31 and 83.38 / 82.07 seconds (preceding review / this change). Median peak RSS is 815.9 / 815.8 MiB. In an independent control, `+open` on 169 captured expressions repeated 16 times takes 1.029 / 1.045 ms.

Eight native suites pass on each loom width. Both reproduce develop’s bootstrap core, 155 replay products and six compiler products by canonical jam length and SHA-256, covering 34,718,861,096 bytes per width. Develop resumes a checkpoint the candidate writes at event 241 and completes events 242–249. A live strict subtype call following a loose negative and 160,000 intervening subtype checks reproduces develop’s full error noun on both widths.

<a id="change-211fe35281"></a>

### Compare pivot hashes during map and set insertion

Vere orders map and set keys by their 31-bit noun hash (mug). Point insertion carries the query mug down the tree and reads the pivot mug already used to place each key. Different mugs select a branch immediately. On a mug tie, distinct handles still require full noun equality. Unequal keys with the same mug use the usual noun ordering. A root match needs no hash. The change adds no fields to tree nodes. [211fe35281](https://github.com/yapishu/vere/commit/211fe3528138bfb808ffa6a72bee48f518b9cde0) · [Preceding review 7c122206b7](https://github.com/yapishu/vere/commit/7c122206b74b9c1b3f3ff0e8bb802bd8fdc1bbd1)

The manifest fixtures use path-component lists as keys and Git blob IDs as map values. Fresh construction inserts revision one into an empty tree. An update puts each entry from revision two into the original tree. Arvo supplies 671 and 531 paths and Vere supplies 1,306 and 1,329. Times are median CPU milliseconds per complete manifest. Each of twelve rotating trials times 35 passes per implementation on a pinned core. The two loom widths run on separate cores. [Fixture revisions and workload](#change-aa4bb8c2c5)

| Fixture | Operation | 32-bit preceding → this (ms) | Less time | 64-bit preceding → this (ms) | Less time |
|---|---|---:|---:|---:|---:|
| Arvo | Fresh map | 0.536 → 0.486 | 9.4% | 0.797 → 0.717 | 10.1% |
| Arvo | Update map | 0.421 → 0.376 | 10.7% | 0.652 → 0.590 | 9.5% |
| Arvo | Fresh set | 0.476 → 0.475 | 0.1% | 0.745 → 0.679 | 8.8% |
| Arvo | Update set | 0.266 → 0.255 | 4.3% | 0.421 → 0.385 | 8.5% |
| Vere | Fresh map | 1.167 → 1.075 | 7.8% | 1.834 → 1.658 | 9.6% |
| Vere | Update map | 0.359 → 0.258 | 28.0% | 0.511 → 0.407 | 20.3% |
| Vere | Fresh set | 1.102 → 1.097 | 0.5% | 1.766 → 1.636 | 7.4% |
| Vere | Update set | 0.277 → 0.254 | 8.3% | 0.418 → 0.346 | 17.2% |

A running Kelvin 135 fake ~zod splits Lull source into 8,192 consecutive 16-byte keys. The build cases fold the ordinary insertion gate over the keys. The update traverses the keys again and writes each key plus one as its value. Separate set controls apply each key independently to the same empty or twelve-element set. The Dojo reports elapsed time inside the computation. Each trial rotates builds on one core and checks the SHA-256 of the jammed result. The first three rows use twelve trials and the controls use ten.

| Live Dojo workload | Develop (ms) | Preceding review (ms) | This change (ms) |
|---|---:|---:|---:|
| Build map | 6.897 | 5.494 | 4.627 |
| Update map | 8.869 | 7.186 | 6.310 |
| Build set | 6.662 | 4.891 | 4.710 |
| Insert into empty set | 1.599 | 0.902 | 0.909 |
| Insert into twelve-element set | 2.598 | 1.667 | 1.645 |
| Membership in twelve-element set | 1.917 | 1.117 | 1.174 |

Median combined king and worker PSS across the live build and update cases is 177.1 MiB on develop, 164.7 MiB on the preceding review and 165.1 MiB on this change. Keeping the original manifest root, every sixteenth update and the final root gives identical live loom word counts on both implementations for each fixture and width.

The event-16 desk rebuild calls set insertion 11,270,479 times. Two diagnostic runs sample one call in 313, randomly time the preceding or current insertion body first, then check the other product for equality. The second run reverses the assignment of implementations to timer branches. For 25,786 nonempty-set samples per run, mean elapsed ticks fall from 1,017 to 580 and from 1,040 to 511 (42.9% and 50.9%). These intervals include timer overhead. On empty sets the sign changes when the timer branches switch. The live empty-set row above measures that case independently.

Compiler medians cover five alternating trials from fixed pre-command checkpoints. Replay medians cover four alternating pairs per workload with independent workloads on separate cores.

| Workload | Preceding review (s) | This change (s) |
|---|---:|---:|
| Self-hosted Hoon | 2.968 | 2.856 |
| Lull | 1.968 | 1.984 |
| Zuse | 1.287 | 1.257 |
| Desk rebuild, event 16 | 62.17 | 63.53 |
| Cold replay through event 143 | 82.10 | 79.09 |

Four additional cold replay pairs run simultaneously on separate physical cores and swap cores between builds. Their times in seconds are 83.49 / 82.93, 82.72 / 79.52, 74.25 / 75.70, 72.07 / 71.95 (preceding / this), a median paired reduction of 0.4%. Cold replay peak RSS is 815.8 MiB on the preceding review and 815.7 MiB on this change.

Each loom width matches develop’s insertion functions on 13,824 canonical and unordered-tree products and 18 malformed-input product or bail comparisons. All retained manifest versions match by canonical bytes across widths. Eight native test suites pass per width. Both widths reproduce develop’s canonical jam lengths and SHA-256 digests for the bootstrap core, 155 replay products and six compiler products (34,718,861,096 bytes per width). Develop reopens this runtime’s event-241 checkpoint and completes events 242–249.

<a id="change-daf1081039"></a>

### Find compiled programs before allocating their cache keys

Vere looks up a compiled Nock program by its prefix and formula. It hashes those two nouns as a pair, follows the hash through the table and checks the stored key. Identical fields settle a hit immediately. Separately allocated equal nouns and hash collisions go through ordinary noun equality as needed. A miss constructs the key for the search through parent roads and for insertion. This is an application of heterogeneous lookup. [daf1081039](https://github.com/yapishu/vere/commit/daf1081039610cbcffec8c1cb6769db0399e2dbe) · [Preceding review](https://github.com/yapishu/vere/commit/9aa43585bccf0ba57c5144b6dcaeb3de31dd982a) · [Wakely, Lavavej and López Muñoz, *Adding heterogeneous comparison lookup to associative containers*](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2013/n3657.htm)

**Live Dojo.** Each fake ~zod reads the 4,842 lines of the Kelvin 135 Lull source. The dynamic cases use Nock 2 to execute a formula supplied with each record. Two direct gate calls compute the same length and blank-line lists. The remaining cases evaluate 8,192 increments or field reads and 1,024 decimal formatting or parsing calls. Times are median milliseconds over eleven alternating trials per build on each boot. The three builds agree on the SHA-256 of every complete jammed result. Hashing runs outside the timer.

| Workload | Develop | Preceding review | This change | Second boot, preceding → this |
|---|---:|---:|---:|---:|
| Identify blank lines | 0.325 | 0.302 | 0.242 | 0.314 → 0.251 |
| Measure line byte lengths | 0.830 | 0.622 | 0.557 | 0.679 → 0.553 |
| Read the text field from each record | 0.324 | 0.285 | 0.230 | 0.284 → 0.214 |
| Identify blank lines, direct gate | 0.094 | 0.050 | 0.053 | 0.057 → 0.055 |
| Measure byte lengths, direct gate | 0.576 | 0.403 | 0.402 | 0.420 → 0.402 |
| Repeated increment formula | 0.482 | 0.429 | 0.342 | 0.428 → 0.348 |
| Repeated field formula | 0.494 | 0.451 | 0.371 | 0.455 → 0.373 |
| Distinct increment formulas | 2.413 | 2.220 | 2.201 | 2.350 → 2.384 |
| Format atoms with a decimal gate | 0.186 | 0.131 | 0.124 | 0.132 → 0.123 |
| Parse atoms with a decimal gate | 0.164 | 0.129 | 0.121 | 0.132 → 0.123 |

Summed king and worker PSS sampled after the source commands is 167.6 → 168.3 MiB on the first boot and 167.6 → 168.3 MiB on the second. The increment, field and decimal series uses 156.6 → 155.3 MiB on the first boot and 156.6 → 155.3 MiB on the second.

**Program lookups.** The corpus contains 901 distinct formulas captured from ship replay and Hoon, Lull and Zuse compilation. Each pass looks them up on a populated child road. The prefix is zero or drawn from sixteen values. The equal-copy series queries a separately decoded copy of every formula. Each call checks the returned program against the program stored for that key. Times are CPU microseconds per 901 lookups across seven alternating process pairs.

| Prefix | Formula | 32-bit preceding → this | Less time | 64-bit preceding → this | Less time |
|---|---|---:|---:|---:|---:|
| Zero | Same noun | 28.42 → 17.92 | 36.9% | 28.66 → 18.40 | 35.8% |
| Zero | Equal copy | 39.98 → 37.99 | 5.0% | 41.99 → 38.59 | 8.1% |
| Mixed | Same noun | 31.31 → 17.47 | 44.2% | 31.61 → 17.32 | 45.2% |
| Mixed | Equal copy | 44.29 → 40.96 | 7.5% | 45.83 → 42.24 | 7.8% |

**Whole workloads.** During the event-16 desk rebuild, the running ship performs 14,643,906 program lookups and finds 13,690,937 on its current road. The lookup returns 13,181,957 results without constructing a key. Each compiler runs seven times per build, rotating execution order. Its checkpoint contains the same event history and a bytecode cache prepared by the matching runtime family. The timed windows exclude epoch rolls and stale-bytecode resets.

| Workload | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Compile Hoon | 11.427 s | 3.004 s | 3.037 s |
| Compile Lull | 9.361 s | 2.071 s | 1.975 s |
| Compile Zuse | 3.759 s | 1.201 s | 1.180 s |

Three alternating event-16 replay pairs take 62.95 → 60.69 s in median wall time. Median peak RSS is 348.2 → 348.0 MiB.

Both loom widths pass eight native suites, including a bytecode-cache test with four distinct keys sharing one mug. Across cold replay, checkpoint replay and the compiler windows, each width reproduces upstream’s canonical jam lengths and SHA-256 hashes for 162 cores and event products totaling 34,718,861,096 bytes. Develop also resumes the saved 32-bit checkpoint and completes events 242–249.

<a id="change-e3a773afcc"></a>

### Pass pair samples directly to prepared native workers

A collection jet that prepares a binary gate can pass the item and accumulator to the selected worker separately. An ordinary gate receives the pair as its sample. A native punt continues with its compiled arm. The interpreter’s call order and the jet’s argument checks also apply to each comparison in `+sort`. [e3a773afcc](https://github.com/yapishu/vere/commit/e3a773afcc96febed06a36e149f05bf8355527d3)

The two numbers in each cell are median milliseconds from independent Kelvin 135 Dojo boots. Each boot runs nine interleaved trials per binary on one core. The source is the byte list of `/sys/lull/hoon` from the running ship. The timed expression returns its full product before the harness jams and hashes it. The preceding review is [0cd56599c6](https://github.com/yapishu/vere/commit/0cd56599c6393151a5228a3942ae2df5a47ec8ed).

| Live Dojo workload | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Sum the Lull source bytes with `+roll` | 3.005 / 2.923 | 2.292 / 2.132 | 1.282 / 1.164 |
| Sum the same bytes with `+reel` | 3.380 / 3.329 | 2.818 / 2.591 | 1.773 / 1.619 |
| Find the largest source byte with `+roll` | 3.148 / 2.772 | 2.090 / 1.995 | 1.139 / 1.117 |
| Sort the first 4,096 source bytes with `+lth` | 19.929 / 19.469 | 14.586 / 14.209 | 5.673 / 5.632 |
| Sum a set of 16,384 atoms with `+rep:in` | 1.379 / 1.185 | 1.159 / 1.059 | 0.960 / 0.924 |
| Sum 4,096 bytes with an interpreted wrapper around `+add` | 0.470 / 0.418 | 0.288 / 0.278 | 0.281 / 0.281 |

In the desk rebuild, collections and parser reducers pass 719,920 pairs to prepared gates. Only 37 calls select a two-argument native worker in this workload. The live collection timings measure gates selected explicitly by the calling Hoon program.

<a id="change-472cfcaa1c"></a>

### Pass a selected field through a literal gate

A literal gate builder produces `[battery default-sample context]`. When its caller immediately replaces the sample with a subject field and kicks the gate, a sample worker can consume the field directly. The runtime checks both the builder’s registration and the selected arm against the supplied battery and parent. An unrecognized instruction, a missing field or a different registration takes the ordinary path. This applies to the registered `+cap`, `+mas`, `+mug` and `+flop` sample workers. [472cfcaa1c](https://github.com/yapishu/vere/commit/472cfcaa1c1ac39e407b7d6049ae4ec66b0a495b)

Each cell gives median milliseconds for nine trials in each of two live Dojo boots. The preceding review includes the prepared pair change. The captured rows repeat 256 evenly sampled axes of up to 32 bits from calls to `u3qc_cap` during the desk rebuild. Each path walk repeatedly applies `+cap` and `+mas` until the axis is 1 and returns all branch choices. The 16,384-axis input runs from 2 through 16,385. [e3a773afcc](https://github.com/yapishu/vere/commit/e3a773afcc96febed06a36e149f05bf8355527d3)

| Live Dojo workload | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Read the first branch of 16,384 axes | 1.487 / 1.469 | 1.074 / 1.082 | 0.751 / 0.739 |
| Read the remaining path of 16,384 axes | 1.481 / 1.462 | 1.082 / 1.073 | 0.747 / 0.741 |
| Read both fields of 16,384 axes | 2.799 / 2.792 | 1.875 / 1.875 | 1.273 / 1.274 |
| Read both fields of 8,192 axes sampled from compilation | 1.430 / 1.399 | 0.923 / 0.934 | 0.642 / 0.639 |
| Walk all branches of those 8,192 axes | 6.473 / 6.535 | 4.010 / 4.021 | 3.264 / 3.251 |
| Walk 128 axes of 129–192 bits | 5.188 / 5.260 | 3.234 / 3.219 | 2.636 / 2.597 |

The desk rebuild executes 6,142,706 direct `+cap` calls, 6,058,958 direct `+mas` calls and 225,482 calls to the other sample workers through literal gates. The 12,427,146 calls avoid constructing the two gate cells apiece. Both optimizations use existing registration data and add no persistent tables.

| Whole workload | Develop | Review before both changes | Both changes |
|---|---:|---:|---:|
| Compile Hoon | 10.764 s | 2.765 s | 2.767 s |
| Compile Lull | 8.705 s | 1.920 s | 1.893 s |
| Compile Zuse | 3.483 s | 1.136 s | 1.099 s |
| Cold replay through event 143 | 340.04 s | 80.78 s | 81.04 s |
| Cold replay peak RSS | 1144.84 MiB | 815.89 MiB | 815.71 MiB |

The compiler timings use checkpoints prepared independently by each binary, with setup and epoch changes outside the timer. The review columns use seven interleaved trials in the follow-up series. Develop uses three trials under the same conditions. In the first series, the preceding review and the candidate respectively take 3.063 and 3.002 s for Hoon, 1.974 and 2.058 s for Lull, and 1.186 and 1.191 s for Zuse. The cold replay wall time and process peak RSS use four matched runs per review binary with rotating core assignments and one develop run. All timed workloads use Kelvin 135 fake ships.

Both loom widths pass eight native suites and match develop on canonical jam lengths and SHA-256 hashes for 162 replay cores and event products (34,718,861,096 bytes per width). All twelve live workload products match across builds and loom widths. Three additional `+mink` comparisons match the complete success and failure products for malformed samples and axes at the 31-, 32-, 63-, 64- and 130-bit boundaries. Develop reopens the 32-bit checkpoint after the candidate plays events 233–241 and finishes events 242–249.

<a id="change-34bf418767"></a>

### Sort atoms by their verified numeric order

The prepared gate identifies the registered native implementation of `+lth`, `+lte`, `+gth` or `+gte`. On an all-atom list, equal keys are equal Nock values under all four comparators. Vere can share an already ordered list, count occurrences when a direct-atom interval fits in one counter per input element, or use its existing noun-order merge for sparse and arbitrary-precision atoms. A cell in the input or an ordinary Hoon comparator goes through the regular comparison gate. [34bf418767](https://github.com/yapishu/vere/commit/34bf41876735e32201d0e21aa1e71e8a311f6b06)

Each timing cell in the next two tables gives median milliseconds from nine interleaved trials in each of two independently booted Kelvin 135 fake ~zods. All three binaries run their timed Dojo expressions on the same physical core. The timed expression returns the entire product before the harness jams and hashes it. The source contains 4,841 Lull lines. The preceding review includes direct native pair arguments. [992ad8dbcc](https://github.com/yapishu/vere/commit/992ad8dbccfcc436140e2e6c57bd31fdc29c7f52)

| Workload | Develop | Preceding review | This change | Less time vs review |
|---|---:|---:|---:|---:|
| 4,096 Lull source bytes, ascending | 19.579 / 18.823 | 5.835 / 5.749 | 0.028 / 0.027 | 99.5% |
| Lull line lengths, descending inclusive | 4.434 / 4.418 | 1.494 / 1.494 | 0.044 / 0.046 | 96.9–97.1% |
| Lull line mugs, ascending | 2.340 / 2.338 | 0.878 / 0.874 | 0.246 / 0.247 | 71.7–72.0% |
| SHA-256 of the first 1,024 Lull lines, descending | 0.373 / 0.384 | 0.249 / 0.247 | 0.079 / 0.081 | 67.2–68.3% |
| 256 axes sampled from the desk rebuild, descending | 0.100 / 0.099 | 0.045 / 0.042 | 0.014 / 0.015 | 64.3–68.9% |
| 4,096 distinct acknowledgement numbers in set traversal order | 1.076 / 1.086 | 0.496 / 0.497 | 0.040 / 0.045 | 90.9–91.9% |
| Extract the keys of a 4,096-entry map and sort them | 3.331 / 3.306 | 0.751 / 0.768 | 0.308 / 0.304 | 59.0–60.4% |
| 1,024 consecutive atoms in ascending order, sort ascending | 7.662 / 7.366 | 2.302 / 2.278 | 0.007 / 0.008 | 99.6–99.7% |
| Same input, sort descending | 7.886 / 7.551 | 2.273 / 2.254 | 0.010 / 0.010 | 99.6% |
| 256 source bytes with an interpreted comparison gate | 1.335 / 1.287 | 0.866 / 0.871 | 0.882 / 0.887 | 1.8% more |

Ablations isolate both choices. For the Lull bytes, a direct comparison sort takes 0.421 ms and the bounded histogram takes 0.028 ms. For the sparse line mugs, the histogram is ineligible. The existing noun-order merge takes 0.244 ms versus 0.672 ms with a general-purpose comparison sort on the same input.

Ames extracts and sorts the keys of its queued acknowledgement map. The Ethereum watcher uses the same expression for pending block numbers. The queue inputs above and below use synthetic identifiers, with map construction outside the timer. The first four rows below include key-set extraction, set traversal and sorting for 128 separate maps of consecutive numbers with different starting points. The last row runs the Steward mark’s complete JSON expression on the 256 galaxy numbers, including ship-name formatting. [Ames](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/vane/ames.hoon#L12304) · [Ethereum watcher](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/app/eth-watcher.hoon#L401) · [Steward mark](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/mar/steward/bots-1.hoon#L9)

| Workload | Develop | Preceding review | This change | Less time vs review |
|---|---:|---:|---:|---:|
| 128 maps with 4 keys each | 0.147 / 0.147 | 0.097 / 0.099 | 0.084 / 0.087 | 12.1–13.4% |
| 128 maps with 8 keys each | 0.273 / 0.271 | 0.152 / 0.159 | 0.124 / 0.133 | 16.4–18.4% |
| 128 maps with 32 keys each | 1.386 / 1.394 | 0.504 / 0.493 | 0.327 / 0.328 | 33.5–35.1% |
| 128 maps with 128 keys each | 7.870 / 7.773 | 2.076 / 2.179 | 1.124 / 1.179 | 45.9% |
| Convert a set of 256 ships to a JSON noun | 0.736 / 0.738 | 0.528 / 0.550 | 0.509 / 0.524 | 3.6–4.7% |

On the 32-bit loom, the 4,096-byte list spans 10 through 126. Its count array uses 468 bytes, down from 49,152 bytes for the three partition arrays. The sparse merge’s temporary array uses at most three noun words per item, the same array-size bound as the partition sort. Across the two Dojo boots, summed king and worker PSS at the end of the sort series is 181.85 / 181.85 MiB on develop, 172.02 / 172.38 MiB on the preceding review and 171.85 / 171.44 MiB on the candidate. Each value is the median of the last three samples at the same point in the workload.

| Whole workload | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Compile Hoon | 11.015 s | 2.910 s | 2.821 s |
| Compile Lull | 8.605 s | 1.922 s | 1.919 s |
| Compile Zuse | 3.491 s | 1.113 s | 1.125 s |
| Cold replay through event 143 | 310.05 s | 81.97 s | 81.66 s |
| Cold replay peak RSS | 1,144.80 MiB | 815.89 MiB | 815.67 MiB |

The compiler rows use seven interleaved trials per review binary and three upstream trials after setup. Each binary prepares its own checkpoint before the timed event. In each of the Hoon, Lull and Zuse compile windows, the only nonempty sorts are eight singleton calls with other comparators. Cold replay rotates cores over four matched pairs, with one upstream run. A counter build records three nonempty numeric sorts across the 143-event cold replay, each with a single element. During the event-16 desk rebuild, all 70 nonempty sorts use other comparators.

Both loom widths pass eight native suites. The four order gates agree with an independently constructed ascending or descending list in 40 cases spanning dense keys, sparse keys, duplicates, direct-atom boundaries and shared high words above 128 bits. Tests also cover singleton cells, an invalid element, an improper tail and a custom comparator that ties distinct values. Each width matches upstream on the canonical jam length and SHA-256 of 162 replay and compiler products totaling 34,718,861,096 bytes. Develop reopens the candidate’s checkpoint at event 241 and replays through event 249.

<a id="change-0bb2d1f40c"></a>

### Pass fields through nested literal doors

A call such as `(~(has in set) key)` can construct a set door, install the set, construct its membership gate and install the key. When the bytecode supplies both values from the calling subject, Vere passes them to the registered C worker. It checks the battery and parent path for each registration and call, and verifies that the intermediate arm comes from the locked battery. A differing registration or unavailable field resumes ordinary execution. The rule also handles a single gate with an existing door as context. The three worker descriptors add 72 bytes to the x86-64 binary’s descriptor table. The call uses stack locals. [0bb2d1f40c](https://github.com/yapishu/vere/commit/0bb2d1f40cc982a098b46ee28ba7ebe873ef67d6) · [Baker-Finch, Glynn and Peyton Jones, *Constructed Product Result Analysis for Haskell*](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/07/cpr.pdf)

The event-16 desk rebuild takes the two-gate path 6,821,811 times for set membership, 6,806,434 times for set insertion and 745,071 times for map lookup. Together they avoid 57,493,264 temporary noun cells. Each call executes the worker with the current collection and key.

Each timing cell gives the median of nine measured trials after warm-up in each of two independently booted Kelvin 135 fake ~zods. The three binaries rotate on one physical core. Inputs come from the running ship’s Lull source. Its 4,841 line hashes contain 3,509 distinct keys. Full-set and map inputs are prepared before timing. Building the set includes all insertions. The harness jams and hashes the complete result after the timed expression. [Preceding review f39ce4e537](https://github.com/yapishu/vere/commit/f39ce4e5376081e6ce5b1750670717772b890f4b) · [Develop baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

| Live workload | Develop, ms | Preceding review, ms | This change, ms | Less time vs preceding review |
|---|---:|---:|---:|---:|
| Check each key against its singleton set | 1.007 / 0.987 | 0.571 / 0.602 | 0.326 / 0.312 | 42.9–48.2% |
| Insert each key into its singleton set | 0.979 / 0.982 | 0.568 / 0.601 | 0.320 / 0.330 | 43.7–45.1% |
| Insert each key into an empty set | 0.962 / 0.946 | 0.573 / 0.562 | 0.306 / 0.308 | 45.2–46.6% |
| Look up all 4,841 source keys in the full set | 1.883 / 1.888 | 1.128 / 1.132 | 0.881 / 0.869 | 21.9–23.2% |
| Read the 4,841 values from the full map | 1.974 / 1.995 | 1.184 / 1.228 | 0.932 / 0.927 | 21.3–24.5% |
| Read 4,841 absent keys from the full map | 2.192 / 2.099 | 1.323 / 1.295 | 1.066 / 1.067 | 17.6–19.4% |
| Build the set by inserting every line hash | 4.102 / 3.899 | 2.553 / 2.577 | 2.193 / 2.227 | 13.6–14.1% |

A separate run isolates the two stages. For singleton membership the median is 0.534 ms on the preceding review, 0.450 ms with only the inner gate removed and 0.301 ms with both removed. For building the full set the corresponding times are 2.486, 2.326 and 2.169 ms across six measured trials.

The kernel’s `+dash:us` prettyprinter escapes cords with a single-quote delimiter and yarns with a double-quote delimiter and a brace escape. These workloads run the full gate with those arguments, including its character tests and construction of the escaped text. [Kelvin 135 prettyprinter](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10971-L10986) · [Cord and yarn call sites](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L11119-L11133)

| Live workload | Develop, ms | Preceding review, ms | This change, ms | Less time vs preceding review |
|---|---:|---:|---:|---:|
| Quote the first 4,096 source bytes as a cord | 1.631 / 1.640 | 0.883 / 0.924 | 0.711 / 0.745 | 19.4–19.5% |
| Quote the same bytes as a yarn | 1.712 / 1.751 | 1.236 / 0.931 | 0.763 / 0.731 | 21.5–38.3% |
| Quote each Lull source line as a cord | 63.408 / 64.835 | 35.857 / 36.816 | 28.067 / 28.172 | 21.7–23.5% |
| Quote each Lull source line as a yarn | 65.219 / 68.975 | 35.697 / 38.325 | 28.816 / 30.381 | 19.3–20.7% |

| Whole workload | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Compile Hoon, s | 11.679 | 2.921 | 2.899 |
| Compile Lull, s | 9.344 | 2.033 | 1.982 |
| Compile Zuse, s | 3.568 | 1.149 | 1.177 |
| Cold replay through event 143, s | 345.79 | 88.81 | 88.74 |
| Cold replay peak RSS, MiB | 1,144.79 | 815.88 | 815.75 |

Each binary prepares its own checkpoint before the timed compiler events. The compiler medians cover seven interleaved trials per review and three on develop. Four cold replay pairs rotate cores, with one separately timed develop run. The first pair overlaps native builds. Across the other three pairs the median is 87.86 s on the preceding review and 87.50 s on this change. For the desk rebuild alone, the median of four pairs is 67.56 s on the preceding review and 67.95 s on this change. At the end of the live set workload, combined king and worker PSS is 175.26 / 175.27 MiB on develop, 162.14 / 161.94 MiB on the preceding review and 161.40 / 161.39 MiB on this change.

An earlier compiler series overlaps build and verification work. Its preceding-review and candidate medians are 3.105 / 3.207 s for Hoon, 2.190 / 2.147 s for Lull and 1.283 / 1.347 s for Zuse.

Both loom widths pass eight native suites. The seven collection workloads and four additional checks agree by complete product hash across widths and with develop. The additional cases change map values for the same key, alternate present and absent entries, look up independently decoded 256-bit keys and compare incremental and bulk set construction. The four prettyprinter outputs match develop. Each loom width matches develop on canonical jam length and SHA-256 for 162 replay and compiler products totaling 34,718,861,096 bytes. Develop reopens the checkpoint at event 241 and replays through event 249.

<a id="change-3b5be6d26c"></a>

### Give costly transient memo entries extra clock passes

Implementation [3b5be6d26c](https://github.com/yapishu/vere/commit/3b5be6d26cf933987d88921837d0622319f3cb00) · preceding runtime [0bb2d1f40c](https://github.com/yapishu/vere/commit/0bb2d1f40cc982a098b46ee28ba7ebe873ef67d6) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

A child road samples one miss when its transient memo table is at least half full and has capacity for 4,096 or more entries. If at least 256 other lookups occur before that miss is saved, the road allocates 96 KiB for two tables and four bytes for a lookup counter. One table records when a key missed. The other grants its result an extra CLOCK pass at 256, 512, 1,024 and 2,048 probes. Both tables store only hashes and integers. Ordinary lookups still compare the complete key, and explicit memory trims follow the usual CLOCK order. Cao and Irani describe the underlying idea of using retrieval cost in replacement decisions. [Cost-Aware WWW Proxy Caching Algorithms](https://www.usenix.org/legacy/publications/library/proceedings/usits97/full_papers/cao/cao.pdf)

| Kelvin 135 workload | Develop | Preceding review | This change | Time vs preceding review |
|---|---:|---:|---:|---:|
| Compile Hoon, s | 12.860 | 3.435 | 3.322 | 3.3% less |
| Compile Lull, s | 10.087 | 2.264 | 2.075 | 8.3% less |
| Compile Zuse, s | 4.108 | 1.335 | 1.345 | 0.8% more |
| Rebuild desks at event 16, s | 275.38 | 68.15 | 67.94 | 0.3% less |
| Cold replay through event 143, s | 324.26 | 90.69 | 87.88 | 3.1% less |

Compiler entries are medians of six trials per binary. Each binary prepares its own checkpoint, and each compiler workload rotates the binaries on one core. The desk and cold replay timings cover two runs per review in opposite orders on the same core, plus one develop run each. Each develop control uses the same core as its review pair. Peak cold replay RSS is 1,144.79 MiB on develop, 815.90 MiB on the preceding review and 815.87 MiB on this change. Lull compiler RSS is 227.76 and 229.35 MiB on the two reviews. On two smaller held-out compilations the preceding review and this change take 284.9 and 274.9 ms for Arvo, and 13.7 and 13.4 ms for the CSV library.

The two cold replay pairs move in opposite directions. In run order the preceding review and this change take 92.75 and 95.11 s in the first pair, then 88.63 and 80.66 s in the second. The desk rebuild also moves in opposite directions across its two pairs.

An eight-trial crossover holds the starting checkpoint fixed within each comparison. From the checkpoint prepared by the preceding review, its Lull median is 2.290 s and this change takes 1.981 s (13.5% less). From the checkpoint prepared by this change the corresponding times are 2.235 and 1.834 s (18.0% less).

A separate instrumented Lull run varies the initial CLOCK position while recording the same timestamps and allocating the same directory in both modes. Switching on the extra passes saves 9.7–27.2% across eight positions. This comparison enables tracking at half occupancy. The shipping threshold also requires a completed expensive miss.

| 50,000-entry synthetic Nock memo workload | Preceding review, ms CPU | This change, ms CPU |
|---|---:|---:|
| Sequential subjects, six passes | 94.31 | 94.13 |
| Random subjects, eight passes | 129.52 | 127.11 |
| Two nested memo hints, random subjects | 62.78 | 63.95 |

Each synthetic timing is the median of 17 trials. The inputs run a memoized chain of 512 Nock increments. Miss counts agree with the preceding review on 18 fixed distributions and four changes of working set. Both loom widths pass eight native suites. The bootstrap core and replay and compiler products match develop by canonical jam length and SHA-256 across 162 products totaling 34,718,861,096 bytes per width. Develop reopens the candidate checkpoint at event 241 and replays through event 249.

<a id="change-401377c8f2"></a>

### Copy promoted atom payloads in bulk

Implementation [401377c8f2](https://github.com/yapishu/vere/commit/401377c8f25aec755ed96e87e4f88634e5829cec) · preceding runtime [3b5be6d26c](https://github.com/yapishu/vere/commit/3b5be6d26cf933987d88921837d0622319f3cb00) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

When an indirect atom outlives a child road, the parent allocates space for it and copies its words with `memcpy`. A separately timed replay of events 17–143 on a Kelvin 135 fake ~zod finds 141 promotions of at least 64 KiB. All occur in six `%receive` events and total 104,478,372 bytes. In nine alternating pairs on a single instrumented binary, allocation and copying together take 23.163 ms with the word loop and 16.603 ms with `memcpy` (28.3% less). Timing just the payload copy gives 23.053 and 16.495 ms.

| Worker CPU on the default loom | Preceding review, ms | This change, ms | Less time |
|---|---:|---:|---:|
| Largest receive event (72) | 70.13 / 70.90 | 64.15 / 65.25 | 8.5% / 8.0% |
| Six receive events (67–72) | 90.94 / 92.46 | 84.62 / 86.19 | 6.9% / 6.8% |
| All 127 events (17–143) | 200.51 / 205.28 | 194.48 / 196.81 | 3.0% / 4.1% |

Each column gives the median in two independent series with 11 measured pairs per series. The two builds alternate on one pinned core per series and start from copies of the same checkpoint. One warm-up pair is excluded. A thread CPU clock brackets the worker call that evaluates each event. The other 121 events take 109.99 / 110.51 ms on the preceding review and 110.14 / 110.63 ms on this change. Whole-process wall time is 1.46 / 1.49 s on the preceding review and 1.45 / 1.49 s on this change.

| Kelvin 135 workload | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Largest receive event, ms CPU | 145.69 | 77.25 | 72.41 |
| Six receive events, ms CPU | 189.62 | 103.33 | 96.36 |
| All 127 events, ms CPU | 423.47 | 221.70 | 213.28 |
| Replay process, s wall | 5.63 | 1.56 | 1.59 |
| Replay process peak RSS, MiB | 1052.10 | 730.73 | 730.39 |
| Compile Hoon, s | 11.843 | 3.027 | 2.975 |
| Compile Lull, s | 9.392 | 1.823 | 1.842 |
| Compile Zuse, s | 3.776 | 1.228 | 1.226 |

The three-binary replay rotates all six build orders on one core after warm-up. The CPU rows use identical timing probes. Wall time and peak RSS come from uninstrumented releases and include startup and checkpoint I/O. Each replay starts at event 17 after the runtime has loaded and saved a compatible checkpoint. The compiler controls use three trials on develop and six on each review, with compatible checkpoints prepared before timing. All measurements run on x86-64 Linux.

An allocation trace follows each large atom from the cue decoder through its promotions. In 105 of the 141 copies the source address, length and SHA-256 match an earlier destination in the same event. Those copies account for 77,486,492 bytes. In event 72 one 7,809,552-byte atom crosses three nested roads and then the home road.

Ten native suites pass on each loom width. On the 64-bit loom the allocator suite requests a 1 TiB virtual mapping. The test run uses Linux `MAP_NORESERVE` for that mapping so it can exercise the full address range on this host. On each loom width, 1,216 focused cases check complete atom bytes and shared references after one to four road exits, including sizes adjacent to powers of two through 8 MiB. Both loom widths reproduce develop’s canonical jam lengths and SHA-256 hashes for 162 replay and compiler products totaling 34,718,861,096 bytes per width. Develop reopens the checkpoint the candidate writes at event 241 and completes events 242–249.

<a id="change-fee2af07ea"></a>

### Decode wide atom payloads a word at a time

Implementation [fee2af07ea](https://github.com/yapishu/vere/commit/fee2af07eaa8bbb3c5bb091c658c2ee405bc54cc) · preceding runtime [401377c8f2](https://github.com/yapishu/vere/commit/401377c8f25aec755ed96e87e4f88634e5829cec) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

A jam atom can start at any bit offset. Two adjacent input words supply eight output bytes at once, and the reader carries the second word into the next iteration. Aligned reads use `memcpy`. When constructing a noun, cue clears the suffix missing from the input and the padding to the next loom word. The decode uses the ordinary road allocation and reference counts.

| Six captured receive payloads | Develop | Preceding review | This change |
|---|---:|---:|---:|
| First decode per input, ms CPU | 10.348 | 10.483 | 6.350 |
| Repeated decode, ms CPU | 6.152 | 6.203 | 3.159 |
| Process peak RSS, MiB | 74.77 | 64.58 | 64.46 |

The six inputs to `u3s_cue_atom` in events 67–72 total 27,607,630 bytes. They include three distinct streams, of which the largest is 21,780,543 bytes. Each process decodes each input six times. The table sums the time across inputs for each pass and uses the median of passes two through six for the repeated decode. Each binary runs 12 measured trials after warm-up, rotating all six build orders on one pinned x86-64 core. The timer covers cue alone. Re-encoding and checking the length and SHA-256 of each full result happens outside it. RSS includes that check. Excluding event 72, the first-pass total for the other five inputs falls from 1.181 to 0.582 ms (50.8%).

| Fake ~zod replay from event 16 | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Six receive events, ms worker CPU | 190.46 | 93.45 | 91.44 |
| Largest receive event, ms worker CPU | 145.21 | 69.70 | 67.47 |
| All 127 events through 143, ms worker CPU | 425.96 | 204.44 | 204.77 |
| Replay process wall time, s | 6.08 | 1.67 | 1.69 |
| Replay process peak RSS, MiB | 1,054.52 | 730.92 | 730.36 |

Each replay starts from a compatible checkpoint. Six trials rotate through all six binary orders on one core. The medians exclude one warm-up per binary. Worker thread CPU time brackets Nock event evaluation. Wall time and RSS cover the entire replay process with the same timing probes. In a separate 12-pair series on one core, the six complete receive events take 110.93 ms on the preceding review and 108.07 ms on this change.

| Decode across all 143 ship event records | Develop, ms | Preceding review, ms | This change, ms |
|---|---:|---:|---:|
| Nock `+cue` gate | 3,924.6 | 472.5 | 443.1 |
| Pier decoder | 2,995.5 | 340.8 | 304.4 |
| Read axes 2 and 14 | 3,354.0 | 147.4 | 155.2 |

The three workload series run concurrently on separate logical CPUs. Each timing sums elapsed time inside the decoder or projection calls, including index construction for the two-axis read. Each process reads the 143 records in order and checks each result outside the timer. Develop projects the axes from a full decode. The review builds use the index. All 143 results agree with develop for each operation on both candidate loom widths.

A second comparison runs one process at a time on a single core after the replay audits. Across eight alternating pairs, Nock cue falls from 340.4 to 316.8 ms (6.9%), and the pier decoder falls from 265.5 to 238.6 ms (10.1%). The two-axis read takes 85.4 and 85.7 ms.

A control cycling through 64 distinct two-atom messages decodes and releases 20,000 nouns in 0.46 ms on the preceding review and 0.46 ms on this change. For 20,000 16-byte atoms the times are 0.75 and 0.76 ms. For 3,000 4 KiB atoms they are 1.71 and 0.32 ms. Each number is the median of 15 alternating trials.

Decoding and discarding 48 one-MiB atoms in a single outer transaction peaks at 6.00 MiB on the preceding review and 6.06 MiB on this change. Discarding twelve 24 MiB atoms and then touching an unrelated 32 MiB buffer peaks at 105.94 and 106.00 MiB.

The bit reader matches the preceding implementation on 345,557 cases per target, including input ending at a protected page, all eight bit offsets, truncated payloads and overlapping unaligned buffers. The comparisons cover native x86-64 with AddressSanitizer and UndefinedBehaviorSanitizer, native 32-bit x86, and emulated AArch64 and big-endian s390x. Ten native suites pass on each loom width. Both widths match develop’s canonical jam lengths and SHA-256 hashes for 162 replay and compiler products totaling 34,718,861,096 bytes per width. Develop opens the checkpoint the candidate saves at event 241 and completes events 242–249.

<a id="change-8c7f4c5f28"></a>

### Retain whole atom fields and assemble octets directly

Implementation [8c7f4c5f28](https://github.com/yapishu/vere/commit/8c7f4c5f28eb4665727fc30eeb330741dfaf0fce) · preceding runtime [fee2af07ea](https://github.com/yapishu/vere/commit/fee2af07eaa8bbb3c5bb091c658c2ee405bc54cc) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

When a message arrives in one piece, constructing its body can return the atom the ship already holds. The `+can` jet validates the field list, then checks whether a singleton ends in its atom’s last word and includes every set bit. For a list of byte fields it writes each field directly into the final buffer, copying the declared low bytes and supplying zero padding as needed. Iris and Eyre both use `(can 3 a)` to assemble HTTP chunks. [Iris](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/vane/iris.hoon#L98-L104) · [Eyre](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/vane/eyre.hoon#L148-L154)

In events 67–72 of the Kelvin 135 fake ~zod replay, an allocation trace follows six complete input atoms through `+can` into cue. The preceding runtime copies 27,607,630 bytes across those six calls, including 21,780,543 bytes in event 72. Retaining the source atom removes those six copies.

| Workload | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Six receive events, ms worker CPU | 177.94 | 80.28 | 74.17 |
| Largest receive event, ms worker CPU | 135.58 | 60.50 | 53.54 |
| All 127 events, ms worker CPU | 413.39 | 189.29 | 195.89 |
| Replay process wall time, s | 4.97 | 1.40 | 1.44 |
| Replay process peak RSS, MiB | 1,054.43 | 730.41 | 709.79 |
| Compile Hoon, s | 11.757 | 3.258 | 3.031 |
| Compile Lull, s | 9.437 | 1.904 | 1.891 |
| Compile Zuse, s | 3.809 | 1.303 | 1.286 |

The replay series starts from compatible checkpoints at event 16. Six measured trials rotate through all six build orders on one x86-64 core after warm-up. Each binary times the same worker thread around event evaluation. Wall time and peak RSS cover the full replay process. Compiler measurements rotate the binaries through six orders on one core with compatible starting checkpoints.

In a separate 12-pair replay, the six events take 82.46 ms on the preceding review and 73.25 ms on this change. Peak RSS falls from 730.34 to 709.85 MiB. Starting immediately before the largest event gives 81.90 and 70.60 ms, with peak RSS of 279.41 and 258.83 MiB over ten pairs. In four paired cold replays through event 143, the full process takes 81.57 and 82.34 seconds and peaks at 815.81 and 815.71 MiB. Each pair runs concurrently on separate cores, with the core assignment swapped between trials.

Reassembling the 21,780,543-byte payload from 16 KiB fields in the native jet takes 6.20 ms on develop, 6.41 ms on the preceding review and 4.35 ms on this change. With 256 KiB fields the times are 6.16, 6.39 and 4.36 ms. The median covers 12 trials per build and excludes list construction. Each layout reproduces the input bytes.

In two separately resumed Dojos, joining the 4,841 lines of Lull source takes 165 and 188 µs on the preceding review, and 122 and 135 µs on this change. Passing each line separately as a whole field takes 594 and 600 µs on the preceding review, and 498 and 460 µs on this change. Joining the full 164,363-byte source from 41 chunks takes 30 and 36 µs on the preceding review, and 34 and 37 µs on this change. Each median excludes a warm-up and covers nine trials. The timer brackets the Hoon expression. The SHA-256 hashes of its complete jammed results agree across all three binaries.

Ten native suites pass on each loom width. An independent bit writer agrees on 22,632 assemblies per build, and all four builds produce the same jammed errors for nine invalid inputs. Both candidate loom widths reproduce develop’s canonical lengths and SHA-256 hashes for 162 replay and compiler products totaling 34,718,861,096 bytes per width. Develop opens the checkpoint the candidate writes at event 241 and completes events 242–249.

<a id="change-4356a1207d"></a>

### Hash independent wide leaves during a mug walk

Implementation [4356a1207d](https://github.com/yapishu/vere/commit/4356a1207d1fbaa35dc4ff284a28b82b821955fc) · preceding runtime [8c7f4c5f28](https://github.com/yapishu/vere/commit/8c7f4c5f28eb4665727fc30eeb330741dfaf0fce) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

The largest of six Kelvin 135 fake ~zod receive events asks for the mug of one noun containing 31 leaves of at least 64 KiB, including JavaScript and PNG images. Those leaves total 21,367,682 significant bytes. Each leaf gets one hash, and copies to older roads carry that hash. The byte streams are independent until the parent cell needs its child mugs.

When a mug walk encounters a second uncached wide atom, it looks ahead into the tails it still has to hash. It gathers up to 48 distinct atoms in bounded stack storage and gives the longest inputs to the four lanes first. Each lane applies the usual MurmurHash3 steps in byte order. As a lane finishes, another input can use it. The ordinary bottom-up walk combines the resulting mugs. [Multi-buffer processing](https://www.intel.com/content/www/us/en/docs/crypto-primitives-library/developer-guide-reference/2026-0/multi-buffer-cryptography-functions.html)

| Workload | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Mug the captured 21.8 MB noun, ms CPU | 6.251 | 6.223 | 3.123 |
| Decode and mug eight 32 KiB source chunks, µs | 127.0 | 118.0 | 73.5 |
| Decode and mug four desk source files, µs | 681.5 | 574.5 | 481.0 |
| Decode and mug one source file, µs | 227.5 | 194.5 | 197.5 |
| Complete largest receive event, ms worker CPU | 133.65 | 52.08 | 49.56 |
| Six receive events, ms worker CPU | 174.73 | 71.43 | 68.91 |
| All 127 events, ms worker CPU | 404.26 | 182.50 | 180.09 |
| Replay process wall time, s | 4.92 | 1.41 | 1.38 |
| Replay process peak RSS, MiB | 1,054.18 | 709.67 | 709.90 |
| Compile Hoon, s | 12.764 | 3.346 | 3.219 |
| Compile Lull, s | 10.085 | 2.031 | 2.020 |
| Compile Zuse, s | 3.974 | 1.300 | 1.316 |

The native, Dojo and replay measurements in the table run one timed operation at a time after the compiler and audit jobs finish. The native driver decodes a fresh noun before each timed mug, checks its result against the value recorded inside the ship and checks the cached result again. Twelve measured trials rotate through all six build orders. The Dojo uses 12 measured trials. Its timer covers cue and mug, with the SHA-256 of the jammed result checked outside the timer. The three replay binaries use identical worker CPU timing probes, start from compatible event-16 checkpoints and rotate through six orders. Process wall time and RSS include startup and checkpoint I/O. All timing measurements use x86-64 Linux.

The other two distinct captured nouns each contain one wide leaf. Their native mug timings move from 0.227 to 0.228 ms and from 0.458 to 0.443 ms on the preceding review and this change. A shared tree with 24 levels leading to the same 16 KiB atom takes 5.18 and 5.25 µs. A list of 64 distinct roughly 16 KiB atoms takes 313.2 and 139.3 µs.

Computing the first mug of each of 143 decoded outer event records totals 128.7 ms on develop, 109.4 on the preceding review and 79.5 on this change over six rotating trials (27.3% less CPU time than the preceding review). After excluding the largest record (event 17, 199 MB), the times are 16.0, 14.6 and 13.6 ms (6.6% less than the preceding review). All 143 mugs agree on both candidate loom widths. A separate 12-pair replay of event 17 through event 143 measures 59.91 and 57.99 ms for the largest receive event. Four paired cold replays through event 143 take 104.47 and 102.70 s, with process peaks of 815.7 and 815.7 MiB. Each pair runs on separate cores with the assignment swapped between trials. Median summed king and worker PSS during the isolated Dojo trials is 179.4 MiB on develop, 167.9 on the preceding review and 167.7 on this change. Compiler medians use six rotating trials after warm-up.

The multi-buffer routine agrees with the scalar byte hash on 20,680 inputs per target, including unaligned buffers and 364 inputs constructed to require a new seed. These checks run on x86-64 with address and undefined-behavior sanitizers, native 32-bit x86, and emulated AArch64 and big-endian s390x against their respective scalar implementations. Develop, the preceding review and both candidate loom widths agree on 640 generated trees with 20,845 leaf inputs, including shared DAGs and returns from child roads. Ten native suites pass on each loom width. Both widths reproduce develop’s canonical lengths and SHA-256 hashes for 162 replay and compiler products totaling 34,718,861,096 bytes per width. Develop reopens the checkpoint written by the candidate at event 241 and completes events 242–249.

<a id="change-212cc4421a"></a>

### Pass a checked pair field to its native gate worker

Implementation [212cc4421a](https://github.com/yapishu/vere/commit/212cc4421a39e9a7177b6dcf607b84e98a90c4a6) · preceding runtime [4356a1207d](https://github.com/yapishu/vere/commit/4356a1207d1fbaa35dc4ff284a28b82b821955fc) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

When a gate takes the head and tail of the same noun field, the pair it needs already exists. Vere checks the field, verifies the gate battery and its registered parent, and passes the two children to the native worker. The same rule applies to registered arithmetic, list and parser gates. The axis-composition jet `+peg` also accepts direct arguments at prepared call sites. If a guard fails, execution resumes at the ordinary gate call, including the boxed `+peg` case that accepts a cell prefix with suffix 1. The runtime uses existing call-site metadata. The two relevant compiler techniques are passing unboxed arguments to a worker and avoiding construction of a known product. [The worker/wrapper transformation](https://doi.org/10.1017/S0956796809007175) · [Constructed Product Result Analysis for Haskell](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/07/cpr.pdf)

During the Kelvin 135 fake ~zod desk rebuild, 707,556 calls use the pair-field path, including 4,889 calls to `+peg`. Separate prepared gate calls pass arguments directly to `+peg` 6,969,650 times. The prepared call handles 274,031 axis compositions during self-hosted Hoon compilation, 185,394 during Lull and 337,646 during Zuse. Counts come from a separate instrumented binary.

Each Dojo batch uses 128 axis pairs sampled from each of the desk rebuild, the Lull compile and the self-hosted Hoon compile. It traverses those 384 pairs 32 times. The third Dojo session gives the following medians over ten trials per build after warm-up, rotating build order on one physical core. The last column gives the range of elapsed-time reductions from the preceding review across all three sessions. The first session overlaps release builds on the host.

| Live workload, 12,288 pairs | Develop, µs | Preceding review, µs | This change, µs | Less time vs preceding review |
|---|---:|---:|---:|---:|
| Compose axes with `+peg` | 1313.5 | 963.0 | 676.0 | 29.8–33.3% |
| Return composed axis and prefix | 1406.0 | 1040.5 | 742.0 | 28.7–30.0% |
| Add the fields with `+add` | 1264.0 | 870.0 | 624.5 | 27.9–29.0% |
| XOR the fields with `+mix` | 1421.5 | 908.5 | 676.0 | 25.6–43.8% |

| Whole workload | Develop | Preceding review | This change |
|---|---:|---:|---:|
| Compile Hoon, s | 12.505 | 3.177 | 3.130 |
| Compile Lull, s | 9.870 | 1.861 | 1.911 |
| Compile Zuse, s | 3.892 | 1.260 | 1.257 |
| Desk rebuild, process wall s | 298.20 | 56.14 | 56.24 |
| Desk rebuild, peak RSS MiB | 350.15 | 348.26 | 348.14 |

Compiler commands use six trials covering the six build orders on one core. Each binary prepares its own checkpoint before timing. In eight additional paired trials, the preceding review and this change compile Hoon in 2.919 and 2.901 s, Lull in 1.731 and 1.752 s, Zuse in 1.184 and 1.213 s. The event-16 desk rebuild uses six concurrent review pairs with alternating core assignments and one develop run for scale.

During the third live session, parsing Lull source takes 161.53 ms on the preceding review and 161.54 ms on this change. Resolving subject fields takes 20.0 µs on both. The median combined king and worker PSS across the three live sessions ranges from 195.2 to 197.1 MiB on develop, 177.9 to 179.2 MiB on the preceding review, 177.7 to 178.7 MiB on this change.

All eight live workload products match develop on both loom widths. Independent integer and canonical jam implementations also match the full output-list SHA-256 for the two axis-composition batches, the first-branch control, addition and XOR. Ten native suites pass per width, including the Nock compiler comparison with 8,122 products and 9,092 expected exits. Both widths reproduce develop’s canonical lengths and SHA-256 hashes for 162 replay and compiler products totaling 34,718,861,096 bytes per width. Develop opens the candidate checkpoint at event 241 and completes events 242–249.

<a id="change-1ee5e52f79"></a>

### Reuse arm lookups on ancestor chapter trees

Implementation [1ee5e52f79](https://github.com/yapishu/vere/commit/1ee5e52f791add12f72701cfd8bdd74cbb5c6a25) · preceding runtime [212cc4421a](https://github.com/yapishu/vere/commit/212cc4421a39e9a7177b6dcf607b84e98a90c4a6) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

The compiler uses `+loot` to find an arm by name in a core's chapter tree. Each child road has 32 slots for lookups on immutable names and chapter trees borrowed from ancestor roads. A hit requires the exact name, tree and chapter layout. An entry holds either an absent result or a direct axis and the original arm. The child discards the table when it exits. The entries occupy 640 bytes on the 32-bit loom and 1,280 bytes on the 64-bit loom. Guarding a lookup by identity follows the principle of polymorphic inline caching. [Hölzle, Chambers and Ungar](https://bibliography.selflanguage.org/pics.html)

Across both chapter-layout entry points during the desk rebuild, 455,861 successful lookups and 1,222,863 absent lookups hit the table. A diagnostic build repeats each hit through the ordinary walk and compares the entire result. The table below measures the Kelvin 135 `+loot` entry point during the actual events. Each binary samples the same pseudorandom one in 64 calls on average. Values are medians of mean timestamp-counter ticks per sampled call over eight alternating runs per compiler and two per desk build, with the two binaries running separately on the same core.

| Kelvin 135 workload | Calls per event | Preceding review, ticks | This change, ticks | Less time per lookup |
|---|---:|---:|---:|---:|
| Self-hosted Hoon | 594,661 | 677.4 | 530.1 | 21.7% |
| Lull | 433,262 | 665.3 | 581.2 | 12.6% |
| Zuse | 394,478 | 559.2 | 493.4 | 11.8% |
| Desk rebuild, event 16 | 7,883,870 | 810.8 | 562.4 | 30.6% |

The live Dojo uses the 13 arms from one chapter of the running compiler's type core. Each batch returns its full result for hashing outside the timer. The third session gives the medians below. Each of the three sessions rotates build order on a pinned core and runs ten timed rounds after warm-up. The first session uses an efficiency core and the other two use performance cores.

| Live workload | Develop, µs | Preceding review, µs | This change, µs | Time change vs preceding review |
|---|---:|---:|---:|---:|
| 1,664 successful arm lookups | 834 | 484.5 | 375.5 | −22.5% |
| 1,664 one-limb wing searches | 2,303.5 | 618 | 500.5 | −19.0% |
| 4,096 absent-name lookups, 512 distinct names | 2,010 | 1,265.5 | 1,275.5 | +0.8% |
| One pass over 13 arms | 10 | 7.5 | 7 | −6.7% |
| Parse the Lull source | 317,659 | 148,585.5 | 149,350.5 | +0.5% |

The following release-binary measurements use separately prepared snapshots for each revision, with the version roll outside the timer. Compiler rows give the median time reported by Dojo across six build-order permutations. The last column repeats those compiler measurements in eight alternating pairs. The desk row gives median process wall time across six paired trials on rotating cores, with a single develop run for scale. These measurements share a host with other jobs. Across the paired desk trials the new build finishes sooner in five of six. The eight-pair compiler repeat ranges from 2.2% less elapsed time on Zuse to 0.7% more on self-hosted Hoon.

| Whole workload | Develop, s | Preceding review, s | This change, s | Time change vs preceding review | Eight-pair repeat |
|---|---:|---:|---:|---:|---:|
| Self-hosted Hoon | 12.900 | 3.261 | 3.448 | +5.7% | +0.7% |
| Lull | 10.036 | 1.990 | 2.042 | +2.6% | −0.8% |
| Zuse | 3.965 | 1.389 | 1.271 | −8.5% | −2.2% |
| Desk rebuild, event 16 | 343.010 | 67.410 | 65.515 | −2.8% | — |

Peak desk replay RSS is 350.2 MiB for the single develop run, with medians of 348.3 MiB for the preceding review and 348.1 MiB for this change. Median combined king and worker PSS in the third live session is 193.0 MiB on develop, 177.2 MiB on the preceding review and 176.6 MiB on this change.

Both loom widths pass ten native suites and 18,540 additional full-result comparisons per width against the preceding chapter walk. The generated cases exercise both layouts, wide names and axes, colliding entries, and nested child roads. All five live workload products agree with develop on both widths. Both widths reproduce develop's canonical lengths and SHA-256 hashes for 162 replay and compiler products totaling 34,718,861,096 bytes per width. Develop opens the candidate checkpoint at event 241 and completes events 242–249.

<a id="change-3e86f94e6c"></a>

### Share home arm lookups across nested evaluations

Implementation [3e86f94e6c](https://github.com/yapishu/vere/commit/3e86f94e6c763d1fa3fcf5ddd4238f54fcadf5dc) · preceding runtime [1ee5e52f79](https://github.com/yapishu/vere/commit/1ee5e52f791add12f72701cfd8bdd74cbb5c6a25) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

A compiler arm lookup depends on the name, chapter tree and chapter layout. When the name and tree both live on the suspended home road, sibling evaluations can borrow the same answer until their outermost road exits. Vere stores those entries in the alignment gap between the home stack and the child's page-aligned heap. The available space determines the table size. Smaller gaps and shorter-lived inputs use the existing child-local table. Both loom widths keep the same child frame size and heap boundary. At full capacity the table uses 10 KiB of padding.

The four trees with the most arm-map node visits in Lull event 293 have 226, 144, 80 and 56 distinct names. The batch timings below use each event's first 4,096 queries per selected tree, preserving their order and sharing equal query names. Each native batch enters a fresh child road, looks up and releases every result, and exits the road. Times are median thread CPU milliseconds over nine rotating trials, each with four batches. Every captured result mug and every full output-list hash agrees with develop. The last column measures `+loot` inside the original ship event, sampling the same one in 64 calls on average in separate binaries over eight alternating compiler runs and two desk runs.

| Source event | Captured calls | Develop, ms | Preceding review, ms | This change, ms | Less batch time | Less time per call in the event |
|---|---:|---:|---:|---:|---:|---:|
| Self-hosted Hoon | 12,294 | 6.155 | 0.971 | 0.327 | 66.3% | 27.8% |
| Lull | 16,384 | 7.411 | 1.560 | 0.372 | 76.2% | 33.3% |
| Zuse | 16,384 | 7.604 | 2.146 | 0.564 | 73.7% | 21.7% |
| Desk rebuild | 16,384 | 7.092 | 1.782 | 0.580 | 67.5% | 33.3% |

A diagnostic rebuild checks each cache hit with the ordinary chapter walk. Across 7,904,207 desk lookups, the shared table supplies 654,872 successful and 2,129,838 absent results. Including the child-local table, 2,934,164 lookups hit, compared with 1,678,724 on the preceding review. A separately tested Bloom filter reduces varied misses, but requires scanning the chapter tree to build its signature. On the captured Lull sequence the filter takes 1.21 ms, versus 0.37 ms for sharing exact answers. Region lifetimes motivate the sharing rule. [Tofte and Talpin](https://doi.org/10.1145/174675.177855) · [Bloom](https://doi.org/10.1145/362686.362692)

The live Dojo traverses the 13 names in a chapter of the compiler type core 128 times. The absent-name workload traverses 512 distinct names eight times. Its wing search uses `+fond` in `%read` mode. Three independently resumed fake ~zod Dojos rotate builds on a pinned core for ten rounds after warm-up. The first uses an efficiency core and the other two use performance cores. The times below are medians for the third session. The final column gives the range across the three sessions.

| Live workload | Develop, µs | Preceding review, µs | This change, µs | Less time vs preceding review |
|---|---:|---:|---:|---:|
| 1,664 successful arm lookups | 839 | 395 | 255.5 | 33.4–35.3% |
| 4,096 absent-name lookups, 512 names | 2,053 | 1,308 | 1,041 | 20.4–52.8% |
| 1,664 one-limb wing searches | 2,318 | 534 | 383.5 | 24.7–28.2% |

The single pass over 13 names takes 9 µs versus 8 µs on the preceding review. It takes 10.7–15.8% longer across the three sessions. Parsing the full Lull source takes 0.7–13.0% less time across those sessions.

Compiler timings use six permutations of build order on independently prepared snapshots, followed by eight alternating pairs on the same core. Desk rebuild wall time uses six paired runs with alternating core assignments and one upstream reference. Cold replay starts from genesis. Four pairs rotate the two review binaries between performance cores after other timing runs on those cores finish. Their medians are 74.08 s on the preceding review and 73.27 s on this change. The develop reference runs once on a performance core on the same shared host.

| Whole workload | Develop, s | Preceding review, s | This change, s | Time change vs preceding review | Separate repeat vs preceding review |
|---|---:|---:|---:|---:|---:|
| Self-hosted Hoon | 13.811 | 3.341 | 3.488 | +4.4% | −3.3% |
| Lull | 10.933 | 2.185 | 2.165 | −0.9% | +1.1% |
| Zuse | 4.254 | 1.516 | 1.466 | −3.3% | −1.3% |
| Desk rebuild | 417.350 | 73.385 | 74.565 | +1.6% | — |
| Cold replay through event 143 | 543.71 | 74.08 | 73.27 | −1.1% | — |

An initial cold series overlaps release builds. Its two-run wall-time medians favor different binaries on different core classes. On performance cores, the preceding review takes 160.22 s and this change takes 100.19 s. On efficiency cores the medians are 127.08 s and 164.03 s, with one develop reference at 684.63 s. The first pair takes 196–225 s under load.

Median peak desk replay RSS is 350.2 MiB on develop, 348.1 MiB on the preceding review, 348.1 MiB on this change. Median combined king and worker PSS in the third live session is 190.6 MiB on develop, 175.3 MiB on the preceding review, 174.8 MiB on this change. Both loom widths pass ten native suites, 18,540 direct comparisons with the ordinary search, and stack canary checks at every reachable table capacity. The five live products match across both widths and develop. The two widths also match develop on the canonical lengths and SHA-256 hashes of 162 replay and compiler products totaling 34,718,861,096 bytes per width. Develop reopens the candidate's event-241 checkpoint and completes events 242–249.

<a id="change-23f8e099c2"></a>
### Compare the repeated leg in a type expansion key once

Implementation [23f8e099c2](https://github.com/yapishu/vere/commit/23f8e099c2ce584c376c5648025683b6d46728ad) · preceding runtime [3e86f94e6c](https://github.com/yapishu/vere/commit/3e86f94e6c763d1fa3fcf5ddd4238f54fcadf5dc) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

The compiler asks `+rest` for a type expansion using a key of the form `[fun sut leg battery]`. When `+repo` opens a hold, `sut` already contains the leg. Vere probes the current road’s transient table with the four fields. If the battery is identical and both keys repeat their own leg under the same head, one comparison of the two legs settles both fields. A hash tie with another shape uses ordinary noun equality. A miss that needs saving produces the complete key. The algorithm adds no table or persistent state. The general technique of probing a table from a different key representation is described in [P0919R3](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2018/p0919r3.html).

In each compiler event, a diagnostic worker randomly selects ordinary lookup or the field probe per call and times about one call in 32. Each row gives mean timestamp-counter ticks per sampled lookup across hits and misses, on two different assignment seeds. The repeated-leg column counts visits to that comparison among the approximately half of lookups assigned to the field probe. The timer covers key construction, lookup and disposal or handoff of the key to the caller.

| Kelvin 135 event | Ordinary → field probe, run 1 | Ordinary → field probe, run 2 | Repeated-leg comparisons, run 1 / run 2 |
|---|---:|---:|---:|
| Desk rebuild | 1,299 → 1,071 | 1,246 → 1,007 | 1,083,006 / 1,091,443 |
| Hoon | 1,229 → 1,121 | 1,203 → 974 | 153,957 / 161,607 |
| Lull | 1,383 → 1,107 | 1,345 → 1,396 | 50,826 / 50,428 |
| Zuse | 1,113 → 872 | 1,164 → 952 | 49,297 / 48,045 |

**Live fake ~zod.** Medians of twelve measured rounds per core class after a warm-up. Three release binaries take turns on the same core in each session. Each gate returns its complete product for a canonical jam and SHA-256 check outside the timer. Field types carry distinct atom values. The separate-input case constructs four lists independently before timing. Times are milliseconds. Positive percentages indicate less time than the preceding review.

| Workload | Develop, P-core | Previous review, P-core | This change, P-core | Less time, P-core | Less time, E-core |
|---|---:|---:|---:|---:|---:|
| 2,048 literal legs | 2.062 | 0.771 | 0.747 | +3.1% | +4.8% |
| 2,048 cast legs | 3.700 | 0.767 | 0.745 | +2.9% | +4.2% |
| 2,048 field legs | 4.329 | 0.838 | 0.810 | +3.3% | -2.2% |
| Four passes over the 2,048 field legs | 5.168 | 1.409 | 1.146 | +18.6% | +15.7% |
| Open 2,048 holds through `+repo` | 4.740 | 1.218 | 1.176 | +3.4% | -2.8% |
| Open four lists sharing their input legs | 7.074 | 2.799 | 2.566 | +8.3% | +4.0% |
| Open four independently constructed equal lists | 8.889 | 4.025 | 3.728 | +7.4% | +4.3% |
| Structural subtype control | 6.135 | 2.107 | 2.130 | -1.1% | -1.7% |
| Universal subtype control | 1.704 | 1.065 | 1.095 | -2.8% | -2.6% |

**Whole compiler events.** Six release runs per build on one performance core, with rotating build order. The review builds share a prepared checkpoint. Develop starts at the same event with its own prepared checkpoint. Timing excludes pier rolls and bytecode invalidation. Times are the ship’s evaluation timer in seconds.

| Compiler | Develop | Previous review | This change |
|---|---:|---:|---:|
| Hoon | 12.079 | 2.948 | 3.034 |
| Lull | 9.138 | 1.760 | 1.765 |
| Zuse | 3.770 | 1.237 | 1.236 |

A second Hoon comparison alternates the two review builds for nine pairs on another performance core. Its medians are 2.834 s on the preceding review and 2.748 s with this change.

A separate three-pair desk replay series measures 71.14 s on the preceding review and 69.08 s on this implementation. The series overlaps other build and validation work on the host. Median peak replay RSS is 348.0 and 348.2 MiB. Median combined king and worker PSS in the P-core Dojo is 133.9 MiB on develop, 125.2 MiB on the preceding review and 125.5 MiB with this change.

Both loom widths pass ten native suites. A focused regression uses separately allocated equal legs and three different complete keys with the same mug. All 18,803 sampled queries across the desk, Hoon, Lull and Zuse events agree with ordinary lookup. Across the two loom widths, all nine live expression products match develop. The canonical lengths and SHA-256 hashes match develop for the cold bootstrap and replay through event 143 on both widths, for checkpoint events 233–249 on the 32-bit loom (33.28 GB across cold and checkpoint replay), and for the two audited event products from each of the three compiler fixtures on both widths. Develop reopens the candidate’s event-241 checkpoint and replays events 242–249.

<a id="change-f9b3bd1a3d"></a>

### Share the path of a gate argument type edit

Implementation [f9b3bd1a3d](https://github.com/yapishu/vere/commit/f9b3bd1a3ddc435e3f49d87fe79f64ffaafd3717) · preceding runtime [23f8e099c2](https://github.com/yapishu/vere/commit/23f8e099c2ce584c376c5648025683b6d46728ad) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

For a gate argument addressed by a numeric axis and an anonymous limb, the compiler knows the field it wants to replace. Vere checks the writable path and records the enclosing type constructors and their other fields on a bounded stack. It rebuilds the path once for a changed field. An unchanged field can return the original arm list. The walk preserves the face at the tip, the rules for hints and voids, and the expansion of an unconstrained noun into a cell. [Hoon’s type edit](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10868-L10932) · [Huet, The Zipper](https://doi.org/10.1017/S0956796897002864)

**Actual compiler calls.** An instrumented desk rebuild compares the complete result or punt with the preceding runtime on every call. The counts include every cell created by noun constructors inside those calls on the default loom, including cells used for wing lookup.

| Desk event 16 | Calls | Previous cells | Current cells | Fewer cells |
|---|---:|---:|---:|---:|
| Keeps the input arm list | 411,117 | 2,982,081 | 411,117 | +86.2% |
| Other successful edits | 594,870 | 6,546,580 | 6,546,580 | +0.0% |
| Punts to Hoon | 55,925 | 694,739 | 694,745 | 6 more cells |
| **Total** | **1,061,912** | **10,223,400** | **7,652,442** | **+25.1%** |

A separate worker takes every 127th actual call, checks its product, and times 48 evaluations and releases per implementation in interleaved batches. Thread CPU time excludes descheduling. Each of the two measurements starts a fresh worker. Timings apply to repeated native calls on those inputs.

| Desk sample | Inputs per run | Previous ns/call, two runs | Current ns/call, two runs | Less time |
|---|---:|---:|---:|---:|
| Keeps the arm list | 3,168 / 3,168 | 135.3 / 134.8 | 65.6 / 64.6 | 51.5–52.1% |
| Other successful edits | 4,709 / 4,709 | 190.3 / 191.1 | 158.3 / 159.5 | 16.5–16.8% |

**Live fake ~zod.** Each session rotates the release binaries on one core. After one warm-up, each default-loom session measures ten rounds and the wide-loom session measures nine. The timed expressions produce the complete lists, with canonical jam and SHA-256 checked outside the timer. Gate sample edits use the expanded type of `add` at axes 6, 12 and 13. Times are milliseconds. Positive percentages mean less time.

| Workload | Develop | Previous | Current | Less time | Second session | 64-bit loom |
|---|---:|---:|---:|---:|---:|---:|
| 8,193 gate sample and argument edits | 90.377 | 4.476 | 3.765 | +15.9% | +6.7% | +32.5% |
| 8,192 unchanged named fields | 64.446 | 3.283 | 2.620 | +20.2% | +14.2% | +7.7% |
| 8,192 unchanged fields six cells deep | 135.631 | 4.733 | 2.837 | +40.1% | +37.4% | +16.3% |
| 8,192 distinct replacements six cells deep | 131.225 | 5.678 | 4.282 | +24.6% | +29.1% | +43.6% |
| 8,192 half-changed named fields | 67.947 | 3.622 | 3.255 | +10.1% | +8.0% | +18.3% |
| 768 pairs of gain and lose refinements | 12.961 | 3.844 | 3.605 | +6.2% | -2.7% | +3.5% |

Median combined king and worker PSS is 216.7 MiB on develop, 208.8 MiB on the previous review and 208.9 MiB on this change. On the wide loom the previous and current builds use 329.2 and 329.2 MiB.

**Whole events.** The first compiler series uses the six possible orders for three binaries on prepared checkpoints. A second series alternates the two review builds in eight pairs on one core. Compiler values are event timer seconds. The desk row uses full wall time for event 16, with five pairs swapping cores and one develop run. Each timed replay excludes the first-run pier roll.

| Workload | Develop | Previous | Current | Second series, previous → current |
|---|---:|---:|---:|---:|
| Compile Hoon | 12.704 | 3.678 | 3.249 | 3.171 → 3.180 |
| Compile Lull | 9.859 | 2.124 | 2.013 | 1.992 → 1.993 |
| Compile Zuse | 4.734 | 1.989 | 1.808 | 1.324 → 1.362 |
| Rebuild desks | 270.34 | 67.13 | 68.11 | — |

Median peak desk replay RSS is 350.2 MiB, 348.5 MiB and 348.2 MiB on develop, the previous review and this change respectively. Cold replay through event 143 runs twice per review build on one core in opposite orders. The previous revision takes 95.90 / 85.57 s and this change takes 90.64 / 93.09 s.

In the eight-pair series Hoon and Lull stay within 1% of the previous review. Zuse takes 2.8% longer. The median desk rebuild takes 1.5% longer. Neither build consistently wins the cold replay.

**Correctness.** Both loom widths pass ten native suites. Each also matches the preceding native implementation on 11,000 generated combinations, including void siblings, nested faces, hints of noun, and large axes. The Hoon oracle checks all 816 directly handled cases in a separate 6,048-case matrix. Both loom widths match develop on canonical jam lengths and SHA-256 for the bootstrap core, all 155 cold and checkpoint event products (33.28 GB), and six compiler-window products. Develop resumes the checkpoint written by this runtime at event 241 and replays through event 249.

<a id="change-57bbb81289"></a>

### Edit a union type and check the write in one traversal

Implementation [57bbb81289](https://github.com/yapishu/vere/commit/57bbb8128949b35024d0a2082a29b1c0bcf0b159) · preceding runtime [f9b3bd1a3d](https://github.com/yapishu/vere/commit/f9b3bd1a3ddc435e3f49d87fe79f64ffaafd3717) · develop [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

For a gate argument selected by an axis and an anonymous limb, the compiler projects the axis with write access, looks up the limb, then rebuilds the enclosing type. Every matching union alternative selects the same axis. The native traversal rebuilds each alternative and carries one additional bit indicating whether any alternative matched. Atom branches that cannot contain the slot can drop out. Vere falls back to ordinary evaluation if a write is blocked, a hold has no completed expansion, a hold repeats, or the traversal reaches its budget. Holds use an existing, completed expansion on this road. The computation retains no state across calls. [Hoon semantics](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10868-L10932) · [Hu et al., *Tupling Calculation Eliminates Multiple Data Traversals*](https://doi.org/10.1145/258949.258964)

**Actual compiler edits.** The instrumented worker compares both native implementations on all 1,065,756 top-level `+toss` calls during desk event 16 on the default loom. When review punts and the candidate handles the call, it also evaluates the Hoon body and checks the full noun. It times every seventh such input in both implementations, alternating which runs first, including release of each result. These are warm thread-CPU timings. Unchanged native results and ordinary punts are outside the timing sample.

| Desk event 16 | Newly handled calls | Timed inputs | Hoon body, µs/call | Native, µs/call | Less CPU time |
|---|---:|---:|---:|---:|---:|
| Traverses a union | 10,164 | 1,452 | 144.86 | 13.36 | 90.8% |
| Completes without a union | 41,630 | 5,948 | 9.30 | 0.98 | 89.4% |

The preceding runtime handles 1,009,877 other calls, all with matching results. Both native implementations punt on 4,085.

**Live fake ~zod.** Each command applies 2,048 edits to gate arguments and returns the complete list. Each session pins its ships to one CPU and rotates their measurement order. The wing is `~[[%| 0 ~] [%& axis]]`. Each replacement is the unsigned atom singleton for the loop index. The ship prepares the inputs before the timer starts. Times are warm median milliseconds. Canonical jam hashes cover the full list on every trial. The main session and wide-loom session each have nine measured rounds.

| Shape | Develop | Previous | Current | Less time vs previous | 64-bit loom, less time |
|---|---:|---:|---:|---:|---:|
| Linear control | 15.235 | 0.817 | 0.778 | +4.8% | -5.7% |
| Three cell alternatives | 42.992 | 26.429 | 2.014 | +92.4% | +91.1% |
| Three cells and an atom | 44.206 | 28.911 | 2.301 | +92.0% | +91.4% |
| Mixed union inside a cell | 47.978 | 29.520 | 2.492 | +91.6% | +91.6% |
| Nested unions | 88.226 | 51.643 | 5.238 | +89.9% | +90.1% |

A separate eight-round session gives each edit a distinct input type and replacement. Each input has one of 2,048 different atom singletons. The nested case uses that input in two alternatives. The following times include traversal and construction of the complete output list.

| Distinct input types | Develop | Previous | Current | Less time vs previous |
|---|---:|---:|---:|---:|
| Mixed alternatives | 39.400 ms | 24.556 ms | 2.666 ms | +89.1% |
| Nested alternatives | 84.480 ms | 49.727 ms | 7.806 ms | +84.3% |

The same native traversal supports type refinements. A control that computes 768 pairs of `+gain` and `+lose` products takes 7.011 ms on develop, 1.834 ms on review and 1.796 ms on the candidate over ten measured rounds. Its full digest agrees across builds.

Median combined king and worker PSS is 133.5 MiB, 124.0 MiB and 125.7 MiB on develop, the preceding review and the candidate respectively. The wide-loom review and candidate use 161.6 and 159.6 MiB.

**Whole workloads.** The three-build compiler comparison runs all six build orders serially on one performance core. The two review-only series each use eight alternating pairs. The final series starts after both desk differential workers finish. Desk wall times use five review pairs with alternating core assignments and one develop reference. A second desk series runs two pairs serially on one core. Timed events start from checkpoints already prepared for each binary. All values are seconds.

| Workload | Develop | Previous | Current | First paired series, previous → current | Final paired series, previous → current |
|---|---:|---:|---:|---:|---:|
| Compile Hoon | 11.621 | 2.771 | 2.666 | 4.987 → 5.152 | 3.222 → 3.174 |
| Compile Lull | 9.210 | 1.709 | 1.651 | 3.043 → 2.977 | 1.973 → 1.919 |
| Compile Zuse | 3.735 | 1.122 | 1.130 | 2.088 → 2.150 | 1.346 → 1.295 |
| Rebuild desks | 282.69 | 73.12 | 76.08 | — | 71.75 → 73.22 |

Median peak desk replay RSS is 350.2 MiB, 348.2 MiB and 348.1 MiB on develop, the previous review and the candidate respectively. Cold replay through event 143 on one core takes 158.73 / 90.34 s on the previous review and 119.83 / 122.41 s on this change.

In a separate three-build series with concurrent workloads and checks, Hoon takes 1.0% longer, Lull takes 25.7% longer and Zuse takes 12.1% less time than on the previous review. A second cold-replay series on one core takes 74.92 / 73.91 s on the preceding review and 77.47 / 70.60 s on this change.

Across the two desk series the median rebuild takes 2.0–4.0% longer than on the previous review. Each build wins one run in each cold-replay series.

**Correctness.** Both loom widths pass ten native suites. The generated matrix compares all 1,860 directly handled combinations against Hoon on each width, including nested forks, faces, hints, void branches, different access metals and wide axes. Each width also checks native products throughout Hoon, Lull, Zuse and the full desk rebuild. Both widths match develop’s canonical jam lengths and SHA-256 for the bootstrap core, all 155 cold and checkpoint event products (33.28 GB), and six compiler-window products. Develop resumes the candidate’s event-241 checkpoint and replays through event 249.

<a id="change-6594be857f"></a>

### Project the inferred type of a pushed expression

On a Kelvin 135 `+rest` miss, the compiler can push a value onto the subject, push other values, then return the first one by slot. The slot is 2 for an immediate selection, 6 after one more push and 14 after two. When each intervening expression has a fixed, inhabited inferred type, the registered `+play` gate can infer the selected value in its original subject. An empty starting subject still evaluates the selected expression and collapses the result to `%void`. This removes intermediate type cells and slot lookups and needs no new cache. The general idea of eliminating an intermediate tree is deforestation. The selection rule follows from Hoon’s subject push, cell construction and type inference. [6594be857f](https://github.com/yapishu/vere/commit/6594be857f7ae845854fafc8f0131225a5a0a5e7) · [Subject push](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L8674-L8676) · [Cell construction](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L7222-L7226) · [Type inference](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10542-L10591) · [Wadler on deforestation](https://homepages.inf.ed.ac.uk/wadler/topics/deforestation.html)

This Dojo expression infers the singleton type for 42 after pushing an equality test. The final slot is 6.

```hoon
=rproj ~(rest ut %noun)
(rproj [%noun [%tsls [%rock %ud 42] [%tsls [%dtts [%$ 14] [%$ 2]] [%$ 6]]]])
```

**Live fake ~zod.** The first row places 205 distinct conditional expressions captured from Hoon, Lull, Zuse and a desk rebuild into the observed push-and-select form under `%noun`. The other rows use distinct literal heads. Every batch uses the public `+rest` gate with a fresh outer subject on each round. Each session pins its ships to a single core, rotates the build order and checks the digest of the complete result list. Times are warm median milliseconds. Positive percentages mean less time than the preceding review. The three-build session has nine measured rounds. The independent review pairs have twelve and eleven. Develop is [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b). The preceding review is [7c8dfd5087](https://github.com/yapishu/vere/commit/7c8dfd5087743c6625d0dca88f559b29c837e80e).

| Batch | Develop (ms) | Previous (ms) | Current (ms) | Less time, three builds | Second session | Third session |
|---|---:|---:|---:|---:|---:|---:|
| 205 captured conditional heads | 7.554 | 1.641 | 0.942 | +42.6% | +32.0% | +24.9% |
| 1,024 legs, immediate selection | 23.488 | 6.093 | 5.529 | +9.3% | +32.9% | +20.3% |
| 1,024 legs, one intervening push | 35.806 | 7.629 | 5.404 | +29.2% | +47.9% | +44.6% |
| 1,024 legs, three intervening pushes | 59.443 | 12.844 | 5.648 | +56.0% | +65.9% | +62.2% |
| 1,024 legs, void starting type | 30.887 | 7.536 | 5.523 | +26.7% | +50.3% | +44.8% |
| 1,024 legs, select a different slot | 32.391 | 7.719 | 10.603 | -37.4% | -1.4% | +1.2% |

The different-slot control takes 37.4% longer in the three-build session. The two review-only comparisons put that control within 1.4% of its baseline. Median combined king and worker PSS is 222.0 / 172.7 / 173.7 MiB in the three-build session.

**Calls inside the compiler.** Two instrumented paths run in independent processes from the same checkpoint. They time the complete expansion of matching legs with the thread CPU clock, including gate setup, and exclude nested calls already inside a timed expansion. Compilers use four alternating pairs and the desk uses two. Counts are per measured event and times are median aggregate milliseconds.

| Event | Matching calls, previous / current | Previous (ms) | Current (ms) | Less CPU time |
|---|---:|---:|---:|---:|
| Compile Hoon | 4,583 / 4,583 | 130.35 | 126.73 | +2.8% |
| Compile Lull | 3,920 / 3,920 | 208.59 | 200.80 | +3.7% |
| Compile Zuse | 3,158 / 3,158 | 62.19 | 61.39 | +1.3% |
| Rebuild desks | 162,956 / 162,956 | 7290.15 | 6944.06 | +4.7% |

**Whole workloads.** The three-build compiler series rotates all six orders on one core per workload. The separate review series runs seven alternating pairs per compiler on one shared core. Timed compiler and desk events start after each binary prepares its checkpoint. The desk uses three pairs with rotating core assignments and one develop reference. All values are seconds.

| Workload | Develop | Previous | Current | Separate pairs, previous → current |
|---|---:|---:|---:|---:|
| Compile Hoon | 13.307 | 3.294 | 3.144 | 2.840 → 2.762 |
| Compile Lull | 10.689 | 2.110 | 2.369 | 1.664 → 1.679 |
| Compile Zuse | 7.011 | 2.208 | 2.190 | 1.200 → 1.142 |
| Rebuild desks | 286.36 | 65.23 | 65.50 | — |

Desk peak RSS is 350.2 / 348.2 / 348.2 MiB. Cold replay through event 143 takes 155.00 / 82.45 s on the preceding review and 82.72 / 78.05 s on this change. The first review replay overlaps active compilation and timing jobs. The remaining three finish within five seconds of one another.

**Correctness.** The two loom widths pass ten native suites each. Develop, the preceding review and both candidate widths produce identical SHA-256 digests for four complete result lists comprising 1,284 entries. The cases cover successful projections, different slots, void subjects, failures and chains up to 64 pushes. A separate check confirms five expected inferred types and three expected failures. A paired diagnostic compares the complete products of 14,375 sampled matching calls during Hoon, Lull, Zuse and the desk rebuild. Both widths match develop’s canonical lengths and SHA-256 for the bootstrap core, 155 replay products and six compiler-window products. Develop opens the candidate’s event-241 checkpoint and replays through event 249.

<a id="change-949a0ecc46"></a>

### Infer conditional branches under an unchanged subject type

When inferring a conditional, Kelvin 135 Hoon normally computes the subject type for each arm using `+gain` and `+lose`. For tests such as equality, both return the incoming type. Vere uses the same predicate as its `+chip` jet, infers the reachable arms with that subject, then combines their types with Hoon’s existing fork normalizer. Tests that narrow the subject follow the ordinary inference path. [Implementation 949a0ecc46](https://github.com/yapishu/vere/commit/949a0ecc46bad451f636047b333ede7ee1303a2a) · [Hoon subject refinement](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L9754-L9775) · [Hoon conditional inference](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10572-L10576)

**Hoon source in a live Dojo.** Each expression is parsed before timing. Each trial sets the named subject field to a different singleton type. Times are medians of seven warm rounds in milliseconds. Each comparison checks the complete resulting list by SHA-256 after timing.

| Workload | Develop | Previous review | Current | Less time vs previous |
|---|---:|---:|---:|---:|
| Infer 1,024 assertions, `?>(=(a N) a)` | 9.453 | 2.385 | 1.000 | +58.1% |
| Compile 128 dry gates containing assertions | 9.817 | 4.254 | 4.222 | +0.8% |
| Compile 128 applied wet gates containing assertions | 24.068 | 8.052 | 8.196 | -1.8% |
| Compile the source of `/lib/csv/hoon` | 114.383 | 26.297 | 25.888 | +1.6% |

**Inputs from real compiler events.** The capture contains 205 distinct conditionals from Hoon, Lull, Zuse and a desk rebuild. The live registered `+play` gate receives each syntax tree as captured, with subject type `%noun`. The first three columns are 32-bit loom medians in milliseconds. The rightmost column shows the range of time reductions across two sessions per width, each with 10 or 12 warm rounds.

| Workload | Develop | Previous review | Current | Less time vs previous, four sessions |
|---|---:|---:|---:|---:|
| 205 captured conditionals, one pass | 1.232 | 0.779 | 0.482 | 27.3–40.0% |
| 205 captured conditionals, eight passes | 14.645 | 6.992 | 2.758 | 52.0–72.2% |
| 1,024 two-arm conditionals | 14.280 | 7.868 | 5.081 | 30.2–40.3% |
| 1,024 nested conditionals | 36.225 | 12.248 | 5.636 | 54.0–67.8% |

A control infers 1,640 plain literal types. On the 64-bit loom it takes 32.4% and 13.6% longer in the mixed workload. In separate literal-control sessions with 24 warm rounds, it takes 1.2% longer on the 64-bit loom and 0.7% less time on the 32-bit loom. A native driver takes 1.5% and 2.0% longer for 524,288 literal calls on the respective 32- and 64-bit looms. Combined king and worker PSS in the three-build Dojo session is 222.3 / 188.3 / 188.0 MiB.

**Calls during compilation.** A separate build times every seventeenth qualifying call to `+play`, excluding nested calls during a timed sample. For each run we divide sampled CPU time by the number of sampled `?>` calls. The table gives the median across runs, with call counts from the current build. The compiler events use four pairs, the desk two.

| Event | Qualifying `?>` calls | Handled by the jet | Previous µs/call | Current µs/call |
|---|---:|---:|---:|---:|
| Compile Hoon | 3,243 | 3,239 | 3.43 | 1.37 |
| Compile Lull | 3,868 | 3,865 | 3.28 | 1.11 |
| Compile Zuse | 1,679 | 1,657 | 5.13 | 1.55 |
| Rebuild desks | 140,470 | 140,467 | 3.06 | 1.28 |

Handling an outer conditional also changes which inner calls reach the public gate. On the desk, eligible explicit `?:` entries fall from 251,128 to 112,993. The median total sampled CPU time across all three conditional forms is 1,281 → 1,261 ms.

**Whole workloads.** Each binary prepares its own fake-ship checkpoint before timing. The three-build compiler series rotates all six build orders. The separate compiler series uses seven alternating pairs on one core. Desk wall times use three pairs and one develop reference, followed by two pairs on a single core. All times are seconds.

| Workload | Develop | Previous review | Current | Separate pairs, previous → current |
|---|---:|---:|---:|---:|
| Compile Hoon | 12.133 | 3.094 | 2.911 | 2.719 → 2.678 |
| Compile Lull | 11.253 | 2.673 | 2.703 | 1.625 → 1.630 |
| Compile Zuse | 4.972 | 2.465 | 2.298 | 1.096 → 1.168 |
| Rebuild desks | 284.360 | 66.370 | 65.650 | 59.450 → 59.365 |

Median desk peak RSS is 350.2 / 348.4 / 348.1 MiB. Two cold replays through event 143 take 86.70 and 75.41 s on the preceding review, and 77.44 and 76.82 s on this change. The faster build differs between the two pairs.

**Correctness.** Both loom widths pass ten native suites and agree with develop on 2,270 conditional cases, including narrowing tests, malformed forms, failing arms and nesting up to depth 50. Separate checks cover six expected types and four expected failures. Across four compiler and desk events, the full native result equals the Hoon result for 9,312 sampled calls on the 32-bit loom and 9,130 on the 64-bit loom. Develop and both widths match the canonical lengths and SHA-256 hashes of 162 records (34,718,861,096 bytes per width), covering the bootstrap core, 155 replay products and six compiler records. Develop resumes the candidate’s event-241 checkpoint through event 249.

<a id="change-c5e8382dda"></a>

### Check deferred types during Kelvin 135 nesting

A deferred Hoon type (`%hold`) stores an expression and the subject under which to evaluate it. On a nesting memo miss, Vere checks the existing recursion assumptions, opens the type with the kernel’s `+repo`, and resumes the original `+dext` arm. The arm retains Hoon’s registration hint and strict failure continuation. [Implementation c5e8382dda](https://github.com/yapishu/vere/commit/c5e8382dda54b8dd9dde8e4a2d942bef785b57ec) · [Hoon’s nesting rules](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10452-L10478) · [Type expansion](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10812-L10830)

Median milliseconds in live Kelvin 135 fake ships on the same pinned core. Each focused case checks 1,024 types. The timed expression checks the types and collects the verdicts into a list. Hashing the list happens outside the timer. The first of 19 rounds warms each session. The develop column uses the 32-bit loom.

| Workload | Develop | Preceding review, 32-bit | This change, 32-bit | Preceding review, 64-bit | This change, 64-bit |
|---|---:|---:|---:|---:|---:|
| Deferred subject | 3.677 | 1.724 | 1.441 | 1.784 | 1.545 |
| Deferred reference | 3.716 | 1.839 | 1.521 | 1.856 | 1.574 |
| Deferred reference, check returns false | 3.920 | 1.823 | 1.514 | 1.883 | 1.560 |
| Two successive expansions | 8.202 | 3.885 | 2.860 | 3.563 | 2.848 |
| Deferred reference with a field name | 5.027 | 2.151 | 2.217 | 2.223 | 2.291 |
| Mixed nesting queries captured during compilation | 2.135 | 1.653 | 1.923 | 1.589 | 1.579 |

A separate run of the signed executables rotates both loom widths on one core for 22 measured rounds after warm-up. Checking 1,024 references that each need one expansion takes 1.749 → 1.458 ms on 32-bit and 1.867 → 1.573 ms on 64-bit. With two expansions per reference, the same batch takes 3.346 → 2.673 and 3.532 → 2.845 ms. The mixed queries take 0.3% and 1.5% longer. In another independent 32-bit session they take 5.2% less time. Median combined king and worker PSS in the signed run is 129.1 → 129.3 MiB on 32-bit and 162.3 → 162.0 MiB on 64-bit.

Compiling 128 dry gates and 128 wet calls in a live ship takes 10.8% and 7.0% longer in an eleven-round, three-build series. In a fresh nineteen-round comparison the differences are +0.3% and +0.2%. Compiling the ship’s CSV library takes 1.4% less time in the first series and 1.0% more in the second.

**Compiler replays.** An instrumented replay splits eligible calls into 64 buckets by their subject and reference types. It gives half the buckets to each implementation, then swaps them on the same event and core. Each call retains the assigned implementation through nested comparisons. Counts and ordered verdict fingerprints match in every bucket for each compiler. The times below count the outermost eligible calls once and include the cost of recursively expanding the types. Whole-compiler times come from separate uninstrumented release replays, rotating all three builds on one core for five rounds.

| Workload | Eligible calls | CPU inside those calls, preceding → this change, ms | Complete command, develop / preceding / this change, s |
|---|---:|---:|---:|
| Compile Hoon | 4,582 | 361.4 → 356.8 | 11.982 / 2.723 / 2.774 |
| Compile Lull | 4,085 | 112.2 → 108.6 | 9.612 / 1.665 / 1.718 |
| Compile Zuse | 2,748 | 119.4 → 117.2 | 3.809 / 1.113 / 1.144 |
| Rebuild desks | ≈67,800 | — | 268.060 / 53.490 / 58.930 |

The desk timer measures wall time for event 16 from each release’s prepared event-15 checkpoint. Three rounds rotate all three builds. The first preceding-review run takes 96.33 s while other benchmarks are running. Three separate pairs on a dedicated core take 55.51 → 55.08 s. Three-way desk peak RSS is 350.2 / 348.4 / 348.2 MiB. Each compiler has four crossover pairs. In the desk replay the assignments encounter slightly different sequences of memo misses, so the table omits a matched-call timing. Develop and both assignments produce the same length and SHA-256 for the event-16 product.

A separate nine-round series alternates the signed release and preceding review on a dedicated core. Median whole-compiler times are Hoon 2.499 → 2.538 s, Lull 1.539 → 1.530 s, Zuse 1.062 → 1.099 s.

**Correctness.** Ten native suites pass on each loom width. The two widths, the preceding review, and develop agree on the outcomes and diagnostics of 972 strict and loose comparisons with varying recursion assumptions. Separate checks cover a memoized negative result before and after eviction and 13 independently specified outcomes. Both widths match develop’s canonical lengths and SHA-256 digests across the bootstrap core, 155 replay products, and six compiler products (34,718,861,096 bytes per width). Develop reopens the candidate’s event-241 checkpoint and replays it through event 249.

<a id="change-4396b0e69d"></a>

### Check a wet gate under an extended subject

Hoon expands `=+(a b)` into `=>([a +1] b)`. In Kelvin 135, `+mull` checks `a` under the universal goal, pairs each resulting type with its corresponding subject, then checks `b` under those two subjects and the original goal. Vere does this directly for the surface and expanded forms, so the checker can skip constructing the intermediate syntax tree and walking its identity projection. Each recursive check runs the compiler’s local Nock arm with its ordinary recursion context. A prototype that uses the public, memoized gate returns a different paired type from develop after warming the memo under another wet-gate recursion set (`rib`). [Implementation 4396b0e69d](https://github.com/yapishu/vere/commit/4396b0e69d28ef103a6372e327079e1d422eac9c) · [Hoon expansion](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L8674-L8676) · [Paired type checking](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10156-L10168) · [Composition](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10212-L10214) · [Wadler on eliminating intermediate trees](https://doi.org/10.1016/0304-3975(90)90147-A)

Median milliseconds in a live fake ship on one pinned core. The first three rows time `+mint` compiling 128 distinct parsed Hoon expressions that apply a gate. One two-binding input is `(|*(a=* =+(b=[a 17] =+(c=[b a] [c b]))) 17)`. The remaining rows time 512 calls to `+mull`. Each batch collects its full products inside the timer and hashes the resulting list afterward. The first round warms each ship. The three-build series measures 16 compilation rounds and 18 checker rounds. The separate signed-build comparison measures 18 and 20.

| Workload | Develop, 32-bit | Preceding review, 32-bit | This change, 32-bit | Signed builds, 32-bit preceding → this change | Signed builds, 64-bit preceding → this change |
|---|---:|---:|---:|---:|---:|
| Compile wet gates with one local | 16.125 | 4.846 | 4.587 | 4.811 → 4.413 | — |
| Compile wet gates with two locals | 21.264 | 6.447 | 5.793 | 6.350 → 5.611 | — |
| Compile dry gates with one local | 11.561 | 3.784 | 3.649 | 3.625 → 3.576 | — |
| Check a subject push | 7.654 | 3.221 | 2.221 | 2.959 → 2.010 | 3.156 → 2.155 |
| Check two successive pushes | 12.940 | 4.990 | 3.021 | 4.627 → 2.757 | 4.880 → 2.965 |
| Check the expanded form | 7.311 | 3.341 | 2.375 | 3.002 → 2.138 | 3.182 → 2.286 |
| Check a parsed subject push | 7.325 | 3.206 | 2.317 | 2.992 → 2.006 | 3.162 → 2.191 |
| Check a literal control | 2.871 | 1.860 | 1.962 | 1.618 → 1.583 | 1.650 → 1.652 |

A third session compiles the gates with two locals in 6.346 → 5.679 ms. Across the two source-control series, compiling 128 wet calls without a push takes 4.335 → 4.473 and 4.131 → 4.064 ms. Compiling the ship’s CSV library takes 15.738 → 16.208 and 14.442 → 14.311 ms. Median combined king and worker PSS in the signed gate-compilation run is 151.2 → 152.3 MiB. During the larger direct-check run it is 221.1 → 225.2 MiB on 32-bit and 229.7 → 229.3 MiB on 64-bit.

**Complete compiler and desk replays.** Compiler columns give the in-ship command time in seconds. The desk row measures wall time for the rebuild at event 16. Each executable starts from a copy of its own prepared checkpoint, with the copy and first roll outside the timer. Five rounds rotate the three builds on one core for each compiler, and seven fresh rounds alternate the two review builds. The desk has two three-build rounds and four independent pairs on a separate efficiency core.

| Workload | Develop, 32-bit | Preceding review, 32-bit | This change, 32-bit | Independent pairs, preceding → this change |
|---|---:|---:|---:|---:|
| Compile Hoon | 12.702 | 2.916 | 2.901 | 2.586 → 2.629 |
| Compile Lull | 9.520 | 1.695 | 1.750 | 1.594 → 1.529 |
| Compile Zuse | 4.035 | 1.183 | 1.219 | 1.072 → 1.127 |
| Rebuild desks | 279.590 | 55.745 | 55.475 | 83.525 → 85.635 |

Desk peak RSS is 350.2 / 348.2 / 348.2 MiB. In two instrumented desk pairs, the aggregate CPU time inside eligible outermost checks falls 11.3% and 4.3%. The executions see 14,199 and 14,195 calls, respectively. Assigning inputs to 64 buckets and swapping the implementations gives identical call counts and ordered input/result fingerprints in every bucket for Hoon and Zuse. CPU inside the matched calls falls 2.4% for Hoon and 3.5% for Zuse. On the desk rebuild the three-build series and the separate paired series favor different builds.

A separate run counts cells created by the ordinary and deferred cell constructors, including the two-cell triple constructor. Across 1,273 matched Hoon checks the count falls 13,923,158 → 13,546,837. Across 415 matched Zuse checks it falls 2,476,872 → 2,385,353. Over the full desk event the constructors produce 76,628,137 → 72,970,876 cells inside the eligible checks.

To check the effect of the starting checkpoint, separate runs alternate both signed executables on copies of both prepared checkpoints. On the preceding and candidate checkpoints, respectively, Hoon takes 2.594 → 2.578 s and 2.580 → 2.525 s. Zuse takes 1.124 → 1.105 s and 1.096 → 1.099 s.

**Correctness.** Both loom widths pass ten native suites. Develop, the preceding review and both candidate widths agree on the returned type pairs and full diagnostics for 980 generated checks, plus 70 cases covering recursion context, warm memo entries, strict goals and malformed forms. In the desk replay, all 59 shared sampled gate inputs agree on the canonical length and SHA-256 of the full returned pair. Both widths match develop across the bootstrap core, 155 replay products and six compiler records (34,718,861,096 bytes per width). Develop resumes the candidate’s event-241 checkpoint through event 249.

<a id="change-d396e4afac"></a>

### Conditionals in wet-gate type checking

In a wet gate, `+mull` checks each expression against two subject types. When the goal is `%noun` and the predicate leaves both subjects unchanged, each arm can run directly against the original subjects. Equality (`.=`) and cell tests (`.?`) always produce a boolean on success. Vere checks their operands in order using the original Nock battery and skips constructing the boolean type pair that the conditional discards. Narrowing predicates and strict goals use the ordinary checker. The optimization adds no persistent table. [d396e4afac](https://github.com/yapishu/vere/commit/d396e4afacd5b0f196bcb15819e0467010b3365b) · [Kelvin 135 conditional rule](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10221-L10243) · [Predicate rules](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10178-L10184)

**Live fake ~zod.** Each compilation batch applies `+mint` to 128 distinct parsed expressions, including wet gates such as `(|*(a=* ?:(=(a 17) a %no)) 17)`. Direct batches check 512 expressions with `+mull`. Each trial rotates the four executables on one core and compares SHA-256 over the complete ordered products. Times are medians in milliseconds over 18 compilation trials and 16 direct trials after warmup.

| Workload | Preceding 32-bit | This change, 32-bit | Preceding 64-bit | This change, 64-bit |
|---|---:|---:|---:|---:|
| Compile wet conditionals | 4.469 | 3.748 | 4.512 | 3.842 |
| Compile conditionals comparing pairs | 5.380 | 4.676 | 5.527 | 4.845 |
| Compile wet assertions | 4.445 | 3.576 | 4.459 | 3.827 |
| Compile nested wet conditionals | 5.629 | 5.087 | 5.654 | 5.327 |
| Compile dry gates | 2.181 | 2.083 | 2.248 | 2.237 |
| Check parsed conditionals | 4.796 | 3.397 | 5.102 | 3.555 |
| Check assertions | 4.609 | 3.058 | 4.777 | 3.257 |
| Check narrowing predicates | 8.236 | 8.113 | 8.918 | 8.768 |

In a separate 32-bit session, the same wet conditional compilation takes 13.759 / 4.306 / 3.810 ms on develop, the preceding review and this change. Across the two 32-bit sessions and two 64-bit sessions, the reduction against the preceding review ranges from 11.5% to 16.1%. The dry-gate and ship CSV compilation controls in a separate 14-round comparison take 2.034 → 2.030 ms and 14.722 → 14.674 ms. During the four-executable compilation session, median combined king and worker PSS is 191.8 → 195.4 MiB on the 32-bit loom and 230.6 → 230.8 MiB on the 64-bit loom.

**Whole ship workloads.** Each pair starts both binaries from copies of the same prepared checkpoint. Both execution orders occur equally often in the desk rebuild trials. The starting checkpoint rotates between the two builds. Times are seconds on one core, using the in-ship timer for Hoon, Lull and Zuse and full replay wall time for the event-16 desk rebuild.

| Workload | Paired trials | Preceding review | This change |
|---|---:|---:|---:|
| Compile Hoon | 6 | 2.595 | 2.571 |
| Compile Lull | 6 | 1.512 | 1.471 |
| Compile Zuse | 6 | 1.069 | 1.055 |
| Rebuild desks | 4 | 55.740 | 54.875 |

A separate four-pair series on an efficiency core, using each binary’s own checkpoint while other benchmarks run, takes 86.54 → 105.15 s.

Median peak RSS for the desk rebuild is 348.2 → 348.1 MiB. In a separate instrumented replay, the 2,661 eligible outermost calls take 199.0 → 199.3 ms of CPU. The executions have different ordered input fingerprints. The counted cell constructors make 5,097,537 → 4,797,675 cells inside the eligible checks.

**Correctness.** Develop, the preceding review and both candidate loom widths agree on the complete products and failure diagnostics for 1,960 generated checks and 70 recursion-context and warm-cache cases. A second matrix matches on 62 batches of 40 evaluations and on the reported source stack of two rejected Dojo commands. During event 16, both loom widths independently compare all 2,660 eligible outermost type pairs with the original Hoon battery and every pair agrees. Both widths pass ten native test suites and match develop on the bootstrap core, all 155 replay products and six compiler records (34,718,861,096 canonical bytes per width). Develop resumes the candidate’s saved checkpoint through event 249.

<a id="change-60e709ec40"></a>

### Numeric slot compositions in wet-gate checks

**[Implementation 60e709ec40](https://github.com/yapishu/vere/commit/60e709ec40fc38450374293f7f9a9c37a9003cf5)** · Kelvin 135 · x86-64 · ReleaseFast

The wing `+2.+3` reads the head of the subject’s tail. Under the universal noun type, `+mull` can compose its axes once and read both types before building a memo key. It uses `+peek` for core access and defers long expressions, union traversal, deferred types and restricted core reads to the ordinary checker. [Hoon wing resolution](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9359-L9397) · [Hoon type projection](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10481-L10532)

**Live Dojo.** Medians in milliseconds for 512 checks, with 18 measured rounds after warmup and rotating build order on one core. Each trial uses fresh subjects. Warm batches repeat one subject and expression 512 times.

| Workload | Develop 32 | Preceding 32 | This change 32 | Preceding 64 | This change 64 |
|---|---:|---:|---:|---:|---:|
| Parsed numeric wing | 6.646 | 3.676 | 2.646 | 2.296 | 1.698 |
| Parsed subject composition | 12.351 | 6.542 | 5.075 | 3.931 | 2.820 |
| Three composed slots | 16.017 | 7.407 | 4.072 | 4.667 | 2.804 |
| Warm parsed wing | 0.606 | 0.599 | 0.517 | 0.368 | 0.296 |
| Warm parsed composition | 0.687 | 0.584 | 0.501 | 0.378 | 0.306 |

The loom widths run in separate sessions. Full compilation of 128 applied wet gates with a tail selection takes 2.549 → 2.665 ms on the preceding review and this change. For a nested selection it takes 2.944 → 2.894 ms.

A warm wing padded with 64 identity limbs exercises the syntax limit. Its 512 checks take 0.442 → 0.486 ms on the 32-bit loom and 0.426 → 0.506 ms on the 64-bit loom.

In the second 32-bit session, the parsed composition takes 3.900 → 2.755 ms. Median combined king and worker PSS during the four-build session is 224.2 → 223.5 MiB on the 32-bit loom and 233.4 → 233.2 MiB on the 64-bit loom.

**Desk rebuild.** Cell-constructor counters record 4,761,859 → 42,536 cells inside 42,542 and 42,536 composed reads. A second replay times both implementations on the same 42,542 compositions, alternating their order. They take 155.2 → 10.6 ms and return identical type pairs. Median wall time for the entire rebuild is 62.55 → 61.37 s across four pairs. Two more pairs after the live Dojo sessions give 55.03 → 52.91 s, with each build finishing first once. Median peak RSS in the latter pairs is 348.1 → 348.3 MiB. Each pair uses a common prepared checkpoint and the order rotates.

**Whole compiler events.** Times are seconds. The three builds rotate on one core with their own prepared checkpoints. The six pairs overlap other builds and replays. The final two pairs follow the live Dojo sessions.

| Compiler | Develop, three-build series | Preceding → this change, three-build series | Six pairs | Two additional pairs |
|---|---:|---:|---:|---:|
| Hoon | 12.957 | 3.163 → 2.993 | 3.744 → 4.361 | 2.591 → 2.580 |
| Lull | 9.681 | 1.940 → 1.771 | 1.833 → 1.874 | 1.528 → 1.556 |
| Zuse | 4.071 | 1.169 → 1.293 | 1.681 → 1.772 | 1.087 → 1.117 |

**Correctness.** Develop, the preceding review and both candidate loom widths agree on the products and failure diagnostics of 9,480 generated checks, including all four core metals and paths wider than a machine word. Each loom width independently checks all 42,486 eligible outermost compositions in the desk replay against the original Hoon battery. Both widths pass ten native suites and match develop on 162 canonical records (34,718,861,096 bytes per width). Develop reopens the candidate checkpoint and replays through event 249.

<a id="change-0acd3925a0"></a>

### Paired samples in Nock gate calls

**[Implementation 0acd3925a0](https://github.com/yapishu/vere/commit/0acd3925a02f2f27d7e474878856a7cebcdbddab)** · Kelvin 135 · x86-64 · ReleaseFast

A call such as `(peg x z)` can read its arguments from different parts of the subject. When a literal gate returns to a caller that edits its sample, the Nock compiler records the two slots or constants together. The interpreter passes the fields directly to a registered jet after checking its battery, parent and argument types. The ordinary path builds the sample and executes the original edit and kick. The gate return adapts constructed product result analysis to consume the fields of a known constructor directly. [Single-field gate return](https://github.com/yapishu/vere/commit/472cfcaa1c1ac39e407b7d6049ae4ec66b0a495b) · [Baker-Finch, Glynn and Peyton Jones](https://users.cecs.anu.edu.au/~Clem.Baker-Finch/Research/cpr/)

**Live gate calls.** Capture small-atom argument pairs from a desk rebuild and from self-hosted Hoon, Lull and Zuse compilation. For each row take 128 evenly spaced observations of the relevant call shape, repeat them 512 times, and place the operands in separate fields of the subject. Each live Dojo applies the gate with `+turn` and checks the SHA-256 of the jammed result outside the timer. Times are medians in milliseconds for 65,536 records over 18 measured rounds after warmup. The executables rotate on the same core. The two-child workload calls `+peg` twice per record.

| Gate expression | Develop 32 | Preceding 32 | This change 32 | Preceding 64 | This change 64 |
|---|---:|---:|---:|---:|---:|
| `(peg x 2)` | 6.718 | 4.317 | 3.187 | 4.977 | 3.692 |
| `(peg x 3)` | 6.870 | 4.389 | 3.280 | 4.566 | 3.455 |
| `(peg 2 z)` | 6.817 | 4.744 | 3.372 | 5.091 | 3.586 |
| `(peg x z)` | 6.569 | 4.378 | 3.353 | 4.908 | 3.996 |
| `(gth x z)` | 6.919 | 4.476 | 3.469 | 4.717 | 3.835 |
| `(sub x z)` | 6.769 | 4.347 | 3.349 | 4.500 | 3.472 |
| `[(peg x 2) (peg x 3)]` | 12.658 | 8.356 | 5.720 | 9.533 | 6.436 |
| Field reads alone | 1.496 | 0.579 | 0.551 | 1.984 | 2.116 |

In separate 8,192-record runs the seven gate workloads take 14.6–27.5% less time on the 32-bit loom. The 64-bit results range from 0.3% for `(peg x 3)` to 37.6% for the two-child workload. On 4,841 records derived from Lull source lines, native addition and XOR take 19.7–24.6% less time. Three interpreted gate controls take 4.8–7.7% longer (0.398–0.404 ms on the preceding review and 0.417–0.435 ms with this change).

**Compiler allocation counts.** A separate replay counts cell allocations across the event, including bulk constructors. During the desk rebuild, the direct calls include 5,266,596 to `+peg`, 1,596,194 to `+gth` and 324,480 to `+sub`.

| Event | Preceding cells | This change cells | Direct calls |
|---|---:|---:|---:|
| Desk rebuild | 1,433,227,050 | 1,411,309,640 | 7,489,011 |
| Self-hosted Hoon | 64,214,146 | 63,264,873 | 327,022 |
| Lull | 39,378,955 | 39,122,399 | 91,058 |
| Zuse | 29,274,884 | 28,415,375 | 286,575 |

**Whole workloads.** Times are in seconds. The three-build series has six trials per compiler. Desk entries use three alternating pairs and one independent develop run. The last two columns come from a separate series of four alternating pairs per workload on one core. Each executable prepares its own checkpoint before timing. The desk row uses whole replay wall time for event 16. Compiler rows use the Dojo evaluation timer.

| Workload | Develop | Preceding | This change | Separate preceding | Separate this change |
|---|---:|---:|---:|---:|---:|
| Desk rebuild | 291.640 | 62.710 | 63.880 | 56.065 | 56.000 |
| Self-hosted Hoon | 12.512 | 2.936 | 2.987 | 2.552 | 2.546 |
| Lull | 9.849 | 1.717 | 1.657 | 1.492 | 1.527 |
| Zuse | 3.963 | 1.166 | 1.187 | 1.093 | 1.059 |

The complete desk and compiler timings show no consistent double-digit incremental gain. Median desk peak RSS in the four paired runs is 348.28 → 348.21 MiB. After the 65,536-record Dojo workloads, combined king and worker PSS is 142.34 → 144.97 MiB on the 32-bit loom and 198.34 → 199.96 MiB on the 64-bit loom.

**Correctness.** Ten native suites pass on each loom width. The Nock compiler comparison covers 8,513 products and 9,302 expected exits, plus 131,070 short-axis products and 1,858 expected exits. The replay audit matches develop on the bootstrap core, all 155 cold and checkpoint event products and six compiler records, covering 34,718,861,096 canonical bytes per loom width by length and SHA-256. Develop opens the checkpoint this change writes at event 241 and completes event 249.

<a id="change-83b775254a"></a>

### Indirect mold factories

In Kelvin 135, `+open:ap` calls `+factory:ax` to turn a `%ktcl` mold specification into a normalizing gate. With an empty default, a reference can expand directly to a wing, a limb, a builder call or the explicitly supplied Hoon expression. The registered jet performs these four operations, retaining source annotations in the order that `+decorate` supplies. Other mold forms use the Hoon implementation. The jet keeps no lookup table between calls. [Kelvin 135 factory](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7876-L7896) · [Wing and builder expansion](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7728-L7753) · [83b775254a](https://github.com/yapishu/vere/commit/83b775254a3add02a660573b0c69b49745a0f861)

**Live compiler inputs.** The desk rebuild and three compiler workloads supply 3,844 sampled `%ktcl` expressions with jam sizes up to 1,940 bytes. For each row, 128 evenly spaced occurrences supply 2,048 expansions in a running fake ship. The desk-only and combined samples each include 82 distinct expressions. The median covers 15 timed rounds on a single CPU after one warmup. Each timed command checks the SHA-256 of the canonical jam of its complete output. Times are in milliseconds.

| Sample | Preceding 32-bit | This change 32-bit | Less time |
|---|---:|---:|---:|
| All four events, one expansion | 1.807 | 1.441 | 20.3% |
| All four events, to a fixed point | 2.725 | 2.378 | 12.7% |
| Desk only, one expansion | 1.965 | 1.712 | 12.9% |
| Desk only, to a fixed point | 3.292 | 2.692 | 18.2% |

**Mold forms.** Each row uses 64 captured occurrences with jams up to 210 bytes, repeated 32 times. The mixed case samples by occurrence. The focused rows take distinct inputs up to 64 and cycle through them to fill the batch. Builder applications include 36 distinct expressions. The two loom widths use identical inputs and output digests. Each median covers 17 timed rounds in a live Dojo. Times are in milliseconds.

| 2,048 expressions | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| All short forms | 2.585 | 1.673 | 1.382 | 3.183 | 2.537 |
| Indirections | 1.779 | 1.095 | 0.207 | 2.084 | 0.434 |
| Wing references | 1.788 | 1.091 | 0.212 | 2.032 | 0.433 |
| Builder applications | 2.210 | 1.419 | 0.224 | 2.660 | 0.471 |
| Other forms | 3.504 | 2.242 | 2.471 | 4.218 | 3.276 |
| Indirections to a fixed point | 4.262 | 2.154 | 1.085 | 2.741 | 1.773 |
| Identity traversal | 0.045 | 0.017 | 0.017 | 0.153 | 0.135 |

**Desk calls.** Event 16 uses this path 217,255 times, including 196,505 wing references, 20,750 builder applications and 111,411 inputs with source annotations. In two desk replays in alternating build order on the same CPU, the median sampled TSC ticks per eligible `+open` call are 7,640 → 626 and 7,490 → 626 (preceding → this change, 1,751/1,659 and 1,751/1,659 observations). Timing starts before jet dispatch and ends when the result returns.

A separate counter records every cell allocation, including cells constructed in bulk. Counts cover the complete desk event or the timed compiler event.

| Event | Preceding cells | This change cells | Fewer cells |
|---|---:|---:|---:|
| Desk rebuild | 1,411,309,640 | 1,406,833,096 | 4,476,544 |
| Self-hosted Hoon | 63,264,873 | 63,200,584 | 64,289 |
| Lull | 39,122,399 | 38,883,528 | 238,871 |
| Zuse | 28,415,375 | 28,385,865 | 29,510 |

**Whole workloads.** Times are in seconds. Each executable prepares its own checkpoint before measurement. The desk row uses wall time for event 16 across four alternating pairs and one independent develop run. Compiler rows use the Dojo timer and six trials per build. The last columns show six additional alternating pairs after the three-build series. Baselines are upstream [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) and preceding review [3eab3e29d6](https://github.com/yapishu/vere/commit/3eab3e29d6f41bec64785a72395b91132b7eaf19).

| Workload | Develop | Preceding | This change | Separate preceding | Separate this change |
|---|---:|---:|---:|---:|---:|
| Desk rebuild | 351.530 | 63.900 | 61.515 | — | — |
| Self-hosted Hoon | 12.678 | 2.861 | 3.112 | 2.648 | 2.582 |
| Lull | 10.103 | 1.681 | 1.781 | 1.545 | 1.484 |
| Zuse | 3.913 | 1.177 | 1.218 | 1.056 | 1.071 |

In the three-build series, the self-hosted Hoon, Lull and Zuse events take 8.8%, 5.9% and 3.5% longer than the preceding review. The separate series tests the same events again on a single CPU. The desk result includes an initial 101.26 s preceding-review trial during concurrent release builds. The four paired trials show the spread.

| Desk trial | Preceding wall seconds | This change wall seconds |
|---|---:|---:|
| 1 | 101.260 | 66.090 |
| 2 | 62.690 | 60.110 |
| 3 | 62.730 | 60.590 |
| 4 | 65.070 | 62.440 |

A separate experiment uses the same executable and checkpoint for eight alternating trials per compiler. Its instrumentation selects either the original Hoon arm or the jet when `+open` sees `%ktcl`. The release uses the jet by default. Times are in seconds.

| Compiler | Hoon path | Jet path |
|---|---:|---:|
| Self-hosted Hoon | 2.864 | 3.096 |
| Lull | 1.665 | 1.571 |
| Zuse | 1.185 | 1.187 |

Desk peak RSS is 348.21 → 348.16 MiB. Combined king and worker PSS after the focused live tests is 98.65 → 98.71 MiB on the 32-bit loom and 164.49 → 164.48 MiB on the 64-bit loom.

**Correctness.** An instrumented binary also interprets the original `+open` body for all 236,892 handled calls in the four compiler workloads and checks noun equality. A separate comparison exercises 480 generated inputs across all four forms, including up to 128 wings or builder arguments and five nested source annotations. Ten native suites pass on each loom width. The replay audits agree with develop on the bootstrap core, 155 cold and checkpoint event products and six compiler records, totaling 34,718,861,096 canonical jam bytes per width. Develop reopens the candidate's event-241 checkpoint and completes event 249.

<a id="change-41c03924fa"></a>

### Mold samples and normalizers

To expand `%ktcl`, the Hoon compiler needs a default sample (`+spore`) and an expression that normalizes the input (`+relative`). For tuples, field annotations and supported leaf forms, the runtime computes both outputs during the same walk over the tuple fields. The two results share the expansion of a referenced gate. Each field keeps its input axis, name and source locations. The C traversal handles up to 64 tuple fields per call and returns to Hoon at its bound or on an unsupported form. Its temporary state lasts one call. [Kelvin 135 factory](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7876-L7909) · [Bransen, Dijkstra and Swierstra on tupling](https://ics-archive.science.uu.nl/research/techreps/repo/CS-2014/2014-013.pdf) · [41c03924fa](https://github.com/yapishu/vere/commit/41c03924fa99c55fd49cda571b2b36290c152163)

**Compiling Hoon source.** Each live Dojo command infers types with `+play` or emits Nock with `+mint` for 32 parsed mold declarations. Each workload and trial uses fresh declaration names and a distinct subject type. Parsing happens before timing. Record fields have types `tape`, `(list @ud)` and `cord`. The builder declarations use `(list (unit @ud))`. Across three-build and two-build comparisons, every timed result has the same canonical jam SHA-256 on both loom widths. Times are median milliseconds over 13 rounds after one warmup.

| 32 declarations | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| Named records, infer type | 0.373 | 0.186 | 0.081 | 0.193 | 0.097 |
| Named records, compile | 13.877 | 4.333 | 3.813 | 4.220 | 4.044 |
| Named list builders, infer type | 0.293 | 0.146 | 0.073 | 0.151 | 0.084 |
| Named list builders, compile | 8.113 | 2.717 | 2.388 | 2.544 | 2.558 |
| Atom molds, infer type | 0.272 | 0.128 | 0.119 | 0.125 | 0.128 |
| Atom molds, compile | 5.137 | 1.662 | 1.605 | 1.642 | 1.584 |

In a separate call-counting run, a record type-inference command enters the new worker 51 times and the scalar control enters it 19 times, a difference of 32 for 32 declarations. The builder type-inference batch takes 44.4–50.0% less time on the release binaries.

**Captured compiler inputs.** A desk rebuild and the Hoon, Lull and Zuse compiler workloads supply 3,844 sampled `%ktcl` expressions. Each row takes 128 evenly spaced occurrences from its population and repeats them 16 times. The mixed row includes 82 distinct expressions. Other named molds pass back to Hoon. Times are median milliseconds for 2,048 expansions over 17 timed rounds. All output digests agree across builds and widths.

| Mold expansion | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| Mixed capture, one step | 2.951 | 1.477 | 1.117 | 1.459 | 1.134 |
| Mixed capture, to a fixed point | 5.514 | 2.452 | 1.981 | 2.345 | 1.998 |
| Named molds | 5.867 | 3.578 | 2.874 | 3.535 | 2.968 |
| Tuples with supported fields | 4.996 | 2.780 | 1.201 | 2.920 | 1.899 |
| Named references and builder calls | 3.507 | 2.130 | 0.480 | 2.149 | 0.627 |
| All newly handled forms | 3.932 | 2.394 | 0.647 | 2.393 | 0.733 |
| Previously handled references | 1.775 | 0.263 | 0.256 | 0.291 | 0.288 |
| Other named molds | 8.800 | 5.565 | 5.661 | 5.492 | 5.829 |

For the other named molds that fall back to Hoon, median single-step time rises 1.7–6.1% across the two widths. Nine of the mixed sample’s 128 occurrences take that fallback. In a separate 32,768-reference control, the preceding review takes 2.991 ms. A prototype routing known source locations through the general annotation handler takes 3.101 ms. The dedicated source-location loop takes 3.003 ms.

A prototype comparison isolates the benefit of sharing the walk. For 2,048 named tuple expansions, the preceding review takes 2.268 ms, two native passes take 1.001 ms, and the combined native pass takes 0.835 ms (16.6% less than the two-pass implementation).

**Desk and compiler events.** Of the 90,320 newly handled calls in desk event 16, 43,509 have a name at the root and 25,958 have a tuple there after stripping leading source annotations. In two separately instrumented desk replays with reversed build order, median sampled TSC ticks for named molds are 38,965 → 11,856 and 36,426 → 11,348. These samples include calls that return to Hoon.

| Workload | Develop s | Preceding s | This change s | Separate preceding s | Separate this change s | Cell allocation change |
|---|---:|---:|---:|---:|---:|---:|
| Desk rebuild | 331.120 | 62.465 | 64.480 | 51.480 | 51.025 | -13,255,343 |
| Self-hosted Hoon | 12.527 | 2.996 | 3.163 | 2.611 | 2.641 | +101,243 |
| Lull | 9.930 | 1.670 | 1.786 | 1.526 | 1.506 | -1,059,249 |
| Zuse | 3.993 | 1.216 | 1.226 | 1.121 | 1.109 | +10,720 |

Each binary prepares its checkpoint before timing. Desk times are whole-event wall times from four alternating pairs and one independent develop run. A separate two-pair desk series runs in ABBA order after the replay audits and compiler trials finish. Compiler times use the Dojo evaluation timer across six trials per build, with six more alternating pairs in the separate series. In the separate compiler series, the change in median time is under 2% for each of Hoon, Lull and Zuse. Allocation counts include bulk cell constructors. The desk allocation count is 1,406,833,096 → 1,393,577,753. Desk peak RSS is 348.26 → 348.17 MiB. Combined king and worker PSS after the captured-input run is 118.61 → 119.23 MiB on the 32-bit loom and 162.40 → 167.33 MiB on the 64-bit loom. At the end of the fresh-declaration run, summed PSS is 162.88 → 163.81 MiB and 249.77 → 249.50 MiB respectively. Baselines are upstream [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) and preceding review [d11c1c4f96](https://github.com/yapishu/vere/commit/d11c1c4f9603311688d1e8dad1ad4644c0ef65af).

**Correctness.** A separate build runs the Hoon arm alongside the jet for 98,848 newly handled calls and 236,892 previously handled references across the four workloads on the 32-bit loom. Every noun agrees. The three compiler windows on the 64-bit loom give the same call counts and products. On each width, a generated comparison checks 518 expanded products and the fallback at tuple lengths 65 and 96. A live Dojo also expands tuples of 30, 31, 32, 48, 63, 64, 65 and 96 fields through the public gate. The complete results match develop on both widths, including the two cases that return to Hoon. Ten native suites pass per width. The bootstrap core, 155 replay event products and six compiler records match develop by canonical length and SHA-256 across 34,718,861,096 bytes per width. Develop reopens the candidate’s checkpoint at event 241 and completes event 249.

<a id="change-d45fbab1d5"></a>

### Primitive mold samples

Kelvin 135 uses `+basal` to construct a primitive mold’s sample and `+basic` to check a value at the input axis. The `+open:ap` jet emits the two expressions directly and shares the sample noun when the check needs it. This applies to atoms with any aura and to cell, flag, noun, null and void molds, including primitive fields of tuples. The `@da` sample is Hoon’s `~2000.1.1`. [Hoon source](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7915-L7953) · [d45fbab1d5](https://github.com/yapishu/vere/commit/d45fbab1d5c28a99fa5ee639250d99ecbba42187)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| 1,024 primitive expansions | 1.799 | 1.118 | 0.199 | 1.158 | 0.390 |
| 1,024 tuple expansions | 2.287 | 0.725 | 0.552 | 1.006 | 0.721 |
| 2,048 mixed expansions | 3.331 | 1.046 | 1.190 | 1.280 | 1.201 |
| Infer 32 fresh primitive records | 0.354 | 0.167 | 0.093 | 0.177 | 0.107 |
| Compile 32 fresh primitive records | 10.419 | 3.306 | 2.918 | 3.027 | 2.890 |
| Infer 32 fresh date molds | 0.278 | 0.121 | 0.076 | 0.125 | 0.091 |
| Compile 32 fresh date molds | 5.507 | 1.632 | 1.494 | 1.627 | 1.587 |

The preceding review is [823c702632](https://github.com/yapishu/vere/commit/823c702632984a82b8398b8dccbf1763bef12c06). The capture contains 145 primitive mold occurrences and 440 tuple occurrences from a desk rebuild and three compiler events. In a separate replay the jet constructs primitive expressions on 29,280 calls in desk event 16 and 4,328 calls in the compiler windows. All 369,348 complete expressions returned by this build’s mold jet agree with the interpreted Hoon arm. Ten native suites pass on each loom width. [Tagged unions and choice molds](#change-240617678a)

<a id="change-240617678a"></a>

### Tagged unions and choice molds

For a `$%` arm, the compiler constructs a typed example, tests its head and emits an expression that normalizes a matching value. For `$?` it tests the whole example. Vere constructs the example and normalizer together, preserves arm order and takes the default sample from the last arm. Checking the field kinds before constructing guards bounds the work discarded when an arm needs Hoon. Traversal state belongs to the current call. [Kelvin 135 `+choice` and `+switch`](https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7966-L8021) · [Sakka et al. on fusing tree traversals](https://engineering.purdue.edu/~milind/publications/pldi2019b/) · [240617678a](https://github.com/yapishu/vere/commit/240617678a52f3a173560c947ac1581a2b8e2e90)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| 1,024 tagged-union expansions | 6.247 | 3.907 | 1.734 | 4.079 | 2.866 |
| 1,024 choice expansions | 1.889 | 1.543 | 0.616 | 1.734 | 0.895 |
| 1,024 tagged unions with supported arms | 6.240 | 3.529 | 1.938 | 4.030 | 2.970 |
| 1,024 tagged unions that fall back | 2.465 | 1.547 | 1.587 | 1.530 | 1.634 |
| 2,048 mixed expansions | 3.331 | 1.190 | 0.963 | 1.201 | 1.053 |
| 2,048 mixed expansions to a fixed point | 5.475 | 1.853 | 1.773 | 2.043 | 1.982 |
| Infer 32 fresh tagged-record unions | 0.459 | 0.247 | 0.110 | 0.235 | 0.140 |
| Compile 32 fresh tagged-record unions | 19.975 | 5.231 | 5.198 | 5.126 | 4.991 |
| Infer 32 fresh unions with primitive fields | 0.384 | 0.207 | 0.110 | 0.227 | 0.146 |
| Compile 32 fresh unions with primitive fields | 13.198 | 4.095 | 3.962 | 4.176 | 3.834 |
| Infer 32 fresh choices of literals | 0.325 | 0.145 | 0.091 | 0.176 | 0.100 |
| Compile 32 fresh choices of literals | 4.461 | 1.863 | 1.838 | 1.959 | 1.845 |

**Workloads.** The preceding implementation is [d45fbab1d5](https://github.com/yapishu/vere/commit/d45fbab1d5c28a99fa5ee639250d99ecbba42187). The mixed cohort draws 128 evenly spaced occurrences (82 distinct) from 3,844 captured `%ktcl` expressions. The other cohorts draw 64 occurrences from their own populations. Each command repeats its inputs 16 times. Of 129 captured tagged unions, 120 fit the worker’s grammar and budget, and 9 fall back. The choice cohort draws from 27 occurrences. Times are median milliseconds in live Dojo sessions over 15 rounds after one warmup. Each source command separately infers types with `+play` or produces Nock with `+mint` for 32 parsed declarations under a fresh subject. Names change on every trial and workload. The source medians use 13 rounds after one warmup. All builds return the same canonical jam digest for every command.

Relative to the review before both changes, the mixed expansion workload takes 7.9–17.7% less time across the two loom widths. Inferring the 32 fresh tagged records takes 43.1–49.8% less time and compiling them to Nock takes 4.8–7.6% less. The cohort containing only unions that fall back takes 4.5–8.7% more time. [823c702632](https://github.com/yapishu/vere/commit/823c702632984a82b8398b8dccbf1763bef12c06)

**Traversal controls.** On 1,024 captured eligible tagged unions in the first prototype, the preceding review takes 2.122 ms, two independent native passes take 0.851 ms and the paired native pass takes 0.862 ms. Most of the measured gain here comes from native expansion. With primitive fields enabled, checking the arm kinds before emission changes time for the fallback cohort from 1.892 to 1.437 ms. The eligible cohort takes 1.176 → 1.207 ms.

**Whole workloads.** Desk entries are wall seconds for event 16. Compiler entries use the evaluation timer for the complete source file. Each binary prepares its own checkpoint before replay, and each trial copies that checkpoint. The first compiler series rotates four builds on one core for six trials. The first desk series rotates the three review builds on one core for three trials. Its develop observation runs independently on a different core. The separate desk series uses one core for all four builds, with one develop observation between two runs of each review build. The separate compiler series rotates the three review builds for five trials. The upstream source is [baf98ea9c3](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b).

| Workload (s) | Develop | Preceding review | Primitive molds | Union molds |
|---|---:|---:|---:|---:|
| Desk rebuild | 441.150 | 62.480 | 59.400 | 60.800 |
| Self-hosted Hoon | 13.072 | 2.967 | 3.096 | 3.316 |
| Lull | 10.571 | 1.760 | 1.678 | 1.683 |
| Zuse | 4.320 | 1.312 | 1.282 | 1.228 |

| Separate series (s) | Develop | Preceding review | Primitive molds | Union molds |
|---|---:|---:|---:|---:|
| Desk rebuild | 261.390 | 51.275 | 51.845 | 50.115 |
| Self-hosted Hoon | — | 2.559 | 2.594 | 2.554 |
| Lull | — | 1.433 | 1.436 | 1.401 |
| Zuse | — | 1.063 | 1.082 | 1.091 |

The two full-compiler series differ in the size and direction of the Hoon and Zuse changes. Lull takes slightly less time in each. The two same-core desk trials for each review build span 50.66–51.89 / 50.08–53.61 / 48.38–51.85 seconds in preceding, primitive and union order.

| Allocated noun cells | Preceding review | Primitive molds | Union molds | Primitive change | Union change |
|---|---:|---:|---:|---:|---:|
| Desk rebuild | 1,393,577,753 | 1,389,346,996 | 1,357,816,661 | -4,230,757 | -31,530,335 |
| Self-hosted Hoon | 63,301,829 | 63,151,307 | 63,128,019 | -150,522 | -23,288 |
| Lull | 37,824,279 | 37,584,661 | 37,181,815 | -239,618 | -402,846 |
| Zuse | 28,396,585 | 28,405,112 | 28,379,233 | +8,527 | -25,879 |

The two changes together save 35,761,092 cell allocations (2.57%) in the desk rebuild. Across the three review builds in order, median desk peak RSS is 348.08, 348.47, 347.92 MiB. After the source-inference and compilation workloads, combined king and worker PSS is 130.38, 129.43, 130.15 MiB on the 32-bit loom and 239.59, 239.43, 239.89 MiB on the 64-bit loom. After the captured expansion workloads, the corresponding PSS readings are 105.74, 104.37, 108.83 MiB and 146.21, 145.97, 152.66 MiB.

**Validation.** In the desk and three compiler windows, all 387,884 complete expressions returned by the final mold jet agree with the interpreted arm. They include 18,536 union expansions, of which 17,482 occur during the desk rebuild. The three compiler windows give the same counts on both widths. Ten native suites pass on each width. A common corpus of 750 generated inputs, including nested unions, overlaps, decorations, deep axes and size limits, produces byte-identical complete Hoon products and identical native admission decisions on both widths (326 handled, 424 fallback). Live tests additionally compare public expansion across tuple and alternative limits, and exercise the generated gates with accepted and rejected values. The bootstrap core, 155 replay event products and six compiler records match develop across 34,718,861,096 canonical bytes per width. Develop resumes the final runtime’s checkpoint at event 241 and completes event 249.

<a id="change-2e8563c027"></a>

### Ship names in Groups JSON

Vere applies the kernel’s ship-number permutation, looks up its three-letter syllables in the existing tables and writes them directly into the final cord. A galaxy fits in one noun word. Larger names use one output slab sized for the syllables and separators. The same loop handles values beyond the 128-bit comet range and also serves `+scow %p` through its existing cord-to-tape conversion. [2e8563c027](https://github.com/yapishu/vere/commit/2e8563c027af2b52f88ceaf112972d995a16c935) · [Kernel rendering rule](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L5513-L5533)

The Groups ship-list encoder walks a set and wraps each formatted name in a JSON string. The benchmark runs that gate body over generated sets inside Kelvin 135 fake ships. The JSON-text rows include `+en:json:html`. Each column is the median of 11 measured rounds after one warmup. Builds rotate order on a fixed core. The digest covers the entire result outside the timer. [Groups encoder](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/groups-json.hoon#L560-L562)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| 32 planets, JSON noun | 0.248 | 0.182 | 0.009 | 0.184 | 0.010 |
| 4,096 planets, JSON noun | 28.217 | 19.977 | 0.587 | 19.509 | 0.564 |
| 512 moons, JSON noun | 5.543 | 3.861 | 0.096 | 3.771 | 0.088 |
| 512 comets, JSON text | 9.844 | 6.880 | 0.100 | 6.542 | 0.128 |
| 512 fresh planets, JSON text | 3.537 | 2.496 | 0.103 | 2.434 | 0.095 |
| Build the 512-planet set and emit JSON text | 3.928 | 2.644 | 0.262 | 2.553 | 0.227 |

The preceding review is [f3f97fb029](https://github.com/yapishu/vere/commit/f3f97fb029f874f3db84373006f5d650f1aa0e0b). The fresh rows use 512 distinct IDs per round and produce a different digest in each round. Alternating the two paths within one ship confirms 512 renderer calls per timed fresh set. Across nine pairs the median worker CPU reduction is 96.0% for JSON text and 89.6% including set construction. For 4,096 planets, a separate allocation counter records 1,937,466 noun cells on the preceding path and 32,784 with direct rendering.

Across the app measurements, median combined king and worker PSS is 128.75 → 127.03 MiB on the 32-bit loom and 163.95 → 160.27 MiB on the 64-bit loom. In a separate cold replay the profiler observes 389 `+scot %p` calls taking 2.2 ms across 62.1 seconds of event evaluation. Four uninstrumented cold replays per review revision exchange physical cores. Median wall time is 78.50 → 78.84 s and peak RSS is 815.75 → 815.64 MiB. Other qualification jobs run concurrently.

Ten native suites pass on each loom width. Both widths and the emulated AArch64 runtime agree with `urbit-ob` 5.0.1 on 71,724 names, covering every galaxy and star, byte boundaries, and inputs up to 4,097 bits. An isolated big-endian build of the renderer agrees on the same corpus with both noun-word widths. Complete live products match develop for cords, tapes, JSON nouns and JSON text. The bootstrap core, 155 replay event products and six compiler records agree with develop across 34,718,861,096 canonical bytes per width. Develop resumes the candidate checkpoint at event 241 and completes event 249. [Independent name formatter](https://github.com/urbit/urbit-ob/blob/123ad9444711f5f5dd5da4df6b4b14de715c2231/src/internal/co.js#L423-L456)

<a id="change-20831563ab"></a>

### Text atoms in request paths

`+scot %t` validates and measures the atom, then writes the escaped text directly into one cord. This fuses the character decoding and escaping steps that otherwise build intermediate nouns. The jet preserves Hoon’s shortest encodings through 21 bits, including surrogate values, and delegates unsupported input to the Hoon arm. Repeated heap atoms share their result through the current evaluation road’s temporary memo table. The key includes the entire input. [20831563ab](https://github.com/yapishu/vere/commit/20831563ab699efa87961ac68555335895e5633f) · [Kernel text escapes](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L4465-L4495) · [Character decoding](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L4334-L4367) · [Stream fusion](https://www.cs.tufts.edu/~nr/cs257/archive/duncan-coutts/stream-fusion.pdf)

Metagrab encodes a URL into the wire on a GET request card. Steward puts a job ID and a ship name in its retry wire. The benchmark runs those constructions on generated inputs in Kelvin 135 fake ships. Each measurement ends when the complete noun is available, before any HTTP request. The entries are medians of 11 rounds after one warmup, with builds rotating order on a fixed core and complete products hashed outside the timer. [Preceding review ee66e6c61e](https://github.com/yapishu/vere/commit/ee66e6c61e3b470a007c6e2ab872794e1b6de185) · [Metagrab request cards](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/metagrab.hoon#L113-L120) · [Steward retry wire](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/steward.hoon#L978)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| Build GET cards for 256 fresh URLs | 78.143 | 43.909 | 0.414 | 44.863 | 0.406 |
| Construct the 256 URLs and their GET cards | 78.102 | 45.040 | 0.526 | 44.751 | 0.526 |
| Build 256 retry wires | 16.225 | 9.380 | 0.107 | 10.360 | 0.114 |
| Build 256 retry wires with multibyte IDs | 18.957 | 10.598 | 0.117 | 10.745 | 0.145 |
| Render 256 URLs as Hoon tapes | 72.783 | 41.547 | 0.227 | 41.152 | 0.287 |
| Format 256 unsigned decimal atoms | 0.054 | 0.038 | 0.036 | 0.037 | 0.038 |

Each fresh batch produces a different digest. Alternating the Hoon and native paths within one worker confirms 256 text renders per batch. Median noun-cell allocations fall from 1,964,912 to 15,431 for the request cards. In a separate 32-bit ship, encoding and decoding the 256 URLs together takes 74.08 → 32.38 ms. Reading the URL back uses the existing `+slav %t` parser. [Metagrab response handling](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/metagrab.hoon#L453-L460)

On the 32-bit loom, rendering the same previously formatted 1,344-byte URL 128 times takes 128 → 39 µs. Rendering 256 values in rotation from eight previously formatted strings takes 159 → 70 µs. Building 4,096 fresh request cards takes 730.0 → 6.2 ms. Median combined king and worker PSS across the large-batch series is 138.0 → 129.3 MiB. Across the 256-item measurements it is 122.8 → 122.7 MiB on the 32-bit loom and 160.0 → 159.8 MiB on the 64-bit loom.

The fake ship’s recorded HTTP-server `%born` event (241) formats 72 text atoms totaling 2,713 bytes. Median worker CPU for the entire event is 8.60 → 2.69 ms in 12 paired checkpoint replays, using one instrumented binary on alternating cores. Running both paths successively on one core, reversing their order each round, gives 7.60 → 2.12 ms across 16 pairs. Events 242–249 make zero calls. In four separate uninstrumented cold replays through event 143 per revision, median wall time is 73.22 → 73.47 s and peak RSS is 815.79 → 815.63 MiB. Other qualification jobs run concurrently.

Ten native suites pass on each loom width. Live results match develop and an independent model on all 65,536 atoms up to two bytes, including 54,109 rejected inputs. Both widths and an emulated AArch64 runtime pass 2,181,634 renderer cases spanning all 21-bit code points. Isolated big-endian renderers pass the same cases with both noun-word widths. Eighteen unequal pairs of text atoms with colliding mugs return distinct correct spellings on both looms. The bootstrap core, 155 replay event products and six compiler records match develop across 34,718,861,096 canonical bytes per width. Develop resumes the candidate checkpoint at event 241 and completes event 249.

<a id="change-8a0e14cd39"></a>

### Reading text from reply wires and search paths

`+slaw %t` recognizes the two-tilde prefix, measures the decoded text and writes one exactly sized atom. It accepts Hoon’s literal characters, escaped punctuation and hex values through 21 bits, including uppercase hex and leading zeros. Wider hex atoms and numeric line continuations go through the kernel parser. A lowercase initial selects Hoon’s symbol grammar and can immediately produce an empty unit for a text query. The parser keeps the ordinary evaluation path for other coin grammars, whose semantic actions can bail. The result depends only on the input and requires no memo table. [8a0e14cd39](https://github.com/yapishu/vere/commit/8a0e14cd39064a2ed73462580e6f4499ba16fbbf) · [Text grammar](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L5377-L5388) · [Coin dispatch](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L5767-L5777) · [Related work on specializing parser combinators](https://mpickering.github.io/papers/parsley-icfp.pdf)

The reply benchmark evaluates Metagrab’s URL and header decoding expressions and extracts the method from each wire. The search benchmark evaluates the Channels expression that accepts either escaped text or a raw search term. The timed work is path handling inside a Kelvin 135 fake ship. Product digests cover every returned field. Each column uses one warmup followed by 11 measured rounds on a fixed core, rotating build order. The source-URL row uses nine measured rounds and 58 distinct HTTP(S) URL literals from Hoon files in the Tlon desks, spanning 23 hosts. [Preceding review 25feb6cb09](https://github.com/yapishu/vere/commit/25feb6cb09d8a875730e09701c44eece23425c60) · [Metagrab reply handler](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/metagrab.hoon#L453-L461) · [Channels search](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/channels.hoon#L2873-L2890) · [Tlon desk source](https://github.com/tloncorp/tlon-apps/tree/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| Read reply fields for 256 fresh URLs | 94.377 | 42.818 | 6.692 | 39.803 | 6.720 |
| Construct 256 URLs and wires, then read reply fields | 179.324 | 40.318 | 7.319 | 43.094 | 7.773 |
| Read reply fields for the 58 source URLs | 11.869 | 5.783 | 2.111 | 5.433 | 1.835 |
| Encode and decode 256 URLs | 150.450 | 34.522 | 0.377 | 34.653 | 0.404 |
| Normalize 256 escaped and 256 raw search terms | 37.771 | 18.489 | 0.133 | 18.830 | 0.159 |
| Decode headers alone for 256 wires | 13.497 | 6.198 | 6.548 | 6.550 | 6.733 |

Every fresh batch produces a distinct digest. Alternating native and Hoon parsing inside one worker measures the same 256 text parses per batch. Median cell allocations for the URL, headers and method fall from 1,759,035 to 244,252. Header decoding alone makes zero text-parser calls and allocates 241,691 cells on both paths. Median combined king and worker PSS across the 256-item application series is 127.2 → 124.4 MiB on the 32-bit loom and 163.0 → 157.2 MiB on the 64-bit loom.

The cold replay and Dojo checkpoint log zero `+slaw %t` calls during the 155 recorded event evaluations. Across four uninstrumented cold replays through event 143 per revision, median wall time is 75.47 → 76.31 s and peak RSS is 815.69 → 815.70 MiB. Builds exchange cores each trial. Other qualification jobs run concurrently.

Both loom widths match develop on all 65,536 input atoms up to two bytes and all 65,536 suffix atoms appended to the text prefix. An independent decoder agrees on every prefixed result and 313 additional inputs covering multiword hex escapes, numeric line continuations and invalid syntax. A separate 35-input comparison preserves all 26 empty units, five successful parses and four evaluation errors. The complete native parser agrees with a scalar model in 2,113,706 comparisons on both x86-64 loom widths and emulated AArch64. Isolated big-endian builds pass the same corpus on both noun-word widths. Ten native suites pass on each width. The bootstrap core, 155 replay event products and six compiler records match develop across 34,718,861,096 canonical bytes per width. Develop reopens the candidate checkpoint at event 241 and reaches event 249.

<a id="change-b1e57a4e9f"></a>

### Packing power-of-two digit folds

A left fold of the form `digit + radix × accumulator` concatenates fixed-width bit fields when the radix is a power of two and every digit fits. Vere executes the first reduction normally. It checks the reducer’s Nock formula, the two gate constructors and their resolved, trusted add and multiply arms before it packs the remaining digits into one atom. A changed library, an effectful reducer or an oversized digit follows the usual gate path. The first accumulator may be nonzero. The result requires no cache. [b1e57a4e9f](https://github.com/yapishu/vere/commit/b1e57a4e9ff5840c7ab877d2757e53f7518d1700) · [Hoon’s `+bass` fold](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L4839-L4846) · [Base-32 parser](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L5429-L5433) · [GMP radix conversion](https://gmplib.org/manual/Radix-to-Binary)

Metagrab reads a request’s serialized headers from its reply wire with `+rush` and `+nuck:so`. The fresh batch encodes 256 two-field header lists with a different request ID per wire and per trial. Encoding occurs before timing. Each batch produces a distinct digest across trials. The fixed batch uses an `accept` header. The timings cover path handling inside a Kelvin 135 fake ship. Five release builds take turns on the same core for one warmup and 11 measured rounds. The table gives median elapsed time in milliseconds. [Preceding review 9d387d4497](https://github.com/yapishu/vere/commit/9d387d4497059c531e3dea8c632202941bcea1bf) · [Metagrab reply handler](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/metagrab.hoon#L453-L461)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| Decode 256 fresh two-field header lists | 41.770 | 17.204 | 12.397 | 16.080 | 12.439 |
| Decode 256 fixed two-field header lists with distinct IDs | 37.569 | 15.751 | 11.341 | 14.629 | 11.580 |
| Read URL, headers and method from 256 reply wires | 85.297 | 6.768 | 5.928 | 6.532 | 5.733 |
| Decode 256 base-32 strings with varying digits | 9.394 | 3.277 | 2.520 | 3.199 | 2.450 |
| Parse 128 × 24 base-32 digits | 5.832 | 1.919 | 1.384 | 1.776 | 1.329 |
| Parse 48 × 128 base-32 digits | 10.779 | 3.586 | 2.208 | 3.338 | 2.195 |
| Parse 12 × 512 base-32 digits | 11.343 | 4.348 | 2.098 | 3.365 | 2.090 |
| Parse 3 × 2,048 base-32 digits | 13.162 | 6.583 | 2.158 | 4.012 | 2.065 |
| Parse 1 × 8,192 base-32 digits | 28.525 | 20.738 | 2.781 | 7.084 | 2.850 |
| Fold 8,192 previously decoded digits | 17.362 | 17.348 | 0.059 | 4.617 | 0.194 |
| Parse 256 dotted decimal coins | 33.892 | 17.409 | 17.582 | 16.219 | 17.926 |
| Parse the CSV library source | 8.917 | 5.331 | 5.581 | 5.605 | 6.308 |

A second test alternates the two implementations inside one worker, with one warmup and 11 measured pairs. The 256 two-field headers enter the packing path exactly 256 times. The CSV source and decimal coin controls make zero successful packing calls. Median worker CPU and allocated noun cells are measured inside the timed expression.

| Workload | 32-bit CPU, preceding → packed (ms) | 64-bit CPU, preceding → packed (ms) | 32-bit cells, preceding → packed |
|---|---:|---:|---:|
| 256 two-field header lists | 14.751 → 10.667 | 14.269 → 10.858 | 702,289 → 613,513 |
| 256 complete reply wires | 6.144 → 5.355 | 6.159 → 5.464 | 244,255 → 220,959 |
| 512 eight-digit base-32 strings | 2.924 → 2.546 | 3.064 → 2.728 | 176,716 → 160,844 |
| 512 thirty-two-digit base-32 strings | 9.790 → 6.691 | 9.444 → 6.953 | 545,356 → 468,044 |
| 256 dotted hexadecimal coins | 13.706 → 12.807 | 13.334 → 12.812 | 630,456 → 601,838 |
| 256 dotted decimal coins | 15.949 → 16.416 | 15.387 → 15.761 | 727,520 → 727,520 |
| Parse the CSV library source | 4.901 → 4.977 | 4.908 → 4.775 | 226,222 → 226,222 |

Median combined king and worker PSS across the release series is 167.68 → 167.17 MiB on the 32-bit loom and 172.42 → 172.41 MiB on the 64-bit loom. A count of the 138 cold replay event evaluations finds 3,989 packed folds across six events, including 3,274 in the event-16 desk rebuild. The 17 checkpoint events and the six separate compiler records make zero successful calls.

Four paired cold replays through event 143 after qualification take 65.00 → 64.75 s, with median peak RSS of 815.64 → 815.64 MiB. Builds exchange physical cores each round. Two other four-pair series under concurrent qualification workloads give 77.43 → 76.78 s and 86.67 → 96.98 s. Whole replay shows no consistent speedup.

Both loom widths reproduce develop’s canonical products for the bootstrap core, 155 replay events and six compiler records, totaling 34,718,861,096 bytes per width. Develop resumes the candidate’s event-241 checkpoint through event 249. An independent Python integer fold and jam encoder agree with develop and both optimized widths on 3,864 results across 23 radices, 14 lengths, four initial accumulators and three digit distributions. These include zeros, oversized digits and word-boundary crossings. An effectful eight-element fold logs eight messages on all three builds, and a late bail and an early success preserve their respective products. Ten native suites pass per loom width. The Nock compiler suite, including a library substitution behind the same reducer battery, also passes under emulated AArch64 on both widths.

<a id="change-1e1bdb5bed"></a>

### Grouping digits in arithmetic folds

For a reducer that computes `digit + radix × accumulator`, Vere can combine several digits in a machine word. The exact formula and the two trusted arithmetic arms are checked at the call site. In a non-power-of-two radix, a group with value `v` and length `k` updates the accumulator once as `acc × radix^k + v`. Short results fit in an unsigned long. Larger results use an in-place GMP accumulator. Repeated single-word multiplication still takes quadratic work in the number of digits for a growing non-power-of-two result. Oversized digits and improper lists return to ordinary evaluation. [Implementation 1e1bdb5bed](https://github.com/yapishu/vere/commit/1e1bdb5bed95dd6188d10d2a207dc12f23721c4b) · [GMP radix conversion](https://gmplib.org/manual/Radix-to-Binary)

The channel test builds a citation for each of the 10 posts and 89 replies in Tlon’s channel-post fixture. It runs the tag and path checks and parses each post ID and optional reply ID from the `where` path using the body of `+ref-to-pointer`. All 188 ID occurrences have 39 decimal digits. A separate Python reader constructs the expected 99 pointers from the fixture and checks the SHA-256 of their canonical jam against every build. [Channel fixture](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/packages/api/src/__tests__/fixtures/channelPosts.json) · [Channel citation reader](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/channel-utils.hoon#L1280-L1294)

The Notes and Metagrab workloads use the handler expressions from those desks in a Kelvin 135 fake ship. Each trial builds 256 fresh three-field Notes query lists or two-field HTTP header lists before timing, changing the IDs or sizes every round. Short values range from four to six digits. The 37-digit Notes case measures scale with generated values. Notes assigns sequential IDs. The dotted Notes inputs exercise its `+slaw` fallback. Timings cover the Nock expressions within a running ship. [Notes query reader](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/notes.hoon#L515-L540) · [Notes ID assignment](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/notes.hoon#L1834-L1838) · [Metagrab content length](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/metagrab.hoon#L160-L166)

Five release configurations take turns on the same physical core. The table gives median elapsed milliseconds after one warmup, with 15 measured rounds for the channel fixture, 11 for the application inputs and nine for the decimal length series. [Preceding review](https://github.com/yapishu/vere/commit/e5273f1def03d8f5e88665b10e2554201cfcfcce) · [Upstream develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
|---|---:|---:|---:|---:|---:|
| Resolve 99 channel citations | 7.335 | 2.678 | 1.473 | 2.576 | 1.511 |
| Look up and parse 256 HTTP content lengths | 2.261 | 1.017 | 0.934 | 1.062 | 0.973 |
| Read 256 short Notes query IDs | 2.154 | 0.909 | 0.820 | 0.954 | 0.873 |
| Read 256 long Notes query IDs | 9.561 | 3.510 | 1.961 | 3.331 | 2.056 |
| Read 256 dotted Notes query IDs | 1.291 | 0.620 | 0.618 | 0.645 | 0.654 |
| Parse 256 dotted decimals through the Hoon grammar | 32.772 | 15.395 | 14.608 | 15.296 | 14.555 |
| Parse the CSV library source | 7.819 | 4.402 | 4.409 | 4.731 | 4.703 |
| Parse 128 × 24 decimal digits | 3.125 | 1.139 | 0.693 | 1.068 | 0.715 |
| Parse 48 × 128 decimal digits | 5.843 | 2.102 | 0.935 | 1.999 | 0.943 |
| Parse 12 × 512 decimal digits | 6.136 | 2.490 | 0.859 | 2.120 | 0.860 |
| Parse 3 × 2,048 decimal digits | 7.461 | 3.885 | 0.843 | 2.407 | 0.857 |
| Parse one 8,192-digit decimal | 17.186 | 12.171 | 1.173 | 4.488 | 1.182 |
| Fold 8,192 already decoded decimal digits | 11.871 | 11.135 | 0.086 | 3.376 | 0.140 |

In a second experiment the same worker alternates the two implementations. The rows give median thread CPU time, successful grouped folds and allocated noun cells. The instrumentation records both implementations around the same timed expression.

| Workload | 32-bit CPU, preceding → grouped (ms) | 64-bit CPU, preceding → grouped (ms) | Grouped folds | 32-bit cells, preceding → grouped |
|---|---:|---:|---:|---:|
| 99 channel citations | 2.855 → 1.523 | 2.688 → 1.591 | 188 | 157,763 → 122,795 |
| 256 HTTP content lengths | 1.917 → 1.726 | 1.919 → 1.771 | 256 | 64,108 → 59,466 |
| 256 short Notes query IDs | 1.681 → 1.523 | 1.694 → 1.540 | 256 | 53,088 → 48,444 |
| 256 long Notes query IDs | 6.140 → 3.451 | 5.990 → 3.542 | 256 | 206,662 → 161,609 |
| 256 dotted Notes query IDs | 1.151 → 1.156 | 1.204 → 1.194 | 0 | 43,847 → 43,850 |
| 256 dotted decimals | 27.473 → 25.633 | 25.487 → 24.523 | 3,328 | 767,105 → 734,336 |
| CSV library source | 8.430 → 8.270 | 8.364 → 8.285 | 4 | 226,222 → 226,218 |

Median combined king and worker PSS across the application commands is 166.95 → 167.26 MiB on the 32-bit loom and 170.49 → 170.50 MiB on the 64-bit loom.

Four paired cold replays through event 143 after qualification take 65.10 → 65.02 s, with peak RSS of 816.05 → 815.96 MiB. The builds exchange physical cores between trials. A separate four-pair series during qualification takes 75.38 → 76.21 s. An instrumented cold replay counts 2,420 grouped folds in 11 events, including 1,627 in event 11 and 769 in event 16. Of those folds, 2,413 have at most three digits left after the ordinary first reduction. The 17 checkpoint events use the new conversion six times.

Both loom widths match develop’s bootstrap core, all 155 replay event products and six compiler records by canonical jam length and SHA-256, totaling 34,718,861,096 bytes per width. Develop reopens the candidate’s event-241 checkpoint and replays through event 249. An independent Python integer fold and jam encoder match develop and both loom widths on 21,560 results across 35 radices, 22 lengths, seven starting accumulators and four digit distributions. Coverage includes maximal digits, late oversized digits and 32- and 64-bit promotion boundaries. A reducer that emits a message on every call emits exactly eight messages on all three builds, with matching products for the late bail and early success cases. Ten native suites pass per loom width. Both widths also pass the 17,815-case Nock compiler suite on emulated AArch64. The Windows x86-64 builds of the same suite pass under Wine on both widths, exercising 32-bit unsigned long arithmetic. An additional 1,008 Windows fold cases on each width check promotion and fallback on either side of the unsigned-long limit against ordinary multiplication and addition.

<a id="change-efe3344192"></a>

### Scanning mapped character parsers

When `+stir` repeats `+cook` over a literal character (`+just`), range (`+shim`) or byte set (`+mask`), Vere can scan the accepted prefix directly. It calls the mapping gate once per character in input order and invokes the reducer in reverse order. Only the last line and column of the prefix need a noun. The ordinary parser resumes at the first unconsumed character, including when a mapping gate changes jet registration. The inner driver must be trusted and its selection independent of the character sample. This applies the parser-fusion idea from *flap* to existing Nock gates. [Implementation efe3344192](https://github.com/yapishu/vere/commit/efe3344192f155125b44ccac2beba9cb481f1a53) · [Yallop, Xie and Krishnaswami, *flap*](https://arxiv.org/abs/2304.05276)

The citation workload resolves 10 posts and 89 replies through the body of Tlon’s channel citation reader. Their paths contain 188 occurrences of 39-digit IDs. The expected 99 pointers are constructed independently from the public fixture and matched by canonical jam digest. The Notes and HTTP tests prepare 256 fresh inputs per trial. The long Notes IDs are generated 37-digit values. Five release configurations take turns on one physical core in a running Kelvin 135 fake ship. The table gives median elapsed milliseconds after one warmup, over 15 citation trials, 11 application trials and nine decimal-parser trials. [Upstream develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Preceding review](https://github.com/yapishu/vere/commit/84f5b383a4529b3daa6648c5b95a099933e99188) · [Channel citation reader](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/channel-utils.hoon#L1280-L1294) · [Channel fixture](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/packages/api/src/__tests__/fixtures/channelPosts.json)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
| --- | ---: | ---: | ---: | ---: | ---: |
| Resolve 99 channel citations | 7.314 | 1.484 | 0.904 | 1.517 | 0.944 |
| Read 256 HTTP content lengths | 2.271 | 0.929 | 0.851 | 0.966 | 0.889 |
| Read 256 short Notes IDs | 2.156 | 0.826 | 0.755 | 0.858 | 0.792 |
| Read 256 long Notes IDs | 9.623 | 1.962 | 1.223 | 2.015 | 1.263 |
| Read 256 dotted Notes IDs | 1.287 | 0.618 | 0.654 | 0.654 | 0.688 |
| Parse 256 dotted decimals through the grammar | 33.005 | 14.890 | 14.603 | 14.481 | 14.739 |
| Parse the CSV library source | 7.863 | 4.579 | 4.470 | 4.759 | 4.752 |
| Parse 128 × 24 decimal digits | 3.132 | 0.699 | 0.461 | 0.714 | 0.477 |
| Parse 48 × 128 decimal digits | 5.782 | 0.939 | 0.440 | 0.943 | 0.449 |
| Parse one 8,192-digit decimal | 19.023 | 1.156 | 0.503 | 1.200 | 0.533 |
| Collect 8,192 decoded digits | 5.081 | 1.028 | 0.382 | 1.035 | 0.421 |
| Collect 8,192 unmapped characters | 0.622 | 0.032 | 0.033 | 0.106 | 0.112 |
| Fold 8,192 decoded digits | 12.028 | 0.086 | 0.085 | 0.133 | 0.130 |

A separate worker alternates the two implementations for each input. The table gives median thread CPU time, successful mapped runs and noun cells allocated in the timed expression. Scanning removes 71,064 of the 122,795 cells for the citation batch (57.9%). Dotted Notes IDs take the desk’s `+slaw` path. That batch records zero mapped runs and takes 5.2–5.8% longer on the two release builds. The CSV source parse also records zero mapped runs.

| Workload | 32-bit worker CPU (ms) | 64-bit worker CPU (ms) | Matched runs | 32-bit cells |
| --- | ---: | ---: | ---: | ---: |
| Resolve 99 channel citations | 2.513 → 1.614 | 2.795 → 1.858 | 188 | 122,795 → 51,731 |
| Read 256 HTTP content lengths | 1.735 → 1.606 | 1.859 → 1.755 | 256 | 59,467 → 48,648 |
| Read 256 short Notes IDs | 1.443 → 1.354 | 1.573 → 1.491 | 256 | 48,447 → 37,626 |
| Read 256 long Notes IDs | 3.355 → 2.282 | 3.656 → 2.397 | 256 | 161,606 → 69,961 |
| Read 256 dotted Notes IDs | 1.141 → 1.231 | 1.249 → 1.314 | 0 | 43,847 → 43,850 |
| Parse 256 dotted decimals through the grammar | 24.669 → 25.018 | 25.194 → 25.099 | 0 | 734,337 → 734,336 |
| Parse the CSV library source | 8.071 → 8.103 | 8.667 → 8.640 | 0 | 226,218 → 226,218 |
| Parse one 8,192-digit decimal | 2.145 → 1.005 | 2.180 → 1.043 | 1 | 106,655 → 24,747 |
| Collect 8,192 decoded digits | 1.844 → 0.803 | 1.829 → 0.819 | 1 | 106,554 → 24,646 |

Median combined king and worker PSS across the application commands is 166.89 → 166.91 MiB on the 32-bit loom and 170.48 → 170.50 MiB on the 64-bit loom. Four paired cold replays through event 143 take 65.10 → 65.12 s with peak RSS of 815.94 → 816.12 MiB. The builds exchange physical cores between trials. During qualification, a separate four-pair series takes 83.53 → 85.12 s. The cold replay uses the scan for 521 characters across 306 runs in eight events. The 17 checkpoint events and six compiler records use it zero times.

Both loom widths match develop’s canonical lengths and SHA-256 for the bootstrap core, all 155 replay products and six compiler records, totaling 34,718,861,096 bytes per width. Develop reopens the candidate’s event-241 checkpoint and replays through event 249. A differential run covering 27,648 combinations matches develop byte for byte, including 21,798 products, 5,850 failures and 51,730 log messages in order. An independent Python parser and jam encoder also match all three builds on 1,152 complete parse results, including the furthest position and unconsumed input. A focused regression exercises a mapping gate that installs a competing jet after its first character. Ten native suites pass per loom width, and both widths pass the jets suite on emulated AArch64.

<a id="change-185b68afdf"></a>

### Packing byte tapes into atoms

The byte form of `+rap` backs Hoon’s `+crip`. Vere reads byte-sized list heads into a 256-byte buffer while skipping zero atoms, which contribute zero bytes to `+rap`. For longer tapes it collects chunks on the road stack and copies them into one exactly sized atom. Temporary packing storage is bounded by 256 KiB and the free space on the road. If a wider item appears or the tape exceeds the bound, ordinary assembly uses the measured prefix length. [Implementation 185b68afdf](https://github.com/yapishu/vere/commit/185b68afdf84064c15407afa8fc1472f4fca9826)

Five release configurations take turns on one physical core in a running Kelvin 135 fake ship. Each cell gives median milliseconds for 15 trials after one warmup. The ship reads its own Lull source. The first four workloads start from prepared tapes. The JSON workload calls `tape:enjs:format` on every line and checks all returned string nouns against the original line atoms. The extraction workload starts from the Tlon web and editor index pages, the Notes AsyncAPI page and the Notes share page. It makes fresh tapes and runs Metagrab’s head and title extraction. All five configurations return identical canonical jam digests on all six workloads. [Upstream develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Preceding review](https://github.com/yapishu/vere/commit/5bb86c17351305dfcacd450ae5111bf23a84cb17) · [Tlon’s extractor](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/de-html.hoon#L202-L228)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
| --- | ---: | ---: | ---: | ---: | ---: |
| Pack the 164,363-byte Lull source tape | 2.608 | 2.437 | 1.239 | 4.844 | 2.360 |
| Pack 4,841 source lines individually | 2.728 | 2.050 | 1.841 | 3.479 | 3.231 |
| Build 4,841 JSON string nouns from line tapes | 3.119 | 2.328 | 2.121 | 3.727 | 3.488 |
| Pack the four HTML tapes | 0.057 | 0.053 | 0.040 | 0.162 | 0.139 |
| Extract HTML heads and titles | 0.148 | 0.119 | 0.115 | 0.156 | 0.151 |
| Join 4,841 source lines already stored as atoms | 0.155 | 0.092 | 0.091 | 0.119 | 0.117 |

Packing the four document tapes takes 14.2–24.5% less time. In the complete head-and-title extraction, packing accounts for seven conversions and the gain is 3.2–3.4%.

A separate worker runs each input through both implementations with the same heap, alternates which runs first, and verifies the two complete results. The table gives median thread CPU time across 23 pairs after one warmup pair. The last two columns count successful tape conversions inside each expression. The mixed-atom join takes the ordinary assembly path.

| Workload | 32-bit worker CPU (ms) | 64-bit worker CPU (ms) | Tapes packed | Bytes packed |
| --- | ---: | ---: | ---: | ---: |
| Pack the 164,363-byte Lull source tape | 2.462 → 1.199 | 4.868 → 2.460 | 1 | 164,363 |
| Pack 4,841 source lines individually | 1.992 → 1.792 | 3.461 → 3.267 | 4,841 | 159,522 |
| Build 4,841 JSON string nouns from line tapes | 2.180 → 2.090 | 3.747 → 3.652 | 4,841 | 159,522 |
| Pack the four HTML tapes | 0.050 → 0.038 | 0.162 → 0.136 | 4 | 6,745 |
| Extract HTML heads and titles | 0.118 → 0.113 | 0.157 → 0.152 | 7 | 3,216 |
| Join 4,841 source lines already stored as atoms | 0.094 → 0.095 | 0.123 → 0.124 | 0 | 0 |

A native comparison alternates the two functions on the same lists. Packing 262,144 nonzero bytes takes 44.4–47.5% less time. At 262,145 bytes, general assembly takes 1.4–2.2% longer. At 524,288 bytes the cost is 0.5–3.5%. A wider final atom after 262,144 byte heads costs 1.6–2.4%. These figures are medians of 24 pairs on each loom width.

Cold replay through event 143 packs 470,282 tapes totaling 2,435,886 bytes across 28 events. The 17 checkpoint events pack 370 tapes totaling 785 bytes. Four paired cold replays exchange physical cores between trials and take 64.91 → 65.00 s with peak RSS of 816.06 → 816.03 MiB. The overlapping qualification run measures 80.92 → 77.98 s. Combined king and worker PSS across the live workloads is 177.23 → 176.97 MiB on the 32-bit loom and 194.69 → 194.68 MiB on the 64-bit loom.

Both loom widths match develop’s canonical lengths and SHA-256 for the bootstrap core, all 155 replay products and six compiler records, totaling 34,718,861,096 bytes per width. Develop reopens the candidate’s event-241 checkpoint and replays through event 249. A separate byte-assembly oracle checks 655 cases, including zero atoms, mixed widths, improper lists, chunk boundaries, constrained roads and inputs up to 300,000 items. It passes on develop and both candidate loom widths on x86-64, and on both candidate widths on emulated AArch64. Ten native suites pass per loom width. The jets suite also passes on emulated AArch64.

<a id="change-25f84fd0f1"></a>

### Comparing path prefixes in Clay reads

Clay looks for paths under a directory by comparing a query with a prefix of each stored path. In `+skim`, Vere runs the first predicate normally. When the Nock formula compares a fixed noun with `(scag count field)` and the resolved constructor and jet confirm the native `+scag`, Vere compares each remaining row directly. It reads the full spine requested by `+scag` even after a mismatch and uses ordinary evaluation for malformed or unsupported inputs. The optimization holds no values between filters. The producer–consumer fusion draws on Gill, Launchbury and Peyton Jones. [Implementation 25f84fd0f1](https://github.com/yapishu/vere/commit/25f84fd0f1c44efd911f93ba1974cea913e37d3d) · [Clay directory listing](https://github.com/urbit/urbit/blob/e49726f2e324ad70c26f8cf36faa449012738183/pkg/arvo/sys/vane/clay.hoon#L4316-L4338) · [A short cut to deforestation](https://www.microsoft.com/en-us/research/publication/a-short-cut-to-deforestation/)

A Kelvin 135 fake ship runs each batch 16 times. The five release binaries take turns on one physical core. Each cell gives the median milliseconds after one warmup. The captured batch uses the original 854 query paths in order and reconstructs the map from its 647 path and lobe pairs. The three scry batches use revision 1 of the base desk. Every build returns the same canonical jam digest for every workload. [Upstream develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Preceding review](https://github.com/yapishu/vere/commit/e8dc66729c6427dc7260be604265a671a8db4319)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
| --- | ---: | ---: | ---: | ---: | ---: |
| 854 captured queries over 647 path and lobe pairs | 95.465 | 67.434 | 9.111 | 66.749 | 9.789 |
| 12 directory listings, `%cy` | 12.986 | 5.922 | 4.540 | 5.852 | 4.706 |
| 12 recursive path listings, `%ct` | 21.145 | 5.949 | 4.682 | 5.942 | 4.795 |
| 64 recursive hashes, `%cz` | 67.360 | 29.274 | 21.551 | 28.561 | 22.429 |

The following Dojo expressions reproduce the three complete scry batches. The timing covers the reads. The outer `shax` checks the product after timing.

```hoon
=swhere ^-  path  /~zod/base/1
=sdirs ^-  (list path)  ~[/ /sys /sys/vane /lib /gen /app /mar /sur /lib/hood /lib/strandio /sys/zuse /no-directory]
=sfiles (scag 64 .^((list path) %ct swhere))
(shax (jam ~>(%bout (turn sdirs |=(a=path .^(* %cy (weld swhere a)))))))
(shax (jam ~>(%bout (turn sdirs |=(a=path .^((list path) %ct (weld swhere a)))))))
(shax (jam ~>(%bout (turn sfiles |=(a=path .^(@ %cz (weld swhere a)))))))
```

Across the timed batches, median combined king and worker PSS measures 131.37 → 132.32 MiB on the 32-bit loom and 166.64 → 166.43 MiB on the 64-bit loom. Two ordinary 32-bit filters outside the specialization measure 1.730 → 1.753 ms for 4,096 three-item lists and 3.823 → 3.885 ms for one 80,000-item list. Four alternating runs per build measure 3.35 → 3.10 s for the recorded self-hosted Hoon command, 1.95 → 1.81 s for the Lull command and 68.05 → 68.60 s for cold replay through event 143. Peak cold replay RSS measures 816.03 → 815.72 MiB.

Both candidate loom widths match develop’s canonical lengths and SHA-256 for the bootstrap core, all 155 replay event products and four compiler records, totaling 34,238,910,561 bytes per width. Develop opens the candidate’s event-241 checkpoint and replays through event 249. Ten native suites pass on each loom width. The Nock compiler suite also passes on both loom widths on emulated AArch64. A substituted `+slag` jet, a malformed tail after a mismatching head, inputs shorter than the requested prefix, a zero count and both operand orders exercise the guarded path. A separate live check compares 128 count and query combinations over 256 rows with an ordinary `+murn` reference.

<a id="change-e5b8c42f9b"></a>

### Reusing edited cores in mapped gate calls

The `%fork` cases in `+wrap:ut` and `+take:ut` map a compiler arm over the branches of a union. Each call changes one field in the same lexical core. Vere recognizes the corresponding Nock 9 and 10 in an interpreted `+turn` gate and keeps one owned reference to the edited core for the duration of the map. The arm executes on every row through the normal kick site. When a result retains the core or an edited subtree, the next edit copies the shared path. This uses the runtime’s existing path-copying edit. [Implementation e5b8c42f9b](https://github.com/yapishu/vere/commit/e5b8c42f9b4e05c34567ddc260684afbf9889f8f) · [Compiler arms](https://github.com/urbit/urbit/blob/35f70d7ec50479f311d372a2d48e9824d8a84c38/pkg/arvo/sys/hoon.hoon#L10870-L10946) · [Driscoll et al., Making Data Structures Persistent](https://www.cs.cmu.edu/~sleator/papers/making-data-structures-persistent.pdf)

Five release binaries take turns on one physical core. Each cell gives median milliseconds across 15 measured rounds after one warmup in a Kelvin 135 fake ship. The compiler batch applies each arm to 15 unions 96 times, for 1,440 calls per batch. The inputs are reconstructed from lists of 8–37 types recorded during a desk rebuild and Lull compilation. The desk-path batch builds a union of singleton atom types from revision 1 of the base desk and applies the arm 48 times. All five builds agree on each product’s canonical jam digest. [Upstream develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Preceding review](https://github.com/yapishu/vere/commit/2dfe83ba2dbacd611924af432ae229c6fbbcf72e)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
| --- | ---: | ---: | ---: | ---: | ---: |
| Compiler unions, `+wrap` with `%lead` | 8.874 | 5.175 | 3.991 | 5.062 | 4.034 |
| Compiler unions, `+wrap` with `%zinc` | 8.826 | 5.246 | 3.977 | 5.123 | 4.046 |
| Compiler unions, `+take` with an identity gate | 13.533 | 7.138 | 5.944 | 6.901 | 5.962 |
| Desk-path union, `+wrap` with `%lead` | 8.752 | 3.103 | 2.259 | 3.171 | 2.348 |
| Desk-path union, `+fuse` control | 0.359 | 0.095 | 0.087 | 0.127 | 0.132 |
| 40,000 rows returning the whole edited core | 2.664 | 2.427 | 1.772 | 2.651 | 2.338 |
| 40,000 rows returning an edited subtree | 2.841 | 2.681 | 1.783 | 2.704 | 1.873 |
| 40,000 rows taking the remainder modulo seven | 3.899 | 1.878 | 1.878 | 2.097 | 1.861 |

The desk-path `+wrap` batch runs in the Dojo with these expressions. The outer hash checks the product after timing.

```hoon
=wpaths .^((list path) %ct /~zod/base/1)
=wk (turn wpaths |=(a=path ^-(type [%atom %t [~ (spat a)]])))
=wunion (fork wk)
=wrep (gulf 1 48)
(shax (jam ~>(%bout (turn wrep |=(n=@ud (~(wrap ut wunion) %lead))))))
```

A separate 32-bit run compares the preceding review, direct arm dispatch with a fresh core on each row, and dispatch with core reuse. Median times are 10.176 → 8.536 → 7.412 ms for `+wrap` and 13.943 → 12.507 → 11.618 ms for `+take` over 11 measured rounds. A cell counter around `u3i_edit` measures 147,621,404 → 143,476,757 path-copy allocations for the complete desk event, 6,469,218 → 6,273,586 for the Hoon compiler command and 4,370,328 → 4,306,485 for Lull.

Six alternating trials per build measure 3.30 → 3.27 s for the self-hosted Hoon compiler command and 1.94 → 1.93 s for Lull. Four paired replays of the complete desk event exchange physical cores between binaries and measure 52.27 → 51.70 s. Four paired cold replays through event 143 during qualification measure 80.64 → 80.55 s, with peak RSS of 815.97 → 816.09 MiB. Across the live batches, median combined king and worker PSS measures 153.62 → 152.99 MiB on the 32-bit loom and 199.62 → 199.63 MiB on the 64-bit loom.

Both loom widths match develop’s canonical lengths and SHA-256 for the bootstrap core, all 155 replay event products and four compiler records, totaling 34,238,910,561 bytes per width. Develop opens the candidate’s event-241 checkpoint and replays through event 249. Ten native suites pass on each loom width. The Nock compiler suite also passes on both widths on emulated AArch64. Focused cases check retained results, the order of observable effects before an improper tail, and switching between a native and an interpreted arm in the same map.

<a id="change-8fd3108da3"></a>

### Matching type expansions through shared subtrees

When `+repo:ut` opens a hold, the subject of the `+rest:ut` memo key already contains the type leg. Two such legs often share all but a short path through their cells. At each level, if one child is identical in both legs, only the opposite child needs checking. Reaching identical nouns within four edges proves equality without allocating an owning key. Branches with two distinct children, unequal leaves and longer paths continue through the existing unifying comparison. The memo table still checks the complete logical key, including the battery. Zhou and Have describe how shared subterms reduce the work of comparing tabled structures. [Implementation 8fd3108da3](https://github.com/yapishu/vere/commit/8fd3108da319f03b79aff2f6eb6052ad3cffd053) · [Earlier repeated-leg comparison](https://github.com/yapishu/vere/commit/23f8e099c2ce584c376c5648025683b6d46728ad) · [Efficient Tabling of Structured Data with Enhanced Hash-Consing](https://arxiv.org/abs/1210.1611)

During a Kelvin 135 desk rebuild, the 32-bit runtime makes 4,658,381 expansion lookups. Beyond direct key hits, 1,530,521 successful lookups compare distinct hold subjects whose legs are identical or have two identical children. Another 721,174 successful lookups have just one distinct child. The following diagnostic assigns the preceding or new comparison at random per lookup and times about one call in 32. Each timing cell gives median trial means in timestamp-counter ticks, including hits, misses, hashing and handoff of the memo key. Individual measurements are capped at 10,000 ticks to limit scheduler interruptions. The desk has two assignment seeds per width and each compiler has four. Separate runs select one comparison throughout the event to count allocated keys. Each owning key allocates three cells.

| Event | Keys, 32-bit | Keys, 64-bit | Ticks per lookup, 32-bit | Ticks per lookup, 64-bit |
| --- | ---: | ---: | ---: | ---: |
| Desk rebuild | 2,791,623 → 593,917 | 2,780,628 → 592,609 | 850 → 773 | 896 → 810 |
| Self-hosted Hoon | 367,314 → 47,922 | 367,877 → 48,138 | 728 → 641 | 1,092 → 975 |
| Lull | 118,294 → 23,167 | 118,039 → 23,021 | 866 → 755 | 1,524 → 1,393 |

Five release binaries run the same Dojo expressions on one physical core. Each cell gives median milliseconds over 15 rounds after a warmup. The prepared batch first opens 2,048 held types, then searches six independently constructed lists of those types for a present or absent face. The combined row times both the initial opens and the six searches. Every build returns the same canonical jam digest for each workload. [Upstream develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b) · [Preceding review](https://github.com/yapishu/vere/commit/c531dcaf998c44d34beea53ae1c60b0fdf2e7442)

| Workload (ms) | Develop 32-bit | Preceding 32-bit | This change 32-bit | Preceding 64-bit | This change 64-bit |
| --- | ---: | ---: | ---: | ---: | ---: |
| 12,288 prepared field lookups, present name | 21.598 | 3.688 | 3.279 | 4.784 | 4.213 |
| 12,288 prepared field lookups, absent name | 20.629 | 3.356 | 3.063 | 4.575 | 4.124 |
| 12,288 prepared type expansions | 4.861 | 2.918 | 2.884 | 4.245 | 3.962 |
| 2,048 opens and 12,288 field lookups | 26.150 | 4.597 | 4.540 | 6.083 | 6.028 |
| 2,048 field lookups from cold holds | 7.533 | 2.715 | 2.745 | 3.089 | 2.993 |
| 2,048 field lookups on direct faces | 1.528 | 0.305 | 0.299 | 0.383 | 0.364 |

A second comparison switches the lookup implementation before the timed expression in one 32-bit ship. Across 12 measured rounds, successful field searches take 3.725 → 3.250 ms and unsuccessful searches take 3.595 → 3.210 ms. The prepared field lookup runs in a Kelvin 135 fake ship with these Dojo expressions. The warmup inside `hrun` checks the number of opened types before timing.

```hoon
=wids (gulf 1 2.048)
=wfield (ream '+2')
=wtypes (turn wids |=(i=@ud ^-(type [%face %target [%atom %ud ~ i]])))
=wread (turn wtypes |=(a=type ^-(type [%hold [%cell a %noun] wfield])))
=wfind |=  xs=(list type)  (turn xs |=(a=type (~(fond ut a) %read [%target ~])))
=hids (gulf 1 6)
=hbuild |=  b=@ud  (turn wids |=(i=@ud ^-(type [%hold [%cell [%face %target [%atom %ud ~ (sub (add i b) b)]] %noun] wfield])))
=hsets (turn hids hbuild)
=hopen |=  xs=(list type)  (turn xs |=(a=type ~(repo ut a)))
=hrun |=  sets=(list (list type))  ?>(=(2.048 (lent (hopen wread))) ~>(%bout (turn sets wfind)))
(shax (jam (hrun hsets)))
```

Whole Hoon and Lull compiler commands measure 4.98 → 4.97 s and 2.90 → 2.91 s over six alternating trials per build on efficiency cores. Four desk rebuilds per build rotate across performance cores and measure 52.08 → 52.18 s. Four paired cold replays through event 143 measure 74.21 → 73.42 s, with peak RSS of 816.34 → 815.67 MiB. Median combined king and worker PSS over the live commands is 132.30 → 131.41 MiB on the 32-bit loom and 170.87 → 170.25 MiB on the 64-bit loom.

Both loom widths match develop’s canonical lengths and SHA-256 hashes for the bootstrap core, all 155 replay products and four compiler records, totaling 34,238,910,561 bytes per width. Develop reopens the candidate’s event-241 checkpoint and replays through event 249. Ten native suites pass on each width, and the jets suite passes on both widths on emulated AArch64. Focused tests put distinct legs with the same full key mug on alternating left and right edges, including paths longer than four edges.

<a id="change-4bd5eee711"></a>

### Reading the mug before walking a noun

Indirect nouns store their 31-bit hash, or mug, in the noun header. In a recorded Kelvin 135 desk rebuild, 214,526,981 of 270,364,127 calls to `u3r_mug` find the mug there. Self-hosted Hoon compilation has 7,875,814 hits in 9,996,613 calls. The reader returns a cached mug immediately, hashes atoms directly and prepares the traversal stack only for an uncached cell. A forwarding header redirects the reader to the copy. [Implementation 4bd5eee711](https://github.com/yapishu/vere/commit/4bd5eee7117e0acc8e5cea30f0e62d8894b73b14)

The live fixtures run on independent copies of the same fake ~zod checkpoint. The five ships take turns on one physical core, with the run order rotating each round. Each table cell gives a median in milliseconds across 12 rounds after one warmup. Each row compares the SHA-256 of the jammed Dojo result across all five ships in every round. Preparation hashes the shared path and type fixtures before measurement. The two path batches each repeat their operation 24 times. The type sort runs once. [Preceding review implementation](https://github.com/yapishu/vere/commit/8fd3108da319f03b79aff2f6eb6052ad3cffd053)

| Live Dojo workload | Develop (32) | Review (32) | This change (32) | Review (64) | This change (64) |
|---|---:|---:|---:|---:|---:|
| Sort the 540 base-desk paths with `+gor` | 2.860 | 2.864 | 2.362 | 2.788 | 2.398 |
| Sort 4,096 type keys with `+gor` | 1.395 | 1.422 | 1.179 | 1.655 | 1.428 |
| Read the mugs of the 540 paths | 0.222 | 0.160 | 0.133 | 0.169 | 0.139 |
| Hash 4,096 fresh pairs | 0.241 | 0.208 | 0.199 | 0.395 | 0.363 |
| Hash a freshly built nested list | 4.034 | 2.954 | 3.045 | 5.158 | 4.199 |
| Build the nested list | 2.252 | 0.503 | 0.527 | 1.284 | 1.218 |
| Build and hash the nested list | 6.333 | 3.471 | 3.577 | 6.153 | 5.510 |

Repeating the two review builds per width on a second core gives 19.2% and 14.5% less time for the path sort on 32 and 64 bits, respectively. Building and hashing the fresh nested list takes 4.2% more time on 32 bits and 6.9% less on 64 bits.

The path sort uses these Dojo expressions.

```hoon
=hz .^((list path) %ct /~zod/base/1)
=hreps (gulf 1 24)
=esort |=  xs=(list *)  ~>(%bout (turn hreps |=(i=@ud (sort xs gor))))
(shax (jam (esort hz)))
```

The nested list contains 24 batches of 4,096 freshly allocated pairs over shared types. For the hash-only measurement, the list is constructed as the argument to a gate and only the gate body is timed. For the construction measurement, the completed list is hashed outside the timed gate. The combined measurement times both operations.

| Complete 32-bit command | Pairs | Preceding review (s) | This change (s) | Peak RSS, review / change (MiB) |
|---|---:|---:|---:|---:|
| Self-hosted Hoon | 6 | 3.02 | 3.12 | 218.1 / 217.8 |
| Lull compiler | 6 | 1.83 | 1.85 | 231.7 / 231.5 |
| Desk rebuild at event 16 | 4 | 57.28 | 56.44 | 348.3 / 348.0 |
| Cold replay through event 143 | 4 | 75.00 | 74.22 | 816.0 / 815.7 |

The compiler commands alternate on one core per workload. The desk and cold replay pairs rotate builds across two cores per workload. The timings include process startup. In a second compiler series with 12 alternating pairs, self-hosted Hoon takes 3.04 → 3.07 s and Lull takes 1.84 → 1.83 s. Median combined king and worker PSS during the live commands is 141.3 → 141.2 MiB on the 32-bit loom and 191.0 → 190.4 MiB on the 64-bit loom.

Both loom widths match develop’s canonical lengths and SHA-256 for the bootstrap core, 155 replay products and four compiler records, totaling 34,238,910,561 bytes per width. Develop reopens the 32-bit candidate checkpoint at event 241 and replays through 249. Ten native suites pass on each width. The retrieve suite also passes on emulated AArch64 with both loom widths, including forwarded roots and children.

<a id="change-6f32a9df58"></a>

### Computing mug-order sort keys once per element

`+gor` orders nouns by their 31-bit mug. `+mor` orders them by the mug of that mug. Both break ties with structural noun order (`+dor`). When gate preparation verifies either jet, `+sort` computes the key once per element and sends the records through its existing merge sort. Different keys compare as integers. Equal keys use the complete structural comparison. For a list of length *n*, the scratch array occupies at most 3*n* noun words, the same bound as the generic sort. [Implementation 6f32a9df58](https://github.com/yapishu/vere/commit/6f32a9df58763aa0ff20d7ec19d43ff4a2bb99de) · [Kuhrt et al., *Adaptive sorting for large keys, strings, and database rows*](https://www.wild-inter.net/publications/kuhrt-seeger-wild-graefe-2025)

Serval’s BitTorrent tracker shuffles the peer map when it answers an announce. The Dojo fixture runs its peer-selection formula over generated maps. It converts the map to a list, attaches the request timestamp, sorts with `+gor`, retrieves the peer entries, and filters them for a compact seeder response with a limit of 30. One batch uses 64 timestamps. Each ship runs the same requests and hashes the jammed result outside the timer. [Serval peer selection](https://github.com/Fang-/suite/blob/7338af08c32c2af11d1bcbc3fcd87b2daac49d83/app/serval.hoon#L525-L548)

The five fake ~zod ships take turns on one physical core with the run order rotating. Values are median milliseconds over 12 rounds after a warmup. The two review columns use the same runtime on 32-bit and 64-bit looms. [Preceding review implementation](https://github.com/yapishu/vere/commit/4bd5eee7117e0acc8e5cea30f0e62d8894b73b14)

| Live Dojo workload | Develop (32) | Review (32) | This change (32) | Review (64) | This change (64) |
|---|---:|---:|---:|---:|---:|
| Select from 4 peers, 64 requests | 0.236 | 0.162 | 0.153 | 0.164 | 0.151 |
| Select from 16 peers, 64 requests | 0.606 | 0.409 | 0.348 | 0.409 | 0.325 |
| Select from 64 peers, 64 requests | 2.176 | 1.465 | 1.065 | 1.443 | 1.000 |
| Select from 256 peers, 64 requests | 7.602 | 5.246 | 2.882 | 5.147 | 2.804 |
| Select from 1,024 peers, 64 requests | 34.114 | 23.822 | 10.996 | 24.656 | 11.484 |
| Sort 540 base-desk paths by mug, 24 times | 2.876 | 2.312 | 0.335 | 2.397 | 0.326 |
| Sort the paths by mug of mug, 24 times | 4.055 | 3.320 | 0.366 | 3.477 | 0.407 |
| Sort the already mug-ordered paths once | 3.237 | 2.179 | 0.017 | 2.205 | 0.035 |
| Sort 4,096 type keys by mug | 1.325 | 1.117 | 0.249 | 1.277 | 0.445 |
| Sort the type keys by mug of mug | 1.873 | 1.554 | 0.268 | 1.833 | 0.527 |
| Sort the paths by structural order once | 0.333 | 0.145 | 0.137 | 0.123 | 0.134 |

A separate instrumented 32-bit runtime counts every sort gate in the ship log through event 143, the 17-event checkpoint replay and the recorded Hoon, Lull, Zuse, Arvo and CSV commands. It records zero sorts using either mug comparator across those events. The following wall times include process startup. Each compiler uses six alternating pairs on one core. The cold replay uses three pairs with the builds rotating across two cores.

| Complete 32-bit command | Preceding review (s) | This change (s) | Peak RSS, review / change (MiB) |
|---|---:|---:|---:|
| Self-hosted Hoon | 3.37 | 3.36 | 218.1 / 217.8 |
| Lull compiler | 2.01 | 2.00 | 231.7 / 231.4 |
| Cold replay through event 143 | 71.84 | 71.34 | 815.9 / 815.7 |

A second series runs the four review binaries on another physical core. The peer batches use 64 requests, and each sort control makes 24 calls per batch. Values are median milliseconds across 12 rounds after warmup.

| Workload | Review (32) | This change (32) | Review (64) | This change (64) |
|---|---:|---:|---:|---:|
| Select from 16 peers | 0.400 | 0.334 | 0.400 | 0.333 |
| Select from 256 peers | 5.074 | 2.771 | 5.131 | 2.808 |
| Sort the paths with `+aor` | 0.341 | 0.348 | 0.254 | 0.255 |
| Sort the paths with `+dor` | 1.462 | 1.472 | 1.316 | 1.311 |
| Sort 4,096 descending atoms with `+lth` | 0.541 | 0.565 | 0.780 | 0.719 |

Median combined king and worker PSS during the live commands is 131.7 → 130.9 MiB on the 32-bit loom and 168.0 → 167.4 MiB on the 64-bit loom. All live result hashes agree with develop. The bootstrap core, 155 replay products and four compiler records match develop’s canonical lengths and SHA-256 hashes across 34,238,910,561 bytes per loom width. Develop reopens the 32-bit candidate’s event-241 checkpoint and completes event 249. Ten native suites pass on each width. The Nock compiler suite also passes on emulated AArch64 on both widths. Its collision tests include two distinct mugs whose second hashes coincide and whose structural order reverses their mug order.

<a id="change-bb0dcc3045"></a>

### Sorting records by a verified numeric field

Some Hoon comparators read the same field from each record and pass the two atoms to `+lth`, `+lte`, `+gth` or `+gte`. The first ordinary quicksort partition resolves the comparator’s constructor and native arm. Vere verifies the formula, lexical context, registration and matching field paths, then reads each row’s key once and merge-sorts the two partitions. Strict comparisons preserve input order among ties. Inclusive comparisons reverse it, as Hoon’s first-pivot sort does. The row and key pairs occupy the two existing partition buffers. The path uses up to three scratch words per input record and stores no keys between calls. [Implementation bb0dcc3045](https://github.com/yapishu/vere/commit/bb0dcc3045006f1bd931ec90b90821f10c98381a)

**Tlon Notes search.** The complete `+no-search` arm traverses a notebook map, sorts its entries by descending ID, checks up to 100 notes for a case-insensitive title or body match and returns the pagination cursor with the matches. The fixture constructs the map before timing, with title `alpha` on every thirteenth note, title `queue` on the others and body `notes` on all entries. The query searches for `alpha`. The cursor case starts below note 2,000. Values are median milliseconds across 11 rounds after a warmup. [Notes search and text matching](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/notes.hoon#L3128-L3190)

| Complete search (ms) | Develop (32) | Review (32) | This change (32) | Review (64) | This change (64) |
|---|---:|---:|---:|---:|---:|
| 128 notes | 1.204 | 0.776 | 0.705 | 0.724 | 0.665 |
| 1,024 notes | 2.467 | 1.667 | 0.878 | 1.542 | 0.886 |
| 4,096 notes | 8.469 | 5.350 | 1.452 | 5.480 | 1.900 |
| 4,096 notes, supplied cursor | 8.579 | 5.451 | 1.591 | 5.147 | 1.706 |

**Gora ticket history.** The application sorts outgoing records by descending timestamp before rendering one HTML row per record. The fixture supplies records with reproducible 128-bit dates based on the mug of the ID. The ties case uses 31 timestamps. The rendering row includes the public row template, date formatting and status cells. Values are median milliseconds across 12 rounds after a warmup. [Ticket comparator and renderer](https://github.com/dalten-collective/gora/blob/a1b32bddc1b6b3887a622acdb8971d526ff885e9/sail/app/gora/tiket.hoon#L221-L239)

| Workload (ms) | Develop (32) | Review (32) | This change (32) | Review (64) | This change (64) |
|---|---:|---:|---:|---:|---:|
| 32 lists of 16 ticket records | 0.208 | 0.140 | 0.076 | 0.202 | 0.147 |
| 256 ticket records | 0.272 | 0.171 | 0.048 | 0.165 | 0.071 |
| 1,024 ticket records | 1.400 | 0.842 | 0.175 | 0.844 | 0.182 |
| 1,024 records, repeated dates | 2.603 | 1.539 | 0.184 | 1.494 | 0.249 |
| 1,024 records, already in descending order | 60.484 | 33.931 | 0.176 | 30.757 | 0.224 |
| Sort and render 256 HTML rows | 12.384 | 7.723 | 7.692 | 7.064 | 6.470 |
| 256 rows, different fields on the two sides | 3.413 | 1.807 | 1.878 | 1.609 | 1.695 |

Each series runs five independent live Kelvin 135 fake ships. Builds take turns on one physical core with the order rotating. The benchmark compares the SHA-256 of each jammed result in every round. In a second boot on the 32-bit loom, searching 4,096 notes takes 5.248 → 1.450 ms. Sorting 1,024 distinct-date tickets takes 0.795 → 0.188 ms. Sorting and rendering 256 HTML rows takes 7.144 → 7.311 ms. Comparing different fields stays on the generic path and takes 1.736 → 1.805 ms. In an independent 32-bit control, 24 mug-order sorts of 540 desk paths take 0.464 → 0.486 ms, and sorting 4,096 type keys by mug takes 0.323 → 0.279 ms. [Preceding review](https://github.com/yapishu/vere/commit/f1d7f7c5df10f39052307fd887363a67d65f6ab2) · [Upstream develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

A separate counter build records 59,610 ordinary predicate calls while the Notes arm searches the 4,096-note map. The field sort makes 4,095 calls, one for each remaining row against the first pivot. It extracts 4,096 keys for the remaining merges.

**Compiler and memory controls.** Event 16 calls `+sort` 73 times, including eight custom sorts. Hoon and Lull each call it six times. None qualifies for the field comparison.

| 32-bit workload | Review (s) | This change (s) | Peak RSS, review / change (MiB) |
|---|---:|---:|---:|
| Desk rebuild, event 16 | 56.98 | 57.10 | 348.2 / 348.0 |
| Self-hosted Hoon | 2.64 | 2.66 | 218.1 / 217.8 |
| Lull compiler | 1.45 | 1.44 | 231.7 / 231.4 |

Desk times cover wall time for six trials per binary, with assignments rotating between two physical cores. Compiler times cover the timed Dojo command across six alternating pairs on one physical core after checkpoint preparation. Median combined king and worker PSS during Notes searches is 132.6 → 132.5 MiB on the 32-bit loom and 169.8 → 169.3 MiB on the 64-bit loom. For the ticket workloads it is 136.0 → 135.2 and 173.7 → 173.2 MiB respectively.

Tests exercise all four orders against the native gate registration, equal large atoms on distinct rows and a replacement constructor that returns a constant predicate. Ten native suites pass on each loom width, and the compiler suite passes for both widths under AArch64 emulation. Both candidate looms match develop’s canonical jam lengths and SHA-256 for the bootstrap core, 155 replay products and four compiler records, totaling 34,238,910,561 bytes per width. Develop reopens the candidate’s event-241 checkpoint and replays through event 249.

<a id="change-38c249ab67"></a>

### Recognizing the field order after one comparison

The first actual Hoon comparison resolves the gate constructor and the numeric jet. Vere checks the comparator formula, both field paths, the registered arm and every row's key before specializing. When that check declines a comparator, the ordinary sort consumes that first result and continues in the original call order. On the 4,096-note search, an instrumented ship counts **4,095 → 1** ordinary comparator calls and 4,096 verified row keys. The columns labeled “Review” include the preceding field-sort change. “First call” adds this commit and “Both” also includes the digit sort. [Preceding field sort](https://github.com/yapishu/vere/commit/bb0dcc3045006f1bd931ec90b90821f10c98381a) · [38c249ab67](https://github.com/yapishu/vere/commit/38c249ab675d164ef432944d222a9b88caed6d6a)

<a id="change-e6b5fb3f0c"></a>

### Sorting direct atom fields by digit

When a verified field fits in a direct atom and the list has more than 64 records, Vere distributes rows by the digits of their keys. It skips common low bits and chooses a digit width that fits in the existing sort buffer. That buffer holds the bucket counts, then the sorted rows. The first pass preserves the predicate’s tie order, including reversed ties for inclusive predicates. The sort uses three scratch words per row and keeps no state between calls. Indirect atoms use the comparison merge. [e6b5fb3f0c](https://github.com/yapishu/vere/commit/e6b5fb3f0cbbe4d5ef73c0eb8947ea8a21ae0a0d) · [Sedgewick and Wayne on key-indexed counting and LSD radix sort](https://sedgewick.io/wp-content/themes/sedgewick/slides/algorithms/Algs17-StringSorts.pdf)

**Tlon Notes.** The complete search includes notebook map traversal, descending ID order, case-insensitive matching on up to 100 notes, and the result with its cursor. The fixture uses the public search arm and generated notebook contents. The sparse fixtures retain one of every 2, 6, 12 or 60 IDs, choosing its position within each interval from a mug. The counter records one digit pass for consecutive IDs and two for each sparse fixture. [Notes search](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/notes.hoon#L3128-L3192)

| Workload (ms) | Develop 32 | Review 32 | First call 32 | Both 32 | Review 64 | First call 64 | Both 64 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 128 notes | 1.152 | 0.704 | 0.680 | 0.699 | 0.657 | 0.640 | 0.643 |
| 1,024 notes | 2.526 | 0.855 | 0.750 | 0.729 | 0.855 | 0.736 | 0.675 |
| 4,096 notes | 8.382 | 1.421 | 1.037 | 0.869 | 1.518 | 1.086 | 0.876 |
| 4,096 notes, supplied cursor | 8.635 | 1.555 | 1.221 | 1.040 | 1.704 | 1.283 | 1.073 |
| 4,096 notes, 1 in 2 IDs | 8.582 | 1.454 | 1.048 | 0.916 | 1.479 | 1.114 | 0.858 |
| 4,096 notes, 1 in 6 IDs | 8.168 | 1.444 | 1.077 | 0.879 | 1.499 | 1.088 | 0.852 |
| 4,096 notes, 1 in 12 IDs | 7.783 | 1.462 | 1.038 | 0.872 | 1.468 | 1.091 | 0.896 |
| 4,096 notes, 1 in 60 IDs | 7.652 | 1.467 | 1.077 | 0.881 | 1.567 | 1.082 | 0.878 |

**Tickets and cron history.** Gora orders records by 128-bit dates and renders an HTML row for each ticket. Steward filters the run map by owner, inspects the job ID in each JSON record, orders the matches by date, applies an optional cursor and returns the count and a 25-run page. Both date fields use the comparison merge. The different-fields comparator takes the ordinary sort. [Gora ticket history](https://github.com/dalten-collective/gora/blob/a1b32bddc1b6b3887a622acdb8971d526ff885e9/sail/app/gora/tiket.hoon#L221-L239) · [Steward cron page and job filter](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/steward.hoon#L1131-L1168)

| Workload (ms) | Develop 32 | Review 32 | First call 32 | Both 32 | Review 64 | First call 64 | Both 64 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 32 lists of 16 tickets | 0.204 | 0.070 | 0.040 | 0.043 | 0.116 | 0.070 | 0.069 |
| 1,024 tickets | 1.380 | 0.161 | 0.098 | 0.097 | 0.173 | 0.113 | 0.113 |
| 1,024 tickets, 31 dates | 2.540 | 0.166 | 0.101 | 0.107 | 0.217 | 0.126 | 0.119 |
| 1,024 tickets, ordered dates | 58.794 | 0.158 | 0.055 | 0.057 | 0.214 | 0.077 | 0.076 |
| Sort and render 256 tickets | 12.924 | 7.414 | 7.775 | 7.609 | 6.749 | 6.795 | 6.277 |
| 256 records, different fields | 3.378 | 1.808 | 1.748 | 1.751 | 1.609 | 1.622 | 1.628 |
| Steward, latest 25 of 256 input runs | 0.382 | 0.185 | 0.160 | 0.169 | 0.224 | 0.209 | 0.206 |
| Steward, latest 25 of 4,096 input runs | 8.325 | 2.856 | 2.433 | 2.579 | 3.571 | 2.922 | 2.990 |
| Steward, 4,096 input runs with cursor | 8.558 | 3.056 | 2.668 | 2.751 | 3.475 | 3.288 | 3.005 |

The live measurements use seven independently resumed Kelvin 135 fake ships, rotating the build order on one physical core per series. The tables give medians after one warmup, across 11 rounds for Notes and Steward and 12 for Gora. Develop uses its default 32-bit loom. The result hash agrees across all seven builds on each command. On separately resumed 32-bit ships with reversed core assignments, the 4,096-note search takes 1.474 → 0.870 ms, the one-in-60 fixture takes 1.453 → 0.997 ms, the 1,024-ticket sort takes 0.168 → 0.102 ms, and sorting and rendering 256 tickets takes 7.392 → 7.275 ms.

Steward’s first fixture shares two JSON payloads between the runs. With a distinct ID field on every payload, the 32-bit latest-page command on 4,096 runs takes 8.973 ms on develop, 3.522 ms on the preceding review and 3.474 ms with both changes. With a cursor, the three medians are 9.283, 3.842 and 3.648 ms. These results include filtering and sorting, with 11 measured rounds after warmup.

**Digit distribution.** These controls isolate the second commit. The small-list commands each sort 64 lists. Each large-list command sorts one list with 4,096 distinct row identities, including rows with equal keys. Times cover 11 rounds after warmup.

| Workload (ms) | First call 32 | Both 32 | First call 64 | Both 64 |
|---|---:|---:|---:|---:|
| 8 records × 64 | 0.040 | 0.033 | 0.033 | 0.035 |
| 64 records × 64 | 0.120 | 0.124 | 0.136 | 0.134 |
| 4,096 mug-derived keys | 0.300 | 0.100 | 0.327 | 0.203 |
| 31 common keys and one outlier | 0.270 | 0.130 | 0.416 | 0.203 |
| Keys spaced 65,536 apart | 0.270 | 0.085 | 0.457 | 0.185 |
| All keys equal | 0.106 | 0.058 | 0.204 | 0.140 |
| 31 distinct keys | 0.277 | 0.077 | 0.357 | 0.113 |

**Memory and compiler controls.** Median combined king and worker PSS during Notes searches moves from 131.0 to 130.2 MiB on the 32-bit loom and from 168.9 to 168.7 MiB on the 64-bit loom. The recorded desk rebuild contains eight custom sorts, with zero comparators eligible for field sorting. Each compiler command has six direct sorts.

| Complete 32-bit workload | Review (s) | Both (s) | Peak RSS, review / both (MiB) |
|---|---:|---:|---:|
| Desk rebuild, event 16 | 55.86 | 55.68 | 348.1 / 348.0 |
| Self-hosted Hoon | 2.80 | 2.71 | 218.1 / 217.8 |
| Lull compile | 1.44 | 1.45 | 231.7 / 231.5 |

The desk times cover six complete replays per binary on two alternating physical cores. Compiler times cover the timed command across six alternating pairs per compiler on one core. Each binary opens its own checkpoint before timing.

Ten native suites pass on each loom width. The Nock compiler suite also passes on emulated AArch64 at both widths. Tests cover the four comparison orders, equal field values, missing fields, maximum direct atoms, distinct rows with equal indirect keys, a substituted constructor, and the call order of a predicate that emits hints. A separate comparison with a reference sort checks 760 complete row permutations per word width under AddressSanitizer and UndefinedBehaviorSanitizer. For each implementation commit and each loom width, the bootstrap core, 155 replay products and four compiler records match develop’s canonical jam lengths and SHA-256 across 34,238,910,561 bytes. Develop reopens the final 32-bit checkpoint at event 241 and finishes event 249.

<a id="change-6b616102b9"></a>

### Passing literal samples directly to jet workers

A lookup such as `(~(get by map) 'jobId')` passes a changing map and a constant key. Vere reads the key directly from the caller’s bytecode or literal pool. Once the constructor, parent and native worker pass the existing registration checks, the worker receives the key and the current map without building intermediate gate cores. A quoted cell remains a single sample. The same rule applies to other registered workers that accept this calling convention. Each call computes its own product. [6b616102b9](https://github.com/yapishu/vere/commit/6b616102b9971177e36c7f36e2242ba8716db145) · [Nested gate constructors](https://github.com/yapishu/vere/commit/0bb2d1f40cc982a098b46ee28ba7ebe873ef67d6) · [Baker-Finch, Glynn and Peyton Jones on constructed product results](https://www.microsoft.com/en-us/research/wp-content/uploads/2016/07/cpr.pdf)

The timing covers the complete public Hoon arms on generated records in live Kelvin 135 fake ships. Steward filters by owner and job, sorts matching runs, applies the cursor and returns the count and a 25-run page. The mixed fixture varies the JSON at each level, including missing fields, unexpected types and the legacy job representation. Verifier decodes three status fields. Buckets returns the valid headers from broker replies with present, absent and malformed entries. Each ship builds its inputs before timing and hashes the result afterwards. [Steward page and job filter](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/steward.hoon#L1131-L1168) · [Verifier status parser](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/verifier.hoon#L164-L174) · [Buckets header reader](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/buckets-util.hoon#L157-L166)

| Workload (ms) | Develop 32 | Previous 32 | New 32 | Previous 64 | New 64 |
|---|---:|---:|---:|---:|---:|
| Steward, latest 25 of 256 runs | 0.308 | 0.220 | 0.164 | 0.251 | 0.234 |
| Steward, latest 25 of 1,024 runs | 1.341 | 0.699 | 0.582 | 0.976 | 0.793 |
| Steward, latest 25 of 4,096 runs | 6.691 | 3.405 | 2.586 | 3.741 | 3.033 |
| Steward, 4,096 runs with a cursor | 7.224 | 3.601 | 2.711 | 3.888 | 3.273 |
| Verifier, parse 4,096 statuses | 5.612 | 4.291 | 3.053 | 4.220 | 3.547 |
| Buckets, read headers from 4,096 broker replies | 2.362 | 2.296 | 2.051 | 2.075 | 1.764 |
| Steward, 4,096 distinct records with shared inner JSON | 8.943 | 3.116 | 2.489 | 3.355 | 2.696 |

Each column gives the median of 15 measured rounds after warmup. The five builds rotate on the same physical core within each series. Develop uses its default 32-bit loom. All builds return identical result hashes on every command.

A separate run on freshly resumed ships measures 14 rounds after warmup with both loom widths. The mixed page takes **17.7–18.6% less time** than the previous review, Verifier takes **17.4–17.5% less**, and Buckets takes **11.7–14.8% less**. The latest page for the shared-inner fixture uses **19.8–20.0% less time** in this repeat. Across two other independent 32-bit runs of that fixture, the median reduction ranges from 6.9% to 20.1%.

**Allocations.** A separate pair of 32-bit ships counts every noun cell allocated inside each timed operation. All the listed map lookups reach the native worker on both builds. The new build passes the key directly on every one. Median combined king and worker PSS across the mixed workloads is 135.0 → 134.4 MiB at 32 bits and 175.8 → 175.6 MiB at 64 bits.

| Complete operation | Map lookups | Previous cells | New cells | Fewer cells |
|---|---:|---:|---:|---:|
| Steward, latest 25 of 4,096 runs | 8,868 | 79,787 | 44,327 | 44.4% |
| Steward, 4,096 runs with a cursor | 8,868 | 83,578 | 48,118 | 42.4% |
| Verifier, parse 4,096 statuses | 10,752 | 173,594 | 130,592 | 24.8% |
| Buckets, read headers from 4,096 broker replies | 4,096 | 119,817 | 103,435 | 13.7% |

**Compiler and application controls.** Six runs per binary give the medians below. Each binary opens its own checkpoint before timing. The desk measurement covers complete event replay. The Hoon and Lull times cover the compiler command. In the desk rebuild, the change passes 2,187 additional literal calls directly to their workers out of 751,024 map reads. The Hoon compile sees 22 such calls and Lull sees 65.

| Complete 32-bit workload | Develop (s) | Previous review (s) | New (s) | Peak RSS, previous / new (MiB) |
|---|---:|---:|---:|---:|
| Desk rebuild, event 16 | — | 57.38 | 57.44 | 348.2 / 348.0 |
| Self-hosted Hoon | 12.62 | 2.92 | 2.91 | 218.1 / 217.8 |
| Lull compile | 9.75 | 1.43 | 1.44 | 231.6 / 231.5 |

Gora ticket rendering takes about 7% longer in the first control series. A repeat on separately resumed ships measures a 0.1% increase on the 32-bit loom and a 1.7% increase on the 64-bit loom.

| Workload (ms) | Previous 32 | New 32 | Previous 64 | New 64 |
|---|---:|---:|---:|---:|
| Render 256 tickets, 11 measured rounds | 7.904 | 8.483 | 6.453 | 6.939 |
| Render 256 tickets, 15 measured rounds | 6.979 | 6.985 | 6.248 | 6.357 |

Ten native suites pass at each loom width. The Nock compiler suite also passes on emulated AArch64 at both widths. The literal-call tests cover immediate atoms, indirect atoms, quoted cells, both stack forms and a changed parent that requires ordinary Nock evaluation. A separate 260-literal caller exercises wide literal-pool indices. On each loom width the canonical jam lengths and SHA-256 of the bootstrap core, 155 replay products and four compiler records match develop across 34,238,910,561 bytes. Develop reopens the new 32-bit checkpoint at event 241 and completes event 249.

<a id="change-a4d67756b0"></a>

### Reusing cells from popped trace frames

Clay emits Nock 11 hints carrying a source position. The interpreter places the position on the trace stack while the body runs, so an error can report the source that caused it. For a quoted clue, the bytecode reads the clue directly from the original formula. Popping a frame releases the clue immediately. A child road can keep up to 16 empty pairs of cells for subsequent pushes when it owns both cells exclusively. A retained trace or a separately retained frame keeps its original contents. [a4d67756b0](https://github.com/yapishu/vere/commit/a4d67756b001b962733c21eaca1cbc6219433548) · [Perceus, reuse under unique ownership](https://doi.org/10.1145/3453483.3454032)

A warmed 32-bit call to Steward’s original `on-peek` pushes 198,378 diagnostic frames and fills 198,363 from the reserve. The table isolates this change from the two sort changes. Each entry is the median of 15 rounds after one warmup on a live Kelvin 135 fake ship. The 32-bit and 64-bit series each rotate builds on one physical core. Verifier processes 4,096 generated statuses and Buckets reads 4,096 broker replies, including absent or malformed entries. [Verifier parser](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/verifier.hoon#L164-L174) · [Buckets header reader](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/buckets-util.hoon#L157-L166)

| Median time (ms) | Develop 32 | Review 32 | Frames 32 | Review 64 | Frames 64 |
|---|---:|---:|---:|---:|---:|
| Steward, latest page | 10.474 | 9.053 | 7.775 | 10.185 | 8.832 |
| Steward, supplied cursor | 11.851 | 8.937 | 8.427 | 10.435 | 9.462 |
| Verifier statuses | 8.058 | 5.943 | 5.245 | 6.221 | 5.374 |
| Buckets headers | 3.241 | 2.661 | 2.127 | 3.123 | 2.541 |

<a id="change-f9c25132a9"></a>

### Sorting through literal source positions

A desk-compiled comparator can put source positions around both the comparison and its gate lookup. After the first ordinary comparison, Vere looks through quoted `%spot` clues at these two positions. The numeric gate, its registration, the field path on each row and every sort key still have to match. A computed clue takes the ordinary Nock path. If a later row lacks the field, the original comparator runs and produces its trace. The compiler tests compare the full trace with ordinary evaluation. [f9c25132a9](https://github.com/yapishu/vere/commit/f9c25132a9bf92bea1bb25c9cd599e95a364233e)

In 12 measured rounds after warmup, this change cuts the complete Notes search by **83.5–83.8%** beyond trace-frame reuse. Gora’s timestamp ordering improves by **90.3–91.6%**. The rendering row also performs date and HTML formatting. [Notes search and text matching](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/notes.hoon#L3128-L3190) · [Gora comparator and row renderer](https://github.com/dalten-collective/gora/blob/a1b32bddc1b6b3887a622acdb8971d526ff885e9/sail/app/gora/tiket.hoon#L221-L239)

| Median time (ms) | Review 32 | Frames 32 | Annotated sorts 32 | Review 64 | Frames 64 | Annotated sorts 64 |
|---|---:|---:|---:|---:|---:|---:|
| Notes, search 4,096 entries | 9.355 | 7.662 | 1.238 | 9.437 | 7.888 | 1.299 |
| Notes, search with cursor | 10.182 | 8.386 | 2.056 | 9.413 | 8.195 | 1.828 |
| Gora, order 1,024 tickets | 1.554 | 1.258 | 0.106 | 1.540 | 1.300 | 0.127 |
| Gora, order 1,024 tickets with 31 dates | 2.935 | 2.454 | 0.141 | 3.012 | 2.440 | 0.127 |
| Gora, order and render 256 tickets | 8.359 | 7.579 | 7.689 | 7.721 | 6.961 | 6.881 |

<a id="change-128bd38b0f"></a>

### Verifying deep library paths

The path to the numeric library is 41 bits long in Steward’s original agent and 43 bits long in the standalone page harness. Its first three bits identify axis 7, the gate context, so changing the sample cannot change the library. Vere checks those bits in the leading limbs of the atom even when the path exceeds the loom’s direct-atom width. It then follows the full path and checks the resolved registration. The intermediate sort commit recognizes Steward’s comparator on the 64-bit loom. Recognizing the same comparator on the 32-bit loom cuts the latest page from 8.555 to 5.225 ms in 15 measured rounds. [128bd38b0f](https://github.com/yapishu/vere/commit/128bd38b0f1ac430cbf873b9352a3f4e3617fc56)

The complete agent source and its dependencies compile through Clay. The test loads 4,096 generated mixed runs into the agent’s saved state and calls the original `on-load` and `on-peek` arms. The timed call includes the public wrappers, path dispatch, JSON filtering, sorting, pagination and construction of the marked result. The dated cursor exercises the second path. The runner checks the full returned noun against develop by canonical jam and SHA-256. It also checks the page payload against the direct page arm. [Steward on-peek](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/steward.hoon#L153-L156) · [Cron path dispatch](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/steward.hoon#L1009-L1024) · [Page and JSON filter](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/steward.hoon#L1131-L1168)

The two tables above isolate individual changes. The following comparison uses new ships, each resumed at the same checkpoint and prepared with its own binary. Each series rotates the five builds on one physical core for 14 measured rounds after warmup. Input construction and output hashing are outside the timed arms. The review control is [27e7d3ba80](https://github.com/yapishu/vere/commit/27e7d3ba808025be82e57a5ee1387f47ab66c635).

| Median time (ms) | Develop 32 | Review 32 | All three 32 | Review 64 | All three 64 |
|---|---:|---:|---:|---:|---:|
| Steward, latest 25 of 4,096 runs | 10.311 | 8.713 | 4.208 | 9.421 | 5.202 |
| Steward, 4,096 runs with cursor | 11.110 | 9.265 | 4.652 | 9.898 | 6.032 |
| Verifier, 4,096 statuses | 7.635 | 5.667 | 4.812 | 6.188 | 5.063 |
| Buckets, 4,096 replies | 3.092 | 2.645 | 2.157 | 2.855 | 2.341 |
| Notes, search 128 entries | 1.695 | 1.402 | 1.091 | 1.315 | 1.036 |
| Notes, search 1,024 entries | 3.430 | 2.829 | 1.130 | 2.700 | 1.106 |
| Notes, search 4,096 entries | 11.544 | 9.501 | 1.251 | 8.660 | 1.270 |
| Notes, search with cursor | 12.400 | 10.053 | 1.808 | 9.400 | 1.796 |
| Gora, order 1,024 tickets | 1.976 | 1.544 | 0.105 | 1.528 | 0.117 |
| Gora, order and render 256 tickets | 13.879 | 8.082 | 7.502 | 7.309 | 6.679 |

On the Steward, Verifier and Buckets run, median combined king and worker PSS is 295.1 MiB on develop, 293.8 → 292.2 MiB on the 32-bit loom and 421.0 → 420.0 MiB on the 64-bit loom. On Notes and Gora it is 276.0 MiB on develop, 224.0 → 221.3 MiB on the 32-bit loom and 268.0 → 263.3 MiB on the 64-bit loom. Instrumented runs count ordinary and bulk noun-cell allocations inside each warmed command.

| 32-bit workload | Review cells | Frames alone | All three | Fewer cells |
|---|---:|---:|---:|---:|
| Steward, latest page | 576,400 | 179,674 | 80,741 | 86.0% |
| Steward, cursor | 597,140 | 187,998 | 89,065 | 85.1% |
| Verifier statuses | 515,892 | 173,586 | 173,586 | 66.4% |
| Buckets headers | 232,457 | 68,617 | 68,617 | 70.5% |

Each binary advances its own Kelvin 135 checkpoint before timing. The desk event uses four paired replays for review and the candidate and one upstream replay. Each compiler command uses six replays per build. The entries give user CPU seconds and peak RSS in MiB.

| Replay workload | Develop 32 | Review 32 | All three 32 |
|---|---:|---:|---:|
| Desk event 16 | 292.40 / 350.2 | 57.56 / 348.2 | 58.03 / 357.5 |
| Self-hosted Hoon | 13.16 / 216.7 | 3.09 / 218.1 | 3.13 / 217.9 |
| Lull | 10.23 / 223.5 | 1.80 / 231.7 | 1.82 / 231.4 |

The desk rebuild uses 9.3 MiB more peak RSS than the preceding review. Its median CPU time rises by 0.8%.

Ten native suites pass on each loom width. The Nock compiler suite also passes under AArch64 emulation on both widths. All 784 nested trace cases return byte-identical canonical jams on develop, the previous review and both candidate loom widths. The bootstrap core, 155 replay event products and four compiler records match develop in length and SHA-256 across 34,238,910,561 bytes per width. Both develop and the previous review reopen a candidate checkpoint at event 241, discard its compiled bytecode and complete event 249.

<a id="change-7e21a5a5e5"></a>

### Printing absolute dates from Gregorian eras

Kelvin 135 prints a 64.64 timestamp by locating its year, month and day within a 400-year Gregorian cycle. The cycle starts in March so leap day falls at the end of a year. The `%da` jets write the resulting date, time and fractional seconds directly into the requested cord or tape. Wider atoms take the kernel path. Each call works from its own input. [Implementation 7e21a5a5e5](https://github.com/yapishu/vere/commit/7e21a5a5e5395f06f3191ffaa08c5f91ea362a43) · [Kelvin 135 calendar](https://github.com/urbit/urbit/blob/192187b2975c6a06840c9630fae9394aac09a8e8/pkg/arvo/sys/hoon.hoon#L3177-L3261) · [Neri and Schneider, *Euclidean Affine Functions and Applications to Calendar Algorithms*](https://doi.org/10.1002/spe.3172)

Gora orders the input by timestamp and renders an HTML row per ticket. Buckets runs its complete `+req-response:enjs` on 512 generated responses. The mixed input contains 128 grants, 128 uploads, 128 read tokens and 128 pending responses. The varied and shared-expiry cases differ only in the supplied timestamps. The undated control uses 512 pending responses. Clay compiles the application code. Each build checks the ordered output by canonical jam and SHA-256 outside the timed expression. [Gora comparator and renderer](https://github.com/dalten-collective/gora/blob/a1b32bddc1b6b3887a622acdb8971d526ff885e9/sail/app/gora/tiket.hoon#L221-L239) · [Buckets response encoder](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/buckets/json.hoon#L110-L166)

Times are median milliseconds over 14 measured rounds after warmup on resumed fake `~zod` ships. Develop uses its default 32-bit loom. Each review comparison uses the same loom width. [Preceding review](https://github.com/yapishu/vere/commit/2b86f6612fffd852284dbc268e874115ddffdae3) · [Upstream develop](https://github.com/urbit/vere/commit/baf98ea9c31cfd4f45586d41db02cf4156c11b7b)

| Workload | Develop 32 | Review 32 | Date jet 32 | Review 64 | Date jet 64 |
|---|---:|---:|---:|---:|---:|
| Gora, sort and render 256 tickets | 14.220 | 7.587 | 0.810 | 6.885 | 0.801 |
| Gora, 256 date tapes alone | 11.162 | 6.888 | 0.108 | 5.983 | 0.105 |
| Buckets, varying expiry | 31.080 | 17.387 | 0.886 | 17.134 | 0.925 |
| Buckets, shared expiry | 1.770 | 1.159 | 0.944 | 1.203 | 0.934 |
| Buckets, pending only | 0.538 | 0.320 | 0.321 | 0.349 | 0.351 |

An independent 12-round run reduces Gora rendering time by 88.1–89.4% and Buckets encoding time with varying expiry by 93.4–93.8% against review. The shared-expiry and pending controls have smaller, more variable differences. In a separate 30-round two-build comparison on the 64-bit loom, shared expiry takes 1.145 / 0.927 ms on review / candidate and pending responses take 0.347 / 0.358 ms. A four-build run under concurrent load reverses the 64-bit shared-expiry result, at 1.206 / 1.710 ms.

A separate 32-bit build counts noun-cell allocations inside the same expressions.

| Workload | Review cells | Date jet cells | Fewer cells |
|---|---:|---:|---:|
| Gora, sort and render | 254,742 | 45,348 | 209,394 |
| Gora, date tapes | 214,278 | 5,392 | 208,886 |
| Buckets, varying expiry | 461,318 | 36,918 | 424,400 |
| Buckets, shared expiry | 40,850 | 36,918 | 3,932 |
| Buckets, pending only | 16,416 | 16,416 | 0 |

The following memory samples sum proportional set size for the running king and worker. Values are medians in MiB over the measured application rounds.

| Application | Develop 32 | Review 32 | Date jet 32 | Review 64 | Date jet 64 |
|---|---:|---:|---:|---:|---:|
| Gora | 276.70 | 222.85 | 222.50 | 261.44 | 261.35 |
| Buckets | 278.47 | 235.40 | 235.56 | 289.47 | 289.29 |

Each 32-bit binary advances a separate copy of the same event stream through the preceding checkpoint before timing. Values are median user CPU seconds / peak RSS in MiB. The desk row uses four paired rounds and one develop run. Each compiler row uses six rounds per build.

| Replay workload | Develop 32 | Review 32 | Date jet 32 |
|---|---:|---:|---:|
| Desk event 16 | 288.17 / 350.2 | 55.98 / 357.6 | 55.57 / 357.6 |
| Self-hosted Hoon | 13.47 / 216.7 | 3.29 / 218.1 | 3.32 / 217.8 |
| Lull | 10.68 / 223.5 | 1.89 / 231.5 | 1.87 / 231.3 |

A separate instrumented replay counts 64 calls to the Kelvin 135 date printers in the 138 post-bootstrap events through 143, and 11 calls in events 233–249. The two recorded compiler workloads each call them 11 times.

Both date representations match develop for all 146,097 days in one Gregorian cycle, 801 dates around the BC/AD transition, 4,096 pseudorandom 128-bit timestamps, and powers of two through bit 511. Additional cases pair 15 second counts with nine fractions and check both the current and embedded `h136` printers. The same Kelvin 135 ship prints `~2000.01.01` through its current printer and `~2000.1.1` through `h136`.

Ten native suites pass on each loom width. The jet suite also passes under AArch64 emulation on both widths. The 784 nested Nock cases have byte-identical canonical jams. The bootstrap core, 155 replay products and four compiler records match upstream in length and SHA-256 across 34,238,910,561 bytes per width. Develop and the preceding review both reopen a candidate checkpoint at event 241 and complete event 249.

<a id="change-d909ec3395"></a>

### Reading dates as Gregorian day and clock offsets

The Kelvin 135 `+slaw %da` jet reads a year, month, day, clock and up to four fractional groups into a 64.64 timestamp. A Gregorian era calculation gives the first day of the month. Adding the supplied day and clock offsets preserves the kernel’s normalization of dates such as `~2000.2.30` and clocks such as `24.00.00`. Both padded and unpadded fields take this path. Other spellings and wider timestamps use the normal date parser. [Implementation](https://github.com/yapishu/vere/commit/d909ec33952ba61fa92bdc7c88ed1f0d1d452c48) · [Kernel grammar](https://github.com/urbit/urbit/blob/192187b2975c6a06840c9630fae9394aac09a8e8/pkg/arvo/sys/hoon.hoon#L5870-L5889) · [Calendar arithmetic](https://doi.org/10.1002/spe.3172)

The Hooks workload decodes 256 JSON schedule objects with distinct `next` times and a five-minute `repeat`. The duration-only control supplies the string form of the same repeat interval. Contacts decodes 256 generated records with five fields each through its complete public JSON decoder. Four fields hold a nickname, bio, color and avatar. The fifth holds a varying date, one repeated date, or ordinary text. Clay compiles the pinned application code on a resumed Kelvin 135 fake ship. Date strings and JSON inputs are prepared before timing. [Hooks schedule decoder](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/hooks-json.hoon#L211-L222) · [Contacts value and contact decoders](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/contacts/json-1.hoon#L118-L143)

Median milliseconds exclude a warmup and the output hash. Hooks uses 18 measured rounds, Contacts 16. The prior binary is [30d2bc57da](https://github.com/yapishu/vere/commit/30d2bc57da3d052d62a70468508ec5ca8faab5ee).

| Workload | Develop 32 | Prior 32 | Candidate 32 | Prior 64 | Candidate 64 |
|---|---:|---:|---:|---:|---:|
| Hooks, January timestamps | 13.477 | 6.684 | 1.004 | 6.301 | 1.042 |
| Hooks, October timestamps | 5.320 | 3.531 | 1.046 | 3.014 | 1.055 |
| Hooks, duration only | 0.905 | 0.606 | 0.592 | 0.696 | 0.651 |
| Contacts, distinct dates | 24.771 | 13.117 | 7.263 | 12.457 | 6.916 |
| Contacts, shared date | 20.563 | 11.852 | 7.059 | 10.802 | 7.189 |
| Contacts, text control | 11.366 | 6.761 | 6.709 | 7.099 | 6.815 |

An independent 16-round repeat cuts January schedule time by 81.9–84.3% and distinct-date contact time by 43.1–47.6% against the prior review across loom widths. In a separate 32-bit allocation count, January schedules use 35,694 noun cells versus 228,239 and distinct-date contacts use 316,933 versus 510,049. Both undated controls allocate exactly the same number of cells on each build.

Median proportional memory (PSS) sums the king and its worker in MiB across the timed application rounds.

| Application | Develop 32 | Prior 32 | Candidate 32 | Prior 64 | Candidate 64 |
|---|---:|---:|---:|---:|
| Hooks | 269.55 | 210.14 | 210.11 | 247.53 | 247.45 |
| Contacts | 284.04 | 271.28 | 271.25 | 362.43 | 362.39 |

Across the 138 recorded post-bootstrap events through 143, 66 of 66 date reads take the native path. The checkpoint replay and compiler recordings contain zero date reads. Each binary advances its own fixture before timing. Values are median user CPU seconds / peak RSS in MiB, over four paired desk replays and six compiler replays per build. Develop contributes one desk replay.

| Recorded workload | Develop 32 | Prior 32 | Candidate 32 |
|---|---:|---:|---:|
| Desk event 16 | 350.35 / 350.2 | 55.47 / 357.8 | 55.66 / 357.7 |
| Self-hosted Hoon | 14.11 / 216.8 | 3.56 / 217.8 | 3.51 / 217.8 |
| Lull | 10.83 / 223.5 | 1.83 / 231.3 | 1.88 / 231.4 |

A separate calendar oracle supplies expected date atoms for 5,680 hand-selected and generated spellings. It uses Python’s Gregorian calendar for the year within an era, including day and clock carries. Each live build compares both the jet and the Hoon grammar directly with those expectations. The full 400-year roundtrip, BC/AD transition, 4,096 random timestamps and wider atoms through bit 511 also agree with develop. A native C driver separately compares 211,635 date strings to their exact expected atoms on x86-64 and emulated AArch64, each with both loom widths.

<a id="change-9b88e70d5c"></a>

### Packing grouped hexadecimal and base-32 literals

Kelvin 135 reads `@ux` and `@uv` literals by packing their digits straight into the result atom’s words. Four hexadecimal digits span 16 bits and five base-32 digits span 25. Scanning from the least significant group fixes each output position, including groups that cross a word boundary. The reader checks the prefix, alphabet and separator positions. The kernel handles other spellings, including hexadecimal forms with uppercase letters. [9b88e70d5c](https://github.com/yapishu/vere/commit/9b88e70d5c5935c584aac55890e4f49460af4540) · [Kernel radix grammars](https://github.com/urbit/urbit/blob/192187b2975c6a06840c9630fae9394aac09a8e8/pkg/arvo/sys/hoon.hoon#L5394-L5433)

Steward’s public decoder reads 256 prompt responses with alternating updated and pending outcomes. Each includes either a small sequential request ID or a 128-bit request ID. The control calls the same response-body decoder directly. The Contacts workload also exercises hexadecimal conversion through the color field. Each median covers 16 measured rounds after warmup. Inputs are prepared before timing and every ordered product is checked against develop by canonical jam and SHA-256. The prior binary includes the date reader. [d909ec3395](https://github.com/yapishu/vere/commit/d909ec33952ba61fa92bdc7c88ed1f0d1d452c48) · [Steward response decoder](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/steward/prompts-json.hoon#L10-L44) · [Contacts color decoder](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/contacts/json-1.hoon#L125-L138)

| Workload | Develop 32 | Prior 32 | Candidate 32 | Prior 64 | Candidate 64 |
|---|---:|---:|---:|---:|---:|
| Steward, sequential IDs | 7.644 | 4.208 | 1.215 | 4.047 | 1.147 |
| Steward, 128-bit IDs | 28.744 | 12.530 | 1.173 | 11.627 | 1.183 |
| Steward, bodies only | 1.224 | 0.757 | 0.782 | 0.724 | 0.729 |
| Contacts, distinct dates and color | 26.058 | 6.965 | 3.429 | 6.883 | 3.571 |
| Contacts, shared date and color | 21.491 | 7.226 | 3.687 | 7.189 | 3.757 |
| Contacts, text and color | 13.066 | 6.956 | 3.724 | 6.925 | 3.490 |

In the same run, the two readers together reduce distinct-date Contacts time by **70.6–73.9%** relative to [30d2bc57da](https://github.com/yapishu/vere/commit/30d2bc57da3d052d62a70468508ec5ca8faab5ee). In the independent 16-round repeat, the radix reader alone cuts time by 46.0–49.7% on those contacts and 90.0–90.6% on 128-bit Steward responses. On the 32-bit loom, distinct-date Contacts allocations fall from 316,933 to 125,541 cells and Steward responses from 587,944 to 44,813.

The same 16 Contacts rounds give the cumulative comparison below. Values are milliseconds for 256 records containing a distinct date and a color.

| Loom | Before both readers | With date reader | With both readers |
|---|---:|---:|---:|
| 32-bit | 13.143 | 6.965 | 3.429 |
| 64-bit | 12.136 | 6.883 | 3.571 |

A separate 16-round Hooks run on the 32-bit loom measures 13.261 ms for January schedules on develop, 6.085 ms before either change, and 1.008 ms with both. The duration-only control measures 0.926 ms, 0.573 ms, and 0.570 ms respectively.

Median proportional memory (PSS) sums the king and its worker in MiB across the timed application rounds.

| Application | Develop 32 | Prior 32 | Candidate 32 | Prior 64 | Candidate 64 |
|---|---:|---:|---:|---:|
| Steward | 274.92 | 222.20 | 221.89 | 267.89 | 267.88 |
| Contacts | 283.16 | 271.31 | 271.22 | 365.75 | 365.69 |

The 138-event cold replay contains three base-32 reads and zero hexadecimal reads after bootstrap. The desk and compiler controls use the same fixtures, roll exclusion and units as the date-reader measurements.

| Recorded workload | Develop 32 | Prior 32 | Candidate 32 |
|---|---:|---:|---:|
| Desk event 16 | 350.35 / 350.2 | 57.00 / 357.7 | 57.21 / 357.7 |
| Self-hosted Hoon | 12.69 / 216.8 | 3.10 / 217.8 | 3.08 / 217.8 |
| Lull | 10.38 / 223.5 | 1.77 / 231.4 | 1.88 / 231.4 |

Desk rebuild CPU rises by 0.2 seconds in each paired comparison. Lull takes about 2 seconds on all three review builds, with higher medians for each candidate in its own paired run. Neither compiler recording calls the new readers. The single develop desk timing is sensitive to host load and is shared by the two tables.

Each architecture and loom-width combination independently matches all 14,362 generated literals, including values through 65,536 bits. A live kernel comparison also covers grouped and ungrouped spellings, uppercase cases, zero, incomplete groups, 4,096 random 256-bit values, powers of two and their predecessors.

Both implementation commits pass ten native suites per loom width and the jet suite under AArch64 emulation at each width. The 784 nested Nock cases have byte-identical canonical jams. Each commit matches develop on the bootstrap core, 155 replay event products and four compiler records, covering 34,238,910,561 bytes per width. Develop and the preceding review each resume a candidate-written checkpoint at event 241 and complete event 249.

<a id="change-a0ce98b324"></a>

### Reading object tuples through verified field gates

Kelvin 135’s `++ot-raw:dejs:format` looks up each requested key, runs its converter, and recurses on the remaining fields. Vere verifies the battery, the recursive constructor and the live map lookup and unit drivers. It then reads the map and runs each supplied converter through ordinary Nock, in order. An unavailable key or a changed registration resumes the original formula after the last completed converter. The road remembers verified code references and driver identities. To resume a partial tuple, the reader reconstructs the subject from the last converted value and its schema suffix, an instance of state reconstruction in dynamic deoptimization. [Runtime commit](https://github.com/yapishu/vere/commit/a0ce98b324b75eff5bbd6be71b05ca4ed31fbc5f) · [Kernel object decoder](https://github.com/urbit/urbit/blob/192187b2975c6a06840c9630fae9394aac09a8e8/pkg/arvo/sys/zuse.hoon#L4044-L4053) · [Flückiger et al. on reconstructing program state](https://arxiv.org/abs/1711.03050)

Clay compiles the public application code on resumed Kelvin 135 fake ships. Each timed call processes 256 generated JSON nouns prepared in advance. Contacts reads five fields per record. Steward decodes alternating updated and pending responses. Presence exercises a display with three optional strings, a key, and the complete action decoder that composes both. The table gives median milliseconds across 16 measured rounds after warmup. Builds rotate order on the same physical core within each workload. Each ship hashes the complete ordered product outside the timed expression. [Develop db1d49e2b5](https://github.com/urbit/vere/commit/db1d49e2b55d064ab324673c51bb69f22e85df24) · [Preceding review 8a11f8551a](https://github.com/yapishu/vere/commit/8a11f8551a215f79e67ba21e85f100220a625862) · [Contacts decoder](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/contacts/json-1.hoon) · [Steward response decoder](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/steward/prompts-json.hoon#L10-L44) · [Presence decoders](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/presence-json.hoon#L5-L26)

| Workload | Develop 32 | Prior 32 | Candidate 32 | Prior 64 | Candidate 64 |
|---|---:|---:|---:|---:|---:|
| Contacts, distinct dates and color | 24.299 | 3.209 | 2.552 | 3.633 | 2.868 |
| Contacts, shared date and color | 20.221 | 3.356 | 2.654 | 3.959 | 3.156 |
| Contacts, text and color | 11.058 | 3.179 | 2.507 | 3.676 | 2.893 |
| Steward, small request IDs | 7.059 | 1.100 | 0.937 | 1.183 | 1.016 |
| Steward, 128-bit request IDs | 26.904 | 1.135 | 0.972 | 1.183 | 1.036 |
| Steward, response body alone | 1.030 | 0.725 | 0.749 | 0.740 | 0.779 |
| Presence display | 0.568 | 0.419 | 0.200 | 0.461 | 0.292 |
| Presence key | 5.683 | 3.503 | 3.102 | 3.347 | 3.202 |
| Presence action | 7.470 | 4.753 | 4.171 | 4.655 | 4.528 |

Median proportional memory (PSS) sums the king and worker in MiB during the same runs. Concurrent ships can share executable pages, so the measured differences include the effect of page sharing.

| Application | Develop 32 | Prior 32 | Candidate 32 | Prior 64 | Candidate 64 |
|---|---:|---:|---:|---:|---:|
| Contacts | 308.02 | 269.26 | 272.90 | 362.68 | 366.31 |
| Steward | 292.23 | 220.56 | 221.19 | 267.53 | 268.09 |
| Presence | 287.26 | 210.88 | 211.45 | 247.74 | 248.34 |

Separate 32-bit runs count noun cells allocated during the same calls, including cells taken from the pool in bulk. Each entry is the median of two measured rounds after warmup.

| Workload | Prior cells | Candidate cells |
|---|---:|---:|
| Contacts, distinct dates and color | 125,541 | 97,381 |
| Contacts, shared date and color | 125,541 | 97,381 |
| Contacts, text and color | 122,981 | 94,821 |
| Steward, small request IDs | 44,813 | 39,187 |
| Steward, 128-bit request IDs | 44,813 | 39,187 |
| Steward, response body alone | 33,239 | 33,239 |
| Presence display | 17,126 | 8,678 |
| Presence key | 159,739 | 151,291 |
| Presence action | 199,263 | 188,005 |

The compiler controls replay the recorded self-hosted Hoon and Lull commands starting from snapshots prepared by their own binary. Values are median user CPU seconds and peak RSS in MiB across six runs rotating cores.

| Recorded workload | Prior CPU / RSS | Candidate CPU / RSS |
|---|---:|---:|
| Self-hosted Hoon | 3.58 / 218.1 | 3.62 / 218.2 |
| Lull | 2.08 / 231.5 | 2.08 / 231.6 |

The two loom widths match the develop products on altered recursive helpers, map and unit helpers, field converters, missing keys, malformed maps, late jet registration, and schemas of 1 through 128 fields at selected sizes. An unchanged input with a converter that performs a scry yields `[0 [123 'second']]` and `[0 [456 'second']]` under two different handlers. The native regression also disables the map driver between calls and checks the value produced by its Nock formula.

Ten native suites pass at each loom width, as does the jet suite under AArch64 emulation. Both signed-build loom widths and develop agree on the 784 nested Nock cases. Each width matches the recorded develop canonical lengths and SHA-256 hashes for the bootstrap core and 155 replay products, totaling 33,279,069,693 bytes.

<a id="change-58c0580af4"></a>

### Borrowing nouns across roads with sand allocation

The first child road reserves a table for arm lookups in the page padding above its heap. The table starts just outside the sand zone, at the outer edge of the heap. A cache that borrows a noun for the lifetime of the road accepts a direct atom or a noun owned by a suspended ancestor. A tree in the current road’s sand can contain counted children, so copying a key from that tree into a list retains it. The native tests check the same sand cell from two roads, the count of a key copied out of a sand tree, and the placement of the arm table. [Ownership tests](https://github.com/yapishu/vere/commit/62e0f21112e75fb546c360a0d5e0fc54a241445b) · [Allocator merge](https://github.com/yapishu/vere/commit/52aa5f5ff79f175eb9c7903550323779507ecc76) · [Road ownership and arm table](https://github.com/yapishu/vere/commit/58c0580af4bc0610dba28b56646941232b6a6379) · [Upstream develop](https://github.com/urbit/vere/commit/db1d49e2b55d064ab324673c51bb69f22e85df24)

The Kelvin 135 application cases each decode 256 generated records in a live fake ship. The control builds use the same merged sources and bypass the verified object reader at its call site. Values are median milliseconds over 16 rounds after warmup, rotating the five builds on one physical core per workload. [Object reader and workload definitions](#change-a0ce98b324)

| Workload | Develop 32 | Control 32 | Review 32 | Control 64 | Review 64 |
|---|---:|---:|---:|---:|---:|
| Contacts, distinct dates and color | 24.355 | 3.361 | 2.632 | 3.901 | 3.088 |
| Contacts, shared date and color | 20.651 | 3.467 | 2.792 | 4.122 | 3.376 |
| Contacts, text and color | 11.242 | 3.397 | 2.615 | 3.955 | 3.004 |
| Steward, 128-bit request IDs | 26.198 | 1.125 | 1.016 | 1.270 | 1.105 |
| Steward, small request IDs | 6.834 | 1.097 | 1.067 | 1.204 | 1.107 |
| Steward, response body alone | 1.050 | 0.749 | 0.778 | 0.789 | 0.818 |
| Presence display | 0.551 | 0.431 | 0.191 | 0.488 | 0.316 |
| Presence key | 5.561 | 3.105 | 2.873 | 3.263 | 3.249 |
| Presence action | 7.227 | 4.340 | 3.969 | 4.645 | 4.502 |

Across the two loom widths, Contacts with distinct dates and colors takes 20.8–21.7% less time with the reader. Presence display takes 35.2–55.7% less. Timing the Steward response-body control alone costs 3.5–3.9% more.

Proportional memory (PSS) sums the king and worker in MiB. Each application runs alone on its own copy of each executable. Values are medians over five warm rounds. The pre-merge columns also measure the object reader against its preceding review.

| Application | Develop 32 | Prior review 32 | Reader before merge 32 | Control 32 | Review 32 | Control 64 | Review 64 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Contacts | 308.01 | 272.25 | 272.47 | 290.75 | 290.91 | 402.35 | 402.85 |
| Steward | 296.94 | 225.62 | 225.83 | 240.58 | 240.65 | 302.44 | 302.64 |
| Presence | 291.91 | 215.87 | 216.07 | 229.18 | 229.36 | 279.72 | 279.98 |

The reader adds 0.07–0.50 MiB PSS against its matched control across these applications and loom widths. For Contacts, the whole 32-bit merge uses 18.43 MiB more than the pre-merge reader and 17.10 MiB less than develop.

Each binary prepares its own post-roll snapshot for the recorded compiler commands. Values are median user CPU seconds and peak RSS in MiB across six runs rotating three physical cores.

| Workload | Develop CPU / RSS | Pre-merge review CPU / RSS | Merged review CPU / RSS |
|---|---:|---:|---:|
| Self-hosted Hoon | 13.09 / 224.3 | 3.19 / 218.2 | 3.25 / 224.3 |
| Lull | 10.55 / 230.9 | 1.85 / 231.6 | 1.90 / 237.7 |

Checkpoint replay measures process wall seconds and peak RSS in MiB from event 234 through 249. Each binary first replays event 233 and saves its own snapshot. The six measured runs rotate the three builds across cores.

| Workload | Develop wall / RSS | Pre-merge review wall / RSS | Merged review wall / RSS |
|---|---:|---:|---:|
| Events 234–249 | 1.120 / 207.3 | 0.560 / 192.2 | 0.560 / 200.0 |

Develop and both merged loom widths produce the same nine application products, all 51 callback and schema checks, and all 784 nested Nock products. They agree byte for byte on the canonical lengths and SHA-256 hashes of the bootstrap and 155 replay products (33,279,069,693 bytes hashed per build). The installed native suites pass on both loom widths. Both widths also pass the jet and ownership tests under AArch64 emulation. On the 64-bit host allocator test, Linux needs `MAP_NORESERVE` on the test’s 1 TiB virtual reservation under its current overcommit settings.

<a id="change-7d869d09ec"></a>

### Presence decoding with upstream sand accounting

The merge brings in develop’s ownership test for nouns in a road’s sand. The timing comparison uses four builds and two independent Kelvin 135 fake ship boots per build. Each ship compiles the public Presence decoder through Clay. The table gives median milliseconds in boot 1 / boot 2 over 16 measured rounds per boot after warmup. The builds rotate on one physical core. Each row checks the complete jammed product across all four builds. [Presence decoder](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/presence-json.hoon) · [Upstream change](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8) · [Preceding review](https://github.com/yapishu/vere/commit/2cdb998d80b1a97232d330c6ad5854d75b72001c) · [Merged review](https://github.com/yapishu/vere/commit/7d869d09ecb94e97e54fae2b0c66fafaebf9db2a)

| Workload, 256 inputs | Develop 32 | Preceding review 32 | Merged review 32 | Merged review 64 |
|---|---:|---:|---:|---:|
| Complete Presence action | 7.409 / 7.051 | 4.143 / 3.865 | 4.090 / 3.881 | 4.605 / 4.016 |
| Presence key | 5.776 / 5.380 | 2.939 / 2.814 | 2.944 / 2.790 | 3.383 / 2.847 |
| Presence display | 0.544 / 0.522 | 0.191 / 0.172 | 0.198 / 0.171 | 0.266 / 0.220 |
| Distinct context paths, parser alone | 4.406 / 4.395 | 2.059 / 1.955 | 2.230 / 1.960 | 2.319 / 2.000 |
| Topic, parser alone | 1.329 / 1.323 | 0.907 / 0.860 | 0.890 / 0.853 | 0.910 / 0.810 |

The generated actions and keys vary the ship and topic and share the context path `/chat/room`. The separate path case parses 256 distinct cords. It takes 8.3% longer than preceding review in boot 1 and 0.3% longer in boot 2.

Median combined king and worker PSS in MiB is 291.84 / 291.86 on develop, 230.01 / 229.62 on preceding review, 229.62 / 230.03 on merged review at 32 bits, and 280.79 / 280.79 at 64 bits. The action timing and memory differences against develop measure the full review stack.

Develop and both merged loom widths produce identical byte streams on 784 nested Nock cases. All three agree on the canonical jam lengths and SHA-256 digests of the bootstrap core, 138 cold-replay products, and 17 checkpoint products, totaling 33,279,069,693 bytes per build. All 25 native suite runs pass on the 32-bit loom. On the 64-bit loom, 24 pass directly and the allocator test passes when its 1 TiB virtual reservation uses Linux `MAP_NORESERVE`.

<a id="change-e7146598bc"></a>

### Searching consecutive byte windows in atoms

A Nock loop advances an offset, compares a byte slice with a fixed atom and returns a literal on success or exhaustion. Vere recognizes this formula when it compiles or restores a program. It records the limit axis in two bytes of existing header padding. Once the comparison, slice and recursive calls resolve, Vere verifies their live drivers and searches the original atom bytes directly. Partial windows, substituted drivers and effectful formulas follow ordinary Nock evaluation. The saved program executes on the preceding review. [Implementation e7146598bc](https://github.com/yapishu/vere/commit/e7146598bc8fb709d1f1489a282d6fe4ac58e2a4) · [LLVM loop idiom recognition](https://llvm.org/doxygen/LoopIdiomVectorize_8cpp_source.html)

Each Kelvin 135 fake ship compiles the public Notes search through Clay. A notebook contains 4,096 records with a 100-note scan budget. The bodies cycle through 128 distinct lines from Tlon documentation. The absent term is `zqxj`. The common term `the` matches 85 of the 100 notes. The first-byte and last-offset cases add the same term to each body. Titles and bodies in the short control have five bytes. The table gives median milliseconds for two independent boots, each with 16 measured rounds after warmup. All five builds rotate on one physical core per series. The hash of the complete jammed result agrees for every row. [Notes search](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/notes.hoon#L3130-L3189) · [Documentation inputs](https://github.com/tloncorp/tlon-apps/tree/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/docs)

| Workload | Develop 32 | Previous review 32 | Search 32 | Previous review 64 | Search 64 |
|---|---:|---:|---:|---:|---:|
| Absent term | 26.505 / 25.848 | 11.953 / 11.802 | 5.504 / 5.569 | 11.789 / 11.938 | 5.673 / 5.728 |
| Common term | 19.799 / 19.777 | 7.274 / 7.171 | 5.648 / 5.491 | 7.242 / 7.364 | 5.728 / 5.561 |
| Match at first byte | 17.790 / 17.677 | 5.825 / 5.934 | 5.761 / 5.723 | 5.764 / 5.917 | 5.830 / 5.795 |
| Match at last offset | 26.454 / 26.219 | 12.169 / 12.059 | 5.821 / 5.758 | 12.088 / 12.473 | 5.926 / 5.726 |
| Five-byte notes | 11.374 / 11.559 | 1.349 / 1.286 | 1.325 / 1.284 | 1.437 / 1.435 | 1.371 / 1.502 |
| Zero scan budget | 10.175 / 10.105 | 0.178 / 0.203 | 0.194 / 0.204 | 0.246 / 0.230 | 0.219 / 0.220 |
| Lowercase 128 lines | 3.975 / 4.007 | 1.956 / 1.976 | 1.953 / 1.995 | 1.765 / 1.768 | 1.794 / 1.810 |

The body fixture traverses Markdown files under `docs/` in path order and keeps distinct, trimmed ASCII lines of 64–512 bytes that begin with a letter. It takes the first 128 lines at a stride of `max(1, count // 128)` and assigns them by note ID modulo 128.

On separate boots from a checkpoint containing the preceding review’s compiled search gate, the 32-bit miss takes 11.675 → 5.473 ms and the common term takes 7.111 → 5.465 ms over 16 measured rounds. Develop and the preceding review also reopen a checkpoint saved by the candidate and reproduce its common-term result. Develop rebuilds its bytecode on reopen. In a separate paired comparison over 28 measured rounds, the five-byte search takes 5.6% less time on the 32-bit loom and 2.0% less on the 64-bit loom.

Channels uses a different loop that conditionally lowercases each slice inside the comparison. Across twelve measured rounds on one efficiency core, a case-sensitive miss over the same 128 lines takes 13.354 ms on the preceding review and 13.652 ms on the candidate. A case-insensitive miss takes 66.046 and 65.837 ms, respectively. [Channels search](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/channels.hoon#L3504-L3525)

Median combined king and worker PSS in MiB is 298.07 / 298.07 on develop 32, 238.25 / 238.26 on previous review 32, 238.94 / 238.98 on search 32, 293.21 / 293.21 on previous review 64, 293.37 / 293.38 on search 64. These figures include the prepared notebooks.

Across twelve alternating single-core runs per 32-bit build, the self-hosted Hoon capture takes 2.480 → 2.506 s inside the event. The Lull capture takes 1.377 → 1.397 s. Checkpoint replay of events 234–249 takes 0.365 → 0.365 s wall time over six runs per build, with the initial binary roll outside timing.

Develop and both candidate loom widths agree on the 784-case canonical Nock trace and the canonical jam lengths and SHA-256 hashes for the bootstrap core, 138 cold-replay products, and 17 checkpoint products (33,279,069,693 bytes per build). Focused tests exercise the last possible match, embedded zero bytes, partial and empty windows, substituted and disabled jets, and a recursive edge that logs on each step. All 25 native suite runs pass on the 32-bit loom. On the 64-bit loom the allocator test uses Linux `MAP_NORESERVE` for its 1 TiB virtual mapping, and the other 24 pass directly.

<a id="change-3c9ac11b47"></a>

### Mapping fixed-width atom blocks without temporary lists

Hoon’s `+run` splits an atom into blocks, calls a gate on each block, then packs the results. Vere recognizes the Nock formula for this composition when compiling or restoring bytecode. It checks the literal constructors and live `+rip`, `+turn` and `+rep` drivers before reading the input directly. The callback executes once per block in low-to-high order. For direct atoms that fit in a block, Vere allocates an output slab only on the first changed value. If a result needs the ordinary packing rules or the callback changes the packer, the original packer receives all the callback products. [Implementation 3c9ac11b47](https://github.com/yapishu/vere/commit/3c9ac11b475616e05cb3f24b9a668d0a71be6e47) · [Stream fusion, Coutts, Leshchinskiy and Stewart](https://www.cs.tufts.edu/~nr/cs257/archive/duncan-coutts/stream-fusion.pdf)

The public Channels `+find` lowercases each candidate slice for a case-insensitive search. On the absent term, the preceding review splits and repacks 20,906 atoms while testing 20,778 slices across 128 distinct lines from Tlon documentation. The case-sensitive query tests the same slices with zero splits and repacks. On a separate instrumented 32-bit run of the absent-term search, 20,905 calls stream 83,620 blocks through the callback. 1,729 calls allocate an output slab for changed bytes and 19,176 calls reuse the input atom. The ordinary split would construct one list cell per input block. [Channels search](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/channels.hoon#L3504-L3542)

Clay compiles the public search arms on Kelvin 135 fake ships. Each DM story wraps one of the same lines in bold and inline code and includes a rule and a link. The absent term is `zqxj`. The term `the` matches 110 of the 128 lines case-insensitively. Values are median milliseconds after one warmup, with 24 measured Channels rounds and 20 DM rounds per build. The builds rotate on the same physical core. Each timing covers the complete list of search results. The last column gives the reduction against the preceding review at each loom width. [DM story matcher](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/dm.hoon#L572-L627) · [Text selection](#change-e7146598bc)

| Search | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Channels, case-insensitive miss | 53.748 | 36.943 | 32.827 | 37.614 | 32.301 | +11.1% / +14.1% |
| Channels, case-insensitive hit | 13.088 | 9.306 | 8.263 | 9.622 | 8.320 | +11.2% / +13.5% |
| DM story, miss | 59.700 | 41.340 | 36.909 | 42.379 | 37.208 | +10.7% / +12.2% |
| DM story, hit | 14.079 | 10.128 | 9.019 | 10.452 | 9.062 | +10.9% / +13.3% |
| Channels, case-sensitive miss | 10.467 | 7.418 | 7.476 | 7.587 | 7.538 | -0.8% / +0.6% |
| Channels, case-sensitive hit | 3.035 | 2.325 | 2.402 | 2.543 | 2.482 | -3.3% / +2.4% |

The king and worker have the following median combined PSS in MiB.

| Search | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 |
|---|---:|---:|---:|---:|---:|
| Channels | 290.57 | 227.82 | 228.20 | 278.64 | 278.43 |
| DM stories | 294.67 | 236.55 | 236.21 | 292.68 | 292.98 |

On an existing 32-bit pier saved by the preceding review, 20 measured rounds take 41.565 → 36.791 ms for a case-insensitive miss and 10.844 → 9.445 ms for a hit. Develop and preceding review also open the candidate’s saved pier and reproduce all four Channels results. Develop recompiles the saved bytecode on reopen.

A single bytewise identity map over the joined text takes 0.186 → 0.200 ms and 0.266 → 0.287 ms on the 32- and 64-bit looms, respectively. Mapping every byte to zero takes 0.229 → 0.256 ms and 0.364 → 0.353 ms. Lowercasing the input as 128 separate atoms takes 1.762 → 1.612 ms and 1.708 → 1.472 ms. Each of these comparisons uses 14 measured rounds per build. The 32-bit self-hosted Hoon and Lull captures take 2.444 → 2.442 s and 1.383 → 1.362 s inside the event over 12 alternating trials per build. Checkpoint replay through events 234–249 takes 0.370 → 0.385 s wall time over eight trials per build, with the binary roll outside timing.

Both loom widths match develop’s 784 canonical nested Nock traces and the jam lengths and SHA-256 hashes of the bootstrap core, 138 cold-replay products and 17 checkpoint products (33,279,069,693 bytes per width). A custom gate named `run` returns its literal 42 on all builds. The native regression disables the packer during a callback and checks its full input, including leading zeroes and values wider than the block. A 32-bit run with a 512 MiB atom and substituted constructors returns 881 on develop, preceding review and review. All 25 native suite runs pass at 32 bits. At 64 bits, the allocator test uses Linux `MAP_NORESERVE` for its 1 TiB virtual mapping and the other 24 pass directly.

<a id="change-68730d6f00"></a>

### Translating verified byte ranges in Nock callbacks

Vere recognizes a byte callback that compares its sample against two literal bounds, adds or subtracts a constant inside the interval and returns the sample outside it. The interval may include or exclude either endpoint. The runtime checks the actual comparison and arithmetic drivers in the callback’s library and proves that every translated byte stays in 0–255. The block mapper can then select the input or translated byte directly. A substituted constructor, an observable hint, a scry or a possible arithmetic failure takes the ordinary callback path. The check runs once per input atom and stores no callback results. [Implementation 68730d6f00](https://github.com/yapishu/vere/commit/68730d6f00c6cac58d169c7ca81b841e811b1ff7) · [If-conversion, Allen et al.](https://doi.org/10.1145/567067.567085)

On the preceding review, 91 of 181 worker CPU samples from five case-insensitive Channels misses fall inside the byte callback. A separate instrumented candidate resolves 20,904 of 20,905 eligible block maps and computes 83,616 byte results directly. The case-sensitive query never enters the block mapper. [Channels search](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app/channels.hoon#L3504-L3542) · [DM story matcher](https://github.com/tloncorp/tlon-apps/blob/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/lib/dm.hoon#L572-L627)

Each Kelvin 135 fake ship compiles the public search arms through Clay. The term `the` occurs in 110 of the 128 distinct text lines, ignoring case. The term `zqxj` is absent. The DM fixture places each line inside bold and inline code and includes a rule and a link. Each build runs on the same physical core. Values are median milliseconds over 24 measured Channels rounds, 20 DM rounds and 14 byte-transform rounds after warmup. Each search timing covers the complete result list. [Input selection and story structure](#change-3c9ac11b47)

| Workload | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 | Less time vs. prior, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Channels, case-insensitive miss | 53.606 | 32.740 | 20.044 | 32.373 | 20.468 | +38.8% / +36.8% |
| Channels, case-insensitive hit | 13.132 | 8.213 | 5.788 | 8.328 | 6.088 | +29.5% / +26.9% |
| DM story, miss | 59.522 | 36.869 | 22.635 | 36.906 | 23.973 | +38.6% / +35.0% |
| DM story, hit | 13.973 | 9.088 | 6.371 | 9.055 | 6.721 | +29.9% / +25.8% |
| Channels, case-sensitive miss | 10.377 | 7.500 | 7.486 | 7.481 | 7.612 | +0.2% / -1.8% |
| Channels, case-sensitive hit | 3.034 | 2.392 | 2.353 | 2.568 | 2.567 | +1.6% / +0.1% |
| Translate digits in 128 text lines | 3.958 | 1.677 | 0.347 | 1.526 | 0.354 | +79.3% / +76.8% |
| Uppercase 32 complete byte alphabets | 1.351 | 0.615 | 0.052 | 0.560 | 0.068 | +91.5% / +87.9% |
| Identity on the same alphabets | 0.205 | 0.038 | 0.041 | 0.038 | 0.040 | -7.9% / -5.3% |
| Wide callback results on the same alphabets | 2.200 | 1.018 | 1.065 | 0.944 | 0.968 | -4.7% / -2.6% |

The digit callback subtracts 48 from bytes in 48–57. The uppercase callback subtracts 32 from bytes in 97–122. The wide-result control includes a sum above 255. Median combined king and worker PSS is measured in MiB.

| Workload | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 |
|---|---:|---:|---:|---:|---:|
| Channels | 290.58 | 227.74 | 228.27 | 278.03 | 278.38 |
| DM stories | 294.69 | 236.47 | 236.42 | 292.33 | 292.69 |

On a 32-bit pier saved by the preceding review, the case-insensitive miss takes 34.199 → 20.765 ms and the hit takes 8.804 → 6.221 ms over 16 measured rounds. Develop and preceding review also reopen the candidate’s saved pier and reproduce all four query results. The 32-bit self-hosted Hoon and Lull captures take 2.441 → 2.458 s and 1.376 → 1.365 s inside the event across 12 alternating trials per build. Checkpoint replay of events 234–249 takes 0.380 → 0.380 s wall time over eight trials per build, with the initial binary roll outside timing.

An independent Python implementation computes the expected output bytes, canonical jam and SHA-256 for ten workloads. All five binaries match, including reversed subtraction, a zero high byte, results wider than a byte, and callbacks that scry a present and an absent Clay path. Each binary also reproduces the same protected subtraction failure and emits all nine expected log messages across three invocations. The native tests check every byte for inclusive and exclusive intervals with addition and subtraction, disable each arithmetic driver in turn, and substitute a constructor that returns 177. All 25 native suite runs pass on each loom width. The 64-bit allocator test uses Linux `MAP_NORESERVE` for its 1 TiB virtual mapping. The focused Nock compiler suite also passes under AArch64 Linux emulation. Both loom widths match develop’s 784 canonical Nock traces and the jam lengths and SHA-256 hashes of the bootstrap core, 138 cold-replay products and 17 checkpoint products (33,279,069,693 bytes per width).

<a id="change-a1a7de2b0c"></a>

### Mapping byte ranges over noun lists and sharing the unchanged suffix

The `+turn` jet recognizes a callback that checks a byte interval and returns its sample outside that interval. If every list element falls outside the bounds, the input list is the answer. When the callback applies a verified addition or subtraction inside the interval, Vere copies through the last changed element and shares the remaining tail. It checks the actual comparison and arithmetic drivers. If an element reaches an unverified branch, exceeds a byte or is a cell, Vere runs the ordinary gate loop from the beginning. An improper tail takes the same path. The check uses constant auxiliary space and stores no callback results. [Implementation a1a7de2b0c](https://github.com/yapishu/vere/commit/a1a7de2b0cb2d599a3dd375c99ee4b51add25e85) · [Atom-block implementation](#change-68730d6f00) · [Persistent linked structure, Driscoll et al.](https://www.cs.cmu.edu/~sleator/papers/making-data-structures-persistent.pdf)

The Harness benchmark compiles the public `+scan` arm and its helpers on Kelvin 135 fake ships. Its 128 chronological rows use 128 distinct public text lines, with every eleventh row a tombstone. A search for `zqxj` exhausts the 64-row scan budget. The term `the` reaches the 20-hit limit after 35 rows. The empty query reads the 20 most recent rows and returns 18 messages. Each timing includes clipping, the JSON size check for matches and construction of the page, including its continuation cursor. The new build takes less time in all 80 paired searches with a nonempty query. [Harness history scan](https://github.com/tloncorp/tlon-apps/blob/aa8efb994fbf57c27fc2d20e39f6147159c05319/packages/harness/desk/lib/harness-tlon-history-page.hoon#L42-L93) · [Corpus selection](#change-3c9ac11b47)

The Eyre benchmark runs the complete `+find-channel-mode` arm over 256 GET and PUT request-header lists with mixed-case, lowercase and missing format values. The parser cases run stock `+unpack-header:http` and `+de-purl:html`. The valid fields have two comma-separated key/value pairs. The rejection control supplies a slash in its first token. Median times are milliseconds over 20 measured rounds per build and loom width after warmup. Each series rotates the builds on one physical core. [Eyre format selection](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/vane/eyre.hoon#L196-L205) · [HTTP field parser](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/lull.hoon#L757-L794) · [Stock tape conversion](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L4233-L4242)

| Workload | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 | Less time vs. prior, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Harness history page, absent term | 1.464 | 0.762 | 0.189 | 0.811 | 0.214 | +75.3% / +73.6% |
| Harness history page, common term | 1.762 | 0.399 | 0.175 | 0.429 | 0.197 | +56.0% / +54.1% |
| Harness history page, empty query | 1.071 | 0.096 | 0.097 | 0.111 | 0.110 | -0.5% / +1.4% |
| Eyre channel format, 256 request headers | 0.701 | 0.530 | 0.423 | 0.578 | 0.456 | +20.2% / +21.0% |
| HTTP token and parameter parsing, 256 valid fields | 19.290 | 10.431 | 10.056 | 10.842 | 10.383 | +3.6% / +4.2% |
| Reject 256 fields outside the token grammar | 9.640 | 5.439 | 4.531 | 5.649 | 4.726 | +16.7% / +16.3% |
| Parse 128 mixed-case HTTPS URLs | 15.430 | 8.581 | 8.505 | 8.800 | 8.718 | +0.9% / +0.9% |
| Lowercase 128 text lines | 3.536 | 1.468 | 0.193 | 1.557 | 0.239 | +86.9% / +84.6% |
| Uppercase 128 text lines | 4.641 | 1.857 | 0.214 | 2.002 | 0.284 | +88.5% / +85.8% |
| Lowercase 256 already-lowercase tapes | 0.595 | 0.318 | 0.107 | 0.367 | 0.186 | +66.3% / +49.3% |
| Convert 256 short cords to tapes | 0.015 | 0.011 | 0.010 | 0.019 | 0.019 | +9.1% / +0.0% |
| Add 300 to every byte of 256 tapes | 0.487 | 0.237 | 0.241 | 0.277 | 0.280 | -1.5% / -1.1% |

Median combined king and worker PSS is measured in MiB.

| Workload | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 |
|---|---:|---:|---:|---:|---:|
| Harness history pages | 293.71 | 234.76 | 235.07 | 289.17 | 289.02 |
| HTTP and tape workloads | 290.86 | 228.23 | 228.57 | 278.97 | 278.73 |

The separate case-insensitive Channels atom-block controls use 12 measured rounds per build. A miss takes 19.901 → 20.175 / 20.546 → 20.547 ms on the 32- and 64-bit looms, respectively. A hit takes 5.776 → 5.878 / 6.085 → 6.098 ms. The 32-bit self-hosted Hoon and Lull compiles take 2.445 → 2.437 s and 1.400 → 1.364 s across 12 alternating trials each. Checkpoint replay through events 234–249 takes 0.375 → 0.375 s across eight trials per build with the binary roll outside timing.

An independent implementation computes the canonical jam and SHA-256 of all nine HTTP and tape workloads and all three returned history pages, including the matched messages, scan count and continuation. Both loom widths match develop. A branch that scries a present or absent Clay path returns the corresponding value on every build. A logging branch emits all six expected messages across three rounds, and protected subtraction returns the same failure. Native tests check all 256 bytes, pointer sharing, a substituted constructor, inactive drivers, a cell element and an improper tail. All 25 native suite runs pass on each loom width. The 64-bit allocator test uses Linux `MAP_NORESERVE` for its 1 TiB virtual mapping. The Nock compiler suite also passes under AArch64 Linux emulation. Both loom widths reproduce develop’s 784 canonical Nock traces, the bootstrap core, 138 cold-replay products and 17 saved-pier products by jam length and SHA-256 (33,279,069,693 bytes per width). Develop and the preceding review reopen the 32-bit candidate checkpoint and reproduce all nine stored workloads.

<a id="change-e375b392f2"></a>
### Following ordered character parsers on one input

An ordered parser tries the left alternative first. When that parser rejects a character without consuming it, the right alternative starts at the same position. Vere recognizes the compiled choice and checks its literal constructor, registration site and active character worker. It can then try successive literals, ranges and masks directly on the input. An unknown parser receives the original nail, and its result is combined with the furthest position reached. The runtime uses the existing per-road gate table and program header. [Implementation e375b392f2](https://github.com/yapishu/vere/commit/e375b392f2b60382a9e89575e43a51813bfd069d) · [Ierusalimschy on ordered choice and lookahead](https://www.inf.puc-rio.br/~roberto/docs/peg.pdf)

The Kelvin 135 fake ships compile the original Tlon library arms through Clay. Metagrab expands either `../preview.png` or an absolute link for each of the 57 base URLs that the kernel accepts from 60 desk literals. HTTP utilities parses the path and query of all 60. The XML inputs are five SVG assets. The source parses, full URL parses and header cases call the stock kernel arms. The table gives medians in milliseconds across 18 measured rounds per build after one warmup. Builds alternate on the same physical core. Setup and hashing the complete products are outside the interval. The two review revisions share a version stamp for timing. Separate 32- and 64-bit builds stamped with the implementation commit reproduce all three application digests. [Metagrab](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/metagrab.hoon#L212-L269) · [HTTP utilities](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/http-utils.hoon#L13-L16) · [Develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8) · [Preceding review](https://github.com/yapishu/vere/commit/5b71076f637247e148a1f3f05b4e4f60a0df749d)

| Workload | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 | Less time vs. prior, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Metagrab, expand a relative link for 57 base URLs | 6.961 | 4.054 | 3.704 | 4.136 | 3.882 | +8.6% / +6.1% |
| Metagrab, expand an absolute link for 57 base URLs | 6.378 | 3.652 | 3.327 | 3.780 | 3.391 | +8.9% / +10.3% |
| HTTP utilities, parse 60 request targets | 4.032 | 2.199 | 2.009 | 2.291 | 2.062 | +8.6% / +10.0% |
| Parse 60 URL literals from Tlon desks | 6.421 | 3.739 | 3.224 | 3.687 | 3.311 | +13.7% / +10.2% |
| Parse five SVG assets as XML | 8.915 | 5.216 | 4.659 | 5.423 | 4.894 | +10.7% / +9.8% |
| Parse Clay source with `+ream` | 484.896 | 230.586 | 238.954 | 235.510 | 232.482 | -3.6% / +1.3% |
| Parse Lull source with `+ream` | 292.620 | 149.276 | 149.050 | 153.735 | 152.780 | +0.2% / +0.6% |
| Parse 128 mixed-case HTTPS URLs | 15.358 | 8.447 | 7.186 | 8.854 | 7.536 | +14.9% / +14.9% |
| Parse 256 valid HTTP fields | 19.312 | 10.037 | 9.564 | 10.584 | 9.918 | +4.7% / +6.3% |
| Reject 256 fields outside the token grammar | 9.725 | 4.529 | 4.581 | 4.812 | 4.709 | -1.1% / +2.1% |

Median combined king and worker PSS is measured in MiB.

| Workload | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 |
|---|---:|---:|---:|---:|---:|
| Metagrab and HTTP utilities | 289.99 | 228.14 | 227.68 | 277.57 | 277.17 |
| Desk URLs, SVGs, Clay and Lull | 293.95 | 237.42 | 237.10 | 294.00 | 293.60 |
| HTTP fields and mixed-case URLs | 290.47 | 227.73 | 227.34 | 277.58 | 277.15 |

The self-hosted Hoon compile takes 2.494 → 2.504 s and Lull takes 1.420 → 1.427 s across eight alternating pairs on the 32-bit loom. Checkpoint replay of events 234–249 takes 0.37 → 0.38 s wall time across six pairs, with the initial roll outside the interval.

All ten timed products agree with develop on both loom widths. An independent implementation matches the complete Metagrab and request-target outputs, and the full parse edges for all 256 byte values. Fallback tests cover earlier, later, and tied error positions, logging, present and absent Clay paths, malformed positions, and overflowing position counters. The 784 canonical Nock traces and every audited jam length and SHA-256 match develop across the bootstrap core, 138 cold-replay products and 17 saved-pier products, totaling 33,279,069,693 bytes per width. All 25 native suite runs pass per width, with Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB virtual mapping. The compiler tests also pass under AArch64 Linux emulation. Develop and the preceding review reopen the candidate’s 32-bit checkpoint and reproduce all three stored application workloads.

<a id="change-17e4938451"></a>
### Constructing sampled gates through interpreted arms

Building the stock URL grammar for 60 inputs takes 40,260 interpreted arm calls. Many of these calls construct a gate, install its sample, and immediately call another arm that constructs a gate. When both compiled arms are literal constructors and Vere verifies that the outer registration depends only on the battery and enclosing core, it builds the outer gate directly with the caller's sample. The inner constructor receives that complete core and performs its own registration. Other interpreted calls also skip a redundant program lookup when the registered core matches the exact battery already bound at the call site. The optimization adds no table or retained nouns. [Implementation 17e4938451](https://github.com/yapishu/vere/commit/17e49384514f9ab9d5e1e4bd027a598a61413563) · [Jonnalagedda et al. on the cost of composing parsers](https://sstucki.github.io/pubs/2014/10/20/JonnalageddaCSRO14oopsla/)

Kelvin 135 fake ships compile the public Metagrab and HTTP utilities libraries through Clay. Metagrab expands a link against 57 accepted base URLs from Tlon desk source. HTTP utilities parses the route and query of 60 request targets. The builds rotate on one physical core within each series. The tables give medians after one warmup, with the product hash outside the timed expression. Develop uses the 32-bit loom. The prior review includes the ordered-choice optimization. [Metagrab](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/metagrab.hoon#L212-L269) · [HTTP utilities](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/http-utils.hoon#L13-L16) · [Develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8) · [Prior implementation e375b392f2](https://github.com/yapishu/vere/commit/e375b392f2b60382a9e89575e43a51813bfd069d)

| Batch workload (ms) | Rounds | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 | Less time vs. prior, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Metagrab, expand a relative link for 57 base URLs | 18 | 7.006 | 3.857 | 3.401 | 3.890 | 3.532 | 11.8% / 9.2% |
| Metagrab, expand an absolute link for 57 base URLs | 18 | 6.468 | 3.462 | 2.995 | 3.471 | 3.106 | 13.5% / 10.5% |
| HTTP utilities, parse 60 request targets | 18 | 4.107 | 2.040 | 1.772 | 2.151 | 1.803 | 13.1% / 16.2% |
| Parse 128 mixed-case HTTPS URLs | 14 | 15.676 | 7.391 | 6.466 | 7.684 | 6.748 | 12.5% / 12.2% |
| Parse 256 valid HTTP fields | 14 | 19.607 | 9.779 | 8.774 | 10.025 | 9.268 | 10.3% / 7.5% |
| Reject 256 malformed HTTP fields | 14 | 9.730 | 4.736 | 4.130 | 4.908 | 4.364 | 12.8% / 11.1% |
| Parse 60 URL literals from Tlon desks | 12 | 6.654 | 3.333 | 2.900 | 3.553 | 3.208 | 13.0% / 9.7% |
| Parse five SVG assets as XML | 12 | 9.014 | 4.768 | 4.494 | 5.146 | 5.080 | 5.8% / 1.3% |
| Parse Clay source with `+ream` | 12 | 461.411 | 226.593 | 220.144 | 237.027 | 230.472 | 2.8% / 2.8% |
| Parse Lull source with `+ream` | 12 | 298.212 | 148.749 | 143.663 | 156.335 | 157.047 | 3.4% / −0.5% |

The single-call series rotates through the same URLs over 60 measured rounds. Each Dojo expression selects one input and makes one application call. Times are microseconds.

| Single call (µs) | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 | Less time vs. prior, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Metagrab, relative link | 278.5 | 208.5 | 207.5 | 237.5 | 232.5 | 0.5% / 2.1% |
| Metagrab, absolute link | 257 | 193 | 179 | 220 | 211 | 7.3% / 4.1% |
| HTTP utilities, request target | 187.5 | 131 | 118 | 146.5 | 144 | 9.9% / 1.7% |

Median combined king and worker PSS is measured in MiB.

| Workload | Develop 32 | Prior 32 | Review 32 | Prior 64 | Review 64 |
|---|---:|---:|---:|---:|---:|
| Metagrab and HTTP utilities, batches | 286.66 | 224.19 | 223.75 | 273.57 | 272.79 |
| HTTP fields and mixed-case URLs | 287.12 | 223.52 | 223.37 | 273.55 | 272.88 |
| Desk URLs, SVGs, Clay and Lull | 293.94 | 237.47 | 236.97 | 293.62 | 293.28 |
| Metagrab and HTTP utilities, single calls | 290.28 | 229.39 | 228.66 | 278.86 | 278.05 |

Two 32-bit series alternate the prior and review binaries over eight pairs for each compile and six pairs for checkpoint replay. The table gives median seconds. The replay covers events 234–249 with the initial binary roll outside the timed interval.

| Workload | First series, prior → review | Repeat, prior → review |
|---|---:|---:|
| Self-hosted Hoon compile | 3.134 → 3.017 | 2.762 → 2.676 |
| Lull compile | 1.691 → 1.550 | 1.513 → 1.452 |
| Checkpoint replay, wall time | 0.505 → 0.465 | 0.410 → 0.400 |

Each timed product matches develop on both loom widths. In a live Clay test, the same compiled gate chooses a parser by scrying an explicitly supplied path. When the file is absent, added and removed, its results for the two input characters change from `[| &]` to `[& |]` and back on all three builds. An independent jam implementation checks the parser edges for all 256 byte values, empty input and newline. The fallback cases agree on error positions, hard failures and the number of log messages.

All 25 native suite runs pass per loom width. The 64-bit allocator test uses Linux `MAP_NORESERVE` for its 1 TiB virtual mapping. The compiler suite also passes under AArch64 Linux emulation. Both loom widths reproduce develop’s 784 canonical Nock traces and the canonical jam lengths and SHA-256 hashes of the bootstrap core, 138 cold-replay products and 17 saved-pier products, totaling 33,279,069,693 bytes per width. Develop and the preceding review reopen a checkpoint written by the 32-bit implementation and reproduce all three stored application results.

<a id="change-2daa7b204a"></a>

### Reusing the first interpreted binding of a gate builder

A Nock 8 binding can call an arm on the current subject before the caller builds the rest of a gate. Vere observes that first arm and its interpreted callees. A subsequent call can reuse the bound noun when the whole input core is equal, the virtual namespace is identical and the recorded dispatch and registration sites remain valid. A scry, native call, memo hint or changed registration during the observation disqualifies it. The caller continues from the binding and executes its later calls normally. The existing road memo holds one entry. [2daa7b204a](https://github.com/yapishu/vere/commit/2daa7b204aeee4dc87690f7233737f57b260b1cd) · [Acar, Blelloch and Harper on selective memoization](https://www.cs.cmu.edu/~blelloch/papers/ABH03.pdf)

**Live fake ships.** The figures are median milliseconds on Kelvin 135. Each width runs on the same pinned core in a separate series. The Metagrab and HTTP utilities cases use 20 timed rounds and the desk, SVG, Clay and Lull cases use 12. Each series discards its warm-up round, alternates binary order and checks every complete product outside the timer. Positive percentages mean less time against the preceding review.

| Workload | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Metagrab, relative link against 57 base URLs | 7.045 | 3.475 | 2.831 | 3.664 | 2.953 | +18.5% / +19.4% |
| Metagrab, absolute link against 57 base URLs | 6.497 | 3.057 | 2.510 | 3.244 | 2.595 | +17.9% / +20.0% |
| Parse 60 desk URLs | 6.567 | 2.958 | 2.390 | 3.156 | 2.362 | +19.2% / +25.2% |
| Metagrab, one relative link | 0.263 | 0.194 | 0.200 | 0.229 | 0.246 | -3.1% / -7.4% |
| Metagrab, one absolute link | 0.257 | 0.179 | 0.197 | 0.218 | 0.224 | -9.7% / -2.3% |
| HTTP utilities, one request target | 0.198 | 0.130 | 0.132 | 0.138 | 0.145 | -1.5% / -5.1% |
| HTTP utilities, 60 request targets | 4.130 | 1.768 | 1.785 | 1.897 | 2.012 | -1.0% / -6.1% |
| Parse five SVG documents | 9.067 | 4.599 | 4.574 | 5.242 | 5.088 | +0.6% / +2.9% |
| Parse the Clay source | 483.185 | 235.671 | 226.718 | 231.724 | 238.111 | +3.8% / -2.8% |
| Parse the Lull source | 313.549 | 147.956 | 148.427 | 152.206 | 149.165 | -0.3% / +2.0% |

Repeated construction within a batch accounts for the gain. In this series the single requests cost an additional 2–18 microseconds on the 32-bit loom and 5–17 microseconds on the 64-bit loom. Across the six Metagrab and HTTP cases, median combined king and worker PSS moves from 224.8 to 224.6 MiB on the 32-bit loom and measures 277.2 MiB on both 64-bit builds at this precision. Develop uses 290.2 MiB on the 32-bit loom. Across the four desk, SVG and source workloads, PSS moves from 237.2 to 236.9 MiB on the 32-bit loom and from 293.3 to 293.5 MiB on the 64-bit loom.

**Compiler and replay controls.** Four alternating pairs put self-hosted Hoon at 2.827 s on the preceding review and 2.788 s on this change. Compiling Lull takes 1.668 and 1.599 s. Six checkpoint replay pairs through events 234–249 take 0.990 and 0.995 s wall time. Each binary rolls its own checkpoint before timing.

**Correctness.** On each loom width, a focused test observes all 48 handler calls from a nested scry across two virtual namespaces. A pure binding returns the same cell on a repeat and the correct new value when its input changes. Both widths match develop’s 784 canonical Nock traces and the canonical jam lengths and SHA-256 of the bootstrap core, 138 cold-replay products and 17 checkpoint products (33,279,069,693 bytes per width). Develop and the preceding review reopen the candidate’s checkpoint, reproduce all six application results, and recover the stored 57-link list. An independent jam encoder agrees with the absolute-link batch. All 25 native suite runs pass on each width, with Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB virtual reservation. The compiler suite also passes under AArch64 Linux emulation.

<a id="change-8900826734"></a>

### Resuming an interpreted gate builder at its final call

When a Nock 8 gate builder repeats with an equal input core on the same road and in the same virtual namespace, Vere can resume at the builder’s last ordinary kick. An eligible evaluation records the interpreted calls that lead to that point and retains up to eight noun operands in the road’s existing memo slot. An earlier scry, native call or untracked operation disqualifies the observation. Dispatch and registration changes invalidate the saved work. On a hit, the interpreter restores the operands and runs the final kick and the rest of the original bytecode. [8900826734](https://github.com/yapishu/vere/commit/8900826734d1fb37abe23c1d146c13cbdce19c92) · [Acar, Blelloch and Harper on selective memoization](https://www.cs.cmu.edu/~blelloch/papers/ABH03.pdf) · [Clinger, Hartheimer and Ost on copying stack state](https://doi.org/10.1145/62678.62692)

**Live fake ships.** The figures are median milliseconds on Kelvin 135. Each width runs on the same pinned core in a separate series. The Metagrab and HTTP utilities cases use 20 timed rounds and the desk, SVG, Clay and Lull cases use 12. Each series discards its warm-up round, alternates binary order and checks every complete product outside the timer. Positive percentages mean less time against the preceding review.

| Workload | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Metagrab, relative link against 57 base URLs | 7.123 | 2.991 | 2.538 | 3.248 | 2.457 | +15.2% / +24.4% |
| Metagrab, absolute link against 57 base URLs | 6.649 | 2.651 | 2.225 | 2.736 | 2.361 | +16.1% / +13.7% |
| Parse 60 desk URLs | 6.722 | 2.296 | 1.819 | 2.475 | 1.976 | +20.8% / +20.2% |
| Metagrab, one relative link | 0.334 | 0.252 | 0.269 | 0.338 | 0.334 | -7.0% / +1.2% |
| Metagrab, one absolute link | 0.309 | 0.237 | 0.244 | 0.296 | 0.270 | -3.2% / +9.1% |
| HTTP utilities, one request target | 0.220 | 0.159 | 0.174 | 0.191 | 0.202 | -9.4% / -5.8% |
| HTTP utilities, 60 request targets | 4.293 | 1.847 | 2.112 | 2.236 | 2.317 | -14.4% / -3.6% |
| Parse five SVG documents | 9.293 | 4.732 | 5.013 | 5.258 | 5.489 | -5.9% / -4.4% |
| Parse the Clay source | 508.913 | 234.111 | 244.489 | 240.431 | 248.183 | -4.4% / -3.2% |
| Parse the Lull source | 337.716 | 149.730 | 156.877 | 155.760 | 162.462 | -4.8% / -4.3% |

A counting build observes 53–54 prefix hits among 56 eligible calls per relative-link batch, 48–55 among 56 per absolute-link batch, and 57–58 among 59 per desk URL batch. The HTTP request-target batch makes zero eligible calls. Its timings measure the cost on a path that receives no reuse.

A second series uses new fake ships on another pinned core after the replay audits finish, with 30 timed application rounds and 12 source and desk rounds. Relative-link expansion changes by +19.0% / +19.0%, absolute-link expansion by +16.4% / +21.8% and the 60 desk URLs by +18.2% / +21.3% against the preceding review. The 60 HTTP request targets change by -4.4% / -2.8%, the five SVGs by -1.7% / -2.3%, Clay parsing by -2.4% / +2.4% and Lull parsing by -2.7% / -5.7%. Positive figures mean less time, in 32-bit / 64-bit order.

Across the six Metagrab and HTTP workloads, median combined king and worker PSS is 290.3 MiB on develop, 226.7 and 227.5 MiB on the two 32-bit reviews, and 277.3 and 277.4 MiB on the two 64-bit reviews. Across the desk, SVG, Clay and Lull workloads, the corresponding figures are 293.9, 236.9, 237.0, 293.2 and 293.5 MiB.

The entry holds at most eight operand references. Each keeps its reachable noun alive while the entry is retained.

**Compiler and replay controls.** In four alternating pairs after the replay audits, self-hosted Hoon takes 2.562 s on the preceding review and 2.566 s on this change. Lull compilation takes 1.435 and 1.446 s. Six replay pairs through events 234–249 take 0.390 and 0.395 s wall time. Each binary rolls its own checkpoint before timing. An earlier series overlapping verification takes 3.065 and 3.018 s for Hoon, 1.684 and 1.796 s for Lull, and 0.535 and 0.505 s for replay.

**Correctness.** Both loom widths match develop’s 784 canonical Nock traces and the canonical jam lengths and SHA-256 digests of the bootstrap core, 138 cold-replay products and 17 checkpoint products (33,279,069,693 bytes per width). In a separate live run, an instrumented binary recomputes the prefix on all 556 hits and compares the saved operands and resume position before the final dispatch. Tests cover a gate builder with 259 call sites, a change of subject and scries before and at the final kick under two virtual namespaces. An effectful final arm logs on every invocation while a cell produced between the first and last calls retains its identity. On both stack orientations, the final native arm alternates between producing a new value and punting to its interpreted definition. A final call interrupted by SIGINT or a Nock exit propagates the expected failure and a retry succeeds. Develop and the preceding review reopen the release checkpoint and recover the saved 57-link result. An independent jam encoder agrees with the absolute-link batch. The 25 native suite runs pass on each width, with Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB virtual reservation. The compiler suite also passes under AArch64 Linux emulation and in the native CPU-debug build. Its allocation-counter test resolves the fallback gate program before measuring the two cells of a gate call.

<a id="change-6d97f982a6"></a>

### Following a character parser into a sequence

When an active `+just`, `+shim` or `+mask` is the first parser in `+plug`, `+pfix` or `+sfix`, Vere checks the character directly. On rejection the result contains the original position. On acceptance the existing sequencer calls the right parser with the remaining input and combines its result. The compiler recognizes the two sample edits and their call sites. Runtime checks verify the constructor and both active drivers before applying the rule. The specialization uses the existing call-site metadata. [6d97f982a6](https://github.com/yapishu/vere/commit/6d97f982a62cce167e171709b3c01024421083bc) · [Krishnaswami and Yallop on specializing parser combinators](https://doi.org/10.1145/3314221.3314625)

**Live fake ships.** Times are median milliseconds on Kelvin 135. Each loom width runs in a separate series on the same pinned core after replay verification. The Metagrab and HTTP cases have 24 measured rounds, and the source, SVG and desk cases have 12. Binary order rotates, the warm-up round is discarded and every complete product is hashed outside the timer. Positive percentages mean less time against the preceding review. [Preceding review](https://github.com/yapishu/vere/commit/320e5c4f5e025bb24a54cec2f4b6fcf5acdf7312) · [Develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8)

| Workload | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Metagrab, absolute link against 57 base URLs | 6.440 | 1.974 | 1.673 | 1.861 | 1.724 | +15.3% / +7.3% |
| Metagrab, relative link against 57 base URLs | 7.017 | 2.164 | 2.050 | 2.212 | 2.187 | +5.3% / +1.1% |
| Parse 60 desk URLs | 6.471 | 1.689 | 1.585 | 1.708 | 1.641 | +6.2% / +4.0% |
| Parse the Clay source | 461.814 | 224.709 | 213.788 | 241.131 | 213.965 | +4.9% / +11.3% |
| Parse the Lull source | 295.437 | 148.553 | 138.284 | 151.517 | 140.348 | +6.9% / +7.4% |
| Parse five SVG documents | 8.907 | 4.556 | 4.569 | 4.792 | 4.801 | -0.3% / -0.2% |
| HTTP utilities, 60 request targets | 4.022 | 1.746 | 1.719 | 1.812 | 1.791 | +1.5% / +1.2% |
| Metagrab, one relative link | 0.225 | 0.166 | 0.169 | 0.176 | 0.178 | -2.1% / -1.1% |
| Metagrab, one absolute link | 0.200 | 0.146 | 0.149 | 0.158 | 0.161 | -2.0% / -1.6% |
| HTTP utilities, one request target | 0.141 | 0.097 | 0.097 | 0.103 | 0.101 | -0.5% / +2.9% |

In a separate 32-bit measurement, two fake ships run the same executable with the sequence change enabled on one. Absolute-link expansion takes 16.5% less time, Clay parsing 7.0% and Lull parsing 7.6%. The two-source counting run observes 134,018 verified character-sequence calls on Clay and 93,374 on Lull.

Five more stock sources exercise the same sequence change in the initial implementation. Across ten measured rounds, reductions in parse time on 32- and 64-bit looms are Hoon +1.1% / +8.2%, Arvo -0.9% / +6.4%, Zuse -4.0% / +6.8%, Ames +4.0% / +3.3%, Eyre +9.5% / +6.2%. Each full syntax tree matches the preceding review.

Median combined king and worker PSS in MiB, in table-column order, is 290.4, 228.2, 228.0, 277.6, 277.4 across the application calls and 294.0, 237.2, 236.8, 293.3, 293.5 across the other four workloads.

**Compiler and replay controls.** In four alternating pairs, self-hosted Hoon takes 2.452 s and 2.432 s on the preceding review and this change respectively. Lull compilation takes 1.348 s and 1.391 s. In six checkpoint pairs, events 234–249 take 0.380 s and 0.370 s wall time. Each binary rolls its own checkpoint before measurement.

**Correctness.** An independent encoder agrees on every complete parse edge for the three sequencers over 256 inputs, including empty input, newline, a second-character mismatch and remaining tape. The right parser observes each live virtual namespace in a focused test with 48 scry handler calls at each loom width. Both widths match develop on 784 canonical Nock traces and the canonical jam lengths and SHA-256 digests of the bootstrap core and 155 replay products, covering 33,279,069,693 bytes per width. Develop and the preceding review open the release's saved ship, reproduce its application results and recover the stored 57-link list. All 25 native suite runs pass on both widths, using Linux `MAP_NORESERVE` for the 64-bit allocator test's 1 TiB virtual reservation. The Nock compiler suite also passes under AArch64 Linux emulation.

<a id="change-d7141e020a"></a>

### Rejecting a parser at its first character

Vere inspects the next character before it enters a composite parser. A sequence can reject immediately when its left rule must fail at the starting position. An ordered choice can do so when both rules must fail there. The same reasoning applies through `+cold`, `+cook`, `+stag` and `+here`, whose result transformations run on success. The runtime verifies the active constructors and workers, inspects at most eight rules per prediction and leaves possible matches and later failure positions to the parser. Each prediction uses the current call’s stack. The approach draws on the use of first sets in predictive parser combinators. [Implementation](https://github.com/yapishu/vere/commit/d7141e020a8ead5d8999ca6847e1aad3b106b593) · [Krishnaswami and Yallop, PLDI 2019](https://doi.org/10.1145/3314221.3314625)

**Live fake ships.** Median milliseconds on Kelvin 135. Each row compares binaries on the same pinned core at its loom width, rotates their order, discards the warm-up round and checks the SHA-256 of the full jammed result outside the timer. The five Tlon cases parse the final Hoon expression of each public agent with `+ream`, after its Ford imports and declarations. They cover 384,017 bytes of source in total. The agent, stock source, Clay/Lull/SVG/URL, and Metagrab/HTTP series use 12, 8, 14, and 18 measured rounds respectively. Positive percentages mean less time than the preceding review. [Tlon agent sources](https://github.com/tloncorp/tlon-apps/tree/78e1505fa13cb7fe7b31fba45b6d7824f8687b67/desk/app) · [Preceding review](https://github.com/yapishu/vere/commit/7bd06d917f88ee4de856ecfff8ef606dfb2f4915) · [Develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8)

| Workload | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Groups agent body | 442.767 | 179.401 | 170.277 | 181.496 | 157.870 | +5.1% / +13.0% |
| Channels agent body | 320.288 | 140.358 | 114.924 | 135.214 | 117.998 | +18.1% / +12.7% |
| Contacts agent body | 66.944 | 31.310 | 27.144 | 31.450 | 27.511 | +13.3% / +12.5% |
| Activity agent body | 141.360 | 63.591 | 56.060 | 64.678 | 56.978 | +11.8% / +11.9% |
| Metagrab agent body | 27.797 | 14.372 | 13.253 | 14.829 | 13.359 | +7.8% / +9.9% |
| Hoon source | 1222.504 | 564.982 | 470.542 | 549.918 | 467.613 | +16.7% / +15.0% |
| Arvo source | 137.520 | 66.166 | 57.244 | 67.545 | 60.552 | +13.5% / +10.4% |
| Zuse source | 541.668 | 244.418 | 202.064 | 253.315 | 210.559 | +17.3% / +16.9% |
| Ames source | 1145.897 | 487.791 | 410.375 | 497.375 | 455.033 | +15.9% / +8.5% |
| Eyre source | 339.000 | 162.657 | 146.679 | 162.762 | 146.416 | +9.8% / +10.0% |
| Clay source | 470.404 | 211.165 | 182.452 | 237.618 | 196.859 | +13.6% / +17.2% |
| Lull source | 297.543 | 139.521 | 118.840 | 146.033 | 128.290 | +14.8% / +12.1% |
| Five SVG documents | 8.989 | 4.590 | 4.611 | 4.839 | 6.046 | -0.5% / -25.0% |
| 60 desk URLs | 6.497 | 1.597 | 1.676 | 1.648 | 1.694 | -5.0% / -2.8% |
| Metagrab, one relative link | 0.216 | 0.165 | 0.170 | 0.190 | 0.189 | -2.7% / +0.3% |
| Metagrab, one absolute link | 0.197 | 0.146 | 0.155 | 0.160 | 0.167 | -6.5% / -4.1% |
| HTTP utilities, one request target | 0.137 | 0.095 | 0.103 | 0.109 | 0.108 | -9.0% / +0.5% |
| Metagrab, relative link against 57 bases | 6.920 | 2.055 | 2.082 | 2.173 | 2.202 | -1.3% / -1.3% |
| Metagrab, absolute link against 57 bases | 6.419 | 1.656 | 1.702 | 1.744 | 1.793 | -2.7% / -2.8% |
| HTTP utilities, 60 request targets | 4.062 | 1.736 | 1.784 | 1.780 | 1.801 | -2.8% / -1.2% |

Median combined king and worker PSS on the agent sources moves from 229.1 to 229.4 MiB on 32-bit and from 280.4 to 280.5 MiB on 64-bit. Develop uses 288.5 MiB on 32-bit. Across Metagrab and HTTP calls, PSS moves from 227.7 to 227.9 MiB on 32-bit, and both 64-bit builds use 277.0 MiB.

The same 32-bit executable, run with and without the prediction on two ships for 16 paired rounds, reduces parse time by 14.2% on Groups, 14.6% on Channels, 14.2% on Contacts, 13.4% on Activity and 11.0% on Metagrab. Both ships use 225.4 MiB median PSS. A separate instrumented 32-bit run observes 85,680 three-rule rejections on Clay and 64,317 on Lull.

**Sequential repeat.** Each loom width runs separately on the same physical core, with 13 measured pairs per workload. Parsing takes 8.4–20.2% less time across the five agent bodies on 32-bit and 9.4–13.2% less on 64-bit. Clay takes 14.5% / 15.8% less time and Lull 13.0% / 14.1% less. The URL batch takes 3.4% longer on 32-bit and 1.4% less time on 64-bit. The 64-bit SVG measurement varies most between series. The concurrent series gives 4.839 and 6.046 ms on the preceding and current reviews, and this sequential repeat gives 4.747 and 4.690 ms.

**Compilation and replay.** In six alternating pairs, self-hosted Hoon takes 2.440 s and 2.432 s on the preceding review and this change respectively. Lull compilation takes 1.403 s and 1.415 s. Checkpoint events 234–249 take 0.375 s and 0.370 s wall time after each binary rolls its own pier.

**Correctness.** At both loom widths, 768 complete parse results match an independent encoder for three grammars. The cases include end of input, newline, a later mismatch, ordered fallback, tagged values and remaining tape. A mapped rule calls its observable callback once on a match and zero times on a miss. Scry handlers return the active namespace's value on all 48 calls per width. Both widths match develop on 784 canonical Nock traces and on the jam lengths and SHA-256 digests of the bootstrap core and all 155 replay products, covering 33,279,069,693 bytes per width. Develop reopens a ship saved by the change and reproduces its stored 57-link list and application results. All 25 native suite runs pass per width, using Linux `MAP_NORESERVE` for the 64-bit allocator test's 1 TiB virtual reservation. The Nock compiler suite also passes under AArch64 Linux emulation.

<a id="change-b4bf553f1d"></a>

### Building a counted list prefix

When a Nock loop repeatedly decrements a count and prepends the same noun, Vere builds the prefix directly on the supplied tail. It checks that the item and tail are independent of the count and that the active constructor produces the native decrement gate. Dojo’s pretty printer uses this loop to indent each output line. [Implementation](https://github.com/yapishu/vere/commit/b4bf553f1d4922b94a0494fdf6728f22d9de5060) · [Kernel `+runt`](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L4256-L4261) · [Indentation in `+rig:re`](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L4605-L4608)

**Live Dojo.** Medians over 13 measured rounds after one warm-up on Kelvin 135 fake ships. Each loom width runs separately on the same pinned x86-64 core with rotating binary order. Each trial hashes the complete jammed output outside the timer. The syntax-tree rendering rows apply `+wash` to the prepared output of `+sell` on a parsed tree. The “describe and render” rows include `+sell` and `+wash` on a prepared tree. The Eyre input is the 300-byte body of `+find-channel-mode`. Positive percentages mean less time than the preceding review. [Eyre input](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/vane/eyre.hoon#L196-L205) · [Preceding review](https://github.com/yapishu/vere/commit/4897e0a16b0cc0e8dbf7b6ed92fb414c5af1691a) · [Develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8)

| Rendering (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Eyre arm, 32 columns | 2.867 | 1.992 | 1.648 | 2.038 | 1.765 | +17.3% / +13.4% |
| Eyre arm, 80 columns | 2.046 | 1.420 | 1.277 | 1.497 | 1.413 | +10.1% / +5.6% |
| Eyre arm, 160 columns | 1.614 | 1.115 | 1.059 | 1.211 | 1.142 | +5.0% / +5.7% |
| CSV library, 80 columns | 21.979 | 13.939 | 12.524 | 14.401 | 13.692 | +10.2% / +4.9% |
| Plum types, 80 columns | 8.437 | 5.335 | 4.699 | 5.453 | 5.039 | +11.9% / +7.6% |
| CSV library, describe and render, 80 columns | 60.482 | 30.195 | 28.807 | 30.772 | 30.184 | +4.6% / +1.9% |
| Eyre arm, describe and render, 80 columns | 26.554 | 8.994 | 8.749 | 9.138 | 9.102 | +2.7% / +0.4% |
| 128 text lines, 80 columns | 0.779 | 0.722 | 0.706 | 1.838 | 1.873 | +2.2% / -1.9% |
| One Clay path, 80 columns | 0.015 | 0.014 | 0.014 | 0.016 | 0.016 | +0.0% / +0.0% |
| Missing-binding diagnostic, 80 columns | 0.019 | 0.015 | 0.016 | 0.017 | 0.017 | -6.7% / +0.0% |

| Prefix construction (µs) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| 0 spaces | 2 | 1 | 1 | 2 | 2 | +0.0% / +0.0% |
| 2 spaces | 3 | 2 | 4 | 3 | 4 | -100.0% / -33.3% |
| 8 spaces | 3 | 4 | 4 | 4 | 4 | +0.0% / +0.0% |
| 32 spaces | 6 | 5 | 4 | 6 | 4 | +20.0% / +33.3% |
| 80 spaces | 11 | 10 | 3 | 10 | 4 | +70.0% / +60.0% |
| 512 spaces | 58 | 52 | 4 | 51 | 6 | +92.3% / +88.2% |
| 8,192 spaces | 886 | 779 | 20 | 774 | 30 | +97.4% / +96.1% |
| 128 tapes, 0–39 spaces each | 299 | 251 | 38 | 245 | 42 | +84.9% / +82.9% |

The prefix cases call `+runt` with the tape "trailing text" as the tail. The batch uses counts 1 through 128 modulo 40. The timer reports whole microseconds for the shortest calls. The median combined king and worker PSS across the syntax-tree series is 283.5 MiB on develop, 223.2 and 223.6 MiB on the preceding and current 32-bit review, and 270.4 and 270.0 MiB on 64-bit.

**Controls.** Across six alternating measured pairs, self-hosted Hoon takes 2.445 s on the preceding review and 2.399 s with this change. Lull takes 1.386 s and 1.395 s. Checkpoint events 234–249 take 0.372 s and 0.373 s wall time after each binary rolls its own pier.

**Correctness.** An independent encoder constructs the 15 expected nouns and reproduces the jam digests from both loom widths and develop. The cases cover improper tails, repeated indirect cells, an item that changes with the count, and counts of 65,536 and 65,537. A native test substitutes a different decrement constructor in the same compiled loop and checks its distinct result. Both loom widths match develop on 784 canonical Nock traces and on the jam lengths and SHA-256 digests of the bootstrap core and 155 replay products, covering 33,279,069,693 bytes per width. Develop resumes the saved 32-bit checkpoint at event 241 and plays through event 249. All 25 installed suite runs pass per width, using Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB reservation. The Nock compiler suite also passes under AArch64 Linux emulation.

<a id="change-c7ed6f4806"></a>

### Rendering a tree of list fragments

Dojo’s `+wash` uses `+ram` to flatten a printable tree (a tank) when deciding where to wrap. Joining two Hoon lists copies the left list. On a nested tree, that can copy one leaf at every ancestor. Vere recognizes the recursive Nock formula, collects its tapes and byte-string atoms in order, and builds each flat result once. A trailing tape can supply the result’s tail directly. The compiler derives the tags and library slots from the formula. At evaluation time, the runtime checks the active join and byte-expansion gates before using them. Ordinary Nock handles other formulas, unresolved calls and inputs beyond the limits of 512 fragments, 64 levels or 65,536 units of traversal and output work. The design draws on Hughes’s representation of list concatenation. [Implementation](https://github.com/yapishu/vere/commit/c7ed6f480692e01ef6b889c0c73d430cdfc373f4) · [Kernel renderer](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L4498-L4560) · [Hughes, *A novel representation of lists and its application to the function “reverse”*](https://doi.org/10.1016/0020-0190(86)90059-1)

**Live Dojo.** Median milliseconds over 13 measured rounds after one warm-up on Kelvin 135 fake ships. Each loom width runs separately on the same pinned core with rotating binary order. Every trial checks the SHA-256 of the complete jammed product outside the timer. The rendering rows time `+wash` on a prepared tank. “Describe and render” includes both `+sell` and `+wash` on a prepared value, at 80 columns. Eyre uses the 300-byte body of `+find-channel-mode`. The last row times `+ream` on the full Hoon source as a separate control. [Eyre input](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/vane/eyre.hoon#L196-L205) · [Preceding review](https://github.com/yapishu/vere/commit/2255535c43f91bd7f7871f4ed7bbc5241c640c3c) · [Develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8)

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Eyre arm, 32 columns | 2.849 | 1.652 | 0.575 | 1.767 | 0.628 | +65.2% / +64.5% |
| Eyre arm, 80 columns | 2.036 | 1.289 | 0.330 | 1.393 | 0.368 | +74.4% / +73.6% |
| Eyre arm, 160 columns | 1.588 | 1.036 | 0.231 | 1.167 | 0.266 | +77.7% / +77.2% |
| CSV library, 80 columns | 21.722 | 12.530 | 3.935 | 13.898 | 4.730 | +68.6% / +66.0% |
| Plum types, 80 columns | 8.392 | 4.800 | 1.101 | 5.061 | 1.222 | +77.1% / +75.9% |
| 128 text lines, 80 columns | 0.804 | 0.747 | 0.643 | 1.805 | 1.668 | +13.9% / +7.6% |
| Eyre arm, describe and render | 26.370 | 8.798 | 7.739 | 9.053 | 8.057 | +12.0% / +11.0% |
| CSV library, describe and render | 59.999 | 28.849 | 20.292 | 30.162 | 21.182 | +29.7% / +29.8% |
| 128 text lines, describe and render | 1.808 | 0.854 | 0.761 | 1.490 | 1.502 | +10.9% / -0.8% |
| One Clay path | 0.014 | 0.013 | 0.013 | 0.015 | 0.016 | +0.0% / -6.7% |
| Missing-binding diagnostic | 0.017 | 0.013 | 0.014 | 0.016 | 0.016 | -7.7% / +0.0% |
| Parse the Hoon source | 1185.847 | 434.904 | 445.325 | 497.669 | 466.126 | -2.4% / +6.3% |

**Flat output.** The same trials also call `+ram` directly, with one flat tape as the result. The 128-line value takes longer on the 64-bit loom in this comparison.

| Workload (µs) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Eyre arm | 185 | 138 | 40 | 176 | 56 | +71.0% / +68.2% |
| CSV library | 911 | 629 | 276 | 815 | 384 | +56.1% / +52.9% |
| Plum types | 298 | 208 | 84 | 246 | 105 | +59.6% / +57.3% |
| 128 text lines | 248 | 295 | 221 | 622 | 652 | +25.1% / -4.8% |

Median combined king and worker PSS across the rendering and parsing series is 304.4 MiB on develop. It moves from 247.0 to 247.7 MiB on the 32-bit review and from 315.6 to 316.4 MiB on 64-bit.

**Other printers.** The stock `pprint` and `plume` libraries use different rendering paths. These medians cover ten measured rounds after one warm-up under the same protocol.

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| pprint, Hoon source tree | 0.650 | 0.309 | 0.317 | 0.358 | 0.382 | -2.3% / -6.7% |
| pprint, 128 text lines | 79.862 | 2.824 | 2.793 | 3.437 | 3.574 | +1.1% / -4.0% |
| pprint, nested paths | 7.273 | 1.966 | 1.983 | 2.297 | 2.309 | -0.9% / -0.5% |
| pprint, Hoon type | 258.455 | 109.183 | 109.826 | 121.334 | 120.071 | -0.6% / +1.0% |
| plume, tall layout | 0.015 | 0.015 | 0.016 | 0.019 | 0.019 | -6.7% / +0.0% |
| plume, flat layout | 0.011 | 0.011 | 0.011 | 0.014 | 0.013 | +0.0% / +7.1% |

**Compilation and replay.** Across six alternating measured pairs, self-hosted Hoon takes 2.477 s and 2.490 s on the preceding review and this change respectively. Lull takes 1.388 s and 1.366 s. Checkpoint events 234–249 take 0.394 s and 0.375 s wall time after each binary rolls its own pier.

**Correctness.** All 540 tree outcomes agree byte for byte with develop on both loom widths. The cases exercise three Nock programs with original tags, renamed tags, and renamed tags plus relocated libraries. An independent generator supplies 507 expected products. The other 33 cases compare irregular inputs directly with develop, including their exit traces. The native test replaces the join gate with one that scries and observes each of two namespaces after the renderer is warm. Both widths match develop on 784 canonical Nock traces and the jam lengths and SHA-256 digests of the bootstrap core and all 155 replay products, covering 33,279,069,693 bytes per width. Develop opens a checkpoint saved by this change at event 241 and replays events 242–249. All 25 native suite runs pass per width, using Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB reservation. The boot suite also passes under AArch64 Linux emulation.

<a id="change-b85afc12d4"></a>

### Rejecting a tuple at its first literal

The Nock compiler recognizes a matcher that compares a literal with a value and returns zero on a mismatch. It also checks how the tuple helper calls that matcher on the first field and propagates zero. On a pair of distinct direct atoms, the interpreter can return that zero immediately. The proof comes from the formula, including its ordered tests, inferred tags and subject axes. Before crossing either nested call, the runtime checks the active jet registries. Other inputs run the ordinary bytecode with their hints. Each decision covers one call, so later alternatives retain their own traces and scries. [Implementation b85afc12d4](https://github.com/yapishu/vere/commit/b85afc12d4ccd61ba2bcbdcc5dc5ab60353181cd) · [Maranget, *Compiling Pattern Matching to Good Decision Trees*](https://moscova.inria.fr/~maranget/papers/ml05e-maranget.pdf)

**Live Kelvin 135 Dojo.** The ship parses Eyre’s `+find-channel-mode`, the CSV library and the Plum type definitions before timing. The text control contains 128 lines. Each row times a complete invocation. The final row for each value includes deriving its type description (`+dole`), matching it (`+dish`) and printing the result (`+wash`). Medians cover 11 measured rounds after a warm-up. Builds alternate on one physical core. The ordered jammed result agrees by SHA-256 on every trial across all five builds. The preceding review is [7bfd1cd79c](https://github.com/yapishu/vere/commit/7bfd1cd79cfb606b7c89c3d3d856f40ee6deecc7).

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| CSV library type description | 19.713 | 4.766 | 4.729 | 5.007 | 4.994 | +0.8% / +0.3% |
| CSV library value match | 16.285 | 10.693 | 6.232 | 10.589 | 6.407 | +41.7% / +39.5% |
| CSV library type and value description | 36.984 | 15.654 | 11.101 | 15.716 | 11.462 | +29.1% / +27.1% |
| CSV library description and 80-column print | 60.274 | 20.304 | 15.665 | 21.160 | 16.766 | +22.8% / +20.8% |
| Eyre arm type description | 19.817 | 4.801 | 4.760 | 4.969 | 5.008 | +0.9% / -0.8% |
| Eyre arm value match | 3.784 | 2.563 | 1.617 | 2.686 | 1.762 | +36.9% / +34.4% |
| Eyre arm type and value description | 23.767 | 7.421 | 6.411 | 7.631 | 6.687 | +13.6% / +12.4% |
| Eyre arm description and 80-column print | 26.261 | 7.691 | 6.845 | 7.995 | 7.096 | +11.0% / +11.2% |
| Plum types type description | 19.615 | 4.755 | 4.722 | 5.040 | 4.973 | +0.7% / +1.3% |
| Plum types value match | 3.018 | 1.994 | 1.363 | 2.188 | 1.532 | +31.6% / +30.0% |
| Plum types type and value description | 22.935 | 6.823 | 6.133 | 7.029 | 6.473 | +10.1% / +7.9% |
| Plum types description and 80-column print | 32.011 | 8.266 | 7.399 | 8.652 | 7.884 | +10.5% / +8.9% |
| 128 lines of text type description | 0.324 | 0.102 | 0.103 | 0.111 | 0.114 | -1.0% / -2.7% |
| 128 lines of text value match | 0.184 | 0.124 | 0.126 | 0.186 | 0.181 | -1.6% / +2.7% |
| 128 lines of text type and value description | 0.506 | 0.229 | 0.255 | 0.295 | 0.300 | -11.4% / -1.7% |
| 128 lines of text description and 80-column print | 1.785 | 0.815 | 0.772 | 1.386 | 1.378 | +5.3% / +0.6% |

Median combined king and worker PSS for this series is 283.4 MiB on develop. It moves from 223.7 to 223.5 MiB on the 32-bit loom and from 269.5 to 270.2 MiB on the 64-bit loom.

On a separate set of fake ships, eight measured rounds put the complete CSV print at 20.951 and 16.337 ms on the 32-bit builds and 23.073 and 17.616 ms on 64-bit. Develop takes 61.601 ms. These builds alternate on one physical core while the replay audits use other cores.

**Other work.** Nine measured rounds after one warm-up use the same timing and product checks. Sorting and rendering 256 Gora tickets takes 1.1% and 5.2% longer. Sorting Clay paths takes 6.7% longer on 32-bit and 3.0% less time on 64-bit.

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Sort 1,024 Gora tickets by timestamp | 1.341 | 0.091 | 0.091 | 0.138 | 0.131 | +0.0% / +5.1% |
| Sort and render 256 Gora tickets | 11.952 | 0.280 | 0.283 | 0.306 | 0.322 | -1.1% / -5.2% |
| Sort Clay paths by mug | 0.113 | 0.030 | 0.032 | 0.066 | 0.064 | -6.7% / +3.0% |

Across six measured pairs, self-hosted Hoon takes 2.451 s and 2.398 s on the preceding review and this change respectively. Lull takes 1.369 s and 1.379 s. Checkpoint events 234–249 take 0.439 s and 0.435 s after each binary rolls its own pier.

**Correctness.** The 828 inputs cover the deployed matcher and eight independent variants, including changed tags, relocated fields, duplicate tags, an altered helper, a scry and a diagnostic on the mismatch path. Calling each once, twice on the same road and before a subsequent scry or exit gives 2,484 outcomes per loom width. The complete jammed products and exit traces agree with develop. An independent evaluator predicts 493 successful matches and 243 exits among the synthetic inputs. A native test registers a jet for the warmed tuple helper and checks that the next call observes the new product. Both widths match develop on 784 canonical Nock traces and the jam lengths and SHA-256 digests of the bootstrap core and all 155 replay products, covering 33,279,069,693 bytes per width. Develop opens a checkpoint saved by this change at event 241 and replays events 242–249. All 25 native suite runs pass per width, using Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB reservation. The Nock compiler suite also passes under AArch64 Linux emulation.

<a id="change-8ba06eaf03"></a>

### Streaming fragments into a rendered list

A recursive Nock fold produces a flat list by joining fragments of text. Vere stages up to 64 nonempty fragments. When another arrives, it appends the staged fragments to the output and reuses the buffer. The final tape can supply the output tail directly. If a later node exceeds the traversal budget, contains a malformed tape or calls a different worker, Vere releases the partial output and evaluates the original formula. The limit of 64 levels and the combined budget of 65,536 nodes and output elements still apply. The preceding review stages up to 512 fragments and falls back to Nock when that array fills. [Implementation](https://github.com/yapishu/vere/commit/8ba06eaf03bff4385427a96e3515340276c77d6d) · [Preceding review](https://github.com/yapishu/vere/commit/35101160bab9416718117a102db7dd697b3945b4) · [Tree-to-list fold](#change-c7ed6f4806)

**Live Kelvin 135 Dojo.** The ship parses each source and prepares its printable tree before the rendering measurements. “Describe and print” includes `+sell` and `+wash` on the parsed value. Each loom width runs separately on the same physical core, with rotating build order. Medians cover 15 measured rounds after one warm-up. Each trial checks the SHA-256 of the complete jammed product outside the timer.

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|
| CSV tree, 32 columns | 22.593 | 4.089 | 2.307 | 5.140 | 2.884 | +43.6% / +43.9% |
| CSV tree, 80 columns | 21.854 | 3.713 | 1.995 | 4.880 | 2.617 | +46.3% / +46.4% |
| CSV tree, 160 columns | 18.690 | 3.042 | 1.349 | 4.129 | 1.838 | +55.7% / +55.5% |
| CSV tree, one flat tape | 0.886 | 0.267 | 0.099 | 0.412 | 0.202 | +62.9% / +51.0% |
| CSV tree, describe and print at 80 columns | 60.704 | 15.907 | 13.525 | 16.873 | 14.630 | +15.0% / +13.3% |
| Plum types, 80 columns | 8.339 | 1.058 | 0.855 | 1.235 | 0.965 | +19.2% / +21.9% |
| Plum types, describe and print at 80 columns | 32.097 | 7.470 | 7.185 | 7.910 | 7.586 | +3.8% / +4.1% |
| Eyre arm, 80 columns | 2.026 | 0.313 | 0.319 | 0.359 | 0.368 | -1.9% / -2.5% |
| 128 text lines, 80 columns | 0.892 | 0.836 | 0.802 | 1.480 | 1.650 | +4.1% / -11.5% |
| 128 text lines, describe and print at 80 columns | 1.797 | 0.958 | 0.817 | 1.893 | 1.358 | +14.7% / +28.3% |
| One path, 80 columns | 0.014 | 0.014 | 0.013 | 0.016 | 0.015 | +7.1% / +6.2% |

At 80 columns, 21 of 336 fit decisions on the CSV tree receive more than 512 fragments. The largest receives 2,539. The corresponding counts are 8 of 131 for Plum and 1 of 62 for Eyre. A separate implementation reproduces all 15 walls from the five inputs at 32, 80 and 160 columns, including their indentation. This measurement of repeated scanning follows the analysis of grouped layouts by Swierstra and Chitil. [*Linear, bounded, functional pretty-printing*](https://doi.org/10.1017/S0956796808006990)

In separate 32-bit builds with counters, the CSV render copies 269,554 list elements through `u3i_list_prefix` on the preceding review and 90,563 on review. Visits to the native fragment collector fall from 150,924 to 33,503. Median combined king and worker PSS on the timed ships is 283.7 MiB on develop, 224.1 and 223.6 MiB on the 32-bit reviews, and 271.0 and 270.4 MiB on the 64-bit reviews.

A separate 31-round repeat after warm-up renders the CSV tree at 80 columns in 3.746 and 1.988 ms on the 32-bit reviews and 4.841 and 2.538 ms on the 64-bit reviews. Rendering 128 plain text lines takes 0.822 and 0.775 ms on 32-bit and 1.461 and 1.526 ms on 64-bit. The plain-text render takes 4.4% longer on 64-bit in the repeat and 11.5% longer in the main series. All five repeated workloads produce identical full-product digests across builds.

**Desk listing and controls.** Eight measured rounds follow one warm-up. The listing uses the first 128 paths returned by a Clay `%ct` scry on the fake ship’s base desk. The diagnostic renders the complete trace from a missing Hoon binding.

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|
| 128 Clay paths, 80 columns | 1.127 | 0.424 | 0.265 | 0.478 | 0.326 | +37.5% / +31.9% |
| 128 Clay paths, describe and print at 80 columns | 2.351 | 0.890 | 0.740 | 0.977 | 0.839 | +16.9% / +14.2% |
| 128 Clay paths, one flat tape | 0.255 | 0.107 | 0.058 | 0.142 | 0.075 | +46.5% / +47.2% |
| Syntax-tree type description, 80 columns | 0.013 | 0.012 | 0.012 | 0.014 | 0.014 | +0.0% / +0.0% |
| Missing-binding diagnostic, 80 columns | 0.018 | 0.013 | 0.014 | 0.015 | 0.016 | -7.7% / -3.2% |
| Parse Hoon source | 1221.780 | 448.673 | 446.185 | 477.847 | 460.768 | +0.6% / +3.6% |

On the 32-bit loom, compiling Hoon takes 3.031 s on the preceding review and 2.968 s on review. Lull takes 1.494 and 1.529 s. These are six measured rounds per build after warm-up. Replaying events 234–249 from checkpoints rolled by each binary takes 0.469 and 0.491 s over seven pairs.

**Correctness.** The deployed tree-rendering formula and two variants with renamed tags and relocated libraries produce the same 705 complete outcomes as develop at both loom widths. An independent generator supplies 588 expected products. The other 117 cases compare irregular inputs directly with develop, including late failures. A substituted byte-expansion gate scries after 1,030 leaves and sees the expected answer on all 12 calls per build. The native test checks the shared output tail and reference counts after a late guard failure.

Both loom widths reproduce develop’s 784 canonical Nock traces and the jam lengths and SHA-256 digests of the bootstrap core, 138 cold-replay products and 17 checkpoint products (33,279,069,693 bytes per width). Develop resumes the candidate’s saved checkpoint at event 241 and plays through event 249. All 25 installed native suite runs pass at each width, with Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB virtual reservation. The boot suite also passes under AArch64 Linux emulation.

<a id="change-836a2720c6"></a>

### Returning a cell to a partially free page

When an inner road’s cell cache fills, a cell usually returns to a page that already has free slots and still has live cells. Vere looks up the page in the road’s directory and marks that cell’s slot free. The general allocator handles the first and last frees on a page, which change the page list. Both paths share the bitmap update, free count and sanitizer poisoning. The change adds no page metadata. [Implementation](https://github.com/yapishu/vere/commit/836a2720c6d67b3f8567b7998b73d6005601e281) · [Preceding review](https://github.com/yapishu/vere/commit/e8feea856e11464d7dc44fccc4708afb2821d4cb)

In a counted build, rendering 128 lines at 32 widths on a live Kelvin 135 ship sends 1,861,923 cells past the road cache. Of these, 1,724,465 have an immediately following unshared cell in the same bitmap word. A prototype groups those releases. Handling each cell individually retains the normal reference-count walk and gives comparable 32-bit reflow times in the initial screen. Page-local fast paths are also the subject of the mimalloc study. [Leijen, Zorn and de Moura, *Mimalloc*](https://www.microsoft.com/en-us/research/publication/mimalloc-free-list-sharding-in-action/)

**Ship timings.** One warm-up precedes 19 measured rounds per build. Builds take turns on one physical core, in rotating order, with each loom width timed separately. Every timing checks the complete jammed product digest outside the timer. The source contains 447,548 bytes and 14,452 newlines. The first match starts at byte 129,508. The width batch runs `+wash` at widths 40 through 71.

| Workload (ms) | Develop 32 | Prior review 32 | Candidate 32 | Prior review 64 | Candidate 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Find `++  wash` in the Hoon source | 2.358 | 1.999 | 1.666 | 3.406 | 3.287 | +16.7% / +3.5% |
| Length of the Hoon source as a tape | 2.966 | 2.678 | 2.315 | 4.438 | 4.227 | +13.6% / +4.8% |
| Count newlines in the Hoon source | 10.801 | 5.592 | 5.071 | 7.022 | 6.872 | +9.3% / +2.1% |
| Render 128 text lines at 32 widths | 42.948 | 26.767 | 24.092 | 40.229 | 39.359 | +10.0% / +2.2% |
| Render the same text at 80 columns | 0.872 | 0.810 | 0.804 | 1.542 | 1.556 | +0.7% / -0.9% |
| Describe and print that text at 80 columns | 1.809 | 0.788 | 0.784 | 1.371 | 1.376 | +0.5% / -0.4% |
| Render the CSV syntax tree at 80 columns | 21.976 | 1.988 | 2.016 | 2.402 | 2.389 | -1.4% / +0.5% |
| Parse the CSV library | 7.375 | 3.885 | 3.837 | 4.245 | 4.193 | +1.2% / +1.2% |
| Describe and print 128 Clay paths | 2.355 | 0.736 | 0.737 | 0.813 | 0.835 | -0.1% / -2.7% |
| Format 128 text lines as a Dojo HTTP response body | 7.066 | 3.233 | 3.158 | 3.088 | 3.127 | +2.3% / -1.3% |
| Format Lull source as a Dojo HTTP response body | 58.381 | 23.461 | 23.447 | 23.956 | 23.354 | +0.1% / +2.5% |

**Metagrab.** The gate contains the published redirect and HTTP error branches of `+extract-data`, with its argument and result types. A fake ship supplies the status, headers and optional body. The HTTP 403 cases search for `captcha-delivery.com`. The large and small Notes HTML bodies contain 245,375 and 4,544 bytes after conversion from Clay text lines. The marker-positive bodies add it at one end. [Metagrab error handling](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/metagrab.hoon#L122-L152) · [Notes UI HTML](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/notes/ui.html) · [Notes sharing HTML](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/notes/share.html)

| Workload (ms) | Develop 32 | Prior review 32 | Candidate 32 | Prior review 64 | Candidate 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Notes UI, marker absent | 1.193 | 1.056 | 1.018 | 2.092 | 2.125 | +3.6% / -1.6% |
| Notes UI, marker prepended | 0.611 | 0.399 | 0.424 | 1.033 | 1.035 | -6.3% / -0.2% |
| Notes UI, marker appended | 1.210 | 1.006 | 1.028 | 2.045 | 2.044 | -2.2% / +0.0% |
| Notes sharing page, marker absent | 0.031 | 0.030 | 0.038 | 0.038 | 0.037 | -26.7% / +2.6% |
| Protected header, Notes UI body | 0.009 | 0.011 | 0.010 | 0.011 | 0.012 | +9.1% / -9.1% |
| HTTP 302 | 0.008 | 0.009 | 0.009 | 0.009 | 0.010 | +0.0% / -11.1% |
| HTTP 503 | 0.006 | 0.007 | 0.008 | 0.008 | 0.008 | -14.3% / +0.0% |

Each batch classifies distinct responses in one Dojo evaluation. A decimal request number is appended to each body before timing. The table reports 15 measured rounds after one warm-up on fresh ships. In an independent 12-round series, the eight large responses take 16.3–23.9% less time on 32-bit and 5.4–10.6% less on 64-bit across the three marker positions.

| Batch (ms) | Develop 32 | Prior 32 | Candidate 32 | Prior 64 | Candidate 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| 64 short bodies, marker absent | 2.314 | 1.435 | 1.366 | 2.190 | 2.129 | +4.8% / +2.8% |
| Eight large bodies, marker absent | 17.412 | 14.817 | 12.117 | 20.601 | 19.323 | +18.2% / +6.2% |
| Eight large bodies, early marker | 13.115 | 10.668 | 7.734 | 16.036 | 14.811 | +27.5% / +7.6% |
| Eight large bodies, late marker | 17.416 | 15.102 | 12.124 | 20.653 | 19.841 | +19.7% / +3.9% |

Median combined king and worker PSS is 298.3 MiB on develop, 258.4 and 258.2 MiB on the 32-bit reviews, and 321.0 and 321.3 MiB on the 64-bit reviews. Self-hosted Hoon takes 2.485 and 2.482 s, and Lull takes 1.335 and 1.351 s over five measured pairs after warm-up. Checkpoint replay of events 234–249 takes 0.373 and 0.369 s over 11 alternating pairs, after each binary rolls its pier.

**Correctness.** At each width 304 allocator observations match the preceding review exactly. They cover both inner-road directions, shared tails, indirect heads, sand and RAM debugging, and include the allocation addresses, cell cache, page lists, free counts and bitmaps. A retained test fills the cache, returns the rest of a list to pages and checks the surviving tail with a heap sweep. Focused ASan and UBSan checks at each width verify that only the selected cell becomes poisoned. Independent calculations reproduce the length, newline count and search result for the Hoon file and all seven single-response and four batch products.

Both widths match develop on 784 canonical Nock traces and on the canonical jam lengths and SHA-256 hashes of 33,279,069,693 bytes of bootstrap and replay products. Develop reopens the candidate’s event-241 checkpoint and completes event 249. All 25 installed suite runs pass per width, with Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB virtual reservation. The ownership tests also pass under AArch64 emulation.

<a id="change-3159c27c7b"></a>

### Classifying byte inputs of a list map

When an interpreted `+turn` callback returns `[sample ~]` on one branch, Vere can determine which byte values reach that branch. It evaluates literal equality, registered numeric comparisons and Nock conditionals over all 256 inputs using four 64-bit words. Each numeric comparison must match the constructor, library and active worker at its own call site. The other inputs run the original callback in list order. An ordinary callback can change a jet registration, so the next fast run checks its comparisons again. A child road keeps one 256-bit set and its comparison sites for a repeatedly used battery owned by an ancestor road. [Implementation 3159c27c7b](https://github.com/yapishu/vere/commit/3159c27c7b848441fe58c3da14ba2d0a00f86f0e) · [Bitwise character classification in Parabix](https://www.cs.sfu.ca/~cameron/parabix-study-preprint.pdf)

**Application workloads.** The live Kelvin 135 fake ship runs Notify’s form builder, the Buckets percent-encoding expression and the stock URL printer. The 64 generated forms vary a decimal ID. The three-field form uses URL-safe keys and values, and the four-field form adds `Hello world & friends!` as a value. The 128 generated object keys contain slashes, a space and a percent sign. Single-form controls also use the field layouts for sending notifications, registering a device and removing a device. The request-card fixture runs the published `+post-form` body with a test key, including its diagnostic, and returns the Iris card. The timer stops before the ship hashes the complete product. [Notify form builder and callers](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/notify.hoon#L925-L1007) · [Buckets encoder](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/buckets-util.hoon#L127-L132)

The table gives medians from 17 measured rounds following one warm-up. Builds alternate on one physical core, with a separate series for each loom width. URL parsing and fixture preparation finish before timing. The final column measures the change from the preceding review at each width. [Preceding review](https://github.com/yapishu/vere/commit/c43bc5210b57bd16ed669cd60c197c73c6ac3e38) · [Upstream develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8)

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| 64 mixed four-field Notify forms | 1.703 | 1.036 | 0.698 | 1.074 | 0.745 | +32.6% / +30.6% |
| 64 three-field Notify forms with URL-safe values | 0.854 | 0.597 | 0.378 | 0.632 | 0.416 | +36.7% / +34.2% |
| Percent-encode 128 Buckets path segments | 1.542 | 0.865 | 0.562 | 0.807 | 0.547 | +35.0% / +32.2% |
| Print 128 parsed HTTPS URLs | 0.927 | 0.615 | 0.447 | 0.661 | 0.515 | +27.3% / +22.1% |
| One mixed four-field form | 0.042 | 0.035 | 0.036 | 0.039 | 0.040 | -2.9% / -2.6% |
| One URL-safe three-field form | 0.027 | 0.024 | 0.025 | 0.029 | 0.029 | -4.2% / +0.0% |
| One seven-field notification form | 0.095 | 0.067 | 0.062 | 0.071 | 0.067 | +7.5% / +5.6% |
| One device registration form | 0.049 | 0.036 | 0.037 | 0.039 | 0.040 | -2.8% / -2.6% |
| One device removal form | 0.027 | 0.023 | 0.024 | 0.026 | 0.026 | -4.3% / +0.0% |
| Build one signed notification request card | 2.936 | 1.605 | 1.575 | 1.633 | 1.660 | +1.9% / -1.7% |
| Build one signed registration request card | 2.638 | 1.349 | 1.345 | 1.397 | 1.411 | +0.3% / -1.0% |
| Build one signed removal request card | 2.429 | 1.188 | 1.235 | 1.289 | 1.270 | -4.0% / +1.5% |
| Classify six successful HTML responses in Metagrab | 43.068 | 31.623 | 31.514 | 34.956 | 35.119 | +0.3% / -0.5% |

A separate 11-round comparison puts the mixed batch at 35.6% / 28.8% less time. Individual form construction takes tens of microseconds. Complete request-card timings vary more across runs, including the direction of the difference. The batch percentages apply to encoding multiple values in one evaluation.

**Memory and controls.** Median combined king and worker PSS during the application trials is 312.1 MiB on develop, 272.4 and 272.3 MiB on the 32-bit reviews, and 344.4 and 344.7 MiB on the 64-bit reviews. The transient child-road structure grows by 184 and 248 bytes respectively. Over five measured pairs after warm-up, self-hosted Hoon takes 2.534 and 2.466 s, and Lull takes 1.389 and 1.399 s. Checkpoint replay of events 234–249 takes 0.384 and 0.386 s over 11 alternating pairs. Each binary saves its own starting checkpoint before timing.

**Correctness.** An independent evaluator supplies 6,216 expected products from 24 generated predicates applied to every byte and three wider atoms. Both loom widths and develop agree. Further comparisons cover cold and warm sites for the same arm, changing the library under the same battery, ordered diagnostics and one closure alternating between present and absent Clay scry paths. A callback that disables the registered comparison midway through a map produces the same ordered diagnostics and fallback values on both looms. An independent percent encoder and canonical jam implementation check the form bodies and object keys.

Both widths match develop on 784 canonical Nock traces and on the canonical jam lengths and SHA-256 hashes for the bootstrap core, 138 cold-replay products and 17 checkpoint products, covering 33,279,069,693 bytes per width. Develop resumes the review’s event-241 checkpoint and completes event 249. All 25 native suites pass per width, with Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB reservation. The Nock compiler suite also passes under AArch64 Linux emulation.

<a id="change-0c31bfd2a1"></a>

### Consuming bounded character parses in one span

Vere recognizes the Nock loop that implements bounded parser repetition. When the active rule consumes one character and advances the line and column, Vere can collect the requested prefix without building a recursive stack of intermediate parse results. It shares the input list when the prefix ends at the end of a proper tape and copies only the prefix cells when a suffix remains. The runtime checks the actual decrement and position-update gates before taking this path. A short or improper tape runs the original parser, including its end-of-input callback. An advisory counter skips redundant probes on that walk. [Implementation 0c31bfd2a1](https://github.com/yapishu/vere/commit/0c31bfd2a1309ba1cbe2ac4baeea9dc960fd6ea1) · [Krishnaswami and Yallop on parser-combinator specialization](https://www.cl.cam.ac.uk/~jdy22/papers/a-typed-algebraic-approach-to-parsing.pdf)

A live Kelvin 135 fake ship calls Metagrab’s published `+extract-data` with a URL, fixture headers and six different Tlon HTML bodies. The timer includes extracting the head, parsing its tree, collecting metadata and producing the result for each response. Each timed result is jammed and hashed after the timer stops. The benchmark supplies the responses locally. The deployed HTML library uses a counted span for the text inside a script or style element after locating its closing tag. [Metagrab response handler](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/metagrab.hoon#L122-L237) · [HTML raw-text parser](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/de-html.hoon#L69-L91)

The table gives median milliseconds from 15 measured rounds after one warm-up. ReleaseFast builds alternate on the same physical core of an Intel Core i7-12700K within each loom-width series. The final column measures the incremental change from the preceding review. [Preceding review](https://github.com/yapishu/vere/commit/29b7149bc6a38dcedbcb6ec5a7c0a54aa26dd730) · [Develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8)

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Classify six HTTP 200 responses | 41.911 | 31.336 | 8.746 | 35.589 | 11.032 | +72.1% / +69.0% |
| Classify five responses, excluding Notes UI | 9.887 | 6.283 | 3.923 | 6.876 | 4.229 | +37.6% / +38.5% |
| Onboarding sandbox | 2.609 | 2.229 | 0.904 | 2.395 | 1.035 | +59.4% / +56.8% |
| Tlon web shell | 2.387 | 1.536 | 1.527 | 1.618 | 1.610 | +0.6% / +0.5% |
| Notes share page | 1.998 | 1.655 | 0.832 | 1.783 | 0.924 | +49.7% / +48.2% |
| Notes UI | 31.207 | 24.510 | 5.584 | 27.348 | 6.903 | +77.2% / +74.8% |
| Notes AsyncAPI page | 1.294 | 0.946 | 0.896 | 1.025 | 0.976 | +5.3% / +4.8% |
| Editor shell | 0.992 | 0.717 | 0.719 | 0.783 | 0.776 | -0.3% / +0.9% |
| Classify the same six bodies as HTTP 403 | 2.317 | 1.327 | 1.329 | 2.703 | 2.603 | -0.2% / +3.7% |
| Parse 128 URLs | 18.262 | 4.820 | 4.862 | 4.984 | 4.958 | -0.9% / +0.5% |
| Read exactly 256 characters, returning a suffix | 0.114 | 0.114 | 0.018 | 0.118 | 0.028 | +84.2% / +76.3% |
| Read one to 32 characters | 0.018 | 0.018 | 0.008 | 0.019 | 0.011 | +55.6% / +42.1% |
| Read an entire 1,024-character tape | 0.442 | 0.431 | 0.042 | 0.444 | 0.058 | +90.3% / +86.9% |
| Request 1,025 characters from the same tape | 0.414 | 0.406 | 0.406 | 0.389 | 0.391 | +0.0% / -0.5% |

For the exact-length control, the tape is `(trip (crip (zing (reap 256 "abcz"))))`. Evaluate `((stun [1.024 1.024] next) [[1 1] tape])` and change both bounds to `1.025` for the short-input control.

Four of the six page heads contain a counted raw-text span. The Notes UI page has the longest, with 43,132 UTF-8 bytes between its tags. The smaller Notes share page and onboarding sandbox have spans of 1,954 and 3,176 bytes. [Notes UI](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/notes/ui.html) · [Notes share](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/notes/share.html) · [Onboarding sandbox](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/apps/onboarding-sandbox/public/index.html) · [Tlon web](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/apps/tlon-web/index.html) · [AsyncAPI](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/docs/notes/asyncapi.html) · [Editor](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/packages/editor/index.html)

Median summed king and worker PSS during the app series is 268.0 MiB on the preceding 32-bit review and 265.8 MiB on this revision. The 64-bit figures are 327.5 and 323.7 MiB. On the 32-bit loom, the preceding review and this revision take 0.378 / 0.379 seconds for checkpoint replay of events 234–249, after each binary rolls its own copy before timing. Five fresh-ship compilation pairs take 2.465 / 2.462 seconds for Hoon and 1.415 / 1.382 seconds for Lull.

Both loom widths agree with develop on all 14 app and parser workloads, 784 canonical Nock traces, and the canonical lengths and SHA-256 hashes of 33,279,069,693 bytes of bootstrap and replay products per width. Develop reopens the candidate’s event-241 checkpoint and plays events 242–249. An independent noun encoder reproduces 60 combinations of bounds and starting positions, including positions beyond 64 bits, and eight additional products covering altered position and failure gates, alternating scry paths, a cell in the tape and an improper remainder. A read past an improper tail also matches develop’s trapped result. All 25 installed suite runs pass per width. The recursive Nock and compiler suites also pass under AArch64 emulation at both widths.

<a id="change-6392fd5dd6"></a>

### Scanning repeated parser alternatives one byte at a time

A quoted HTML attribute can contain ordinary characters, escapes and entities. For a run of ordinary characters, the repeated parser returns each input byte unchanged and advances one column. After the first successful parse, Vere walks the active parser alternatives to find which bytes have that behavior. It can then scan those bytes and give each one to the original reducer in order. It resumes the parser at a newline, an unknown byte, or a case where a rejected alternative could report an error farther into the input. The byte set lasts for one call and depends on the registered drivers. Callbacks and scries execute through the ordinary parser. [Implementation 6392fd5dd6](https://github.com/yapishu/vere/commit/6392fd5dd65ca44c58a4d2cdac244640d4c7db4e) · [Tlon’s quoted attribute parser](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/lib/de-html.hoon#L103-L126) · [Krishnaswami and Yallop on analyzing parser combinators](https://doi.org/10.1145/3314221.3314625)

A Kelvin 135 fake ship runs the published Metagrab `+extract-data` gate on six local HTTP response bodies. The timer covers extracting and parsing the HTML head, collecting metadata and returning the result. Each build jams and hashes the complete result outside the timer. The table gives median milliseconds over 15 rounds after one warm-up. ReleaseFast binaries take turns on the same physical core of an Intel Core i7-12700K. The final column compares each loom width to its preceding review. [Response handler](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/metagrab.hoon#L122-L237) · [Six page fixtures](#change-0c31bfd2a1) · [Preceding review](https://github.com/yapishu/vere/commit/218d424a3134c742212921b15bac5cf4618b97d9) · [Develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8)

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Classify six HTTP 200 responses | 41.886 | 8.599 | 6.274 | 10.968 | 8.541 | +27.0% / +22.1% |
| Five responses, excluding Notes UI | 9.938 | 3.907 | 2.608 | 4.053 | 2.886 | +33.2% / +28.8% |
| Onboarding sandbox | 2.622 | 0.907 | 0.771 | 1.023 | 0.901 | +15.0% / +11.9% |
| Tlon web shell | 2.374 | 1.591 | 1.114 | 1.675 | 1.145 | +30.0% / +31.6% |
| Notes share page | 1.968 | 0.827 | 0.716 | 0.925 | 0.779 | +13.4% / +15.8% |
| Notes UI | 30.776 | 5.285 | 4.195 | 6.658 | 5.400 | +20.6% / +18.9% |
| Notes AsyncAPI page | 1.280 | 0.897 | 0.702 | 1.005 | 0.752 | +21.7% / +25.2% |
| Editor shell | 0.986 | 0.714 | 0.596 | 0.786 | 0.648 | +16.5% / +17.6% |
| The same six bodies as HTTP 403 | 2.187 | 1.485 | 1.353 | 2.493 | 2.503 | +8.9% / -0.4% |
| Parse 128 generated URLs | 18.040 | 4.853 | 4.485 | 4.902 | 4.445 | +7.6% / +9.3% |

All six pages take less time individually on both widths. In a separate 15-round 32-bit run, the six-page workload takes 23.7% less time and the five-page workload takes 34.0% less. The 32-bit HTTP 403 control varies from 6.6% slower in that run to 8.9% faster in the table. In eight measured 32-bit rounds, parsing four Tlon agent source bodies with `+ream` takes 3.0% less time for Contacts, 6.6% less for Channels, 4.6% less for Metagrab and 0.7% more for Activity. [Agent sources](https://github.com/tloncorp/tlon-apps/tree/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app)

Median combined king and worker PSS during the app series is 265.9 MiB on the preceding 32-bit review and 264.3 MiB on this revision. The 64-bit figures are 323.4 and 321.2 MiB. Across eleven alternating 32-bit pairs, checkpoint replay of events 234–249 takes 0.370 seconds on both revisions after each binary rolls its own copy before timing. A separate run alongside the product audit takes 0.435 and 0.449 seconds. In five fresh-ship compilation pairs, Hoon takes 2.498 and 2.438 seconds and Lull takes 1.390 and 1.375 seconds.

Develop and both review loom widths agree on all ten timed products and 784 canonical Nock traces. The bootstrap core, 138 cold-replay products and 17 checkpoint products match develop in canonical length and SHA-256 across 33,279,069,693 bytes per width. Develop resumes the review’s event-241 checkpoint through event 249. An independent encoder checks the complete parse result on 884 inputs, including characters outside the byte range and alternatives that fail beyond the starting position. Additional cases cover altered position and failure gates, an improper remainder, and the same parser under alternating virtual scry handlers returning different values. All 25 installed suite runs pass per loom width, using Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB reservation. The compiler and recursive Nock suites pass on both widths under AArch64 emulation.

<a id="change-d7e3c33be3"></a>

### Returning a full page of unshared list cells

When an inner road’s cell cache is full, releasing a long list can send every cell on an allocator page back to the same bitmap. Vere checks whether the list starts at either end of a full page and follows its slots in order. Each cell must have one owner and a direct atom for its head. Only after checking every link does Vere return the page and continue at the last cell’s tail. A shared suffix, indirect head or broken run takes the ordinary reference-count path. The check uses the existing page header. Hanson describes reclaiming objects with a common lifetime together. Here the links and reference counts establish that lifetime at release. [Implementation d7e3c33be3](https://github.com/yapishu/vere/commit/d7e3c33be3002d3591b964452d8f2719628bfcee) · [Hanson on allocation by object lifetime](https://www.cs.princeton.edu/research/techreps/719)

A live Kelvin 135 fake ship calls Metagrab’s `+extract-data` on locally supplied HTTP responses. For HTTP 403 the handler scans for the bot-protection marker. The eight-body cases use the 245,376-byte Notes UI fixture with a distinct request number appended to each body before timing. The marker is absent, prepended or appended. The 64-body control uses the 760-byte Tlon web shell. The HTTP 200 cases extract the HTML head, parse it and collect metadata. The source search reads the 447,548-byte deployed Hoon file, whose first `++  wash` starts at byte 129,508. [Metagrab response handler](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/metagrab.hoon#L122-L237) · [Notes UI](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/notes/ui.html) · [Tlon web shell](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/apps/tlon-web/index.html) · [Six page fixtures](#change-0c31bfd2a1)

The table gives median milliseconds over 15 measured rounds after one warm-up, following the replay audit. ReleaseFast binaries take turns on the same physical core of an Intel Core i7-12700K. Each round checks the hash of the complete jammed result outside the timer. The percentages compare each width with its preceding review. [Preceding review](https://github.com/yapishu/vere/commit/06332885c38bd1c403eec604c9cdb8fe02883abd) · [Develop](https://github.com/urbit/vere/commit/8737fb2e2e967f303659d10369a5b1554153ade8)

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Eight large HTTP 403 bodies, marker absent | 17.674 | 12.372 | 7.754 | 18.858 | 10.514 | +37.3% / +44.2% |
| Eight large HTTP 403 bodies, early marker | 13.142 | 7.753 | 3.638 | 14.363 | 5.212 | +53.1% / +63.7% |
| Eight large HTTP 403 bodies, late marker | 17.885 | 12.371 | 7.962 | 19.730 | 10.569 | +35.6% / +46.4% |
| 64 small HTTP 403 bodies, marker absent | 0.437 | 0.293 | 0.281 | 0.415 | 0.397 | +4.1% / +4.3% |
| Classify six distinct HTTP 200 bodies | 42.019 | 6.390 | 5.688 | 8.178 | 6.918 | +11.0% / +15.4% |
| The five smaller HTTP 200 bodies | 10.023 | 2.577 | 2.540 | 2.772 | 2.836 | +1.4% / -2.3% |
| Notes UI, HTTP 200 | 31.123 | 4.198 | 4.096 | 5.345 | 5.059 | +2.4% / +5.4% |
| Six distinct bodies, HTTP 403 | 2.639 | 1.365 | 1.205 | 2.339 | 2.034 | +11.7% / +13.0% |
| Find the first `++  wash` in the Hoon source | 2.340 | 1.637 | 1.523 | 3.555 | 2.802 | +7.0% / +21.2% |
| Measure the Hoon source as a tape | 2.940 | 2.306 | 1.915 | 4.886 | 3.708 | +17.0% / +24.1% |
| Render 128 text lines at 32 widths | 11.710 | 8.946 | 9.208 | 14.935 | 13.819 | -2.9% / +7.5% |
| Render the same text at 80 columns | 0.338 | 0.337 | 0.324 | 0.558 | 0.572 | +3.9% / -2.5% |
| Parse 128 generated URLs | 18.139 | 4.469 | 4.430 | 4.466 | 4.502 | +0.9% / -0.8% |

A separate 15-round boot, timed alongside the replay audit, measures 35.2–44.6% less time on the eight large error responses on the 32-bit loom and 43.8–52.2% less on 64-bit. The six successful responses take 13.2% and 33.2% less time, respectively. The single-width text render varies between boots. It ranges from 0.3% slower to 3.9% faster on 32-bit and from 2.5% slower to 8.7% faster on 64-bit.

An instrumented 32-bit build of the page check measures worker-thread CPU time with whole-page release enabled and disabled. Across 11 paired rounds after warm-up, it releases a median of 1,661–1,662 pages per eight-response batch and takes **38.9–60.6% less CPU time**. Six successful pages release 285 pages and take **10.3% less CPU time**. Source search releases 189 pages and takes **26.8% less CPU time**. Rendering text at 32 widths releases zero pages and takes 2.6% more CPU time. The five smaller successful pages also release zero pages.

For a separate control, a fake ship decodes four published Tlon JSON documents through `+de:json:html` and encodes the parsed Init document with `+en:json:html`. The table gives medians from 12 measured rounds after warm-up. These four decodes together take 0.2% more time on 32-bit and 4.1% less on 64-bit. The placement of the full-page check matters on the 32-bit loom. A three-way comparison of the preceding review, an inlined check and an out-of-line check measures 1.985, 2.124 and 1.982 ms for the four documents together. In this comparison each individual decode with the out-of-line check is within 1% of its preceding review. The same-binary CPU check releases zero pages on every JSON workload, with changes within 1.2%. [Contacts Directory](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/packages/shared/src/test/contactsDirectory.json) · [Channel Posts](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/packages/api/src/__tests__/fixtures/channelPosts.json) · [Init](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/packages/shared/src/test/init.json) · [Notes OpenAPI schema](https://github.com/tloncorp/tlon-apps/blob/b40110971b0f80f867169de9e2fc4a338ff1aec3/desk/app/notes/openapi.json)

| Workload (ms) | Develop 32 | Prior review 32 | Review 32 | Prior review 64 | Review 64 | Less time, 32 / 64 |
|---|---:|---:|---:|---:|---:|---:|
| Decode Contacts Directory | 0.697 | 0.338 | 0.334 | 0.356 | 0.337 | +1.0% / +5.5% |
| Decode Channel Posts | 0.259 | 0.119 | 0.118 | 0.129 | 0.122 | +0.4% / +5.0% |
| Decode Init | 4.738 | 1.423 | 1.385 | 1.507 | 1.437 | +2.7% / +4.6% |
| Decode the Notes OpenAPI schema | 0.348 | 0.177 | 0.177 | 0.192 | 0.180 | -0.3% / +6.0% |
| Decode all four documents | 6.265 | 1.980 | 1.985 | 2.146 | 2.057 | -0.2% / +4.1% |
| Encode the parsed Init value | 2.864 | 1.249 | 1.175 | 1.618 | 1.595 | +5.9% / +1.4% |

Median combined king and worker PSS during the Metagrab, source and rendering series is 271.26 and 270.87 MiB for the preceding and current 32-bit reviews, respectively. The 64-bit figures are 332.35 and 332.34 MiB. Eleven alternating checkpoint replays of events 234–249 take 0.378 and 0.376 seconds after each 32-bit binary rolls its own copy. Across five fresh-ship compilation pairs, Hoon takes 2.6% longer (2.393 to 2.455 seconds) and Lull takes 1.382 and 1.384 seconds.

On both loom widths, 656 allocator observations agree with the preceding review on cell addresses, reference counts, surviving nouns, the cell cache, page lists and free-slot bitmaps. The cases span both road directions, direct and indirect heads, shared tails, sand and RAM debugging. AddressSanitizer and UndefinedBehaviorSanitizer checks exercise both directions across a page, a shared interior cell, a broken link followed by a poisoned slot, and an indirect head. All 25 installed suite runs pass per width, with Linux `MAP_NORESERVE` for the 64-bit allocator test’s 1 TiB reservation. The ownership suite also passes in CPU-accounting builds and under AArch64 emulation at each width.

The 19 timed app and source products and 784 canonical Nock traces agree with develop. An independent noun encoder reproduces the five HTTP 403 products and both source queries. Both widths reproduce develop’s canonical lengths and SHA-256 hashes for the bootstrap core, 138 cold-replay products and 17 checkpoint products, covering 33,279,069,693 bytes per width. Develop reopens a review checkpoint saved at event 241 and replays events 242–249.
