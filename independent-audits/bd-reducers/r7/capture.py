"""Run separately from the timed test, retaining coefficients for comparison."""
from pathlib import Path
import runpy,json
src=runpy.run_path('r7/input/run.py')
captured={}
def intercept(vals):
    d,q,p=src['certificate'](vals)
    captured.update(D=d,Q=q,P=p,points=[[a,b,x,y] for (a,b),(x,y) in vals.items()])
    return d,q,p
f=src['run']
src=src.copy()
f.__globals__['certificate']=intercept
f()
assert captured['P'][-2:]==[0,0]
captured['P']=captured['P'][:-2]
captured['states']=[src['index'][src['key'](x)] for x in range(4096)]
captured['edges']=sorted(sorted(x) for x in src['EDGES'])
Path('r7/captured.json').write_text(json.dumps(captured))
