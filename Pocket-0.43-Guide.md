# Pocket 0.43 • FM-1
## Play on Home

Start in AUTO and let the groove run. From the initial 27 FX layout, tap **OCT−** for Drums or **OCT+** for Hybrid. The lower right of Home shows the current layout. OCT+ cycles 27 FX → Hybrid → Drums → 27 FX. OCT− cycles in reverse. Rebooting returns to 27 FX.

| Layout | White 1–8 | White 9–16 | K4 |
|---|---|---|---|
| 27 FX | Loops and fills | Mutes and effects | Density |
| Hybrid | Drums | No Kick, No Snare, Tops, Kick Solo, Crush, Flange, Low Pass, Pump | Reply |
| Drums | Drums | Same drums at softer velocity | Reply |

All layouts keep the 11 black effects. **ARP** triggers hats. White 11 now plays a soft hat in Drums. Release and press again when a white key changes roles. To hear the band answer, choose Echo on K4 and tap the first two white keys. Turn K4 to Off to play along without an answer.

![Hybrid](docs/hybrid42.png) ![Drums](docs/drums42.png)

**Flow REPLY** is for playing without backing. It switches to Drums automatically and locks the layout while active. Switch K3 back to AUTO to resume the backing on the next bar and restore the prior Home layout. SEQ temporarily borrows Drums for Jam.

## Jam

The maker tested installation from stock V15 and another firmware and switched away successfully. Back up the full flash before installing. Keep the published 0.40 release available for rollback.

![Jam grid](docs/jam41.png)

1. Let the groove play and press **SEQ**. White keys 1–8 play kick, clap, hat, snare, rim, percussion, aux and tom. White 9–16 repeat that order at a softer level. Black keys keep their effects.
2. Turn **K4** one click clockwise from Answer to Echo. Tap a kick and a rim before the next bar. Watch LISTENING change to CALL IN and then REPLYING. Pocket answers the hits in each bar during the following bar. A phrase crossing a bar line is split between replies.
3. Try Answer for a complementary pattern, Gaps for percussion in the spaces, Mirror for reversed timing or Off for free playing. Release a REC loop before jamming if you want to hear the answers.
4. Use SELECT to change kits. ARP still calls a hats break. Press SEQ again or HOME to leave Jam. The previous Home keyboard layout returns. PRESET or SEL opens style browsing on Home. Release held white keys and press again after a layout switch.
5. For drums with no backing, choose REPLY with K3. This mode always enables drum input, including on Home. Choose AUTO to resume the arrangement. Keep the generator running to play. Pressing SEQ from a stopped Home still opens the separate pattern editor.

**Home controls** — K1 changes BPM. K2 selects the seed for the next bar. The same seed and settings reproduce the opening after a transport restart. In Canopy and Mycelium, odd seeds now shift the hat emphasis, and seeds 02 and 03 move a secondary kick compared with 00 and 01. The downbeat stays put. K3 selects Flow. HOLD replaces the old Manual label and gives K2 direct control of the held section. K4 adjusts Density on the 27 FX layout, with the same value as EDIT → Groove. It adjusts Reply in Hybrid, Drums and Jam.

## Live FX

Pocket powers up in **27 FX**. Count each color from the left, starting at 1. Play while the generator is running. Press and hold to change the groove. Release to return to the underlying arrangement. Tails and drum hits can ring out. Active keys light up and Home shows effect names, with a plus sign when more are held than fit.

The table below describes the 27 FX layout. Hybrid keeps white keys 9–16 in the same positions. Stop or enter GLO to clear live effects.

| White keys | What happens |
|---|---|
| 1 · 2 · 3 · 4 | Loop the preceding eighth, sixteenth triplet, thirty-second or sixty-fourth note. Black 7 fills in the straight sixteenth. |
| 5 · 6 · 7 · 8 | Add eighth-note kicks, sixteenth claps, thirty-second hats or a tom run that doubles up at the end of each beat. |
| 9 · 10 | Remove the kick or remove snare and clap together. |
| 11 · 12 | Tops keeps hat, rim, percussion and aux. Kick Solo keeps only the kick. |
| 13 · 14 | Crush reduces bit depth and sample rate. Flange blends in a moving short delay. |
| 15 · 16 | Low Pass darkens the mix. Pump ducks each beat and recovers in steps. |

Try **white 11 and black 5** for a roomy breakdown. Lift both on the downbeat. For a turnaround hold white 7, bring in white 8 and release both before the kick returns. Tap white 2 immediately after a snare and slide to white 3 for a tighter repeat.

The shortest held loop wins and reuses the existing delay buffer. Catching a quiet moment can repeat silence. Reverse and Tape Stop take priority over the loop output. Some effects narrow the stereo field. Opposing mutes can silence the entire groove. Fills follow the step clock and skip existing hits on the same lane. FX gestures do not become Reply phrases or REC events.


## Power on

**Turn MASTER down before powering up.** Pocket starts playing immediately, with a roughly 1.5 second fade. Canopy, Understory, 82 BPM, AUTO and By Style start a continuous Organic arrangement. The selected style stays fixed. The default seed is 00, so you get a reproducible opening. K2 changes the seed. The engine rotates through twelve paths, with a gentle 128-bar energy curve. Familiarity starts at 70, Evolution at 65 and Surprise at 35.

The animated blue grove appears once at startup for about three seconds. Pressing a button, playing a key or turning an encoder dismisses it and performs the normal action. PLAY stops the drums. Home stays visible during unattended playback, with the animated little mushrooms on the right. The full-screen scene has no style or kit labels. Home shows both.

**Saved songs are separate from autoplay.** Stop, press GLO once, choose a slot with K1 and press OCT+ to recall. Return with HOME for a live song. For a saved manual rack press SEQ to leave slots and stay in the rack. SAVE replaces your selected slot immediately. Back up before writing. A previously spare byte now stores the lunar link. Earlier songs recall with manual Chaos. Pocket can also recall 0.35 and 0.36 slots. Rewriting an older slot adds stereo settings that 0.35 may not recognize. The last saved ink, design, headphone trim and date are used at startup. Boot does not rewrite any slots.

## Headphones and FX

Press FX three times from Home to open Mixer. Press FX again to cycle back. OCT buttons also cycle the three pages.

| Control | Action |
|---|---|
| K1 | Choose one of the eight voices |
| K2 | Pan that sound from L50 to center to R50 |
| K3 | Global stereo width from 0 to 100 |
| K4 | Headphone trim from −12 to +6 dB, initially 0 |
| PRESET | With headphones connected, cycle Stereo, Mono, Left Only and Right Only. The one-sided checks send the same mono mix to one channel. Leaving Mixer resets the test. |
| SEL | Restore all mixer defaults, including all pans, width and headphone trim |

Start with MASTER low and headphones off your ears. Plug in and check that SPEAKER changes to STEREO. Compare MONO with LEFT ONLY and RIGHT ONLY at the same master position. If both single channels are clear but mono nearly disappears, suspect a headset return contact issue. Retest with plain stereo headphones without a mic. If the audio changes suddenly, lower MASTER before any further test. Do not compensate for a near-silent connection with extra gain.

Speaker playback keeps the centered mix. The headphone switch enables the stereo spread and trim, including for USB recording of the same mix. Kick and snare start centered. Hats and percussion spread around them. Four differently timed room returns feed the stereo image. Some held effects intentionally narrow it. Nominal gain is about 3.5 dB higher than 0.35. The linked peak limiter operates before MASTER. Its ceiling does not guarantee safe listening volume.

## First session

This is an experimental hardware build. A speaker pop can occur at power-on. Back up the full flash before installing. In M-Flasher choose Flash Firmware and leave the bootloader alone. Keep the backup and its metadata. Pocket uses the same settings area as other firmware. Saving a Pocket song can overwrite their data. Keep m-bootloader. The FM-1 development ID is shared with 0.30 so look for PKT 043 on Home. Start at low volume. Use LFO then EDIT to see DSP, MAX, XRUN and FPS. Check that XRUN stays steady with effects and graphics running.

## Lunar Chaos

Autoplay starts linked at every power-up. The Moon Calendar updates Chaos hourly and when you change the date. New moon gives 0%, quarters about 50%, full moon 100%. This varies the chance of extra percussion on eligible offbeats up to 22%. Tempo, kit and style are independent. Other generative controls keep working at 0%.

Changing the calendar by hand or sending a valid USB time automatically locks Chaos to the moon. While locked, turning K2 on the Groove page leaves Chaos unchanged. This applies to the Chaos parameter only. Seed, Density, swing and the arrangement remain independent.

From Home press EDIT four times for Groove. Turn PRESET counterclockwise to unlock, then adjust Chaos with K2. Turn PRESET clockwise to lock again. A recalled song restores its own lock choice. A locked song uses the current calendar.

![Calendar](docs/today.png) ![Groove page](docs/lock.png)

## Optional computer clock

Connect by USB in playing mode. From Home press GLO twice and stay on Moon Calendar. Open Pocket-0.43-Clock.html locally in Edge or Chrome. Choose Find MIDI outputs, allow MIDI, select only the FM-1 output and click Send computer time. Look for USB SET MOON LOCK on the instrument before pressing HOME. The computer gets no confirmation. If needed, close any DAW using the port or set the date by hand.

The helper uses UTC from your computer. It sends nine ordinary MIDI CC messages on channel 16, controllers 102–110. Wi-Fi stays off. Syncing does not write to flash. Resync after powering off for accurate lunar timing. The simulated receiver and helper script were tested together with mocked MIDI. The USB time helper was tested with simulated MIDI. Hardware clock sync is unconfirmed.

## Night sky

From Home press GLO twice. K1 selects the year from 2000 through 2099. K2 selects the month, K3 the day and K4 the hour in UTC (00–23). The day clamps to the end of the month when necessary. The date takes effect as you turn the knobs. HOME returns to the grove. GLO toggles back to slots.

The Moon Calendar shows the nearest of eight phase names and approximate illumination. The disk changes continuously with the computed phase angle, updated hourly. Waxing lights the right side. The illustration uses a northern view and does not model local sky rotation. Stars drift and twinkle independently of tempo. Animated bands target eight frames per second.

**The clock starts at 2026-12-22 at 12 UTC unless a valid saved clock is available.** Set it for the current UTC date and hour. It runs only while Pocket has power. Stop and press SAVE to store the displayed hour and date with the selected song. This replaces the song in that slot. Boot reads the newest saved setting. Recalling another slot while powered leaves the clock alone. Check the time again after power-off. Pocket never writes to flash just to advance the clock.

For a quick demo choose December 2026. Try the 9th at 01 UTC, the 17th at 06 UTC, the 24th at 01 UTC and the 30th at 19 UTC. The calculation uses a shortened Meeus phase series. It drives both the display and linked Chaos. Reference dates come from the [U.S. Naval Observatory](https://aa.usno.navy.mil/calculated/moon/phases?date=2026-12-01&format=t&nump=5&submit=Get+Data).

## ENV, ARP and LFO

On Home, press ENV once and choose the drum with K1. Use K2 for level, K3 for attack and K4 for tail. Press ENV again for decay, sustain, release and gate on K1–K4. The drum name stays at the top. Press ENV to alternate pages or HOME to exit. OCT ± still switches pages. To hear release on a short sample, reduce gate first.

ARP triggers a hats-only break. From Home while stopped, press ARP and look for HATS ARMED. PLAY starts with hats. During playback, ARP queues the break for the next bar. Press again before that bar to cancel. During the break, press ARP for a full groove on the next bar. Otherwise the groove returns automatically. ARP exits REC looping and returns to Home from live editing or visualizer screens. White key 11 is the playback shortcut in Drums mode only. Set the length in EDIT → Flow → K4. Two bars is the default.

Press LFO from Home. K1 cycles through 19 designs and K2 cycles through White, Amber, Coral, Rose, Violet, Blue, Cyan and Lime. Color applies across Pocket. OCT ± also changes the design. EDIT toggles the performance monitor, which covers the knob labels. Press LFO to exit. Stop and press SAVE to keep the design and color with the selected slot.

## Switching styles

Turn PRESET on Home to browse. Press the SEL button to commit. The SELECT knob changes kits. During playback the prompt changes to QUEUED and the current BPM stays in effect when the next bar starts. HOME cancels before that bar. To load a different style at its own tempo, stop first, then browse and confirm. K1 adjusts tempo directly.

## Quick start

Stop autoplay with PLAY. Turn PRESET six clicks clockwise from Canopy and press SEL for Shaolin at 92 BPM while stopped. Confirm the big title. SELECT changes the kit immediately for new hits. Each kit has its own tuning calibration. K1 sets BPM, K2 sets Seed or the held Part, K3 sets Flow and K4 changes Density or Reply. The seed selects a reproducible variation. Higher seeds do not mean more hits. ALGO changes energy, scaling accents and thinning quieter patterns. The selected style stays active until explicitly changed or recalled.

To try the arrangement generator, return to Mycelium, choose AUTO with K3, press EDIT, and turn K1 to GENERATE 32. K2 selects Rotate or a specific path. Press EDIT again for Familiarity 70, Evolution 65 and Surprise 35. HOME returns to the main screen. Press PLAY. Try K3 on Home at SONG for a single pass or INFINITE for repeats. For an hour-long evolving set use DJ SET, which has its own energy arc.

## Home and performance

| Control | Action |
|---|---|
| PRESET, SEL | Browse all 26 styles, then confirm. During playback the new style starts next bar at the current tempo. HOME cancels a pending change. |
| SELECT | Understory, Punch, Original, Dusty Breaks, Grit or Deep 808. The large title is the playing style. The kit appears to its right. |
| PLAY | Start or stop. Starting again begins the arrangement from bar one. |
| Drums and Hybrid, white 1–8 | Play drum hits while running. K4 chooses Off, Answer, Echo, Gaps or Mirror. |
| ARP in any layout | Request a hats passage at the next bar or come back early. |
| REC | Loop the current bar of hit events once it finishes. Press again to release. This is a temporary quantized loop. The underlying timeline keeps moving. |
| SEQ during playback | Play the eight-lane Jam grid with K4 Reply. Each column updates when the step plays. The first bar fills as it plays. Press again or HOME to exit. |
| SEQ while stopped | Separate manual rack with 16 patterns of up to four bars. K1 track, PRESET pattern, OCT bar, white keys toggle steps. Stop and press HOME to return to the generator. |
| LFO | K1 design, K2 color. LFO exits. EDIT here toggles the performance monitor. |
| Black keys 1–8 from left | Hold for Muffle, Thin, Drive, Dub, Wash, Chop, Repeat or Cut. Muffle opens the room mix, lowers pitch on retriggers and sweeps to silence over four beats. Release to recover. |
| Black 9 | Reverse short slices of recent sound. |
| Black 10 | Tape Stop slows the audio to silence in about half a second. |
| Black 11 | Roll builds a synced 32nd-note snare roll. Release the key to stop adding hits. |

## EDIT from Home

EDIT cycles the four pages. OCT− and OCT+ also navigate. SEL restarts the arrangement at the next bar. HOME exits.

| Page | K1 | K2 | K3 | K4 |
|---|---|---|---|---|
| Song | Form | Path | Variation | Hold section |
| Generate | Familiarity | Evolution | Surprise | Fills |
| Flow | Loop length | DJ minutes | Natural, Rare, Frequent or Manual space | Requested hats length |
| Groove | Density | Chaos | Swing | Energy curve depth |

**Flow** determines which arrangement controls you hear. AUTO and INFINITE cycle the selected form. SONG plays it once. LOOP and DJ SET follow independent energy curves and ignore the form sequence. HOLD stays on the chosen section. REPLY silences the generative backing for call and response. Arm Answer, Echo, Gaps or Mirror with K4 and play a phrase. The style stays fixed across all seven modes.

**By Style** uses Organic for Mycelium and Canopy, Riddim for Riddim, US Drop for US Drop and Generate for the others. Explicit forms override these defaults.

| Form | Structure |
|---|---|
| Generate 32 | Eight four-bar phrases. Surprise can split an interior phrase into two pairs. Rotate or pin Slow Reveal, Hook First, Trade Phrases, Fakeout, Beat Switch, Reprise, Back Porch, Slow Burn, Cutaway, After Hours, Tide or Turnaround. |
| Classic 16 | A 4 · B 4 · Break 2 · Build 2 · Return 4 |
| Dance 128 | Intro 16 · Build 8 · Drop A 32 · Break 16 · Build 8 · Drop B 32 · Outro 16 |
| Hip Hop 72 | Intro 4 · Verse A 16 · Hook 8 · Verse B 16 · Hook 8 · Bridge 8 · Final Hook 8 · Outro 4 |
| US Drop 24 | Build 4 · Drop A 8 · Break 2 · Build 2 · Drop B 8 |
| Organic 16 | Rotate or pin Germination, Bloom, Canopy, Decay, Rebirth, Migration, First Light, Roots, After Rain, Wildflower, Nightfall or Clearing. |
| Riddim 16 | Rotate or pin Double Drop, Switchback, Trade Twos, Negative Space, False Start, Reload, Offset, Suspend, Echo, Rewind, Half Step or Second Wind. |

Generate uses Familiarity for recalling the first A phrase, Evolution for changing B and hook patterns, and Surprise for splitting sections. Use Auto variation for all three. Other variations are Original, Syncopate, Kick Swap, Percussion, Double Time, Half Time, Minimal and Peak. Organic and Riddim also use Familiarity for returns, Evolution for answers and peaks, and Surprise for interior breaks or pickups. To keep the written path intact, set Surprise to zero. US Drop in By Style cycles six 24-bar versions automatically. Select the explicit US Drop 24 form for the original fixed arrangement. Natural hats breaks can temporarily thin any automatic arrangement. Set Space to Manual to hear the written sections uninterrupted.

## Sound, tuning and memory

FX opens Low Pass, High Pass, Clip and Wet. FX again switches to compression amount, makeup gain, reverb wet/dry and room decay. ENV opens voice, level, attack and tail. ENV again or OCT switches to decay, sustain, release and gate. Shorten Gate below 100 to hear release before the sample ends. SEL resets the current FX page or the chosen voice's current envelope page. Start with gain low.

GLO opens four slots. K1 selects the slot, K2 changes ink, K3 chooses Off or a chromatic root, K4 switches between dry snare tuning and a fifth. Kick and tom target the same pitch class an octave apart. The noise-based lanes stay natural. Pitch changes sample playback speed and duration. Tuning is approximate across a moving drum transient.

**Stop before saving.** SAVE overwrites the selected slot immediately and verifies the stored record. OCT+ in GLO recalls a saved slot while stopped. The latest save supplies display settings, clock and headphone trim at power-up. Recall music manually. Slots include manual patterns, active style, kit, tempo, generator options, seed, energy, flow, reply, ink, visualizer design, tuning, effects, pan, width, headphone trim and envelopes. Live play position, held effects, REC loop, pending break and monitor state are temporary. Changes are not autosaved.

## Verification and limits

This build uses six embedded kits. External kit transfer, browser JSON patch import, cross-style morphing and the browser's complete preset collection are absent. Native synthesis, effects, timing and drum decisions differ from the browser. Song structure and control behavior were ported directly where possible. Check your own unit for flash persistence, audible timing, panel mapping, processor load and audio levels. The simulator checked switching styles, recalling six kits after a simulated reboot, held effects, arrangements and tuning.

## Grove display

Both stems are 13 pixels wide on Home and 26 pixels wide at startup. The two mushrooms sway independently on the opening screen and in the Home corner. Both stems extend into the caps above the rim. Rounded blue caps shade violet gills behind the stems. The eyes sit at rim height with a small smile below. The wider cap follows a slower bend. The smaller mushroom has a scaled copy of the same cap, a quicker sway and an occasional blink. The animation follows elapsed time and leaves the drum clock alone.

Home shows the active style and kit under the Pocket logo. The sixteen markers below the forest show the most recent programmed hits at each step. Taller markers mean more simultaneous drum lanes. The bright marker with a dot above it is the playhead. The four values below the section follow the physical knobs. The slider below them shows ALGO energy.

Try LFO, K2 one click clockwise from White for Amber, then HOME. The grove has its own palette. Ink controls the menus and both sides of each geometric mesh. The startup logo uses the same pixel lettering as Home. The initial logo is white until saved ink and the clock setting load.

The 0.43 build was checked in simulation for 81 key mappings, layout changes, startup, panel actions, lunar linking, simulated MIDI clock input and firmware package installation.
