# 07 · gem5 — Prediction reads one counter and training changes another

When checking training of the 64 KiB TAGE-SC-L statistical corrector, compare the counter selected for a branch with the counter updated for the same saved history. The two indices diverge with a nonzero instruction shift.

Tested on [`develop`](https://github.com/gem5/gem5/tree/697cce40961b639db83d9cee845dc3982a436373) · [`697cce40961b639db83d9cee845dc3982a436373`](https://github.com/gem5/gem5/commit/697cce40961b639db83d9cee845dc3982a436373) · 2026-12-25 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 07 /path/to/gem5
```

[Input and driver](../inputs/bwhist.cc) · Compare the entries printed after `read` and `trained` for each shift.

## Reading the result

Use [TAGE_SC_L_64KB](https://github.com/gem5/gem5/blob/697cce40961b639db83d9cee845dc3982a436373/src/cpu/pred/BranchPredictor.py#L860-L867) with an effective `instShiftAmt=2` in the corrector. The [parameter description](https://github.com/gem5/gem5/blob/697cce40961b639db83d9cee845dc3982a436373/src/cpu/pred/BranchPredictor.py#L263-L270) gives that setting for four-byte instructions and the [corrector can inherit the shift](https://github.com/gem5/gem5/blob/697cce40961b639db83d9cee845dc3982a436373/src/cpu/pred/BranchPredictor.py#L677-L685). The default shift of zero is a control. Use PC `0x104`, prediction before correction equal to 1, zero history and a not-taken update.

| Shift | Counter affecting prediction | Counter changed on training |
|---:|---:|---:|
| 0 | 521 | 521 |
| 2 | 32 | 130 |

The required property is agreement for the same branch and history. There is no need to select a preferred hash. With shift 2, [prediction](https://github.com/gem5/gem5/blob/697cce40961b639db83d9cee845dc3982a436373/src/cpu/pred/tage_sc_l_64KB.cc#L106-L114) forms `2 × (260 >> 2) + 1 = 131`. [Training](https://github.com/gem5/gem5/blob/697cce40961b639db83d9cee845dc3982a436373/src/cpu/pred/tage_sc_l_64KB.cc#L199-L208) forms `2 × 260 + 1 = 521`. The [common index function](https://github.com/gem5/gem5/blob/697cce40961b639db83d9cee845dc3982a436373/src/cpu/pred/statistical_corrector.cc#L194-L239) shifts each key by two more bits. With zero history both results fit the first 1,024-entry table. The [calling path](https://github.com/gem5/gem5/blob/697cce40961b639db83d9cee845dc3982a436373/src/cpu/pred/statistical_corrector.cc#L411-L475) supplies the branch PC to both operations.

The driver runs the complete upstream prediction, update and index methods with local storage. It starts counters at zero to isolate their indices, without modeling the predictor’s initial state. It detects the read by changing one counter at a time and observing the score, then scans the table after one training call. A single increment or decrement from zero needs no saturation. This tests index selection when training occurs. It gives no prediction-rate estimate.

## Related work and limits of the search

[PR #1854](https://github.com/gem5/gem5/pull/1854) and [its instruction-shift change](https://github.com/gem5/gem5/commit/1f2ed7602f2887858b00be58944e31d283203f4d) discuss PC handling. A [related review thread](https://github.com/gem5/gem5/pull/1854#discussion_r2058429057) concerns local history selection. This test is specific to the backward-history GEHL table. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
