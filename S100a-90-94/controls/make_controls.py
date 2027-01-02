from random import Random
import sys
w,phase=map(int,sys.argv[1:]);h=18-w; assert w in (8,9) and phase in (0,1)
rng=Random(640)
s=open('word.txt').read().strip()
r=''.join('Q' if j and j+1<len(s) and s[j-1:j+2]=='HPH' else t for j,t in enumerate(s))
lab=[i for i,t in enumerate(r) if t!='P']
gaps=sorted([(i,j) for i,j in zip(lab,lab[1:])if j>i+1],key=lambda p:p[1]-p[0])+[(6,-1)]
full=[]
constraint=[]
holes=[]
for j,i in enumerate(lab):
    if j:
        gap=i-lab[j-1]-1
        if gap:
            a=len(full)-1
            if gap%2:holes.append(len(full));full.append('X')
            constraint.append((a,len(full),gap))
    full.append(r[i])
v=[(x if y%2==0 else w-1-x,y) for y in range(h) for x in range(w)]
def ns(uv):
 x,y=uv
 return {(x+1,y),(x-1,y),(x,y+1),(x,y-1)}
N={u:ns(u) for u in v}
board=set(v)
ext={u:N[u]-board for u in v}
def backbite():
 global v
 if rng.randrange(2):v.reverse()
 c=rng.choice(sorted(N[v[0]]&board-{v[1]}))
 j=v.index(c)
 v[:j]=v[:j][::-1]
def eligible(v):
 U={v[i] for i in holes}|(board-set(v[:66]))
 def exits(i):return ext[v[i]]|(N[v[i]]&U)
 if not exits(0):return False
 for i,k,gap in constraint:
    if not any(a!=b and abs(a[0]-b[0])+abs(a[1]-b[1])<gap for a in exits(i) for b in exits(k)):return False
 return True
def dist(a,b):
 return abs(a[0]-b[0])+abs(a[1]-b[1])
def gap(i,end,stage):
 if i==end-1 or (end<0 and i==0):
  if end>=0 and dist(pos[i],pos[end])!=1:return False
  if stage==len(gaps)-1:return True
  return gap(*gaps[stage+1],stage+1)
 j=i+1 if end>=0 else i-1
 x,y=pos[i]
 for a in ((x+1,y),(x,y+1),(x-1,y),(x,y-1)):
    if a in occupied or (end>=0 and dist(a,pos[end])>end-j):continue
    occupied.add(a);pos[j]=a
    if gap(j,end,stage):return True
    occupied.remove(a)
 return False
records=set()
for trial in range(2000000):
 backbite()
 offset=trial%(len(v)-65)
 ps=v[offset:offset+66]
 if sum(ps[0])%2!=phase:
    if w==9:continue
    ps=[(w-1-x,y)for x,y in ps]
 if not eligible(ps):continue
 pts=[t for k,t in enumerate(ps[:66]) if k not in holes]
 pos=[None]*len(s)
 for i,p in zip(lab,pts):pos[i]=p
 occupied=set(pts)
 if not gap(*gaps[0],0):continue
 assert len(set(pos))==len(pos)==100 and all(dist(a,b)==1 for a,b in zip(pos,pos[1:]))
 score=sum(dist(a,b)==1 and s[i]==s[j]=='H' for i,a in enumerate(pos)for j,b in enumerate(pos[:i-1])if i>1)
 if not all({p[k] for p,z in zip(pos,s)if z=='H'}==set(range(length)) for k,length in enumerate((w,h))):continue
 rows=tuple(sum(1<<x for (x,r),a in zip(pos,s) if r==y and a=='H') for y in range(h))
 if rows in records:continue
 print(score,*pos[0],''.join('R' if x<X else 'L' if x>X else 'U' if y<Y else 'D' for (x,y),(X,Y) in zip(pos,pos[1:])),*rows,flush=True)
 records.add(rows)
 if len(records)==16:break
assert len(records)==16
