# S100a · A separate bound of 48 to 50

**Claim.** The maximum number of nonconsecutive H contacts for this word lies in the closed interval [48,50]. This is a local verification of a bound. No priority or platform acceptance is claimed. The full rectangle exclusions of Rounds 90–94 are unnecessary for this version.

The proof uses the corner lemma in [CORNERS.md](CORNERS.md), reproduced by its short interval count, and [compact.cpp](compact.cpp). No input files or existing search tables are required.

## Why only nine boxes need computation

Assume the walk scores at least 51. Then p(H) ≤ 20. The 55 H and nine isolated P between H form K, with 32 sites on each color. The tight boxes of H and K coincide. See [the definitions](ARGUMENT.md).

**Disconnected K.** Let C be the marked component containing labels 36–65, and m the number of marked sites outside it. No marked block consists of a singleton. Hence 2 ≤ m ≤ 34. The two parts cannot be adjacent. Their semiperimeters sum to p(K) ≤ p(H) ≤ 20. This follows by deleting Q while preserving both H flanks of every remaining Q. A nonempty set of a sites has semiperimeter at least ceil(2√a), by the number of occupied lines.

For 6 ≤ m ≤ 34, concavity gives 2(√m + √(64−m)) ≥ 2(√6 + √58) > 20. At m = 5, rounding each bound up gives 5 + 16 > 20. At m = 2, 3 or 4, C has dimension sum at least 16. Its H semiperimeter is at most 17, 16 or 16 respectively. The corner lemma applies and forces at least 32, 33 or 32 H with four H neighbors, although the entire word has only 27 labels eligible for such sites. This also covers m = 3 without having to exclude it by block lengths.

**Connected K.** Let s be the sum of its dimensions. If s ≥ 19 the corner lemma applies with N = 64 and P = 20. It forces at least 64 − 40 + 4 = 28 interior H, again impossible. Thus s ≤ 18, with area at least 64.

## Footprints and assignments

For each of the nine remaining boxes up to transposition, compact.cpp grows K one nonempty row at a time. Consecutive rows must overlap because K is connected. Every column must be touched. The first run in each line is already paid for by s. The remaining budget 20−s pays for every extra horizontal run and every reappearance of a column that has previously ended. If k seen columns are absent now and b extra runs remain, at least k−b will be absent in every future row. This gives a lower bound on vacancies. The generator also enforces the two color totals. It need not test connectivity again.

Removing a Q initially of marked degree two requires both neighbors to stay H. Such Q can never be adjacent to another Q. Try the sites of larger initial degree first, then the degree-two sites. The cost of deleting a site of current degree d is d−2, always nonnegative in a true walk. Of each color at most 20−p(K) higher-degree sites can be Q, by deleting that color first. At zero remaining cost a site of higher initial degree must already have lost a neighbor. While choosing degree-two sites, interior H beyond the reach of any further choices cannot lose their interior status. Apply the caps 13 and 14 to these and recheck the final placement in both phases. Reject any Q with fewer than two H neighbors or two forced pairs that share an H. The grid has ten bits per row, at least one guard column, and a largest possible bit index of 124 in the 5 × 13 rectangle.

For every remaining choice of H and Q, use the 77 retained labels with their exact classes. H labels use H, the nine isolated P use Q, and all other retained labels use the remaining padded sites of their color. The routine uses one bit per padded site and no role quotas. Sweep from each end, disallowing immediate reversals within consecutive stretches, with H forbidden inside compressed gaps. Enforce disjoint singletons and unique ownership of required H sites. Branch on every site of a smallest remaining nonsingleton domain. See [the padding argument](ARGUMENT.md) for why all walks survive the necessary tests. A complete retained assignment causes exit 2 without any claim of exclusion.

## Verification

```bash
g++ -O3 -std=c++20 -march=native compact.cpp -o compact
./compact
```

Require normal termination and the final PASS for all boxes. The first PASS separately checks the known 48-contact walk, credited to **mrcoven94, PR 472**, from the Round 90 archive. It reconstructs all 100 positions from the directions, enforces unit steps and injectivity and counts the contacts directly. The proof of the upper bound does not depend on the example.

The H-first cross-check in the package uses a different enumeration of H and Q and the same fixed-choice assignment algorithm. It permits disconnected sets and empty H rows. The top-level README gives the replay commands. The stronger result that K is connected already at 49 uses the separate residual checks in CORNERS.md.
