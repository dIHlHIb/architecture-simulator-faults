# 05 · Ramulator 2 — A read and a write can occupy the same bus cycles

Check the rank-switching delay before using it as a safe command spacing. The generated timing rules allow a write burst to start before the preceding read burst has finished.

Tested on [`main`](https://github.com/CMU-SAFARI/ramulator2/tree/7bead6cb7c4b03e095c6d4769ae3181a8e0bf6da) · [`7bead6cb7c4b03e095c6d4769ae3181a8e0bf6da`](https://github.com/CMU-SAFARI/ramulator2/commit/7bead6cb7c4b03e095c6d4769ae3181a8e0bf6da) · 2026-11-04 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 05 /path/to/ramulator2
```

[Input and driver](../inputs/ranks.py) · The driver calls each preset’s real Python configuration builder and enumerates occupied data cycles. No controller is run.

## Reading the result

Set `rank=2` with `DDR4_8Gb_x8` or `DDR3_4Gb_x8`. Assume both rows are already open and other timing requirements have expired. Give rank 0 a read at cycle 0 and rank 1 a write at the earliest spacing in the sibling rule.

The [DDR4](https://github.com/CMU-SAFARI/ramulator2/blob/7bead6cb7c4b03e095c6d4769ae3181a8e0bf6da/python/ramulator/dram/ddr4.py#L47-L60) and [DDR3](https://github.com/CMU-SAFARI/ramulator2/blob/7bead6cb7c4b03e095c6d4769ae3181a8e0bf6da/python/ramulator/dram/ddr3.py#L45-L57) channel constraints cover consecutive commands of the same direction. At the other rank, the [sibling path](https://github.com/CMU-SAFARI/ramulator2/blob/7bead6cb7c4b03e095c6d4769ae3181a8e0bf6da/src/ramulator/dram/node.cpp#L53-L66) uses the flagged rule. Thus the larger same-rank RD-to-WR value printed by the test does not protect this pair.

| Timing preset | CL / CWL / burst | Command gap | Read cycles | Write cycles | Overlap |
|---|---:|---:|---|---|---:|
| [DDR4_3200AA](https://github.com/CMU-SAFARI/ramulator2/blob/7bead6cb7c4b03e095c6d4769ae3181a8e0bf6da/python/ramulator/dram/ddr4.py#L424-L432) | 22 / 16 / 4 | 6 | 22–25 | 22–25 | 4 |
| [DDR3_2133M](https://github.com/CMU-SAFARI/ramulator2/blob/7bead6cb7c4b03e095c6d4769ae3181a8e0bf6da/python/ramulator/dram/ddr3.py#L274-L282) | 13 / 10 / 4 | 6 | 13–16 | 16–19 | 1 |

Both rules allow a gap of `nBL + nCS = 4 + 2`. Even with zero turnaround guard, keeping the bursts in order on one data bus requires `gap + nCWL ≥ nCL + nBL`. This gives minimum gaps of 10 and 7 cycles respectively. These are lower bounds. An actual controller can introduce more delay. This is a check of the generated constraints only.

## Related work and limits of the search

[Issue #102](https://github.com/CMU-SAFARI/ramulator2/issues/102) addresses the opposite direction, a write followed by a read. The [DDR4](https://github.com/CMU-SAFARI/ramulator2/commit/d5c2dd98fc6dfed2ab3ade69aef77f884d7d6f11) and [DDR3](https://github.com/CMU-SAFARI/ramulator2/commit/ec64704dad529deab59f520163b02ff93fd393ca) timing revisions retain the sibling rule tested here. The [search](../README.md#scope-and-prior-work) included source files from 5 forks. No earlier report or fix for this specific case surfaced in the material checked.
