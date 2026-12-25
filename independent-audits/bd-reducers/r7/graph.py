"""Independent graph construction, resolution of transition classes, integer pencil."""
from collections import Counter
from math import gcd
N=12
ALL=2**N-1
# Vertices 0..3 are private. Hubs 4..7 and 8..11 are opposite sides.
def adjacent(i,j):
    if i>j:return adjacent(j,i)
    if i==j:return False
    if j<4:return i//2==j//2
    if i<4:return i==(j-4)//2
    return (i<8<=j) or i//2==j//2
nbr=[[j for j in range(N) if adjacent(i,j)] for i in range(N)]
assert list(map(len,nbr))==[3]*4+[6]*8
label=[0,3,6,9,1,2,4,5,7,8,10,11]
def translate(s):return sum(1<<label[i] for i in range(12) if s>>i&1)
def transitions(s):
    # Group first by target individual, count mutant and resident parents.
    down={};up={}
    for j,vs in enumerate(nbr):
        a=(s>>j)&1
        rate=sum(6//len(nbr[i]) for i in vs if ((s>>i)&1)!=a)
        if rate:(down if a else up)[s^(1<<j)]=rate
    return down,up
def group(row,c):
    t=Counter()
    for dest,v in row.items():t[c[dest]]+=v
    return tuple(sorted(t.items()))
def quotient():
    states=range(ALL+1)
    rows=[transitions(x) for x in states]
    levels=[s.bit_count() for s in states];history=[13]
    while True:
        keys=[(levels[x],group(d,levels),group(u,levels)) for x,(d,u) in enumerate(rows)]
        ranks={k:i for i,k in enumerate(sorted(set(keys)))}
        c=[ranks[k] for k in keys]
        history.append(len(ranks))
        if c==levels:break
        levels=c
    assert c[0]==0 and c[-1]==len(ranks)-1
    # The ordering is by mutant count. Normalize once per transient row.
    normalized={}
    factors={}
    for x in range(1,ALL):
        k,d,u=keys[x]
        assert k==c[x] and d and u and max(j for j,v in d)<k<min(j for j,v in u)
        h=gcd(*(v for j,v in d+u))
        pair=tuple({j:v//h for j,v in z} for z in (d,u))
        assert normalized.setdefault(k,pair)==pair and factors.setdefault(k,h)==h
    return c,[normalized[i] for i in range(1,len(ranks)-1)],history,dict(Counter(factors.values()))
if __name__=='__main__':
    c,rows,h,f=quotient()
    print(h,f,len(rows))
