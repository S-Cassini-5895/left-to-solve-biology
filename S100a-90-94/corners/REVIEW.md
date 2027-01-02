# Independent check of the marked-component reduction

I found no gap in the reduction in CORNERS.md. The main rectangle searches need none of these arguments. The component conclusion also applies beyond the rectangles searched this round.

## Counting corners

The hypothesis $p(C)\le s+1$ allows at most one extra run among all rows and columns. Choose the orientation in which every row is an interval. Consecutive intervals must intersect because C is connected. An overlap of length t contributes t edges and exactly t−1 full unit squares. This proves $N-e+f=1$ directly. There is no assumption about simplicity of a drawn boundary or treatment of a diagonal touch. The local square weights for occupancy patterns empty, singleton, adjacent pair, diagonal pair, triple and full are 0, 1, 0, 2, −1 and 0 respectively.

The loss count needs an injection only from the lost degree-four sites that have a suitable missing perpendicular neighbor. For each such site choose one qualifying square. Its missing vertex determines the opposite site uniquely. In the remaining case, the responsible Q has degree three and the lost site is uniquely opposite its missing neighbor. A color class of such Q can be deleted first. Its cost is at most $D=P-p(C)$ because all later deletions still have both H flanks. Thus the allowance of 2D is valid, including when two Q of opposite colors are neighbors. Degree-four Q are impossible under this budget. The bound does require the stated budget hypothesis.

## Exhaustion of the alternatives

The script blocks.py reconstructs all seven blocks and the 63 nonempty choices outside the central component. Exactly 25 pass the area test. Both omissions of size 15 leave at least six Q in the forced 7 × 7 square. Just three choices can avoid the contradiction for some dimension sum. Their first labels are 7, 32 and 97. The two length-four omissions have identical relaxed quotas. The argument charges the whole outside set once, so multiple components outside C cause no problem.

The separate program footprints.cpp counts the residual marked sets by memoizing row extensions. A new row r below b costs twice its size less its horizontal edges and the overlap with b. This pays the entire semiperimeter, without charging individual gaps. The program checks each color total, nonempty overlapping rows and both side hits. Only 8 × 9 could lack a whole interior column by area. Removing one would leave just one additional vacancy among seven columns, forcing at least eight split rows and hence semiperimeter at least 9+7+8=24. This exceeds 19. The independent counts agree in all eight boxes, totaling 842,346 footprints. The independent comparison uses aggregate counts.

I also checked the two residual placement algorithms. In the marked-set search every initially degree-two Q requires both its neighbors in H. It cannot touch any other deletion. A still-eligible degree-two site cannot itself be a current four-neighbor interior. Thus the pruning that tests interior sites outside the remaining deletion neighborhoods is safe. Initially higher-degree sites are considered first even when an earlier deletion has reduced their degree. The 10-bit row stride prevents false horizontal adjacencies. In the H-first search, C and the H sites of C have the same tight box because a Q outside that box could touch at most one H of C. The suffix cost bound permits empty internal H lines. Low-neighbor vacancy counts are monotone on completed rows, and the final coordinate scan includes the last row. These checks permit ordinary P anywhere.

## Reproduction

From this directory, run with assertions enabled.

```bash
python3 blocks.py > check-blocks.log
cmp blocks.log check-blocks.log
g++ -std=c++20 -O2 footprints.cpp -o footprints
./footprints > check-footprints.log
cmp footprints.log check-footprints.log
```

These scripts check the input partitions and marked-set counts. Use the two companion placement verifiers in the component package to reproduce the final forced-flank contradictions.
