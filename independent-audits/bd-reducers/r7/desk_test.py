def audit(D):
    a=[14,3461,3459,49,3496,3480,896,374,246,3136,2614,1590]
    rows=[]
    for s in sorted(range(1,4095),key=int.bit_count):
        b=[[],[]]
        for i,x in enumerate(a):
            m=s>>i&1
            for j in range(12):
                if (x>>j&1) and (s>>j&1)!=m:
                    b[m]+=[s^(1<<j)]*(6//x.bit_count())
        rows.append((s,*b))
    assert len(D)==230 and all(type(d)==int and d>0 for d in D)
    v=[0]*4096
    q=[]
    for d in list(D)+[0]:
        w=[0]*4095+[d]
        for s,l,g in rows:
            t=sum(w[i] for i in l)+sum(v[i] for i in g)-len(g)*v[s]
            w[s],rem=divmod(t,len(l))
            assert rem==0 and 0<=w[s]<=d
        v=w
        q.append(sum(v[1<<i] for i in range(12)))
    assert not any(v) and q.pop()==0
    h=[0]*241
    for i,d in enumerate(D):
        h[i+11]+=12*d
        for j in range(12):h[i+j]-=q[i]
    assert not any(h[:11])
    p=[]
    for k in range(240,12,-1):
        z=h[k]
        p.append(z)
        h[k-1]+=2*z
        h[k-2]-=z
    assert h[11:13]==p[:2]==[0,0] and len(p)==228 and min(p[2:])>0
    return q,p[2:][::-1]
