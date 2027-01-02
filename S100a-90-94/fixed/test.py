"""Positive check against known full walks, ignoring their score.
Keep only the branch consistent with each target and require its exact leaf."""
from pathlib import Path
import subprocess,tempfile,sys,collections
assert __debug__
here=Path(__file__).resolve().parent
word=(here/'word.txt').read_text().strip()
H={i for i,t in enumerate(word) if t=='H'}
Q={i for i,t in enumerate(word) if word[i-1:i+2]=='HPH'}
R=[i for i in range(len(word)) if H&{i-1,i,i+1}]
assert len(H)==55 and len(Q)==9 and len(R)==77
samples=[]
summary=collections.Counter()
for moves in (here/'walks.txt').read_text().splitlines():
 t=[(0,0)]
 for z in moves:
  x,y=t[-1]
  t.append((x+(z=='R')-(z=='L'),y+(z=='U')-(z=='D')))
 assert len(t)==len(set(t))==100
 xs,ys=zip(*(t[i] for i in H)); X=min(xs);Y=min(ys)
 w=max(xs)-X+1;h=max(ys)-Y+1
 u=[(x-X,y-Y) for x,y in t]
 if w>h:
  u=[(y,x) for x,y in u]
  w,h=h,w
 assert w+h<=18 and w*h>=64
 for k in range(8 if w==h else 4):
  v=u if k<4 else [(y,x) for x,y in u]
  v=[(w-1-x if k&1 else x,h-1-y if k&2 else y) for x,y in v]
  a=sum(v[0])%2
  assert all(-1<=v[i][0]<=w and -1<=v[i][1]<=h for i in R)
  code=lambda i:(v[i][1]+1)*(w+2)+v[i][0]+1
  samples.append(' '.join(map(str,[w,h,a,*[code(i) for i in sorted(H)],*[code(i) for i in sorted(Q)],*[code(i) for i in R]])))
  summary[w,h,a]+=1
s=Path(sys.argv[1]).read_text()
s=s[:s.index('// Independent H-first verifier')]
def edit(old,new):
 global s
 assert s.count(old)==1,old
 s=s.replace(old,new)
edit('long nodes;', 'long nodes;Sites target;int success;')
edit('Mask choices=d[j];','Mask choices=d[j]&target[j];')
edit('cerr<<"UNRESOLVED retained assignment"<<endl;\n    exit(2);','assert(d==target);success++;')
s+="""
int main(){
 int W,Ht,phase;
 int total=0;
 while(cin>>W>>Ht>>phase){
    labels::setup(W,Ht,phase);
    labels::Mask h=0,q=0;
    int t;
    for(int i=0;i<55;i++){cin>>t;h|=labels::bit(t);}
    for(int i=0;i<9;i++){cin>>t;q|=labels::bit(t);}
    for(auto &v:labels::target){cin>>t;v=labels::bit(t);}
    assert(cin);
    labels::success=0;
    labels::test(h,q);
    assert(labels::success==1);
    ++total;
 }
 cout<<total<<" "<<labels::nodes<<endl;
}
"""
with tempfile.TemporaryDirectory() as td:
 src=Path(td)/'probe.cpp'
 exe=Path(td)/'probe'
 src.write_text(s)
 subprocess.run(['g++','-O1','-std=c++20','-fsanitize=undefined','-fno-sanitize-recover=all','-D_GLIBCXX_ASSERTIONS',str(src),'-o',str(exe)],check=True)
 result=subprocess.check_output([str(exe)],input='\n'.join(samples)+'\n',text=True)
 n,nodes=map(int,result.split())
 assert n==len(samples)>0
 for k in sorted(summary):print(*k,summary[k])
 print('PASS exact placements',n,'nodes',nodes)
