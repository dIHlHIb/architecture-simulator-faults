# 06 · ChampSim — A direction switch loses an open DRAM row

A bank that already had the requested row open loses it when the channel switches to writing. This changes the next row-hit decision and bank-ready time.

Tested on [`develop`](https://github.com/ChampSim/ChampSim/tree/56f0d18b8b3cdcfd9e30ebcc29c9cf24e5823438) · [`56f0d18b8b3cdcfd9e30ebcc29c9cf24e5823438`](https://github.com/ChampSim/ChampSim/commit/56f0d18b8b3cdcfd9e30ebcc29c9cf24e5823438) · 2026-10-26 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 06 /path/to/ChampSim
```

[Input and driver](../inputs/swap.cc) · Compare the two hit flags and the last delay. The fixture supplies the initial open row and queue occupancies.

## Reading the result

Use the [example geometry and timings](https://github.com/ChampSim/ChampSim/blob/56f0d18b8b3cdcfd9e30ebcc29c9cf24e5823438/champsim_config.json#L163-L180) with 64 entries in each queue and 24 ticks each for CAS, RCD and RP. Consider one bank with row 7 open, an empty bus and no refresh. The writes address distinct columns of row 7.

1. With 55 writes queued, schedule a read hit on row 7 at tick 0. Its bank-ready time is tick 24.
2. At tick 1, the 56th write reaches the high watermark. The [normal order](https://github.com/ChampSim/ChampSim/blob/56f0d18b8b3cdcfd9e30ebcc29c9cf24e5823438/src/dram_controller.cc#L137-L143) switches direction before servicing the next packet. The read has yet to reach the bus.
3. The driver prints `read hit 1`, then `write mode 1, open rows 0`, then `same-row write hit 0, ticks to ready 48`.

The [mode switch](https://github.com/ChampSim/ChampSim/blob/56f0d18b8b3cdcfd9e30ebcc29c9cf24e5823438/src/dram_controller.cc#L209-L249) says to leave rows charged. This was a hit on a previously open row, with no intervening precharge, conflicting access or refresh. Yet the test for resetting the open row succeeds because `24 < 1 + 24`. The next [service decision](https://github.com/ChampSim/ChampSim/blob/56f0d18b8b3cdcfd9e30ebcc29c9cf24e5823438/src/dram_controller.cc#L348-L370) charges RCD plus CAS instead of just CAS.

The fixture supplies simplified queues, clock and address mapping and calls the two complete controller methods. It measures the delay to bank readiness. Bus turnaround can mask the difference in completion time.

## Related work and limits of the search

[Issue #465](https://github.com/ChampSim/ChampSim/issues/465) discusses DRAM scheduling delays. [PR #147](https://github.com/ChampSim/ChampSim/pull/147) changes controller code. The test isolates the state of an already open row during a mode switch. The same test on [master, 5f0be14a12f81baec35583dd4721afa654e93981, 2026-11-13](https://github.com/ChampSim/ChampSim/blob/5f0be14a12f81baec35583dd4721afa654e93981/src/dram_controller.cc#L204-L245) also gave a miss and 48 ticks. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
