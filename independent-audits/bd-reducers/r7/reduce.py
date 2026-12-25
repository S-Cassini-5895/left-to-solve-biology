"""Optional simplification. The full verification does not rely on this computation."""
import csv, math
from pathlib import Path
from sympy import Symbol,Poly
x=Symbol('r')
rows=list(csv.DictReader(open('r7/coefficients.csv')))
D,Q,P=[Poly.from_list([int(r[c]) for r in rows[::-1]],x,domain='ZZ')for c in 'DQP']
S=Poly.from_list([1]*12,x,domain='ZZ')
C=(12*D).gcd(Q)
A=Q.exquo(C);B=(12*D).exquo(C)
print('content',C.content(),'primitive factors',C.primitive()[1].factor_list(),flush=True)
print('reduced degrees',A.degree(),B.degree(),'smallest nonzero signs',min(z for z in A.all_coeffs() if z)>0,min(B.all_coeffs())>0,flush=True)
T=Poly(x**11,x)*B-S*A
U=T.gcd(S*B)
print('gap primitive factors',U.primitive()[1].factor_list())
V=T.exquo(U).exquo(Poly(x**11*(x-1)**2,x))
W=(S*B).exquo(U)
print('reduced sign degrees',V.degree(),W.degree(),'positive',min(V.all_coeffs())>0,min(W.all_coeffs())>0)
assert (A*12*D==Q*B and V*12*D*S==P*W)
for f,g in [(A,B),(V,W)]:
   u,v=[Poly(t.as_expr(),x,modulus=1000000007) for t in (f,g)]
   assert (u.degree(),v.degree())==(f.degree(),g.degree()) and u.gcd(v).degree()==0
print('coprime checked modulo 1000000007 with both leading terms preserved')
with open('r7/reduced.csv','w') as fd:
    out=csv.writer(fd,lineterminator='\n')
    out.writerow(['degree','A','B','V','W'])
    for k in range(max(z.degree()for z in (A,B,V,W))+1):
        out.writerow([k]+[z.nth(k)for z in (A,B,V,W)])
