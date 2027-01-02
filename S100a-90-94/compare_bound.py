"""Compare the footprint and H-first logs under their common 51+ necessary filters."""
from pathlib import Path
import sys
assert __debug__
p=Path(__file__).resolve().parent
f=(p/'fifty.cpp').read_text()
k=(p/'compact.cpp').read_text()
assert k.startswith(f.split('// Independent H-first verifier')[0])
word=(p/'word.txt').read_text().strip()
assert word in k
for file in ['labels.hpp','four.cpp','corners/word.txt','fixed/word.txt','component/groups.py']:
    assert word in (p/file).read_text()
def parse(file):
    lines=Path(file).read_text().splitlines()
    assert lines[-1]=='PASS no 51+ retained assignment through dimension sum 18, nodes 272016'
    rows=[tuple(map(int,l.split())) for l in lines if l.startswith('64 ')]
    assert len(rows)==9
    return {(w,h):(valid,disjoint) for n,w,h,m,valid,disjoint in rows}
a,b=(sys.argv[1:] if len(sys.argv)>1 else (p/'records/compact.log',p/'records/fifty.log'))
x,y=parse(a),parse(b)
assert x==y and set(x)=={(w,h) for w in range(1,10) for h in range(w,19-w) if w*h>=64}
print('PASS geometry comparisons',len(x),'placements',sum(a for a,b in x.values()),'no forced clash',sum(b for a,b in x.values()))
