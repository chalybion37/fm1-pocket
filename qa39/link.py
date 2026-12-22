import subprocess,pathlib
def send(d,h=1,m=0,s=0,bad=False):
 a=[80,75,26,12,d,h,m,s]
 a.append((sum((i+1)*v for i,v in enumerate(a))+bad)&127)
 return ['midi USB BF %02X %02X'%(102+i,v) for i,v in enumerate(a)]+['wait 150']
cal=['tap GLO','tap GLO','wait 100']
edit=['tap HOME']+['tap EDIT']*4
steps=['wait 650','expect linked 1']+send(24)+['expect date 20261214']+cal+send(24,bad=True)+send(32)+['expect date 20261214']+send(24)+['expect date 20261224','expect chaos 100','shot sync.png']+edit+['wait 200','shot linked.png','turn K2 -10','expect linked 0','expect chaos 90','wait 200','shot manual.png','tap HOME']+cal+send(9)+['expect chaos 90','expect lit 0']+edit+['turn PRESET 1','expect chaos 0','expect linked 1','turn PRESET -1','expect linked 0','tap HOME']+cal+send(31,23,59,59)+['wait 1300','expect date 20270101','expect utc 0','expect store_writes 0','reboot','wait 650','expect linked 1']
p=pathlib.Path('r39/link.txt')
p.write_text('\n'.join(steps)+'\n')
subprocess.run(['pocket39/build/host/pocket39_host',str(p),'r39'],check=True)
