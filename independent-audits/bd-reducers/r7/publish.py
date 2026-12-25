"""Export our exact polynomials. No dependency on the GitHub files."""
from pathlib import Path
import csv,json,hashlib
from fractions import Fraction
from verify import solve
d=json.loads(Path('r7/D.json').read_text())
q,p,_=solve(d,verbose=False)
with open('r7/coefficients.csv','w') as f:
    out=csv.writer(f,lineterminator='\n')
    out.writerow(['degree','D','Q','P'])
    out.writerows((k,x,q[k],p[k] if k<len(p) else 0) for k,x in enumerate(d))
for name,coeff in [('D',d),('Q',q),('P',p)]:
    print(name,'degree',len(coeff)-1,'sha256',hashlib.sha256((' '.join(map(str,coeff))+'\n').encode()).hexdigest())
for r in (Fraction(1,10),Fraction(1,2),Fraction(99,100),Fraction(1),Fraction(101,100),Fraction(2),Fraction(10)):
    def val(c):return sum(v*r**k for k,v in enumerate(c))
    m=r**11/sum(r**k for k in range(12))
    g=val(q)/(12*val(d))
    print(r,'baseline',format(float(m),'.13g'),'graph',format(float(g),'.13g'),'gap',format(float(m-g),'.13g'))
