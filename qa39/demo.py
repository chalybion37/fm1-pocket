from pathlib import Path
import wave,subprocess,numpy as np
d=Path('r39')
out=[]
for kit in range(6):
 t=['wait 650', 'tap PLAY', 'turn PRESET 1', 'tap SEL','master 4096','turn PRESET 5','tap SEL','expect style 25','turn K1 4','expect bpm 96','tap EDIT','turn K1 2','tap HOME']
 if kit:t+=[f'turn SELECT {kit} 1']
 t+=['wait 100',f'expect kitid {kit}',f'shot kit{kit}.png',f'wav kit{kit}.wav','tap PLAY','wait 5000','wavstop']
 p=d/'drums.txt';p.write_text('\n'.join(t)+'\n')
 subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
 with wave.open(str(d/f'kit{kit}.wav')) as f:
  x=np.frombuffer(f.readframes(f.getnframes()),'<i2').reshape(-1,2)[:220500].copy()
  assert np.any(x) and all(not np.array_equal(x,z) for z in out)
  x[-441:]=(x[-441:]*np.linspace(1,0,441)[:,None]).astype('<i2');out.append(x)
with wave.open(str(d/'demo.wav'),'wb') as w:
 w.setparams((2,2,44100,0,'NONE',''));w.writeframes(np.concatenate(out).tobytes())
print('PASS six different two-bar renders, peak',abs(np.concatenate(out)).max())
