"""Small public pinned inputs. All downloads are checked before installation."""
from pathlib import Path
import json,hashlib,urllib.request,base64,time,sys
repo='vick33/left-to-solve-biology'
sha='43293967412037571dac63e1e93cca31fd6a5ef6'
problem='bd-reducers-of-fixation-exist'
def fetch(manifest,slug,ref,translate):
    for line in Path(manifest).read_text().splitlines():
        expected,dest=line.split()
        path=Path(dest)
        if path.exists():
            if hashlib.sha256(path.read_bytes()).hexdigest()==expected:continue
            raise ValueError(f'Local file mismatch: {dest}')
        name=translate(path)
        urls=[f'https://raw.githubusercontent.com/{slug}/{ref}/{name}',f'https://api.github.com/repos/{slug}/contents/{name}?ref={ref}']
        for i,url in enumerate(urls):
            try:
                with urllib.request.urlopen(url,timeout=30) as f: b=f.read()
                if i:b=base64.b64decode(json.loads(b)['content'])
                if hashlib.sha256(b).hexdigest()!=expected:raise ValueError('checksum mismatch')
                path.parent.mkdir(parents=True,exist_ok=True)
                path.write_bytes(b)
                print('verified',dest,flush=True)
                break
            except Exception as e: print(name,str(e),file=sys.stderr)
        else: raise RuntimeError(f'No verified copy of {name}. Check the upstream version.')
if '--client' in sys.argv:
    fetch('client.sha256','lefttosolve-bio/left-to-solve-biology','main',lambda p:str(p.relative_to('client')))
else:
    fetch('input.sha256',repo,sha,lambda p:f'evidence/{problem}/vick33-1/{p.name}')
