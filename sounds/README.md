# Where the drums come from

Run `cd sounds && sh check.sh` on little-endian Linux with GCC and Node 24. The script works in a temporary directory and needs no downloads. It renders all 48 voices from code, packs them and compares every byte to the six arrays in pocket39. An unequal byte fails the run.

The early Pocket Drum Rack generator uses seed 37, oscillators, envelopes and filtered noise. Its kit-demo.mjs and web/kit.mjs write Pocket.drk. The export program uses the decoder portion of samples.h (here named decoder.inc) to recreate the PCM used in Pocket's browser prototype. Six Original voices use that PCM. The other two and the five later kits use the procedural voices from Pocket 0.26 in check.mjs.

Punch and Understory went through the browser's default envelope before export (0 ms attack, 42 ms decay, 90% sustain, 28 ms hold, 450 ms release). The remaining kits use the raw render. Consecutive samples are averaged before IMA encoding. The comparison uses the length fields from each embedded kit for trimming.

| Kit | Firmware array file |
|---|---|
| Original | kit0.h |
| Dusty Breaks | kit1.h |
| Punch | punch.h |
| Grit | kit3.h |
| Deep 808 | kit4.h |
| Understory | stock.h |
