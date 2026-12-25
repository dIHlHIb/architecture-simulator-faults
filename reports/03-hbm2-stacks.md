# 03 · DRAMPower — Recorded activations on later stacks get zero energy

For an HBM2 trace that addresses more than one stack, check each bank’s activation energy `E_act`. Moving the same command to another stack preserves its count but loses its energy in this example.

Tested on [`master`](https://github.com/tukl-msd/DRAMPower/tree/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d) · [`a2068bc58411ff36abb2f6aab74b1a5fbe98e93d`](https://github.com/tukl-msd/DRAMPower/commit/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d) · 2026-09-07 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 03 /path/to/DRAMPower
```

[Input and driver](../inputs/hbm.cc) · Read the four stack lines. The driver calls the actual HBM2 core, statistics and energy code. It also runs check 04.

## Reading the result

Use the [supplied HBM2 specification](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/tests/tests_drampower/resources/hbm2.json#L1-L54) with one device, two pseudo-channels, four stacks and eight banks per stack. In four separate runs, issue ACT at cycle 0 and PRE at cycle 15 to bank 0 of pseudo-channel 0. Request statistics at cycle 16.

| Stack | Bank slot | ACT count | Returned E_act (pJ) |
|---:|---:|---:|---:|
| 0 | 0 | 1 | 332.307692 |
| 1 | 8 | 1 | 0 |
| 2 | 16 | 1 | 0 |
| 3 | 24 | 1 | 0 |

The banks have identical timings and currents. In the model’s [activation equation](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/src/DRAMPower/DRAMPower/standards/hbm2/core_calculation_HBM2.cpp#L26-L30), `idd0 = iBeta = 56 mA`, so the precharge term cancels. Subtracting the 20 mA active background leaves 36 mA for ten cycles of 10/13 ns each. The second supply contributes zero. Each ACT therefore contributes `1.2 V × 36 mA × 10 × (10/13 ns) = 332.307692 pJ`.

The [bank mapping](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/src/DRAMPower/DRAMPower/util/RegisterMapping.h#L25-L34) and [statistics](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/src/DRAMPower/DRAMPower/standards/hbm2/HBM2Core.cpp#L310-L330) account for stacks. The [energy loop](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/src/DRAMPower/DRAMPower/standards/hbm2/core_calculation_HBM2.cpp#L78-L100) uses a stride that includes all stacks but visits only eight slots per pseudo-channel and device.

This path is available through the [public HBM2 core](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/src/DRAMPower/DRAMPower/standards/hbm2/HBM2.h#L41-L49) with explicit HBM2 commands. [Conversion from a generic command](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/src/DRAMPower/DRAMPower/standards/hbm2/HBM2Command.cpp#L8-L14) sets stack zero. The example establishes no error for a stack-zero-only trace.

## Related work and limits of the search

[HBM2 support](https://github.com/tukl-msd/DRAMPower/commit/0b161e472726690eb6e9d13f395d2bb5c53b0d4f) includes both the counter and energy paths. [Issue #159](https://github.com/tukl-msd/DRAMPower/issues/159) and [PR #160](https://github.com/tukl-msd/DRAMPower/pull/160) concern intervals after refresh. This example issues no refresh. I also checked [PR #158](https://github.com/tukl-msd/DRAMPower/pull/158). The [search](../README.md#scope-and-prior-work) included source files from 5 forks. No earlier report or fix for this specific case surfaced in the material checked.
