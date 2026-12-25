# 14 · SCALE-Sim — Reported sparse utilization exceeds 100%

Check `Overall Util %` before treating it as the fraction of multiply-accumulate slots used. The numerator still counts dense work after the simulator compresses the filter.

Tested on [`main`](https://github.com/scalesim-project/SCALE-Sim/tree/5d56644a6170931508621eafc68a1c8e641821b0) · [`5d56644a6170931508621eafc68a1c8e641821b0`](https://github.com/scalesim-project/SCALE-Sim/commit/5d56644a6170931508621eafc68a1c8e641821b0) · 2026-12-21 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 14 /path/to/SCALE-Sim
```

[Input and driver](../inputs/scale.py) · Read the last case headed `Sparsity 1:4`. It uses a temporary copy of the configuration.

## Reading the result

Start from [sparsity.cfg](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/configs/sparsity.cfg#L1-L28), set `OptimizedMapping` to `false` and use the GEMM row `test,512,128,256,1:4,`. This is the nonoptimized, weight-stationary path. Every group of four has one retained weight and the inner dimension divides exactly into 64 groups. The [filter builder](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/scalesim/compute/operand_matrix.py#L274-L327) forms and condenses the pattern.

The run gives 894 total cycles excluding prefetch, zero stalls and `Overall Util % = 114.541387`. With the same denominator as the report, 894 × 128 × 128 = 14,647,296 MAC slots are available.

| Work counted | MACs | Fraction of slots |
|---|---:|---:|
| Dense · 512 × 128 × 256 | 16,777,216 | 114.541387% |
| Retained · 512 × 128 × 64 | 4,194,304 | 28.635347% |

The [operation count](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/scalesim/single_layer_sim.py#L208-L224) uses the original topology. The [percentage calculation](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/scalesim/single_layer_sim.py#L357-L365) divides this count by cycles and array size. The result is interpretable as dense-equivalent throughput, which can exceed 100%. For useful sparse utilization, the second row counts only retained products. It excludes padding and says nothing about switching activity or the separate `Compute Util %` field.

## Related work and limits of the search

[PR #120](https://github.com/scalesim-project/SCALE-Sim/pull/120) and [PR #126](https://github.com/scalesim-project/SCALE-Sim/pull/126) address sparsity. The project’s [percentage test](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/test/test_invariants.py#L204-L215) applies a 100% ceiling to a [suite including sparse cases](https://github.com/scalesim-project/SCALE-Sim/blob/5d56644a6170931508621eafc68a1c8e641821b0/test/test_invariants.py#L1-L20). This input extends beyond that suite’s example. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
