# SPDX-License-Identifier: MPL-2.0
from pathlib import Path
import subprocess
d=Path('r39')
white=[0,2,4,6,7,9,11,12,14,16,18,19,21,23,24,26]
black=[1,3,5,8,10,13,15,17,20,22,25]
def run(name,cmd):
    p=d/(name+'.txt')
    p.write_text('\n'.join(['wait 650','expect layout 0']+cmd+['expect store_writes 0'])+'\n')
    subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
for mode in range(3):
    for j,key in enumerate(white+black):
        is_drum=j<8*mode
        fx=0 if is_drum else 1<<((j+11)%27)
        calls=1<<(j%8) if is_drum else 0
        run('layout',['tap OCT+']*mode+[f'expect layout {mode}',f'key {key} down','wait 50',f'expect heldfx {fx}',f'expect calls {calls}','expect queuedhats 0',f'key {key} up','wait 50','expect heldfx 0'])
    run('restore',['tap OCT+']*mode+['turn K3 6 1','expect layout 2','tap OCT-','expect layout 2','turn K4 1','expect reply 2','wait 2400','key 14 down','wait 60','expect calls 1','key 14 up','wait 3000','expect answers 1','turn K3 -6 1',f'expect layout {mode}','tap SEQ','expect layout 2','tap HOME',f'expect layout {mode}','reboot','wait 650','expect layout 0'])
run('transition',['wait 2500','shot fx42.png','key 1 down','key 26 down','wait 50','tap OCT+','expect layout 1','expect heldfx 67108865','tap OCT+','expect layout 2','expect heldfx 1','expect calls 0','tap OCT-','expect layout 1','expect heldfx 1','key 1 up','key 26 up','wait 50','shot hybrid42.png','turn K4 1','expect reply 2','expect density 50','key 0 down','wait 50','tap OCT-','expect layout 0','expect heldfx 0','key 0 up','tap OCT-','expect layout 2','shot drums42.png','tap OCT+','expect layout 0','turn K3 6 1','wait 3100','shot reply42.png','tap PLAY','tap SEQ','expect live 0'])
print('PASS 81 key mappings, Reply, Jam, layout restoration, held keys and reboot')
