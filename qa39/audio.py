from pathlib import Path
import wave,subprocess,numpy as np
d=Path('r39')
def run(t):
 p=d/'audio.txt';p.write_text('master 4096\n'+t+'\n')
 subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
def get(name):
 with wave.open(str(d/(name+'.wav'))) as w:
  x=np.frombuffer(w.readframes(w.getnframes()),'<i2').astype(float).reshape(-1,2)
 print(name,'peak',np.max(abs(x)),'difference',np.max(abs(x[:,0]-x[:,1])))
 assert np.max(abs(x))<=27400
 return x
run('''wait 650
expect style 22
expect playing 1
expect kitid 0
expect bpm 82
expect forest 1
expect store_writes 0
shot boot.png
wait 1000
wav speaker.wav
wait 6000
wavstop
jack in
wait 500
wav stereo.wav
wait 9000
wavstop
tap FX
tap FX
tap FX
expect subpage 2
turn K1 2
expect pan 66
turn K2 5
turn K3 10
turn K4 -3
wait 200
shot mixer.png
turn PRESET 1
expect listen 1
wav mono.wav
wait 3100
wavstop
turn PRESET 1
wav left.wav
wait 3100
wavstop
turn PRESET 1
wav right.wav
wait 3100
wavstop
tap HOME
expect listen 0
tap PLAY
tap SAVE
expect store_writes 1
reboot
wait 800
expect playing 1
expect trim 9
tap PLAY
tap GLO
tap OCT+
tap HOME
tap FX
tap FX
tap FX
turn K1 2
expect pan 71
expect width 95
expect trim 9
jack in
tap PLAY
wait 2000
turn K4 9
turn K3 5
tap FX
tap FX
turn K2 100 1
turn K3 50 1
turn K4 45 1
tap HOME
key 5 down
key 25 down
wav hot.wav
wait 6200
wavstop
key 25 up
key 5 up
jack out
wait 700
wav unplug.wav
wait 4000
wavstop
expect store_writes 1''')
for name in ['speaker','mono','unplug']:
 x=get(name);assert np.array_equal(x[:,0],x[:,1]) and abs(x).max()>500
for name in ['stereo','hot']:
 x=get(name);assert abs(x[:,0]-x[:,1]).max()>200
for i,name in enumerate(['left','right']):
 x=get(name);assert abs(x[:,i]).max()>300 and not x[:,1-i].any()
run('jack in\nwav canopy.wav\nwait 95000\nwavstop\nexpect style 22\nexpect kitid 0\nexpect playing 1\nexpect store_writes 0')
x=get('canopy')
assert abs(x[:2205]).max()<abs(x[88200:]).max()/5
print('PASS boot, fade, pan recall, limiter, output test, speaker and jack')
