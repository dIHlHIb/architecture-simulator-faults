# 02 · MQSim — A busy flash chip reports 96.8% idle time

The per-chip XML field `Fraction_of_Time_Idle` can count program execution as idle. A transfer and a program fill the entire example, so the idle fraction must be zero.

Tested on [`master`](https://github.com/CMU-SAFARI/MQSim/tree/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16) · [`51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16`](https://github.com/CMU-SAFARI/MQSim/commit/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16) · 2025-10-09 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 02 /path/to/MQSim
```

[Input and driver](../inputs/flash.cc) · Read the end time and XML after the three DRAM timings. The test uses MQSim’s chip, event engine and XML writer.

## Reading the result

One SLC die receives a page program. The driver starts data input at time zero, [ends it at 25,000 ns](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/src/nvm_chip/flash_memory/Flash_Chip.h#L57-L66) and lets the [chip schedule and finish execution](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/src/nvm_chip/flash_memory/Flash_Chip.cpp#L112-L144) for 750,000 ns. The event engine ends at 775,000 ns. There is no suspended command, second die, overlap or tail interval.

| XML fraction | Observed | From the event intervals |
|---|---:|---:|
| Execution | 0.967742 | 750,000 / 775,000 |
| Transfer | 0.032258 | 25,000 / 775,000 |
| Both | 0 | 0 |
| Idle | 0.967742 | 0 |

Idle time is elapsed time minus the union of execution and transfer. The two adjacent intervals cover every tick. The [XML expression](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/src/nvm_chip/flash_memory/Flash_Chip.cpp#L269-L295) subtracts transfer and overlap from elapsed time and leaves execution in the result. The [device report](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/src/exec/SSD_Device.cpp#L436-L447) calls the chip reporter. The test sets the transfer duration directly and checks only this field for one completed operation.

## Related work and limits of the search

[Issue #56](https://github.com/CMU-SAFARI/MQSim/issues/56) asks about per-request transfer and execution statistics. The observation here concerns the chip-wide idle fraction. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
