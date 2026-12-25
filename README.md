# Architecture simulators and estimators

Fourteen checks for numbers that can mislead under specific settings. Each report gives a small input, a result from the upstream source and a way to work out what the number should be. The source snapshots were checked on 25 December 2026.

| Report | Tool | Number to check | Trigger in the example |
|---|---|---|---|
| [01](reports/01-mqsim-row.md) | MQSim | Cache DRAM time falls from 40,986 ns to 154 ns for 8 to 9 KiB. | Advanced write cache, 8 KiB rows, one transfer spanning rows. |
| [02](reports/02-mqsim-idle.md) | MQSim | The XML idle fraction is 0.967742 over a fully busy interval. | One die, data input followed immediately by a page program. |
| [03](reports/03-hbm2-stacks.md) | DRAMPower | A recorded ACT receives 0 pJ on stacks 1–3 versus 332.308 pJ on stack 0. | HBM2 core API, explicit stack coordinates, four-stack example. |
| [04](reports/04-hbm2-currents.md) | DRAMPower | VDD refresh currents become the VPP pair. The VPP pair reads zero. | HBM2 specification with separate refresh currents. |
| [05](reports/05-ramulator-ranks.md) | Ramulator 2 | The cross-rank delay allows four overlapping data cycles on DDR4 and one on DDR3. | Two ranks on one channel, read on one followed by write on the other. |
| [06](reports/06-champsim-open-row.md) | ChampSim | A same-row write becomes a miss and needs 48 ticks to be ready instead of 24. | Write queue reaches 56 of 64 while a read hit is scheduled off the bus. |
| [07](reports/07-gem5-corrector.md) | gem5 | The backward-history table reads entry 32 and trains entry 130. | TAGE_SC_L_64KB, instShiftAmt set to 2, branch PC 0x104. |
| [08](reports/08-zsim-treelru.md) | zsim | The set evicts way 0 while its tree traversal selects way 2. | Four-way nonterminal SetAssoc cache, TreeLRU, equally shared valid lines. |
| [09](reports/09-scarab-partition.md) | Scarab | The chosen split gives 150 misses. A legal split gives 70. | Two cores, shared four-way L1, demand miss metric and brute-force search. |
| [10](reports/10-expert-flops.md) | llm-analysis | The forward MLP count stays at 352,321,536 FLOPs when two experts require 704,643,072. | Gated mixture of eight experts, two selected per token. |
| [11](reports/11-genz-prefill.md) | GenZ | The routed down projection has width 700,416 where the configuration gives 90,112. | DeepSeek-MoE-16B, ordinary 128-token prefill, no parallel splits. |
| [12](reports/12-viewer-chat.md) | LLM-Viewer | A fixed 12,952,010,752-byte weight footprint triples after two decode steps. | Single-device FP16 Llama-2-7B, chat mode, batch one. |
| [13](reports/13-scale-batch.md) | SCALE-Sim | Batch four returns the same 1,788 cycles as batch one. Four GEMMs need at least 4,096. | Detailed simulation, GEMM CSV with integer batch column, one 128 × 128 array. |
| [14](reports/14-scale-sparse.md) | SCALE-Sim | Overall Util is 114.54%. Useful sparse work occupies 28.64% of available MAC slots. | Weight-stationary 1:4 sparsity, nonoptimized mapping, 128 × 128 array. |

## Run the checks

Use a trusted local source tree. From this directory, give the report number and the root of your checkout. For example, to check the idle fraction in MQSim, run

```sh
python3 check.py 02 /path/to/MQSim
```

Compare the printed numbers with the calculation in the linked report. A successful exit means the check ran. A different result may reflect a change in your version. If a file layout, function signature or source marker changes, the driver may stop before it can test the behavior. Reports 01–02, 03–04 and 13–14 run in pairs.

To reproduce all checks, place the source trees in sibling directories with the names below. The commit links pin the tested versions. Use the following command with their common parent.

```sh
python3 check.py all /path/to/sources
```

| Directory under sources | Branch | Tested revision | Reports |
|---|---|---|---|
| `MQSim` | `master` | [`51f0f2d3fed9`](https://github.com/CMU-SAFARI/MQSim/tree/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16) · 2025-10-09 | 01, 02 |
| `DRAMPower` | `master` | [`a2068bc58411`](https://github.com/tukl-msd/DRAMPower/tree/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d) · 2026-09-07 | 03, 04 |
| `ramulator2` | `main` | [`7bead6cb7c4b`](https://github.com/CMU-SAFARI/ramulator2/tree/7bead6cb7c4b03e095c6d4769ae3181a8e0bf6da) · 2026-11-04 | 05 |
| `ChampSim` | `develop` | [`56f0d18b8b3c`](https://github.com/ChampSim/ChampSim/tree/56f0d18b8b3cdcfd9e30ebcc29c9cf24e5823438) · 2026-10-26 | 06 |
| `gem5` | `develop` | [`697cce40961b`](https://github.com/gem5/gem5/tree/697cce40961b639db83d9cee845dc3982a436373) · 2026-12-25 | 07 |
| `zsim` | `master` | [`f524c05647a1`](https://github.com/s5z/zsim/tree/f524c05647a152f44f85ad445de3dcf9e4610bfd) · 2023-11-27 | 08 |
| `scarab` | `main` | [`772f38c9456f`](https://github.com/litz-lab/scarab/tree/772f38c9456fdca8d1ecccdb878642cd5e1c1089) · 2026-12-23 | 09 |
| `llm-analysis` | `main` | [`d841e40aec8c`](https://github.com/cli99/llm-analysis/tree/d841e40aec8c84b9e76ba9cfbce67418adb172bd) · 2024-11-13 | 10 |
| `GenZ-LLM-Analyzer` | `main` | [`bc2df484b9cf`](https://github.com/astra-sim/GenZ-LLM-Analyzer/tree/bc2df484b9cf2d1cd9ea6c881afab3ac980a2a07) · 2026-11-10 | 11 |
| `LLM-Viewer` | `main` | [`1893e4b5705d`](https://github.com/hahnyuan/LLM-Viewer/tree/1893e4b5705de4cec267562fdce5f6e5b9229ba2) · 2024-09-11 | 12 |
| `SCALE-Sim` | `main` | [`5d56644a6170`](https://github.com/scalesim-project/SCALE-Sim/tree/5d56644a6170931508621eafc68a1c8e641821b0) · 2026-12-21 | 13, 14 |

Use Python 3 with NumPy and pandas, plus C11 and C++17 compilers. The tested environment used Python 3.14.8, NumPy 2.5.5, pandas 3.1.2 and Apple Clang 21 on macOS. The checks took about ten seconds with the sources already present. Other toolchains have not been verified.

For 03–04, place [DRAMUtils v1.16.0](https://github.com/tukl-msd/DRAMUtils/tree/v1.16.0) and [nlohmann/json v3.11.3](https://github.com/nlohmann/json/tree/v3.11.3) next to `DRAMPower` in directories named `DRAMUtils` and `json`. The driver uses their headers. It does not fetch sources, start servers or require a complete simulator build.

## Scope and prior work

The reports link to the source and related public discussions. Searches on 25 December 2026 covered open and closed GitHub issues and pull requests, selected review threads, file history and relevant files in five or six forks per project. The searches used project-specific terms and a sample of recently updated forks among those returned by a stars-sorted listing. This cannot establish priority. In particular, [report 05](reports/05-ramulator-ranks.md) distinguishes the opposite bus direction and [report 12](reports/12-viewer-chat.md) credits a fork for related parallelism work.

## Limits

- The checks address the named fields and decisions on small inputs. They do not measure end-to-end performance, physical hardware behavior or effects on published results.
- Checks 01–04 include upstream headers and implementation files directly. Check 05 reads generated timing rules. Checks 06–09 load complete upstream methods or classes into temporary drivers with simplified surroundings. The reports identify which state is supplied.
- Checks 10–12 call upstream Python analysis or graph functions, with local configuration data or unused dependencies isolated where needed. Checks 13–14 run the SCALE-Sim simulation and read its output files.
- The [inputs](inputs/) and [driver](check.py) contain no proposed fixes. The upstream source trees remain separate and subject to their own licenses.

## How this was made

AI systems did the analysis, wrote the programs and drafted the text. Independent AI reviews checked the reasoning and examples. The final AI review reran every included case against fresh upstream source and independently derived the expected value, bound or consistency test. No person has verified the results. There has been no human expert or journal review.

By [dIHlHIb](https://github.com/dIHlHIb). The [license](LICENSE) covers the text under CC BY 4.0 and the driver and inputs under MIT. See [CITATION.cff](CITATION.cff) for citation details.
