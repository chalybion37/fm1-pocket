# Pocket 0.43

A generative drummer for the M-VAVE FM-1 by **chalybion37**.

![Pocket startup](docs/card.png) ![Pocket playing](docs/home.png)

Pocket starts with Canopy at 82 BPM on the Understory kit. Leave it playing and the arrangement moves through quieter passages, builds and returns while staying in the selected style. Hold keys to cut up the beat, then release them to fall back into the arrangement.

[Player guide](Pocket-0.43-Guide.md) · [27 FX key map](Pocket-0.40-Keymap.png) · [Sound generation](sounds/README.md)

[Download 0.43](https://github.com/chalybion37/fm1-pocket/releases/tag/v0.43) · [Changes since 0.40](CHANGELOG.md)

![Hybrid keyboard](docs/hybrid42.png) ![Jam](docs/jam41.png)

## Moon lock

From Home, press GLO twice to set the calendar or use [the USB clock helper](Pocket-0.43-Clock.html) locally. Setting the time locks Chaos to lunar illumination. On EDIT page 4, turn PRESET left to unlock or right to relock. A saved date takes priority over the December 22, 2026 fallback. Time does not advance while powered off.

## First jam

1. Turn MASTER down before powering on. Playback starts automatically and the speaker can pop at startup.
2. Turn PRESET to browse styles and press SEL to commit. Changes during playback keep your BPM and land on the next bar. Stop first to load the style’s default tempo.
3. Turn SELECT to change kits. Try holding white key 1 for an eighth-note loop, then let go.
4. On Home, tap OCT− for drums or OCT+ for Hybrid from the initial FX layout. Keep Flow on AUTO to play over the groove.
5. Press SEQ during playback to jam on 8 drums and their 8 soft versions. K4 controls Reply. Press SEQ again to go back.

## Installing on an FM-1

Back up the entire flash including settings before installing. Use **Flash Firmware** in M-Flasher with the Pocket-0.43-Moon-UNTESTED.fwsc test package. Keep your bootloader. Saving a Pocket song can overwrite data from other firmware. Keep power and USB connected until verification finishes.

The maker tested installation from stock V15 and another firmware and switched away successfully. Check for PKT 043 on Home.

## Build from source

Use Linux x86-64 with Python, Pillow, NumPy, GCC, Git and Node 24. From this repository's root run the following in a fresh working directory with room for the toolchain. The pinned upstream checkout supplies the platform and its build tools.

```sh
git clone https://github.com/charlesvestal/fm1-base.git ../pocket-build
git -C ../pocket-build checkout 146c05cbfff401566e0d139177ea7a2c774a7b0a
git -C ../pocket-build submodule update --init --recursive
cp -R pocket39 qa39 Pocket-0.43-Clock.html ../pocket-build/
cd ../pocket-build
test "$(git -C bsp rev-parse HEAD)" = eb01a61b0a0fb0a356aadd34838ae6f215f1654b
sh tools/setup_toolchain.sh --only jieli,ac79-sdk
sh qa39/check.sh
```

The target file is pocket39/build/pocket39.fwsc. The folder names are retained for build compatibility. The tests cover host playback, controls and simulated package installation. The migration check runs only when a previous pocket35 host executable is present. Optional preview scripts are qa39/preview.py (requires ffmpeg) and qa39/faces.py.

Four song records occupy 0x97000 through 0x9EFFF. Panel storage starts at 0xDC000.

Pocket code is under MPL-2.0. See LICENSE, NOTICE, LICENSING.md and LICENSES for upstream credits and terms. The platform comes from fm1-base and felucca-bsp.
