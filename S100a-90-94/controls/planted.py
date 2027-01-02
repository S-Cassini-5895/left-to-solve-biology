"""Replay generated walks and require the solver to retain their actual positions."""
import sys, subprocess
from pathlib import Path
assert __debug__
w,ph=map(int,sys.argv[1:3])
h=18-w
word=Path('word.txt').read_text().strip()
H={i for i,c in enumerate(word) if c=='H'}
keep=[i for i in range(100) if {i-1,i,i+1}&H]
assert len(keep)==77
def norm(a,b):return abs(a[0]-b[0])+abs(a[1]-b[1])
moves=dict(R=(1,0),L=(-1,0),U=(0,1),D=(0,-1))
required=set()
for line in Path(f'positive{w}{ph}.txt').read_text().splitlines():
 score,x,y,s,*row=line.split()
 t=[(int(x),int(y))]
 for c in s:
    x,y=t[-1]
    dx,dy=moves[c];t.append((x+dx,y+dy))
 assert len(t)==len(set(t))==100 and (sum(t[0])+ph)%2==0
 assert int(score)==sum(j+1<i and norm(t[i],t[j])==1 for i in H for j in H)
 for r in range(8 if w==9 else 4):
    if w==8 and r in (1,2):continue
    u=[(w-1-x if r&1 else x,h-1-y if r&2 else y) for x,y in (t if r<4 else [(b,a) for a,b in t])]
    sites={u[i] for i in H}
    assert min(x for x,y in sites)==min(y for x,y in sites)==0
    assert max(x for x,y in sites)==w-1 and max(y for x,y in sites)==h-1
    b=tuple(sum(1<<x for x,y in sites if y==k) for k in range(h))
    if r==0:assert b==tuple(map(int,row))
    required.add((b,tuple((w+2)*(u[i][1]+1)+u[i][0]+1 for i in keep)))
boards={b for b,c in required}
out=subprocess.check_output([sys.argv[3],'word.txt' ],input=''.join(' '.join(map(str,row))+'\n' for row in sorted(boards)).encode()).decode()
emitted=set()
for l in out.splitlines():
 if not l.startswith('leaf '):continue
 a,c=l.split('|')
 emitted.add((tuple(map(int,a.split()[1:])),tuple(map(int,c.split()))))
assert required<=emitted and len(required)==(32 if w==8 else 128)
print('PASS',w,h,'phase',ph,'positive walks and images',len(required),'layouts',len(boards),'exact retained paths matched',len(required&emitted))
