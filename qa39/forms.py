from pathlib import Path
import subprocess
d=Path("r39")
forms=[(32,'IAAHBXHR',[4]*8),(16,'ABXUR',[4,4,2,2,4]),(128,'IUAXUBO',[16,8,32,16,8,32,16]),(72,'IAHBHXRO',[4,16,8,16,8,8,8,4]),(24,'UAXUB',[4,8,2,2,8]),(16,'IAHBR',[4,6,2,2,2]),(16,'UABXB',[2,6,2,2,4])]
for i,(length,parts,sizes) in enumerate(forms,1):
 t=['wait 650', 'tap PLAY', 'turn PRESET 1', 'tap SEL','turn K1 33 1','expect bpm 120','turn K3 3','tap EDIT','expect page 4',f'turn K1 {i} 1','turn K2 1',f'expect form {i}','expect path 1','shot form%d.png'%i,'tap EDIT','turn K3 -35 1','turn K1 -7 1','expect familiar 63','shot variation.png','tap HOME','tap SAVE','reboot', 'wait 650', 'tap PLAY', 'tap GLO', 'tap OCT+', 'tap HOME','expect flow 3',f'expect form {i}','expect path 1','expect familiar 63','tap PLAY',f'expect duration {length}']
 for c,n in zip(parts,sizes):
  t+=[f'expect part {ord(c)}',f'wait {n*2000}']
 t+=['expect playing 0']
 p=d/'form.txt';p.write_text('\n'.join(t)+'\n')
 subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
 print('PASS form',i,length,parts,flush=True)
