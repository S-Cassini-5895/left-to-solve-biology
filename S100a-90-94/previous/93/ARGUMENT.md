# S100a · Excluding the 6 × 12 and 7 × 11 rectangles

## Claim and conventions

Take an injective walk on the square lattice with successive labels one grid edge apart, spelled by the following word in order.

```
PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH
```

A contact is a neighboring pair of H labels that are nonconsecutive in the word. **If the smallest axis-aligned box containing the H sites has dimensions 6 × 12 or 7 × 11, in either orientation, then there are at most 48 contacts.** Dimensions count lattice sites. The ordinary P sites can lie anywhere on the infinite lattice. This is a computer-assisted upper bound. Attainability in these boxes is a separate question.

The proof uses six.cpp and verify7.cpp. Each source contains its inputs. Compile the latter in each of the two phases. Require normal termination and the final exclusion message in all three runs. The proof does not use an assumption of connectedness, the optional cut arguments, the historic strip generator or a precomputed list of H arrangements.

## Why the census is sufficient

For a set S of sites write e(S) for its induced grid edges and p(S) = 2|S| − e(S). This equals the sum of the numbers of runs over all rows and columns. There are 55 H labels and 39 consecutive HH pairs. Thus the score is e(H) − 39 = 71 − p(H). A counterexample needs e(H) ≥ 88.

Use Q to denote the nine P labels that lie between two H in the word. Their indices are 8, 19, 25, 38, 44, 55, 58, 87 and 98. Each touches two distinct H sites. A point outside the H box touches at most one H, so Q lies inside. The 64 marked sites K = H ∪ Q use 32 sites of each checkerboard color. Number the labels from one. Color 0 means odd-indexed labels and color 1 means even-indexed labels. In phase f the site (x,y) has color (x+y+f) mod 2.

| Required count | Color 0 | Color 1 |
|---|---:|---:|
| H | 28 | 27 |
| Q | 4 | 5 |
| H with no P next to it in the word | 13 | 14 |

A four-neighbor interior H surrounded by H must carry a label of the last type. Call the vacancies with at least two neighboring H sites X, and write X₀ and X₁ for the numbers of such sites. Necessarily X₀ ≥ 4 and X₁ ≥ 5. If the two total vacancy counts are V₀ and V₁, the numbers of vacancies with fewer than two H neighbors are therefore capped by V₀−4 and V₁−5. We require H on all four boundaries of its box.

Every H set passing these tests is counted. The corresponding formal placement count is weighted by binomial(X₀,4) × binomial(X₁,5). This weight precedes choice of chain labels and compatibility of the flanks. Reflection counts on H refer to H only. A symmetric H can support asymmetric choices of Q.

## Common row bound

Bit x of byte y marks site (x,y). When row b follows row a, the edge gain is popcount(a AND b) plus popcount(b AND (b shifted right one)). For each row index, preceding mask and pair of remaining vacancy counts, a suffix table maximizes that gain plus the best completion of the next state. Only outermost rows must be nonempty. At the end of the box the additional gain is zero for zero remaining vacancies and infeasible otherwise. Backward induction proves that this bound includes every continuation attaining 88 edges.

Each row's low-degree vacancies and interior H are determined by that mask and the masks immediately before and after it. At the exterior use a zero row. The four nondecreasing counters can be bounded as soon as a row is complete. They occupy fields of widths 4, 4, 5 and 5 bits. A pair of bounded prefix counters fits without a carry. The 6 × 12 join adds at most six sites per color when finalizing both incident rows. The 7 × 11 join adds at most four per color for the shared middle row. The combined counters are checked before either addition. Empty interior rows, empty columns and symmetry ties are retained by the row bound.

## 6 × 12 via two halves

Reflecting either axis exchanges phases, so it suffices to use phase zero. The half turn preserves color. It has no fixed site, so 55 H cannot form a fixed set. Each H orbit within this phase has size two.

The program generates six rows from the top. A lower half rotated by 180 degrees is another prefix in this same store. Both must pass the common bound, since the partner of a true prefix completes it to a qualifying board. Each stored entry includes all internal edges, both lateral boundary hits, the last two masks, the counters finalized for its first five rows and the full physical row vector. The two rows at the join remain pending.

There are 8 and 9 vacancies of the two colors. If the upper prefix leaves i and j, the other prefix leaves 8−i and 9−j. These two buckets cannot coincide since 9 is odd. Choose the lexicographically smaller bucket first. Pair every compatible entry of the two buckets. Add the intersection of one last row with the bit reversal of the other last row for the vertical join. Complete each pending row with the reflected opposite mask and swap the second prefix's lateral boundary hits. Sorting by decreasing internal edge count permits stopping when even six joining edges could not suffice.

Two payloads determine exactly one physical H configuration up to half turn. Put the smaller packed prefix first for the assignment solver and weight the oriented count by two. This produced 5,107,875 prefixes, 425,886 groups and 111,697,172 representatives. A direct row enumeration and a historical strip reconstruction supplied two separate exact sorted-list comparisons.

## 7 × 11 via a common middle row

Both reflections preserve parity. Run both phases. Their vacancy counts are (11,11) and (10,12). The odd height lets the same five rows plus shared row m be used at either end. In both orientations the middle row has index 5. Store vertical edges into m but omit its horizontal edges until the join. If the first prefix leaves i and j vacancies and m has u and v vacancies, the other prefix must leave V₀+u−i and V₁+v−j. This corrects for the duplicate m. The join adds its horizontal edges once, checks the lateral hits and finalizes m using the two incident rows.

Row reversal is handled by ordering buckets, then groups, then physical entries. Each order includes equality. For a nonpalindromic m generate the smaller of the two horizontal images and restore its partner in the oriented tally. For a palindromic m compare the row-reversal-normalized layout to the row-reversal-normalized horizontal image, retaining the lesser or the tie. Thus every orbit has one representative, including the fixed cases. Canonicalization acts on H before assignments. The solver receives all label possibilities on that H. Full details of the phase counts and independent fixed-layout checks appear in the audit package under seven.

| Phase | Oriented H | Fixed by reversing rows | Fixed by reversing columns | Fixed by half turn | Representatives |
|---|---:|---:|---:|---:|---:|
| 0 | 2,540,020,886 | 920 | 622 | 0 | 635,005,607 |
| 1 | 2,523,109,368 | 978 | 532 | 738 | 630,777,904 |

For each phase, summing the first four counts and dividing by four gives the last count. The independent historical reconstruction agreed on all 39 occupied bins indexed by phase, p(H), X₀ and X₁. The 7 × 11 comparison uses exact aggregate counts. Full list equality was checked for the symmetry ties, and the blank-line representatives were separately expanded and checked in coordinates.

## Preserving the sequence

Retain 77 labels, comprising all H, all Q, and the 13 ordinary P adjacent along the chain to an H. Call these last labels exits. The retained sites lie in the H box padded by one cell in every direction. For color p choose each possible Q subset of size 4+p among the available X sites of that color.

No H in this word flanks two Q. Every Q of H-degree two forces both flanks. Reject forced overlaps. The union of possible flanks must have at least 2(4+p) sites. Equality makes all those flanks compulsory. An exit candidate must be outside H and the chosen Q subset. Check the following necessary supports for H of the opposite color.

| Chain role | Count | Necessary support |
|---|---:|---|
| Plain | 14−p | No compulsory flank and at least two H neighbors, or one for H100 |
| Next to H and Q | 7+p | Possible flank and an H neighbor |
| Next to H and an exit | 5 | No compulsory flank, an H neighbor and a possible exit |
| Next to Q and an exit | 1+p | Possible flank and a possible exit |

A role short of sites cannot be filled. If its available sites equal its quota those sites can be reserved. Interior H consume plain capacity. Union the supports over successful choices, separately by color. The Q sites common to every choice of a color are mandatory and cannot host exits. An actual walk's choices witness its supports. Combining choices can admit extra assignments and cannot delete a genuine one.

The 7 × 11 solver additionally specializes small Q omission counts. Each omitted two-neighbor Q candidate can relieve at most two forced-flank conflicts. For zero or one omission, check every allowable omission directly. There are also support tests for labels 16–19 and 90–87, which have identical roles in those traversal orders. In each, the middle plain H needs distinct neighboring H sites for the exit and Q flank roles. The two copies require distinct sites for each role, including the two Q. The extra test for 82–90 follows the necessary adjacent roles from H82 to H86 and checks that Q87 can have distinct neighbors H86 and H88 with support toward H90. The supplementary plain run omits these specializations.

Each retained label has a shrinking domain of possible sites. Direction-aware sweeps exclude an immediate reversal of a unit step between successive retained labels. Across gaps the search resets the direction and propagates exactly the required number of steps with H forbidden in the interior. Restricting this relaxed propagation to the padded rectangle is safe. Clamp a true exterior excursion coordinate by coordinate. Exterior points project onto an H-free boundary. Remove stationary steps, an even number by parity. The retained exits are distinct, so the remaining path contains an edge. Retracing it in pairs restores the length. These retracings are permitted in the compressed gaps. The missing initial tail is unrestricted in the relaxation.

The sweeps remove sites taken by other singletons and require all H and mandatory Q sites to be covered. When the union of a color's Q domains has exactly the required size, every site in that union is mandatory. A required site belonging to only one domain forces that owner. Two such distinct sites forced on the same label are impossible. At stability branch on all sites in a smallest nonsingleton domain. Supports never grow. A real walk witnesses every necessary test and survives in some child. The 6 × 12 implementation starts with a backward sweep. The 7 × 11 version incorporates its first forward sweep into initial domain construction.

## Closing the remaining assignments

The 6 × 12 search reached no complete assignments of the 77 retained labels. Phase zero of 7 × 11 also reached none. In phase one exactly two H representatives had assignments. Each had eight, for a total of 16. The induced H sets would score 49. These assignments must still place the omitted P labels at distinct sites.

| Layout | Label 66 | Label 76 | Only possible positions for 75 | Already occupied by |
|---|---|---|---|---|
| A | (4,10) | (−1,5) | (0,5) and (−1,6) | 77 and 91 |
| B | (2,0) | (7,5) | (6,5) and (7,4) | 77 and 91 |

In both cases the ten steps from 66 to 76 span Manhattan distance ten. The last step must reduce one coordinate difference. Equivalently, 75 must be a neighbor of 76 at distance at most nine from 66. The other two neighbors are eleven steps away, including the outward alternative. The table shows why neither admissible site is available. The checker tests this necessary condition at each leaf and continues after a rejection. It uses the actual retained coordinates and considers all four neighbors, even those outside the padded box.

![The alternatives for P75 on both layouts](trapped.svg)

A separate check finds two more contradictions on every one of the 16 assignments. The two possible sites of label 14 already carry 16 and 96. The three possible sites of label 68 already carry 62, 64 and 84. Any one of the three contradictions suffices. See records/round93.log in the replay directory for the 16 assignments.

Since an actual counterexample would survive every reduction, the three exhausted searches prove the stated exclusions.
