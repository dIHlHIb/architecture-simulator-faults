# 12 · LLM-Viewer — Chat adds the same weight footprint for every token

The chat graph’s `memory_consumption_weight` grows with generation length. It also changes the prefill field in that response. These values can greatly exceed the bytes needed to store the modeled projection weights.

Tested on [`main`](https://github.com/hahnyuan/LLM-Viewer/tree/1893e4b5705de4cec267562fdce5f6e5b9229ba2) · [`1893e4b5705de4cec267562fdce5f6e5b9229ba2`](https://github.com/hahnyuan/LLM-Viewer/commit/1893e4b5705de4cec267562fdce5f6e5b9229ba2) · 2024-09-11 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 12 /path/to/LLM-Viewer
```

[Input and driver](../inputs/viewer.py) · Read both weight columns for all three calls. Only the stage and requested generation length change.

## Reading the result

Use the graph function behind the [backend response](https://github.com/hahnyuan/LLM-Viewer/blob/1893e4b5705de4cec267562fdce5f6e5b9229ba2/backend_app.py#L17-L31) with an A100, a 128-token prompt, batch 1, FP16 and `tp_size=1`. Run prefill alone, then chat with one and two generated tokens. The driver supplies local model dimensions through a stand-in for the configuration loader. It starts no server and needs no model weights.

| Request | Weight bytes for requested stage | Prefill weight bytes in same response |
|---|---:|---:|
| Prefill alone | 12,952,010,752 | 12,952,010,752 |
| Chat, 1 token | 25,904,021,504 | 25,904,021,504 |
| Chat, 2 tokens | 38,856,032,256 | 38,856,032,256 |

The [seven projections](https://github.com/hahnyuan/LLM-Viewer/blob/1893e4b5705de4cec267562fdce5f6e5b9229ba2/configs/Llama.py#L38-L58) have four square attention matrices and three feed-forward matrices per layer. Their FP16 storage is `2 × 32 × (4 × 4,096² + 3 × 4,096 × 11,008) = 12,952,010,752` bytes. The same weights serve every token. The field in this calculation excludes the later output head, and the count excludes KV storage and activations.

The analyzer [defines the field as a footprint](https://github.com/hahnyuan/LLM-Viewer/blob/1893e4b5705de4cec267562fdce5f6e5b9229ba2/model_analyzer.py#L430-L447). The [chat loop](https://github.com/hahnyuan/LLM-Viewer/blob/1893e4b5705de4cec267562fdce5f6e5b9229ba2/get_model_graph.py#L121-L135) shares the prefill dictionary and accumulates every decode field into it. Traffic and work can accumulate across tokens. The storage required for one fixed set of weights stays constant.

## Related work and limits of the search

[PR #14](https://github.com/hahnyuan/LLM-Viewer/pull/14) adds tensor parallelism. A fork already changes [attention partitioning](https://github.com/wjw1729/LLM-Viewer/blob/b50b41784fe9ddabaedcc006df7f28d5921deab4/model_analyzer.py#L660-L685) and [parallel settings in chat](https://github.com/wjw1729/LLM-Viewer/blob/b50b41784fe9ddabaedcc006df7f28d5921deab4/get_model_graph.py#L155-L170). Its chat loop still adds the decode fields. This check uses a single device and makes no claim about sharding. The [search](../README.md#scope-and-prior-work) included source files from 5 forks. No earlier report or fix for this specific case surfaced in the material checked.
