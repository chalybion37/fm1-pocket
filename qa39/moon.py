from pathlib import Path
import subprocess,datetime,math,tempfile
out=Path('r39')
def run(t):
 p=out/'sky.txt';p.write_text('\n'.join(['wait 650', 'tap PLAY', 'turn PRESET 1', 'tap SEL','master 4096']+t)+'\n')
 subprocess.run(['pocket39/build/host/pocket39_host',str(p),str(out)],check=True)
# US Naval Observatory, Dec 2026 primary phases rounded to nearest UTC hour.
for d,h,lit in [(1,6,50),(9,1,0),(17,6,50),(24,1,100),(30,19,50)]:
 run(['tap GLO','tap GLO',f'turn K3 {d-22}',f'turn K4 {h-12}',f'expect date 202612{d:02d}',f'expect utc {h}',f'shot moon{d}.png',f'expect lit {lit}',f'expect chaos {lit}','tap HOME',f'shot home{d}.png'])
run(['tap GLO','tap GLO','turn K1 2','turn K2 -10','turn K3 17','expect date 20280229','turn K1 1','expect date 20290228','turn K4 11','tap SAVE','expect store_writes 1','reboot','wait 650','expect date 20290228','expect utc 23','expect store_writes 1','wait 3600100','expect date 20290301','expect utc 0','expect store_writes 1'])
run(['tap GLO','tap GLO','turn K3 17','turn K4 11','wait 3600100','expect date 20270101','expect utc 0'])
# Compile the actual integer implementation, including the device sine table.
src=Path('pocket39/iris.h').read_text()
trig=src[src.index('static const int16_t sine_table'):src.index('}',src.index('static int isin'))+1]
test='''#include <stdint.h>
#include <stdio.h>
#define RGB(r,g,b) 0
#define cv_rect(...)
static unsigned plat_ms(void){return 0;}
'''+trig+'''
#include "sky.h"
int main(void){for(int d=0;d<36525;d++){
 skySet35(d,12);if(serial35()!=d)return 1;
 printf("%d %d %d %d\\n",year35,month35,day35,phase35);
}}
'''
with tempfile.TemporaryDirectory() as td:
 exe=td+'/sky'
 subprocess.run(['gcc','-fsanitize=undefined','-fno-sanitize-recover','-Ipocket39','-x','c','-','-o',exe],input=test.encode(),check=True)
 data=subprocess.check_output([exe]).splitlines()
assert len(data)==36525
worst=0
for i,row in enumerate(data):
 y,m,d,p=map(int,row.split())
 assert datetime.date(y,m,d)==datetime.date(2000,1,1)+datetime.timedelta(i)
 D=297.8501921+12.190749117*i
 M=357.5291092+0.98560028*i
 L=134.9633964+13.06499295*i
 sin=lambda a:math.sin(math.radians(a))
 exact=D+6.289*sin(L)-2.1*sin(M)+1.274*sin(2*D-L)+.658*sin(2*D)+.214*sin(2*L)+.110*sin(D)
 worst=max(worst,abs((exact-p/100000+180)%360-180))
assert worst<0.1,worst
print('PASS all 36525 dates, max integer deviation from floating approximation',worst)
