from pathlib import Path
import subprocess,numpy as np
from PIL import Image
d=Path("r39")
t=['wait 650', 'tap PLAY', 'turn PRESET 1', 'tap SEL','master 4096','shot white.png','tap GLO','turn K2 1','tap HOME','tap PLAY','wait 2430','shot forest.png','tap ENV','shot env34.png','tap HOME','tap PLAY','tap LFO','turn K2 -1','turn K1 -2']
for ink in range(8):
 for figure in range(19):
  t+=['wait 55',f'expect figure {figure}',f'expect ink {ink}',f'shot c{ink}-{figure}.png','turn K1 1']
 t+=['turn K2 1']
t+=['expect bpm 87','expect seed 0']
p=d/'colors.txt';p.write_text('\n'.join(t))
subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
for ink in range(8):
 for f in range(19):
  pix=np.array(Image.open(d/f'c{ink}-{f}.png').convert('RGB'),dtype=int)
  assert pix.shape==(240,240,3)
  assert (pix[32:208].max(axis=2)>60).sum()>200
  if ink:assert not np.any((pix.max(axis=2)>34)&(np.ptp(pix,axis=2)<10)),(ink,f)
print('PASS all 152 designs / colors, no visible neutral pixels in colored renders')
