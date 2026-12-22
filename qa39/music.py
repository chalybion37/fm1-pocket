# SPDX-License-Identifier: MPL-2.0
from pathlib import Path
import subprocess,wave,numpy as np
out=Path('r39');out.mkdir(exist_ok=True)
def run(name,cmd):
    f=out/(name+'.txt'); f.write_text('wait 650\ntap PLAY\nturn PRESET 1\ntap SEL\nmaster 4096\n'+cmd+'\n')
    subprocess.run(['pocket39/build/host/pocket39_host',str(f),str(out)],check=True)
run('shaolin','''turn PRESET 5
tap SEL
expect style 25
expect bpm 92
tap GLO
turn K3 6
turn K4 1
tap HOME
turn K3 2
shot shaolin.png
wav shaolin.wav
tap PLAY
wait 10280
turn SELECT 1
expect style 25
expect kitid 1
wait 10400
wavstop
expect style 25
tap PLAY
tap SAVE
reboot
wait 650
tap PLAY
tap GLO
tap OCT+
tap HOME
expect style 25
expect kitid 1
expect root 6''')
run('mycelium','''turn K3 2
tap PLAY
wait 3600000
expect style 23
expect flow 2
expect playing 1
expect store_writes 0''')
order=[0,25,8,9,10,11,17,18,12,13,14,15,16,1,3,4,5,2,6,19,21,22,23,24,20,7]
s='turn K1 103 1\nturn K3 2\nturn K4 3\ntap GLO\nturn K3 5\nturn K4 1\ntap HOME\ntap FX\nturn K1 -40\nturn K2 25\nturn K3 79\ntap HOME\ntap PLAY\ntap LFO\n'
for i in range(26):
 s+=f'turn PRESET 1\ntap SEL\nturn SELECT {1 if i%2==0 else -1}\ntap OCT+\nwait 1450\nexpect style {order[(23+i)%26]}\nexpect iris 1\nexpect bpm 190\n'
run('all',s+'wait 600000\nexpect playing 1\nexpect style 23\nexpect store_writes 0')
for kit in range(6):
 for lane in [0,7,3]:
  steps=['tap GLO','turn K4 1','tap HOME']
  if kit:steps+=[f"turn SELECT {kit} 1"]
  steps+=['tap SEQ']
  if lane:steps+=[f'turn K1 {lane}']
  steps+=['key 0 down','wait 30','key 0 up']
  for k in range(12):
   steps+=['tap GLO','turn K3 1','tap HOME','tap SEQ',f'wav tone{k}.wav','tap PLAY','wait 500','wavstop','tap PLAY']
  run('pitch','\n'.join(steps))
  errors=[]
  for k in range(12):
   with wave.open(str(out/f'tone{k}.wav')) as w:
    x=np.frombuffer(w.readframes(w.getnframes()),'<i2')[::w.getnchannels()]
   start=np.argmax(abs(x)>8)
   y=x[start+int(44100*(.02 if lane==3 else .105)):start+int(44100*(.125 if lane==3 else .24))]
   p=abs(np.fft.rfft(y*np.hanning(len(y)),441000))
   hz=(np.argmax(p[200:4000])+200)/10
   want=440*2**((({0:24,7:36,3:43}[lane]+(12+k if k<5 else k))-69)/12)
   errors.append(round(1200*np.log2(hz/want)))
  print('TUNING kit',kit,'lane',lane,'cents',errors,flush=True)
  assert max(map(abs,errors))<15
