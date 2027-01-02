# Two-phase 9 × 9 census

Run `sh replay.sh` with Python 3, GNU C++20 and OpenMP. The script writes its working files in a temporary directory. The two phases run serially. The original geometry runs used about 1.4 GiB of peak resident memory. Keep assertions enabled. The expected logs are in this directory.

For the uninstrumented census alone run these commands.

```sh
g++ -std=c++20 -march=native -O3 -fopenmp nine.cpp -o nine
OMP_NUM_THREADS=3 ./nine 0 >out0 2>progress0
OMP_NUM_THREADS=3 ./nine 1 >out1 2>progress1
cmp out0 phase0.log
cmp out1 phase1.log
```

## Scope

These are exact counts of H layouts passing geometric conditions for at least 49 contacts. A formal H,Q placement adds a choice of sites for nine isolated P labels without assigning the individual labels or testing compatibility. The sequence search must still be applied. Neither count is a count of walks.

| Phase | Oriented H | Formal oriented H,Q | H orbits | H with an empty row |
|---|---:|---:|---:|---:|
| 0 | 11,306,880,396 | 84,111,885,960 | 1,413,360,614 | 2,847,060 |
| 1 | 11,221,576,880 | 84,404,691,280 | 1,402,703,566 | 2,844,048 |

Bit x in row y marks an H. Coordinates run from 0 to 8. In phase f the color of a site is (x+y+f) mod 2. Odd one-based labels have color 0. The word has 28 and 27 H by color and 39 consecutive HH pairs. At least 49 contacts therefore require at least 88 induced H edges e, or equivalently p = 110−e ≤ 22. Both end rows and both end columns must contain H. Empty interior rows and columns are allowed.

The nine P labels Q flanked by H have color counts 4 and 5. Each needs two distinct neighboring H, placing it inside the tight H box. Let X₀ and X₁ count vacancies of H-degree at least two. The weight of each H is binomial(X₀,4) × binomial(X₁,5). Total vacancies by color are V₀ = 13−f and V₁ = 13+f. Four counters track the two numbers of vacancies of H-degree below two and the two numbers of H of H-degree four. Their respective caps are V₀−4, V₁−5, 13 and 14. The latter two limits count the H labels with no incident P along the chain.

## Prefixes and join

The suffix table maximizes remaining edges subject to exact vacancy totals, the preceding row a and the nonempty outer rows. At a transition to b, add popcount(a AND b) plus the number of adjacent pairs in b. A terminal suffix has zero gain if both quotas are met, and is impossible otherwise. The implementation uses a large negative sentinel for impossible terms. No nine-row continuation can offset that penalty. For a given row and pair of quotas, start a 512-entry array with the best next suffix plus horizontal pairs for each b. Applying the pair transformation

```text
(l,r) → (max(l,r), max(l,r+1))
```

in each of nine bit directions maximizes over that bit of b for the two possible bits of a, adding one only for two occupied bits. Once all nine are done the entries give the desired maxima for each a. By induction no prefix reaching 88 can fail the bound.

Generate four rows inward from the top and one shared middle row m. Finalize the features of each of the four outer rows as soon as its neighboring rows are known, taking exterior masks to be zero. Stored edges include the vertical edges into m and omit its horizontal pairs. Four horizontal rows and four vertical joins give an upper bound of 68. The 36-bit physical prefix stores the outermost row in the low nine bits. Another 20 bits hold the four counters in fields of five bits and the high byte stores 68 minus the edge count.

Both ends use the same store because reversing y preserves color. If the upper prefix leaves i,j vacancies **before** m and m contains u,v vacancies, the other prefix leaves V₀+u−i,V₁+v−j. Pair those buckets, requiring the two exterior columns to be hit somewhere. Add both edge counts and the horizontal pairs of m. Add the four counters for each prefix, check the caps, then finalize m using both adjacent rows. The sums before this check fit five bits since the doubled caps are at most 18,18,26,28. The middle row can then add at most five of each color without carrying.

Within a bucket the group key contains the edge deficit, blank-row count, union of occupied columns, four counters and innermost row. Grouping preserves every physical prefix. Increasing key order makes an early stop at fewer than 88 edges safe. Bucket order, group order for equal buckets, then payload order for equal groups visit all unordered pairs including equal prefixes.

## Square symmetries

All eight actions preserve phase. Minimize the triple consisting of m followed by the smaller and larger packed prefixes. Sorting those prefixes handles reflection in y. Other possible center rows are the reversal of m, the central column c and its reversal. Before a partner is known, filling its unknown bits of c with ones bounds both c and its reversal from above. A prefix whose m exceeds either upper bound cannot occur in the minimizing orientation. This holds for either end, since reversing y exchanges the two bounds. The join uses the exact c and its reversal. For equal center rows, compare the full pair of packed prefixes, transposing via the individual columns where necessary.

Each minimizing triple reconstructs one board. The tests for equality with ordered images give its stabilizer size s, hence its weight 8/s in oriented counts. Reflection pairs in x and y are conjugate, as are the two diagonal reflections. Each member of a pair fixes half the sum of the two indicators on the representative times the orbit weight. The opposite quarter-turns have the same fixed boards. Empty-row and empty-column counts likewise average across axis exchange. The program verifies the sum of fixed counts divided by eight against the representative count. Entries in the HQ column of a fixed-layout row weight all formal Q choices on the fixed H, including asymmetric choices.

In the sequence search define `HOOK`, declare `visit(const Board&, FILE*)` with the matching type `std::array<uint16_t,9>` and include the geometry source. Calling `init(f)` then `run(m)` once per mask in a fresh process visits every representative exactly once. A callback must copy any board it retains.

## Independent checks

`subset.py` instruments the callback to write only symmetric or empty-line boards, using temporary binary files on the same machine. The instrumented run reproduces both full census logs byte for byte. `ties.cpp` uses coordinate transformations and an independent ordering for comparison.

For a y-reflection or half-turn, enumerate four rows plus the center and reconstruct the other four. A half-turn also requires a palindromic center. Use the identity

```text
p = sum of row runs + half the total Hamming variation of rows
```

where the variation includes the outside zero rows. Each column run contributes two changes. Folding the two halves gives cost twice the row runs plus the variation from the preceding row for each outer row, and once the runs plus that variation at the center. A separate suffix minimum indexed by row, previous mask and remaining H count prunes above 22.

For a diagonal reflection, enumerate the triangle x ≥ y. Off-diagonal vertices contribute two sites and diagonal vertices one. Each edge has a unique reflected partner and exactly one member lies in the triangle. Thus p/2 is 55 minus the number of triangle edges. A row contributes its reflected site count less its horizontal and preceding-row edges in the triangle. This cost is at least the number of runs minus the diagonal occupancy and hence nonnegative. The independent suffix bound now uses budget 11. Quarter-turn fixed sets are tested among the half-turn fixed sets. Conjugation covers the remaining axes.

After expansion the checker retests tightness, counts, degrees and edge totals site by site. It compares all seven nonidentity fixed counts, both unweighted and weighted, and the **exact set** of symmetric H orbits to the extracted stream. It also checks every extracted blank-line board, tests uniqueness up to all eight images, and expands each orbit to tally the position of its empty line. The observed blank layouts all have exactly one such line, away from the center. These facts are checked after enumeration and play no role in pruning. Full nonsymmetric lists are never written to disk.

Phase 0 has 1,129 tied orbits and 711,765 empty-line orbits with no overlap. Phase 1 has 12,911 tied orbits and 711,014 empty-line orbits. Four phase 1 orbits appear in both subsets. The only size-two H orbits occur in phase 1. Their representatives below are fixed by both diagonals and the half-turn.

```text
456 504 504 255 254 510 63 63 39
408 504 248 255 511 510 62 63 51
```

### Direct check on the center line

One can also rule out an H-empty center row without the census. A second empty row adjacent to it would leave only eight vacancies off the two rows. Sites on them cannot touch two H. A second empty row farther away gives three nonempty slabs with seven rows in total, taking the closest such gap on that side. If there is a third empty row then at most 54 H fit. With just two empty rows, the eight other vacancies can remove at most eight of the 27 slab columns. Counting runs gives p ≥ 7+27−8 = 26.

The lone empty center row therefore separates two slabs each of height four. Let D count missing columns summed over the slabs. The 17 off-gap vacancies give D ≤ 4. Counting runs yields p ≥ 8+18−D ≥ 22. Equality forces D = 4 and each occupied row to be an interval. No vacancy in a missing slab column touches two H, since it has no vertical H neighbor and at most one horizontal one. At most one other vacancy remains in the slabs. The gap itself has at most seven eligible sites, since a pair of facing H must use one of at most seven occupied columns of the narrower slab. This gives at most eight eligible sites, a contradiction. Transposition covers the center column.
