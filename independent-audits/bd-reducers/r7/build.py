"""Recover D through the characteristic polynomial of a matrix over prime fields.
No submitted code, determinant samples, reciprocity or reciprocal-fitness relation.
Run from the directory containing r7/ with plain Python and NumPy.
"""
from graph import quotient
from math import prod,isqrt
import numpy as np
import json
from pathlib import Path

def primes():
    # Trial division is cheap and sufficient at this scale.
    p=2**29-1
    while p>2**28:
        if all(p%k for k in range(3,isqrt(p)+1,2)):yield p
        p-=2

def charpoly(A,p):
    """Descending coefficients of det(xI-A) by similarity and leading minors."""
    n=len(A)
    for j in range(n-2):
        i=j+1; nz=np.flatnonzero(A[i:,j])
        if not len(nz):continue
        k=i+int(nz[0])
        if k!=i:
            A[[i,k]]=A[[k,i]]
            A[:,[i,k]]=A[:,[k,i]]
        v=A[i+1:,j]*pow(int(A[i,j]),-1,p)%p
        # Left multiplication with a unit triangular matrix, then its inverse on the right.
        A[i+1:,j:]=(A[i+1:,j:]-v[:,None]*A[i,j:])%p
        A[:,i]=(A[:,i]+((A[:,i+1:]*v)%p).sum(axis=1))%p
    assert not np.tril(A,-2).any()
    # Ascending coefficients of each leading minor of xI-A.
    C=np.zeros((n+1,n+1),dtype=np.int64);C[0,0]=1
    for j in range(n):
        C[j+1,1:j+2]=C[j,:j+1]
        w=np.empty(j+1,dtype=np.int64);s=1
        for i in range(j,-1,-1):
            w[i]=s*int(A[i,j])%p
            if i:s=s*int(A[i,i-1])%p
        C[j+1,:j+1]=(C[j+1,:j+1]-((C[:j+1,:j+1]*w[:,None])%p).sum(axis=0))%p
    return C[n,::-1]

def build():
    classes,rows,history,factors=quotient()
    print('partition',history,'row gcd distribution',factors,flush=True)
    n=len(rows);assert n==229
    # M(r) = R + r U. R is invertible lower triangular.
    R=np.zeros((n,n),dtype=np.int64);U=np.zeros_like(R)
    for i,row in enumerate(rows):
        for X,v in zip((R,U),row):
            X[i,i]=sum(v.values())
            for j,w in v.items():
                if 1<=j<=n:X[i,j-1]=-w
    detR=prod(map(int,R.diagonal()))
    assert not np.triu(R,1).any() and detR>0
    # Determinant expansion and triangle inequality bound the coefficient one-norm.
    bound=prod(map(int,(abs(R)+abs(U)).sum(axis=1)))
    print('bound bits',bound.bit_length(),flush=True)
    xs=[0]*(n+1);modulus=1;ps=[]
    for p in primes():
        assert detR%p
        B=-U.copy()
        for i in range(n):
            for j in np.flatnonzero(R[i,:i]):B[i]-=R[i,j]*B[j]
            B[i]=((B[i]%p)*pow(int(R[i,i]),-1,p))%p
        assert not ((R@B+U)%p).any()
        # det(R+rU) = det(R) r^n det((1/r) I - B).
        residue=charpoly(B,p)*(detR%p)%p
        inv=pow(modulus,-1,p)
        xs=[x+modulus*((int(y)-x)*inv%p) for x,y in zip(xs,residue)]
        modulus*=p;ps.append(p)
        if modulus>2*bound:break
    assert modulus>2*bound
    D=[x if x<=modulus//2 else x-modulus for x in xs]
    assert D[0]==detR and sum(map(abs,D))<=bound
    print('primes',len(ps),'CRT bits',modulus.bit_length(),'D length',len(D),'max bits',max(map(int.bit_length,D)))
    Path('r7/D.json').write_text(json.dumps(D)+'\n')
    Path('r7/fields.json').write_text(json.dumps(dict(primes=ps,bound=bound,modulus=modulus))+'\n')
if __name__=='__main__':build()
