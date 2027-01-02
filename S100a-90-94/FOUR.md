# A width of four is impossible

Assume the connectedness theorem for the 64 marked sites K at a score of at least 49. Each Q needs two H neighbors, so K lies in the tight H box. As in the corner lemma, p counts row and column runs and

$$
w+h \le p(K) \le p(H) \le 22.
$$

Take w ≤ h. Area at least 64 rules out w ≤ 3. We prove **w ≥ 5** by excluding 4 × 16, 4 × 17 and 4 × 18.

Call a Q of degree two in K low. Both neighbors are forced H flanks. Two low Q cannot be adjacent or share a neighbor. There are at most 22−p(K) higher-degree Q of each color, since deleting that color first raises p by at least one for each and later deletions cannot lower p. We need nine Q.

**4 × 16.** The full rectangle has p(K) = 20 and only four degree-two corners. They and at most four higher-degree Q give at most eight.

**4 × 17.** There are four vacancies and at most one extra run beyond the dimension sum. We first bound the low Q among the four topmost and four bottommost column sites by six in total.

If all four topmost sites are low Q, top heights in adjacent columns differ by at least two, measuring heights from the top edge. Equal heights give adjacent Q. For difference one, the higher Q has no neighbor above or toward the lower column, so its site directly below must be present and would be a shared flank. This works even with a split column. Thus the first two heights sum to at least two, as do the last two. This uses all four vacancies above the topmost sites. The bottom row is full, so at most two bottommost sites can be low Q by nonadjacency. The same holds with top and bottom reversed. Otherwise each end contributes at most three, proving the bound.

Any further low Q is either an inner endpoint of a split column, or has both vertical neighbors and therefore forms a singleton horizontal run in an interior row. A completely singleton interior row would have three absent columns there. Each such column costs at least two vacancies unless split, requiring at least 2+2+1 = 5 in all. So a singleton run requires a split row.

If p(K) = 21 there are no splits, giving at most six low and two higher-degree Q. If p(K) = 22 there are no higher-degree Q, and just one split. A split column adds at most two inner endpoints. A split row adds at most two singleton runs. Either way there are at most eight Q.

**4 × 18.** Here all rows and columns are intervals, all Q are low, and there are eight vacancies. There are eight vertical endpoints. Any Q outside these endpoints must have both vertical neighbors and thus be alone in its row. Number rows 0 through 17. At such a row y, each of the other three columns costs at least min(y+1,18−y) vacancies, so y must be 1 or 16. All three columns must be absent through the nearer end, as absence through the farther end would exceed the budget. The end row therefore consists of a single site in the Q's column, of degree one. Charge the Q to this unused vertical endpoint. Distinct such Q use distinct endpoints, so at most eight Q are possible.
