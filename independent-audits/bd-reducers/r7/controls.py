"""Adversarial checks, isolated from both the PR and the saved certificate."""
import verify as v
import json
from fractions import Fraction as F
from pathlib import Path
from math import gcd
d=json.loads(Path('r7/D.json').read_text())
def reject(test,c):
    try:v.solve(c,verbose=False)
    except AssertionError as err:
        assert 'invalid coefficient' in str(err)
        print('rejected',test,*err.args)
    else:raise AssertionError('unexpected acceptance')
z=d.copy();z[110]+=1
reject('degree-110 coefficient +1',z)
a=v.ADJ.copy()
try:
    for i,j in [(1,7),(4,10),(1,4),(7,10)]:
        v.ADJ[i]^=1<<j;v.ADJ[j]^=1<<i
    assert [q.bit_count() for q in a]==[q.bit_count() for q in v.ADJ]
    v.network()
    reject('connected degree-preserving edge swap',d)
finally:v.ADJ[:]=a
q,p,table=v.solve(d,keep=True,verbose=False)
t=[sum(col[1<<i] for col in table) for i in range(12)]
h=[F(x,sum(d)) for x in t]
assert h==[F(1,8),F(1,16),F(1,16)]*4
assert sum(h)/12==F(1,12) and (h[0]+h[1])/2==F(3,32)
print('singleton at r=1: private',h[0],'hub',h[1],'uniform mean',sum(h)/12,'equal orbit error',(h[0]+h[1])/2)
# Cross-multiply the identity coefficient by coefficient, then perturb a middle coefficient.
def identity(Q,P):
    left=[0]*241
    for i,x in enumerate(d):left[i+11]=12*x
    for i,x in enumerate(Q):
        for j in range(12):left[i+j]-=x
    for k,x in enumerate(P):
        i=k+11;left[i]-=x;left[i+1]+=2*x;left[i+2]-=x
    return [i for i,x in enumerate(left) if x]
assert not identity(q,p)
p[113]+=1
assert identity(q,p)==[124,125,126]
print('P[113]+1 detected at degrees 124,125,126 even though every coefficient stayed positive')
