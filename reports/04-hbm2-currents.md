# 04 · DRAMPower — Refresh currents cross supply domains

Inspect `iXX5X` and `iXX5PB` after loading custom HBM2 power parameters. The memory specification loses both supplied VDD refresh currents when it reads the VPP pair.

Tested on [`master`](https://github.com/tukl-msd/DRAMPower/tree/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d) · [`a2068bc58411ff36abb2f6aab74b1a5fbe98e93d`](https://github.com/tukl-msd/DRAMPower/commit/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d) · 2026-09-07 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 04 /path/to/DRAMPower
```

[Input and driver](../inputs/hbm.cc) · Read the final two lines. The driver uses the upstream memory specification constructor, with distinct inputs to make their destinations visible.

## Reading the result

Start with the [test specification](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/tests/tests_drampower/resources/hbm2.json#L17-L47). Its four refresh currents are all zero, which hides this case. Supply different all-bank and per-bank currents for the two rails. These are diagnostic inputs to the typed specification, expressed in amperes and shown here in mA.

| Domain | Input fields | Expected (mA) | Read back (mA) |
|---|---|---:|---:|
| 0 · VDD | `idd5b`, `idd5bpb` | 180, 70 | 12, 4 |
| 1 · VPP | `ipp5b`, `ipp5bpb` | 12, 4 | 0, 0 |

A domain-preserving conversion must retain the pair on each rail, just as it does for the adjacent read and write currents. The [constructor](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/src/DRAMPower/DRAMPower/memspec/MemSpecHBM2.cpp#L61-L89) first stores the IDD pair in VDD. While loading VPP it writes the IPP pair into those same VDD entries. The [energy calculation](https://github.com/tukl-msd/DRAMPower/blob/a2068bc58411ff36abb2f6aab74b1a5fbe98e93d/src/DRAMPower/DRAMPower/standards/hbm2/core_calculation_HBM2.cpp#L63-L77) reads the arrays by domain. The check ends at the converted values. The chosen currents do not describe a particular device.

## Related work and limits of the search

The assignments appear in the [HBM2 implementation](https://github.com/tukl-msd/DRAMPower/commit/0b161e472726690eb6e9d13f395d2bb5c53b0d4f). [PR #158](https://github.com/tukl-msd/DRAMPower/pull/158) and the [refresh interval report](https://github.com/tukl-msd/DRAMPower/issues/159) cover other HBM2 behavior. The mismatch is present before issuing a command. The [search](../README.md#scope-and-prior-work) included source files from 5 forks. No earlier report or fix for this specific case surfaced in the material checked.
