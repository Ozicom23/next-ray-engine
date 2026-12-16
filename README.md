<p align="center"><img src="docs/splash.png" width="500" alt="neXt-Ray x64 / DX12"></p>

<p align="center"><a href="https://ko-fi.com/ozicom23"><img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support me on Ko-fi"></a></p>

# neXt-Ray Engine

neXt-Ray is a new engine for S.T.A.L.K.E.R. Anomaly and [G.A.M.M.A.](https://github.com/Grokitach/Stalker_GAMMA)
It replaces the game's exes and leaves your modlist as it is. You get more fps, fewer stutters, faster loading and
lower memory use.

It is built on [Modded Exes](https://github.com/themrdemonized/xray-monolith) by themrdemonized, the engine GAMMA
ships with, so everything Modded Exes has is still here. neXt-Ray 0.3.0 is based on the Modded Exes of GAMMA 0.9.5.1
with Screen Space Shaders 24 (branch `dev-mt`, commit
[`f72d391f`](https://github.com/themrdemonized/xray-monolith/commit/f72d391f2b3c4de8e8013470dc0ae9ecc888f062),
15 December 2026).

## Compatibility

- **Mods** (scripts, configs, textures, shaders): anything that works with GAMMA should work with neXt-Ray, since it
  is the same game with a different engine.
- **Mods that ship their own exes** (for example xrRazom co-op): these won't work. They need their own engine, and
  installing them would replace neXt-Ray.

## Install

neXt-Ray 0.3.0 needs GAMMA 0.9.5.1 with Screen Space Shaders 24, as the GAMMA launcher installs it since
14 December 2026. On the Steam Deck or a Mac, follow the
[Steam Deck guide](docs/steam-deck/README.md) or the [Mac guide](docs/mac/README.md) instead (GAMMA and neXt-Ray from
scratch).

1. Download the latest zip from [Releases](../../releases).
2. Move two things out of your `Anomaly` folder into a backup folder outside it: `bin\AnomalyDX11AVX.exe` and the
   `gamedata` folder. GAMMA keeps its engine's scripts and shaders loose in `gamedata`, and loose files override
   neXt-Ray's.
3. Extract the zip into your `Anomaly` folder. It adds `bin\AnomalyDX11AVX.exe`, `bin\AnomalyDX12AVX.exe`, the DLSS,
   XeSS and Streamline DLLs, a newer `d3dcompiler_47.dll` and the engine's gamedata
   (`db\mods\00_modded_exes_gamedata.db0`).
4. Add the DX12 exe to Mod Organizer: the executables list (the gears icon) > Add > Title `Anomaly (DX12-AVX)`,
   Binary `Anomaly\bin\AnomalyDX12AVX.exe`.
5. Start `Anomaly (DX12-AVX)` from Mod Organizer. DX11 is `Anomaly (DX11-AVX)`, as before.

Your saves, settings and modlist stay as they are. Only AVX exes are included.

**After a GAMMA update:** it can put GAMMA's own engine and its `gamedata` folder back and remove the DX12 entry from
Mod Organizer. Move the new `gamedata` folder into your backup (replacing the older one) and do steps 3 and 4 again.

**Uninstall:** delete `bin\AnomalyDX12AVX.exe` and `db\mods\00_modded_exes_gamedata.db0`, then put the backed-up
exe and `gamedata` folder back.

neXt-Ray is not part of GAMMA: please don't report its problems to GAMMA's support, open an issue here instead.

## Features

### General optimization
<p align="center"><img src="docs/img/engine_comparison.png" width="900" alt="The same place on GAMMA's engine and on neXt-Ray, with the performance overlay of each"></p>

The same place with the same settings (1720x1046, full textures, no upscaler, no frame generation) on GAMMA 0.9.5.1's
engine and on neXt-Ray's DX12 renderer, on a Mac (averages of 7 screenshots over 30 s):

| | GAMMA engine | neXt-Ray | |
|---|---|---|---|
| FPS | 77 | 85 | +10% |
| 1% low FPS | 60 | 70 | +17% |
| CPU time per frame | 9.36 ms | 7.35 ms | -21% |
| GPU time per frame | 13.01 ms | 11.75 ms | -10% |
| Draw calls | 3900 | 2651 | -32% |
| Triangles | 2.90 M | 2.42 M | -17% |
| VRAM | 10.94 GB | 3.6 GB | -67% |

For the same picture neXt-Ray needs a third fewer draw calls (hidden objects are skipped), a fifth less CPU time per
frame and about a third of the video memory. On the Steam Deck the difference decides whether the game runs at all:
with full textures GAMMA's engine fills the Deck's graphics memory while loading this save and stops.

GPU occlusion culling, tree batching, cached shadows, multithreaded culling, background Lua garbage collection, a
faster LuaJIT and A-Life work spread over several frames. The heaviest scripts and shaders of GAMMA's mods run
cheaper versions, without touching the mods' files. The image stays the same.

### Faster game startup, level transitions (fade to black) and loading
<p align="center"><a href="docs/img/transition_comparison.mp4"><img src="docs/img/transition_comparison.gif" width="720" alt="The same level transition on GAMMA's engine (28.7 s) and on neXt-Ray (12.8 s)"></a></p>

Up to ~2.5x faster loading on level transitions, with no loading screen (measured on GAMMA 0.9.5). Above: the same transition on GAMMA's
engine (28.7 s) and on neXt-Ray (12.8 s), from the fade to black to the new level on screen.

Starting the game is about 2x faster too: from launch to a loaded save takes ~150 s on GAMMA's engine and ~76 s on
neXt-Ray on the same machine (launch to the main menu 107 s against 56 s, loading the save 42 s against 20 s).

### Texture streaming
Textures load when they are needed instead of all at once: in the comparison above the game uses 3.6 GB of video
memory instead of 10.94 GB. How much it saves depends on the location.

### Steam Deck preset
<p align="center"><a href="https://www.youtube.com/watch?v=iWOeuRe3ifY"><img src="docs/img/steam_deck_video.jpg" width="720" alt="Video: STALKER GAMMA with neXt-Ray on a Steam Deck (opens on YouTube)"></a></p>

<p align="center"><sub>Actual performance and quality are higher: Steam's recording takes a hit on both.</sub></p>

One switch for the Steam Deck (Options > Video > Advanced) that lowers the settings whose loss is hard to see on its
800p screen: smaller shadow maps, distant sun shadows redrawn less often, ambient occlusion and reflections at half
resolution, fewer shadow and indirect light samples, 8x anisotropic filtering. Turning it off puts your previous
values back. With it and FSR Balanced, a flight over the Cordon village runs at about 50 fps on the Deck.

### DirectX 12
<!-- screenshot -->
A new DX12 renderer. It is the main renderer: new features are made for it first. DX11 is still included for older
PCs and gets some of the updates, but not all of them (no frame generation, XeSS or neXt-Ray's upscaler, for example).

### Performance overlay
<p align="center"><img src="docs/img/performance_overlay.png" width="720" alt="The detailed performance overlay on a Steam Deck: FPS, frame times, CPU, GPU and memory on the left with the GPU passes below, the Lua time of each mod and script loading times on the right"></p>

A built-in overlay with FPS, frame times, CPU and GPU time and video memory (`perf_overlay compact`, `graph` or
`detailed` in the console). `perf_overlay_mods` adds the Lua time of each mod per frame and how long each took to load.

### Upscaling and frame generation
Set in Screen Space Shaders 24's own menu: MCM > Screen Space Shaders > Upscalers.

- **DX12:** the menu runs neXt-Ray's NVIDIA DLSS 4 or AMD FSR 3.1 in Screen Space Shaders 24's upscaling step, and
  adds Intel XeSS (Options > Video > Advanced) and FSR and XeSS frame generation.
- **DX11:** the menu runs Screen Space Shaders 24's own FSR 3 and DLSS.

**DLSS on Linux (Proton):** add `PROTON_ENABLE_NVAPI=1` to the game's Steam launch options
(`PROTON_ENABLE_NVAPI=1 %command%`). Without it the DLSS option isn't offered in game.

### Gamepad (in progress)
Every button can be rebound in Options > Modded Exes > Controls > Gamepad.

<p align="center"><img src="docs/img/gamepad_wheel.png" width="720" alt="The radial wheel in game: weapon and device slots around the ring, mod actions on the buttons listed beside it"></p>

<p align="center"><img src="docs/img/gamepad_controls.png" width="900" alt="The default gamepad layout: what each button does pressed, held, tapped twice and with LT held, and the controls in menus"></p>

## More
- [Features](docs/FEATURES.md): the full list, with console commands and defaults

## Remote console

For scripted tests: start the game with `-dbg -remote_console`. It runs the commands written to
`appdata/remote_cmd.txt` (one per line) and writes its state to `appdata/remote_status.txt`. Extra commands:
`rc_wait <s>`, `rc_wait_level <s>`, `rc_clear`, `rc_silent_level_changers 1`. `tools/remote_console.sh` wraps it
(launch, load a save, send commands, time a level transition).

## License

The X-Ray engine source is GSC Game World's, under its [license](License.txt): non-commercial use only. Third-party
code keeps its own license (`src/3rd party`).
