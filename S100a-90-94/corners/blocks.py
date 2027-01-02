"""Reconstruct block, subset and corner-lemma inputs directly from the word."""
from pathlib import Path
from itertools import groupby
from math import isqrt
assert __debug__
word=Path(__file__).with_name('word.txt').read_text().strip()
L=set(range(1,len(word)+1))
H={i for i in L if word[i-1]=='H'}
Q={i for i in L-H if i-1 in H and i+1 in H}
K=Q|H
plain={i for i in H if {i-1,i+1}&L<=H}
def odd(s):
    return sum(i%2 for i in s)
assert len(word)==100 and set(word)==set('HP')
assert len(H)==55 and sum(i+1 in H for i in H)==39
assert len(Q)==9 and odd(Q)==4 and len(K)==64 and odd(K)==32
assert len({i+d for i in Q for d in (-1,1)})==18
assert len(plain)==27 and odd(plain)==13
blocks=[set(b) for k,b in groupby(sorted(L),key=K.__contains__) if k]
assert len(blocks)==7
for x in blocks:print('block',min(x),max(x),len(x),len(x&Q),len(x&plain))
central,=[x for x in blocks if 36 in x]
blocks.remove(central)
def minimum(n):
    return 1+isqrt(4*n-1)
rows={}
remaining=[]
for mask in range(1,64):
    outside=set.union(*(x for i,x in enumerate(blocks) if mask>>i&1))
    m=len(outside)
    C=K-outside
    n=len(C)
    p=22-minimum(m)
    if p<minimum(n):continue
    rows.setdefault(m,[]).append(len(C&plain))
    if m==15:
        assert n==49 and p==14 and len(C&Q)>=6
        continue
    assert n-2*p+4>len(C&plain)
    if p-minimum(n)>1:
        remaining.append(min(outside))
        assert m in (2,4) and odd(C)==n//2 and len(C&Q)==(9 if m==2 else 8)
        assert odd(C&Q)==4
assert sorted(remaining)==[7,32,97]
for m in sorted(rows):
    n=64-m
    p=22-minimum(m)
    print('omitted',m,len(rows[m]),p,p-minimum(n),n-2*p+4,max(rows[m]))
print('PASS 63 nonempty subsets,',sum(map(len,rows.values())),'pass area')
