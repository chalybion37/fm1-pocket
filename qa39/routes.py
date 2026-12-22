from pathlib import Path
import subprocess
d=Path('r39')
def run(name,commands):
 p=d/(name+'.txt')
 p.write_text('wait 700\nmaster 4096\n'+'\n'.join(commands)+'\n')
 subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
# At 120 bpm, each bar takes two seconds. Pause on editor during the soak
# only for path validation. Boot session runs with animation active.
for form,span in [(1,32),(6,16),(7,16)]:
 t=['tap PLAY','turn K1 38 1','expect bpm 120','tap EDIT',f'turn K1 {form}','turn K2 1','tap PLAY']
 for i in range(12):
  if i:t+=['turn K2 1','wait 2000']
  t+=[f'expect route {i}',f'expect path {i+1}',f'wait {(span-1)*2000}',f'expect route {i}', 'expect playing 1']
 run('pinned',t)
 print('PASS 12 pinned routes form',form,flush=True)
for offset,id,span in [(0,22,16),(-1,21,16),(-2,19,24)]:
 t=['tap PLAY']
 if offset:t += [f'turn PRESET {offset}','tap SEL']
 t += [f'expect style {id}','turn K1 135 1','expect bpm 190','tap EDIT','tap PLAY']
 for i in range(6 if id==19 else 12):
  t+=[f'expect route {i if id==19 else (id*3+i*5)%12}',f'wait {round(240000*span/190)}']
 run('cycle',t)
 print('PASS rotating style',id,flush=True)
run('longboot',['expect forest 1','wait 3600000','expect forest 0','expect style 22','expect playing 1','expect kitid 0','expect bpm 82','expect store_writes 0'])
print('PASS hour unattended autoplay')
