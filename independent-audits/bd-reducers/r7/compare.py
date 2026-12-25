"""Independent definitions, symmetry, transition and integer output audit of PR #359."""
from graph import nbr,quotient,transitions,translate,label,ALL
from verify import ADJ,solve
from pathlib import Path
import json,csv,runpy
from collections import Counter
from itertools import permutations,product
from math import gcd
def read(name):return json.loads(Path('r7/'+name+'.json').read_text())
def val(c,x):
    y=0
    for t in reversed(c):y=x*y+t
    return y
def homogeneous(c,a,b):
    return sum(t*a**i*b**(len(c)-1-i) for i,t in enumerate(c))
def check():
    pr=read('captured');original=runpy.run_path('r7/input/run.py')
    edges=sorted([i,j] for i,a in enumerate(ADJ) for j in range(i+1,12) if a>>j&1)
    assert edges==pr['edges'] and len(edges)==30
    assert all(sum(1<<label[j] for j in n)==ADJ[label[i]] for i,n in enumerate(nbr))
    c,rows,h,f=quotient();mapping={};op=pr['states']
    for x,k in enumerate(c):
        j=op[translate(x)]
        assert mapping.setdefault(k,j)==j
    assert len(mapping)==len(set(mapping.values()))==231
    # Directly tally jumps (including both absorptions) at every mask.
    num=0
    for x in range(4096):
        y=translate(x);down,up=transitions(x)
        actual=Counter()
        for a,row in enumerate((down,up)):
            for dest,v in row.items():actual[a,mapping[c[dest]]]+=v
        num+=len(actual)
        assert actual==original['jumps'](y)
        if 0<x<ALL:
            factor=gcd(*actual.values())
            assert {k:v//factor for k,v in actual.items()}==dict(original['rows'][op[y]])
    print('mask comparison: all 4096 classifications,',num,'grouped jump entries, 4094 normalized rows match')
    # Private vertices induce a matching. Enumerate all 8 symmetries of that
    # matching and all 16 independent swaps within their attached hub pairs.
    group=set();bs=0;seen=set();parts=[]
    for perm in permutations(range(4)):
        if any(perm[i^1]!=perm[i]^1 for i in range(4)):continue
        for flips in product((0,1),repeat=4):
            p=tuple(3*perm[i]+v for i in range(4) for v in (0,1+flips[i],2-flips[i]))
            assert sorted([min(p[i],p[j]),max(p[i],p[j])] for i,j in edges)==edges
            group.add(p)
            todo=set(p);cycles=0
            while todo:
                i=min(todo);cycles+=1
                while i in todo:todo.remove(i);i=p[i]
            bs+=2**cycles
    assert len(group)==128 and bs==128*231
    for s in range(4096):
        if s in seen:continue
        orbit={sum(1<<p[i] for i in range(12) if s>>i&1) for p in group}
        assert not (seen&orbit) and {op[z] for z in orbit}=={op[s]}
        seen.update(orbit);parts.append(len(orbit))
    assert len(parts)==231 and len(seen)==4096
    print('automorphisms',len(group),'Burnside sum',bs,'orbit size histogram',dict(sorted(Counter(parts).items())))
    assert len({op[1<<i] for i in range(12)})==2
    assert sorted(Counter(op[1<<i] for i in range(12)).values())==[4,8]
    # Test complement pairing even for nonrepresentative states.
    D=read('D'); Q,P,table=solve(D,keep=True,verbose=False)
    assert D==D[::-1]
    for k,col in enumerate(table):
        reverse=table[-k-1]
        assert all(col[s]+reverse[ALL^s]==D[k] for s in range(4096))
    F={};unique=set()
    for s in range(4096):
        v=tuple(col[s] for col in table)
        assert F.setdefault(op[s],v)==v
        unique.add(v)
    print('complement identity all 942080 entries; distinct state polynomials',len(unique))
    assert D==pr['D'] and Q==pr['Q'] and P==pr['P']
    with open('r7/coefficients.csv') as file:
        csvrows=list(csv.DictReader(file))
        assert len(csvrows)==230
        for k,z in enumerate(csvrows):
            assert tuple(map(int,z.values()))==(k,D[k],Q[k],P[k] if k<len(P) else 0)
    print('exact coefficient comparison and CSV:',len(D)+len(Q)+len(P),'of',len(D)+len(Q)+len(P),'equal')
    assert {(a,b)for a,b,_,_ in pr['points']}=={(r,1) for r in range(1,116)}|{(1,r) for r in range(2,117)}
    assert len(pr['points'])==230
    for a,b,d,q in pr['points']:
        assert (d,q)==(homogeneous(D,a,b),homogeneous(Q,a,b))
    print('all 230 projective pairs checked at both coordinates')
    for r in [116,117,239]:
        d,q,h=original['determinants'](r)
        assert (d,q,h)==(val(D,r),val(Q,r),val(Q[::-1],r))
        print('additional direct determinant checks',r,'OK')
if __name__=='__main__':check()
