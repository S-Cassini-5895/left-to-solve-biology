# S100a · Excluding the 8 × 10 and 9 × 9 rectangles

## Claim and conventions

Take an injective walk on the square lattice with successive labels one grid edge apart, spelled by the following word in order.

```
PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH
```

A contact is a neighboring pair of H labels that are nonconsecutive in the word. **If the smallest axis-aligned box containing the H sites has dimensions 8 × 10 or 9 × 9, in either orientation, then there are at most 48 contacts.** Dimensions count lattice sites. The ordinary P sites can lie anywhere on the infinite lattice. This is a computer-assisted upper bound. Attainability in these boxes is a separate question.

The three primary runs enumerate H sets and apply a necessary sequence test. The final coordinate check is separate. The input word is also checked in the compiled label code. These rectangle searches assume neither connectivity of any subset nor an absence of blank lines. Their proof does not require the component theorem or any earlier computation.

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

## Row bound and local counts

Let a be the mask above row b. The new edges from b are the population of a AND b plus that of b AND (b shifted right by one). A backward table at each row, preceding mask and remaining pair of vacancy counts gives the maximum future edge gain. Try all b that fit the vacancy counts, requiring nonempty outermost rows. End with zero for zero vacancies and a sentinel below −900 for an impossible count. No feasible total can ever overcome this penalty. For width nine the maximum over b separates over bits. Given competing values L and R for a bit of b off and on, replace them by max(L,R) and max(L,R+1) for the corresponding bit of a off and on. Applying this for every bit computes the same maximum. Retain only prefixes still able to reach 88 edges.

At a completed row, using the actual masks above and below it, accumulate the vacancies of H-degree below two and H of degree four, separately by color. Each of these four counters uses five bits. Before joining two groups, each field is at most 14, so two fields sum to at most 28. Test these sums before finishing the middle. That step adds at most eight to any field, again safely below 32 after the first test. Empty rows are masks of zero. They are eligible at all internal indices, as are empty internal columns.

## The even rectangle

In 8 × 10 either axial reflection exchanges checkerboard phases. Use phase zero. The half turn preserves phase and has no fixed site. Because 55 is odd, every H orbit in this phase has size two. There are 12 and 13 vacancies, of which at most eight of each color may have H-degree below two.

Generate five rows from the top. The other half after a half turn fits exactly the same table. Each legal board supplies two viable prefixes. Bucket by the remaining vacancy counts i and j and group by internal edge total, last two masks, boundary hits and the four completed-row counters. The full packed rows of every prefix remain available. There are 79,170,476 prefixes in 8,355,760 groups.

A partner must leave 12−i and 13−j. The two buckets are distinct since 13 is odd. Take the lexicographically smaller bucket first. The partners are sorted by decreasing edges, so stop only if even eight new edges could not reach 88. Add the intersection of the top half's last mask with the bit reversal of the other last mask. Swap the second half's two side flags, check both sides, and finalize the two pending rows using the opposite reversed mask. All pairs inside a passing group pair have the same aggregate data. Visit their entire Cartesian product. Ordering the two physical prefixes chooses one of the two orientations for labeling. Weight its geometric count by two.

## The square

For 9 × 9 the two phases stay separate under all eight symmetries. Phase zero has vacancy counts (13,13), phase one (12,14). Generate four rows from each end with a shared middle mask m. Charge the vertical edges into m on both sides and its horizontal edges only once at the join. In a bucket let i,j count vacancies still available after the four outer rows, before m. If m uses u,v vacancies, the other bucket is (V₀+u−i, V₁+v−j). The middle row itself is finalized using both incident masks. Grouping and threshold tests use exact row data as on the even rectangle.

Use the smallest of the four directed center-line masks as m. These are the central row and column, each in both directions. In a partial central column it is safe to fill the unknown bits with ones to test whether m could still be minimal. Skip only strict failures of this bound. For each full pair test both directions of the completed center column. Order buckets, groups and physical rows within a group, keeping equality for reflection ties. Reversing the row order exchanges the two packed outer halves. Sort these two numbers to give a normalized pair. Compare the pair to the normalized pair of every remaining transformation that ties on m. This is exactly minimization of the tuple consisting of the middle mask and the two ordered halves. Equal transformed tuples mean the same board. The flags record which of the eight transformations fix that board.

| Phase | H fixed by each axis reflection | Half turn | Each diagonal | Each quarter turn | H orbits |
|---|---:|---:|---:|---:|---:|
| 0 | 2,258 | 0 | 0 | 0 | 1,413,360,614 |
| 1 | 1,290 | 904 | 24,082 | 0 | 1,402,703,566 |

Summing the eight fixed counts, including the identity, gives eight times the number of orbits. An independent enumeration using triangular and folded boards compared every nontrivially symmetric orbit. It found 1,129 in phase zero and 12,911 in phase one. Two phase-one orbits have size two. Canonicalization only acts on H. Each selected board retains all possible orientations of the labels relative to it.

## Preserving the sequence

Retain 77 labels, comprising all H, all Q, and the 13 ordinary P adjacent along the chain to an H. Call these last labels exits. The retained sites lie in the H box padded by one cell in every direction. For color p choose each possible Q subset of size 4+p among the available X sites of that color.

No H in this word flanks two Q. Every Q of H-degree two forces both flanks. Reject forced overlaps. The union of possible flanks must have at least 2(4+p) sites. Equality makes all those flanks compulsory. An exit candidate must be outside H and the chosen Q subset. Check the following necessary supports for H of the opposite color.

| Chain role | Count | Necessary support |
|---|---:|---|
| Plain | 14−p | No compulsory flank and at least two H neighbors, or one for H100 |
| Next to H and Q | 7+p | Possible flank and an H neighbor |
| Next to H and an exit | 5 | No compulsory flank, an H neighbor and a possible exit |
| Next to Q and an exit | 1+p | Possible flank and a possible exit |

The implementation checks the two exit-bearing role quotas. Equality reserves all their sites. If the interior count fills the plain quota, plain H must lie on those interiors. Interior H consume plain capacity. Union the supports over successful choices, separately by color. The Q sites common to every choice of a color are mandatory and cannot host exits. An actual walk's choices witness its supports. Combining choices can admit extra assignments and cannot delete a genuine one.

The solver additionally specializes small Q omission counts. Each omitted two-neighbor Q candidate can relieve at most two forced-flank conflicts. For zero or one omission, check every allowable omission directly. There are also support tests for labels 16–19 and 90–87, which have identical roles in those traversal orders. In each, the middle plain H needs distinct neighboring H sites for the exit and Q flank roles. The two copies require distinct sites for each role, including the two Q. The extra test for 82–90 follows the necessary adjacent roles from H82 to H86 and checks that Q87 can have distinct neighbors H86 and H88 with support toward H90. The direct exceptional-board replay omits these specializations as well as the role and Q-set filters.

Each retained label has a shrinking domain of possible sites. Direction-aware sweeps exclude an immediate reversal of a unit step between successive retained labels. Across gaps the search resets the direction and propagates exactly the required number of steps with H forbidden in the interior. Restricting this relaxed propagation to the padded rectangle is safe. Clamp a true exterior excursion coordinate by coordinate. Exterior points project onto an H-free boundary. Remove stationary steps, an even number by parity. The retained exits are distinct, so the remaining path contains an edge. Retracing it in pairs restores the length. These retracings are permitted in the compressed gaps. The missing initial tail is unrestricted in the relaxation.

The sweeps remove sites taken by other singletons and require all H and mandatory Q sites to be covered. When the union of a color's Q domains has exactly the required size, every site in that union is mandatory. A required site belonging to only one domain forces that owner. Two such distinct sites forced on the same label are impossible. At stability branch on all sites in a smallest nonsingleton domain. Supports never grow. A real walk witnesses every necessary test and survives in some child. The first forward sweep is incorporated in the initial domains. All subsequent sweeps and branching only remove sites.

## One detour around H97

Every complete retained assignment found by the main searches has the following five H sites, up to translation and square symmetry. Either direction of traversal from one end of the six-step gap to the other is allowed. We normalize its starting end to (1,0).

| Coordinates | Pattern A | Pattern B |
|---|---|---|
| (0,0) | H97 | H97 |
| (0,1) | H100 | H100 |
| (1,0) | H16 | H10 |
| (−2,1) | H10 | H16 |
| (1,1) | H17 | H21 |

The two remaining neighbors of H97, (−1,0) and (0,−1), have to carry P96 and P98 in some order. So the run between H10 and H16 cannot cross x = 0 at any height from −1 through 1. It needs at least three horizontal steps. Crossing below would also take at least five vertical steps. Crossing above takes at least three vertical steps and costs the entire six-step budget. Every horizontal step must go left. The first such step cannot cross the axis until the walk reaches height two. Hence **the very first step must land on (1,1)**. That site already carries another H. No choice of unretained positions or change to the P assignments can fix this.

![The two orientations of the H97 obstruction](detour.svg)

This is the first local obstruction of Round 89, verified here directly from H coordinates, including on lower-X boards outside that round's X ≥ 11 list. The identical test also detects all 16 exceptional assignments of Round 93. The script pattern.py reads each assignment and checks the normalized coordinates individually. A separate full-lattice check in close.py examines every omitted label between retained positions. Its distance from each endpoint is at most the available steps to that endpoint. When the intersection of the two resulting Manhattan balls is already occupied, the label has nowhere to go. In pattern A this happens to 14, blocked by 16 and 96. In B it happens to 12, blocked by 10 and 96. This check uses unprojected coordinates, including possible sites outside the padded rectangle.

Every true counterexample would have been represented at every step. The complete searches followed by the local contradiction prove the claimed exclusions.
