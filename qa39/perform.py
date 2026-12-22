from pathlib import Path
import subprocess,wave,numpy as np
d=Path('r39')
t=['wait 650', 'tap PLAY', 'turn PRESET 1', 'tap SEL','master 4096','tap FX','tap OCT+','turn K1 70 1','turn K2 10','turn K3 32 1','expect room 32','shot comp.png','tap ENV','tap OCT+','turn K1 32 1','turn K2 -20','turn K3 36 1','turn K4 -35 1','expect release 36','shot adsr.png','tap HOME','tap SAVE','reboot', 'wait 650', 'tap PLAY', 'tap GLO', 'tap OCT+', 'tap HOME','expect room 32','expect release 36','tap PLAY','wait 1500','shot live.png','wav holds.wav']
for i,key in enumerate([1,3,5,8,10,13,15,17]):
 t+=[f'key {key} down','wait 60',f'expect heldfx {1<<i}','wait 3300' if i==0 else 'wait 800',f'key {key} up','wait 100','expect heldfx 0']
t+=['wavstop','expect playing 1','tap PLAY','expect store_writes 1']
p=d/'holds.txt';p.write_text('\n'.join(t)+'\n')
subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
with wave.open(str(d/'holds.wav')) as f:
 x=np.frombuffer(f.readframes(f.getnframes()),'<i2')[::2].astype(float)
 assert abs(x).max()>100 and abs(x[int(3.05*44100):int(3.25*44100)]).max()<3 and abs(x[-18000:-9000]).max()<3
print('PASS reverb, ADSR recall, eight black keys, muffle silence, cut silence')
