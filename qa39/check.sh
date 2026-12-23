#!/bin/sh
set -eu
mkdir -p r39
python tools/build.py pocket39 --host >h39 2>&1
pocket39/build/host/pocket39_host qa39/intro.txt r39 >intro39 2>&1
pocket39/build/host/pocket39_host qa39/stage.txt r39 >sim39 2>&1
pocket39/build/host/pocket39_host qa39/panel.txt r39 >panel39 2>&1
pocket39/build/host/pocket39_host qa39/jam.txt r39 >jam41 2>&1
python qa39/layouts.py >layouts42 2>&1
python qa39/jam.py >jam_audio41 2>&1
python qa39/moon.py >moon39 2>&1
python qa39/link.py >link39 2>&1
python qa39/clock.py >clock39 2>&1
python qa39/colors.py >colors39 2>&1
python tools/build.py pocket39 >t39 2>&1
node tests/checkufw_test.mjs pocket39/build/pocket39.fwsc >pkg39
python qa39/install.py pocket39/build/pocket39.fwsc >>pkg39
python qa39/forms.py >forms39 2>&1
python qa39/perform.py >perform39 2>&1
python qa39/keys.py >keys39 2>&1
python qa39/pads.py >pads40 2>&1
python -u qa39/music.py >music39 2>&1
python qa39/audio.py >audio39 2>&1
python qa39/routes.py >routes39 2>&1
if test -x pocket35/build/host/pocket35_host; then
    pocket35/build/host/pocket35_host qa39/old.txt r39
    pocket39/build/host/pocket39_host qa39/legacy.txt r39 >legacy39 2>&1
fi
