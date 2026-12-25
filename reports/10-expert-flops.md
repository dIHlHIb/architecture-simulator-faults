# 10 · llm-analysis — Top-two routing gets one expert’s FLOP count

Check `get_num_flops_fwd_per_layer_mlp` before using it to compare mixture-of-experts layers. Selecting two equal-sized experts for the same token leaves the returned operation count unchanged.

Tested on [`main`](https://github.com/cli99/llm-analysis/tree/d841e40aec8c84b9e76ba9cfbce67418adb172bd) · [`d841e40aec8c84b9e76ba9cfbce67418adb172bd`](https://github.com/cli99/llm-analysis/commit/d841e40aec8c84b9e76ba9cfbce67418adb172bd) · 2024-11-13 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 10 /path/to/llm-analysis
```

[Input and driver](../inputs/experts.py) · Compare the reported and directly counted matrix FLOPs. The driver constructs the upstream model and calls its method for both settings.

## Reading the result

Use batch size 1, sequence length 1, hidden width 4,096, gated feed-forward width 14,336, eight experts and no parallel splitting. Only `moe_top_k` changes.

| Experts selected | Returned FLOPs | Matrix FLOPs |
|---:|---:|---:|
| 1 | 352,321,536 | 352,321,536 |
| 2 | 352,321,536 | 704,643,072 |

Each expert applies gate, up and down projections. Each projection uses 4,096 × 14,336 weights once per token. At two FLOPs per multiply-add this is `3 × 4,096 × 14,336 × 2` per selected expert. This count excludes routing and nonlinearities.

The [parameter calculation](https://github.com/cli99/llm-analysis/blob/d841e40aec8c84b9e76ba9cfbce67418adb172bd/llm_analysis/analysis.py#L283-L296) treats the width as per expert and the [active parameter count](https://github.com/cli99/llm-analysis/blob/d841e40aec8c84b9e76ba9cfbce67418adb172bd/llm_analysis/analysis.py#L319-L332) scales with the selection count. The [forward MLP expression](https://github.com/cli99/llm-analysis/blob/d841e40aec8c84b9e76ba9cfbce67418adb172bd/llm_analysis/analysis.py#L941-L956) includes the gated matrix factor but no selection count. The [layer total](https://github.com/cli99/llm-analysis/blob/d841e40aec8c84b9e76ba9cfbce67418adb172bd/llm_analysis/analysis.py#L966-L980) calls it. These results concern modeled arithmetic only. The driver supplies an empty module for the unused command-line interface.

## Related work and limits of the search

[PR #9](https://github.com/cli99/llm-analysis/pull/9) added mixture-of-experts support. [Issue #20](https://github.com/cli99/llm-analysis/issues/20) discusses Mixtral inference. I also repeated the one-token check on the [later feature branch](https://github.com/cli99/llm-analysis/commit/bb12fde789e0139db3ed2d377df0e89926050d15) with the same two results. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
