"""Two rotations of the six-step obstruction. Labels shown are checked in pattern.py."""
from pathlib import Path
s=['<svg xmlns="http://www.w3.org/2000/svg" width="1060" height="626" viewBox="0 0 1060 626" role="img" aria-label="The six steps between H10 and H16 must cross above the neighbors of H97. The only feasible first step already holds another H.">']
def rect(x,y,w,h,bg,edge='none',r=0):
    s.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" fill="{bg}" stroke="{edge}" rx="{r}"/>')
def line(a,b,color,width=2,dash='none'):
    s.append(f'<line x1="{a[0]}" y1="{a[1]}" x2="{b[0]}" y2="{b[1]}" stroke="{color}" stroke-width="{width}" stroke-dasharray="{dash}" stroke-linecap="round"/>')
def dot(a,r,color):
    s.append(f'<circle cx="{a[0]}" cy="{a[1]}" r="{r}" fill="{color}"/>')
def text(x,y,z,size=17,bold=400,color='#17384b',anchor='middle'):
    s.append(f'<text x="{x}" y="{y}" font-size="{size}" font-family="DejaVu Sans" font-weight="{bold}" fill="{color}" text-anchor="{anchor}">{z}</text>')
rect(0,0,1060,626,'#f3f6f8')
text(530,44,'Six steps past H97',31,700)
text(530,77,'The shortest possible crossing needs three horizontal and three vertical steps.',19)
teal='#007569';red='#b63825';navy='#25465a';gold='#ebd4a3'
for side,(start,stop,wall) in enumerate([(16,10,17),(10,16,21)]):
    mid=273+514*side
    rect(mid-243,103,486,425,'white','#c9d6df',14)
    text(mid,137,f'H{start} to H{stop}',22,700)
    def p(x,y):return (mid+34+66*x,326-66*y)
    for x in range(-3,3):line(p(x,-2),p(x,2),'#dce5ea')
    for y in range(-2,3):line(p(-3,y),p(2,y),'#dce5ea')
    for x in range(-3,3):
        for y in range(-2,3):dot(p(x,y),3,'#97acb9')
    for y in [-1,0,1]:line(p(0,y),p(0,y+1),'#8197a3',3)
    for a,b in [((1,0),(1,2)),((1,2),(-2,2)),((-2,2),(-2,1))]:
        line(p(*a),p(*b),'#417c85',4,'7 8')
    for x,y,n,c in [(0,0,97,navy),(0,1,100,navy),(1,0,start,teal),(-2,1,stop,teal),(1,1,wall,red),(-1,0,'P',gold),(0,-1,'P',gold)]:
        a=p(x,y);dot(a,22,c)
        text(a[0],a[1]+6,n,17,700,navy if c==gold else 'white')
    text(mid,171,'Only crossing within six steps',15,600,'#417c85')
    text(mid,502,f'The required first step lands on H{wall}.',17,700,red)
for x,c,caption in [(58,teal,'Endpoints'),(248,red,'Blocked first step'),(486,navy,'Other H'),(636,gold,'Reserved for P96 and P98')]:
    dot((x,559),9,c)
    text(x+17,565,caption,17,400,navy,'start')
text(530,602,'Only relevant sites are shown. The dashed route is forced up to the last left and downward steps.',16,400,navy)
Path('detour.svg').write_text('\n'.join(s+['</svg>','']))
