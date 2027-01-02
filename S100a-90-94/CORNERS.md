# A short route to connected marked sites at score 49

For this word, mark the 55 H and the nine isolated P flanked by H, called Q. A **component** means a grid-connected component of the marked set K. Each Q has two distinct H chain neighbors in its own component. Each H flanks at most one Q. An H with four H grid neighbors must have no P chain neighbor. Call labels with that last property plain H. There are 13 plain odd and 14 plain even labels, including H100.

Write p(S) = 2|S| − e(S), where e counts induced grid edges. This equals the sum of the numbers of horizontal and vertical runs of S. The word has 39 HH chain bonds, so a score of at least 49 implies p(H) ≤ 22. Removing a Q of current degree d changes p by d−2, nonnegative in any order since its two H flanks stay present. In particular p(C) ≤ p(H ∩ C) for any component C.

## Corner lemma

Let C be a marked component of N ≥ 2 sites, with tight box dimension sum s. Let P be an integer upper bound on p(H ∩ C). If **P ≤ s+1**, then C contains at least **N−2P+4** H with four H neighbors.

**Proof.** A connected set meets every row and column of its box, so p(C) ≥ s. Write d(v) for degree in C and I for its sites of degree four. Counting deficits from degree three gives

$$
|I| = N - 2p(C) + \rho, \qquad \rho = \sum_{v \in C}\max(3-d(v),0).
$$

Look at all unit lattice squares. Count one convex corner at a site of C for each perpendicular pair of missing neighbors. Thus a square with one occupied vertex contributes one, and a square with two diagonally opposite occupied vertices contributes two. The number X of convex corners is at most ρ. In fact degree one contributes two, degree two at most one, and larger degrees none. Count as Y the squares with three occupied vertices.

Then X−Y = 4. At most one axis has split lines, since p(C) ≤ s+1. Transpose if necessary so each of the h rows is a single interval. Consecutive rows overlap on intervals of lengths t₁ through tₕ₋₁, each positive by connectivity. Thus e(C) = N−h+Σtⱼ, and the number f of full unit squares is Σ(tⱼ−1), giving N−e(C)+f = 1. For each unit square take its occupied vertex count, subtract twice its occupied edge count, then add four if full. Summing gives both X−Y and 4(N−e(C)+f).

Put D = P−p(C) ≤ 1. No Q can have degree four, since deleting it first would cost two. At most D of the Q on each color have degree three, since all Q of one color can be deleted first without affecting each other's degrees.

A site v in I can lose its four-neighbor status only by having a neighboring Q, say q. If q lacks a neighbor perpendicular to the step from q to v, then the unit square on that side of qv has three occupied vertices. The vertex opposite the missing one is v, so distinct losses of this kind use distinct squares counted by Y. If neither perpendicular neighbor is missing, q has degree three and v is the unique neighbor opposite its missing direction. At most 2D further sites are lost this way. Hence the H with four H neighbors number at least

$$
|I| - Y - 2D \ge N - 2p(C) + 4 - 2D = N - 2P + 4.
$$

## Reducing all disconnected cases

Take C containing labels 36 through 65. The seven blocks of successive marked labels are each wholly in a single component.

| Labels | Size | Q | Plain H |
|---|---:|---:|---:|
| 7–10 | 4 | 1 | 0 |
| 16–27 | 12 | 2 | 4 |
| 32–33 | 2 | 0 | 0 |
| 36–65 | 30 | 4 | 16 |
| 77–83 | 7 | 0 | 5 |
| 86–90 | 5 | 1 | 1 |
| 97–100 | 4 | 1 | 1 |

Suppose K is disconnected. The m sites outside C form a nonempty subset of the other six blocks. Every set of m lattice sites has p ≥ ceil(2√m), by counting its occupied rows and columns. Apply this to K outside C, delete its Q, and use additivity of p on components. Thus

$$
N = 64-m, \qquad P = 22-\lceil2\sqrt{m}\rceil, \qquad \lceil2\sqrt{N}\rceil \le s \le p(C) \le P.
$$

Group the 63 nonempty subsets by m, dropping any with P² < 4N. For each remaining m, the last column subtracts from 27 the smallest number of plain H in an omitted subset of that size.

| m | Subsets | P | P−ceil(2√N) | N−2P+4 | Max plain H in C |
|---:|---:|---:|---:|---:|---:|
| 2 | 1 | 19 | 3 | 28 | 27 |
| 4 | 2 | 18 | 2 | 28 | 27 |
| 5 | 1 | 17 | 1 | 29 | 26 |
| 6 | 2 | 17 | 1 | 28 | 27 |
| 7 | 2 | 16 | 0 | 29 | 26 |
| 8 | 1 | 16 | 1 | 28 | 26 |
| 9 | 3 | 16 | 1 | 27 | 26 |
| 10 | 1 | 15 | 0 | 28 | 26 |
| 11 | 4 | 15 | 0 | 27 | 26 |
| 12 | 2 | 15 | 0 | 26 | 23 |
| 15 | 2 | 14 | 0 | 25 | 25 |
| 16 | 4 | 14 | 0 | 24 | 23 |

For m ≥ 5 the corner lemma applies. Its bound exceeds the plain count except at m = 15. In that case N = 49 and P = 14 force a full 7 × 7 square. It has p(C) = P, so every Q would have degree two in the square. There are only four corners for at least six Q.

For m = 2 or 4 the same bound is a contradiction whenever s ≥ P−1. There are just two residual specifications.

- Omit labels 32–33. Then C has N = 62 with four odd and five even Q, P = 19 and s ≤ 17.
- Omit labels 7–10 or 97–100. Then C has N = 60 with four Q of each color, P = 18 and s ≤ 16.

In both specifications C is balanced by color, since every omitted block has even length. Use the upper bounds of 13 odd and 14 even interior H throughout, relaxing one bound by one when omitting 97–100.

## Small residual check

Use all rectangles up to transposition with area ≥ N and dimension sum ≤ P−2. The following counts include every orientation within each rectangle and count each marked footprint once. Each footprint is then tested under both assignments of checkerboard colors to label parity. The penultimate column counts (phase, H, Q) with p(H in C) ≤ P, the given interior caps and two or more H neighbors at every Q. The final column also requires that no two Q of H-degree exactly two have a common H neighbor. Such a neighbor would have to flank both Q.

| N | Box | Footprints | Placements | No forced clash |
|---:|---:|---:|---:|---:|
| 60 | 6 × 10 | 1 | 0 | 0 |
| 60 | 7 × 9 | 1,172 | 0 | 0 |
| 60 | 8 × 8 | 3,915 | 0 | 0 |
| 62 | 6 × 11 | 4,500 | 0 | 0 |
| 62 | 7 × 9 | 32 | 0 | 0 |
| 62 | 7 × 10 | 163,668 | 0 | 0 |
| 62 | 8 × 8 | 760 | 48 | 0 |
| 62 | 8 × 9 | 668,298 | 0 | 0 |

Therefore **K is connected in any S100a fold with at least 49 contacts**, with no prior restriction on its global dimensions.

### Footprint-first verifier

The footprint column counts every balanced N-site set meeting all rows and columns with consecutive rows overlapping and p ≤ P. This admits a superset of connected sets. When appending a row, charge each run after the first plus each column occupied now, vacant in the previous row, and occupied still earlier. These are precisely the extra runs beyond the dimension sum. If r rows remain and k previously seen columns are now vacant, a remaining extra-run budget b forces at least r(k−b) more vacancies. The code also counts vacancies on even x+y. Grid bit 10y+x has at least two guard bits per row and the largest index is 105.

Among the occupied sites, separate degree-two candidates from higher-degree ones. Try all higher-degree Q first, then the others, in increasing bit order within each group. With initial extra deletion budget D = P−p(C), each color requires at least its Q count minus D degree-two candidates. Indeed we can delete that color first, at cost at least one per higher-degree candidate. During deletion each cost must stay nonnegative and fit the remaining budget. At zero remaining budget, a higher-degree candidate must touch an already deleted site to be eligible. An original degree-two candidate must never touch any deletion. While selecting only degree-two candidates, current interior H beyond reach of those remaining can never lose interior status. Finally check the caps, Q degrees and forced overlaps directly.

### Independent H-first verifier

Every Q needs two H neighbors in its component, so the tight H box in C is the box of C. A Q strictly beyond any H extreme could have at most one H neighbor. Start with the corresponding H count on each color. Enumerate H row masks in that box, requiring a nonempty first and last row and touching both side columns. Interior rows can be empty. Connectivity of H or K is never tested on this route.

Charge each H with no H immediately above and each H with no H immediately to the right. This counts p exactly. A backward table stores the minimum remaining charge for every row index, preceding mask and remaining total vacancies. Bucket possible next rows by immediate cost plus this suffix minimum. Iterate only over buckets within budget. As a row is completed by the next mask, bound the interior H of each color and the vacancies with fewer than two H neighbors of each color. The latter can number at most the total vacancies of that color minus the required Q of that color. The final row is checked by direct coordinate counts along with every other row. For the surviving H layouts, enumerate all choices of Q by color from vacancies with at least two H neighbors, then check for shared forced H directly. This route admits disconnected candidates even if they have nonoverlapping successive rows.

Both routes give 48 placements in the same square, all failing the forced test. For the 8 × 8 case this also matches the earlier two-hole square calculation with 24 placements in one phase. Neither route takes results for any whole box as an assumption.

### Reproduce

Use Python 3.8+ for the subset table and g++ with C++20 and assertions enabled for the two verifiers. The footprint-first verification suffices on its own. The H-first cross-check is slower. Run the following from the component subdirectory of a scratch copy. No external inputs are needed.

```sh
python3 groups.py > groups.actual
diff -u groups.log groups.actual
for src in from_k from_h
do
    g++ -std=c++20 -O3 -march=native "$src.cpp" -o "$src"
    "./$src" > "$src.actual"
    diff -u "$src.log" "$src.actual"
done
```

### Consequence for a higher score

If the cases through dimension sum 18 are excluded separately, then any putative score of at least 51 has s ≥ 19 by those exclusions. We may take P = 20 by the contact count. The corner lemma forces 64−40+4 = 28 interior H, exceeding 27. This last implication uses the extra box exclusions. The connectivity theorem itself does not.
