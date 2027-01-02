# S100a · Why the 6 × 11 case closes

## Claim and conventions

For the archived S100a word below, a 100-vertex simple path in the square grid whose H sites have tight axis-aligned box 6 × 11, or 11 × 6, has at most 48 nonconsecutive H–H contacts. The claim is a computer-assisted upper bound for this shape. The exact maximum within this shape is undetermined here.

```
PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH
```

Labels start at one here. H also denotes the set of H sites. Mark the nine P labels between two H labels as Q. They are 8, 19, 25, 38, 44, 55, 58, 87 and 98. All remaining P labels are ordinary. Each Q has two distinct H neighbors in the chain. In particular it lies inside the H box, as a site outside can touch at most one site inside. Ordinary P can go anywhere consistent with the chain.

Rotate if necessary and translate to columns 0 through 5 and rows 0 through 10. Color by the parity of x+y. Since grid steps change color, the odd labels all have the same color. Reflect x to 5−x if necessary to give the odd labels color zero. This is a reversible change of coordinates. Both vertical orientations remain in the reference lists.

| Counts from the word | Color zero | Color one |
|---|---:|---:|
| H | 28 | 27 |
| Q | 4 | 5 |
| K = H ∪ Q | 32 | 32 |
| H flanking a Q | 10 | 8 |
| H with no P chain neighbor | 13 | 14 |

The two flanks of each Q use 18 different labels. Every H site surrounded by four H sites has no P chain neighbor, so the last line bounds the two interior counts. The final H label has only its predecessor.

For a finite grid set S with e(S) neighboring pairs, its semiperimeter is p(S) = 2|S| − e(S). It also counts the total runs along all rows and columns. Of the H edges, 39 are chain edges. Thus the contact score is 71 − p(H). A counterexample would require at least 88 H edges, or p(H) ≤ 22.

## Two missing sites determine K

The box has 33 cells of each color. K omits exactly one of each. Every such K is connected. All rows and columns without a hole form a connected union. For a remaining occupied cell to lie outside that union, one hole must be elsewhere in its row and the other elsewhere in its column. Both holes cannot be adjacent to it, since they have different colors. Step once toward the more distant hole. The perpendicular line through that neighbor is complete. This proves connectivity without any assumption about how ordinary P connects the marked chain.

A geometric record is the pair (H,Q) with these counts, tight box, p(H) ≤ 22, the two H interior bounds and at least two H neighbors per Q. These tests are necessary. No sequence assignment is assumed. All unmarked cells of the box may be occupied by ordinary P or left empty.

## Generating K first

The program complement.cpp starts from all 33 × 33 omitted pairs. Every K meets each side. If an outer line had no H, every Q on it would have at most one H neighbor. Thus the degree test enforces tightness.

Deleting a cell of current degree d raises p by d−2. Every Q in a valid deletion order retains two final H neighbors, so costs cannot be negative. Delete four color-zero Q in increasing order and then five color-one Q in increasing order. Same-color sites are never adjacent. Each first-stage choice has capacity d−2 to lose later neighbors. Track those losses individually. The second-stage costs are fixed by the surviving color-zero H.

With m choices left in the second stage and budget B = 22−p, at most 2m+B color-zero interiors can be destroyed. A color-one interior costs two to delete, so at most floor(B/2) can disappear. If the counts of remaining cost-zero and cost-one candidates are u and v, then at least max(0,m−u)+max(0,m−u−v) more budget is necessary. Check the exact interior caps at leaves. Every permitted Q subset has one ordered deletion history.

## Encoding the geometric records

Number sites by x+6y. List the eleven non-H sites as v₀ < … < v₁₀. For the two outside K, let their indices in this list be a < b. The integer key is

**64 × Σᵢ binomial(vᵢ,i+1) + binomial(b,2) + a.**

The sum is the combination rank in colexicographic order. The final term is the rank of an index pair and lies between 0 and 54. Both can be inverted by subtracting the largest admissible binomial at each step. Keys fit in 64 bits even with eight extra flag bits. The generator writes little-endian keys. The replay checks their complete stream digest before using the assignment test.

| p(H) | H sets | (H,Q) records |
|---:|---:|---:|
| ≤19 | 0 | 0 |
| 20 | 28 | 28 |
| 21 | 302,319 | 352,449 |
| 22 | 7,657,089 | 12,233,908 |
| **Total** | **7,959,436** | **12,586,385** |

## Why first and last ordinary sites suffice here

Map the 64 marked labels bijectively to K with the specified types and colors. Require direct grid adjacency whenever two successive marked labels are consecutive in the original word. The six internal gaps have the following lengths.

| H endpoints | Ordinary P count g |
|---|---:|
| 10 to 16 | 5 |
| 27 to 32 | 4 |
| 33 to 36 | 2 |
| 65 to 77 | 11 |
| 83 to 86 | 2 |
| 90 to 97 | 6 |

In every actual walk, the first and last ordinary sites in each gap must be distinct neighbors outside K of the respective endpoints. Their Manhattan distance is at most g−1. Test only that such a pair exists. The test ignores all intermediate obstacles and competition between gaps. The six P before label 7 impose only a free-neighbor requirement there. These relaxations preserve every actual walk.

A degree-two Q forces both of its H neighbors to be flanks. Two such Q cannot force the same H. At least 10 and 8 H sites of the respective colors must touch Q. An H label needs enough H, Q and exterior-to-K neighbors to support its immediate chain neighbors. Every forced flank must have a Q chain neighbor.

The program exit.cpp initializes one domain of possible sites per marked label. It removes assignments lacking support from the previous or next marked label. Singleton assignments exclude their site from all other labels. Every site must have a possible owner. A site with exactly one possible owner forces that label, and two such sites demanding the same label contradict bijectivity. Repeat to stability and branch over every choice of a smallest remaining nonsingleton domain. Every true assignment survives propagation and belongs to a branch. There is no search cap.

Of 12,586,385 inputs, 8,629,094 failed the forced-flank test, 314,145 had too few possible flanks, 3,496,075 failed initial propagation and 147,071 were exhausted by branching. The positive control uses mrcoven94's 48-contact walk from PR #472 and tests all eight orientations.

**Conclusion.** Every counterexample in this box would produce a geometric record and then an accepted assignment. The exhaustive checks admit none. This conclusion covers the 6 × 11 box and its transpose. It establishes neither a 48-contact witness in this box nor a global upper bound.
