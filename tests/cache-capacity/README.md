# How much room does the temporary memo cache need?

**Use 200,000 entries for these workloads.** On a 2 GiB VM with swap, the [one-line change](https://github.com/yapishu/vere/commit/be0a5942643834888f3525d9ed6cc0dbda5aeca8) cuts the mean Groups update from **424.4 to 366.1 seconds** and the reinstall from **426.7 to 361.7 seconds**. The worker uses about **16.2 MiB more peak RSS** averaged across those tasks.

[The limit](https://github.com/yapishu/vere/blob/be0a5942643834888f3525d9ed6cc0dbda5aeca8/pkg/vere/main.c#L209-L212) counts entries per temporary table. [The table](https://github.com/yapishu/vere/blob/be0a5942643834888f3525d9ed6cc0dbda5aeca8/pkg/noun/hashtable.c#L26-L44) grows as results arrive. A larger limit can retain more nouns during large compiles. The size of those nouns varies, so the measurements on one pier give no hard memory bound. `-C 50000` selects the smaller limit. The persistent cache stays at 50,000.

## What a ship sees

These runs compare the two actual defaults with no `-C` flag. Both builds use the same develop base and the same ship kernel. Every trial starts a fresh one-vCPU Linux guest from an offline copy of one full-size pier with a 1.02 GiB checkpoint. The pier and swap use NVMe-backed virtual disks. The measured interval starts at Clay commit and ends with all 25 expected Gall agents live.

| Guest | Groups 12.2 → 12.7 | 50k | 200k | Time saved | Worker peak RSS, MiB | Pairs won by 200k |
|---|---|---:|---:|---:|---:|---:|
| 2 GiB + swap | Update | 424.4 s | 366.1 s | 13.7% | 1,098.4 → 1,114.1 | 4/4 |
| 2 GiB + swap | Reinstall | 426.7 s | 361.7 s | 15.2% | 1,049.1 → 1,065.8 | 4/4 |
| 4 GiB + swap | Update | 421.8 s | 360.4 s | 14.6% | 1,099.0 → 1,114.6 | 4/4 |
| 4 GiB + swap | Reinstall | 421.3 s | 358.8 s | 14.8% | 1,049.1 → 1,065.8 | 4/4 |
| 2 GiB, no swap¹ | Update | 248.2 s | 208.5 s | 16.0% | 1,098.7 → 1,113.2 | 4/4 |
| 2 GiB, no swap¹ | Reinstall | 252.3 s | 213.7 s | 15.3% | 1,049.1 → 1,065.8 | 4/4 |

The timings and RSS figures are means of four runs. With 2 GiB and swap, individual pairs save 12.4–14.8% on updates and 14.9–15.6% on reinstalls. The builds trade cores between rounds. Compare within each row. The swapless pairs use different, faster host cores. The reinstall starts with Groups uninstalled and its desk history intact. A fresh install is measured separately below.

¹ With Linux's normal mapping policy and no swap, [both builds fail to reserve the default 2 GiB loom](data/mapping.csv) before starting the desk workload. These two rows allow that reservation with `overcommit_memory=1` inside the guest. The [Urbit cloud guide](https://docs.urbit.org/user-manual/running/cloud-hosting) describes 2 GB with swap as workable and prefers 4 GB.

### Memory pressure

The 2 GiB guests have 2 GiB of swap. These totals cover boot, desk work, validation and shutdown.

| Across eight runs per build | 50k | 200k |
|---|---:|---:|
| Swap written | 368.7 MiB | 383.4 MiB |
| Swap read back | 28.5 MiB | 26.3 MiB |
| Full memory stalls | 1.48 s | 1.56 s |

The 200k guests spend at most 2.32 seconds per run fully stalled on memory. The lowest sampled `MemAvailable` is 996 MiB. The 4 GiB guests use no swap in any of the 16 runs. A minimal guest, one pier and one host cannot establish a universal requirement. Disk speed, other services and the amount of live state all matter.

All 138 timed VM runs exit cleanly, advance Clay by one revision, start the expected agents and return the same Groups init answer within each task. The larger default wins all 24 disk-backed pairs. The [five 512 MiB stress runs without swap](data/stress.csv) all end in OOM kills on unmodified develop, including the 50k default. That setup is useful for testing failure under pressure. It cannot distinguish the proposed limit from stock here.

## Why 200k instead of 100k?

These [guest runs](data/vm.csv) set `-C` on the same binary at all three sizes. Each row uses three runs per limit with rotating core placement. The guest still manages its own RAM and 2 GiB of swap. The host backs the virtual drives with tmpfs to focus on CPU work. Times are seconds.

| RAM | Runtime | Work | 50k | 100k | 200k | Time saved vs 50k | Pairs won by 200k |
|---|---|---|---:|---:|---:|---:|---:|
| 2 GiB | Stock | Update | 242.6 | 223.3 | 202.8 | 16.4% | 3/3 |
| 2 GiB | Stock | Reinstall | 239.8 | 218.9 | 200.4 | 16.4% | 3/3 |
| 2 GiB | Warm bit | Update | 233.0 | 216.0 | 192.1 | 17.5% | 3/3 |
| 2 GiB | Warm bit | Reinstall | 233.6 | 215.2 | 193.0 | 17.4% | 3/3 |
| 2 GiB | Packed 30 | Update | 207.9 | 192.0 | 184.9 | 11.1% | 3/3 |
| 2 GiB | Packed 30 | Reinstall | 205.6 | 191.6 | 184.9 | 10.1% | 3/3 |
| 1.5 GiB | Stock | Update | 250.2 | 227.7 | 209.3 | 16.3% | 3/3 |
| 1.5 GiB | Stock | Reinstall | 248.4 | 227.6 | 208.8 | 16.0% | 3/3 |
| 1.5 GiB | Packed 30 | Update | 212.1 | 197.9 | 189.8 | 10.5% | 3/3 |
| 1.5 GiB | Packed 30 | Reinstall | 211.5 | 196.6 | 189.7 | 10.3% | 3/3 |

On stock Vere at 2 GiB, going from 100k to 200k saves another 20.5 seconds per update and 18.4 seconds per reinstall. It costs an extra 15.3 and 16.9 MiB of peak worker RSS respectively. With Packed 30 the same increase saves 7.1 and 6.7 seconds.

The 1.5 GiB guests test a smaller memory budget to leave room for other services. At 200k their lowest sampled `MemAvailable` is 710 MiB. Warm bit refreshes the eviction bit on successful nested lookups. Packed 30 includes that change and limits admission of cheap answers when full. [Build inputs and methods](reproduce.md) pin each version.

## Other workloads

[Fresh installs](data/desks.csv) use stock Hoon 135 on disposable fake ships and the actual defaults. The two builds trade cores between rounds. These tests have no guest memory cap. Small timing differences on a shared host are noisy.

| Desk | 50k | 200k | Worker CPU seconds | Worker peak RSS, MiB | Pairs won by 200k |
|---|---:|---:|---:|---:|---:|
| Jars | 2.02 s | 1.82 s | 1.11 → 1.08 | 112.2 → 112.3 | 6/8 |
| Harness | 88.97 s | 82.00 s | 88.18 → 81.21 | 322.8 → 348.1 | 8/8 |
| Groups | 234.74 s | 200.37 s | 233.18 → 198.77 | 328.8 → 339.9 | 4/4 |

The 200k default saves 14.6% on Groups and 7.8% on Harness. The Jars worker uses only 0.03 s less CPU on average, so treat the wall-time difference cautiously.

Four [replay pairs](data/replay.csv) of the same 16,384 events average 59.25 s and 58.21 s with the recorded event checks enabled. Treat this as a regression check. The [option checks](data/options.csv) cover overrides including `-C 0` and the independent `-M` limit. Hashtable, Nock and equality tests pass with both noun widths. [Test notes](reproduce.md) cover an early shutdown fault in a separate smoke test.

On the [separate Hoon and runtime stack](profile/README.md), moving from 50k to 200k cuts an edit to `sur/groups.hoon` from 62.4 to 43.8 seconds. The interpreter executes 28% fewer bytecode instructions. About a quarter of sampled CPU time still goes to looking up noun fragments.
