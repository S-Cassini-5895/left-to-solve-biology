"""Exact full-lattice check of retained placements. Fail closed on any extension."""
import sys
from pathlib import Path
from collections import Counter
assert __debug__
word=Path('word.txt').read_text().strip()
H={i for i,c in enumerate(word,1) if c=='H'}
keep=sorted(i for i in range(1,101) if H&{i-1,i,i+1})
assert len(H)==55 and len(keep)==77 and (keep[0],keep[-1])==(6,100)
gaps=[(a,b) for a,b in zip(keep,keep[1:]) if b>a+1]
assert gaps==[(11,15),(28,31),(66,76),(91,96)]
def dist(u,v):
    return abs(u[0]-v[0])+abs(u[1]-v[1])
def lens(u,v,l,r):
    x,y=u
    return {(a,b) for a in range(x-l,x+l+1) for b in range(y-l,y+l+1)
            if dist((a,b),u)<=l and dist((a,b),v)<=r}
def extensions(at,a,b):
    # b=0 is the initial tail starting at label 6, traversed backwards.
    pos={t:z for z,t in at.items()}
    def go(i,s):
        if i==b-1 or (b==0 and i==1):
            if not b or dist(pos[i],pos[b])==1:yield s
            return
        j=i+1 if b else i-1
        x,y=pos[i]
        for z in ((x+1,y),(x,y+1),(x-1,y),(x,y-1)):
            if z in at or z in s or (b and dist(z,pos[b])>b-j):continue
            pos[j]=z
            yield from go(j,s+ (z,))
    yield from go(a,())
def combine(at,paths):
    if not paths:
        walk=sorted((i,z) for z,i in at.items())
        assert [i for i,z in walk]==list(range(1,101)) and all(dist(x,y)==1 for (_,x),(_,y) in zip(walk,walk[1:]))
        raise RuntimeError(('FULL WITNESS',walk))
    (a,b),ls=paths[0]
    for s in ls:
        if any(z in at for z in s):continue
        combine(at|{z:a+(1 if b else -1)*k for k,z in enumerate(s,1)},paths[1:])
def scan(filename):
    result=[]
    for line in Path(filename).read_text().splitlines():
        if not line.startswith('leaf '):continue
        a,b=line.split('|')
        result.append((tuple(map(int,a.split()[1:])),tuple(map(int,b.split()))))
    return sorted(result)
def decode(w,p,rows,u):
    h=18-w
    assert len(rows)==h and all(0<=r<1<<w for r in rows) and len(u)==len(set(u))==77
    assert all(0<=t<(w+2)*(h+2) for t in u)
    cells={i:(t%(w+2)-1,t//(w+2)-1) for i,t in zip(keep,u)}
    assert all((x+y+p)%2==(i-1)%2 for i,(x,y) in cells.items())
    sites={cells[i] for i in H}
    assert sites=={(x,y) for y,r in enumerate(rows) for x in range(w) if r>>x&1}
    assert min(x for x,y in sites)==min(y for x,y in sites)==0
    assert max(x for x,y in sites)==w-1 and max(y for x,y in sites)==h-1
    assert all(dist(cells[i],cells[j])<=j-i for i,j in zip(keep,keep[1:]))
    score=sum(dist(cells[i],cells[j])==1 for i in H for j in H if i+1<j)
    assert score>=49
    return cells,score
def blocked(cells):
    at={z:i for i,z in cells.items()}
    out={}
    for a,b in gaps:
        for i in range(a+1,b):
            z=lens(cells[a],cells[b],i-a,b-i)
            assert z
            if z<=at.keys():out[i]=tuple(sorted(at[y] for y in z))
    return out
def analyze(w,p,filename):
    leaves=scan(filename)
    assert len(leaves)==len(set(leaves))
    rows=sorted(set(r for r,u in leaves))
    modes=Counter()
    for r,u in leaves:
        cells,score=decode(w,p,r,u)
        blocks=blocked(cells)
        if blocks:reason=tuple(blocks.items())
        else:
            at={z:i for i,z in cells.items()}
            ls=[(ab,list(extensions(at,*ab))) for ab in gaps+[(6,0)]]
            ls.sort(key=lambda t:len(t[1]))
            reason=('no path',tuple(ab for ab,l in ls if not l)) if not ls[0][1] else ('joint conflict',)
            combine(at,ls)
        modes[rows.index(r),score,reason]+=1
    for (k,score,reason),n in modes.items():
        print('layout',k+1,rows[k],'score',score,'count',n,'obstructions',reason)
    print('CLOSED',w,18-w,'phase',p,'layouts',len(rows),'assignments',len(leaves),'extensions 0')
if __name__=='__main__':
    for w,p,f in [(8,0,'eight.log'),(9,0,'nine0.log'),(9,1,'nine1.log')]:
        analyze(w,p,f)
