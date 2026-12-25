from desk_test import audit
from pathlib import Path
import csv,json
q,p=audit(json.loads(Path('r7/D.json').read_text()))
c=list(csv.DictReader(Path('r7/coefficients.csv').open()))
assert q==[int(x['Q'])for x in c] and p+[0,0,0,0]==[int(x['P'])for x in c]
print('Desk proof routine matched all Q and P coefficients')
