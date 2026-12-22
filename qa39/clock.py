from pathlib import Path
import subprocess,json
a=json.loads(subprocess.check_output(['node','qa39/clock.mjs']))
assert len(a)==9 and [round(t-a[0][1]) for x,t in a]==list(range(0,145,18))
script=Path('r39/web.txt')
script.write_text('wait 650\ntap GLO\ntap GLO\nwait 100\n'+''.join('midi USB %02X %02X %02X\nwait 18\n'%tuple(x) for x,t in a)+'wait 150\nexpect date 20261224\nexpect utc 1\nexpect chaos 100\nwait 1200\nexpect utc 2\nexpect store_writes 0\n')
subprocess.run(['pocket39/build/host/pocket39_host',str(script),'r39'],check=True)
print('PASS Node VM offline helper, mocked MIDI output to host, hour rollover')
