# At most one H-empty line when the dimensions sum to 18

**Claim.** In a tight w × h H rectangle with w+h = 18, suppose that H contains 55 sites, p(H) ≤ 22 and at least nine vacant sites have two or more H neighbors. Then the total number of empty H rows and empty H columns is at most one. This uses no checkerboard, connectivity or chain-order assumption.

Write p(S) = 2|S| − e(S), where e(S) counts edges induced by S. This equals the number of horizontal runs plus the number of vertical runs. Semiperimeters add across blocks separated by a blank row or column.

## Deleting sites from a full rectangle

A full a × b block has p = a+b. Deleting k sites while leaving a nonempty set S reduces p by at most k. Indeed, let S occupy r columns and s rows. Then

$$
 k \ge ab-rs \ge (a-r)+(b-s) \ge a+b-p(S).
$$

The middle inequality uses (a−1)(b−1) ≥ (r−1)(s−1). If equality holds throughout and a,b ≥ 2, then r=a, s=b and the block is full. In a one-dimensional block equality requires the remaining sites to be contiguous. Deleting a whole block reduces p by at most k+1, with equality only if at least one dimension is one.

## Two parallel blank lines

By transposition it suffices to consider two rows. First exclude consecutive empty rows. Every site in those two rows touches at most one H. Select nine distinct eligible vacant sites as Q. Each lies inside the H box because an exterior site can touch at most one H. The 64 sites K = H ∪ Q would have to fit in

$$
 w(h-2)=64-(w-8)^2
$$

sites. This forces w=8, h=10 and every site off the two rows to belong to K. Tightness gives two full width-eight slabs with total height eight. Their combined p(K) is 24. Removing a Q site of current degree d increases p by d−2, and d ≥ 2 because the two H neighbors remain. Thus p(H) ≥ 24, a contradiction.

Now choose any two empty rows. The three blocks that remain all meet H. The outer blocks meet H by tightness. An empty middle block would imply consecutive empty rows. Before further deletions their combined semiperimeter is 3w+h−2 = 16+2w. The number of deletions is k = w(h−2)−55. Hence

$$
 p(H) \ge 16+2w-k=22+(w-7)^2.
$$

Only w=7, h=11 is possible, with equality everywhere. All blocks of height at least two must be full. With at most one height-one block, the taller blocks already contain at least 7·8=56 H sites. Thus the blocks consist of a full 7 × 7 square and two height-one blocks containing six H sites in total. Their occupied intervals are contiguous.

## One empty row and one empty column

The four remaining rectangles have positive side lengths by tightness and combined initial semiperimeter 2(w+h−2) = 32. There are k = (w−1)(h−1)−55 = 9−(w−9)² further deletions. At most one block can be empty. Emptying two adjacent blocks violates tightness. Two opposite blocks have total area at least (w−1)+(h−1)−2 = 14, by applying ab ≥ a+b−1 to each, whereas k ≤ 9. Consequently

$$
 p(H) \ge 32-k-1 = 22+(w-9)^2.
$$

Only w=h=9 is possible, and a whole block of thickness one must be empty. Reflect and transpose so that the empty block has height one and width b. The two lower blocks have height seven and widths b and 8−b. If 2 ≤ b ≤ 6, both must be full, already giving 56 H. Thus b=1 or b=7. Again the three nonempty blocks consist of a full 7 × 7 square and two one-dimensional blocks with six H sites in total, each a contiguous interval.

## Why neither equality case works

No vacancy inside any block can have two H neighbors. A vacancy on the intersection of two empty lines has none. Every remaining eligible vacancy lies on one of the chosen empty lines and requires an aligned pair of H on its opposite sides. The three nonempty blocks form a path by adjacency across the chosen empty lines, either straight or bent. Root this path at the full square. Across each parent–child boundary each eligible vacancy uses a different H from the child block. Charging it to that H counts at most the six H outside the full square. This contradicts the requirement of nine eligible vacancies and finishes both cases.

## Smaller dimension sums

The same proof also applies when s=w+h<18. Existence of the 64 marked sites implies both dimensions are at least five in this range, because 4·14<64. For consecutive blank rows, w(h−2) is then strictly less than 64. For separated parallel lines, the displayed lower bound on p(H) increases by (18−s)(w−1). For crossing lines it increases by (18−s)(w−3). The argument that opposite empty blocks are impossible still holds: wh ≥ 64 implies s ≥ 16, giving at least s−4 ≥ 12 cells in two opposite blocks while the deletion budget is below nine. Thus neither of the borderline equality cases is needed at smaller sums.
