from pathlib import Path
import wave,subprocess,numpy as np
d=Path('r39')
def run(name,t):
 p=d/(name+'.txt');p.write_text('wait 650\ntap PLAY\nturn PRESET 1\ntap SEL\nmaster 4096\n'+'\n'.join(t)+'\n')
 subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
run('confirm',['turn PRESET -7','tap SEL','expect style 4','expect bpm 174','tap PLAY','turn PRESET 7','wait 1800','shot browse.png','expect style 4','tap SEL','shot queued.png','wait 1800','expect style 23','expect engine 4','expect bpm 174','tap PLAY','turn PRESET -7','tap SEL','turn PRESET 7','tap SEL','expect bpm 87','expect style 23'])
run('cancel',['tap PLAY','turn PRESET 5','tap SEL','tap HOME','wait 3300','expect style 23','expect bpm 87'])
t=[]
for i in range(6):
 t+=(['turn SELECT 1'] if i else [])+[f'expect kitid {i}','tap SAVE','reboot', 'wait 650', 'tap PLAY', 'tap GLO', 'tap OCT+', 'tap HOME',f'expect kitid {i}','expect style 23']
run('recall',t)
for key in [-1,20,22,25]:
 t=['turn K1 33 1','tap PLAY','wait 1950',f'wav fx{key}.wav']
 if key>=0:t+=[f'key {key} down','wait 100',f'expect heldfx {1<<[1,3,5,8,10,13,15,17,20,22,25].index(key)}','wait 900',f'key {key} up']
 else:t+=['wait 1000']
 t+=['wait 1000','expect heldfx 0','wavstop','expect playing 1','expect bars 3']
 run('key'+str(key),t)
 with wave.open(str(d/f'fx{key}.wav')) as f:x=np.frombuffer(f.readframes(f.getnframes()),'<i2')[::2].astype(float)
 if key<0:ref=x
 else:
  assert np.any(x[:44100]!=ref[:44100]) and np.any(x[60000:])
  if key==22:assert abs(x[30000:42000]).max()==0
  if key!=25:assert np.array_equal(ref[55000:83000],x[55000:83000])
print('PASS preview, confirmation, kit recall, reverse, brake, roll and release')
