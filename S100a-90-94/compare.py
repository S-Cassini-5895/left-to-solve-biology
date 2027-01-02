"""Compare all 48 residual H,Q records in both independently structured searches."""
from pathlib import Path
import subprocess as sp,sys
from tempfile import TemporaryDirectory
assert __debug__
src=Path(sys.argv[1])
hist={}
for engine in ('from_k','from_h'):
    text=(src/(engine+'.cpp')).read_text()
    assert text.count('valid++;')==1
    if engine=='from_k':
        extra='''unsigned long long hb=0,qb=0;
        for(int j=0;j<8;j++) {hb|=(unsigned long long)((Hs>>(10*j))&255)<<(8*j); qb|=(unsigned long long)((Q>>(10*j))&255)<<(8*j);}
        std::cerr<<int(!(parity&1))<<" "<<hb<<" "<<qb<<std::endl;'''
    else:
        extra='''unsigned long long hb=0,qb=0;
        for(int j=0;j<8;j++) hb|=(unsigned long long)(rows[j])<<(8*j);
        for(int j=0;j<9;j++) qb|=1ULL<<(8*chosen[j].y+chosen[j].x);
        fprintf(stderr,"%d %llu %llu\\n",phase,hb,qb);'''
    text=text.replace('valid++;','valid++;\n'+extra).replace('if(W*H>=N)','if(N==62&&W==8&&H==8)')
    with TemporaryDirectory() as td:
        p=Path(td)
        srcfile=p/'test.cpp'
        srcfile.write_text(text)
        sp.run(['g++','-std=c++20','-O3','-march=native',str(srcfile),'-o',str(p/'test')],check=True)
        z=sp.run([str(p/'test')],check=True,capture_output=True,text=True)
        rows=[tuple(map(int,x.split())) for x in z.stderr.splitlines()]
        assert len(rows)==len(set(rows))==48
        hist[engine]=set(rows)
assert hist['from_k']==hist['from_h']
def near(n):return {j for j in range(64) if abs(n//8-j//8)+abs(n%8-j%8)==1}
for p,h,q in hist['from_k']:
    H={a for a in range(64) if h>>a&1}
    Q={a for a in range(64) if q>>a&1}
    assert len(H)==53 and len(Q)==9 and H.isdisjoint(Q)
    assert all(len(near(i)&H)>=2 for i in Q)
    pairs=[near(i)&H for i in Q if len(near(i)&H)==2]
    assert len(set().union(*pairs))<2*len(pairs)
print("PASS all 48 residual (phase,H,Q) records identical and every record has overlapping forced flanks.")
