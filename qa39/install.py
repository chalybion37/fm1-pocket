# SPDX-License-Identifier: MPL-2.0
# Reuse the pinned BSP test harness, stopping before its standalone runner.
from pathlib import Path
import sys, shutil
source=Path('bsp/tests/install_fast_test.py').resolve()
env={'__file__':str(source)}
exec(compile(source.read_text().split('if not shutil.which(')[0].replace('"-DLDR_FAST_CHUNK=4096u"','"-DLDR_SLOT_SWITCH=1","-DLDR_FAST_CHUNK=4096u"'),str(source),'exec'),env)
try:
    exe=env['build']('pocket',True)
    for filename in sys.argv[1:]:
        image=env['I'].logical_image(Path(filename).read_bytes())
        for mode in ['classic','fast','cut']:
            flash,_=env['device'](exe,mode)
            before=Path(flash).read_bytes()
            def protected():
                now=Path(flash).read_bytes()
                assert now[:0x4000]==before[:0x4000]
                assert now[0x97000:0xe0000]==before[0x97000:0xe0000]
            if mode=='cut':
                dev=env['Loader'](exe,flash,cut_after=40)
                err,_=env['write'](dev,image)
                assert err=='lost' and not env['done'](flash,image) and Path(flash).read_bytes()[0xe4f00:0xe4f08]!=b'\xff'*8,err
                protected()
            dev=env['Loader'](exe,flash)
            err,_=env['write'](dev,image,classic=mode=='classic')
            assert err is None,err
            assert dev.wait()==0 and env['done'](flash,image)
            protected()
            print('PASS',filename,mode,'app matches, boot + data unchanged, staging record cleared')
finally:
    shutil.rmtree(env['TMP'],ignore_errors=True)
