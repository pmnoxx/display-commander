# Display Commander

[![Build](https://github.com/pmnoxx/display-commander/actions/workflows/build.yml/badge.svg)](https://github.com/pmnoxx/display-commander/actions/workflows/build.yml)

Display Commander is a ReShade addon that provides in-game control over display, windowing, performance, and audio. It adds a simple UI inside the ReShade overlay to adjust borderless/fullscreen behavior, window size and alignment, monitor targeting, FPS limiting (including background caps), and per-process audio volume/mute.

Note: Applying window operations from the main thread can crash some apps. This addon performs them on a background thread.

**✅ Version Requirement**: This addon requires **stable ReShade 6.6.2** or later. The addon is now fully compatible with stable ReShade releases.

**Latest stable release**: [Latest Release](https://github.com/pmnoxx/display-commander/releases) - Compatible with ReShade 6.6.2

## 📥 Latest Builds

| Architecture | Download |
|-------------|----------|
| **x64 (64-bit)** | [zzz_display_commander.addon64](https://github.com/pmnoxx/display-commander/releases/latest/download/zzz_display_commander.addon64) |
| **x86 (32-bit)** | [zzz_display_commander.addon32](https://github.com/pmnoxx/display-commander/releases/latest/download/zzz_display_commander.addon32) |

**🐛 Latest Debug Build**: Debug build with PDB symbols for debugging and crash analysis: [Latest Debug Build](https://github.com/pmnoxx/display-commander/releases/tag/latest_debug).

### Release signing

GitHub Actions signs and verifies the x86 and x64 addons before publishing
Latest, Latest Debug, and versioned releases. These builds check their own
Authenticode signature and pinned signing certificate before startup, including
when renamed for proxy loading. Use the signed assets from Releases to run
official builds. Local and pull request builds can load unsigned for development.
Until the repository certificate variable is configured, GitHub Actions also
produces development artifacts on release refs and skips publishing releases.

The DLL's startup check uses the embedded certificate pin and works without
installing the certificate in Windows. For Windows publisher verification,
verify the self-signed certificate's SHA-256 fingerprint through a trusted
channel before adding it to your trust store.

Before enabling the release workflow, create the `display-commander-signing`
environment in **Settings → Environments**. Under **Selected branches and
tags**, allow the branch `main` and the tag pattern `v*`. Restrict creation
and updates of release tags to trusted maintainers.

Use a dedicated Display Commander code-signing certificate. To create one, run
the following in PowerShell on Windows from a private folder outside the checkout.

```powershell
$cert = New-SelfSignedCertificate -Type CodeSigningCert -Subject 'CN=Display Commander' `
    -CertStoreLocation Cert:\CurrentUser\My -KeyExportPolicy Exportable
$password = Read-Host 'Choose a PFX password' -AsSecureString
Export-PfxCertificate -Cert $cert -FilePath .\display-commander-signing.pfx -Password $password
Export-Certificate -Cert $cert -FilePath .\display-commander-signing.cer
[Convert]::ToBase64String([IO.File]::ReadAllBytes((Resolve-Path .\display-commander-signing.pfx))) | Set-Clipboard
```

Set the environment secrets `DISPLAY_COMMANDER_SIGNING_PFX_BASE64` to the
clipboard value and `DISPLAY_COMMANDER_SIGNING_PFX_PASSWORD` to the export
password. In **Settings → Secrets and variables → Actions → Variables**, set the
repository variable `DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX` to the output of
this PowerShell 7 command.

```powershell
[Convert]::ToHexString([IO.File]::ReadAllBytes((Resolve-Path .\display-commander-signing.cer)))
```

Keep the PFX private. When rotating the key, update the repository variable
and both environment secrets together. Published builds retain their original
certificate pin and can still load after that certificate expires.

## Features

### Display & window

- **Window mode**: Borderless windowed (aspect ratio or explicit width/height), borderless fullscreen, or no changes
- **Monitor targeting**: Choose which monitor to use; view current display info and refresh rate
- **Black curtain**: Optional full-screen black layers on the game monitor and/or other monitors (windowed games, multi-monitor)
- **Alignment**: Snap window to corners or center
- **Window controls**: Minimize, restore, maximize (applied on a background thread to avoid crashes)
- **Display hotkeys**: Move to previous/next monitor (Win+Left / Win+Right), move to primary/secondary (numpad +/-), minimize/restore (Win+Down / Win+Up)
- **Prevent minimize**: Option to avoid game window minimizing on alt-tab

### Performance & FPS

- **FPS limiter**: Custom limiter with foreground and optional background caps; multiple modes (e.g. OnPresentSync, Reflex, LatentSync, Safe mode)
- **Background FPS**: Optional separate FPS limit when game is in background (checkbox + slider)
- **Live indicators**: Flip state (composed/independent), VRR status, present mode (DXGI/Vulkan/OpenGL)

### Audio

- **Per-process volume**: Control game volume independently
- **Mute options**: Manual mute, mute in background, conditional background mute
- **Hotkeys**: Volume up/down, brightness up/down (configurable step)

### Latency

- **NVIDIA Reflex**: Low-latency mode integration for reduced input lag (native and configurable)
- **Inject Reflex**: Optional injection of Reflex (sleep + latency markers) for games without native Reflex
- **PCLStats (ETW)**: Optional PCLStats event reporting for Special K–style tools

### DLSS & upscaling

- **DLSS information**: Status, quality preset, scaling ratio, internal/output resolution on Main and Swapchain tabs
- **Frame Generation (FG)**: FG mode display in the OSD when DLSS-G is active
- **DLSS overrides**: Preset overrides, internal resolution scale, M–Z presets; optional hide DLSS-G from ReShade
- **VRR status**: DXGI and NVAPI VRR state (enabled/requested/possible) on Swapchain tab

### Input & hotkeys

- **Configurable hotkeys**: Full Hotkeys tab — window/display, volume, brightness, black curtain (other displays), independent window toggle, etc.
- **XInput**: Controller support and hooks for remapping / compatibility
- **Windows.Gaming.Input**: Option to suppress WGI so games use XInput (helps with continue rendering / fake fullscreen)
- **Input remapping**: Controller remapping and related presets

### Advanced & power user

- **Continue rendering in background (fake fullscreen)**: Game keeps rendering when alt-tabbed (no minimize/focus spoofing)
- **Proxy loading**: Rename the built addon (`zzz_display_commander.addon64` / `.addon32`) next to the game to one of these proxy DLL names: **dxgi.dll**, **d3d9.dll**, **d3d11.dll**, **d3d12.dll**, **ddraw.dll**, **hid.dll**, **version.dll**, **opengl32.dll**, **dbghelp.dll**, **vulkan-1.dll**, or **winmm.dll**.
- **Addon directory DLL loading**: From the same folder as the addon, **.dc64 / .dc32 / .dc / .asi** are loaded before ReShade; **.dc64r / .dc32r / .dcr** are loaded after ReShade (for addons that need the ReShade API). All of these DLLs are loaded in place; Windows keeps them locked while the game is running, so you may need to exit the game before overwriting them with newer builds.
- **NVIDIA Profile (Inspector)**: View and edit driver profile for the current game; apply as administrator
- **Clip cursor**: Option to clip cursor to game window

## Continuous Integration

GitHub Actions builds x64 and x86 on pushes and PRs and uploads the resulting addons as build artifacts. For runs that publish a release, these artifacts are unsigned inputs to the signing job. The signed, loadable addons are attached to the release.

- **Latest**: Every successful push to `main` updates the [Latest](https://github.com/pmnoxx/display-commander/releases/latest) release.
- **Latest Debug Build**: Every successful push to `main` also updates the [Latest Debug Build](https://github.com/pmnoxx/display-commander/releases/tag/latest_debug) release (debug binaries with PDB symbols).

## License

This project is distributed under the terms in [LICENSE](LICENSE). Third-party components and their notices are listed in [THIRD_PARTY_NOTICES.txt](THIRD_PARTY_NOTICES.txt).

## Credits

- ReShade and its addon SDK
- Dear ImGui (via ReShade dependencies)
- NVIDIA NVAPI headers/libs (`external/nvapi`)
- Additional third-party code under `external/` — see [THIRD_PARTY_NOTICES.txt](THIRD_PARTY_NOTICES.txt)

See `CHANGELOG.md` for version history.

---

<p align="center">
  <a href="https://ko-fi.com/pmnox" target="_blank">
    <img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support on Ko‑fi" />
  </a>
  <br/>
  <a href="https://ko-fi.com/pmnox">ko-fi.com/pmnox</a>

</p>
