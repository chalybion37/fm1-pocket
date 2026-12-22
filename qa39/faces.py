"""Check the rendered pixels of both faces at both native sizes."""
from pathlib import Path
from PIL import Image
import numpy as np
seen=set()
for i in range(56):
    a=np.asarray(Image.open(Path('r39')/f'sky{i:03d}.png').convert('RGB'))
    mask=(a==[0,16,57]).all(2)
    scale=2 if mask[130:].any() else 1
    split=120 if scale==2 else 181
    for half in (mask[:,:split],mask[:,split:]):
        y,x=np.where(half)
        assert len(x)==6*scale**2
        assert np.ptp(x)==9*scale-1
        assert (x<x.mean()).sum()==3*scale**2
        center=int(x.mean())+(split if np.shares_memory(half,mask[:,split:]) else 0)
        # The stem must run through the rim to the shaded arch.
        rim=y.max()+1-2*scale
        join=a[rim-6*scale:rim,center-1:center+2]
        assert (join[:,:,0]>=110).all() and (join[:,:,2]>=240).all(),i
        for dy in [2,3]:
            row=a[y.max()+dy*scale,center-3*scale:center+3*scale]
            assert (row==[41,56,115]).all(1).sum()==(3*scale if dy==3 else 0),i
        seen.add((scale,int(np.ptp(y))+1))
assert seen=={(1,1),(1,2),(2,2),(2,4)}
print("PASS 112 faces, two eye shapes and separated smiles at both scales")
