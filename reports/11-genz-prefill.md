# 11 · GenZ — The prefill graph uses dense width for routed experts

Inspect the `D` column of the routed `down` row before using the ordinary prefill graph for expert work estimates. It uses the dense intermediate width for each expert. A single prefill chunk of the same size produces different dimensions.

Tested on [`main`](https://github.com/astra-sim/GenZ-LLM-Analyzer/tree/bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07) · [`bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07`](https://github.com/astra-sim/GenZ-LLM-Analyzer/commit/bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07) · 2026-11-10 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 11 /path/to/GenZ-LLM-Analyzer
```

[Input and driver](../inputs/genz.py) · Read the two generated CSV summaries. The test builds a full prefill and a chunk with zero prior context.

## Reading the result

Select [`deepseek-ai/deepseek-moe-16b-base`](https://github.com/astra-sim/GenZ-LLM-Analyzer/blob/bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07/GenZ/Models/Model_sets/misc.py#L129-L137). The configuration declares 64 routed experts of width 1,408, six selected per token, two shared experts and dense width 10,944. Use 128 fresh tokens with no decode tokens, one tensor and one expert partition.

| Builder and row | M | N | D |
|---|---:|---:|---:|
| Ordinary prefill · down | 2,048 | 12 | 700,416 |
| One chunk · down | 2,048 | 12 | 90,112 |
| One chunk · shared down | 2,048 | 128 | 2,816 |

Under the builder’s even allocation, `128 × 6 / 64 = 12` tokens reach each routed expert. Its grouped matrix convention combines the widths, giving `64 × 1,408 = 90,112` for the routed row. Shared experts add a separate `2 × 1,408` width. The ordinary width is exactly `64 × 10,944`.

[Ordinary prefill](https://github.com/astra-sim/GenZ-LLM-Analyzer/blob/bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07/GenZ/Models/get_language_model.py#L136-L151) calls the [generic builder](https://github.com/astra-sim/GenZ-LLM-Analyzer/blob/bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07/GenZ/Models/ffn.py#L12-L45). The [chunked path](https://github.com/astra-sim/GenZ-LLM-Analyzer/blob/bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07/GenZ/Models/get_language_model.py#L278-L288) uses [model selection](https://github.com/astra-sim/GenZ-LLM-Analyzer/blob/bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07/GenZ/Models/get_language_model.py#L39-L45) and the [expert-specific width](https://github.com/astra-sim/GenZ-LLM-Analyzer/blob/bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07/GenZ/Models/ffn.py#L165-L228). The fixture imports the actual builders without initializing unrelated parts of the package. Both files contain a repeat count of 28. The comparison concerns the routed row only, with no assumption that either repeat structure or aggregate model size is correct.

## Related work and limits of the search

[DeepSeek support in the chunked path](https://github.com/astra-sim/GenZ-LLM-Analyzer/commit/81d9dc659c3ee3c97fb74a4b338408328a3a274d) provides a second builder for comparison. [Issue #3](https://github.com/astra-sim/GenZ-LLM-Analyzer/issues/3) concerns decode modeling. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
