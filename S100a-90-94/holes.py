"""Classify enclosed lattice sites of the 31 retained assignments.
Usage: python3 holes.py /path/to/directory/containing/eight.log,nine0.log,nine1.log
Counts the recorded leaves only. Does not enumerate any boards.
"""
from collections import Counter
from pathlib import Path
from sys import argv
assert __debug__
word = 'PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH'
H = {i for i, c in enumerate(word, 1) if c == 'H'}
Q = {i for i in range(2, 100) if i not in H and {i-1, i+1} <= H}
R = [i for i in range(1, 101) if H & {i-1, i, i+1}]
assert (len(H), len(Q), len(R)) == (55, 9, 77)

def adjacent(z):
    x, y = z
    return {(x-1, y), (x+1, y), (x, y-1), (x, y+1)}

def enclosed(S, w, h):
    # All unbounded complement paths reach the one-site exterior ring.
    unseen = {(x,y) for x in range(-1, w+1) for y in range(-1, h+1)} - S
    frontier = {(-1,-1)}
    while frontier:
        unseen -= frontier
        frontier = set.union(*(adjacent(z) for z in frontier)) & unseen
    return unseen

def p(S):
    return sum(len(adjacent(z)-S) for z in S) // 2

def check(log, w, phase):
    root = Path(argv[1])
    counts = Counter()
    records = set()
    for line in (root/log).read_text().splitlines():
        if not line.startswith('leaf '):
            continue
        a,b = line.split('|')
        rows = tuple(map(int, a.split()[1:]))
        assert len(rows) == 18-w
        v = tuple(map(int, b.split()))
        assert v not in records and len(set(v)) == 77
        records.add(v)
        t = {i:(k%(w+2)-1,k//(w+2)-1) for i,k in zip(R,v,strict=True)}
        assert all((x+y+phase)%2 == (i-1)%2 for i,(x,y) in t.items())
        h = {t[i] for i in H}
        q = {t[i] for i in Q}
        assert h == {(x,y) for x in range(w) for y,r in enumerate(rows) if (r>>x)&1}
        assert all({t[i-1],t[i+1]} <= adjacent(t[i]) for i in Q)
        k = h | q
        assert p(h) == 22 and p(k) == 18
        assert not enclosed(k,w,18-w)
        inside = enclosed(h,w,18-w)
        assert inside <= q
        counts[len(inside)] += 1
    print(log, 'enclosed H-complement sites and multiplicities', sorted(counts.items()))
    return counts

assert check('eight.log',8,0) == {2:24,3:3}
assert check('nine0.log',9,0) == check('nine1.log',9,1) == {3:2}
print('PASS 31 assignments with p(H)=22, p(K)=18 and no enclosed K-complement sites.')
