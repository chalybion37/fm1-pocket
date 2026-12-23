import subprocess,pathlib
def send(d,h=1,m=0,s=0,bad=False):
 a=[80,75,26,12,d,h,m,s]
 a.append((sum((i+1)*v for i,v in enumerate(a))+bad)&127)
 return ['midi USB BF %02X %02X'%(102+i,v) for i,v in enumerate(a)]+['wait 150']
cal=['tap GLO','tap GLO','wait 100']
edit=['tap HOME']+['tap EDIT']*4
steps=['wait 650','expect date 20261222','expect utc 12','expect linked 1']+send(24)+['expect date 20261222']
steps+=cal+['shot today.png']+send(24,bad=True)+send(32)+['expect date 20261222']
steps+=send(24)+['expect date 20261224','expect chaos 100','shot sync.png']
steps+=edit+['wait 200','shot linked.png','turn K2 -10','expect linked 1','expect chaos 100','shot lock.png']
steps+=['turn PRESET -1','turn K2 -10','expect linked 0','expect chaos 90','shot manual.png','tap HOME']
steps+=cal+send(9,bad=True)+['expect chaos 90','expect linked 0']+send(9)+['expect chaos 0','expect lit 0','expect linked 1']
steps+=edit+['turn PRESET -1','turn K2 12','expect chaos 12','turn PRESET 1','expect chaos 0','expect linked 1']
steps+=['turn PRESET -1','turn K2 15','tap HOME']+cal+['turn K3 15 1','expect date 20261224','expect linked 1','expect chaos 100']
steps+=send(31,23,59,59)+['wait 1300','expect date 20270101','expect utc 0','expect store_writes 0','reboot','wait 650','expect linked 1']
steps+=['tap PLAY']+cal+send(24)+['tap SAVE','expect store_writes 1','reboot','wait 650','expect date 20261224','expect chaos 100','expect linked 1']
steps+=['tap PLAY']+edit+['turn PRESET -1','turn K2 -30 1','tap HOME','tap GLO','turn K1 1','tap SAVE','expect store_writes 2','tap HOME']
steps+=cal+send(9)+['tap GLO','tap OCT+','expect linked 0','expect chaos 70','turn K1 -1','tap OCT+','expect linked 1','expect chaos 0','expect date 20261209']
p=pathlib.Path('r39/link.txt')
p.write_text('\n'.join(steps)+'\n')
subprocess.run(['pocket39/build/host/pocket39_host',str(p),'r39'],check=True)
