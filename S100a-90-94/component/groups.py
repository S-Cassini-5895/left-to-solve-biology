"""Sequence parameters and the 63 proper subsets used in CORNERS.md."""
from itertools import groupby
from math import isqrt

word = " " + "PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH" + " "
H = {i for i in range(1, 101) if word[i] == "H"}
Q = {i for i in range(2, 100) if word[i-1:i+2] == "HPH"}
plain = {i for i in H if "P" not in word[i-1:i+2]}
assert len(word) == 102 and len(H) == 55 and len(Q) == 9
assert sum(i+1 in H for i in H) == 39
assert all(i-1 not in Q or i+1 not in Q for i in H)
assert [sum(i % 2 == p for i in plain) for p in (1, 0)] == [13, 14]

blocks = [set(g) for inside, g in groupby(range(1, 101), key=(H | Q).__contains__) if inside]
print("first last size Q plain")
for b in blocks:
    print(min(b), max(b), len(b), len(b & Q), len(b & plain))
blocks.remove(next(b for b in blocks if 36 in b))
assert len(blocks) == 6

def bound(n):
    return isqrt(4*n - 1) + 1

groups = {}
for mask in range(1, 64):
    omit = set().union(*(b for i, b in enumerate(blocks) if mask >> i & 1))
    m = len(omit)
    N, P = 64-m, 22-bound(m)
    if P < bound(N):
        continue
    groups.setdefault(m, []).append(len(plain - omit))
    if m == 15:
        assert len(Q - omit) > 4
    elif m > 4:
        assert P - bound(N) <= 1 and N - 2*P + 4 > len(plain - omit)
    else:
        assert m in (2, 4)
        remaining = (H | Q) - omit
        assert sum(i % 2 for i in remaining) == N//2
        assert [sum(i % 2 == p for i in Q - omit) for p in (1, 0)] == [4, 5 if m == 2 else 4]
print("m subsets P slack bound max_plain")
for m, counts in sorted(groups.items()):
    N, P = 64-m, 22-bound(m)
    print(m, len(counts), P, P-bound(N), N-2*P+4, max(counts))
