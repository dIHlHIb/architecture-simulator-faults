# 13 · SCALE-Sim — The workload cycle total omits the batch count

Do not use the detailed path’s `Total Cycles` or `get_total_cycles()` as the total for a batched GEMM without checking the batch count. The single-row example returns one matrix multiplication’s cycles even when the row requests four.

Tested on [`main`](https://github.com/scalesim-project/SCALE-Sim/tree/5d56644a6170931508621eafc68a1c8e641821b0) · [`5d56644a6170931508621eafc68a1c8e641821b0`](https://github.com/scalesim-project/SCALE-Sim/commit/5d56644a6170931508621eafc68a1c8e641821b0) · 2026-12-21 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 13 /path/to/SCALE-Sim
```

[Input and driver](../inputs/scale.py) · Read the first four cases. The driver runs the upstream simulator and reads the reports. A dash indicates an unqueried value.

## Reading the result

Use [tpuv4.cfg](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/configs/tpuv4.cfg#L1-L23), which models one 128 × 128 array, and the GEMM row `test,512,128,256,4,` under `Layer,M,N,K,batch,`. The [reader](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/scalesim/topology_utils.py#L100-L123) accepts an integer fifth column. The [converter](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/scalesim/stablehlo_converter.py#L777-L784) describes independent per-head GEMMs, with one simulated per head shape and scaling downstream.

| Input | Path | Total Cycles excluding prefetch | get_total_cycles() |
|---|---|---:|---:|
| One row, batch 1 | Detailed | 1,788 | 1,788 |
| One row, batch 4 | Detailed | 1,788 | 1,788 |
| Four rows, batch 1 | Detailed | 1,788 each | 7,152 |
| One row, batch 4 | Analytical bypass | 7,152 | — |

At most 16,384 multiply-accumulates fit in one cycle on this array. Four dense GEMMs require `4 × 512 × 128 × 256 = 67,108,864` of them. Even perfect packing needs **4,096 cycles**. This bound avoids assuming that every head must pay separate startup costs. The four-row run is a serial reference.

The [report description](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/README.md#L155-L160) labels the field as cycles for the layer. The [detailed reporter](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/scalesim/simulator.py#L223-L257) and the [sum](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/scalesim/simulator.py#L289-L303) behind the [workload API](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/scalesim/scale_sim.py#L243-L255) use the per-head result without scaling. The time report also gives 1.296913 µs for both single rows. The [bypass calculation](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/scalesim/latency_model/calibration/bypass_compute.py#L157-L190) uses batch and a separate time model, giving 1.790688 µs for batch four. Neither time is a measured hardware latency.

## Related work and limits of the search

[Issue #45](https://github.com/scalesim-project/SCALE-Sim/issues/45) asks about batching. [PR #173](https://github.com/scalesim-project/SCALE-Sim/pull/173) covers the release with TPU latency modeling. The test concerns the integer batch field already recognized in this version. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
