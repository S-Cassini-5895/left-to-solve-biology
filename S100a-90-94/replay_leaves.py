"""All symmetry images of the exceptional boards, with an independent label DFS."""
from close import *
import subprocess
def images(w,r,path):
    h=18-w
    for k in (range(8) if w==9 else (0,3) if w==8 else range(4)):
        def f(x,y):
            if k&4:x,y=y,x
            return (w-1-x if k&1 else x,h-1-y if k&2 else y)
        sites={f(x,y) for y,row in enumerate(r) for x in range(w) if row>>x&1}
        v=tuple(sum(1<<x for x,y in sites if y==j) for j in range(h))
        P=[f(t%(w+2)-1,t//(w+2)-1) for t in path]
        yield v,tuple((y+1)*(w+2)+(x+1) for x,y in P)
def check(w,p,filename):
    leaves=scan(filename)
    expected=set()
    for r,u in leaves:
        for rr,v in images(w,r,u):
            cells,score=decode(w,p,rr,v)
            assert blocked(cells)
            expected.add((rr,v))
    boards=sorted({r for r,u in expected})
    data=''.join(' '.join(map(str,r))+'\n' for r in boards)
    for name,command in [('reference',[sys.argv[1],'word.txt',str(w),str(p)]),('production',['./probe'+str(w)+str(p),'word.txt'])]:
        if w==7 and name=='production':continue
        r=subprocess.run(command,input=data,capture_output=True,text=True,check=True)
        actual=set()
        for line in r.stdout.splitlines():
            if line.startswith('leaf '):
                a,b=line.split('|')
                record=tuple(map(int,a.split()[1:])),tuple(map(int,b.split()))
                assert record not in actual
                actual.add(record)
        assert expected==actual,(w,p,name,len(expected-actual),len(actual-expected))
        print('PASS',name,w,18-w,'phase',p,'layouts',len(boards),'assignments',len(actual))
for spec in [(7,1,'round93.log'),(8,0,'eight.log'),(9,0,'nine0.log'),(9,1,'nine1.log')]:
    check(*spec)
