# Features

A detailed list of what the port adds for players. Some features are experimental or depend on the console model and the ROM version you launch.

## Wireless multiplayer

![Two Azahar instances connected over 3DS local wireless in a 2-player MP WAR match](images/wireless-multiplayer-azahar.png)

*Two Azahar instances connected over 3DS local wireless. Each instance renders only its own player's view fullscreen.*

- **2–4 player local wireless** with a host/join lobby. Every console must use the same ROM.
- **Per-player fullscreen rendering** — each console shows only its own player's view.
- **Per-player HUD**, scaled up, with radar dots aligned to the minimap; fullscreen Pause menu; per-player death iris.
- **Custom crosshairs in multiplayer**, with the sniper-scope UI preserved.
- **Synchronised gameplay, audio and music timing.**
- **Recovers from packet loss and host disconnects.**
- **Old 3DS and New 3DS can play together.**
- Local-only cheats, photo mode and Hold-B cutscene skip are disabled in wireless play.

## Graphics and presentation

- **Stereoscopic 3D**: 3D depth, convergence, auto-convergence, comfort target, HUD depth, crosshair follows HUD depth, and ghost reduction (contrast and black floor).
- **Widescreen** with optional centred 4:3 and black pillarboxes.
- **Cutscene framing** — original 4:3 with bars, or expanded widescreen.
- **Frame rate** — Game, 30 fps, or 60 fps interpolated.
- **Screen filters** — Off, Smooth low, Smooth high.
- **Bloom** and **vignette** (Off/Low/Medium/High).
- **2× supersampling** and **HighRes 800×240 wide mode**.
- **HD texture packs** — downloaded separately and toggled under Graphics → Display.
- **Model detail** — Original, Highest, Performance.
- **Character shadows** — on/off.
- **Off-screen culling** — Normal, Aggressive.
- **Aspect ratio** — Widescreen, 4:3.
- **Top and bottom screen brightness.**
- **Performance monitor** under Misc → Diagnostics.
- **Loading indicator.**

## Performance

### Old 3DS / Old 2DS

- Reduced graphics profile for smoother play.
- Frame interpolation off by default.
- 30 fps cap.
- Bloom off.
- Animated tails off by default.

### New 3DS

- Full graphics profile.
- More memory available for HD textures.
- Stereoscopic 3D and 60 fps interpolation.

## Audio

- **DSP audio** with NDSP and OpenDSP backends.
- **OpenDSP reverb.**
- **Music, SFX and voice volume** (0–100).
- **Audio voice count** — Full (23), Low (14), Minimal (10).

## Controls, camera and aiming

- **Control presets** — Custom, Classic, Dual-stick, Touch look, Old 3DS.
- **Full button mapping** for A/B/X/Y, L/R, ZL/ZR and D-pad.
- **Two on-screen touch buttons.**
- **Circle Pad and C-Stick deadzones.**
- **C-Stick camera mode**, plus C-Stick up/down to C-Up/C-Down.
- **Camera modes** — Original, Free orbit, Over-shoulder.
- **Camera recenter and shoulder swap bindings.**
- **Camera speed** (50–300%), **inversion** (None/X/Y/Both) and **field of view** (35–80°).
- **Aiming** — response (Smooth/Direct), inversion, swap sticks and lock-on.
- **Reticle options** — Off, Dot, Cross, Cross + dot, Circle, Circle + dot, T-shape, Diamond; six colours; opacity 10–100%.
- **Gyro aiming** — sensitivity (0–400%), response and inversion.
- **Touchscreen movement or look** mode.

## Touchscreen UI and HUD

- **HUD on the top or bottom screen.**
- **Chocolate health and money**, each with its own toggle.
- **Lives display** — Full, Icons only, Hidden.
- **Chapter text.**
- **Animated tails** using the game's bending animation.
- **Seven backgrounds** — pub floor, castle stone, castle brick, cobblestone, slate blocks, bank vault, solid dark.
- **Options button.**
- **Animated tail autosave indicator.**
- **Touchscreen settings menu** with Graphics, Controls, Audio, Trophies and Misc, with scrolling pages.

## Achievements, saves and extras

- **37 local achievements** with popups, a Trophies tab and unlock dates. No account or server.
- **Nine save-state slots.**
- **Cheats** — Invincible, Infinite lives, Max cash, Unlock chapters.
- **Photo mode** with free camera, screenshot capture and a shortcut (Off, D-Pad Right, R+D-Pad Right, L+D-Pad Down, Select).
- **Skip intro.**
- **Hold B cutscene skip.**
- **Hold SELECT** to take a screenshot.
- **Reset all options** and **reset achievements.**

## Compatibility notes

- Performance and stability are still being improved, and later chapters have not been fully tested.
- Wireless multiplayer is experimental; all consoles need the same ROM version.
- HD textures require a separate download; no game artwork, music or textures are supplied in this repository.
- Old 3DS and Old 2DS use a reduced profile by default.
