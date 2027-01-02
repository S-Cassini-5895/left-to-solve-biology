# S100a · An upper bound in the 7 × 10 rectangle

## Statement

Fix the following word. A fold is an injective walk of its 100 labels on the square grid, with successive labels one grid edge apart. A contact is a neighboring pair of H labels that are nonconsecutive in the word.

```
PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH
```

**If the smallest axis-aligned rectangle containing all H sites has dimensions 7 × 10 or 10 × 7, the fold has at most 48 contacts.** Only H must fit in the rectangle. Polar sites may lie anywhere. This is a computer-assisted upper bound for that shape. No matching lower bound in this shape is asserted.

The one-file computation in verify.cpp needs no prior census or earlier round. Its proof has two steps. First, row enumeration includes the H sites of every hypothetical counterexample. Second, every such counterexample would survive the retained-label search on its representative. That search produced no surviving board.

## 1. What the geometry must satisfy

Write H for the set of H sites. For a finite grid set S, let e(S) be its number of induced grid edges and p(S) = 2|S| − e(S) its semiperimeter. There are 55 H labels and 39 consecutive H–H edges. The score is e(H) − 39 = 71 − p(H). A score of at least 49 requires at least 88 H edges.

Use one-based label numbers in this note. Rotate and translate so that H spans x = 0 through 6 and y = 0 through 9. Vertical reversal y ↦ 9−y toggles the checkerboard parity. We can therefore arrange that odd labels have x+y even, called color zero. Horizontal reflection x ↦ 6−x preserves this phase. It preserves the score and all constraints. No reversal of the word is used.

The nine P labels between H labels, called Q, occur at positions 8, 19, 25, 38, 44, 55, 58, 87 and 98. Each needs two distinct neighboring H sites. A site outside the H box touches at most one site inside. Thus Q is confined to the box. Use X for the vacant sites with at least two H neighbors. The marked set K = H ∪ Q need not be connected.

| Word or grid count | Color zero | Color one |
|---|---:|---:|
| Grid sites | 35 | 35 |
| H labels | 28 | 27 |
| Vacancies in H | 7 | 8 |
| Required Q sites in X | 4 | 5 |
| Sites outside K | 3 | 3 |
| H labels without a P chain neighbor | 13 | 14 |

An H with four H neighbors cannot host a label with a P chain neighbor. This gives the last row as two interior caps. At most three vacancies of each color may have fewer than two H neighbors. These conditions leave a superset of the H sets of counterexamples.

## 2. Direct row enumeration

The recursion uses ten seven-bit masks. It permits every mask, including zero, on an interior row. Require the first and last rows to contain H. Touching both extreme columns is checked at completion. The transition from mask a to b adds the number of horizontally adjacent pairs within b plus the population of a AND b. This counts every H edge once.

For each number of rows already placed, previous mask and pair of remaining vacancy counts, a backward table gives the maximum additional H edges. Its terminal value is zero at zero demand and infeasible otherwise. Each transition consumes the current vacancies by color and adds the edge increment to the successor optimum. Induction on the remaining height gives the exact maximum for those conditions. The table ignores interior and Q requirements, so its upper bound is safe. Choices are sorted by that bound. A loop can stop when the best remaining choice would miss 88 edges.

The previous row's four-neighbor degrees are final once its successor is known. Outside rows are zero. The recursion discards a prefix only upon exceeding an interior cap, exceeding three deficient vacancies of either color, or failing the edge bound. Empty masks count as real rows. In particular all 7,134 qualifying H layouts with an empty row enter the census.

Each completed row sequence occurs once. Compare its masks with their seven-bit reflections in row order and keep the lexicographically lesser list, retaining equality. Of 256,368,175 layouts, 265 are fixed. The search covers (256,368,175 + 265)/2 = 128,184,220 representatives. The counts check coverage after enumeration. They never specify how many iterations to perform.

## 3. A relaxation on 77 labels

Retain all H and every P immediately next to an H along the chain. These are 55 H, nine Q and 13 other P called exits. Each lies within the rectangle extended by one site on every side. The five omitted labels before the first exit are unconstrained. The remaining omitted P may revisit each other or other P in the relaxation. Retained labels must occupy distinct positions. All genuine folds satisfy these conditions.

For each color select all Q subsets of the required size among X. Enumerate the two colors separately. Every selected Q with exactly two H neighbors forces both H neighbors to flank it. No H in this word flanks two Q labels. Reject overlaps among these forced pairs, and require the set of all available flanks to have size at least twice the number of selected Q of that color.

An H label has exactly one of five neighbor requirements. The table lists the necessary site conditions under a particular opposite-color Q choice. A possible exit is a neighboring vacant cell outside that choice. Only the opposite color affects these tests.

| Chain neighbors | Necessary site condition |
|---|---|
| H only, at the end | At least one H neighbor and no forced Q flank |
| Two H | At least two H neighbors and no forced Q flank |
| H and Q | At least one H neighbor and a possible Q flank |
| H and exit | At least one H neighbor, a possible exit and no forced Q flank |
| Q and exit | A possible Q flank and a possible exit |

Union the possible sites of each role across the surviving choices. Q labels use the union of selected Q sites of their color. Sites common to all choices are compulsory Q sites and cannot host exits. Mixing supports from different choices may admit extra assignments. It cannot exclude an actual choice, whose sites remain in the unions. See the package's chain/proof.md for the role counts and the 54-bit masks used per color.

## 4. Preserving every real path

Adjacent retained labels in the original word require a unit step. Across a gap, propagate for the exact number of steps, forbidding H at every intermediate point. Restricting this relaxed propagation to the padded rectangle is safe. Project a real P-to-P detour by clamping each coordinate to that rectangle. An exterior point projects onto its boundary, which contains no H. Remove stationary steps. The number removed is even by grid parity. The two exits are distinct, so the projected walk has an edge. Retracing an edge of this P-only walk as often as needed restores the original length. These retracings are allowed on the omitted part.

The standalone checker adds one local rule. Suppose three successive retained labels are joined by two unit steps in the original chain. Let S be the current possible starts and M the possible middle sites. A possible destination outside S needs no extra test. If a true destination also belongs to S, its true middle site has two distinct neighbors in S, the true start and the destination. Thus the destination must touch a member of M with at least two neighbors in S. This remains valid in either traversal direction. The rule is applied only across two original unit steps. It is never imposed on a compressed gap.

The solver alternates forward and backward support sweeps. A singleton position cannot belong to another label. All H and all compulsory Q sites must be covered. If the union for one color of Q has exactly the required size, every site in it is compulsory. A compulsory site occurring in just one domain forces that label. Two distinct sites demanding the same label are impossible. Each change shrinks a finite domain. At stability, branch on all sites in a smallest nonsingleton domain, using a separate copy for each child. There is no depth or time cutoff.

## 5. Closing the implication

The standalone program considered 128,184,220 representatives. Of them, 46,220,927 entered propagation and 3,223,738 required branching. The search made 68,994,883 recursive calls and reached zero completed assignments. Any open layout would print its ten masks to standard error and terminate with exit code 2. Check normal exit and the final PASS line. The printed open field is inherited from the baseline and would never be incremented on this early-exit path.

Every actual counterexample provides a normalized H layout and a compatible assignment. Its own positions witness each necessary condition and at least one child at each branch. Zero completed assignments therefore exclude all counterexamples in the stated rectangle.

## 6. Independent evidence

A separate reconstruction from historical half strips gave exactly the same 256,368,175 H layouts. The comparator used each leading mask as a file index and the remaining nine masks as an injective 63-bit integer. It compared sorted lists with multiplicity, rejecting duplicates. A K-first enumeration gave the same 809,110,979 formal placements as the H-first binomial count. The two routes agreed byte for byte on all 165,410 records with an empty H row, p(H) ≤ 20, or disconnected K. The count of formal placements precedes chain compatibility.

The baseline search without the local rule and the optimized direction-aware search also returned no survivors. These are algorithmic cross-checks sharing some implementation and mathematical assumptions. All 16 complete lower-scoring 7 × 10 walks passed the assignment checks. The referee harness exercised 128 transformed positive walks, 915,968 local support cases and 14,680,064 row table entries. The standalone proof uses none of the historical strip assumptions or optional role filters.
