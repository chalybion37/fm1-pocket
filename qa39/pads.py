from pathlib import Path
import subprocess,wave,numpy as np
d=Path('r39')
def run(name,seq):
 p=d/(name+'.txt');p.write_text('\n'.join(['wait 650','master 4096','expect pads 0']+seq)+'\n')
 subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
w=[0,2,4,6,7,9,11,12,14,16,18,19,21,23,24,26]
b=[1,3,5,8,10,13,15,17,20,22,25]
for j,k in enumerate([-1]+w+b):
 seq=['wait 3020','wav key40.wav']
 if k>=0:seq+=[f'key {k} down']
 else:seq+=["key 0 up"]
 seq+=['wait 120',f'expect heldfx {0 if k<0 else 1<<((j+10)%27)}','wait 2800']
 if k>=0:seq+=[f'key {k} up']
 else:seq+=["key 0 up"]
 seq+=['wait 2200','expect heldfx 0','expect playing 1','expect bpm 82','expect store_writes 0','wavstop']
 run('pad'+str(j),seq)
 with wave.open(str(d/'key40.wav')) as f:x=np.frombuffer(f.readframes(f.getnframes()),'<i2').astype(float)
 if k<0:ref=x
 else:
  assert x.size==ref.size
  delta=np.abs(x-ref)
  print('PAD',k,'changed',np.count_nonzero(delta),'peak',abs(x).max(),'tail',delta[-44100:].max(),flush=True)
  assert delta.max()>50 and abs(x[-44100:]).max()>50,k
  assert delta[-44100:].max()==0,k
run('mode40',['wait 2600','shot fxhome.png','key 0 down','key 10 down','key 11 down','wait 200','expect heldfx 133136','shot stack.png','tap OCT-','expect pads 1','expect heldfx 16','key 10 up','tap OCT+','expect heldfx 0','key 0 up','key 11 up','tap OCT-','shot drums.png','key 0 down','wait 50','expect heldfx 0','key 0 up','tap OCT+','key 26 down','wait 60','expect heldfx 67108864','tap GLO','expect heldfx 0','tap HOME','expect heldfx 0','key 26 up','key 26 down','wait 40','tap PLAY','expect heldfx 0','tap PLAY','expect heldfx 0','key 26 up','tap OCT-','reboot','wait 650','expect pads 0','expect heldfx 0','expect store_writes 0'])
print('PASS all 27 key renders, dry recovery, stacking, page changes, transport and boot')
run('call40',['tap OCT-','turn K4 1','expect reply 2','tap OCT+','key 0 down','wait 80','key 0 up','expect calls 0','tap OCT-','key 0 down','wait 70','key 0 up','expect calls 1','wait 2400','expect answers 1','key 18 down','wait 40','key 18 up','expect queuedhats 0','expect calls 4','tap ARP','expect queuedhats 1','tap ARP','tap OCT+','key 18 down','wait 60','expect queuedhats 0','expect heldfx 2097152','key 18 up'])
run('demo40',['wait 2280','wav pocket40.wav','wait 2920','key 18 down','wait 1450','key 10 down','wait 1450','key 10 up','key 18 up','wait 1460','key 11 down','wait 1460','key 12 down','wait 1450','key 11 up','key 12 up','key 2 down','wait 720','key 2 up','key 4 down','wait 720','key 4 up','key 26 down','wait 2920','key 26 up','key 23 down','wait 1450','key 23 up','key 24 down','wait 1460','key 24 up','wait 2950','wavstop','expect heldfx 0','expect store_writes 0'])
print("PASS Reply isolation, echo response and hats routing")
