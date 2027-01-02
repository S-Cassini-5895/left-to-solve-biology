"""Normalize the short detour using H positions only. Round 89's first obstruction."""
from close import *
def normalize(h):
    z=h[97]
    for u,v in [(16,10),(10,16)]:
        d=h[u]-z
        if abs(d)!=1:continue
        end=(h[v]-z)/d
        if end not in (-2+1j,-2-1j):continue
        g={(complex(t.real,t.imag*end.imag)):i for i,y in h.items() for t in [(y-z)/d]}
        assert g[0]==97 and g[1]==u and g[-2+1j]==v
        assert g[1j]==100 and -1 not in g and -1j not in g
        return (u,g[1+1j],v)
    raise ValueError('different geometry')
for w,p,file in [(7,1,'round93.log'),(8,0,'eight.log'),(9,0,'nine0.log'),(9,1,'nine1.log')]:
    ctr=Counter()
    for r,t in scan(file):
        m,score=decode(w,p,r,t)
        h={i:complex(*m[i]) for i in H}
        k=normalize(h)
        assert k in [(16,17,10),(10,21,16)]
        ctr[k]+=1
    print('width',w,'phase',p,'H-only patterns',sorted(ctr.items()))
