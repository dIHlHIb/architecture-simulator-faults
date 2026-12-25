# 08 · zsim — TreeLRU selects the ordinary LRU victim

The set-associative replacement entry point can choose a different way from the tree policy selected in the configuration. The example separates the two with four accesses.

Tested on [`master`](https://github.com/s5z/zsim/tree/f524c05647a152f44f85ad445de3dcf9e4610bfd) · [`f524c05647a152f44f85ad445de3dcf9e4610bfd`](https://github.com/s5z/zsim/commit/f524c05647a152f44f85ad445de3dcf9e4610bfd) · 2023-11-27 UTC

## Check your version

From the [package root](../README.md#run-the-checks), with a local source tree and the listed dependencies, run

```sh
python3 check.py 08 /path/to/zsim
```

[Input and driver](../inputs/tree.cc) · Compare the virtual replacement call with the tree traversal on the same state.

## Reading the result

Set [`array.type="SetAssoc"` and `array.ways=4`](https://github.com/s5z/zsim/blob/f524c05647a152f44f85ad445de3dcf9e4610bfd/src/init.cpp#L101-L110) with [`repl.type="TreeLRU"`](https://github.com/s5z/zsim/blob/f524c05647a152f44f85ad445de3dcf9e4610bfd/src/init.cpp#L145-L162) in a nonterminal cache. The [terminal filter cache](https://github.com/s5z/zsim/blob/f524c05647a152f44f85ad445de3dcf9e4610bfd/src/init.cpp#L285-L291) restricts the policy. Give the four valid lines no sharers and access ways 0, 2, 3, 1 in order.

| Way | 0 | 1 | 2 | 3 |
|---|---:|---:|---:|---:|
| Last visit | 1 | 4 | 2 | 3 |

The last visit was in the left pair, so the tree chooses the right pair. Way 3 was touched more recently there, leaving **way 2**. Equivalently, compare the pair maxima 4 and 3 and then the timestamps 2 and 3. The [tree’s own traversal](https://github.com/s5z/zsim/blob/f524c05647a152f44f85ad445de3dcf9e4610bfd/src/repl_policies.h#L146-L192) also returns 2.

[SetAssocArray](https://github.com/s5z/zsim/blob/f524c05647a152f44f85ad445de3dcf9e4610bfd/src/cache_arrays.cpp#L50-L61) calls `rankCands` through the policy interface. The tree class inherits the [LRU ranking entry point](https://github.com/s5z/zsim/blob/f524c05647a152f44f85ad445de3dcf9e4610bfd/src/repl_policies.h#L98-L146), which chooses the global minimum timestamp here. The driver prints `set-associative choice 0, tree traversal 2`. It uses upstream policy classes with stand-ins for the candidate iterator, allocation and coherence state. Other array types are outside this check.

## Related work and limits of the search

The [policy history](https://github.com/s5z/zsim/commit/56684e398ff976d135a597978eb286e8a8520b64) goes back to the initial release. [Issue #77](https://github.com/s5z/zsim/issues/77) concerns replacement in an L1 instruction cache. This example uses a nonterminal cache. The [search](../README.md#scope-and-prior-work) included source files from 6 forks. No earlier report or fix for this specific case surfaced in the material checked.
