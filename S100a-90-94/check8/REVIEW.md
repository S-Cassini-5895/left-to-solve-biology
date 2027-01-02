# Width-eight checks

I reviewed the phase-zero geometry and assignment code. I found no loss of coverage. The separate enumeration comparison and the positive walk tests provide additional checks. This harness tests local operations and a sample join. Its sample is too small to establish coverage of the full geometry.

## Geometry

The edge bound counts all horizontal edges of a new row and its intersections with the preceding row. Even the entire 8 × 10 board has only 142 edges, so the nonnegative gains stored in a byte fit. The impossible-state sentinel −999 stays negative. The 5 × 8 half has at most 67 internal edges. Its last two masks, side bits and four counters occupy disjoint key fields. The maximum counter sum before testing the first joined pair is 28. Each field of the two pending rows adds at most eight after that test, so the largest possible post-test value is 22. Five bits suffice throughout.

A half turn preserves parity, swaps the lateral bits and reverses the mask at each facing row. Complementary buckets have distinct second indices since they sum to 13. The first coordinate selects one ordering, breaking its 6 vs 6 tie with the second index. Half-turn normalization of the resulting payload pair preserves the labeled search. I found no condition that discards an interior empty row.

The test includes the actual bucket packing, sorting, seam check, classification, representative decoding and job loop from box8.hpp. It substitutes a small synthetic prefix source for the two calls to the main generator. The sample comes from three observed boards, their two half representations and nearby single-bit changes and same-parity moves. The 1,206 distinct halves give 726,615 unordered pairs of different halves. A direct scan tests all pairs site by site and matches the full set of 1,088 accepted boards and every histogram bin. A separate scalar scan checks all 65,536 two-row gains and all 33,554,432 triples of masks with row parity specified.

## Sequence checks

The padded 10 × 12 grid uses 60 slots per color. The verifier compares each directional shift after clipping, the union, and the at-least-two-neighbors operation against coordinate calculations. It uses every empty, full, singleton and pair mask for both colors plus 20,000 deterministic test masks.

The role test independently builds adjacency by coordinates. It scans all subsets of eligible sites with the target cardinality for each color, including cases in which the optimized implementation handles a single omission separately. It compares the union and intersection of feasible Q sets and all five H role masks exactly. It tests both colors of each accepted sample layout, a compact control with too few Q candidates, and 256 deterministic balanced layouts. This tests implementation agreement with the stated support rules. It does not establish those rules from first principles.

The prefilters on labels 16–19 and 90–87 require two copies of the same chain segment with disjoint sites for matching roles. The further test from 82 toward 90 follows the appropriate H and exit roles to Q87 and demands two distinct neighboring H there. Uniting supports from different Q choices allows extra possibilities. Reversal tests reset across each compressed gap. Singleton exclusion, forced owners of required sites and exhaustive smallest-domain branching preserve any valid assignment. I found no rejection based solely on artificial collisions in projected excursions.

## Reproduction

Run the following from this directory with the path to the directory containing labels.hpp, grow.hpp, box8.hpp and word.txt. The test needs C++20 and enabled assertions.

```bash
bash replay.sh /path/to/sources
```

The prefix count and timing printed to standard error pertain to the small synthetic sample.

The original run also passed after replacing the optimization flag with `-O1 -fsanitize=undefined -fno-sanitize-recover=undefined`. Both runs recorded the same four output lines. The 2,690 side tests cover all four omission categories and examine 220,346 candidate subsets.
