# Release notes

What matters most in each version. Every change is in the [changelog](CHANGELOG.md).

## v1.28.5
- **Controller buttons as keys** work in more games, also the arrow keys.
- **Mouse lock** goes along when the game window moves to another place or display.
- **HDR**: the automatic color space follows when the game switches HDR on or off.
- **Good to know**: "Continue Rendering" also keeps VRR (G-SYNC) on in a fullscreen game while another window is in front.

## v1.28.4
- **New: bug reports and suggestions from inside the game**, in the section "Support". No account needed.
- **Typing an FPS limit**: the number counts when you press Enter or leave the field, not with each digit.
- **FPS limit** holds in games that draw into a second window, and in more games with frame generation.
- **Mouse lock** works with two games open, and comes back after another program has freed the mouse.
- **Fewer rare crashes.**

## v1.28.3
- **Fewer rare crashes and hangs.**
- **Resolution, refresh rate and HDR** no longer go to the wrong monitor, and go back after the game in more cases.
- **Black curtain** covers the taskbars of the other displays, and goes away with the window of the game.
- **Games with "launcher" in their name** work with Display Commander.
- **DLSS override** works in more games.

## v1.28.2
- **Autofire is back** in the Controller tab, with your old settings.
- **Linux**: Game Volume and Mute work with Wine (not tested with Proton yet).
- **FPS limit** works in more games with Reflex, and is more exact with frame generation at low FPS.
- **Blocking only the mouse or only the keyboard** no longer lets clicks through or blocks the other one.
- **Release notes** button in the section "Support".

## v1.28.1
- **Games start faster**, by about a second.

## v1.28.0
- **Fewer crashes** when a game starts or closes, and games no longer freeze at the start on a busy PC.
- **Settings are kept** when you answer "no" to a game's "Really quit?".
- **FPS limit with frame generation** (DLSS, FSR, XeSS): no more doubled frame rate.
- **Higher FPS** with the DLSS options open or shown on the OSD.
- **Hotkeys are easier to set**: click one and press the new keys.
- **Resolution and HDR** go back to what they were in more cases when the game ends.
- **Removed**: Autofire, Vibration Test and Event Counters in the Controller tab.
- More than 30 smaller improvements.

## v1.27.0
- **Fewer crashes** in games with DLSS.
- **Settings are kept** when another program uses the settings file.
- **FPS limit** no longer half as high as you set it in some games.
- **Fewer short stutters.**
- More than 10 smaller improvements.

## v1.26.0
- **New: "Stuttering %" on the OSD** shows how much of the last 5 seconds was not smooth.
- **Graphics card on the OSD** (temperature, clock, usage) also works with AMD.
- **Options that cannot work in a game are hidden.**
- **Games in the background** no longer follow your mouse when "Block mouse" is on.

## v1.25.0
- **New: graphics card on the OSD**: temperature, clock and usage (NVIDIA).
- **New: VSync choice in OpenGL games**: on, reduced or off, without a restart.

## v1.24.2
- **"No thanks, hide this"** closes the "Feedback" section in all games.

## v1.24.1
- **"Feedback" is easier to see**, and disappears once you have answered.

## v1.24.0
- **New: "Feedback"**: tell us until January 14, 2027 which parts of Display Commander you use.
- **New: vote for features** on GitHub, from the "Support" section.

## v1.23.1
- **Exclusive fullscreen** comes back after you switched to another window.

## v1.23.0
- **One frame time graph** instead of two, close to what PresentMon and CapFrameX show. It works in all games.
- **New: FPS graph** of the last 15 seconds, and the **present mode** on the OSD.
- **FPS with frame generation** are shown before and after it, for example "50 -> 100".
- **Animation error** also works without NVIDIA Reflex.
- **No more frozen picture** after switching off "Prevent Tearing".

## v1.22.0
- **New: frame ready time graph** shows when the graphics card finished each frame (DirectX 11 and 12).
- **Frame time graph on the Main tab** shows the right numbers again.

## v1.21.0
- **Removed**: the warning "loaded too late".

## v1.20.1
- **Tables** in the ReShade and Controller tabs are easier to read.

## v1.20.0
- **The window remembers** the tab and the sections you had open.

## v1.19.0
- **Frame time graph is easier to read**: a scale in milliseconds, the average and the slowest frame.

## v1.18.1
- **Installed as dbghelp.dll**, it works with more programs.

## v1.18.0
- **opengl32.dll** works as a file name for Display Commander again.
- **No more crashes or missing sound** when it is installed as winmm.dll, dbghelp.dll, d3d9.dll or d3d11.dll.

## v1.17.1
- **No more crashes** with games in folders with Japanese or other non-Latin names.

## v1.17.0
- **The mouse is free** again after alt-tab with keyboard blocking on.

## v1.16.4
- **Downloads are no longer signed.**

## v1.16.3
- **Works next to another mod's dxgi.dll.**

## v1.16.2
- **Reflex FPS limit** in games with NVIDIA Streamline: you are told to switch Reflex on in the game, where it works.

## v1.16.1
- **Hotkeys** only act in the game you are in.

## v1.16.0
- **"Lock to window"** keeps the mouse inside the picture, also when the window moves.

## v1.15.0
- **New: help when a 32-bit game runs out of memory**: after such a crash, Display Commander offers to let the game use 4 GB.

## v1.14.0
- **Works again when renamed** to d3d11.dll or dxgi.dll.
- **FPS limit** goes away when you switch it off in Reflex mode.
- **No more frozen picture** with "Prevent Tearing".
- **Controller buttons** can be swapped, and keys no longer stay pressed.
- **Shared settings files** no longer get lost when several games run.

## v1.13.0
- **No more crash** while closing some older games.

## v1.12.0
- **Games close fully** instead of running on in the background.
- **The window size you pick stays** in more games.
- **Mute** also covers sounds that start later.

## v1.11.1
- **Updating from before v1.0.6**: start the game once with v1.11.0 first, or renamed settings go back to their defaults.

## v1.11.0
- **No more crash** in old DirectX 9 games when you switch back to them with "Continue Rendering" on.

## v1.10.0
- **FPS counter** no longer shows twice as much in OpenGL and Vulkan games.
- **Borderless fullscreen and window size** work in more games.
- **The mouse** is free while the game is in the background.
- **No more crash** while closing some games.

## v1.9.0
- **New: "Suggest a feature"** in the "Support" section.

## v1.8.0
- **New: resolution, refresh rate and HDR for each game.** Everything goes back when the game closes, and a change you do not confirm goes back after 30 seconds.

## v1.7.1
- **No more freeze** with input blocking or "Continue Rendering in Background" in some games.

## v1.7.0
- **New (experimental): flip model upgrade for DirectX 9 games**: lower latency, VRR and fast alt-tab.
- **Options that do nothing in DirectX 9 games are hidden.**

## v1.6.0
- **New (experimental): flip model upgrade for DirectX 10 and 11 games**: lower latency, VRR and fast alt-tab in borderless windows.

## v1.5.0
- **New: FPS limit before frame generation**, for the frames the game makes itself.
- **FPS limit** is right when another mod sets 3x to 6x frame generation.

## v1.4.0
- **Works without the Microsoft Visual C++ runtime**, which some games do not install.

## v1.3.1
- **"Report issue"** fills in the game and your system for you.

## v1.3.0
- **New: "Report issue"** in the "Support" section.

## v1.2.0
- **VSync choice is back**: on, every 2nd to 4th refresh, or off.

## v1.1.0
- **Borderless fullscreen** fills the screen in games that start in a window.
- **No more crash or freeze** after alt-tab in some games.

## v1.0.10
- **Installed as a DLL**, it works together with RenoDX and other add-ons again, and with ReShade's own Vulkan installation.

## v1.0.9
- **Works with MFG Unlocker** when installed as dxgi.dll.
- **New: a message** when Display Commander gets stuck while it starts.

## v1.0.8
- **Games no longer hang at the start** together with MFG Unlocker.

## v1.0.7
- **Settings are saved more safely**: a crash keeps the last good file.

## v1.0.6
- **"Cursor lock"** is one choice now: game default, lock to window or always free.

## v1.0.5
- **Cursor lock** works while several games run.

## v1.0.4
- **Works in folders with Chinese and other non-English names.**

## v1.0.2
- **Frames are counted once** in all OpenGL games.

## v1.0.1
- **"Window Mode"** does what its label says again.
- **Frames are counted once** in OpenGL games.

## v0.15.9
Everything new since v0.14.20:
- **Simpler window**: the sections are always there, you no longer have to switch them on first.
- **ReShade, Audio and Controller** are on from the start.
- **Sharp picture** on screens with Windows scaling: Windows no longer enlarges the picture of the game.
- **Removed**: the switches for resolution, HDR, VSync, texture filtering and flip mode, the Latent Sync limiter, and the graphics card values on the OSD.

## v0.14.20
Everything new since v0.13.189:
- **New: processor usage and graphics card temperature on the OSD.**
- **Only one version**: "Lite" is gone; instead you switch off the parts you do not need.
- **DLSS is found in more games**, also when Display Commander starts late.
- **No more crash** with NVIDIA Smooth Motion.
- **"Performance overlay" is now called OSD.**

## v0.13.189
Everything new since v0.12.630:
- **New: modules**: parts like Audio can be switched on and off.
- **New: "Unclip Cursor"** lets the mouse leave the window of the game.
- **Tidier overlay**: names and values in two columns, with short, full or no names.
- **New on the overlay**: resolution, and how often the FPS limiter is late.
- **DLSS presets** set in the NVIDIA driver are shown.
- **Frame generation 5x and 6x** are shown correctly.

## v0.12.630
Everything new since v0.11.0:
- **New: brightness and AutoHDR.**
- **New: "Games" tab** with your running games and favorites.
- **New: "Hotkeys" tab.**
- **New: NVIDIA driver settings** of a game can be changed in Display Commander.
- **FPS limiter for OpenGL games.**
- **DLSS**: see what the game uses, and choose another preset.
- **One folder for all settings**, if you want: no more settings files in the folders of the games.

## v0.11.0
- **New: Vulkan games**, with FPS limiter, frame times and lower latency.
- **New: DLSS and frame generation** are shown in the window and on the overlay.
- **New: "ReShade" and "Addons" tabs.**
- **New: frame time graph and VRR status** on the overlay.
- **New: "Clip cursor to game window"** keeps the mouse inside the game.
- **Fewer crashes**, and games no longer lose your input.
