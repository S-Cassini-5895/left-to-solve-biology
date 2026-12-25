"""Standalone proof on every labelled state. Only input: a proposed denominator.
Run: python -IB verify.py [D.json]. No reliance on a quotient or on its derivation.
All polynomials use ascending coefficients. Disable optimization flags.
"""
from fractions import Fraction
from pathlib import Path
import hashlib,json,sys
if not __debug__:raise RuntimeError('Assertions required')
ADJ=[14,3461,3459,49,3496,3480,896,374,246,3136,2614,1590]
N=len(ADJ);M=(1<<N)-1
def network():
    assert N==12
    assert all(0<a<=M and not (a>>i&1) for i,a in enumerate(ADJ))
    assert all((a>>j&1)==(b>>i&1) for i,a in enumerate(ADJ) for j,b in enumerate(ADJ))
    deg=[a.bit_count() for a in ADJ]
    assert sorted(deg)==[3]*4+[6]*8
    seen=1
    for _ in range(N-1):
        for i,a in enumerate(ADJ):
            if (seen>>i)&1:seen|=a
    assert seen==M
    # For each source, list opposite-type targets with multiplicity 6/degree(source).
    rows=[]
    for x in sorted(range(1,M),key=int.bit_count):
        gain=[];loss=[]
        for i,a in enumerate(ADJ):
            mutant=(x>>i)&1
            targets=a&(~x if mutant else x)
            while targets:
                bit=targets & -targets
                (gain if mutant else loss).extend([x^bit]*(6//deg[i]))
                targets^=bit
        assert gain and loss
        rows.append((x,loss,gain))
    return rows,deg

def solve(D,keep=False,verbose=True):
    assert type(D)==list and len(D)==230 and all(type(a)==int and a>0 for a in D)
    rows,deg=network()
    assert len(rows)==4094
    old=[0]*(M+1);Q=[];table=[];Sums=[0]*(M+1)
    mins=[None]*(M+1);dig=hashlib.sha256()
    for k,dk in enumerate(D+[0]):
        col=[0]*(M+1);col[M]=dk
        for x,loss,gain in rows:
            rhs=sum(col[y] for y in loss)+sum(old[y] for y in gain)-len(gain)*old[x]
            val,rem=divmod(rhs,len(loss))
            assert rem==0 and 0<=val<=dk,(x,k,'invalid coefficient')
            col[x]=val
            Sums[x]+=val
            if val and mins[x] is None:mins[x]=k
        if k==len(D):
            # The full degree-230 coefficient must vanish for a degree-229 solution.
            assert not any(col)
        else:
            assert col[0]==0 and col[M]==dk
            Q.append(sum(col[1<<i] for i in range(N)))
            for z in col:dig.update(z.to_bytes(128,'big'))
            if keep:table.append(col)
        old=col
    # Neutral solution for a single state is proportional to inverse-degree mass.
    a=[6//v for v in deg];tot=sum(a)
    for x in range(1,M):
        assert mins[x]==N-x.bit_count()
        assert Sums[x]*tot==sum(D)*sum(val for i,val in enumerate(a) if x>>i&1)
    assert sum(Q)==sum(D)
    # Build 12*r^11*D - (1+r+...+r^11)*Q and long-divide by (r-1)^2.
    gap=[0]*(len(D)+11)
    for i,d in enumerate(D):
        gap[i+11]+=N*d
        for j in range(12):gap[i+j]-=Q[i]
    assert gap[:11]==[0]*11
    z=gap[11:]
    P=[0]*(len(z)-2)
    for k in range(len(z)-1,1,-1):
        b=z[k];P[k-2]=b
        z[k]-=b;z[k-1]+=2*b;z[k-2]-=b
    assert not any(z)
    while P and P[-1]==0:P.pop()
    assert len(P)==226 and min(P)>0
    assert Q[:11]==[0]*11 and min(Q[11:])>0
    large=Fraction(P[-1],12*D[-1])
    assert large==Fraction(1,81)
    near=Fraction(sum(P),144*sum(D))
    small=Fraction(P[0],12*D[0])
    if verbose:
        print('4096 labeled states; 4094 transient; 30 edges; uniform singleton mean')
        print('coefficient equations',len(rows)*(len(D)+1),'all exact; zero terminal column')
        print('coefficient table SHA-256 (degree-major, state mask ascending, 128-byte unsigned big endian)',dig.hexdigest())
        print('positive coefficients D, Q after removing r^11, P:',len(D),len(Q)-11,len(P))
        print('gap/r^11 near 0:',small,float(small))
        print('gap/(r-1)^2 near 1:',near,float(near))
        print('gap*r^2 at infinity:',large)
        print('PASS for this 12-vertex graph, all real r>0 except equality at r=1')
    return Q,P,table
if __name__=='__main__':
    file=Path(sys.argv[1]) if len(sys.argv)>1 else Path(__file__).with_name('D.json')
    solve(json.loads(file.read_text()))
