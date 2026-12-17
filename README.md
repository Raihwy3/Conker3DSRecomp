# Conker: 3DS Recomp

A work-in-progress Nintendo 3DS port of [CBFD-Recompiled](https://github.com/sciaschi/CBFD-Recompiled), using [rt64-3ds](https://github.com/oneup03/rt64-3ds) and N64ModernRuntime.

Performance and stability still need work. Later chapters have not been fully tested. A small animated tail on the lower-left of the top screen indicates game-save writes (don't get scared by it).

## Features

- **Wireless multiplayer** — 2–4 player local wireless with a host/join lobby; each console renders only its own player's view fullscreen; per-player HUD, pause menu and death effect; custom crosshairs; synchronised gameplay and audio; host-disconnect recovery; Old/New 3DS cross-play.
- **Stereoscopic 3D and widescreen** — depth, convergence, auto-convergence, comfort target, HUD depth, crosshair and ghost reduction; widescreen with optional centred 4:3 and cutscene framing.
- **Frame rate and image quality** — Game/30 fps/60 fps interpolated modes, screen filters, bloom, vignette, 2× supersampling and HighRes wide mode.
- **HD textures and performance options** — HD texture packs, model detail (Original/Highest/Performance), character shadows, off-screen culling (Normal/Aggressive) and aspect ratio.
- **Audio** — DSP audio with NDSP/OpenDSP backends, OpenDSP reverb, separate music/SFX/voice volumes and audio voice count.
- **Controls and camera** — presets (Custom/Classic/Dual-stick/Touch look/Old 3DS), full button mapping, deadzones, free-orbit/over-shoulder camera, field of view, gyro aiming, eight reticle options and touchscreen movement/look.
- **Touchscreen UI** — health, money, lives, chapter text, animated tails, seven backgrounds, options button and a full settings menu.
- **Achievements and saves** — 37 local achievements, nine save-state slots, and reset options.
- **Cheats and photo mode** — Invincible, Infinite lives, Max cash, Unlock chapters; photo mode with free camera, screenshots and a configurable shortcut.
- **Quality of life** — skip intro, Hold-B cutscene skip, loading indicator, animated tail autosave indicator and Hold SELECT screenshot.
- **Old 3DS / Old 2DS** — reduced graphics profile, 30 fps cap, bloom off and animated tails off by default.
- **New 3DS** — full graphics profile, HD textures, stereoscopic 3D and 60 fps interpolation.

See [docs/FEATURES.md](docs/FEATURES.md) for the full feature list.

## Screenshots

![Two Azahar instances connected over 3DS local wireless in a 2-player MP WAR match](docs/images/wireless-multiplayer-azahar.png)

*Two Azahar instances connected over 3DS local wireless. Each instance renders only its own player's view fullscreen.*

## Install

1. Copy the release ZIP’s `3ds` folder to the root of your SD card.
2. Put your legally backed-up US retail ROM in `/3ds/ConkerRecomp/`, named `CBFD.z64`.
3. Start **Conker: 3DS Recomp** from Homebrew Launcher.

The Uncensored ROM can also be placed there as `CBFDUncensored.z64`. The launcher lets you choose which ROM to start. All versions share saves and settings.

For translations, place `CBFDfr.z64` (French), `CBFDes.z64` (Spanish), `CBFDptbr.z64` (Brazilian Portuguese), `CBFDru.z64` (Russian) or `CBFDde.z64` (German) in the same folder, then choose **Translations** at startup.

For **wireless multiplayer**, press **Y: WIRELESS** on the Select Version screen, then Host or Join. Every console must use the same ROM.

For **HD textures**, press **X: HD** on the Select Version screen to download the latest HD texture pack, then toggle **HD textures** under Graphics → Display. The texture pack is not included in this source repository.

No ROM or extracted game artwork, music or textures is supplied in this source repository. The interface reads its game artwork from your ROM.

## AI Usage Disclaimer

AI coding tools were used during the development, porting, debugging, testing, and documentation of the Nintendo 3DS platform layer (`platform/3ds/`) and project organization. All changes are compiled with standard toolchains and verified via automated checks, emulator runs, and real Nintendo 3DS hardware testing.

## Build and updates

See [Building](docs/BUILDING.md) for the required tools and ROM-based build steps, and [Updates](docs/UPDATER.md) for release packaging and the optional startup updater.

A standalone HOME Menu [CIA build](docs/CIA.md) can use the same SD folder. Its updater downloads CIA packages for installation with FBI.

## Credits and licences

See [Credits](CREDITS.md) and [Licences](NOTICE.md). The combined program uses GPLv3 because it links N64ModernRuntime. MIT and other dependency licences remain in effect for their respective files. The original game is not covered by these licences.

## Support my work

If you enjoy my ports and mods and would like to support my future projects, you can now do so through Ko-fi! Donations are 100% optional, and my projects will remain freely available til the end of the world.

[![Ko-fi](https://img.shields.io/badge/Ko--fi-Support%20me-FF5E5B?logo=ko-fi&logoColor=white)](https://ko-fi.com/raihwy3)
