# S100a · Why no 49-contact fold fits either rectangle

A fold places the following 100 labels, in order, at distinct sites of the square lattice. Each step has length one along a coordinate axis. The dimensions below count sites including both ends. The rectangle is the tight axis-aligned bounding box of the H sites alone. Other sites can lie outside it.

```
PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH
```

**Claim.** Any such fold with H dimensions 8 × 9, 5 × 13 or 8 × 8, up to transposition, has at most 48 nonconsecutive H contacts. This is a computer-assisted upper bound. It makes no assertion about attainability in these rectangles.

## 1. Common necessary conditions

Let e(S) count the grid edges with both endpoints in S. Put p(S) = 2|S| − e(S). There are 55 H and 39 consecutive HH pairs. The score is e(H) − 39 = 71 − p(H), so a counterexample requires e(H) ≥ 88, equivalently p(H) ≤ 22.

Call the isolated P labels 8, 19, 25, 38, 44, 55, 58, 87 and 98 the Q labels. Each has two distinct H neighbors. An exterior site has at most one neighbor in the H rectangle, so all Q lie inside it. Write K = H ∪ Q. The remaining 36 P are ordinary. The checkerboard colors alternate down the chain. Color 0 means odd one-based label and color 1 means even one-based label.

| Quantity | Color 0 | Color 1 |
|---|---:|---:|
| H | 28 | 27 |
| Q | 4 | 5 |
| K | 32 | 32 |
| H labels without any P neighbor along the chain | 13 | 14 |

A site with four H neighbors must carry an H of the last type if it carries H at all. Write X for vacancies with at least two H neighbors. Its color counts must be at least 4 and 5. Every H shape is counted before testing labels. Its formal choice count is binomial(X₀,4) × binomial(X₁,5). Some choices need the same flank twice or fail in other ways.

The phase is the color of (0,0). On 8 × 9, reflecting x ↦ 7−x exchanges phases, so phase zero suffices. Reversing the nine rows preserves that phase. Retain one H from each such pair, including every fixed H. Check all possible labelings on that H. No symmetry assumption is imposed on Q. On 5 × 13 both phases are necessary. On 8 × 8 reflection exchanges phases.

## 2. A middle-row join for 8 × 9

The self-contained eight.cpp checker builds one store of five-row prefixes. Each prefix runs from an outer row toward the middle. It includes the shared middle row m. A reversed lower prefix has the same checkerboard conventions because the last row index is 8.

**Safe prefix bound.** If the previous row is a, adding row b creates popcount(a AND b) vertical edges and popcount(b AND (b shifted right one)) horizontal edges. The suffix table maximizes this contribution plus the next table value, over all b fitting the remaining vacancies of both colors. Only the two outermost rows must be nonempty. At the end, zero remaining vacancies give value zero and all other states are infeasible. Backward induction shows this is an upper bound for every continuation. Every prefix of a possible fold, in either direction, attains a bound of at least 88. The vacancy budgets start at 8 and 9. Whenever three successive rows are known, the middle of the three is final. Count its vacancies with fewer than two H neighbors and its H sites with four H neighbors. The exterior row is zero. These four nondecreasing counts may never exceed 4, 4, 13 and 14. Thus the first four rows are fully scored in each prefix. The shared row is still pending.

**Exact join.** Suppose the upper prefix has i and j vacancies still to spend, after reading m. If m itself has vacancies u and v, the opposite prefix must have 8+u−i and 9+v−j remaining. The correction accounts for counting m twice. Add the two edge counts, which each omit the horizontal edges of m, and insert those edges once. Test the left and right boundary hits over the union. Add the two finalized sets of counters. Complete m using its two incident inner rows. The packed fields have widths 4, 4, 5 and 5. The sum of two admissible counters fits those widths. After checking the caps again, the single middle row also fits without a carry.

**Multiplicity.** Prefixes sharing the same summary keep every distinct four-row payload. The join orders complementary buckets, then groups inside one bucket, then physical entries inside a single group. It includes diagonals at every level. This visits every unordered pair exactly once. The common row and the two payloads uniquely reconstruct the H layout up to row reversal. Equal payloads give weight one and distinct payloads weight two in the oriented census. The sequence solver always receives the lexicographically lesser row vector or the tied vector itself.

## 3. Testing the 8 × 9 label sequence

Keep 77 labels, namely all H, all Q, and the 13 ordinary P adjacent to H in the word. The latter are called exits. Each retained site lies inside the box enlarged by one grid step on all four sides.

For each color p, choose 4+p Q from X of that color. An H cannot flank two Q in this word. A Q with just two H neighbors forces both as flanks. Reject overlaps of forced flanks. The union of possible flanks must have at least 2(4+p) sites. At equality all are compulsory. Test roles on H of the opposite color.

| Role | Required count | Necessary support |
|---|---:|---|
| Plain H | 14−p | No compulsory flank. Two H neighbors, or one for terminal H100 |
| H next to H and Q | 7+p | Possible flank with an H neighbor |
| H next to H and an exit | 5 | No compulsory flank. An H neighbor and a free neighbor outside H and this Q choice |
| H next to Q and an exit | 1+p | Possible flank with a free neighbor outside H and this Q choice |

Whenever the available sites for one role equal its quota they can be reserved. In particular four-neighbor H consume plain capacity. Shortages are impossible. Union the resulting supports across choices, separately by color. Reserve Q sites present in every choice. A real walk witnesses one surviving choice of each color, so these unions contain its true assignment even though they may also allow incompatible choices.

Forward and backward sweeps retain the possible directions of the last unit step. Excluding the immediate reverse is sound for a self-avoiding walk. Across a compressed gap between two exits allow the correct number of grid steps with no H at intermediate sites. Forget directions at the gap. An actual excursion outside the padded rectangle can be clamped coordinate by coordinate. Clamped exterior points lie on the H-free border. Delete stationary steps. The number deleted is even by parity. The two exits are distinct, so an edge remains and can be retraced in pairs to restore the length. The relaxed gap permits such reversals. This justifies the finite domain despite unrestricted ordinary P.

Propagate singleton exclusions and site coverage. Every H and compulsory Q must have an owner. When the union of Q domains has exactly the required cardinality, every site in it is compulsory. A required site in one domain forces its owner. Two distinct sites forced on one label are impossible. Repeat until stable. Branch on every member of a smallest nonsingleton domain. Each change or branch strictly reduces the finite domain space. Every real placement survives in some child.

## 4. The six remaining assignments

An independent pass stopped at the first complete retained assignment on each H. It found four H layouts. Exhausting those four gave six assignments. The integrated checker instead continues after each rejected assignment throughout its single run.

| H rows in hexadecimal, bit x at column x | Assignments | Necessary collision |
|---|---:|---|
| 067ffffffffe06fefc | 2 | 14 with 6 |
| 1e3f7ffbfbfb7b7f1e | 2 | 29 with 35 and 30 with 34 |
| 1e3f7ffbfbfb7b7f3c | 1 | 29 with 35 and 30 with 34 |
| 1f7ffefefefe06fefc | 1 | 14 with 6 |

In the first and fourth rows, label 11 at (8,8) must reach 15 at (8,4) in four steps. Label 14 must be at (8,5), already occupied by 6. In the middle rows, 28 at (−1,6) must reach 31 at (−1,3) in three steps. Labels 29 and 30 must pass through 35 and 34. Both arguments apply on the infinite lattice. The supplementary extension search also tried the actual missing steps.

![The two types of forced collision](collisions.svg)

## 5. The small-rectangle proofs

The 64 sites of K fill the entire 8 × 8 square. On 5 × 13 the single omission must be one of the 33 geometrically even cells, because K uses 32 per color. Test both label phases at every omission. All boundary lines meet K. If a boundary line had no H, a Q there could not have two H neighbors. Thus the H dimensions are automatically tight.

Starting from K, select four Q of color zero and five of color one in increasing order within each color. Removing a site of current degree d changes p by d−2. Every real Q retains two H neighbors throughout, so these changes must be nonnegative. Reject a negative change or a prefix exceeding 22. Check the final degrees of all Q and the H interior caps.

The small checkers retain H and Q, assigning all 64 distinct sites of K. The roles require the appropriate numbers of neighboring H, Q and outside-K sites. A degree-two Q forces its two flanks. Consecutive retained chain neighbors require adjacency. Across a gap of g ordinary P labels the two H endpoints must have distinct outside-K neighbors at Manhattan distance at most g−1 from one another. Allow every such pair. Propagate path supports and mandatory site coverage, then branch exhaustively. A genuine walk always supplies these witnesses. No complete assignment survives.

## 6. Consequence across three rounds

Every tight H rectangle satisfies wh ≥ 64. With w ≤ h and w+h ≤ 17, only 8 × 8, 6 × 11, 7 × 10 and 8 × 9 can satisfy that inequality. Rounds 90 and 91 excluded 6 × 11 and 7 × 10 respectively. This round covers the other two. Therefore a walk reaching at least 49 contacts would have **w+h ≥ 18**. Of the five possible dimension pairs at equality, 5 × 13 is also excluded here. No connectivity condition on H or K was needed.
