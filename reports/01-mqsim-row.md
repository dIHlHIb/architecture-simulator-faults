# 01 · MQSim — A longer DRAM transfer finishes sooner

A cached write of 9 KiB takes less simulated DRAM time than its first 8 KiB. Check the transfer time used to schedule cache events when a request crosses a row boundary.

Tested on [`master`](https://github.com/CMU-SAFARI/MQSim/tree/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16) · [`51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16`](https://github.com/CMU-SAFARI/MQSim/commit/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16) · 2025-10-09 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 01 /path/to/MQSim
```

[Input and driver](../inputs/flash.cc) · Read the first three lines. The driver calls the inline estimator from the upstream header.

## Reading the result

Use the [sample SSD settings](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/ssdconfig.xml#L18-L26) and the [write-cache mode](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/workload.xml#L30-L45) with a write of 18 sectors. The example flow in the distribution uses 8 sectors. This test changes the size. The [advanced manager](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/src/ssd/Data_Cache_Manager_Flash_Advanced.cpp#L271-L338) adds sectors over the transactions in a host request and [schedules the result](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/src/ssd/Data_Cache_Manager_Flash_Advanced.cpp#L520-L535). With room in the cache and no back pressure, 18 sectors of 512 bytes can therefore reach the estimator together.

The row size is 8,192 bytes. The burst size is 1 byte, the [documented rate](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/README.md#L69-L74) is 100 MT/s in this configuration, the [rate conversion](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/src/ssd/Data_Cache_Manager_Base.cpp#L17) gives 10 ns, and tRCD, tCL and tRP are each 13 ns.

| Bytes | Returned time (ns) | Data alone at the one-row rate (ns) |
|---:|---:|---:|
| 8,192 | 40,986 | 40,960 |
| 9,216 | 154 | 46,080 |
| 16,384 | 41,025 | 81,920 |

The [one-row expression](https://github.com/CMU-SAFARI/MQSim/blob/51f0f2d3fed92d88ef4a0fa61a38024b07bf9d16/src/ssd/Data_Cache_Manager_Base.h#L66-L76) charges 10 ns per two bytes. At that rate 9,216 bytes need 4,608 transfers even before row overhead. Charging two sets of tRCD and tCL and one intervening tRP would give 46,145 ns for serial rows. That last figure depends on the overhead convention. The reversal already follows from the data alone.

In the longer path the integer count of complete rows is halved. For 9 KiB it becomes zero. The remaining 1,024 bytes are divided by the time per burst, giving 102 whole ticks. Two 26 ns charges bring that to 154 ns. This check concerns consistency within the estimator and makes no prediction of physical DDR speed or host latency.

## Related work and limits of the search

[Issue #53](https://github.com/CMU-SAFARI/MQSim/issues/53) concerns request-size latency trends. It does not isolate the cache timing calculation. The [recent history of this header](https://github.com/CMU-SAFARI/MQSim/commit/6d57094ba12b186fff14dcbdc29af3b5fcfe1e6f) includes a refactor. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
