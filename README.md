# Display Commander

[![Build](https://github.com/pmnoxx/display-commander/actions/workflows/build.yml/badge.svg)](https://github.com/pmnoxx/display-commander/actions/workflows/build.yml)

Display Commander is a ReShade addon that provides in-game control over display, windowing, performance, and audio. It adds a simple UI inside the ReShade overlay to adjust borderless/fullscreen behavior, window size and alignment, monitor targeting, FPS limiting (including background caps), and per-process audio volume/mute.

**Latest stable release**: [Latest Release](https://github.com/pmnoxx/display-commander/releases) - Compatible with ReShade 6.6.2+

## Installation

**With [RHI](https://github.com/RankFTW/RHI) (easiest):** it installs and updates ReShade and Display Commander for all your games.

1. Download and start [RHI](https://github.com/RankFTW/RHI/releases).
2. Choose your game in the list.
3. Under **Components**, click **Install** in the **Display Commander** row. RHI also installs ReShade if the game does not have it yet.
4. Start the game, press the **Home** key to open ReShade, and choose the **DC** tab.

**By hand:**

1. Install [ReShade](https://reshade.me) **with full add-on support** for your game, version 6.6.2 or newer.
2. Download `zzz_display_commander.addon64` (64-bit games) or `zzz_display_commander.addon32` (32-bit games) from the [latest release](https://github.com/pmnoxx/display-commander/releases/latest).
3. Put the file into the folder of the game, next to ReShade's DLL.
4. Start the game, press **Home** and choose the **DC** tab.

What is new: [release notes](RELEASE_NOTES.md).

## Features

### Display & window

- **Window mode**: Borderless windowed (aspect ratio or explicit width/height), borderless fullscreen, or no changes
- **Monitor targeting**: Choose which monitor to use; view current display info and refresh rate
- **Resolution, refresh rate and HDR**: Change them per game; a change goes back by itself after 30 seconds unless you keep it, and your desktop settings are restored when the game closes (even after a crash)
- **Black curtain**: Optional full-screen black layers on the game monitor and/or other monitors (windowed games, multi-monitor)
- **Alignment**: Snap window to corners or center
- **Window controls**: Minimize, restore, maximize (applied on a background thread to avoid crashes)
- **Display hotkeys**: Move to previous/next monitor (Win+Left / Win+Right), move to primary/secondary (numpad +/-), minimize/restore (Win+Down / Win+Up)
- **Prevent minimize**: Option to avoid game window minimizing on alt-tab

### Performance & FPS

- **FPS limiter**: Custom limiter with foreground and optional background caps; OnPresentSync or Reflex mode, plus an experimental Safe Mode
- **Background FPS**: Optional separate FPS limit when game is in background (checkbox + slider)
- **Pre-FG FPS limit**: Caps the game's real frame rate before DLSS frame generation adds frames
- **VSync**: Game setting, on, every 2nd/3rd/4th refresh, or off (DirectX 10-12 and OpenGL)
- **Flip model upgrade** (experimental): Switches DirectX 9/10/11 games to the modern flip model for lower latency, VRR and fast alt-tab
- **Graphics card on the OSD**: Temperature, clock and usage (NVIDIA only)
- **Live indicators**: Flip state (composed/independent), VRR status, present mode (DXGI/Vulkan/OpenGL)

### Audio

- **Per-process volume**: Control game volume independently
- **Mute options**: Manual mute, mute in background, conditional background mute
- **Hotkeys**: Game and system volume up/down, mute/unmute

### Latency

- **NVIDIA Reflex**: Low-latency mode integration for reduced input lag (native and configurable)
- **Inject Reflex**: Optional injection of Reflex (sleep + latency markers) for games without native Reflex

### DLSS & upscaling

- **DLSS information**: Status, quality preset, scaling ratio, internal/output resolution on the Main tab
- **Frame Generation (FG)**: FG mode display in the OSD when DLSS-G is active
- **DLSS overrides**: Render preset (the presets your DLSS version supports), quality preset, internal resolution scale
- **VRR status**: DXGI and NVAPI VRR state (enabled/requested/possible)

### Input & hotkeys

- **Cursor lock**: Keep the mouse inside the game window (released when you switch away), or always let it leave even if the game tries to trap it; useful with more than one monitor
- **Configurable hotkeys**: Full Hotkeys tab — window/display, volume, mute, black curtain (other displays), independent window toggle, etc.
- **XInput**: Controller support and hooks for remapping / compatibility
- **Windows.Gaming.Input**: Option to suppress WGI so games use XInput (helps with continue rendering / fake fullscreen)
- **Input remapping**: Controller remapping and related presets

### Advanced & power user

- **Continue rendering in background (fake fullscreen)**: Game keeps rendering when alt-tabbed (no minimize/focus spoofing)
- **More memory for 32-bit games**: After a 32-bit game crashes, offers to let it use 4 GB instead of 2 GB (asks first and keeps a backup of the game file)
- **Proxy loading**: Rename the built addon (`zzz_display_commander.addon64` / `.addon32`) next to the game to one of these proxy DLL names: **dxgi.dll**, **d3d9.dll**, **d3d11.dll**, **d3d12.dll**, **version.dll**, **dbghelp.dll**, **vulkan-1.dll**, **winmm.dll**, or **opengl32.dll**.
- **Addon directory DLL loading**: From the same folder as the addon, **.dc64 / .dc32 / .dc / .asi** are loaded before ReShade; **.dc64r / .dc32r / .dcr** are loaded after ReShade (for addons that need the ReShade API). All of these DLLs are loaded in place; Windows keeps them locked while the game is running, so you may need to exit the game before overwriting them with newer builds.

## Support

Need help or found a bug? [Create a GitHub issue](https://github.com/pmnoxx/display-commander/issues/new). Include the game name, your Display Commander and ReShade versions, and what you expected to happen. For bugs, add the steps to reproduce the problem and what happened instead.

## License

Display Commander is licensed under the [GNU Affero General Public License v3.0](LICENSE) (AGPL-3.0).

See [RELEASE_NOTES.md](RELEASE_NOTES.md) for what is new and [CHANGELOG.md](CHANGELOG.md) for every change.

---

<p align="center">
  <a href="https://ko-fi.com/pmnox" target="_blank">
    <img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support on Ko‑fi" />
  </a>
</p>