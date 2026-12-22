from pathlib import Path
s=['<svg xmlns="http://www.w3.org/2000/svg" width="1440" height="760" viewBox="0 0 1440 760" font-family="DejaVu Sans, sans-serif"><title>Pocket 0.40 FM-1 live FX key map</title>']
def rect(x,y,w,h,c,r=0):
 s.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="{c}"/>')
def text(x,y,t,c='#eff7ff',z=22,b=400,anchor='start'):
 s.append(f'<text x="{x}" y="{y}" fill="{c}" font-size="{z}" font-weight="{b}" text-anchor="{anchor}">{t}</text>')
ink='#0a1025';muted='#aab9da';colors=['#71eef5','#b9a3ff','#ffbf85','#91e9b0']
rect(0,0,1440,760,ink)
text(64,77,'pocket',colors[0],56,700)
text(305,73,'LIVE FX     /     FM-1     /     0.40',muted,22,700)
text(1375,72,'Hold to play  ·  Release to return',z=25,anchor='end')
for i in range(16):
 x=64+i*82
 rect(x,130,78,212,'#e7edf9',7)
 rect(x,282,78,60,colors[i//4],6)
 text(x+39,322,str(i+1),ink,28,700,'middle')
for j,i in enumerate([1,2,3,5,6,8,9,10,12,13,15]):
 x=62+i*82
 rect(x-26,130,52,131,ink,5)
 rect(x-22,130,44,124,'#293655',4)
 text(x,235,str(j+1),'#ffffff',22,700,'middle')
for k,(title,names) in enumerate([('REPEAT',['1/8','1/16 triplet','1/32','1/64']),('FILLS',['Kick 1/8','Clap 1/16','Hat 1/32','Tom run']),('BREAKS',['No kick','No snare + clap','Tops only','Kick solo']),('TONE',['Crush','Flange','Low pass','Pump'])]):
 x=64+328*k
 text(x,394,title,colors[k],20,700)
 for j,n in enumerate(names):
  y=431+33*j
  text(x,y,str(4*k+j+1).zfill(2),colors[k],20,700)
  text(x+53,y,n)
rect(64,561,1308,2,'#304264')
text(64,601,'BLACK KEYS',muted,19,700)
for j,n in enumerate(['Muffle','Thin','Drive','Dub','Wash','Chop','Repeat','Cut','Reverse','Tape stop','Roll']):
 x=64+j*119
 text(x,639,str(j+1),'#93ade2',16,700)
 text(x,668,n,z=20)
rect(0,700,1440,60,'#192544')
text(64,739,'HOME     /     OCT−   Drum pads + Reply          OCT+   All 27 effects          ARP   Hats break',colors[0],22,700)
Path('Pocket-0.40-Keymap.svg').write_text('\n'.join(s+['</svg>']))
