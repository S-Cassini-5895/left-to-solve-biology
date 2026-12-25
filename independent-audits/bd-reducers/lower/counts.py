# Number of connected unlabeled graphs from Burnside and the Euler transform.
import itertools,math,glob,os,collections
from fractions import Fraction as F
def allgraphs(n):
    def cycles(k,m):
        if k==0:
            yield ()
        for i in range(m,k+1):
            for w in cycles(k-i,i):
                yield (i,)+w
    a=0
    for c in cycles(n,1):
        # Burnside on unordered edges using actual permutations of each cycle type
        pos=0;p=[]
        for i in c:
            p.extend(range(pos+1,pos+i));p.append(pos);pos+=i
        keys=set(itertools.combinations(range(n),2))
        t=0
        while keys:
            edge=next(iter(keys));t+=1
            while edge in keys:
                keys.remove(edge);edge=tuple(sorted(p[i] for i in edge))
        a+=F(2**t,math.prod(i**b*math.factorial(b) for i,b in collections.Counter(c).items()))
    assert a.denominator==1
    return int(a)
def load(n,ext):
    files=glob.glob('data/11.*.'+ext) if n==11 else ['data/%d.%s'%(n,ext)]
    assert len(files)==(48 if n==11 else 1)
    rows=[open(f).read().split() for f in files]
    assert all(len(r)>0 for r in rows)
    return [sum(int(r[j]) for r in rows) for j in range(1,len(rows[0])-2,2)]
b=[1]+[0]*11
print('n,all,connected,regular,c2_negative,c2_zero,c2_positive,slope_negative,slope_positive,near_filter')
for n in range(1,12):
    count=allgraphs(n);c=count-b[n]
    b=[sum(b[j-i*n]*math.comb(c+i-1,i) for i in range(j//n+1)) for j in range(12)]
    assert b[n]==count
    if n<2:continue
    total,reg,neg,zero,pos,tight=load(n,'log')
    assert total==c==reg+neg+zero+pos
    m,p,f=load(n,'signlog') if n>=6 else (0,0,0)
    assert f==0 and m+p==zero+pos
    print(n,count,c,reg,neg,zero,pos,m,p,tight,sep=',')
