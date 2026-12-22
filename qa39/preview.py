from pathlib import Path
import subprocess
d=Path('r39')
t=['wait 100','master 4096','expect style 22','expect forest 1']
for i in range(56):
 t+=['wait 125',f'shot sky{i:03d}.png']
p=d/'preview.txt';p.write_text('\n'.join(t)+'\n')
subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(d)],check=True)
subprocess.run(['ffmpeg','-loglevel','error','-y','-framerate','8','-i','r39/sky%03d.png','-filter_complex','scale=480:480:flags=neighbor,split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=none','-loop','0','Pocket-0.40-Grove.gif'],check=True)
