# SPDX-License-Identifier: MPL-2.0
from pathlib import Path
import subprocess, wave
import numpy as np
d=Path("r39")
def audio(seq):
    f=d/"jam-test.txt"
    f.write_text("wait 650\nmaster 4096\nwav jam-test.wav\n"+seq+"\nwavstop\nexpect store_writes 0\n")
    subprocess.run(['pocket39/build/host/pocket39_host',str(f),str(d)],check=True,stdout=subprocess.DEVNULL)
    with wave.open(str(d/'jam-test.wav')) as w:
        return np.frombuffer(w.readframes(w.getnframes()),'<i2').astype(float).reshape(-1,w.getnchannels())
a,b,c=[audio(f'turn K2 {seed} 1\nwait 8700') for seed in [1,2,1]]
assert np.array_equal(a,c)
assert np.array_equal(a[:44100],b[:44100])
assert np.max(abs(a-b))>100
print("PASS reproducible seed, unchanged initial beat and audible variation")
def hit(n):
    return audio(f'turn K3 6\ntap SEQ\nturn K4 -1\nwait 3600\nkey {n} down\nwait 150\nkey {n} up\nexpect heldfx 0')[-5000:]
for k,l in zip([0,2,4,6,7,9,11,12],[14,16,18,19,21,23,24,26]):
    loud,soft=hit(k),hit(l)
    assert np.linalg.norm(loud)>np.linalg.norm(soft)>0, (k,l)
print("PASS 8 full and 8 soft drums with Reply off")
