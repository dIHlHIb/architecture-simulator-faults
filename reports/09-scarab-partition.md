# 09 · Scarab — A shared-cache search favors the split with more misses

With a global miss objective the exhaustive search can prefer a 1+3 split over 2+2 even when each core benefits from a second way. Inspect the scores before relying on the selected allocation.

Tested on [`main`](https://github.com/litz-lab/scarab/tree/772f38c9456fdca8d1ecccdb878642cd5e1c1089) · [`772f38c9456fdca8d1ecccdb878642cd5e1c1089`](https://github.com/litz-lab/scarab/commit/772f38c9456fdca8d1ecccdb878642cd5e1c1089) · 2026-12-23 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 09 /path/to/scarab
```

[Input and driver](../inputs/ways.c) · The driver prints all three scores, independently counted misses and the selected split.

## Reading the result

Use [shared-cache partitioning](https://github.com/litz-lab/scarab/blob/772f38c9456fdca8d1ecccdb878642cd5e1c1089/src/memory/cache_part.c#L110-L126), two cores, four ways, `private_l1=0`, `l1_part_on=1` and [`l1_cache_repl_policy=10`](https://github.com/litz-lab/scarab/blob/772f38c9456fdca8d1ecccdb878642cd5e1c1089/src/libs/cache_lib.h#L48-L61). Set [`l1_part_use_stalling=0`](https://github.com/litz-lab/scarab/blob/772f38c9456fdca8d1ecccdb878642cd5e1c1089/src/memory/memory.param.def#L333-L342) and select [GLOBAL_MISS_RATE and BRUTE_FORCE](https://github.com/litz-lab/scarab/blob/772f38c9456fdca8d1ecccdb878642cd5e1c1089/src/memory/cache_part.c#L396-L420).

Give each core 100 demand accesses in its shadow cache. Core 0 has 80 hits at position 1 and core 1 has 50, with all other accesses cold. For example, for each core alternate two lines in one monitored set for 82 and 52 accesses respectively, then use fresh lines in that set. Space accesses apart so their timestamps differ. [Position zero is most recent](https://github.com/litz-lab/scarab/blob/772f38c9456fdca8d1ecccdb878642cd5e1c1089/src/libs/cache_lib.c#L1189-L1225), so one way misses on every access and two ways retain both lines.

| Ways for cores 0 + 1 | Score from the program | Misses out of 200 |
|---|---:|---:|
| 1 + 3 | 20 | 100 + 50 = 150 |
| 2 + 2 | 70 | 20 + 50 = 70 |
| 3 + 1 | 50 | 20 + 100 = 120 |

The [curve builder](https://github.com/litz-lab/scarab/blob/772f38c9456fdca8d1ecccdb878642cd5e1c1089/src/memory/cache_part.c#L552-L565) stores the miss fraction for one way at index zero, two at one and three at two. The [score](https://github.com/litz-lab/scarab/blob/772f38c9456fdca8d1ecccdb878642cd5e1c1089/src/memory/cache_part.c#L735-L744) weights by access counts but uses the number of ways directly as the index. Three ways then select an unwritten zero. The [exhaustive search](https://github.com/litz-lab/scarab/blob/772f38c9456fdca8d1ecccdb878642cd5e1c1089/src/memory/cache_part.c#L599-L651) selects 1+3. The test runs these three upstream functions on supplied counters. It measures the policy decision only.

## Related work and limits of the search

[PR #126](https://github.com/litz-lab/scarab/pull/126) changed cache partitioning. The example checks the mapping between measured positions and candidate allocations in the current code. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
