# Changelog

## v1.28.5
- [bugfix] **Controller buttons mapped to keys** - Some games did not recognise these keys, or took the arrow keys, Home, End and Delete for keys of the number pad. They now get the same as from a real keyboard.
- [bugfix] [ui] **Schedule present start** - Greyed out while "Native frame pacing" is on: it has no effect then.
- [bugfix] **Mouse lock and moving the window** - When the game window moves to another place or display, the area that the game locked the mouse to goes along. Before, the mouse could stay locked to the old place.
- [bugfix] **Automatic color space** - It follows when the game switches HDR on or off while it runs.
- [bugfix] [ui] **Note about the NVIDIA app** - "NVIDIA App DLSS override detected" no longer appears while the game's own DLSS file is in use.
- [bugfix] **Suppress Windows Gaming Input** - Some Unity games were not recognised as such, so the option for Unity games had no effect.
- [bugfix] **Memory use** - With an FPS limit, a little memory was lost for every new thread in games that make new threads all the time.
- [compatibility] **Videos in some games** - Display Commander no longer loads into the separate program that plays them (crs-video.exe).
- [ui] **Continue Rendering** - The tooltip now says that it also keeps VRR (G-SYNC) on in a fullscreen game while another window is in front.
- [ui] **FPS limits are written alike** - "144 FPS" instead of "144.000 FPS", and the background limit shows its decimals when it has some, for example 59.94.
- [bugfix] **Keys stayed pressed after Alt+Tab** - With "Continue Rendering", the game did not notice that you let go of a key or a mouse button while another window was in front. They are released when you leave the game now.

## v1.28.4
- [new feature] [ui] **Bug reports and suggestions without an account** - Two new boxes in the section "Support" send your text from inside the game, with the game's name and your system if you leave that ticked. Nothing is sent before you press the button.
- [bugfix] [ui] **Typing a number into a slider** - After Ctrl+click, each typed digit counted at once: on the way to 144 the game ran at 14 FPS. The number now counts with Enter or when you leave the field, and Escape keeps the old one.
- [bugfix] **Mouse lock with two games open** - A game in the background could free the mouse that was locked in the game in front.
- [bugfix] **Lock to window** - The mouse is locked again within a second when another program has freed it.
- [bugfix] **Pace generated frames** - It no longer works against NVIDIA Reflex when Reflex is the FPS limiter; the option is hidden then.
- [bugfix] **Log file** - It no longer fills up in games that change the frame generation factor all the time.
- [bugfix] **FPS limit in menus with frame generation** - In some games only half of the set FPS could be reached while the game had paused frame generation.
- [bugfix] **Games with two windows** - When a game draws into a second window, for example a map, the FPS limit holds for the game's own window. Before, both windows shared it.
- [bugfix] **Possible crashes** - When a game asks DLSS for a value without a name, and a few other rare ones.
- [bugfix] [compatibility] **DLSS override** - Games with a newer Streamline than Display Commander knows get their own DLSS settings, not a cut-off copy.
- [ui] **Feedback** - The answers can also tell which game you play: the box for your system now sends the title of the game's window and the name of its exe too. It stays off until you tick it.

## v1.28.3
- [bugfix] **Possible crashes and hangs** - Six rare ones: when a game starts, when it makes a new window or graphics device, with the keyboard in use while the graphics are restarted, when the sound output of the game is changed, and when the game closes.
- [bugfix] [ui] **Display settings on the wrong monitor** - A resolution, refresh rate or HDR choice could go to the other monitor when the game moved there just before the click.
- [bugfix] **Resolution and HDR after the game** - When Windows could not go back to the old setting at "Cancel", it stayed changed also after the game had ended. Display Commander now tries again when the game closes.
- [bugfix] **Black curtain (other displays)** - It now covers the taskbars of the other displays too, and goes away when the window of the game is gone.
- [bugfix] **Unplugged monitor** - It could stay in the list of displays until you opened the window of Display Commander, and the game could be moved to where no monitor is. A new window of the game no longer gets the size of the old one when no monitor can be read.
- [bugfix] **Games with "launcher" in the name of their exe** - Display Commander did nothing at all in them. Only names that end with it count as a launcher now.
- [bugfix] [compatibility] **DLSS override** - A game that only looks up the version of its DLSS file could lose DLSS or crash afterwards.
- [bugfix] [compatibility] **DLLs** - Names with letters like ü or € are read correctly, and a game gets the right error when a DLL is missing.

## v1.28.2
- [new feature] [ui] **Autofire is back** - "Autofire Settings" in the Controller tab works as before 1.28.0, with the settings you had.
- [new feature] [ui] **Release notes** - A button in the section "Support" opens the most important changes of each version in your browser.
- [new feature] [compatibility] **Linux: Game Volume and Mute** - They work with Wine, about a second after the game has opened its sound. Not tested with Steam's Proton yet. System Volume still has no effect there.
- [bugfix] **FPS limit in games with incomplete Reflex support** - The limit did nothing in games that tell Reflex when a picture is shown, but not when a frame begins.
- [bugfix] **Stuck at a few FPS after a low limit** - With frame generation and a limit of about 10 to 20 FPS, for example in the background, the game could stay at 5 to 10 FPS for a long time after the limit was raised or the game was in front again. Such low limits are also met exactly now.
- [bugfix] **FPS limit with FSR or XeSS frame generation at low FPS** - Below 60 shown FPS the limit was exceeded for a moment every second.
- [bugfix] **Blocked mouse or keyboard** - With only the mouse blocked, double clicks and mouse buttons still reached some games. With only the keyboard blocked, some games lost the mouse buttons. Movement that came together with a released button got through.
- [bugfix] **Possible crashes** - When Windows reports an error while a game reads the mouse, or while the displays are listed.
- [bugfix] [ui] **Latency on the OSD** - It could show a huge number for a moment in games that do not send every Reflex marker.

## v1.28.1
- [bugfix] [performance] **Games start faster** - Display Commander made every start of a game about one second longer.

## v1.28.0
- [bugfix] [critical] **Crashes at the start and at the end** - With Display Commander installed twice, or switched off in ReShade's list of add-ons, a wrong box "ReShade Version Incompatible" came up at every start and the game crashed when it was closed. In rare cases, a game with the video memory shown on the OSD crashed when you closed it. Two possible crashes are fixed as well: in the first minute of a game, and with the Hotkeys tab open.
- [bugfix] [critical] **Settings got lost** - After you had answered a game's "Really quit?" with no, nothing was saved any more and the game could freeze.
- [bugfix] [performance] **Frozen at the start on a busy PC** - When something else used the whole processor while a game started, the game could stand still for a minute or longer.
- [bugfix] **Short stutters** - Errors that a game or a mod handles by itself were treated like a crash, each time with a short stutter.
- [bugfix] [compatibility] **Crash reports** - When a game crashes, its own crash report comes up again, and the log of Display Commander is complete.
- [bugfix] [ui] **Hotkeys are easier to set** - Click a hotkey in the Hotkeys tab and press the new keys, or press "Edit" and type it. Hotkeys with Ctrl, Shift or Alt are recorded correctly now, and "Cancel" no longer sets the left mouse button. No hotkey acts any more while you type into a text field of ReShade or Display Commander.
- [settings] **Hotkeys for the window** - All games share them now, like the other hotkeys. The one for the other display does nothing on PCs with one display, where it changed the window mode.
- [bugfix] **Continue Rendering in Background** - It stopped working when you switched it off and on again, and when the game opened a new window.
- [bugfix] **Window size and "Always On Top"** - The aspect ratios 4:3, 3:2 and 16:10 with the full width of the display gave a 16:9 window. "Prevent Always On Top" did nothing without a window mode. With Windows scaling above 100% the window of some games was resized again and again. In games that draw into a part of their window, the picture stays in its place.
- [bugfix] **Black curtain** - "Black curtain (other displays)" also covered the display with the game, covered the wrong area after a change of displays or resolution, and was not offered to new users. It no longer takes the keyboard away from the game.
- [bugfix] **Resolution, refresh rate and HDR go back to what they were** - Now also when the game is ended while Display Commander asks whether to keep the change, when you changed two displays, and when two games use HDR at the same time. A mode that you did not keep is not used at the next start, and "Default" really leaves the resolution alone.
- [bugfix] [ui] **Choosing a display, resolution or HDR** - The chosen display was forgotten when it was switched off once. "Force On" for HDR did nothing after HDR was changed outside of Display Commander, and some resolutions were not set after a refresh rate had been picked. Two displays of the same model can be told apart, and refresh rates are written the same way everywhere. "Resolution: Default" together with a chosen refresh rate no longer brings the old resolution back.
- [bugfix] **Volume and mute** - They also work when the game plays on another output device. A game that you muted in the volume mixer of Windows stays muted, and no game is left muted there after it was closed in the background. The volume of a channel applies to all sounds of the game, and switching the "Audio" module off really switches it off.
- [bugfix] **NVIDIA Reflex** - In games that switch Reflex on only once, at the start, it stayed off. The FPS limiter mode "Reflex" did nothing together with "Game Defaults". In Vulkan games the setting "Off" and this limiter mode work now. "Suppress Reflex Sleep" no longer stays active while it is hidden.
- [bugfix] **FPS limit with DLSS frame generation** - After a new resolution or a new window, the game could show twice as many frames as the limit allows.
- [bugfix] **FPS limit with FSR and XeSS frame generation** - In games with NVIDIA Reflex, twice as many frames as the limit were shown. The limit now counts the shown frames, as with DLSS frame generation.
- [bugfix] **NVIDIA driver settings** - Display Commander created a permanent profile for the game in the settings of the NVIDIA driver, just because its DLSS options were shown. It no longer does.
- [bugfix] [ui] **DLSS information** - The preset is shown with its name instead of a large number, also the one you chose for all games in the NVIDIA app. DLSS is no longer shown as on after the game switched it off, or as off while it is on.
- [bugfix] [ui] **FPS limiter section** - The lines about Reflex show what is really running, and there is no red "FAIL" when Reflex is only switched off in the game. The help texts are written for users now, and the preset that is really the default is marked as such.
- [bugfix] [ui] **The window of Display Commander fits the screen** - It was taller than a 1920x1080 screen, so its end could not be reached. Long warnings and a button at the edge are no longer cut off, and drop-down lists have their reset button again.
- [bugfix] [ui] **Buttons on the Main tab** - "Log" opens the right file, and "Minimize Window" works in games that run in a window. "Apply Changes" and the OSD row "Sim Start to Present Latency" are gone: the button did nothing, and the row showed something else.
- [bugfix] **FPS limit 1% off** - On PCs where Windows uses another clock ("useplatformclock") the FPS limiter and the FPS counter were a little wrong.
- [bugfix] [compatibility] **Settings of ReShade** - Display Commander changed ReShade's screenshot folder and update check back at every start, and could cut off long lists of shader folders. It leaves them alone now.
- [ui] **Autofire is gone** - The "Autofire Settings" in the Controller tab have been removed.
- [ui] **"Vibration Test" and "Event Counters" are gone** - Both have been removed from the Controller tab. "Vibration Amplification" stays.
- [ui] **"Use Streamline proxy for FPS limiter" is gone** - This option for the FPS limiter preset "Custom" never had an effect.
- [bugfix] **Default shortcuts with the Home button** - "Enable Default Gamepad Chords" was ticked, but the shortcuts only worked with "Enable Gamepad Remapping" ticked too. They work by themselves now: Home shows and hides Display Commander, Home + Menu the OSD, Home + View takes a screenshot. Untick "Enable Default Gamepad Chords" in the Controller tab if you do not want them.
- [bugfix] **Back to "No changes"** - When you set "Window Mode" back to "No changes", the game gets its title bar, size and place back. The window stayed borderless until the next start.
- [bugfix] **Your own shortcuts for mute and volume** - Shortcuts that you had set in a version before the Audio module were ignored. They are used again.
- [bugfix] [ui] **DLSS resolution ratio** - The slider in "DLSS Control" went down to 0, but values up to 0.30 had no effect. It begins at 0.30 now and shows "Off" there.
- [bugfix] [compatibility] **Switching off groups of hooks** - In the section [DisplayCommander.HookSuppression] of DisplayCommander.ini, "WindowsMessageHooks=1" did nothing. It works now. "ApiHooks", "DxgiFactoryHooks", "TimeslowdownHooks", "DebugOutputHooks" and "SlProxyDxgiSwapchainHooks" never had an effect and are gone; the other switches stay as they are.
- [bugfix] [ui] **Editing controller buttons** - A default shortcut that you deleted came back at the next start. "Edit" ignored "Enabled", and with another button it left the old entry in the list. Changing the list during the game could crash it. A shortcut for the volume keeps its action when you edit it with the Audio module switched off, and a button that has an entry already gets a warning before the old one is replaced.
- [bugfix] **Controller** - "Block gamepad" also stops the vibration, and works with the Controller module switched off. "Swap A/B Buttons" had no effect in games that read the controller in an older way. "Suppress Windows Gaming Input" hides only controllers from the game, no longer other parts of Windows. Unticking "Enable XInput Hooks" works at once. Controller shortcuts no longer act while another program is in front and the gamepad is blocked, and button prompts of games no longer switch to the controller while it lies unused.
- [bugfix] [performance] **DLSS options cost FPS** - On NVIDIA graphics cards the open "DLSS Control" and OSD settings, and the "SR preset" and "RR preset" rows of the OSD, made every frame about 1 ms longer. Now it is about 0.3 ms at most.
- [bugfix] [ui] **"Animation error" on the OSD** - It started with up to 1000 ms after it was switched on and took a long time to come down. It is right from the start now.
- [bugfix] **Moving the game to another display** - In borderless fullscreen, a game that you move to another display, for example with Win+Shift+Right, now stays there. "Target Display" is "Automatic: the display the game is on" until you choose one. If you had chosen a display in an older version, choose it again.
- [bugfix] **Windows that are not the game** - Start pictures, settings windows and error messages of a game keep their size and title bar in the borderless modes.
- [bugfix] [compatibility] **Fullscreen** - Exclusive fullscreen works again in Vulkan games that switch to it themselves. The desktop gets its own resolution back after the game ends, and with the chosen display switched off, no other display is changed.
- [bugfix] **FPS limiter** - It also works in games that used Direct3D 9 before they started with DirectX 11 or 12, and its quick buttons fit the display the game is on. The preset "Low-latency V2" works in more games. The background FPS limit is greyed out while the FPS limit is off, because it does nothing then.
- [bugfix] **"Block mouse" and "Block keyboard"** - Each one blocks only what it says, also in games that ask for both at once. Blocking works in more games, and without ReShade no game loses its keyboard any more. "Lock cursor to window" holds when a game allows the cursor a larger area.
- [bugfix] [ui] **Sticks in the Controller tab** - The sliders of one stick no longer change the other one. After centering a stick, it reaches its full range again. Sliders that do nothing with "Circular Processing" are hidden, and with nothing changed the sticks stay exactly as they are.
- [bugfix] [ui] **Controller settings** - They are saved at once, also when the game crashes later, and so are the boxes under "Modules". "Default Input Method" is used for new entries. Default shortcuts that you have changed survive switching them off and on. The Home button also opens Display Commander without "Hold Mode".
- [bugfix] [ui] **Sound bars on the OSD** - The box "Overlay" beside "Enable Audio" shows the volume bars on the OSD. It did nothing before. Of two audio devices with the same name, both can be chosen.
- [bugfix] [ui] **Folder buttons** - The buttons for the screenshots folder and the game folder open the right folder in all games.
- [bugfix] [ui] **"Hold Mode" of controller shortcuts** - It is only shown for keys, for other targets it never did anything.
- [bugfix] [compatibility] **Games with a start window** - Without ReShade, hotkeys and window modes also work in games that show a start window first.
- [bugfix] [compatibility] **Names with letters that are not English** - Folders with such names open, the ReShade tab works, and "Add Folder" for DLSS files creates them with the right name.
- [bugfix] [ui] **Values on the OSD** - "Lat." and the VRR rows no longer keep an old value, and the Reflex rate is right from the start. "VRAM" says that it is the memory of this game, not of the whole graphics card.
- [bugfix] **"Output Device"** - It works on Windows 10 too.
- [bugfix] [compatibility] **Launchers and other programs** - A game started by a launcher that also uses Display Commander gets its own ReShade folder. Small programs that belong to a game no longer hang when they end, and recordings of other performance tools are no longer stopped.
- [bugfix] [performance] **"Reshade DLL" cost FPS** - The open section no longer lowers the FPS.

## v1.27.0
- [bugfix] [critical] **Crash with DLSS** - Games with DLSS could crash while they were closing, and some DirectX 11 games with DLSS crashed at the start. With your own DLSS files ("DLSS Override"), a game could crash later, and in games that load DLSS in an older way the files were not used.
- [bugfix] [critical] **Settings got lost** - This happened after the settings file had been changed with some text editors, and when another program was using it while the game started.
- [bugfix] [settings] **"Per game folders"** - When you switch it on, every game keeps the settings it had. Games that are installed in a folder with the name "Game" no longer share their settings.
- [bugfix] [settings] **Comments in settings files** - A comment behind a value in hotkeys.toml, chords.toml or global_overrides.toml does no harm any more.
- [bugfix] **Hotkey 1 or 0** - A hotkey that is only the key 1 or 0 is still there after a restart.
- [bugfix] **FPS limit was half as high** - In games that check in every frame whether their window can be seen, the limit was half of what you had set and the FPS counter showed twice as much.
- [bugfix] [compatibility] **Fullscreen with a window mode** - Games that choose a display for fullscreen no longer get an error, and games that ask on which display they are fullscreen always get an answer.
- [bugfix] **Other windows of the game** - With a window mode, tool windows and other windows of a game can be maximized again.
- [bugfix] [compatibility] **"High DPI scaling" of Windows** - Display Commander no longer replaces what you had set there for a game.
- [bugfix] **No more wrong question about 4 GB** - Some 32-bit games that were closed normally got the question whether to let them use more memory, as if they had crashed.
- [bugfix] **Screen saver** - "Prevent display sleep & screensaver" also stops the screen saver of Windows while you play with a controller.
- [bugfix] [ui] **"Resolution" on the OSD** - The checkbox in the OSD settings did nothing while "Display Settings" was open.
- [bugfix] [ui] **"Input Method" of controller shortcuts** - A number typed into this slider, or a wrong one in the settings file, could crash the game.
- [bugfix] [compatibility] **Options that did nothing in some games** - Some games load the libraries of Windows or the graphics driver in a way that Display Commander did not notice.
- [bugfix] [performance] **Short stutters** - Some games ask Windows for the same thing again and again, which made Display Commander read files or fill its log each time. It no longer does, also when the settings file cannot be written.
- [bugfix] **Names with a percent sign** - Such a name of a folder, file or window could garble the log or crash the game.

## v1.26.0
- [new feature] [ui] **Stuttering on the OSD** - The OSD can show how much of the last 5 seconds went into frames that took much longer than the others (2.5 times the average), like "Stuttering" in CapFrameX: tick "Stuttering %" in the OSD settings on the Main tab. 0% is smooth.
- [bugfix] [ui] **"Late frames" on the OSD was wrong** - With some settings of the FPS limiter it showed 100% although the game easily kept up with the limit, and it showed 0% when the graphics card was late. It now counts the frames that came more than 10% later than the limit asks for, from the same frame times as the graph.
- [new feature] [ui] **AMD graphics cards on the OSD** - "GPU" on the OSD (temperature, clock and usage) works with AMD graphics cards too.
- [ui] **Only what can work** - Options that cannot do anything in the current game are hidden: Reflex, "DLSS Control", "Show latency" and the DLSS rows of the OSD settings when the game does not run on an NVIDIA graphics card, unless the game really uses them. The DLSS options and "Animation error" are also hidden in Direct3D 9 and OpenGL games, and "Inject Reflex" in Vulkan and Direct3D 10 games, where it never had an effect.
- [bugfix] **Games in the background followed your mouse** - With "Continue Rendering in Background" on, some games kept turning the camera with your mouse while you used another program, although "Block mouse" was set to "When game is not focused". They no longer do.
- [bugfix] [ui] **VSync choice was missing in many OpenGL games** - "VSync" from version 1.25.0 did not appear in OpenGL games that open their window in the older way: the section said "unavailable due to ReShade bug!" instead. The reduced steps (every 2nd to 4th refresh) are only rough in OpenGL, that is up to the graphics driver: use the FPS limit for an exact frame rate.
- [bugfix] [ui] **One switch for each tab** - "Show Controller Tab" and "Show ReShade Tab" in the "Modules" section of the Main tab did nothing: these tabs follow the "Tab" checkbox beside the module. They are gone now, and so is "Show All Tabs", which only brought the Hotkeys tab back.
- [bugfix] [ui] **PCs with two graphics cards** - "GPU" and "VRAM" on the OSD show the graphics card that the game uses, for example in laptops.

## v1.25.0
- [new feature] [ui] **Graphics card on the OSD** - The OSD can show the temperature, clock and usage of your graphics card: tick "GPU" under "GPU & memory" in the OSD settings on the Main tab. Only for NVIDIA graphics cards.
- [new feature] **VSync choice in OpenGL games** - "VSync" under "VSync & Tearing" works in OpenGL games now: always on, reduced (every 2nd to 4th refresh), or off, without restarting the game. How exactly the reduced steps are kept is up to the graphics driver; in a window it can be one step less.

## v1.24.2
- [ui] **No feedback? No problem** - If you do not want to answer, press the new button "No thanks, hide this" in the "Feedback" section: it disappears in all games and nothing is sent. If you only close the section, it is closed in all games too, and you can still answer later.

## v1.24.1
- [ui] **"Feedback" stands out** - The section is green now. Once you have sent your answers it disappears, in all games.

## v1.24.0
- [new feature] [ui] **Feedback until January 14, 2027** - Tell us which parts of Display Commander you use, in the new "Feedback" section at the end of the Main tab: tick them and press "Send feedback". You can also say whether the Controller tab and the ReShade tab should go, whether you want to try version 2.0 with its new FPS limiter, and mention bugs or wishes. The controller features (stick settings, button remapping, autofire, Home button shortcuts) may be removed in a later version if hardly anybody uses them, so please vote if you do. Only your answers, the version of Display Commander and a random number (so that everyone counts once) are sent, plus your Windows version, graphics card and graphics API if you tick that, and only when you press the button. No account is needed.
- [new feature] [ui] **Vote for features** - New button in the "Support" section of the Main tab. It opens the list of ideas on GitHub, where you can vote for new features or for removed ones to come back. "Suggest a feature" now adds your idea to that list.

## v1.23.1
- [bugfix] **Exclusive fullscreen did not come back** - With the window mode "No changes", a game that lost exclusive fullscreen or did not get it at the start (for example because you had switched to another window) could not get it again until it was restarted.

## v1.23.0
- [ui] **One frame time graph** - The OSD had two frame time graphs, now there is one. It shows when each frame was ready to be displayed, so it is close to what PresentMon and CapFrameX show. It works in all games, also Vulkan. With DLSS frame generation it no longer shows spikes that are not on the screen. When the graphics driver limits the frame rate (for example NVIDIA's low latency mode with G-SYNC), it no longer hides uneven frames in DirectX 11 and 12 games.
- [new feature] [ui] **FPS graph** - New OSD graph of the frame rate over the last 15 seconds. With frame generation a second line shows the frames the game makes itself. Turn it on with "Show FPS graph" in the OSD settings on the Main tab.
- [ui] **FPS with frame generation** - The OSD shows both numbers in one line, for example "50.0 -> 100.0 fps": the frames the game makes itself and all frames shown. Works with DLSS, FSR and XeSS frame generation. The separate "Native FPS" is gone.
- [new feature] [ui] **Present mode** - The OSD can show how Windows really puts the frames on the screen, for example "HW: Independent Flip" or "Composed: Flip". It replaces "Presentation model".
- [new feature] [ui] **Animation error in games without Reflex** - It now also works without NVIDIA Reflex in DirectX 10, 11 and 12 games and in some Vulkan games, as long as frame generation is off, and is close to what PresentMon and CapFrameX show.
- [bugfix] **Frozen picture after switching off "Prevent Tearing"** - When it was on at the start of the game and you switched it off while playing, the picture could freeze as soon as the window size or the resolution changed.
- [bugfix] [ui] **No more boxes over the OSD graphs** - When the mouse was over an OSD graph, a small box with numbers came up, also while playing. Now it only does while the Display Commander window is open.
- [removal] [ui] **"Frame Time Mode" removed** - The frame time graph no longer needs this choice.

## v1.22.0
- [new feature] [ui] **Frame ready time graph** - A new graph for the OSD that shows when the graphics card has finished each frame, for DirectX 11 and 12 games. If it is spiky while the frame present time graph is flat, the graphics card finishes frames unevenly, which can make a VRR (G-Sync / FreeSync) display flicker. Turn it on with "Show frame ready time graph" in the OSD settings on the Main tab.
- [ui] **Frame time graph is now called "Frame present time"** - It shows when the game sends each frame to be displayed, which is not when the graphics card has finished it. With frame generation it shows only the frames the game made itself. The tooltip explains the difference.
- [removal] [ui] **"Show native frame time graph" removed** - The frame present time graph now shows the same thing.
- [bugfix] [ui] **Frame time graph on the Main tab** - It showed wrong numbers (0.01 ms instead of 10 ms).
- [bugfix] [ui] **"Display Timing (GPU Completion)" removed** - This frame time mode no longer did anything and stopped the frame time graph. If you had it selected, the graph works again.

## v1.21.0
- [ui] **"Loaded too late" warning removed** - The Main tab no longer shows "Display Commander was loaded too late for DLSS information to be displayed (consider loading DC as a DLL proxy)".

## v1.20.1
- [bugfix] [ui] **Tables in the ReShade and Controller tabs** - The add-on list and the controller remappings have striped rows, and the columns of the add-on list can be resized by dragging.

## v1.20.0
- [ui] [settings] **Display Commander remembers what you had open** - The selected tab and the opened and closed sections are the same after restarting the game.

## v1.19.0
- [ui] **Easier to read frame time graph** - The graph on the OSD now has a scale in milliseconds with grid lines, shows the average and the slowest frame, and zooms in so small changes are visible. The newest frame is now on the right.
- [bugfix] **"Reflex rate not detected: TODO FIXME" is gone** - When the monitor's refresh rate was not known yet, this message showed under the FPS limit buttons. The buttons now look the refresh rate up themselves.
- [cleanup] **Download is now built for speed instead of small size** - The files are about 17% larger. Nothing else changes.

## v1.18.1
- [compatibility] **Display Commander installed as dbghelp.dll works with more programs** - It now also works with programs that use the Windows debugging tools.

## v1.18.0
- [new feature] **opengl32.dll works as a file name for Display Commander again** - Only for games that use OpenGL, and how well it works differs per game.
- [bugfix] [compatibility] **Some programs did not start with Display Commander under a Windows DLL name** - Display Commander now also passes on less common Windows functions that were missing, so games and mods that need them can start.
- [bugfix] [critical] **Crashes or missing sound with Display Commander installed as winmm.dll, dbghelp.dll, d3d9.dll or d3d11.dll** - Under some of these names Display Commander passed certain calls on to Windows incorrectly. 64-bit games using winmm.dll could lose sound, and 32-bit games could crash. The other DLL names were not affected.

## v1.17.1
- [bugfix] [critical] **Games in folders with Japanese or other non-Latin names** - In such folders the Addons tab list of loaded ReShade modules, the DLSS information and the ReShade config backup at exit could crash the game, and the Open Game Folder, Config and Log buttons opened the wrong place. These now work in any folder, and also when your Windows user name uses such characters.

## v1.17.0
- [bugfix] **Mouse no longer stays locked to the game after alt-tab** - With keyboard blocking set to Always (or the ReShade or Display Commander window open), games that keep the mouse inside their window (for example Styx) could keep it locked there after you switched to another program. The mouse is now free as soon as the game is in the background.

## v1.16.4
- [removal] **Downloads are no longer signed** - Display Commander downloads no longer carry a signature, and Display Commander no longer checks its own signature when it starts. It loads the same way whether or not the file was changed.

## v1.16.3
- [bugfix] [compatibility] **No picture with another mod's dxgi.dll in the game folder** - With Display Commander installed as d3d11.dll (or another DLL name) next to a different mod's dxgi.dll, the game often started without ReShade and Display Commander seeing it, or bypassed the other mod. Both mods now load together reliably.

## v1.16.2
- [bugfix] [compatibility] **Reflex FPS limit did nothing in games with NVIDIA Streamline** - In games such as Like a Dragon Gaiden, the Reflex FPS limiter with Inject Reflex let the game run uncapped. These games have Reflex in their own graphics settings, so Display Commander no longer injects it there and the Display Commander window tells you to turn on Reflex in the game. The default FPS limiter works as before.

## v1.16.1
- [bugfix] **Hotkeys acted in a game in the background** - With two games running, a game whose Display Commander window was left open also reacted to hotkeys pressed in the other game. Hotkeys now only work in the game you are in.

## v1.16.0
- [bugfix] **Lock to window let the mouse reach the title bar and stayed behind when the window moved** - The mouse is now kept inside the game picture only, without the title bar and borders. When the window moves or changes size (Win+arrow keys, the window size options, dragging it), the locked area moves with it.

## v1.15.0
- [new feature] **Fix offered when a 32-bit game runs out of memory** - When a 32-bit game crashes and Windows lets it use only 2 GB of memory, Display Commander asks whether it should let the game use 4 GB. Yes keeps a copy of the original game file next to it (ending in .dc_backup) and changes one setting in the game file. A game update or a Steam file check undoes the change, and games with anti-cheat may refuse the changed file (put the backup back then). Seen in The Swapper with ReShade at 4K.

## v1.14.0
- [bugfix] [critical] **Display Commander did nothing when renamed to d3d11.dll or dxgi.dll** - Since v1.13.0, some games (Godstrike) started without the overlay and without any Display Commander feature when it was installed this way. It works again. Installed as a ReShade add-on, it was not affected.
- [bugfix] **FPS limit stayed on after you switched it off** - With the Reflex limiter mode, unticking the FPS limiter kept the last limit. It is now removed.
- [bugfix] **Picture froze with Prevent Tearing** - In some games (Godstrike), switching Prevent Tearing on or off and then changing the window size stopped the picture. The game now keeps running.
- [bugfix] **Controller button remapping** - Swapping two buttons (A to B and B to A) works. Shortcuts with the Home button work while Home is hidden from the game. Keys no longer stay pressed after you let go or the controller disconnects, and they are no longer typed into another program while the game is in the background.
- [bugfix] **DLSS quality override** - It no longer switches DLSS on in games where you turned DLSS off (Pragmata).
- [bugfix] [settings] **Shared settings files** - Saving hotkeys, controller shortcuts or global overrides could lose the file, or undo changes made in another running game or by hand. Drop-down settings in default_settings.toml were ignored; they are now used.
- [ui] **Reflex choices that do nothing are hidden or explained** - DirectX 9 and OpenGL games no longer offer Inject Reflex, and the Reflex limiter mode tells you when the game does not use Reflex.
- [removal] **opengl32.dll is no longer listed as a file name for Display Commander** - It stopped working in an earlier version. For OpenGL games, use winmm.dll or install it as a ReShade add-on.

## v1.13.0
- [bugfix] **Crash while closing a game** - Fallout (and possibly other older games) could crash in the background each time you closed it. It now closes cleanly.

## v1.12.0
- [bugfix] **Games that stayed running after you closed them** - Closing the window of some games (Like a Dragon Gaiden) made the window disappear, but the game kept running in the background. It now closes fully.
- [bugfix] **Window size in more games** - Some games (Like a Dragon Gaiden) went back to their own window size right after you picked one in Display Commander. The size you pick now stays.
- [bugfix] **Mute** - In games that start a second sound stream later (Crimson Desert), part of the sound could still be heard with mute on. It is now muted too.

## v1.11.1
- [settings] [cleanup] **Settings from versions before v1.0.6 are no longer converted** - If you update from a version older than v1.0.6, settings that were renamed in v1.0.6 (such as the FPS limit) go back to their defaults. To keep them, start the game once with v1.11.0 first.

## v1.11.0
- [bugfix] **Crash in old games when you switch back to them** - With Continue Rendering on, Fallout and similar Direct3D 9 games in exclusive fullscreen could crash when you switched to another window and back. These games cannot render in the background, so Continue Rendering now leaves them alone. Pick a borderless window mode to keep them running in the background.

## v1.10.0
- [bugfix] **FPS shown twice as high in OpenGL and Vulkan games** - The FPS counter and frame time graph counted every frame twice in these games (for example 288 instead of 144 in The Swapper). The FPS limit itself was already correct.
- [bugfix] **Window size and borderless fullscreen in The Swapper and similar games** - Some games kept their old window size when you picked a window mode or size, so the window was a little larger than the screen or did not shrink. The size you pick is now used.
- [bugfix] **Games that insist on their own fullscreen size** - Display Commander no longer tries to resize the window dozens of times per second in games like Hollow Knight. Switch such a game to windowed mode to use a smaller window.
- [bugfix] **Borderless fullscreen in Dishonored, Styx and similar games** - The window no longer keeps changing size, the taskbar stays hidden, and the ReShade overlay and effects show up in fullscreen.
- [bugfix] **Mouse stuck in the game window in the background** - With Continue Rendering on, some games (for example Styx) kept the mouse locked to their window while you worked in another program. The mouse is now free whenever the game is not in front.
- [bugfix] **Crash when closing a game** - Some games showed a crash while closing with Display Commander loaded.

## v1.9.0
- [new feature] [ui] **Suggest a feature from the main tab** - The *Support* section now has a *Suggest a feature* button next to *Report issue*. It opens a new GitHub feature request in your browser with a few questions and your game, GPU, Windows and version info filled in. Nothing is sent until you submit it there.

## v1.8.0
- [new feature] **Change resolution, refresh rate and HDR per game** - Display Settings now has **Resolution**, **Refresh rate** and **HDR (Windows)** next to Target Display. A change asks "Keep?" and goes back by itself after 30 seconds if you do not accept, so a mode your monitor cannot show fixes itself. Accepted choices are saved per game and applied every time the game starts. When the game closes, even if it crashes or is killed, your desktop resolution, refresh rate and HDR are put back as they were. If the game itself asks Windows for a different resolution, it gets the one you picked.

## v1.7.1
- [bugfix] [hooks] **Possible freeze with input blocking or "continue rendering in background"** - When Display Commander hid a window message from a game that only peeks at its message queue, the game could freeze. Hidden messages are now removed from the queue.

## v1.7.0
- [new feature] [experimental] **Flip model upgrade for DirectX 9 games** - The **Flip model upgrade** option (VSync & Tearing, red, off by default, needs a game restart) now also works in DirectX 9 games, such as Dead Island: the game switches to the modern flip model for lower latency, VRR and fast alt-tab, and runs in a borderless window instead of exclusive fullscreen. Some games may have problems with it; turn it off if a game misbehaves.
- [ui] **DirectX 9 games no longer show options that do nothing there** - Reflex (the FPS limiter mode choice and its warning, Inject Reflex), DLSS Control, Show latency and Animation error are hidden in DirectX 9 games, and VSync & Tearing no longer shows a meaningless "Present mode: Other" line.
- **Bug reports on GitHub** - Issues are now open on the GitHub page (https://github.com/pmnoxx/display-commander/issues): report bugs and ask for features there.

## v1.6.0
- [new feature] [experimental] **Flip model upgrade** (issue #3) - A new option under VSync & Tearing (red, off by default, needs a game restart) switches DirectX 10/11 games that use the older presentation method to the modern flip model, for lower latency, VRR and fast alt-tab in borderless windows. Unlike the old "EnableFlipChain" option, it also works in games that draw in sRGB colors, such as Dead Island Definitive Edition, which failed to start with the old option; colors stay correct. The game then runs in a borderless window instead of exclusive fullscreen (exclusive fullscreen showed a black screen after alt-tab). It is shown only for games that need it. Some games may still have problems with it; turn it off if a game misbehaves.

## v1.5.0
- [new feature] **Pre-FG FPS limit** (issue #10) - When a game uses DLSS frame generation, the FPS limiter shows a second limit (with its own on/off checkbox, off by default) that caps the game's own (real) frame rate before generated frames are added. For example, 30 with 4x frame generation gives 120 FPS on screen. Once turned on it stays visible and also works while frame generation is off, like a normal FPS limit, so menus and loading screens before frame generation starts are capped too. It works together with the normal FPS limit; the lower of the two wins.
- [bugfix] **FPS limit is correct with multi frame generation set by another mod** (issue #10) - With MFG Unlock (or a similar mod) forcing 3x-6x, the limiter thought the game ran 2x and the on-screen frame rate ended up far above the limit (for example 180 FPS with a 60 FPS limit at 6x in Crimson Desert). The limit is now kept.

## v1.4.0
- [bugfix] [critical] **Display Commander now loads on PCs without the Microsoft Visual C++ runtime** (issue #13) - In games that do not install it, such as Like a Dragon: Gaiden, Display Commander failed to load and wrote no log (ReShade.log showed "error code 126"). It no longer needs the runtime installed.

## v1.3.1
- [improvement] **Report issue fills in the report for you** - The new GitHub issue opens with the game, store, graphics card and driver, Windows, Display Commander and ReShade versions already filled in, plus short questions to answer. Nothing is sent until you submit it.

## v1.3.0
- [new feature] **Report an issue from the main tab** - A new *Support* section has a *Report issue* button that opens a new GitHub issue in your browser.

## v1.2.0
- [new feature] [bugfix] **VSync option is back** (issue #11) - The main tab again has a VSync choice: game setting, on, every 2nd/3rd/4th refresh, or off. "Off" no longer breaks games that did not ask for tearing (black or white screen, or "present failed" in RE Engine games such as Pragmata); in those games VSync is simply turned off, without tearing.

## v1.1.0
- [bugfix] **Borderless fullscreen in games started windowed** (issue #14: Dishonored, Styx: Master of Shadows, Deadfall Adventures and other Unreal Engine 3 games) - The game now fills the screen at full resolution instead of showing a smaller picture inside the fullscreen window.
- [bugfix] [critical] **Path of Exile 2: crash or freeze after alt-tab or switching fullscreen** - Fixed.

## v1.0.10
- [bugfix] [compatibility] **RenoDX and other add-ons with Display Commander as a proxy DLL** - Since v1.0.9 the proxy exports `ReShadeRegisterAddon` / `ReShadeUnregisterAddon` (for MFG Unlocker). Add-ons built with ReShade's standard header (e.g. RenoDX) pick the first loaded DLL with those two exports as "ReShade" and look up every other ReShade function there, so with Display Commander loaded first they failed to register. The proxy now exports and forwards the whole ReShade add-on API (events, overlays, config, log, ImGui table, effect runtime), plus `DXGIDisableVBlankVirtualization`, which RenoDX checks before it can set the HDR color space of a Vulkan swapchain.
- [compatibility] **ReShade installed as a global Vulkan layer** - When ReShade's Vulkan layer (`VK_LAYER_reshade`, e.g. `C:\ProgramData\ReShade\ReShade64.json`) is registered and enabled, Display Commander loads that ReShade DLL instead of its own copy. The Vulkan loader then reuses the same ReShade, so the layer no longer aborts with "Another ReShade instance was already loaded" and Vulkan games stay on Vulkan instead of falling back. If the layer's DLL cannot be loaded, Display Commander uses its own ReShade as before.

## v1.0.9
- [compatibility] **MFG Unlocker with DC as `dxgi.dll`** - When Display Commander is the game-folder `dxgi.dll`, it now also exports `ReShadeRegisterAddon` / `ReShadeUnregisterAddon` (forwarded to the real ReShade DLL). MFG Unlocker only treats a local `dxgi.dll` as valid for its menu if that same file looks like ReShade; without these exports its UI never attached (`mainGraphicsImports=0`). ReShade module discovery (including `reshade.hpp`'s checker and Display Commander's scans) ignores Display Commander's own DLL so API calls still bind to real ReShade.
- [new feature] [compatibility] **DllMain attach watchdog (30s)** - When Display Commander starts loading, a background thread waits up to 30 seconds for DLL startup to finish. If startup is still running (for example stuck under Windows' loader lock), a message box warns that Display Commander is stuck and points you at `DisplayCommander.log`. Normal loads are unaffected.

## v1.0.8
- [bugfix] [critical] [compatibility] **Hang at startup with MFG Unlocker (`version.dll`)** - Display Commander no longer calls ReShade config overrides from Early init inside `DllMain`. That path could deadlock under Windows' loader lock when another injector such as MFG Unlocker was loaded as `version.dll` (game process stayed alive with almost no CPU and never finished starting). The same overrides still run from `OnInitEffectRuntime` once a ReShade runtime exists.
- [bugfix] [compatibility] **Startup log no longer stays empty under DllMain** - While Display Commander is still attaching, log lines are written and flushed on the calling thread instead of only sitting in the writer queue (that thread cannot run under the loader lock). Boot stages get a local timestamp, are mirrored into the Games-folder `DisplayCommander.log`, scan common proxy slots (`dxgi` / `version` / …), and record who called `ExitProcess`.

## v1.0.7
- [settings] **Safer DisplayCommander.ini saves** - Settings changes no longer rewrite the ini on every toggle or slider tick. Edits stay in memory and are written a few seconds later on a background thread (or when you close the ReShade overlay / exit cleanly). A crash while the overlay is open keeps the previous file, so a bad change is less likely to stick. Symlinked ini files are updated in place instead of being replaced by a rename.
- [settings] **Symlink-safe hotkeys/chords writes** - `hotkeys.toml` and `chords.toml` use the same rule as the ini: if the path is a symlink, Display Commander writes through the link in place instead of creating a `.temp` file and renaming over it.
- [cleanup] **Config writer lives on its own thread file** - The code that writes `DisplayCommander.ini` sits in its own worker. Changing a setting still updates memory immediately and the file still follows a few seconds later (or when the overlay closes). The frame that draws the UI does not write the file.

## v1.0.6
- [ui] [bugfix] **Cursor lock** - The "Clip Cursor" / "Unclip Cursor" checkboxes under Input Control are now one "Cursor lock" choice: **Game default**, **Lock to window**, **Always free** (same settings, nothing to migrate). A change applies at once; made while the ReShade overlay or the Display Commander window is open (ReShade keeps the cursor free then), it applies one frame after they close. Game default now puts back the game's own cursor clip, and opening the ReShade overlay no longer makes Display Commander forget it.
- [settings] [cleanup] **Config keys in PascalCase** - All `snake_case` keys in `DisplayCommander.ini` are renamed to PascalCase, with dots grouping related keys (e.g. `fps_limit` -> `FpsLimiter.TargetFps`, `show_fps_counter` -> `Overlay.ShowFpsCounter`, `mute_in_background` -> `MuteInBackground`, `dlss_override_enabled` -> `DlssOverride.Enabled`), so the file no longer mixes naming styles. Module registry keys in `[Modules_<id>]` sections become `Enabled` / `ShowTab` / `ShowInOverlay`. Old keys in an existing `DisplayCommander.ini` (and the two chord keys in `chords.toml`) are renamed automatically on load, keeping their values, so no old entries are left behind. The `_doff` / `_don` / `_def_off` suffixes are dropped from key names. Same names as in the Display Commander 2 module settings.

## v1.0.5
- [bugfix] [hooks] **Clip Cursor with several games running** - Clip Cursor now holds in the foreground game while other games run. The cursor clip is system-wide. In the background game, ReShade's input blocking (asked for by Display Commander's "in background" keyboard / mouse blocking) cleared it on every frame; Display Commander no longer asks ReShade to block input in the background, its own hooks still do. Releasing the clip (focus loss, Unclip Cursor, input blocking) now only frees a clip this game still has in force, never another game's, even when the rectangles match. With Unclip Cursor on, the game's `ClipCursor` call is swallowed instead of passed on.

## v1.0.4
- [bugfix] [compatibility] **Unicode game install paths** - Display Commander now loads in games installed under folders with non-ASCII names (e.g. Chinese). Boot log, config and log files are opened with wide paths instead of ANSI strings.

## v1.0.2
- [bugfix] **OpenGL frame counted twice (remaining cases)** - Completes the v1.0.1 fix: the end-of-frame step still ran twice per frame during the first second of an OpenGL game, in FPS limiter safe mode with On Present Sync, and in DXGI / Vulkan games that also have an OpenGL window. It now runs once per frame in all cases.

## v1.0.1
- [bugfix] [ui] [settings] **Window Mode labels match the selected mode** - Since v0.12.175 the **Window Mode** dropdown labels were shifted against the stored setting: *Prevent exclusive fullscreen / no resize* selected borderless fullscreen, *Borderless fullscreen* selected aspect ratio, and *Borderless windowed* selected prevent-only. Each label now selects its own mode. The default settings template uses the same mapping and the real key name `WindowMode`.
- [bugfix] **OpenGL frame counted twice** - In OpenGL games the end-of-frame step ran twice per `SwapBuffers`, so the frame counter advanced 2x, per-frame module work ran twice and frame-time statistics got a near-zero sample every frame. It now runs once. (The FPS cap itself was not affected.)

## v0.15.9
- [bugfix] [ui] **Hide FPS limiter preset without native Reflex** - The **FPS limiter preset** dropdown is shown only when native Reflex frame pacing is in sync, so it no longer appears in games that do not use native Reflex.

## v0.15.8
- [cleanup] [build] **Latest release description** - The rolling [Latest](https://github.com/pmnoxx/display-commander/releases/latest) GitHub release now has the same kind of notes as Latest Debug (version, commit, file list).
- [removal] [build] **latest_build GitHub release removed** - CI no longer publishes the rolling `latest_build` tag. Use [Latest](https://github.com/pmnoxx/display-commander/releases/latest) or workflow artifacts instead.
- [new feature] [ui] **Background daemon stub** - On game start, Display Commander copies itself to `%LocalAppData%\Programs\Display_Commander\daemon\<hash>_<exe>\dc_64.dll` (or `dc_32.dll`) and starts a rundll32 watcher with the game PID. That process writes its PID to `daemon.txt`, reads a named shared-memory block from the game (`screen_id`, size, restore flags), waits until the game exits (checks every second), logs that the game terminated, then exits. Advanced tab **Daemon** shows whether it is running. This is a stub for later features.

## v0.15.7
- [new feature] [ui] **DPI Scaling (AppCompat)** - On game start, Display Commander marks the current executable as High DPI aware in Windows (`HKCU\...\AppCompatFlags\Layers`, `HIGHDPIAWARE`) so Windows does not bitmap-scale the game. Advanced tab **DPI Scaling** shows whether that flag is set. Takes effect the next time the game launches.

## v0.15.6
- [bugfix] [settings] [ui] **Fix reflex implementation** - Fix bug in reflex implementation.

## v0.15.5
- [removal] [settings] **Disable DPI scaling removed** - Removed **`features/dpi/`**, the **`DisableDpiScaling`** config setting, and startup AppCompat / per-monitor DPI awareness changes.

## v0.15.4
- [cleanup] [build] **`DC_INTERNAL_MODULES` removed** - Built-in modules (ReShade add-ons tab, Audio, Controller) are always registered; the CMake option and preprocessor guards are gone.
- [removal] [settings] [ui] [hooks] **Enable Flip Chain removed** - Removed the DXGI swapchain upgrade that forced legacy present modes to FLIP_DISCARD (`EnableFlipChain` setting), its VSync & Tearing checkbox, and create-time buffer-count / present-mode changes in `OnCreateSwapchainCapture2`. Games now keep the DXGI swapchain mode they request.
- [removal] [settings] [ui] [hooks] **D3D9 FLIPEX upgrade removed** - Removed **Enable Flip State**, the D3D9-to-D3D9Ex create-device upgrade, and the create-swapchain changes that forced D3D9 games to FLIPEX. D3D9 games now keep the swap effect and device type they request.

## v0.15.3
- [bugfix] [ui] **FPS limiter preset dropdown restored** - The **FPS limiter preset** combo is visible again in **DC's fps limiter** mode even when native Reflex markers are not in sync yet, so you can choose a preset before pacing activates.

## v0.15.2
- [settings] [ui] **Modules enabled by default** - ReShade, Audio, and Controller modules now start enabled for new configs (no saved `Modules_*` `enabled` key yet). Existing saved module toggles are unchanged.
- [removal] [build] **Legacy lite release filenames removed** - CI and GitHub releases no longer attach duplicate `zzz_display_commander_lite.addon64` / `.addon32` copies of the main addon. Use `zzz_display_commander.addon64` / `.addon32` instead.
- [removal] [settings] [ui] **No Render / No Present in Background removed** - Removed dead `no_render_in_background` and `no_present_in_background` settings, their FPS limiter checkboxes, and the Background Toggle hotkey. Runtime power-saving hooks were removed earlier; these options no longer had any effect.
- [removal] [ui] **DXGI Control panel removed** - Removed the Main tab **DXGI Control** collapsible section (HDR10 / scRGB color fix checkbox). The `AutoColorspace` setting and runtime auto color-space logic are unchanged; configure via config or per-game defaults.
- [ui] **Simplify UI** - Always show Control Panels when modules are enabled.
- [ui] **Buttons** - Move buttons such as minimize to bottom.

## v0.15.1
- [removal] [settings] [ui] [hooks] **Flip Metering NVAPI tracking removed** - Removed DXGI Control Flip Metering status, the `allow_nvapi_d3d12_setflipconfig` setting, session counters (`g_nvapi_d3d12_setflipconfig_seen` / `_suppressions`), and optional SetFlipConfig suppression in `NvAPI_QueryInterface`. NVAPI now passes through all QueryInterface IDs unchanged.
- [removal] [settings] [ui] **Anisotropic filtering / texture filtering removed** - Removed sampler override settings (`force_anisotropic_filtering`, filter upgrade toggles, `max_anisotropy`, `force_mipmap_lod_bias`) from main and experimental tab settings, the DXGI Control **Texture Filtering** panel, and default-settings template comments. Runtime sampler hooks were already removed earlier.
- [removal] [settings] **CPU cores affinity removed** - Removed the `cpu_cores` setting, `UpdateCpuCoresMaximum`, and continuous-monitoring logic that limited the game process to the first N CPU cores via `SetProcessAffinityMask`.
- [removal] [settings] [ui] **Buffer count override removed** - Removed the swapchain backbuffer count combo (`buffer_count_override`), its DXGI Control UI, and create-time override logic for D3D9, DXGI, OpenGL, and Vulkan. **Enable Flip Chain** (Advanced) may still adjust buffer count when upgrading to flip model.
- [removal] [settings] [ui] **Force Flip Discard upgrade removed** - Removed the FLIP_SEQUENTIAL to FLIP_DISCARD swapchain upgrade option (`force_flip_discard_upgrade`), its DXGI Control UI subsection, status tracking globals, and create-time upgrade logic. **Enable Flip Chain** (Advanced) still upgrades legacy flip models separately.
- [removal] [settings] [ui] **Max frame latency override removed** - Removed the runtime `SetMaximumFrameLatency` combo (No override / 1–16), its `max_frame_latency_override` setting, per-swapchain apply logic in `OnPresentUpdateBefore`, and the DXGI Control UI.
- [removal] [settings] [ui] **DXGI VSync override removed** - Removed the runtime DXGI Present SyncInterval override (No override / Force ON / 1/2–1/4 / FORCED OFF dropdown), its `vsync_override` setting, and Present-hook logic that forced sync interval and tearing flags. DXGI games now use the game's own VSync setting; **Prevent Tearing** is unchanged.
- [ui] [settings] **Main tab optional panels always shown** - Audio Control, window actions, Input Control, DLSS Control, and DXGI Control are always visible on the Main tab (Audio Control still requires the audio module). Removed Advanced Settings toggles and the related `show_main_tab_*` settings.
- [removal] [hooks] **CBT injection service removed** - Removed the WH_CBT desktop hook service (`start_service` / `CBTProc` exports), injectee minimal-guest attach path, injection whitelist (`injection_list.txt`), and related process-attach branching. Display Commander no longer installs global CBT hooks or tracks injection success via the service PID file.
- [removal] [ui] [settings] **DXGI refresh rate monitor removed** - Removed the background RefreshRateMonitor thread that measured display Hz from swap chain GetFrameStatistics, along with DXGI refresh rate / VRR overlay rows, their checkboxes and settings, Present-hook signaling, the Debug "DXGI refresh" tab, and the `enable_dxgi_refresh_rate_vrr_detection` advanced setting. NVAPI VRR status in the overlay is unchanged.
- [removal] [ui] [settings] **GPU utilization & temperature overlay removed** - Removed the NVAPI-based GPU engine utilization and GPU temperature readouts from the performance overlay, along with their "GPU util" / "GPU temp" checkboxes and settings. These metrics were NVIDIA-only and are better read from other tools; removing them simplifies the overlay and drops the periodic NVAPI queries.
- [removal] [settings] [ui] **Auto enable Windows HDR removed** - Removed automatic Windows HDR on game start and revert on exit, the related `auto_enable_windows_hdr` setting, and ReShade `LoadFromDllMain` merging for early load.
- [removal] [settings] [ui] **Override HDR metadata removed** - Removed the MaxCLL/MaxFALL HDR10 metadata override (`auto_apply_maxmdl_1000_hdr_metadata`) and swapchain `SetHDRMetaData` injection on init.
- [removal] [ui] **Resolution HDR controls removed** - Removed Windows HDR capability status and manual Enable/Disable HDR buttons from the Resolution widget.
- [removal] [settings] [ui] **Frame timeline bar removed** - Removed the OSD frame timeline bar (`show_frame_timeline_bar`), its Important Info debug view, and timeline rendering code.
- [removal] [settings] [ui] **Resolution Control removed** - Removed the Main tab Resolution Control section, display resolution/refresh apply and restore on exit, auto-apply on start, and related widget/settings/helpers code (`resolution_widget`, `display_restore`, `display_initial_state`, `resolution_helpers`).
- [removal] **Windows HDR control removed** - Removed `display/hdr_control` (manual Windows HDR on/off via DisplayConfig advanced color APIs); no remaining callers after prior HDR UI removals.
- [removal] [settings] [ui] **Latent Sync FPS limiter removed** - Removed VBlank scanline sync limiter mode (`LatentSync`), scanline offset / vblank divisor settings, and related `latent_sync_limiter` / `vblank_monitor` code. FPS limiter modes are now Default (OnPresent sync) and Reflex only.
- [removal] [settings] [ui] **PresentMon minimal ETW removed** - Removed built-in Win32k ETW flip-state tracing (`presentmon_minimal_etw`), the VSync & Tearing enable checkbox, OSD flip-state line, and related settings (`present_mon_etw_enabled`, `show_overlay_presentmon_flip`). Use the optional **PresentMon** external module when `DC_EXTERNAL_MODULES` is enabled.
- [removal] **GPU completion monitoring thread removed** - Removed the dedicated GPU-completion wait thread (`gpu_completion_monitoring`) and the OSD rows it fed (GPU Duration, Sim-to-Display Latency, GPU Late Time). The DXGI fence event that only this thread waited on is no longer created. The `gpu_measurement_enabled` setting and DXGI fence-failure status remain; the OSD Latency row now uses NVAPI Reflex only.
- [removal] [ui] **PresentMon (NVAPI) debug tab removed** - Removed the Debug sub-tab that toggled NVAPI Reflex rolling-average OSD lines. Those overlay settings and ini keys are unchanged; use the Main tab OSD controls or config where available.
- [removal] [ui] **Vulkan debug tab removed** - Removed the Debug **Vulkan** sub-tab (loader hook stats and extension list). Vulkan loader hooks and injected Reflex behavior are unchanged.

## v0.14.20
- [new feature] **CBT service feature**
- [cleanup] [build] **Nightly CI removed** - Dropped the scheduled GitHub Actions nightly workflow and README links; use [Latest Build](https://github.com/pmnoxx/display-commander/releases/tag/latest_build) for bleeding-edge artifacts instead.
- [ui] **FPS limiter preset alignment** - Fixed layout alignment of the FPS limiter preset dropdown in Display Settings.

## v0.14.19
- [ui] **Fixed alignmenty inside Display Settings**

## v0.14.18
** [bugfix] **Potencial fix for fps loss issue** - Stop quering GetFrameStatistics after certain number of failures

## v0.14.17
- [ui] **FPS Limiter enabler checkbox UI fix**

## v0.14.16
- [ui] **Add safety checks to ensure window size is at least 900x600 on start**

## v0.14.15
- [bugfix] [ui] [experimental] **FPS limiter "low latency mode - experimental"** — This option is not working; treat it as broken until a follow-up fix.

## v0.14.14
- [bugfix] [hooks] **Late-load Streamline hook bootstrap** - Fix hooking to streamline when DC is loaded as .addon64 / .addon32.

## v0.14.13
- [removal] [build] **Display Commander Lite (`DC_LITE`) removed** - One addon binary again; the old Lite vs full split is replaced by **modules**, which are turned off by default.
- [removal] [ui] **Main tab ReShade LoadFromDllMain warning removed** - The banner about `[ADDON] LoadFromDllMain` in ReShade.ini is no longer shown on the Main tab.

## v0.14.12
- [hooks] **Potencial workarounnd for DC being loaded late** - Added workaround which should solve issues related to not detecting DLSS-FG when dc is loaded as .addon64.

## v0.14.11
- [ui] [hooks] **Main tab NGX late-load warning** - Add a warning when DC is loaded too late, and DLSS stats aren't available. Spec: `docs/specs/main_tab_ngx_late_load_warning.md`.

## v0.14.10
- [ui] **OSD naming** - User-facing labels, tooltips, and hotkey text now say **OSD** instead of **Performance overlay**. Saved config keys (for example `show_performance_overlay`) are unchanged.

## v0.14.9
- [new feature] [ui] **CPU process/system load in OSD** - Added optional `CPU process` and `CPU system` overlay metrics.
- [cleanup] [hooks] **Smooth Motion feature slice** - Moved Smooth Motion DLL tracking and loaded-state checks into `features/smooth_motion` so hook and UI code use one shared feature API instead of a standalone global.

## v0.14.8
- [new feature] [ui] **GPU temperature in OSD** - Added new entry.

## v0.14.7
** [crashfix] **Fix crash when smoothmotion is enabled**

## v0.14.6
** [cleanup] **Remove usage and creation of display_commander_installer_marker.json**

## v0.14.5
- [settings] [compatibility] **Swapchain creation delay (INI)** - Optional `swapchain_creation_delay` under `[CompatibilityFixes]` in `DisplayCommander.ini` (milliseconds, default 0) sleeps the render thread before ReShade create-swapchain processing; use for games that need a pause during swapchain setup. Not exposed in the UI.
- [compatibility] **Local addon DLL scan: addon + game folder** - Pre- and post-ReShade companion DLLs (`.dc64`/`.dc`/`.asi` and `.dc64r`/`.dcr`, etc.) are discovered in the Display Commander addon directory and in the **main executable’s directory** (`GetModuleFileNameW(nullptr)`), with duplicate folders skipped so the same path is not scanned twice.

## v0.14.1
- [cleanup] [settings] [compatibility] **Cleanup** - removed `.display_commander_installer_marker.json`, which is no longer needed.

## v0.13.189 (2026-04-14)
- [bugfix] [experimental] **Startup cleanup for stale `DC_` ETW sessions** - On startup, Display Commander now stops leftover `DC_` ETW sessions from older runs to reduce conflicts and keep debug tracing state clean.
- [ui] [experimental] **Per-session ETW kill action in Reflex/PCLStats debug tab (dev build only)** - Added a `Kill` button for each active ETW session row so you can stop conflicting sessions directly from the debug list and quickly recover PCLStats ETW behavior.
- [new feature] [ui] **Overlay FPS limiter late-frames percentage** - Added an optional performance overlay stat that shows how often the FPS limiter is late in recent gameplay, making frame pacing instability easier to spot without opening debug views.

## v0.13.188
- [bugfix] [settings] [compatibility] **Auto dock DC window within Reshade** - Rewritten code to auto change reshade's config to automatically dock DC.

## v0.13.187
- [bugfix] [ui] **Display Commander not opening with hotkey** - Fixed bug when it was impossible to open Display Commander's UI through hotkey if the window was minimized by clicking on the header.

## v0.13.186
- [settings] [compatibility] **ReShade overlay clock** - Display Commander does not change `OVERLAY.ShowClock` reshade setting anymore by default.
- [ui] [removal] **DLSS info panel cleanup** - Removed the `Create.Flags` and `Auto Exposure` rows from the DLSS info UI to keep the panel focused on core status and preset controls.
- [ui] [removal] **DLSS version line simplification** - Removed the bracketed supported-preset list (`[...]`) next to `DLSS DLL: X.Y.Z` in the DLSS info panel.
- [ui] **DLSS DLL version alignment** - DLSS/DLSS-G/DLSS-D labels and version values now render in separate columns so all three rows line up cleanly.
- [ui] [removal] **DLSS control resize trigger removed** - Removed the “Resize window to quarter then restore” button from DLSS Control to avoid exposing an intrusive debug-style window resize action in normal UI.

## v0.13.185
- [bugfix] [hooks] **DLSS `.bin` tracking keeps newest loaded model** - When multiple NGX `.bin` modules map to the same DLSS kind, tracking now prefers the highest NVIDIA Deep Learn version (numeric dotted compare, e.g. `2.3.4.0 < 310.1.0.0`), with `versions/<N>` path fallback when version metadata is unavailable.

## v0.13.184
- [bugfix] [ui] **Fixed crash in DC's UI** - Draw Display Settings
## v0.13.183
- [new feature] [ui] [experimental] **PresentMon ETW/flip state in VSync & Tearing** - Added back showing flip state.
- [new feature] [ui] **PresentMon flip in performance overlay** - Added showing flip state in to the Performance Overlay.

## v0.13.182 (2026-04-12)
- [bugfix] [ui] **Reset-to-default control** - The undo icon next to sliders and other settings used a small button that could clip the ForkAwesome glyph at the top; it now uses a square button matching normal frame height so the icon stays fully visible.

## v0.13.181 (2026-04-12)
- [bugfix] [ui] **Performance overlay corner offset** - Margin is not aligned with top left without marging at 0px.

## v0.13.180 (2026-04-12)
- [bugfix] **Auto Enable Windows HDR in Red Dead Redemption 2** - Fixed code that prevented RDR2 from starting when this feature is enabled (no HDR revert on swapchain/device destroy; exit still reverts).

## v0.13.179 (2026-04-12)
- [hooks] **DLSS .bin identification** - Only scan `.bin` modules for embedded `nvngx_*` strings when the file path is under `NVIDIA\NGX`, so unrelated binaries are not misclassified. Logic lives in `hooks/nvidia/dlss_bin_module_identification.*`; behavior is documented in `docs/specs/dlss_bin_module_identification.md`.

## v0.13.178 (2026-04-12)
- [ui] **Performance overlay labels** - Renamed overlay background and frame chart sliders from “Transparency” to “Opacity” so the label matches the value (higher = more opaque).

## v0.13.177 (2026-04-12)
- [bugfix] [hooks] **Fixed fps limit in Borderlands 4 in menus while using FG**

## v0.13.176 (2026-04-12)
- [bugfix] [compatibility] **DC_LITE link** - Lite builds omit the full audio module but the Main tab still referenced its inline panel; a small stub satisfies the linker so Display Commander Lite builds again.

## v0.13.175 (2026-04-12)
- [cleanup] **Auto Windows HDR lifecycle** - Fixed Windows HDR not turning off on app exit.

## v0.13.174 (2026-04-10)
- [bugfix] [hooks] **Process exit MinHook hooks wired** - `ExitProcess` and `TerminateProcess` are now hooked when API hooks install (unless suppressed), so the exit handler runs on those paths. Uninstall only disables those two detours instead of all MinHook hooks.
- [cleanup] **Auto Windows HDR success log** - When Windows HDR is turned on automatically, the log line now includes the display’s extended device id so you can see which monitor was affected.
- [settings] [compatibility] **ReShade LoadFromDllMain for Auto Windows HDR** - With Auto enable Windows HDR on, Display Commander adds this add-on’s DLL name to ReShade’s early load list so the next launch can start sooner in the load order (restart required). The Main tab warning now matches ReShade’s list-style option instead of only `=1`.
- [settings] **Auto Enable Windows HDR earlier** - DC now turns on the during DLL load, fixing issue in Death Stranding 2.

## v0.13.173 (2026-04-10)
- [bugfix] [settings] **Auto Windows HDR setting key** - Rewrote the implementation to work properly.
- [cleanup] **Auto Windows HDR module** - Logic lives under `features/auto_windows_hdr`. If the game exits without destroying the swapchain, Windows HDR is still turned off when Display Commander had auto-enabled it for that session.

## v0.13.172 (2026-04-10)
- [ui] **Debug: DisplayConfig sub-tab** - More debugging tools

## v0.13.171 (2026-04-10)
- [bugfix] [ui] **Main tab Audio Control respects Show Audio Control** - Cleaned features UI.

## v0.13.170 (2026-04-10)
- [ui] **Audio per-channel layout and VU smoothing** - Per-channel volume uses two columns (VU and labels on the left, aligned sliders on the right). The small VU bar and its percentage use wall-clock exponential smoothing; volume sliders follow session values without extra filtering.

## v0.13.169 (2026-04-10)
- [bugfix] [ui] **Smoother Audio control and VU overlay** - Device info, level meters, and per-channel volume readouts are updated on a background thread instead of hammering Windows audio APIs every overlay frame, which reduces stutter when the Audio section or VU bars are open.

## v0.13.168 (2026-04-10)
- [cleanup] [ui] **Debug tabs merged under one Debug tab** - When built with debug tabs enabled, the overlay shows a single **Debug** top-level tab; former debug panels are inner tabs so the tab bar stays shorter.

## v0.13.167 (2026-04-10)
- [feature] [ui] **Controller remapping now includes navigation/system keys** - Added missing keyboard targets to the remapping picker so you can map controller buttons to Print Screen, Scroll Lock, Pause, Insert, Home, Page Up, Delete, End, and Page Down.

## v0.13.166 (2026-04-09)
- [ui] [settings] **In Vsync & Tearing show presentation model** - Bring back showing presentation model in VSync & Tearing section.

## v0.13.165 (2026-04-09)
- [ui] [hooks] [compatibility] **Vulkan init timing warning** - The main UI now warns when `vulkan-1.dll` was not present during `DLL_PROCESS_ATTACH` init but appears by the first UI draw, helping to explain that Display Commander is misconfigured.

## v0.13.164 (2026-04-07)
- [ui] **Added experimental fps limiter** — Added "low latency mode - experimental" (see **v0.14.15** and **Known issues** for current status).

## v0.13.163 (2026-04-07)
- [bugfix] [ui] **Native FPS now works even when FPS Counter is off** - You can enable **Native FPS** independently, so the native Reflex-based FPS line still appears even if the regular **FPS Counter** line is disabled.

## v0.13.161 (2026-04-07)
- [new feature] [hooks] [compatibility] **Foreground Alt keydown when Continue rendering is on** - After you return to the game from the background, if **Continue rendering in background** is enabled and you are not already holding Alt, Display Commander sends one synthetic **left Alt key-down** (via the unhooked input path) so some games can resync their menu/input state after alt-tab. **Note:** Only the key-down is sent, so Alt can remain logically “down” until something releases it; games that only use Raw Input may not react.
  **Details:** `check_is_background()` in `continuous_monitoring.cpp` (`GetAsyncKeyState_Direct` for `VK_LMENU`/`VK_RMENU`, `SendInput_Original`).

## v0.13.159 (2026-04-07)
- [bugfix] [settings] **Resident Evil 2 (`re2.exe`) and ReShade input blocking** - Default overrides no longer turn on **Continue rendering in background** for `re2.exe`, so the game does not keep receiving input when ReShade would block it (overlay / click-through behavior matches expectations).
  **Details:** `config/default_overrides.cpp` — `ContinueRendering` default removed for `re2.exe` only; `re3.exe` / other titles unchanged.

## v0.13.158 (2026-04-07)
- [hooks] [compatibility] **ReShade input block uses `reshade_present` runtime** - `block_input_next_frame()` now runs in `OnReShadePresent` with the `effect_runtime*` for that window instead of `GetSelectedReShadeRuntime()` on the generic `present` event (fixes wrong runtime when multiple swap chains / runtimes exist).
  **Details:** `reshade_addon_handlers.cpp` / `swapchain_events.cpp`.
- [ui] **Debug window info tab (DebugTabs builds)** - New **Debug window info** tab shows game/foreground HWNDs, background flag, input-blocking settings, `ShouldBlockMouseInput` / `ShouldBlockKeyboardInput` / gamepad, and whether `OnReShadePresent` would call ReShade `block_input_next_frame` (mouse **or** keyboard).
  **Details:** `ui/new_ui/debug/window_info_debug_tab.*`, registered from `new_ui_tabs.cpp` when `DISPLAY_COMMANDER_DEBUG_TABS` is on.
- [bugfix] [ui] [settings] **Shaders tab all-games checkbox now controls `.DC_GLOBAL_SHADERS`** - The all-games checkbox in the Shaders section now toggles the dedicated global shaders marker instead of the unrelated `.DC_CONFIG_GLOBAL` per-game-folder marker.
  **Details:** `ui/new_ui/addons_tab.cpp` now reads/writes `%LocalAppData%\Programs\Display_Commander\.DC_GLOBAL_SHADERS`, updates tooltip text, and reapplies ReShade settings immediately when toggled.

## v0.13.157 (2026-04-07)
- [new feature] [settings] **Global shaders marker `.DC_GLOBAL_SHADERS`** - Added marker-based global enable for ReShade shader/texture search path injection, so users can turn it on for all games without relying on per-game config checkboxes.

## v0.13.156 (2026-04-07)
- [ui] [settings] **Shaders tab: all-games toggle for global config marker** - Added a new checkbox in the Shaders section to enable or disable the all-games config mode directly from that tab, so users do not have to switch sections to manage it.

## v0.13.155 (2026-04-07)
- [new feature] [ui] **Auto-create missing NVIDIA DRS profile (first query per session)** - When DLSS driver-preset info is queried and no NVIDIA profile exists for the running executable, Display Commander now attempts a one-time auto-create of a profile with app binding, then refreshes the snapshot so the profile can be detected immediately.
  **Details:** App-binding only (no SR/RR preset values written), one attempt per session, status shown in DLSS Control `-> debug` (DebugTabs builds).

## v0.13.154 (2026-04-07)
- [ui] [experimental] **DLSS Control debug subsection for DRS path/profile** - In DebugTabs builds, the **DLSS Control** panel now includes a `-> debug` section that shows whether a DRS profile was found for the running executable and which executable path was used for the query.

## v0.13.153 (2026-04-06)
- [ui] **Performance overlay SR/RR preset line** - When the NGX stack-default letter is not known for the loaded DLL version, the overlay no longer shows **(UPDATEME)**; the hover tooltip explains that the letter is not mapped yet.
- [ui] **Performance overlay DLSS status** - **DLSS Status** line now shows only **On** or **Off** (no RR / DLSS-G suffix; use **FG Mode**, **DLSS Quality**, or driver preset lines for detail).

## v0.13.153 (2026-04-06)
- [ui] [settings] [hooks] [experimental] **Experimental fps limiter** -

## v0.13.152 (2026-04-05)
- [ui] [hooks] [experimental] **Debug FPS limiter: configurable NVAPI marker mapping** - The Debug FPS limiter tab now lets you change the first three NVAPI marker IDs used by the limiter path during runtime, so you can quickly test pacing behavior without rebuilding or editing config files.
  **Details:** Added runtime-only controls (with reset-to-defaults) in `ui/new_ui/debug/fps_limiter_debug_tab.cpp`; NVAPI marker mapping now reads from shared runtime globals/helper in `globals.*` and is consumed by `hooks/nvidia/nvapi_hooks.cpp`.
- [ui] [settings] [hooks] **Overlay: SetLatencyMarker detour thread IDs** - Debug PresentMon tab adds a toggle for seven overlay rows: last thread ID per NVAPI marker type 0..6 (`SIMULATION_START`..`INPUT_SAMPLE`) recorded in `NvAPI_D3D_SetLatencyMarker` detour. Ini key `show_overlay_nvapi_setlatencymarker_threads`. Table can show without NVAPI GetLatency.
- [ui] [settings] **Reflex overlay: rs_start→present_start, present_end→rs_end** - Two more optional NVAPI newest-frame lines (signed ms, both timestamps non-zero): `render_submit_start -> present_start`, `present_end -> render_submit_end`. Debug PresentMon tab toggles; ini keys `show_overlay_nvapi_rs_start_to_present_start`, `show_overlay_nvapi_present_end_to_rs_end`.
- [ui] **Performance overlay: NVAPI debug after modules** - Reflex phase / GPU active / animation-error overlay lines render in their own table after `DrawEnabledModulesInOverlay`, following the same idea as debug tabs after module tabs (`overlay_content.cpp`).
- [ui] **Debug tabs after module tabs** - With `DISPLAY_COMMANDER_DEBUG_TABS`, the tab bar order is now Main → Advanced → Hotkeys → module tabs (same as public builds), then all Debug * tabs at the end (`InitializeNewUI` in `new_ui_tabs.cpp`).
- [bugfix] [ui] **Reflex phase overlay: render_submit_end -> present_start** - Uses signed `(present_start − render_submit_end)` in ms when both NVAPI timestamps are non-zero (can be negative). Phase overlay labels use `sim_start -> sim_end`-style text.
- [ui] [settings] **Internal code changes needed to develop new fps limiter**
- [docs] **Community: Display Commander Discord** - README now links to the project Display Commander Discord: [discord.gg/huyYjqcu]

## v0.13.151 (2026-04-05)
- [ui] **Performance overlay: add show Resolution** - Removed "show DLSS Resolution" in favor of **Resolution** (internal→backbuffer when DLSS is on, backbuffer-only otherwise). Important Info places the toggle under **FPS & core display**, not **DLSS / NGX**.

## v0.13.150 (2026-04-05)
- [ui] [settings] **Animation error on main Performance Overlay** -Added showing animation error, next to latency error on performance overlay.
- [ui] [features] **Enabled showing latency stats on 32-bit as well**

## v0.13.149 (2026-04-06)
- [hooks] **Vulkan support** - improved Vulkan support for DLSS/Frame generation features.

## v0.13.148 (2026-04-06)
- [ui] **SR/RR preset overlay: show version used based on data stored** - Older versions that need to be updated have (UPDATEME).

## v0.13.147 (2026-04-06)
- [bugfix] [ui] **Frame Generation (DLSS-G) detection: fewer false positives** - Fixed logic for detecing whenever Frame Generation is on.

## v0.13.146 (2026-04-05)
- [bugfix] [ui] **Driver DLSS preset (DRS) cache no longer expires on a timer** - The NVIDIA driver profile read used for **SR preset** / **RR preset** in the overlay and DLSS UI was refreshed about every three seconds, which could cause brief stutter.

## v0.13.145 (2026-04-05)
- [settings] [cleanup] **`default_settings.toml` template: global ReShade paths** - The file created under Display Commander AppData when missing now includes a commented example for **`ReShadeGlobalShadersTexturesPathsEnabled`** so users can default-on global shader/texture search paths for games that do not yet have the key.
  **Details:** `config/default_settings_file.cpp` `DEFAULT_SETTINGS_TEMPLATE`.

## v0.13.144 (2026-04-05)
- [cleanup] [build] **`DC_NO_MODULES` renamed to `DC_LITE`** - The CMake option and compile-time macro for Display Commander Lite are now **`DC_LITE`** (scripts pass **`-DDC_LITE=ON`** via **`-DcLite`**). **`DC_NO_MODULES`** is no longer defined.
  **Details:** root **`CMakeLists.txt`**, **`src/addons/display_commander/CMakeLists.txt`**, GitHub workflows, **`build_display_commander.ps1`**, **`bd_core.ps1`**, all **`#if defined(DC_LITE)`** / **`!defined(DC_LITE)`** sites.
- [ui] [hooks] [compatibility] **Lite hides DLSS DLL override** - The optional **DLSS Control** panel no longer shows **Use DLSS override**, per-DLL rows, or **Open DLSS override folder** in **`DC_LITE`** builds. LoadLibrary redirection and **`GetDLSSGSummary`** override logic are disabled the same way, so copied full-build configs do not swap **`nvngx_*.dll`** in Lite.
  **Details:** **`panel_dlss_control.cpp`**, **`loadlibrary_hooks.cpp`** (`GetDLSSOverridePath`), **`globals.cpp`**, **`dlss_info.cpp`**.

## v0.13.143 (2026-04-05)
- [cleanup] [build] **Remove `-NoModules` script switch** - Lite builds use **`-DcLite`** only in **`bd.ps1`**, **`bd_core.ps1`**, and **`build_display_commander.ps1`** (same as **`-DDC_NO_MODULES=ON`**). CMake and the **`DC_NO_MODULES`** preprocessor macro are unchanged.

## v0.13.142 (2026-04-05)
- [cleanup] [build] **`-DcLite` build switch** - **`bd.ps1`**, **`bd_core.ps1`**, and **`build_display_commander.ps1`** use **`-DcLite`** for Display Commander Lite (same as **`-DDC_NO_MODULES=ON`**). Superseded by v0.13.143: **`-NoModules`** was removed instead of kept as an alias.

## v0.13.141 (2026-04-05)
- [removal] [settings] **Experimental `EnableFlipChainEnabled` removed** - DXGI flip-model upgrade on create-swapchain is controlled only by **Advanced** **Enable flip chain** (`EnableFlipChain`). The duplicate experimental ini key had no UI; old `DisplayCommander.Experimental` entries are ignored.

## v0.13.140 (2026-04-05)
- [removal] [settings] **`show_flip_status` removed** - The unused PresentMon / flip-status placeholder setting and its dead Important Info UI (`#if 0`) are gone. There was no live overlay behavior tied to this key.

## v0.13.139 (2026-04-05)
- [removal] [ui] [settings] **Performance overlay: remove CPU FPS row** - The optional “CPU FPS” line (theoretical FPS from present FPS and limiter-derived “CPU busy %”) and its `show_cpu_fps` setting are removed. **Cpu busy** (`show_cpu_usage`) is unchanged.

## v0.13.138 (2026-04-05)
- [removal] [ui] [settings] **NVAPI actual refresh rate monitor removed** - The performance overlay no longer offers “actual” Hz from **NvAPI_DISP_GetAdaptiveSyncData**, the related time graph/stats, or the Important Info refresh-rate monitor section. **DXGI** measured refresh and VRR heuristics are unchanged; **NVAPI VRR status** (GetVRRInfo) in the overlay is unchanged. Saved keys for the removed toggles are ignored. **Details:** deleted `nvapi_actual_refresh_rate_monitor.*`, `refresh_rate_graph.cpp`; `nvapi_loader` no longer resolves `DISP_GetAdaptiveSyncData`.

## v0.13.137 (2026-04-05)
- [removal] [ui] [settings] **Performance overlay: DLSS Render Preset show now SR/RR presets including driver overrides (DC full only)** -

## v0.13.136 (2026-04-05)
- [ui] [settings] **DLSS SR/RR: one line for driver + Display Commander** - OSD improvements

## v0.13.135 (2026-04-05)
- [new feature] [ui] **NVIDIA driver DLSS render presets (read-only)** - You can see whether the NVIDIA driver profile (same database as **NVIDIA Profile Inspector**) overrides **DLSS-SR** and **DLSS-RR** render presets for this game. Shown on **Debug NVIDIA profile** (DebugTabs builds), under **DLSS Control** on the Main tab, and optionally in the performance overlay (**Drv SR preset** / **Drv RR preset**). Queries are cached briefly so the overlay does not hammer DRS every frame. Omitted in **DC_NO_MODULES** / Lite builds (no UI, no DRS helper TU).
  **Details:** `features/nvidia_profile_inspector/*`, `debug/nvidia_profile_inspector_tab.*`, `panel_dlss_control.cpp`, `overlay_content.cpp`, `important_info.cpp`, `main_tab_settings`, `CMakeLists.txt` (`DC_NO_MODULES` source filter).

## v0.13.134 (2026-04-05)
- [ui] [settings] **Hotkeys tab visible by default** - New installs and configs without `show_hotkeys_tab` now show the Hotkeys tab without turning on **Show All Tabs** or **Show Hotkeys Tab**. Existing saved `false` stays hidden. **Details:** `main_tab_settings.cpp`.

## v0.13.133 (2026-04-05)
- [bugfix] [critical] **Crash fix: NGX parameter map** - SRWLOCK around `UnifiedParameterMap` so UI reads and hook writes no longer race; `get_all()` uses a snapshot. **Details:** `globals.hpp`.

## v0.13.132 (2026-04-04)
- [hooks] **Streamline proxy DXGI** - After **`slUpgradeInterface`** returns a DXGI factory or swap chain, Display Commander installs MinHook vtable detours on the Streamline proxy: factory **`CreateSwapChain`**, **`CreateSwapChainForHwnd`**, **`CreateSwapChainForCoreWindow`**, **`CreateSwapChainForComposition`**, then hooks new swap chains for **`Present` / `Present1`** so the FPS limiter can use the Streamline proxy call sites when enabled. Details: `features/streamline/streamline_proxy_dxgi.*`, wiring in `streamline_hooks.cpp`; shares **`g_dxgi_present_nested_depth`** with main DXGI detours.
- [ui] **Debug NGX: Streamline proxy DXGI detour counts** - **Debug NGX** tab lists per-detour call totals (e.g. **`IDXGIFactory1_CreateSwapChainForCoreWindow_Streamline_Detour`**) and a reset button. Details: `streamline_proxy_dxgi.*`, `ngx_counters_tab.cpp`.
- [hooks] [ui] **Streamline fps limiter** - WIP.
- [cleanup] **DPI management source layout** - **Disable DPI scaling** logic now lives under **`features/dpi/`** (`dpi_management.hpp` / `.cpp`) so always-on features can be grouped by folder; behavior unchanged.
- [cleanup] **ScreensaverMode enum names** - `kDisableWhenFocused` / `kDisable` renamed to **`kInForeground`** / **`kAlways`** to match UI; config integers 0..2 unchanged.
- [ui] [settings] **Screensaver / sleep mode labels** - Radio labels are **Default**, **In foreground**, and **Always** (aligned with common three-way Main tab wording; behavior unchanged).
- [removal] [ui] [settings] **Auto-hide Windows taskbar** - Removed the Main tab control and `taskbar_hide_mode` setting. Details: `TaskbarHideMode` removed from globals; `main_tab_settings`; template inst in `settings_wrapper.cpp`. Legacy `taskbar_hide_mode` in config is ignored.
- [ui] [settings] **Main tab: screensaver radios** - Prevent display sleep & screensaver uses a horizontal radio row instead of a combo; first option is **Default**.
- [ui] [settings] **Performance overlay: label mode as radio buttons** - Overlay labels (none / short / full) are chosen with radios on their own row under the main overlay toggle instead of a combo.
- [ui] **Performance overlay: user-facing names for measured refresh and VRR** - Overlay and main-tab subsection use short **Hz** / full **Measured refresh** and short **VRR** / full **VRR (estimate)** instead of DXGI-prefixed labels; tooltips still describe the data source.
- [ui] **Performance overlay: clock, playtime, and VRR status in scalar columns** - Local time, playtime, NVAPI VRR, and estimated VRR use the same two-column table layout as other metrics (values line up).
- [ui] [settings] **Performance overlay: label modes, two-column scalars, FPS split, HUD order** - Present FPS and native FPS are on separate lines with clear names.

## v0.13.131 (2026-04-04)
- [cleanup] **Log privacy: Windows profile name redacted** - Log file lines no longer include your user folder name.

## v0.13.130 (2026-04-03)
- [ui] [settings] **Performance overlay: separate RAM and VRAM** - Part of Overlay Rework.

## v0.13.129 (2026-04-03)
- [ui] [osd] **Fix crash in Forza Horizon 5**

## v0.13.128 (2026-04-03)
- [ui] [osd] **Overlay cleanup**

## v0.13.127 (2026-04-03)
- [ui] [osd] **Improved latency formula to more closely match PCL(AV) from nvidia overlay**

## v0.13.126 (2026-04-03)
- [ui] [osd] **Show latency in OSD shows data from NVAPI if available by default** - Simplified UI with DC lite in mind.
- [ui] [osd] **Updated latency estimate for PCL (AV) latency to be more accurate**

## v0.13.125 (2026-04-03)
- [new feature] [ui] **Debug Reflex / PCLStats: GetLatency segment breakdown** - Added debug tab for showing PCLStats (not in release build)
- [ui] [compatibility] **DLSS Control (Lite / DC_NO_MODULES)** - The optional DLSS Control panel omits the registry **DLSS indicator**, **DLSS module paths (tracked)**, and **CreateFeature seen (tracked)** sections in Lite builds, consistent with hiding **Features Enabled By Default** on the Advanced tab. **Details:** `#if !defined(DC_NO_MODULES)` in `dlss_info.cpp`.
- [new feature] [ui] [hooks] **Debug NGX: EvaluateFeature override activity** - You can see whether the game recently hit the code path that applies your frame-generation debug overrides, and how many times that has happened this session. **Details:** `GetDebugDLSSGEvaluateOverrideApplyCount` / `GetDebugDLSSGEvaluateOverrideLastApplyTimeNs`, `ApplyDebugDLSSGParameterOverridesForEvaluate`, `ngx_counters_tab.cpp`.

## v0.13.124 (2026-04-03)
- [new feature] [ui] [hooks] **Debug NGX** - Add more options to internal debug tab

## v0.13.123 (2026-04-03)
- [new feature] [ui] **Debug NGX: captured parameter list** - Add more options to internal debug tab

## v0.13.122 (2026-04-03)
- [bugfix] [hooks] **Debug NGX frame-gen overrides use EvaluateFeature parameters** - Multiplier and operating-mode session overrides are applied on **D3D11/D3D12 EvaluateFeature** (including **EvaluateFeature_C**) via the call’s **`InParameters`** and tracked handle, not on **UpdateFeature** with **`g_last_ngx_parameter`** (which could be the wrong object). **Details:** `ApplyDebugDLSSGParameterOverridesForEvaluate` in `ngx_hooks.cpp`.

## v0.13.121 (2026-04-03)
- [new feature] [ui] [hooks] **Debug NGX: frame generation mode override** - With **DEBUG_TABS**, **Debug NGX** adds a session-only **Operating mode** combo (**Default**, **Off**, **On**, **Auto**) alongside the multiplier override (driver **SetI** / **SetUI** + internal summary mirror). Debug copy does not name internal NGX parameter strings. **Details:** `GetDebugDLSSGModeOverride` / `SetDebugDLSSGModeOverride`, `ngx_counters_tab.cpp`. *(Application site corrected in v0.13.122.)*

## v0.13.120 (2026-04-03)
- [bugfix] [hooks] **Native Reflex + FPS cap no longer stuck at half rate** - Fixed issue causing game to run at half fps, when using native reflex in Default mode / pace native frames.

## v0.13.119 (2026-04-03)
- [new feature] [ui] **Debug FPS limiter: targets, sleeps, call rates** - more fps limiter stats.

## v0.13.118 (2026-04-03)
- [new feature] [ui] **Debug FPS limiter tab** -FPS limiter debugger internal page.

## v0.13.117 (2026-04-03)
- [new feature] [ui] [hooks] **Change FG rate on the fly** - Only in debug build, testers needed.

## v0.13.116 (2026-04-03)
- [new feature] [ui] **Debug NGX counters tab** - New tab, not in release builds.

## v0.13.115 (2026-04-03)
- [bugfix] [hooks] **PCLStats ETW hooks restored** - Added safety guards, to prevent injected reflex interfearing from native reflex.

## v0.13.114 (2026-04-03)
- [bugfix] [hooks] **NVIDIA overlay latency** - Fixed the NVIDIA overlay not showing correct Reflex latency. Prevent intiializing PCL_STATS for games using native reflex.

## v0.13.113 (2026-04-03)
- [cleanup] [settings] [compatibility] **ReShade ini overrides removed from DC Lite**

## v0.13.112 (2026-04-03)
- [cleanup] [ui] [settings] **ReShade tab as internal module** - Moved Reshae tab, as it's own module, separate from the rest of the code, not preset in DC Lite.

## v0.13.111 (2026-04-03)
- [cleanup] [hooks] **Code cleanup**
- [settings] **Make config entries sorted** - Saving `DisplayCommander.ini` writes sections and keys in sorted order for easier diffs and editing.

## v0.13.110 (2026-04-03)
- [cleanup] **InstallApiHooks sub-milestones** - `DisplayCommander.log` also records steps after MinHook init, `InstallWindowsApiHooks`, `InstallWindowsMessageHooks`, `process_exit_hooks::Initialize`, `InstallLoadLibraryHooks`, and `InstallDisplaySettingsHooks` so a crash during API hook setup shows the last completed phase. Details: `api_hooks.cpp` `InstallApiHooks`.
- [cleanup] **InstallApiHooks / process_exit_hooks boot lines** - `DisplayCommander.log` records `[InstallApiHooks] enter`, `complete`, `skip (already installed)`, or `return false (MinHook init failed)` for API hook setup, and `[process_exit_hooks] enter`, `complete`, or `skip (already initialized)` for exit/exception hook registration. Boot append logic is centralized in `AppendDisplayCommanderBootLog` (`globals.cpp`); `main_entry` `LogBoot` delegates to it.
- [cleanup] [hooks] [compatibility] **ReShade unload diagnostics** - When the ReShade module unloads (`FreeLibrary` refcount zero or `FreeLibraryAndExitThread`), the log now includes the same **section context** (continuous monitoring / UI section + frame id) and **detour tracker** blocks (recent detour calls, undestroyed guards) as the vectored crash report, via `LogSectionContextAndDetourDiagnostics`. Helps correlate unload with in-flight work. Details: `process_exit_hooks.cpp`, `OnReshadeUnload` in `globals.cpp`.
- [removal] [ui] [hooks] **Controller tab: no XInput battery UI or queries** - The Controller / XInput panel no longer shows battery type/level or calls `XInputGetBatteryInformation` via the resolved direct pointer from the hooked XInput module. Slightly less overhead on the XInput detour path and one fewer XInput export dependency.

## v0.13.109 (2026-04-03)
- [new feature] **`[InitWithoutHwnd]` boot milestones** - `DoInitializationWithoutHwndSafe`, `DoInitializationWithoutHwndSafe_Early`, and `DoInitializationWithoutHwndSafe_Late` append `DisplayCommander.log` lines (settings load, LoadLibrary hooks, exit hooks, API/DXGI hooks, display cache/UI, monitoring, keyboard tracker) so crashes during no-HWND init show the last completed step. Details: `main_entry.cpp` `LogBootInitWithoutHwndStage`.

## v0.13.108 (2026-04-03)
- [new feature] **`[RegisterAndPostInit]` boot milestones** - `DisplayCommander.log` now records stages inside `ProcessAttach_RegisterAndPostInit` (overlay registration, `DoInitializationWithoutHwndSafe`, local addons, plugin load, API hooks) so crashes after `DllMain`’s “before RegisterAndPostInit” line are easier to localize. Details: `main_entry.cpp` `LogBootRegisterAndPostInitStage`.

## v0.13.107 (2026-04-03)
- [cleanup] **Boot log bracket tags** - Lines written to `DisplayCommander.log` and DebugView during early load use bracket prefixes (`[DllMain]`, `[DC]`, `[Boot]`, `[Caller]`) instead of `DllMain: ` / `Caller: ` style. Easier to scan and filter. The first **Display Commander** log line after logger init uses `[Logger]`, `[Path]`, and `[Caller]` the same way. Details: `main_entry.cpp` `EnsureDisplayCommanderLogWithModulePath`, `LogBootDllMainStage`, `LogBootDcConfigPath`; `utils/display_commander_logger.cpp` `Initialize`.

## v0.13.106 (2026-04-03)
- [new feature] **DisplayCommander.log boot diagnostics** - The log next to the addon now records the chosen **DC config path** and **DllMain** progress lines (config manager init, early-exit reasons, ReShade detection, no-ReShade path, registration failure, full attach complete, and **DLL_PROCESS_DETACH**). If the game crashes during load, the **last boot line** shows how far initialization got. Details: `main_entry.cpp` `LogBoot`, `LogBootDcConfigPath`, `LogBootDllMainStage`.

## v0.13.105 (2026-04-02)
- [crashfix] **Fix crash while showing fg status in OSD** - Fix crashes caused when adding support for 5+x FG mode.
- [cleanup] [compatibility] **DLSS-G FG multiplier as integer** - `DLSSGSummaryLite::fg_mode` is an **int**: **0** = off, **-1** = FG on without NGX **MultiFrameCount**, **≥2** = **N** for **Nx** (FPS limiter and Reflex present-delay divide by **N**). Any valid **MultiFrameCount** maps to **multi_frame_count + 1** when ≥2 (2x through 7x+). The old `DLSSGFgMode` enum is removed; overlay **FG** line uses `GetDLSSGSummaryLite()` so it stays in sync.

## v0.13.104 (2026-04-01)
- [ui] **Improve compatibility with RTSS** - Delay showing performance overlay by 2s after first frame.

- [cleanup] [settings] **Performance overlay setting name** - The main-tab toggle is stored as **`show_performance_overlay`** instead of **`show_test_overlay`**. If the new key is missing, the old key is still read once when settings load so existing configs keep the same on/off state.

## v0.13.103 (2026-04-01)
- [new feature] [build] **Display Commander Lite on GitHub** - There is now an optional **Lite** download on GitHub if you do not need in-game **audio** or **controller** features. It works the same way as the normal addon (including using it as a renamed game DLL if you already do that). Pick **64-bit** or **32-bit** to match your game: **`zzz_display_commander_lite.addon64`** or **`zzz_display_commander_lite.addon32`** on [Latest Build](https://github.com/pmnoxx/display-commander/releases/tag/latest_build) or [Nightly](https://github.com/pmnoxx/display-commander/releases/tag/nightly). The main **README** also has download links.

## v0.13.102 (2026-04-01)
- [cleanup] [ui] **ReShade tab omitted in Lite** - The **ReShade** tab (add-on manager UI) is not registered when **`DC_NO_MODULES`** is enabled (e.g. **`-DcLite`** in build scripts), so Display Commander Lite matches a slimmer overlay without that panel.
- [new feature] [build] **Display Commander Lite on latest_build and nightly** - CI builds **`DC_NO_MODULES`** as **Lite** and uploads **`zzz_display_commander_lite.addon64`** / **`.addon32`** next to the full addons on the [Latest Build](https://github.com/pmnoxx/display-commander/releases/tag/latest_build) and [Nightly](https://github.com/pmnoxx/display-commander/releases/tag/nightly) releases. Lite omits built-in Audio and Controller modules; version string matches the full build.
- [compatibility] [settings] **`DC_NO_MODULES` + API proxy restored** - With **`DC_NO_MODULES`** enabled, the build again compiles **`proxy_dll/*.cpp`** and links the full **`exports.def`**, so the same binary can be used as a renamed **d3d11** / **dxgi** / etc. proxy. **`InstallRealDXGIMinHookHooks`** is no longer a no-op stub in that configuration. **`exports_addon_only.def`** remains in the tree for reference only (not used by default). Supersedes the v0.13.86 note that Lite **`DC_NO_MODULES`** used **`exports_addon_only.def`** and omitted proxy sources.
- [bugfix] **PCLStats not working in injected reflex** - Fixed sending PCLStats while using injected reflex.
- [clenanup] [ui] **Cleaned up UI elements from advanved tab** - Removed unneeded debug information from advanced tab.
- [new feature] [ui] **Debug Reflex / PCLStats tab (build-gated)** - Added a **Debug Reflex / PCLStats** tab when building with `bd.ps1 -DebugTabs` (`DEBUG_TABS` / `DISPLAY_COMMANDER_DEBUG_TABS`). It shows Reflex provider status, NVAPI latency summary, injected Reflex marker/sleep counters, PCLStats init count and last-init time, per-marker **PCLStatsEvent** ETW emit counts, and a refreshable recent latency frame table. **Details:** `EmitPclStatsMarker` in `reflex_provider.cpp` centralizes ETW writes and counters; `ReflexManager::SetMarker` mirrors markers to ETW when **PCL stats for injected reflex** is on; `EnsurePCLStatsInitialized` is wired from that setting and from `ReflexProvider::SetMarker`.
- [removal] [cleanup] **Example Dummy module removed** - The in-repo **Example Dummy** module and its **Enable Example Dummy** Main tab checkbox are removed. Built-in modules are **Audio** and **Controller** only when **`DC_INTERNAL_MODULES`** is on.
- [cleanup] [ui] **DXGI refresh rate / VRR debug UI** - The DXGI refresh rate checkbox and monitor debug stats moved from the Advanced tab to a dedicated **Debug DXGI refresh** tab. That tab is only present in builds created with `bd.ps1 -DebugTabs` (`DEBUG_TABS` / `DISPLAY_COMMANDER_DEBUG_TABS`), same as the other debug tabs. The setting remains in advanced tab settings (`enable_dxgi_refresh_rate_vrr_detection`).
- [new feature] [ui] [hooks] **Debug Window Messages tab (build-gated)** - Added a new `Debug Messages` tab that shows the latest 50 message types seen by `ProcessWindowMessage`, including message name and numeric ID, so you can quickly inspect recent Win32 message traffic while troubleshooting focus/input behavior. Enabled only in builds created with `bd.ps1 -DebugTabs`.
- [new feature] [ui] [hooks] **Debug Vulkan tab (build-gated)** - Added a `Debug Vulkan` tab (enabled only with `bd.ps1 -DebugTabs`) that shows Vulkan loader-hook install status, per-hook call counts, and captured enabled device extensions to help troubleshoot Vulkan hook and HDR/FSE-related behavior.
- [new feature] [hooks] [experimental] **Vulkan fullscreen-exclusive acquire tracking** - Added Vulkan loader detours for `vkAcquireFullScreenExclusiveModeEXT` so calls are intercepted for diagnostics while preserving native behavior (no forced success spoofing).
  Details: `vulkan_loader_hooks` hooks both `vkGetInstanceProcAddr` and `vkGetDeviceProcAddr` resolution paths for the extension function, and tracks call counts for debug diagnostics.

## v0.13.101 (2026-04-01)
- [bugfix] [ui] **Restored "Inject Reflex" checkbox** - The Inject Reflex option is visible again.

## v0.13.100 (2026-04-01)
- [bugfix] [ui] **Fixed FG rate display for 5x/6x Frame Generation modes** - The performance overlay now shows the correct FG multiplier for 5x and 6x instead of incorrectly dropping to `OFF`.
- [removal] [settings] [ui] **Removed Debug Layer toggle** - The Advanced tab no longer provides the DX11/DX12 Debug Layer option, along with its related configuration setting.
- [removal] [ui] **Removed Win+Up grace period customization** - The Advanced tab no longer exposes the Win+Up “after leaving foreground” grace period slider; the grace period is fixed to `1s`.

## v0.13.99 (2026-04-01)
- [removal] [settings] [ui] **PresentMon is a private optional module** - PresentMon ETW tracing and its Advanced/Main tab UI are removed from the public addon tree. When **`DC_EXTERNAL_MODULES`** is on, **`external-private/display-commander2-modules`** supplies the **PresentMon** module: enable it under Main tab **Features**, use the **PresentMon** tab for providers and diagnostics, and **`Modules_presentmon`** stores **`provider_*`** toggles. **`EnablePresentMonTracing`** and related Advanced settings are gone. **`exit_handler`** calls **`ShutdownPresentMonForProcessExit`** so ETW sessions are not left behind on exit. Details: **`external-private/display-commander2-modules/src/nmodules/presentmon/`** (manager + tab), **`private_modules_registration.cpp`**.

## v0.13.98 (2026-04-01)
- [removal] [settings] [ui] **Safemode removed** - Advanced tab **Safemode (requires restart)** and **`DisplayCommander.Safemode.Safemode`** are removed. Startup no longer runs **`HandleSafemode`** (no automatic disabling of auto-apply, continue rendering, FPS limiter, XInput suppression, or the former non-safemode **`SaveAll`** / D3D9 flipex writes). **`SuppressPinModule`** and **`SuppressWindowChanges`** still use the **`[DisplayCommander.Safemode]`** config section where applicable.

## v0.13.97 (2026-04-01)
- [removal] [settings] [ui] **Global auto-enable ReShade config backup removed** - Advanced → Global **Auto-enable ReShade config backup** and **`auto_enable_reshade_config_backup`** (**`OverrideBoolSetting`**) are removed. Exit backup runs only when the per-game **Main** tab **`auto_reshade_config_backup`** is on. **`global_overrides.toml`** / **`GetConfigValue`** no longer apply **`auto_reshade_config_backup`** as a global override (stale keys are ignored). Legacy **`global_settings.toml`** migration no longer copies **`AutoEnableReshadeConfigBackup`**.

## v0.13.96 (2026-04-01)
- [removal] [settings] [ui] [hooks] **`SuppressMinhook` removed** - Advanced tab **Suppress MinHook Initialization** and **`DisplayCommander.Safemode.SuppressMinhook`** are gone; **`SafeInitializeMinHook`** always runs normal **`MH_Initialize`** (still once per process). Old config keys are ignored. Safemode log text no longer claims MinHook suppression (safemode did not set this flag).

## v0.13.95 (2026-04-01)
- [removal] [settings] [ui] **`BlockGameOverlayRenderer` removed** - Advanced tab **Block GameOverlayRenderer (Steam overlay DLL)** and the **`BlockGameOverlayRenderer`** setting are removed; config keys are ignored. **`gameoverlayrenderer*.dll`** remain on the LoadLibrary log allowlist in **`loadlibrary_hooks.cpp`** (diagnostics only).

## v0.13.94 (2026-04-01)
- [removal] [settings] [ui] [hooks] **`DllLoadingDelayMs` removed** - Advanced tab **DLL Loading Delay** and startup delay logic are gone. **`DllLoadingDelayMs`** config keys are ignored. **`HandleSafemode()`** runs after **`InstallLoadLibraryHooks()`** again (v0.13.93 had moved it earlier only for the delay).

## v0.13.93 (2026-04-01)
- [bugfix] [hooks] [settings] **`DllLoadingDelayMs` order and save** - Startup now runs the configured delay **before** **`InstallLoadLibraryHooks`** (matching the Advanced tab tooltip). Removed a no-op **`SetValue`** that rewrote config on every launch. **`dll_loading_delay_ms`** is included in **`GetSettingsToSave()`** so **`SaveAll()`** persists it like other advanced settings.

## v0.13.92 (2026-04-01)
- [removal] [settings] [ui] **`DllsToLoadBefore` removed** - Advanced tab no longer offers **DLLs to Load Before Display Commander**, and startup no longer waits for a comma/semicolon-separated list of module names (**`GetModuleHandleW`** polling). The **`DllLoadingDelayMs`** slider is unchanged. Old config keys are ignored.

## v0.13.91 (2026-04-01)
- [removal] [hooks] **DPI API detours removed** - Deleted **`dpi_hooks.cpp` / `dpi_hooks.hpp`** (MinHook on **`GetDpiForSystem`**, **`GetDpiForWindow`**, **`GetSystemDpiForProcess`**, thread/process DPI awareness context). **Advanced → Disable DPI scaling** still uses **`features/dpi/dpi_management`** (AppCompat + **`SetProcessDpiAwareness`** / per-monitor context) without intercepting those APIs for the whole process.

## v0.13.90 (2026-04-01)
- [cleanup] [hooks] [experimental] **Time Slowdown declarations in private header** - Public **`hooks/system/timeslowdown_hooks.hpp`** keeps only QPC **`_Original`** pointers and **`LoadQPCEnabledModulesFromSettings`** (main addon). Extended timer typedefs, **`TimerHookType` / `TimerHookIdentifier`**, remaining **`_Original`** pointers, and module entry points live in **`external-private/.../timeslowdown/timeslowdown_hooks_private.hpp`**, included by the private **`timeslowdown_hooks.cpp`** / **`timeslowdown_module.cpp`**.
- [cleanup] [hooks] [experimental] **Controller monotonic time via QPC** - Controller tab polling-rate timing, XInput widget **last update** / battery refresh intervals, and input-remap **last press** timestamps use **`utils::get_time_ns()`** (same implementation as **`get_now_ns()`**: **`QueryPerformanceCounter_Original`** when time-slowdown is active, else plain QPC) instead of **`GetTickCount64_Original`**. **`get_time_ns()`** is documented as an inline alias in **`utils/timing.hpp`**.
- [cleanup] [settings] [experimental] **Time Slowdown input-remap actions via module registry** - Controller **input remapping** no longer implements time-slowdown toggle / speed actions inline. The **Time Slowdown** private module registers **`FillActions`** (same IDs as before: **`time slowdown toggle`**, **`increase game speed`**, **`decrease game speed`**) so **`TriggerEnabledModuleActionById`** runs the same handlers as the module hotkeys. Actions appear in the remap list only when the **Time Slowdown** module is **enabled** (same pattern as Audio). Speed steps match the module hotkeys (**±0.10x**, not the old **×1.1** remapping behavior).

## v0.13.89 (2026-04-01)
- [cleanup] [hooks] **Timeslowdown stub without private modules** - When **`DC_EXTERNAL_MODULES`** is off, **`hooks/system/timeslowdown_hooks_stub.cpp`** defines the timer **`_Original`** pointers (including **`QueryPerformanceFrequency_Original`**) as **`nullptr`**, **`LoadQPCEnabledModulesFromSettings`** as a no-op, and **timeslowdown multiplier / enabled** helpers mirroring the real implementation (settings only, no hooks). CMake excludes the stub when external modules are on so it does not duplicate symbols with the full timeslowdown TU.

## v0.13.88 (2026-04-01)
- [cleanup] [hooks] [experimental] **Time slowdown implementation in private modules** - The timer detour implementation (**`timeslowdown_hooks.cpp`**) now lives under **`external-private/display-commander2-modules/src/nmodules/timeslowdown/`** and is compiled only when **`DC_EXTERNAL_MODULES`** is on. The public tree keeps **`hooks/system/timeslowdown_hooks.hpp`** (API declarations). **`ApplyExperimentalTabHookSettingsFromConfig()`** applies saved per-hook modes and DirectInput suppress from **`modules::timeslowdown::Initialize`** (module registry init). The **Time Slowdown** module installs hooks on enable, uninstalls on disable and on global API-hook teardown, and retries **`timeGetTime`** when **`winmm`** loads late. Removed **`experimental_features_init`** (**`InitExperimentalTab`** / **`CleanupExperimentalTab`**).
- Details: Builds with **`DC_EXTERNAL_MODULES=OFF`** no longer link the timeslowdown TU (undefined symbols until a stub or conditional compile is added).

## v0.13.87 (2026-04-01)
- [removal] [ui] **Debug / Experimental tab** - Removed the **Debug** top-level tab (formerly **Experimental**: Features + Reflex last-frames debug UI). **`experimental_tab_settings`** and config keys are unchanged (timer hook + DirectInput suppress application moved in **v0.13.88**; see that entry). Removed **`show_experimental_tab`** from main tab settings.

## v0.13.86 (2026-04-01)
- File size reduction for DC Lite build to 1.34mb from 9mb previously.
- [cleanup] [settings] **`DC_NO_MODULES` linker exports** - When **`DC_NO_MODULES`** is on, the addon links **`proxy_dll/exports_addon_only.def`** ( **`AddonInit`** + **`GetDisplayCommanderState`** only) instead of the full API-proxy **`exports.def`**, reducing DLL size. ReShade addon string exports remain via **`__declspec(dllexport)`** in **`addon.cpp`**. Full proxy rename (d3d11/dxgi/…) still requires the default build without **`DC_NO_MODULES`**.
- Details: With **`DC_NO_MODULES`**, CMake no longer compiles **`modules/audio`**, **`modules/controller`**, **`modules/example_dummy`**, or **`proxy_dll/*.cpp`** (rename-proxy forwarders); **`modules/module_registry.cpp`** stays in the target (empty registry when **`DC_INTERNAL_MODULES`** is off). **`InstallRealDXGIMinHookHooks`** is an inline no-op in **`dxgi_proxy_init.hpp`** in that configuration. **`version`** (**`version.lib`**) is linked for **`GetFileVersionInfo*`** / **`VerQueryValueW`** (**`main_entry`** ReShade detection), which **`version_proxy.cpp`** no longer pulls in. Supersedes the v0.13.85 note that module **`.obj`** files were still linked for **`DC_NO_MODULES`**.
- [cleanup] [settings] **Default overrides data layout** - **`default_overrides.cpp`** uses flat **`const`** row tables and **`strcmp`** scans instead of nested **`std::map`** / **`std::set`**, shrinking compile output for that TU (same per-exe defaults and UI display names).

## v0.13.85 (2026-04-01)
- [cleanup] [settings] **`-DcLite` build** - **`bd.ps1` / `bd_core.ps1` / `build_display_commander.ps1`** accept **`-DcLite`**, which configures **`-DDC_NO_MODULES=ON`**. CMake forces **built-in module registry off** and **external modules off** (overrides **`-MODULES`**). **`DC_INTERNAL_MODULES`** is wired from CMake (default on); **`module_registry.cpp`** registers audio/controller/example_dummy only when **`DC_INTERNAL_MODULES`** is on. Module object files still link; **`Initialize` / `OnEnabled`** are not run when nothing is registered.

## v0.13.84 (2026-04-01)
- [cleanup] **Persisted audio mute restore** - Applying the saved **Mute** checkbox to the OS session now runs in **Audio module `Initialize`** (right after **`InitMainNewTab`** loads main tab settings via **`InitializeNewUI`**), instead of **`InitMainNewTab`** itself.
- [cleanup] [ui] **Overlay VU bars in Audio module** - **`DrawOverlayVUBars`** (and the duplicate **`GetAudioChannelLabel`**) removed from **`main_new_tab.cpp`**; the performance overlay calls **`modules::audio::DrawOverlayVUBars`** (single implementation used by **`DrawOverlay`** and **Main** overlay). Dropped unused **`audio_backend`** / **`exponential_smooth`** includes from **`main_new_tab.cpp`**.

## v0.13.83 (2026-04-01)
- [cleanup] [compatibility] **Present-before module notification** - **`swapchain_events`** no longer calls **`xinput_widget::CheckAndHandleScreenshot()`** directly. Modules may register **`reshade_present_before_fn`**; **`NotifyEnabledModulesReshadePresentBefore()`** runs from the ReShade **`present`** path (before present). Controller registers **`OnReshadePresentBefore`** for the screenshot check. ReShade does not expose **`invoke_addon_event`** to add-ons, so this is an in-DC broadcast (same timing as the prior call; avoids re-dispatching **`present`**, which would recurse).

## v0.13.82 (2026-04-01)
- [cleanup] [hooks] **`NotifyModulesUninstallApiHooks`** - **`UninstallApiHooks`** no longer calls the Controller module directly. Modules may register **`on_uninstall_api_hooks_fn`**; the registry iterates all modules and invokes each non-null callback before LoadLibrary / message / DPI teardown and **`MH_DisableHook(MH_ALL_HOOKS)`**. Controller implements **`OnUninstallApiHooks`** (same WGI uninstall as **`OnDisabled`**, shared helper).

## v0.13.81 (2026-04-01)
- [cleanup] [hooks] **WGI uninstall from Controller module** - **`UninstallWindowsGamingInputHooks`** is no longer called directly from **`UninstallApiHooks`**. **Controller `OnDisabled()`** performs the uninstall; **`SetModuleEnabled(..., false)`** now invokes **`on_disabled_fn`** after releasing the module lock (was previously stored but never called). **`UninstallApiHooks`** previously called **`modules::controller::OnDisabled()`** for process teardown (superseded by **v0.13.82** notification API).

## v0.13.80 (2026-04-01)
- [cleanup] **Input remapping init from Controller module** - **`initialize_input_remapping()`** now runs in **Controller module `Initialize`** (via `InitializeModuleRegistry` inside the new UI setup) after the XInput and remapping widgets initialize. Removed duplicate calls from **`main_entry.cpp`** (`DoInitializationWithoutHwndSafe_Late`) and **`swapchain_events.cpp`** (`DoInitializationWithHwnd`).

## v0.13.79 (2026-04-01)
- [cleanup] **Input remapping under Controller module** - `input_remapping.cpp` / `input_remapping.hpp` moved from `input_remapping/` to `modules/controller/` (namespace unchanged: `display_commander::input_remapping`). Includes updated in `xinput_hooks.cpp`, `remapping_widget.hpp`, `swapchain_events.cpp`, `main_entry.cpp`, `main_new_tab.cpp`, and `hotkeys_tab.cpp`. Implementation includes now use `../../` paths and sibling `xinput_widget.hpp`.

## v0.13.78 (2026-04-01)
- [cleanup] [hooks] **Windows Gaming Input hooks under Controller module** - `windows_gaming_input_hooks.cpp` / `windows_gaming_input_hooks.hpp` moved from `hooks/input/` to `modules/controller/` (`display_commanderhooks::*` unchanged: `RoGetActivationFactory` detour, `InstallWindowsGamingInputHooks` / `UninstallWindowsGamingInputHooks`, `g_wgi_state`). Consumers outside the module include `modules/controller/windows_gaming_input_hooks.hpp`; controller sources use the sibling header.

## v0.13.77 (2026-04-01)
- [cleanup] [hooks] **XInput hooks under Controller module** - `xinput_hooks.cpp` / `xinput_hooks.hpp` moved from `hooks/input/` to `modules/controller/` (API remains `display_commanderhooks::*`). Includes updated in controller sources and `xinput_widget.cpp`; hook suppression / windows message hooks still live under `hooks/`.

## v0.13.76 (2026-04-01)
- [cleanup] **Remapping widget under Controller module** - `remapping_widget.cpp` / `remapping_widget.hpp` moved from `widgets/remapping_widget/` to `modules/controller/` (namespace unchanged: `display_commander::widgets::remapping_widget`). **InitializeRemappingWidget** now runs from **Controller module `Initialize`** together with the XInput widget; `new_ui_tabs.cpp` no longer references remapping init.

## v0.13.75 (2026-04-01)
- [cleanup] **XInput widget sources under Controller module** - `xinput_widget.cpp` / `xinput_widget.hpp` now live in `modules/controller/` (same `display_commander::widgets::xinput_widget` namespace for hooks and remapping). Includes updated in `xinput_hooks.cpp`, `input_remapping.cpp`, `swapchain_events.cpp`, and controller module files; removed `widgets/xinput_widget/`.

## v0.13.74 (2026-04-01)
- [cleanup] [ui] **XInput panel draw API** - Replaced the free function `DrawXInputWidget` with `XInputWidget::DrawIfReady` and stopped exporting `g_xinput_widget` from the widget header so the Controller module is the only external caller path for the panel.

## v0.13.73 (2026-04-01)
- [cleanup] [hooks] [ui] **Controller as a module** - Controller / XInput / Windows.Gaming.Input behavior is registered as the **Controller** module (Features toggle, tab id `controller`). When a DLL loads, Display Commander notifies enabled modules so the Controller module can attach hooks for XInput and `windows.gaming.input.dll` without hard-coding those DLL names in the global LoadLibrary handler. The Controller tab is registered like other module tabs (no duplicate manual tab entry). Installation is triggered only when the module is enabled. (Hook sources for XInput / WGI later moved to `modules/controller/`.)
  Details: `ModuleOnLibraryLoadedCallback` and `NotifyEnabledModulesOnLibraryLoaded` in `module_registry.*`; `modules/controller/controller_module.*`; `loadlibrary_hooks.cpp` dispatches to modules; `OnEnabled` / `RetryInstallXInputHooksIfEnabled` replace direct `InstallXInputHooks` in `main_entry.cpp` and `swapchain_events.cpp`. `InitializeModuleRegistry` and `SetModuleEnabled` invoke `on_enabled` after releasing the module SRWLOCK so LoadLibrary recursion cannot deadlock.
- [cleanup] [ui] **Controller tab layout in module** - The full Controller tab sequence (input polling rates, XInput panel, remapping) is composed in `modules/controller/controller_tab.*`. Hook/remap integration uses `GetSharedState` and related APIs from `modules/controller/xinput_widget.hpp` (namespace unchanged).

## v0.13.72 (2026-04-01)
- [cleanup] **GitHub Actions submodule checkout** - Removed a stale Git submodule pointer to `external-private/display-commander2-modules` from the repository index. That path is optional local-only content (see `DC_EXTERNAL_MODULES`); it was not listed in `.gitmodules`, so `actions/checkout` with recursive submodules failed with “No url found for submodule path”. CI and clones no longer hit that error.
  Details: `git rm --cached external-private/display-commander2-modules`; directory remains gitignored for developers who have the private tree.
- [ui] **Main tab Input Control layout** - **Clip Cursor** and **Unclip Cursor** are shown on one row so Input Control stays more compact.
  Details: `SameLine()` between the two checkboxes in `DrawMainTabOptionalPanelInputControl` in `main_new_tab.cpp`.
- [ui] **Continue rendering / Fake Fullscreen** - The Window Control checkbox label is now **Continue Rendering in Background (Fake Fullscreen)** so the same option is recognizable under both names.
  Details: checkbox label and tooltip in `main_new_tab.cpp`; `GetKeyDisplayNames` in `default_overrides.cpp`; README feature list.

## v0.13.71 (2026-04-01)
- [ui] [settings] **Main tab Audio optional panel** - When the Audio module is off under Main tab Features, the **Show Audio Control** toggle and the optional Audio section are hidden so you do not see a disabled placeholder. If **Show Audio Control** is on, the duplicate second **Audio control** block at the bottom of the Main tab is no longer drawn (one collapsing section only).
  Details: `modules::IsModuleEnabled("audio")` gates Advanced optional-panel UI and optional draw order in `main_new_tab.cpp`; `modules::audio::DrawMainTabInline` returns early when `show_main_tab_audio_control` is enabled.
- [new feature] [ui] [settings] [hooks] **Unclip Cursor** - You can turn on **Unclip Cursor** in Main tab Input Control so the game cannot lock the mouse to its window (every `ClipCursor` from the game is turned into a full release). It is mutually exclusive with **Clip Cursor**; if both were saved in config, **Unclip** is turned off on load.
  Details: `unclip_cursor_enabled` in `main_tab_settings.*`; `ClipCursor_Detour` forces `nullptr` to the original API; `continuous_monitoring` avoids `RestoreClipCursor` while unclip is on.

## v0.13.70 (2026-04-01)
- [removal] [ui] [settings] **Exclusive Keys feature removed** - Exclusive key-group controls were removed from Hotkeys, so Display Commander no longer applies automatic key-release/suppression behavior for grouped keys.
  Details: removed Exclusive Keys settings from `hotkeys_tab_settings.*` and `config/hotkeys_file.cpp`; removed the Exclusive Keys UI section and processing path from `ui/new_ui/hotkeys_tab.cpp`; exclusive-key hook helpers in `windows_message_hooks.cpp` were reduced to no-op behavior.
- [removal] [ui] [settings] **Stopwatch feature removed** - The stopwatch overlay and its related controls were removed to simplify the overlay and hotkey/action surface.
  Details: removed Stopwatch UI/overlay paths from `main_new_tab.cpp`, deleted `show_stopwatch` and `HotkeyStopwatch` settings wiring, removed stopwatch hotkey/action routes from `hotkeys_tab` and `input_remapping`, and removed stopwatch globals.
- [cleanup] [settings] **Input remapping actions can now be module-provided** - Gamepad action remaps now support module-registered action callbacks, so audio action remaps are handled by the Audio module instead of direct backend calls from input remapping.
  Details: added module action specs/registry querying and trigger APIs in `module_registry`; moved audio remap actions (`mute/unmute`, game/system volume up/down) into `modules/audio/audio_module.cpp`; `input_remapping.cpp` now triggers module actions and appends enabled module actions to available action list.
- [cleanup] [settings] **System volume hotkeys moved to Audio module hotkey registration** - System volume up/down hotkeys are now provided by the Audio module via module hotkey callbacks, so the Hotkeys tab no longer depends on direct audio backend functions.
  Details: removed built-in `system_volume_up` / `system_volume_down` actions from `ui/new_ui/hotkeys_tab.cpp`; added equivalent module hotkey callbacks in `modules/audio/audio_module.cpp` and registration through `FillHotkeys`.
- [cleanup] [settings] **Audio volume polling moved out of continuous monitoring into Audio module thread** - Per-second game/system volume refresh now runs from an Audio module-owned worker thread, so audio state polling no longer depends on generic continuous monitoring scheduling.
  Details: removed `Every1sVolume` from `continuous_monitoring.cpp`; Audio module now starts a dedicated 1s volume sync loop from `modules/audio/audio_module.cpp`.
- [cleanup] [hooks] **Audio background monitor startup moved into Audio module lifecycle** - Audio background monitoring is now started by the Audio module enable path instead of core swapchain initialization, keeping module ownership clearer.
  Details: removed `RunBackgroundAudioMonitor` thread startup from `swapchain_events.cpp`; added Audio module `on_enabled` callback startup in `modules/audio/audio_module.cpp` and wired it in `module_registry.cpp`.
- [ui] [settings] **Main tab module controls now render as full control headers** - Enabled modules can now render full collapsing control sections in Main tab near core controls (like Resolution), so module-owned controls are placed in a consistent location.
  Details: added `DrawEnabledModulesMainTabInline(...)` in `module_registry` and moved invocation from the Features list row to the main control area; Audio now renders its own `Audio control` collapsing header from `modules/audio/audio_module.cpp`.
- [cleanup] [ui] [settings] **Audio UI ownership fully moved into the Audio module** - Audio settings rendering is now owned by `modules/audio` instead of `main_new_tab`, and modules can optionally draw inline content in Main tab Features.
  Details: added optional module callback for Main tab inline rendering in `module_registry`; moved audio settings UI implementation into `modules/audio/audio_module.cpp`; Main tab now invokes inline module UI by module id.
- [new feature] [settings] [ui] **Module hotkeys can self-register via module registry** - External modules can now provide their own hotkeys (name, default binding, callback) without adding per-hotkey wiring in the main repo, so module hotkey integration is easier to maintain.
  Details: `module_registry` now supports hotkey specs; Hotkeys tab/runtime consumes enabled-module hotkeys dynamically; dynamic `ModuleHotkey_*` keys are persisted in shared `hotkeys.toml`.
- [bugfix] [settings] [ui] **Fixed DLSS quality preset override with Frame Generation** - Fixed a case where changing DLSS quality preset in-game could fail when Frame Generation was active, so preset changes now apply correctly during gameplay.
- [cleanup] [ui] [settings] **Audio backend physically relocated under module path** - Internal audio backend files are now stored under the Audio module tree, making module ownership clearer while preserving existing audio behavior and settings.
  Details: moved backend sources from `src/addons/display_commander/audio/` to `src/addons/display_commander/modules/audio/backend/` and updated all include sites to `audio_backend.hpp`.
- [new feature] [ui] [settings] **Audio moved into the module system** - Audio controls now run as a dedicated `Audio` module, so tab visibility, overlay rendering, and audio hotkeys follow the module enable/disable path consistently.
  Details: added `modules/audio/audio_module.*`, registered in `module_registry`; Main tab optional Audio panel now delegates through module draw path; `mute_unmute` / `volume_up` / `volume_down` moved from core hotkeys to module hotkeys.

## v0.13.68 (2026-03-31)
- [bugfix] [critical] **Fixed crash when unloading modules** - Display Commander now shuts down module instances more safely during unload, preventing rare crashes when modules are being removed or the addon is exiting.
- [new feature] [cleanup] **Added in-repo example dummy module** - Added a minimal built-in module template (tick + tab + overlay callbacks) to make creating new modules easier and less error-prone.
- [new feature] [ui] [settings] **Added modules** - External modules now can be loaded if needed.

## v0.13.68 (2026-03-31)
- [settings] [hooks] [ui] [experimental] **Remove UI for unneeded feature** - Cleanup.

## v0.13.67 (2026-03-31)
- [settings] [cleanup] **Optional private external modules build flag (`-MODULES`)** - Added a new opt-in build switch so private/internal modules can stay outside the public source tree and only compile when explicitly requested.
  Details: `bd.ps1`, `bd_core.ps1`, and `build_display_commander.ps1` now support `-MODULES`; CMake option `DC_EXTERNAL_MODULES` controls private module compilation from `external/display-commander2-modules/src/nmodules`.
- [settings] [ui] **Public-by-default module loading** - Default builds now load only public in-repo modules; private modules are registered only in `-MODULES` builds.
  Details: `module_registry.cpp` now splits registration into public and private paths, with duplicate module-id guard and conditional private registration when `DC_EXTERNAL_MODULES=1`.
- [bugfix] [ui] **NVAPI latency timestamp unit fix** - Fixed NVAPI Reflex debug/report timestamps being interpreted as nanoseconds even though NVAPI reports microseconds, so timing graphs and relative values are now scaled correctly.
  Details: `src/addons/display_commander/latency/reflex_provider.cpp` now converts `NvAPI_D3D_GetLatency` frame-report timestamps from `us` to `ns` before storing them in `NvapiLatencyFrame` `*_time_ns` fields.
- [new feature] [ui] [settings] **Module registry with NVAPI Latency tab** - Added a new module system entry point so Features can list modules dynamically, and introduced an NVAPI Latency module with its own tab and on/off toggle.
  Details: new module registry and NVAPI latency module under `src/addons/display_commander/modules/`; Main tab Features now iterates module entries; per-frame tick hooks call module updates and the NVAPI Latency tab graphs Simulation Start, Present Start, and Render End using a 1024-sample cyclic buffer.
- [settings] [hooks] [ui] **Flip Metering: optional NVAPI suppression and net-ON status** - DXGI Control now has an **Allow** checkbox (default on). When off, `NvAPI_QueryInterface` for D3D12 SetFlipConfig returns nullptr and counts successful suppressions. The ON/OFF line is ON only when QueryInterface calls exceed suppressions (net times the game received the pointer).
- [ui] [experimental] **Reflex last-10-frames debug table** - Added a Debug-subtab view that shows up to 10 recent NVAPI Reflex latency frame reports with a manual **Refresh** button. Timestamp columns are displayed relative to the smallest non-zero timestamp, and zero values show as `N/A` for easier comparison.

## v0.13.66 (2026-03-31)
- [bugfix] [settings] **FPS limit load vs slider max** - If your saved **FPS Limit** or **Background FPS Limit** is higher than the current slider maximum (from monitor refresh), it is no longer reset to the default on load; the saved value is kept. Sliders still cap edits to the current max.
  Details: `FloatSetting::preserve_over_max_on_load` in `settings_wrapper.*`; enabled for `fps_limit` and `fps_limit_background` in `main_tab_settings.cpp`.

## v0.13.65 (2026-03-31)

- [bugfix] [compatibility] **ReShade .addon64 / .addon32 load** - Fixed Display Commander not loading when ReShade loads it from the Addons folder as `zzz_display_commander.addon64` or `zzz_display_commander.addon32`.
  Details: `AddonInit` / `FinishAddonRegistration` in `addon.cpp` — wait for `DC_STATE_HOOKED` before registering, then unregister and re-register the addon and DC overlay with ReShade so initialization matches the hooked startup path.

## v0.13.64 (2026-03-31)
- [cleanup] [hooks] **FPS limiter changes reverted** - Recent FPS limiter–related NVAPI and Vulkan low-latency hook work has been rolled back for now so behavior matches the prior release line while that approach is revisited.
  Details: `nvapi_hooks.cpp` and `nvlowlatencyvk_hooks.cpp` no longer carry the experimental FPS limiter path from the last few patches.

## v0.13.63 (2026-03-31)
- **NVAPI Reflex latency stats in overlay** - Added an optional NVAPI-backed PC latency and GPU frame time line to the performance overlay, powered by `NvAPI_D3D_GetLatency` and Reflex markers.
  Details: Enabled via the Main tab → Test Overlay → NVAPI stats subsection; values are smoothed over the NVAPI frame report window and only queried when the checkbox is on (to avoid extra driver calls when unused)

## v0.13.62 (2026-03-31)
- [bugfix] **FG frame limiter input latency** - Fixed input latency issues in FG frame limiter.

## v0.13.61 (2026-03-30)
- [ui] [bugfix] **Limit Real frames** - Fixed incorrect display of the **Limit Real frames: on** line in the performance overlay so it only shows when appropriate.

## v0.13.60 (2026-03-29)
- [cleanup] **Version bumps now rebuild less code** - Changing the Display Commander version in CMake now updates a generated version header instead of changing compile definitions for every source file, so version-only bumps avoid unnecessary full recompiles.
  Details: `src/addons/display_commander/CMakeLists.txt` now generates `version_config.hpp` via `configure_file`, and `src/addons/display_commander/version.hpp` reads version macros from that generated header.

## v0.13.59 (2026-03-29)
- [hooks] [ui] **Flip Metering detection indicator in DXGI Control** - Display Commander now shows a simple `Flip Metering: ON/OFF` status in Main tab DXGI Control, so you can immediately see if that path was queried in the current session.

## v0.13.58 (2026-03-29)
- [settings] [ui] [compatibility] **ReShade screenshots/shader-path toggles are now local and instant** - The Addons tab checkboxes for `./Screenshots` and global shader/texture search paths now use local Display Commander config keys instead of marker files, and apply to ReShade immediately when clicked.
  Details: `src/addons/display_commander/ui/new_ui/addons_tab.cpp` now stores these toggles in `[DisplayCommander] ReShadeScreenshotPathEnabled` and `ReShadeGlobalShadersTexturesPathsEnabled` and re-runs `OverrideReShadeSettings` on toggle; `src/addons/display_commander/main_entry.cpp` now reads those local keys and also removes previously injected ReShade paths/settings when toggles are turned off.

## v0.13.57 (2026-03-29)
- [new feature] [ui] [settings] **Addon URL download list in ReShade tab** - You can now keep a list of addon URLs, add/remove rows with `+`/`-`, and click **Download** next to each URL to fetch addons directly into Display Commander’s global ReShade Addons folder.
  Details: implemented URL list persistence (`ADDONS.AddonDownloadUrls`) and per-row download/install flow in `src/addons/display_commander/ui/new_ui/addons_tab.cpp`; successful downloads are auto-enabled in `ADDONS.EnabledAddons`.
- [ui] [settings] **ETag update checks for addon URLs** - The URL downloader now remembers server ETags after download and can check if newer files are available using **Check** per URL and **Check All URLs** from the same toolbar row.
  Details: added persisted ETag map storage (`ADDONS.AddonDownloadEtags`) and WinHTTP HEAD-based comparison in `src/addons/display_commander/ui/new_ui/addons_tab.cpp`.
- [cleanup] **Shared UTF/string helpers moved to utils** - UTF-8/Wide conversion and ASCII trim helpers used by addon URL downloads are now centralized in a reusable utility module to avoid UI-local duplication.
  Details: added `src/addons/display_commander/utils/string_utils.hpp` and `src/addons/display_commander/utils/string_utils.cpp`; `src/addons/display_commander/ui/new_ui/addons_tab.cpp` now uses `display_commander::utils` helpers.

## v0.13.56 (2026-03-29)

- [ui] [settings] [compatibility] **Screenshot path override marker and checkbox** - Added a new **Screenshots** section in the ReShade tab with an **Enable screenshots path** checkbox. The toggle state now follows a marker file, and screenshot path overrides run only when that marker exists.
  Details: added `.SCREENSHOT_PATH` marker handling in `src/addons/display_commander/ui/new_ui/addons_tab.cpp`; `src/addons/display_commander/main_entry.cpp` now gates `OverrideReShadeSettings_ScreenshotPaths` behind marker-file existence.
- [ui] **Texture Filtering moved under DXGI Control** - The Texture Filtering section is now shown inside the Main tab’s DXGI Control panel, so related DXGI/swapchain and sampler tuning options are grouped in one place.
  Details: updated `src/addons/display_commander/ui/new_ui/main_new_tab.cpp` to render Texture Filtering from `DrawMainTabOptionalPanelDxgiControl` and removed it as a separate optional panel draw path.
- [ui] **Shaders paths UI** - Added a new UI control in the Addons tab for shaders/textures paths, making it easier to enable or disable global shader path usage from the interface.
- [cleanup] **Dropped dead code** - Removed a large amount of unused/dead code paths to simplify maintenance and reduce project complexity.
- [cleanup] [hooks] **DLL load logs now use a whitelist** - `LoadLibraryExW` and `LdrLoadDll` logging now prints only for a small allowlist of relevant graphics/NGX/overlay DLLs, reducing noisy API-set spam (for example `api-ms-win-core-*`) in startup logs.
  Details: added a concise whitelist gate in `src/addons/display_commander/hooks/loadlibrary_hooks.cpp` around those hook log lines.
- [cleanup] [settings] **Removed stale Main tab DC folders toggle setting** - Deleted the obsolete `show_main_tab_dc_folders` setting and its Advanced Settings checkbox entry to avoid stale references.
  Details: removed usage from `src/addons/display_commander/ui/new_ui/main_new_tab.cpp` and deleted the setting from `src/addons/display_commander/settings/main_tab_settings.hpp` and `src/addons/display_commander/settings/main_tab_settings.cpp`.
- [cleanup] [settings] **Removed stale Main tab CPU Control toggle setting** - Deleted the obsolete `show_main_tab_cpu_control` setting and its Advanced Settings checkbox entry to avoid stale references.
  Details: removed usage from `src/addons/display_commander/ui/new_ui/main_new_tab.cpp` and deleted the setting from `src/addons/display_commander/settings/main_tab_settings.hpp` and `src/addons/display_commander/settings/main_tab_settings.cpp`.
- [cleanup] [settings] **Removed stale Main tab NVIDIA Control toggle setting** - Deleted the obsolete `show_main_tab_nvidia_control` setting and its Advanced Settings checkbox entry to avoid stale references.
  Details: removed usage from `src/addons/display_commander/ui/new_ui/main_new_tab.cpp` and deleted the setting from `src/addons/display_commander/settings/main_tab_settings.hpp` and `src/addons/display_commander/settings/main_tab_settings.cpp`.
- [cleanup] [settings] **Removed stale Main tab Overlay Windows toggle setting** - Deleted the obsolete `show_main_tab_overlay_windows` setting and its Advanced Settings checkbox entry to avoid stale references.
  Details: removed usage from `src/addons/display_commander/ui/new_ui/main_new_tab.cpp` and deleted the setting from `src/addons/display_commander/settings/main_tab_settings.hpp` and `src/addons/display_commander/settings/main_tab_settings.cpp`.
- [ui] [settings] **Per game folders controls in ReShade tab** - Added a new **Per game folders** section with an enable checkbox linked to `.DC_CONFIG_GLOBAL`, plus quick buttons to open the current game's global and local folders.
  Details: implemented in `src/addons/display_commander/ui/new_ui/addons_tab.cpp`; checkbox state reads marker-file presence and creates/removes the marker on toggle.

## v0.13.55 (2026-03-29)

- [settings] [compatibility] [ui] **Global shaders/textures marker gate and checkbox** - Display Commander now adds global `Reshade\Shaders` and `Reshade\Textures` paths only when `%LocalAppData%\Programs\Display_Commander\.GLOBAL_SHADERS` exists, and the Addons tab exposes a checkbox that toggles this marker file directly.
  Details: `OverrideReShadeSettings_AddDisplayCommanderPaths` in `src/addons/display_commander/main_entry.cpp` checks `.GLOBAL_SHADERS`; `src/addons/display_commander/ui/new_ui/addons_tab.cpp` adds the checkbox under **Shaders** and keeps it synced to marker-file existence.

- [cleanup] [hooks] **DXGI color-space logs now print raw enum values** - Color-space diagnostics now log the numeric DXGI color-space value directly, reducing helper indirection in swapchain logging paths.
  Details: removed `GetDXGIColorSpaceString` and `utils/dxgi_color_space.hpp`; updated logging call sites in `src/addons/display_commander/swapchain_events.cpp` and `src/addons/display_commander/hooks/dxgi/dxgi_present_hooks.cpp`.

- [removal] [hooks] **Sampler creation hook removed** - Display Commander no longer intercepts ReShade sampler creation, so it no longer rewrites sampler filter/anisotropy or mip LOD bias at sampler-create time.
  Details: removed `OnCreateSampler` declaration/implementation from `src/addons/display_commander/swapchain_events.hpp` and `src/addons/display_commander/swapchain_events.cpp`.
- [removal] [hooks] **Resource-view creation hook removed** - Display Commander no longer intercepts ReShade resource-view creation callbacks.
  Details: removed `OnCreateResourceView` implementation from `src/addons/display_commander/swapchain_events.cpp` and removed its event wiring from `src/addons/display_commander/main_entry.cpp`.
- [cleanup] [hooks] **DXGI swapchain wrapper usage removed** - Display Commander no longer replaces DXGI-created swapchains with `DXGISwapChain4Wrapper`; factory paths now keep native swapchain objects.
  Details: removed wrapper replacement steps from `src/addons/display_commander/hooks/dxgi/dxgi_factory_wrapper.cpp` swapchain creation methods and switched Main tab runtime gating to `g_present_update_after2_called` in `src/addons/display_commander/ui/new_ui/main_new_tab.cpp`.
- [removal] [hooks] **DDraw present hook support removed** - Display Commander no longer installs DirectDraw `ddraw.dll` present/Flip hooks (and the associated FPS-limiter callsite) when `ddraw.dll` loads.
  Details: stubbed `src/addons/display_commander/hooks/ddraw/ddraw_present_hooks.cpp` and removed the runtime wiring from `src/addons/display_commander/hooks/loadlibrary_hooks.cpp`.
- [removal] [nvapi] **NVIDIA profile search/edits removed** - Display Commander no longer queries or edits NVIDIA driver profiles via the NVIDIA profile-search backend.
  Details: disabled `src/addons/display_commander/nvapi/nvidia_profile_search.cpp` implementation and hid the Main tab “Create profile” action in `src/addons/display_commander/ui/new_ui/main_new_tab.cpp`.
- [removal] [nvapi] **NVPI Reference XML parsing removed** - Display Commander no longer parses `Reference.xml` to resolve “Smooth Motion - Allowed APIs”; it now uses the built-in fallback values only.
  Details: simplified `src/addons/display_commander/nvapi/nvpi_reference.cpp` (fallback-only implementation).
- [removal] [hooks] **DirectInput (dinput8/dinput) hooks removed** - Display Commander no longer installs DirectInput hooks for `dinput8.dll` / `dinput.dll`.
  Details: replaced `src/addons/display_commander/hooks/input/dinput_hooks.cpp` with link-safe stubs and removed the runtime wiring from `src/addons/display_commander/hooks/loadlibrary_hooks.cpp`.
- [cleanup] [hooks] **Dead hook suppression entries removed** - Display Commander no longer carries suppression-manager logic for hook types that are no longer installed.
  Details: removed `HookSuppressionManager` branches for `HookType::D3D11_DEVICE`, `HookType::D3D12_DEVICE`, `HookType::DINPUT`, `HookType::DINPUT8`, `HookType::D3D9`, and `HookType::WINDOW_PROC` from `src/addons/display_commander/hooks/hook_suppression_manager.cpp`.
- [removal] [hooks] **GameInput hooks removed** - Display Commander no longer installs GameInput hooks (`GameInputCreate`) from `GameInput.dll`.
  Details: replaced `src/addons/display_commander/hooks/input/game_input_hooks.cpp` with stubs and removed runtime wiring from `src/addons/display_commander/hooks/loadlibrary_hooks.cpp`.

- [ui] **Addons tab ReShade headers removed** - Removed the “ReShade Config” and “Global ReShade” collapsible header labels from the Addons tab so the controls are always visible.
  Details: updated `src/addons/display_commander/ui/new_ui/addons_tab.cpp`.
- [removal] [ui] **Suppress ReShade clock option removed** - Removed the “Suppress ReShade Clock” option and its override, so Display Commander no longer forces ReShade `OVERLAY.ShowClock=0`.
  Details: removed UI + `ShowClock` override from `src/addons/display_commander/ui/new_ui/addons_tab.cpp` and `src/addons/display_commander/main_entry.cpp`.
- [removal] [cleanup] [hooks] **Swapchain power-saving GPU event handlers removed** - Removed the background power-saving ReShade event handlers module (`swapchain_events_power_saving`) so DC no longer suppresses dispatch/copy/update/draw-related GPU operations via this feature path.
  Details: removed the module integration from `src/addons/display_commander/main_entry.cpp` and `src/addons/display_commander/swapchain_events.cpp`, and deleted `src/addons/display_commander/swapchain_events_power_saving.cpp`.
- [removal] [cleanup] [hooks] **PE static import logging removed** - Display Commander no longer logs per-module “known DLL” markers or static-import DLL name lists when modules are loaded.
  Details: removed `../utils/pe_static_imports.hpp` usage from `src/addons/display_commander/hooks/loadlibrary_hooks.cpp` and deleted `src/addons/display_commander/utils/pe_static_imports.cpp`.
- [removal] [cleanup] **ReShade replace-after-exit script removed** - Display Commander no longer provides the “Replace with global after game closes” helper that started a background script to copy the global ReShade DLL after the game exited.
  Details: removed `src/addons/display_commander/utils/reshade_replace_after_exit.cpp`.
- [removal] [ui] **DC Service status UI removed** - Display Commander no longer shows DC Service (RunDLL auto-injection) start/stop status indicators in the Advanced tab.
  Details: removed `DrawDcServiceStatusIndicators` / `DrawDcServiceSection` wiring from `src/addons/display_commander/ui/new_ui/advanced_tab.cpp` and deleted `src/addons/display_commander/utils/dc_service_status.cpp`.
- [removal] [cleanup] **RunDLL NvAPI SetDWORD entry points removed** - Display Commander no longer exposes `RunDLL_NvAPI_SetDWORD` and the helper `RunNvApiSetDwordAsAdmin`, removing the rundll32/UAC elevation workflow for per-exe NVAPI profile setting edits.
  Details: removed the export/helper implementation from `src/addons/display_commander/main_entry.cpp` and deleted `src/addons/display_commander/nvapi/run_nvapi_setdword_as_admin.hpp`.
- [removal] [cleanup] [hooks] **RunDLL injection entry points removed** - Display Commander no longer exposes or runs the rundll32-based process injection commands (`Start`, `Stop`, `Service30`, `StartAndInject`, `WaitAndInject`), removing legacy remote-injection and global CBT-hook paths.
  Details: removed injection implementation from `src/addons/display_commander/main_entry.cpp`, deleted `src/addons/display_commander/utils/rundll_injection.cpp` and `src/addons/display_commander/utils/rundll_injection_helpers.hpp`, and removed related exports from `src/addons/display_commander/proxy_dll/exports.def`.
- [removal] [cleanup] [hooks] [ui] **Hook statistics counters removed from XInput/DirectInput/Windowing paths** - Display Commander no longer collects and displays per-hook total/unsuppressed counters for these hooks, reducing internal bookkeeping while keeping hook behavior unchanged.
  Details: removed hook-stat counter updates from `hooks/input/xinput_hooks.cpp`, `hooks/input/dinput_hooks.cpp`, `hooks/windows_hooks/api_hooks.cpp`, and `hooks/system/display_settings_hooks.cpp`; removed the XInput hook statistics block from `widgets/xinput_widget/xinput_widget.cpp`.
- [removal] [cleanup] [ui] **SDR content brightness (Windows) implementation removed** - Removed the internal Windows SDR white-level adjustment implementation (dwmapi ordinal hook). This removes the feature wiring while keeping the rest of the display UI intact.
  Details: deleted `src/addons/display_commander/display/sdr_white_level.cpp` and removed the `display/sdr_white_level.hpp` include from `src/addons/display_commander/ui/new_ui/main_new_tab.cpp`.

- [removal] [cleanup] [hooks] **Display Commander cross-load and multi-instance detection removed** - Display Commander now runs only as the currently loaded module and no longer chain-loads another DC copy from local/global version folders. This avoids hidden loader handoff paths and keeps startup behavior explicit.
  Details: removed loader-only global/local `LoadLibraryW(addon_path)` branches and removed early multiple-Display-Commander detection/refusal flow in `src/addons/display_commander/main_entry.cpp`.
- [removal] [ui] **Main tab DC folders cleanup** - Removed the **Display Commander** and **Reshade** blocks from **DC folders** to simplify that panel and remove controls tied to now-removed cross/global loading paths.
  Details: removed `DrawUpdatesDisplayCommanderHeader` and `DrawUpdatesReshadeHeader` usage/implementations in `src/addons/display_commander/ui/new_ui/main_new_tab.cpp`.
- [cleanup] [settings] **Game default overrides: TOML parsing removed** - The embedded per-exe “game default overrides” are now hardcoded in code instead of being parsed from `game_default_overrides.toml`, keeping behavior identical while removing the parsing dependency.
  Details: updated `src/addons/display_commander/config/default_overrides.cpp`; UI still reports the same active overrides and “Apply to config” persists them unchanged.
- [removal] [cleanup] **Per-game default overrides TOML resource removed** - Display Commander no longer embeds `game_default_overrides.toml` into the addon DLL; per-exe defaults are applied purely via code-based exe detection.
  Details: removed RCDATA 304 embedding from `src/addons/display_commander/CMakeLists.txt`, deleted `src/addons/display_commander/res/game_default_overrides.toml` and `src/addons/display_commander/res/game_default_overrides.rc.in`.
- [removal] [cleanup] [settings] **TOML config backend removed (toml++ parsing eliminated)** - Display Commander no longer relies on `toml++` for its config parsing. `DisplayCommander.ini` is now the primary config storage again, and an existing `DisplayCommander.toml` is migrated once on first load.
  Details: updated `src/addons/display_commander/config/display_commander_config.cpp`, removed `toml++` from hotkeys/chords one-time migrations (`config/hotkeys_file.cpp`, `config/chords_file.cpp`), and removed `external/tomlplusplus/include` from `src/addons/display_commander/CMakeLists.txt`.
- [cleanup] [compatibility] **ReShade DLL load path simplified (local then global)** - ReShade is now loaded with a strict two-step fallback: prefer `Reshade64.dll` / `Reshade32.dll` next to the game exe, and only if missing fall back to the global `Display_Commander\Reshade` DLL.
  Details: removed `ReshadeLocationType` + multi-location selection from `src/addons/display_commander/utils/reshade_load_path.hpp/.cpp`.
- [cleanup] [compatibility] **Removed hardcoded ReShade version defaults from loader** - The ReShade load-path code no longer keeps `DEFAULT_VERSION` or `RESHADE_VERSIONS_FALLBACK` constants. If legacy config migration does not provide a version, loading falls back to the normal local→global DLL search.
  Details: cleaned `src/addons/display_commander/utils/reshade_load_path.cpp/.hpp` by removing the old version-list API and constants.
- [bugfix] **Fix Streamline settings build stability** - Prevents relying on transitive includes, making Streamline tab settings compile more reliably across build setups.
  Details: updated `src/addons/display_commander/settings/streamline_tab_settings.hpp` (added missing `<vector>` include) and adjusted include grouping in `streamline_tab_settings.cpp`.

## v0.13.54 (2026-03-29)

- [removal] [ui] [settings] [hooks] **2nd FPS limiter (generated frames)** - Removed the secondary FPS limiter path for generated frames. Frame pacing now uses only the primary limiter flow, which simplifies configuration and avoids stacking two separate pacing stages.
  Details: removed `fps_limiter_fg2_enabled` and `fps_limiter_fg2_target_boost_percent` from `main_tab_settings.*`, removed the Main tab FG2 controls, and deleted FG2 pre-present pacing logic from `swapchain_events.cpp`.
- [removal] [cleanup] **Removed expert flag-file modes** - Display Commander no longer supports the game-directory flag files `.NO_RESHADE`, `.NODC`, `.UI`, `.NO_EXIT`, or `.GET_PROC_ADDRESS`.
  Details: removed flag scanning and related mode globals from `src/addons/display_commander/main_entry.cpp`, removed `.NO_EXIT` suppression from the window/process exit hooks, and removed the `.GET_PROC_ADDRESS` GetProcAddress logging path.
- [removal] [cleanup] **Removed `.DLL_DETECTOR` mode** - Display Commander no longer supports the `.DLL_DETECTOR` startup flag and no longer exits early to copy itself into `dlls_loaded`.
  Details: removed `DllDetectorCopyToLoadedIfEnabled` and its `DLL_PROCESS_ATTACH` early-return path in `src/addons/display_commander/main_entry.cpp`; removed the `.DLL_DETECTOR` bullet from `README.md`.

## v0.13.53 (2026-03-29)

- [removal] [cleanup] **Taskbar helper implementation removed** - Display Commander no longer performs taskbar hide/show actions at runtime. This removes one source of shell/taskbar state changes while keeping existing call sites safe.
  Details: deleted `utils/taskbar_helper.cpp`; `utils/taskbar_helper.hpp` now provides no-op inline stubs for `UpdateTaskbarVisibility` and `RestoreTaskbarIfHidden`.

## v0.13.52 (2026-03-29)

- [removal] [cleanup] **Disable `dlls_to_load` folder scanning** - Display Commander no longer reads or creates `dlls_to_load`, `dlls_to_load/before_reshade`, or `dlls_to_load/after_reshade` during startup. This removes folder-based pre/post-ReShade DLL loading without changing normal addon/proxy loading paths.
  Details: `ProcessAttach_LoadDllsFromConfigDirectory` is now a no-op; references in README were updated accordingly.

## v0.13.51 (2026-03-29)

- [cleanup] **Post-ReShade addons load in place** - `.dc64r` / `.dc32r` / `.dcr` addons are now loaded directly from the addon directory instead of being copied or hard-linked into a per-process temp folder. This simplifies cleanup and matches the behavior of before-ReShade addons; updating those DLLs now typically requires restarting the game.
  Details: `ProcessAttach_LoadLocalAddonDllsAfterReShade` now scans the addon directory and calls `LoadLibraryW` on matching files; `CleanupPostReShadeAddonTempDir` and `utils/safe_remove.*` were removed; `LoadDllsFromConfigDirectory` uses a shared extension-aware helper.

## v0.13.50 (2026-03-29)

- [removal] [cleanup] **Platform API detector** - Removed `utils/platform_api_detector.*` (DLL-name heuristics for Steam/Epic/GOG/etc., game-directory scan, `TestWhitelist` store-path patterns, and debug logging). **ReShade load-from-Documents** path in `ProcessAttach_TryLoadReShadeWhenNotLoaded` no longer refuses when no platform DLL is detected and the exe path is not on the old whitelist.

## v0.13.49 (2026-03-29)

- [removal] [compatibility] **winhttp.dll, bcrypt.dll, and dinput8.dll proxy modes** - Display Commander no longer exports WinHTTP, BCrypt/CNG, or DirectInput8 APIs for proxy forwarding. Rename the addon to those names only if you use a different workflow; supported proxy names remain (e.g. dxgi, d3d11, dbghelp). The Main tab winhttp proxy warning and static `bcrypt.lib` linking were removed accordingly.
  Details: deleted `proxy_dll/winhttp_proxy.*`, `bcrypt_proxy.*`, `dinput8_proxy.*`; trimmed `exports.def`; `loadlibrary_hooks` / `dc_load_path` / `main_entry` / `proxy_detection` lists updated.

## v0.13.48 (2026-03-29)

- [removal] [ui] **Advanced tab Debug Tools** - Removed the **Print Detour Call Tracker Info** button and the **Debug Tools** collapsible (it had no other controls). Detour call tracking code remains for other uses.

## v0.13.47 (2026-03-29)

- [removal] [ui] [settings] **Network updates and downloads** - Removed all WinInet/GitHub/reshade.me usage from the addon: no automatic “check for updates”, no Download buttons for Display Commander or ReShade, no remote ReShade version list or “newest version” / “download debug” UI in DC folders. The addon no longer links `wininet.lib`.
  Details: deleted `reshade_version_download.*`; slimmed `version_check` to version-string helpers and `GetDownloadDirectory()`; `reshade_load_path` uses an offline version list only.
- [settings] **DC Shaders/Textures paths** - Display Commander always adds its Shaders/Textures folders to ReShade `EffectSearchPaths` and `TextureSearchPaths` when overriding ReShade settings. Removed the `add_dc_to_reshade_shader_paths` setting and the code path that removed those paths from config.

## v0.13.46 (2026-03-29)

- [removal] [ui] **Main tab VSync & Tearing** - Removed `DrawDisplaySettings_VSyncAndTearing_Checkboxes_NoReshadeMode` (traffic-based DXGI/D3D9 controls and “Last D3D9 (no-ReShade)” status). The section always uses `DrawDisplaySettings_VSyncAndTearing_Checkboxes_Reshade` now.
- [removal] [cleanup] **file_sha256** - Removed unused `utils/file_sha256.cpp` / `file_sha256.hpp` (`ComputeFileSha256` via BCrypt). Nothing in the addon referenced them after earlier standalone UI cleanup.
- [removal] [hooks] [settings] [experimental] **D3D9 DXT/BC CreateTexture dimension fix** - Removed `D3D9FixCreateTextureDimensions` and all hook logic that rounded `CreateTexture` / `CreateVolumeTexture` / `CreateCubeTexture` sizes to multiples of 4 for compressed formats; removed the Experimental **Direct3D 9** UI block that toggled it. `UpgradePoolForDevice9Ex` (managed pool for D3D9Ex) is unchanged.
- [removal] [ui] **Main tab DC folders** - Removed the **Addons** updates subsection (`DrawUpdatesAddonsHeader`), which only showed a TODO placeholder under ReShade/Display Commander headers. Add-on folder access remains on the Add-ons tab and the **Addons** button in the DC folders row.
- [removal] [ui] [experimental] **Experimental tab** - Removed the **Anisotropic Filtering Upgrade** section (master enable and per-filter upgrades). `force_anisotropic_filtering` and related keys in `experimental_tab_settings` still apply if set in config; Main tab **Anisotropic Level** is unchanged.
- [removal] [ui] [experimental] **Debug / Experimental tab** - Removed the **Debug Output Hooks** section (log-to-ReShade toggle, statistics, reset). Hooks and `debug_output_log_to_reshade` / `debug_output_show_stats` in config still apply.
- [removal] [ui] [experimental] **Debug / Experimental tab** - Removed the **Developer Tools** section (link dependencies list, OnCreateSwapchain apply toggle, resolution spoof controls, debugger break / crash test / unload ReShade buttons). Related `experimental_tab_settings` keys still apply if set in config.
- [removal] [ui] [experimental] **Experimental → Monitor Settings** - Removed the monitor / resolution / refresh **DrawMonitorSettings** UI (and the **Monitor Settings** sub-tab). The three persisted `BoolSetting`s (`AutoApplyResolution`, `AutoApplyRefresh`, `ApplyDisplaySettingsAtStart`) remain in `monitor_settings.*` for existing config and `main_entry` reset logic.
- [ui] [experimental] **Experimental tab** - Removed the **Direct3D 9 FLIPEX Upgrade** block (FlipEx toggles, status text, and how-it-works copy). D3D9 FlipEx is still configurable from the Main tab (VSync & Tearing).
- [cleanup] **DisplayCommander.log** - always rotate log.
- [removal] [experimental] [settings] [ui] [hooks] **Removed unused code**.
- [removal] **Removed boiii.exe mod** specific code -- It's no longer needed.

## v0.13.45 (2026-03-29)

- [removal] [hooks] **Remove reframework specific code** -- it's no longer needed.
## v0.13.44 (2026-03-29)
- [removal] [experimental] [settings] [ui] [hooks] **Removed unused code**.

## v0.13.43 (2026-03-29)

- [bugfix] **NVAPI actual refresh rate monitor** - Ignores Adaptive Sync samples whose implied frame time exceeds 100 ms (reduces graph spikes from poll timeouts / stale flip timestamps).
  Details: `kMaxImpliedFrameTimeMs` in `nvapi_actual_refresh_rate_monitor.cpp`.

## v0.13.42 (2026-03-29)

- [cleanup] **NVAPI GPU util sampling on monitoring thread** - Off-loaded work off the main rendering thread.

## v0.13.41 (2026-03-29)

- [new feature] [ui] [settings] **NVIDIA GPU utilization in performance overlay** - Optional **GPU util** under Performance Overlay

## v0.13.40 (2026-03-29)

- [ui] [hooks] **Reflex UI and NVAPI hooks on 32-bit D3D11/D3D12** - Added support for reflex injection in 32-bit games.

## v0.13.39 (2026-03-29)

- [ui] **VSync & Tearing header** - The **VSync & Tearing** collapsible header is shown again on the Main tab (same pattern as other sections), so you can fold that block instead of it always staying expanded.
  Details: `DrawDisplaySettings_VSyncAndTearing` in `main_new_tab.cpp`.
- [settings] **Auto-hide Discord Overlay default off** - **Auto-hide Discord Overlay** (Advanced tab) defaults to **off**, so Display Commander does not hide Discord’s overlay unless you enable it. The setting is stored as `AutoHideDiscordOverlay_default_off` (previously `AutoHideDiscordOverlay`, which defaulted to on).
  Details: `auto_hide_discord_overlay` in `advanced_tab_settings.cpp`.
- [ui] **Advanced Settings → Features** - On the Main tab, the collapsible section previously titled **Advanced Settings** is now **Features** (behavior unchanged).
  Details: `CollapsingHeader("Features")` and `DrawAdvancedSettings` in `main_new_tab.cpp`.

## v0.13.38 (2026-03-29)

- [ui] **Black curtain terminology** - Main tab checkboxes and Hotkeys tab no longer use “ADHD” in user-facing text. **Black curtain (game display)** replaces “ADHD on game display”; **Black curtain (other displays)** replaces “ADHD Multi-Monitor Mode.” The default hotkey row and input-remapping notifications use the same names. The background window title is now “Display Commander Black Curtain.” Config keys (`adhd_*`, `HotkeyAdhdToggle`, etc.) are unchanged for compatibility.
  Details: `main_new_tab.cpp`, `hotkeys_tab.cpp`, `input_remapping.cpp`, `adhd_multi_monitor.hpp`; `README.md`.
- [ui] [settings] **DXGI Control optional Main tab panel** - The **Misc** block under **VSync & Tearing** (max frame latency, buffer count with current count / flip warning) and the separate **DXGI** subsection (**Force Flip Discard upgrade**) are no longer in **Display Settings**. Enable **Show DXGI Control** under **Advanced Settings** → **Main tab optional panels** (D3D10/11/12 only). Panel id `dxgi_control` (default after **DLSS Control**). No-ReShade DXGI path: max frame latency and buffer count moved here from the inline VSync row.
  Details: `show_main_tab_dxgi_control`, `MainTabOptionalSectionKind::DxgiControl`, `DrawMainTabOptionalPanelDxgiControl`, `DrawDxgiControl_SwapchainTweaks` in `main_new_tab.cpp`; `main_tab_settings.*`.
- [ui] [settings] **DLSS Control optional Main tab panel** - The former **DLSS Information** block is no longer inside **Display Settings**. Enable it under **Advanced Settings** → **Main tab optional panels** → **Show DLSS Control**. It appears with the other optional panels (after **Advanced Settings**) as a **DLSS Control** header; panel order id `dlss_control` (default between **NVIDIA Control** and **DC folders**). When the panel is expanded but no DLSS/NGX activity is detected yet, a short message is shown instead of building the full summary.
  Details: `show_main_tab_dlss_control`, `MainTabOptionalSectionKind::DlssControl`, `DrawMainTabOptionalPanelDlssControl` in `main_new_tab.cpp`; `main_tab_settings.*`.
- [ui] **Main tab optional panels after Advanced Settings** - Sections enabled under **Advanced Settings** → **Main tab optional panels** (for example **Audio Control**, **DC folders**, **NVIDIA Control**) now render **below** the **Advanced Settings** collapsible block instead of between **Resolution Control** and **Window Control**, so the main flow stays Display → Resolution → Window → Performance overlay → Advanced → optional panels.
  Details: `DrawMainNewTab` / `DrawMainTabOptionalPanelsInOrder` order in `main_new_tab.cpp`; tooltip text in `DrawMainTabOptionalPanelsAdvancedSettingsUi`.
- [ui] [settings] **NVIDIA Control as optional Main tab panel** - The **NVIDIA Control** block (Smooth Motion, RTX HDR, driver FPS limit, low latency, etc.) is no longer inside **Display Settings** on the Main tab. Enable it under **Advanced** → **Main tab optional panels** → **Show NVIDIA Control**. Order id `nvidia_control` (default before **DC folders**). The panel is drawn only when NVAPI initializes (NVIDIA GPU). The separate **NVIDIA Profile** tab (optional top-level tab) is unchanged.
  Details: `show_main_tab_nvidia_control`, `MainTabOptionalSectionKind::NvidiaControl`, `DrawMainTabOptionalPanelNvidiaControl` in `main_new_tab.cpp`; `main_tab_settings.*`.
- [ui] [settings] **Input Control as optional Main tab panel** - **Input Control** (input blocking, clip cursor, gamepad remapping toggle) is no longer always shown after the other optional panels. Turn it on under **Advanced** → **Main tab optional panels** → **Show Input Control**. It participates in **Panel order** with id `input_control` (default: before **DC folders**).
  Details: `show_main_tab_input_control`, `MainTabOptionalSectionKind::InputControl`, `DrawMainTabOptionalPanelInputControl` in `main_new_tab.cpp`; `main_tab_settings.*`.
- [ui] **FPS limiter column alignment** - On the Main tab, **FPS Limiter Mode**, advanced **Reflex**, **FPS limiter preset**, and **ReShade runtime** use the same horizontal label column as the FPS Limit and Background FPS Limit rows (measured checkbox gutter; Dummy + SameLine). Inside the indented Advanced block, one ImGui indent level is subtracted so those controls still line up with the slider rows above.
  Details: `PushFpsLimiterSliderColumnAlign`, `DrawDisplaySettings_FpsLimiterAdvanced`, `DrawDisplaySettings_FpsLimiterOnPresentSync` in `main_new_tab.cpp`.
- [ui] **VSync & Tearing column alignment** - Under **VSync & Tearing**, the DXGI **VSync** combo (ReShade and no-ReShade) and the **Current Present Mode:** line use the same `PushFpsLimiterSliderColumnAlign` rule as **FPS limiter preset** (checkbox gutter minus one indent, matching the extra header indent under **Display Settings**).
  Details: `DrawDisplaySettings_VSyncAndTearing_Checkboxes_Reshade`, `DrawDisplaySettings_VSyncAndTearing_Checkboxes_NoReshadeMode`, `DrawDisplaySettings_VSyncAndTearing_PresentModeLine` in `main_new_tab.cpp`.
- [ui] **FPS Limiter Mode → Reflex spacing** - **FPS Limiter Debug** (experimental) is drawn after the advanced FPS block so it no longer sits between **FPS Limiter Mode** and **Reflex**; removed the extra vertical `Spacing` before the Reflex row.
  Details: `DrawDisplaySettings_FpsLimiter` / `DrawDisplaySettings_FpsLimiterAdvanced` in `main_new_tab.cpp`.
- [ui] **FPS limiter source labels** - The Main tab and performance overlay now describe the active FPS limiter with plain-language names (for example DXGI swapchain Present, NVAPI Reflex marker) instead of internal identifiers like `dxgi_swapchain`. The line is labeled **FPS limiter source** instead of “Limiter path,” and the overlay checkbox is **FPS limiter source**.
  Details: `FpsLimiterSiteDisplayName()` in `globals.cpp`; `GetChosenFpsLimiterSiteName()` returns the user-facing string; `main_new_tab.cpp`.
- [ui] **Window Mode / Target Display layout** - **Window Mode** and **Target Display** show the combo first and the caption after it on the same row (same order). **Window Mode** still uses `TEXT_LABEL` for the caption to match **Refresh rate:**. Removed the extra `Spacing()` between the VRAM/RAM line and **Target Display** so the block is tighter. **Target Display** no longer uses horizontal centering so the combo lines up with **Render resolution** / VRAM above. Both rows use a leading **Dummy** spacer (`GetMainTabCheckboxColumnGutter` + `PushFpsLimiterSliderColumnAlign`) so they line up with the FPS Limit / Background FPS checkbox column. The FPS limiter block uses the same gutter value (ImGui frame height + item spacing) for mode/advanced alignment instead of re-measuring after the checkbox.
  Details: `GetMainTabCheckboxColumnGutter`, `ComboSettingEnumWrapper` colored-label path in `settings_wrapper.cpp`; Target Display row in `DrawDisplaySettings_DisplayAndTarget` (`main_new_tab.cpp`).

## v0.13.37 (2026-03-28)

- [experimental] [ui] **Removed Vulkan (Experimental) tab** - Tab is no longer needed.

## v0.13.36 (2026-03-28)

- [ui] **Terminology** - Renamed the term "Back Buffer" to "Buffer" to avoid confusing terminology.

## v0.13.35 (2026-03-28)

- [bugfix] [hooks] **Flip-chain upgrade: two back buffers, not three** - When enabling the experimental flip swap chain, the addon now raises the back buffer count only to **2** (the minimum flip model needs) instead of **3**, reducing extra VRAM and matching the usual DXGI flip requirement.
  Details: `OnCreateSwapchainCapture2` flip upgrade path in `swapchain_events.cpp` (log message aligned with the count).

## v0.13.34 (2026-03-28)

- [cleanup] **Cap vectored crash reports to prevent infinite logs** - The vectored exception handler now prints full crash reports for at most **25 distinct exception addresses** per process. Further unique addresses are skipped (with a throttled log) so log spam and repeated heavy stack traces cannot grow without bound when a game throws many different faults.
  Details: `process_exit_hooks.cpp` (`VectoredExceptionHandler`).

## v0.13.33 (2026-03-28)

- [bugfix] [critical] **Sleep timer crash** - Fixed a crash that could occur when the FPS limiter / `wait_until_ns` path used a **single shared waitable timer** from more than one thread. The timer handle is now **per-thread** (`thread_local` inside `wait_until_qpc`); callers use `utils::wait_until_ns(target_ns)` with no shared handle. Global timer variables were removed from swapchain, NVAPI delay, autoclick, and latent sync code.
  Details: `utils/timing.cpp`, `utils/timing.hpp`.

## v0.13.32 (2026-03-28)

- [ui] **Display Settings: Misc for rarely used VSync/tearing options** - On the Main tab, under VSync & Tearing (ReShade), **max frame latency** and **backbuffer count** (with live current count and flip-model hint) now live in a collapsible **Misc** section so everyday controls stay on one compact row.
  Details: `DrawDisplaySettings_VSyncAndTearing_Checkboxes_Reshade` in `main_new_tab.cpp`.
- [ui] **CollapsingHeader styling** - Misc uses the warning-style header (dark yellow bar, near-white title text). Reusable `PushHeaderColors` / `PushWarningHeader1Colors` / `PopCollapsingHeaderColors` helpers and row colors live in `res/ui_colors.hpp`.

## v0.13.31 (2026-03-28)

- [ui] [hooks] **DXGI flip: need two back buffers** - Added a warning if user tries to set backbuffers to 1 with flip swapchain, don't set it.
- [ui] **Show backbuffer count** - Show current back buffer count.

## v0.13.30 (2026-03-28)

- [ui] **More quick FPS limit buttons** - Increase number of available fps limiter options shows all above 40hz.

## v0.13.29 (2026-03-27)

- [bugfix] [hooks] **D3D9Ex FPS limiter (double post-present)** - Fix fps limiter requiring 2x framerate.

## v0.13.28 (2026-03-27)

- [cleanup] **Faster log disk writes** - Buffered `DisplayCommander.log` output with flush on shutdown/explicit flush instead of every line, reducing disk I/O during normal logging.

## v0.13.27 (2026-03-27)

- [hooks] **Reflex latency stat ring** - `ProcessReflexMarkerFpsLimiter` records marker timestamps into `RecordLatencyStatNow` for types 0..5; `NvAPI_D3D_Sleep_Detour` calls `RecordNvapiD3dSleepLatencyStatNow()` (lane 6, estimated NVAPI frame id = last SIMULATION_START + 1, implemented in `latency_stat_ring.cpp`).
  Details: `nvapi_hooks.cpp`, `new_root/latency/latency_stat_ring.*`.
- [hooks] [compatibility] **Call of Duty: Black Ops III - boiii.exe compatibility fix** - Disable ChangeDisplaySettings.
- [cleanup] [hooks] **Quieter logs** - Print less to logs.

## v0.13.26 (2026-03-27)

- [bugfix] [compatibility] **Steam platform detection restored** - `steam_api.dll` / `steam_api64.dll` are recognized again for “which launcher” logging and the Main tab platform list. This is name-only detection (loaded modules and game folder); there is still no Steam API introspection (`GetProcAddress` / achievements / overlay hooks).
  Details: `platform_api_detector.hpp` / `platform_api_detector.cpp` (`PlatformAPI::Steam`, `DetectPlatformAPIFromDLLName`, local scan list, `DetectAndLogPlatformAPIs`).

## v0.13.25 (2026-03-27)

- [removal] [bugfix] [compatibility] **Removed Steam-related code** - Removed anymore steam achivements/steam launcher code. Potencial fix for steam not detecting the game running.

## v0.13.24 (2026-03-27)

- [bugfix] [hooks] [compatibility] **FPS limiter / FG detection in Wuthering Waves (post–v0.13.12)** - Frame generation was treated as off due to changes in **v0.13.12**.
  Details: `GetDLSSGSummary` and `GetDLSSGSummaryLite` in `globals.cpp`; performance overlay FG line in `main_new_tab.cpp`.

## v0.13.23 (2026-03-27)

- [bugfix] [ui] **Display Commander overlay opens with hotkey** - Opening the Display Commander panel with its hotkey (default: End) no longer produces a tiny window or a failed build: the overlay gets a stable minimum height, a maximum height of at least 1000 pixels (or your display height if larger), and sizing uses `ImGui::GetIO().DisplaySize` so it works with ReShade’s ImGui exports (calling `GetMainViewport` from the addon was not linked).
  Details: `OnPerformanceOverlay_DisplayCommanderWindow` in `main_entry.cpp` (`SetNextWindowSizeConstraints`, `(std::max)(…)` for MSVC `min`/`max` macros).

## v0.13.22 (2026-03-27)

- [cleanup] **CI uses MinSizeRel** - GitHub Actions `build` and `nightly` workflows configure and build the addon with `CMAKE_BUILD_TYPE=MinSizeRel` (MSVC `/O1` defaults) so published artifacts are smaller than a typical Release build.
  Details: `.github/workflows/build.yml`, `.github/workflows/nightly.yml` (the separate `build-debug` job remains Debug).
- [cleanup] **Smaller Release addon DLL** - Release builds of the addon are much smaller on disk (about 9 MiB down to about 3.5 MiB in typical setups), which speeds copying and loads a bit lighter.
  Details: `src/addons/display_commander/CMakeLists.txt` — removed MSVC `/Zi` and `/DEBUG` from shared `display_commander_common_options` (they applied to all configs via that interface), reducing embedded debug overhead in the shipped DLL.
- [cleanup] **CMake: addon build simplified** - Display Commander addon CMake now uses one module target (no object/interface indirection), a single MSVC block for compile and runtime/PDB, MinHook links only `hde32` or `hde64` for the current arch, and embedded shader RCDATA is generated from `res/shader_effect.rc.in` instead of huge inline strings and a helper `write_shader_rc.cmake` script.
- [bugfix] [cleanup] **`shader_effect.rc.in` in repository** - The RC template file is committed at `src/addons/display_commander/res/shader_effect.rc.in` so CMake `configure_file` succeeds on clean clones and CI (the simplify commit referenced the path but omitted the file).

## v0.13.21 (2026-03-27)

- [cleanup] **Incremental builds** - Removed CMake `BUILD_DATE` / `BUILD_TIME` compile definitions so ordinary builds do not recompile every source file after each configure. Version display still shows the full version string (including git commit count).
  Details: `CMakeLists.txt`, `version.hpp`, Main tab version line.

## v0.13.20 (2026-03-27)

- [ui] [settings] **Higher FPS limit slider maximum** - The Main tab FPS limit sliders can now be set up to twice the previous maximum (still derived from monitor refresh data), so you can choose higher caps when needed.
  Details: `UpdateFpsLimitMaximums()` in `settings/main_tab_settings.cpp`.

## v0.13.19 (2026-03-27)

- [hooks] [settings] **DbgHelp hooks off by default** - Display Commander no longer installs MinHook detours on the process’s `dbghelp.dll` unless you turn that option back on in hook suppression. That avoids interfering with games and tools that rely on DbgHelp for stacks or symbols.
  Details: default `DbghelpHooks` suppression is now enabled in `settings/hook_suppression_settings.cpp`; internal stack traces still use the private `dbghelp` loader.

## v0.13.18 (2026-03-27)

- [removal] [ui] **Standalone / independent UI removed** - Temporatiliy removed Stanalone / Indepedent UI in attempt to fix the build scripts.

## v0.13.17 (2026-03-27)

- [cleanup] [compatibility] **Build system and includes** - Addon sources no longer assume the whole `display_commander` folder is on the compiler include path: headers use explicit relative paths. CMake lists repo `include/` and third-party deps separately so MSVC does not get a fake `-I…/SYSTEM` path. Config files that use toml++ in “no exceptions” mode are handled correctly (`parse_result` / `parse_error::description()`).
  Details: `src/addons/display_commander/CMakeLists.txt`; `#include` updates across `config/`, `display/`, `hooks/`, `ui/`, etc. Optional Release IPO/LTO can be enabled at configure time to shrink the DLL later (see CMake `DISPLAY_COMMANDER_ENABLE_IPO`).

## v0.13.16

- [removal] [ui] **Removed running-games process controls from Games tab** - Simplified the Games tab by removing the session process list/actions (focus/minimize/restart/stop/kill), keeping Steam launch management only.
  Details: removed `process_window_enumerator.*` and deleted related UI/actions from `ui/new_ui/games_tab.cpp`; also removed remaining debug/init references in `advanced_tab.cpp` and `main_entry.cpp`.

## v0.13.15 (2026-03-27)

- [bugfix] **Removed deadlock in running-games refresh path** - Fixed a freeze/hang issue caused by `RefreshRunningGamesCache`, so game list refresh no longer deadlocks and the addon remains responsive.
  Details: synchronized refresh flow to avoid lock-order contention during running-games cache updates.

## v0.13.14 (2026-03-26)

- [bugfix] [hooks] [ui] **Hotfix for incomplete FG detection from v0.13.12** - Corrected the Frame Generation (FG) detection logic so Display Commander more reliably identifies when FG is actually enabled, fixing cases where `0.13.12` did not report FG state properly.
  Details: updated DLSS-G / FG detection logic used by runtime status reporting.

## v0.13.13 (2026-03-26)

- [bugfix] [settings] **Turned off HDR10 / scRGB color fix by default** - Disabled the default per-game `AutoColorspace` override so SDR titles aren't forced into HDR/scRGB color space, reducing washed-out/incorrect SDR colors.
  Details: `src/addons/display_commander/res/game_default_overrides.toml`.

## v0.13.12 (2026-03-26)

- [bugfix] [hooks] [compatibility] **Fixed FPS drop in UI in Death Stranding 2** - Improved NGX/DLSS-G parameter handling so UI-triggered frame pacing drops are avoided, fixing FPS degradation seen in Death Stranding 2.
  Details: `hooks/nvidia/ngx_hooks.cpp`.

## v0.13.11 (2026-03-25)

- [ui] [settings] **Clearer warning for Low Latency + Boost mode** - Updated the Reflex mode label text to explicitly warn that **Low Latency + Boost** can cause issues, helping users choose safer defaults when a game behaves poorly with boost enabled.
  Details: `settings/main_tab_settings.cpp`.

## v0.13.10 (2026-03-25)

- [bugfix] [hooks] **Fixed FPS getting halved with Frame Generation in The Witcher 3** - Display Commander now updates DLSS-G interpolation state on all NGX Evaluate paths, preventing the FG status mismatch that could cause half-FPS behavior in The Witcher 3.
  Details: `hooks/nvidia/ngx_hooks.cpp`.

## v0.13.9 (2026-03-25)

- [ui] [settings] **DC's own fps limiter has been renamed to DCPaceLocks** - The three presets that use Reflex latency markers with different parameters are now labeled **DCPaceLock (q=1)**, **(q=2)**, and **(q=3)** in the FPS limiter preset combo. DCPaceLock is Display Commander’s frame-pacing approach aimed at smoother pacing with frame generation while keeping latency lower than naive pacing-only setups.
  Details: `main_tab_settings.cpp` combo labels; `FpsLimiterPreset` comment in `globals.hpp`.

## v0.13.8 (2026-03-25)

- [cleanup] [hooks] **Clarified NGX snippet/Core ABI context** - Documented and validated that `NGX_SNIPPET_BUILD` in official NGX headers represents a separate snippet/Core-facing ABI variant (not the default public SDK calling pattern), helping choose the correct hook signature branch for Init variants.
  Details: `external/nvidia-dlss/include/nvsdk_ngx.h`, `external/nvidia-dlss/include/nvsdk_ngx_vk.h`.

## v0.13.7 (2026-03-25)

- [hooks] [compatibility] **Optional 4-arg NGX Init ABI (snippet/Core)** - CMake option `DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI` defines `DISPLAY_COMMANDER_NGX_INIT_SNIPPET_ABI=1` so D3D11/D3D12 `Init` typedefs and detours match the 4-parameter `NGX_SNIPPET_BUILD` branch in `nvsdk_ngx.h` instead of the default 5-arg public SDK Init. Use when you must hook a module that exports the snippet-style calling convention; default remains 5-arg.
  Details: `src/addons/display_commander/CMakeLists.txt`, `hooks/nvidia/ngx_hooks.cpp`.

## v0.13.6 (2026-03-25)

- [hooks] **NGX D3D11/D3D12 Init: InFeatureInfo parameter** - `NVSDK_NGX_D3D11_Init` / `NVSDK_NGX_D3D12_Init` typedefs and detours now include `const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo` before `InSDKVersion`, matching public `nvsdk_ngx.h` when `NGX_SNIPPET_BUILD` is not defined. NVIDIA documents an alternate 4-argument Init for `NGX_SNIPPET_BUILD` (driver/snippet); if a loaded module used that ABI, the same export name would be incompatible.
  Details: `hooks/nvidia/ngx_hooks.cpp`.

- [cleanup] [hooks] **D3D11/D3D12 Init_with_ProjectID hook identifiers** - Renamed internal `NVSDK_NGX_D3D11_Init_ProjectID_*` and `NVSDK_NGX_D3D12_Init_ProjectID_*` typedef/original/detour symbols to `*_Init_with_ProjectID_*` so they match the exported NGX APIs `NVSDK_NGX_D3D11_Init_with_ProjectID` / `NVSDK_NGX_D3D12_Init_with_ProjectID`. Behavior unchanged.
  Details: `hooks/nvidia/ngx_hooks.cpp`.

- [cleanup] [hooks] **NGX ABI variant comments** - Documented in `ngx_hooks.cpp` which `nvsdk_ngx.h` prototypes differ by `NGX_SNIPPET_BUILD` vs `#else` (Init 4 vs 5 args, Init_Ext / Init_with_ProjectID / UpdateFeature presence, CreateFeature `const` vs mutable `InParameters`). Central block above NGX typedefs; matching notes on detours and hook table.
  Details: `hooks/nvidia/ngx_hooks.cpp`.

## v0.13.5 (2026-03-24)

- [cleanup] [hooks] **CALL_GUARD_NO_TS on NGX helpers without guards** - Added crash/exit call-site tracking to `DLSSOptimalSettingsCallback_Proxy`, `UntrackNGXHandle`, `GetFeatureFromHandle`, `ApplyDLSSPresetParameters`, `CleanupNGXHandleTracking`, `ResetNGXPresetInitialization`, `CleanupNGXHooks`, and `ApplyNGXParameterOverride` in `ngx_hooks.cpp`. Skipped trivial one-line helpers and hot UI getters (`IsDLSSEnabled`, etc.) to limit overhead and tracker noise.
  Details: `hooks/nvidia/ngx_hooks.cpp`.

## v0.13.4 (2026-03-24)

- [cleanup] [hooks] **NGX Parameter vtable indices as named constants** - `HookNGXParameterVTable` no longer uses raw slot numbers (e.g. 3 for `SetI`); it uses a local `NGX_Parameter_VTable_Index` enum and `ngx_param_vtable_idx()` so the NGX layout is documented in one place and harder to mistype.
  Details: `hooks/nvidia/ngx_hooks.cpp`.

## v0.13.3 (2026-03-24)

- [compatibility] [hooks] **RE9: treat as REFramework for hook skip** - `re9.exe` is detected the same way as `re4.exe`, so Display Commander skips DXGI/D3D11/D3D12 device hook installation when the usual `reframework\plugins` module path is not visible in the loaded-module list.
  Details: `IsReFrameworkGame()` in `hooks/loadlibrary_hooks.cpp`.

## v0.13.2 (2026-03-24)

- [critical] [bugfix] [hooks] **Fixed loading wrong `sl.interposer.dll` version** - Display Commander now resolves and hooks the expected Streamline interposer module for the current process/session instead of attaching to an incorrect version.
  Details: `hooks/loadlibrary_hooks.cpp`, `hooks/nvidia/streamline_hooks.cpp`.

## v0.13.1 (2026-03-24)

- [cleanup] [hooks] **Streamline hook signatures vs NVIDIA headers** - Loader exports (`slInit`, `slUpgradeInterface`, `slIsFeatureSupported`, `slGetNativeInterface`, `slGetFeatureFunction`) and feature/plugin detours (`slDLSSGetOptimalSettings`, `slDLSSSetOptions`, `slDLSSGSetOptions`, `slDLSSGGetState`, `slSetData`) now use `sl::Result` and the parameter types from `sl_core_api.h`, `sl_dlss.h`, and `sl_dlss_g.h` instead of `int` / mismatched types (e.g. `slGetFeatureFunction` takes `sl::Feature`, not `int`).
  Details: `hooks/nvidia/streamline_hooks.cpp`.

## v0.12.630
- [bugfix] **`GetFontSize()` is const on `IImGuiWrapper`** - Declaring the method `const` matches how `get_ui_scale` / `scale_px` take a `const` wrapper reference, so the project builds cleanly with MSVC.
  Details: `imgui_wrapper_base.hpp`, `imgui_wrapper_reshade.hpp`, `imgui_wrapper_standalone.*`.

## v0.12.629
- [ui] **New UI scales with font and uses a fixed max content width** - All Display Commander tabs are drawn inside a shared width cap (800 logical pixels at the default 13px reference font, scaled when the active font size changes). Spacing, padding, scrollbars, tab rounding, and related style values are scaled the same way so the layout stays proportional when ReShade’s font size changes.
  Details: `ui/ui_scale.hpp`; `GetFontSize()` on `IImGuiWrapper`; `FontScaledUiLayoutScope` in `ui/new_ui/new_ui_tabs.cpp`.

## v0.12.628
- [ui] **Main tab UI optimizations** - Optimized UI to make display commander for fps limiter focused.

## v0.12.627
- [ui] **Main tab license block only when needed** - The license / third-party notice prompt at the bottom of the Main tab is shown only when the bundled license presentation version is newer than what you already accepted. After acceptance, that footer is omitted so the tab stays compact. The “Disagree” control that terminated the game was removed.
  Details: `DrawMainTabLegalSection` in `ui/new_ui/help_tab.cpp`.

## v0.12.626
- [new feature] [ui] [settings] **Main tab optional panels (visibility + order)** - Seven Main tab sections (DC folders, Brightness and AutoHDR, Texture Filtering, Audio Control, CPU Control, window action buttons, Overlay Windows) are hidden by default; turn them on under Main → Advanced Settings → “Main tab optional panels”. You can reorder how they appear when multiple are enabled; DC folders now sits in that block below Display Settings and Resolution. Input Control and Window Control always stay below the optional block.
  Details: new `show_main_tab_*` and `main_tab_optional_section_order` keys in `[DisplayCommander]`; draw helpers and order parsing in `ui/new_ui/main_new_tab.cpp`.

## v0.12.625
- [compatibility] [hooks] **RE4: treat as REFramework present for hook skip** - `re4.exe` is detected so Display Commander skips the same D3D11/D3D12 device hooks as when a `reframework\plugins` module path is seen, avoiding conflicts when REFramework does not appear in loaded-module paths the usual way.

## v0.12.624
- [bugfix] [compatibility] [hooks] **Fixed Witcher 3 crash caused by old Streamline** - Improved compatibility for older Streamline runtimes to prevent startup/runtime crashes seen in Witcher 3.
- [bugfix] [settings] [hooks] **Hook suppression no longer flips back during startup** - Suppressed hooks now stay suppressed across startup and ReShade auto-load paths, so setting a hook to suppressed actually prevents installation instead of being silently reverted.
  Details: load hook suppression settings before early ReShade-load hook installs in `main_entry.cpp`; `HookSuppressionManager::MarkHookInstalled` now updates only `DisplayCommander.HooksInstalled` and no longer writes `DisplayCommander.HookSuppression` values.
- [bugfix] [hooks] **Ignore duplicate `OnModuleLoaded` callback for the same module handle** - Repeated module-load callbacks with the same `HMODULE` are now ignored, so hook install paths and tracking logic run only once per unique loaded module instance.
  Details: added a per-handle dedupe set at `OnModuleLoaded` entry in `hooks/loadlibrary_hooks.cpp`, with reset during full module re-enumeration.
- [bugfix] [cleanup] **Temporarily suppress game EXE static-import logging in DLL-load stack path** - Static import listing for the game executable is now temporarily disabled in the DLL-load stack logger to avoid a crash scenario observed when suppression state was not reverted correctly.
  Details: `LogGameExeStaticImports` currently returns early in `main_entry.cpp` (temporary safety guard).

## v0.12.623
- [ui] [compatibility] **Added warning to NVAPI "Refresh Rate"** - Added a warning for the NVAPI "Refresh Rate" control to make potential side effects clearer before users change it.

## v0.12.622
- [bugfix] [compatibility] **Fixed Monster Hunter Wilds being slow to start / unresponsive** - Improved startup behavior so Monster Hunter Wilds no longer becomes slow to start or unresponsive during launch.

## v0.12.621
- [bugfix] [settings] **Startup fix for some games using window mode overrides** - Fixed a startup issue where some games could fail to launch when reading the window mode override from config.
  Details: renamed the config key from `window_mode` to `WindowMode` to avoid the problematic path.

## v0.12.620
- [bugfix] [hooks] **Stop removing `WM_POPUP`** - Window message handling no longer removes `WM_POPUP`, preserving popup-related behavior expected by games and overlays.
- [settings] **Default settings fallback now uses `"no changes"`** - `default_settings.toml` fallback behavior now points to `"no changes"` so missing defaults do not silently apply unintended overrides.

## v0.12.619
- [ui] **Window control toggles moved to Main tab** - Moved `Prevent Always On Top` and `Prevent Minimize` from the Advanced tab into Main tab's Window Control section, so window-behavior controls are grouped where users already manage minimize/focus/restore actions.

## v0.12.618
- [settings] [cleanup] **Log active `default_settings.toml` values on load** - Startup logs now include all active key/value pairs parsed from `[DisplayCommander]` in `default_settings.toml`, so you can quickly confirm which fallback defaults are in effect (or see that none are set).
- [settings] [ui] **`PreventAlwaysOnTop` now defaults to off** - New installs now keep "Prevent always on top" disabled by default, so games and windows preserve normal always-on-top behavior unless you explicitly enable this override.

## v0.12.617
- [docs] **README: remove OptiScaler note** - Removed the OptiScaler installation note from `README.md` to keep setup guidance focused on currently recommended paths.

## v0.12.616
- [settings] **License acceptance prompt version bump** - Bumped bundled legal presentation version to `1002` so users are prompted to re-accept after updating third-party notices.
- [docs] **Third-party notices: AutoHDR-ReShade MIT attribution** - Added missing `AutoHDR-ReShade` license attribution to `THIRD_PARTY_NOTICES.txt` (MIT), including source link for reference/inspiration credit.
- [ui] [settings] **Main tab: license / third-party notices with versioned acceptance** - The embedded **LICENSE** and **THIRD_PARTY_NOTICES** readers (RCDATA) moved to the **bottom of the Main** tab (standalone UI included). Bundled **license presentation version** starts at **1001** (`res/legal_license_version.hpp`); config key **`license_acknowledged_version`** stores the highest version the user accepted. When the bundled version is higher than the stored value, **Accept** and **Disagree** are shown (Accept saves; **Disagree** exits the process). The separate **Help** tab was removed. Details: `DrawMainTabLegalSection` in `help_tab.cpp`, `main_tab_settings.*`, `main_new_tab.cpp`, `new_ui_tabs.cpp`.
- [docs] **THIRD_PARTY_NOTICES and README license links** - Added `THIRD_PARTY_NOTICES.txt` listing external dependencies and licenses from `external/`, linked from `README.md` alongside `LICENSE`. Details: `.gitignore` exception for `THIRD_PARTY_NOTICES.txt`, `README.md` License section.
- [cleanup] **CMake: Windows SDK UM lib path for Ninja + MSVC** - Some Ninja builds failed with LNK1104 (cannot open `setupapi.lib`) when the linker had no Windows SDK `Lib/.../um/<arch>` directory on the LIBPATH. The addon CMake now derives that folder from `CMAKE_MT` and adds it via `target_link_directories` on the shared options interface so `setupapi` / `tdh` resolve without relying on a pre-set `LIB` environment. Details: `src/addons/display_commander/CMakeLists.txt`.
- [cleanup] **Optional local Git pre-push hook** - Developers can run `scripts/install_git_hooks.sh` once to install a `pre-push` hook that blocks pushes when `git ls-files -ic --exclude-standard` is non-empty (tracked paths that match ignore rules). Not used in CI. Details: `scripts/git-hooks/pre-push`, `scripts/install_git_hooks.sh`.
- [ui] **Main tab Target Display picker layout** - The display dropdown is centered in the Display Settings area and uses a flat style (no filled frame behind the preview), similar in spirit to the centered folder buttons in DC folders. Details: `DrawDisplaySettings_DisplayAndTarget` in `main_new_tab.cpp`.
- [hooks] [ui] **DLSS preset override now shows runtime hook values** - The Swapchain tab now shows the actual SR/RR preset values captured from NGX parameter hooks (plus runtime FG mode) so you can see what the game/NGX is currently using, not only what is configured in the override dropdowns. Details: `GetDLSSGSummary()` adds runtime SR/RR preset extraction from `g_ngx_parameters`; `DrawDLSSPresetOverrideContent` displays `Runtime SR Preset`, `Runtime RR Preset`, and `Runtime FG Mode (hook)`.
- [removal] [cleanup] **Removed all HID hook/proxy code paths** - HID input suppression hooks, HID API tracking/stats, and hid.dll proxy exports were removed to simplify input handling and reduce hook surface area. Details: removed `hooks/input/hid_*`, removed `proxy_dll/hid_proxy.cpp`, stripped HID entries from `windows_message_hooks.*`, `input_activity_stats.*`, hook suppression settings/manager, and UI wiring.
- [removal] [cleanup] **Removed all DualShock/DualSense code paths** - The DualSense monitor, DualSense-to-XInput conversion, DualSense rumble/output handling, and all dedicated DualSense hook/wrapper/widget sources were removed to simplify input handling and reduce maintenance overhead. Details: removed `dualsense/`, `hooks/input/dualsense_hooks.*`, and `widgets/dualsense_widget/*`; cleaned integration points in `main_entry.cpp`, `swapchain_events.cpp`, `xinput_hooks.cpp`, `xinput_widget.*`, HID suppression, and hook stats.
- [cleanup] [removal] **Removed unnecessary WGI code** - Unused Windows Gaming Input logic was removed to keep input hooking simpler and easier to maintain without changing the intended suppression behavior. Details: cleaned up `hooks/input/windows_gaming_input_hooks.cpp`.

## v0.12.615
- [bugfix] [ui] **Ray Reconstruction shows as "CreateFeature seen" when DLSS is created** - In many games Ray Reconstruction is not a separate NGX CreateFeature call; it is enabled as part of the DLSS Super Resolution feature (parameters/mode). We now mark DLSS-RR as "CreateFeature seen" when we observe DLSS (SuperSampling) being created (NGX) or when DLSS is in use (Streamline), so the "CreateFeature seen (tracked)" section no longer shows DLSS-RR as "Not seen" or "Loaded too late" when RR is enabled in-game alongside DLSS and DLSS-G. Details: `TrackNGXHandle` in `ngx_hooks.cpp`, `UpdateNGXParamsFromDLSSOptions` in `streamline_hooks.cpp`.

## v0.12.614
- [ui] [settings] **Reflex combo always visible; works in all FPS limiter modes** - The Reflex combo (Low latency / Off / Game Defaults / Low+boost) is now always shown in Advanced FPS limiter settings regardless of FPS Limiter Mode or whether the FPS limiter checkbox is on. Which of the three stored settings it edits (On Present Sync, Reflex limiter, or when off/LatentSync) follows the current mode. Effective Reflex mode is now driven only by the selected FPS Limiter Mode, so your Reflex choice applies even when the FPS limiter checkbox is off (e.g. you can set "Reflex" for On Present Sync and still have that low-latency setting apply without enabling the limiter). Details: `GetEffectiveReflexMode()` in `swapchain_events.cpp` no longer checks `s_fps_limiter_enabled`; unified Reflex combo in `DrawDisplaySettings_FpsLimiterAdvanced`, removed duplicate combos from OnPresentSync and Reflex drawers.

## v0.12.613
- (No entries yet.)

## v0.12.612
- [compatibility] **ReShade DLL search: DC config dir and exe dir** - ReShade32.dll/Reshade64.dll are now looked up in two places: first in Display Commander's config directory (where DisplayCommander.toml lives), then in the game exe directory. Previously only the exe dir (and global/base paths from settings) were used. This allows placing ReShade DLLs next to your config for proxy installs where the exe dir is read-only or shared. Details: `ReshadeLocationType::Config`, `GetReshadeLocations` / `ChooseReshadeVersion` in `utils/reshade_load_path.*`.

## v0.12.611
- [ui] **DLSS information: CreateFeature seen (tracked)** - The Main tab DLSS block now has a collapsible "CreateFeature seen (tracked)" section (same style as "DLSS module paths (tracked)"). It shows for DLSS, DLSS FG, and DLSS-RR whether our NGX/Streamline hooks observed CreateFeature ("CreateFeature seen"), or "Loaded too late (CreateFeature not seen)" when the game created the feature before we hooked, or "Not seen" when the feature was never created in this session.

## v0.12.610
- [bugfix] [settings] **Safe Mode fps limiter stays on after restart** - The "Safe Mode fps limiter" checkbox no longer turns off when you restart the game. Previously, loading settings re-applied the FPS limiter preset and overwrote this (and other) values in config. Presets now only apply as runtime overrides when native Reflex is active; they never write to config, so your saved choices (including Safe Mode fps limiter) persist correctly. Details: `GetNativeReflexPresetOverrides`, `GetEffective*` in globals; preset application removed from `LoadSettings` and from UI combo change.

## v0.12.609
- [docs] [compatibility] **README: Monster Hunter Wilds + ReFramework layouts** - Added two known-good install layouts for combining Display Commander, ReShade, and ReFramework (DLL load order / proxy naming).

## v0.12.608
- [docs] **README: OptiScaler with dlls_to_load** - Added a short OptiScaler install note covering the `dlls_to_load/before_reshade` (and `after_reshade`) folders.

## v0.12.607
- [docs] **README: proxy install recommended** - Documented the recommended “Display Commander as `dxgi.dll`/`winmm.dll` proxy + `ReShade64.dll`/`ReShade32.dll`” layout (and kept ReShade-addon install as a fallback) for clearer, more compatible setup guidance.

## v0.12.606
- [compatibility] **Apply ReShade path overrides to the active runtime** - Toggling “Add DC Shaders/Textures to ReShade paths” now passes the current ReShade runtime to the override function so the correct `ReShade*.ini` is updated when multiple runtimes/configs exist.

## v0.12.605
- [new feature] [compatibility] **`dlls_to_load` before/after ReShade** - Display Commander can now load helper DLLs from `dlls_to_load\\before_reshade\\` during attach (and still supports legacy `dlls_to_load\\`), plus `dlls_to_load\\after_reshade\\` after ReShade init. Load order is alphabetical; folders are created if missing.

## v0.12.604
- [cleanup] [ui] **DLSS Information is built only when expanded** - The Main tab now uses a cheap check to decide whether to show the “DLSS Information” section, and only builds the full NGX-backed summary when the section is expanded.

## v0.12.603
- [cleanup] [compatibility] **Cache ReShade LoadFromDllMain warning check** - The Main tab no longer reads `ADDON\\LoadFromDllMain` from ReShade config every frame; it’s fetched once per process after ReShade is detected (restart required for ini changes to take effect).

## v0.12.602
- [cleanup] [compatibility] **winhttp proxy detection without module scan** - The “loaded as winhttp.dll proxy” check now uses the addon module handle (`g_hmodule`) and `GetModuleFileNameW` instead of scanning process modules, reducing overhead and avoiding edge cases with module enumeration.

## v0.12.601
- [hooks] **Streamline DLSS-G status tracking** - Restored `slDLSSGSetOptions` detour and updated DLSS-G “enabled” tracking to use `slDLSSGGetState`’s returned `DLSSGState` (status) instead of relying on requested options.

## v0.12.592
- [bugfix] [hooks] [compatibility] **Crash when ReShade unloads Display Commander** - Fixes a potential crash if ReShade calls `FreeLibrary` on the addon while background continuous monitoring still touches ReShade state. Unregistering the addon and clearing the ReShade module handle now happens under the same lock as that monitoring loop so teardown is ordered safely. Details: `FreeLibrary_Detour`, `loadlibrary_hooks.cpp`.

## v0.12.591
- [new feature] [settings] [ui] **Secondary FPS limiter (DLSS-G), pre-only** - Optional second On Present Sync **pre-sleep only** pacer to pace when the next rendered frame may start (no post-sleep). Shown when frame time mode is Present–Present, DLSS-G is 2×/3×/4×, and the ReShade present path owns the limiter. Target FPS = main cap × (1 + boost%), boost 0–10% (default 1%). Details: `main_tab_settings.*`, `swapchain_events.cpp`, `main_new_tab.cpp`.

## v0.12.590
- [cleanup] [removal] **Unused Reflex “suppress native” code removed** - The `ReflexSupressNative` advanced setting, Main tab checkbox, and all hook branches that bypassed native Reflex (NVAPI `SetLatencyMarker` / `Sleep` / `SetSleepMode`, Vulkan NV low-latency) are stripped out so native Reflex is no longer suppressed from the addon side. `IsNativeReflexActive()` now only reflects game/native detection. NVAPI `SetLatencyMarker` debug logging uses `LogInfoThrottled` instead of a manual counter. Details: `advanced_tab_settings.*`, `globals.hpp`, `nvapi_hooks.cpp`, `nvlowlatencyvk_hooks.cpp`, `main_new_tab.cpp`.

## v0.12.589
- [cleanup] **DLSS version ranges: tuple compare** - `isBetween` (used for DLSS SR/RR render-preset availability) now compares `(major, minor, patch)` lexicographically via `std::tuple` instead of packing into a single integer, so ordering stays correct for any component values (e.g. 310.x) without encoding limits. Details: `general_utils.cpp`.

## v0.12.588
- [settings] **Per-game folder name skips engine paths** - For `.DC_CONFIG_GLOBAL`, Notes, and ReShade backup paths, the game folder name now walks up from the exe directory and skips generic segments (`Client`, `Binaries`, `Win64`, `Win32`, `Bin`, `x64`, `x86`) so titles like Wuthering Waves resolve to the real game folder name instead of `Win64`. If every segment is generic, the exe file name (without `.exe`) is used. Details: `GetGameNameFromProcess` in general_utils.cpp.

## v0.12.587
- [settings] [compatibility] **ReShade screenshots under `Screenshots\`** - If ReShade’s screenshot save path is the game folder (default `.\`) or missing from the ini, Display Commander sets it to `.\Screenshots`. The post-save command working directory gets the same treatment when it matches the game root (missing, `.\`, `.`, or `./`), so screenshots and post-save tools stay out of the exe directory. Empty post-save working directory is left unchanged. Details: `OverrideReShadeSettings_ScreenshotPaths` in main_entry.cpp.

## v0.12.586
- [cleanup] [hooks] **Private system DLL folder: `dlls\`** - DbgHelp’s private copy (`dbghelp_dc64.dll` / `dbghelp_dc32.dll`) now lives under `%LocalAppData%\Programs\Display_Commander\dlls\` instead of `dbghelp\`. Same folder is reserved for future private copies (e.g. XInput). Helper: `GetDisplayCommanderPrivateDllsFolder()` in general_utils. Details: dbghelp_private_loader.cpp, general_utils.hpp/cpp.

## v0.12.585
- [ui] **WGI global warning: icon tooltip only** - Advanced → Global settings: the networking caveat for “Enable Windows Gaming Input suppression globally” is no longer shown as cut-off inline text; only the warning icon appears next to the checkbox—hover it for the full message.

## v0.12.584
- [ui] **Performance overlay VU bars** - Channel labels only (L, R, LFE, …); no numeric level under the bars. Bars are 96×40 px (2× taller, 4× wider than before).

## v0.12.583
- [cleanup] **DC shaders extract to app data only** - Embedded Display Commander shaders (.fx / .fxh) are written only under `%LocalAppData%\Programs\Display_Commander\Reshade\Shaders\DisplayCommander\`, not next to the addon or under the game ReShade folder. Keeps the game directory clean; use Main tab “Add DC Shaders/Textures to ReShade paths” if effects fail to load. Details: `OnInitEffectRuntime_ExtractShadersOnce` in main_entry.cpp.

## v0.12.582
- [settings] **.DC_CONFIG_GLOBAL in Display_Commander app data folder** - Global config mode also activates when an empty `.DC_CONFIG_GLOBAL` exists in `%LocalAppData%\Programs\Display_Commander\`, not only next to the addon. Lets a single flag enable per-game folders under `Games\<game_name>\` for shared or global addon installs without copying the file beside every DLL. Details: `GetDisplayCommanderAppDataRootPathNoCreate`, `ChooseAndSetDcConfigPath` in main_entry.cpp; README.

## v0.12.581
- [new feature] [settings] **.DC_CONFIG_GLOBAL** - Empty file in the addon folder switches config and ReShade data to `%LocalAppData%\Programs\Display_Commander\Games\<game_name>\` (global per-game folder). See README Installation and Expert – flag files.
- [cleanup] **README: config path priority and clone URL** - Installation section now states that override is an empty file in the addon folder, explains \<game_name> (exe parent folder), and that .DC_CONFIG_GLOBAL wins if both flag files exist. Build from source: clone URL set to pmnoxx/display-commander, cd display-commander. Details: README.md.

## v0.12.580
- [new feature] [settings] **Config path: .DC_CONFIG_GLOBAL** - If an empty file named `.DC_CONFIG_GLOBAL` exists in the same folder as the Display Commander addon, config and ReShade data are stored in `%LocalAppData%\Programs\Display_Commander\Games\<game_name>\` instead of the game exe directory. Game name is derived from the process exe path (same as Notes). Priority order: .DC_CONFIG_GLOBAL → .DC_CONFIG_IN_DLL → exe directory. Details: ChooseAndSetDcConfigPath in main_entry.cpp; GetDisplayCommanderAppDataFolder, GetGameNameFromProcess in general_utils; README.
- [new feature] [settings] **Config path: .DC_CONFIG_IN_DLL** - If an empty file named `.DC_CONFIG_IN_DLL` exists in the same folder as the Display Commander addon (the .addon64/.addon32 or proxy DLL), config and ReShade data are stored in that addon folder instead of the game exe directory. Useful for global or shared addon installs. Otherwise the game exe directory is used. Details: ChooseAndSetDcConfigPath in main_entry.cpp; README Installation and Expert – flag files.
- [cleanup] **README: config paths and expert flags** - Documented default config/ReShade paths and the `.DC_CONFIG_IN_DLL` option in Installation. Expert – flag files now list each flag on its own line (game exe directory: `.NO_RESHADE`, `.NODC`, `.UI`, `.NO_EXIT`, `.GET_PROC_ADDRESS`; addon folder: `.DC_CONFIG_IN_DLL`, `.DLL_DETECTOR`). Details: README.md.

## v0.12.579
- [cleanup] **Refactored DC config path** - Config directory is now stored in `g_dc_config_directory` (set at process attach to exe path) and passed into `DisplayCommanderConfigManager::Initialize(std::optional<std::wstring_view> config_directory)`. Call sites in main_entry (DLL attach, no-ReShade init, injection) pass the global when available; config manager uses it for DisplayCommander.toml, .ini, and log paths. Enables a future way to change the config path. Details: globals.hpp/cpp g_dc_config_directory; display_commander_config Initialize overload; main_entry.cpp.

## v0.12.578
- [bugfix] [compatibility] **Fixed ReShade config path** - ReShade now creates its config (ReShade.ini, etc.) in the game exe directory even when ReShade is loaded globally (e.g. from System32 or a shared install). Display Commander sets `RESHADE_BASE_PATH_OVERRIDE` at the start of `DLL_PROCESS_ATTACH` to the same path it uses for DisplayCommander.toml. Details: main_entry.cpp.

## v0.12.577
- [ui] **Add DC Shaders/Textures tooltip shows ReShade path values** - The tooltip for "Add DC Shaders/Textures to ReShade paths" now shows two lines with the current ReShade config values: EffectSearchPaths and TextureSearchPaths (from GENERAL section), read via `get_config_value`. Paths are shown separated by "; "; "—" when a value is missing or empty. Details: main_new_tab.cpp DrawUpdatesSectionContent tooltip; uses nullptr for global config.

## v0.12.576
- [compatibility] **ReShade config overrides use runtime when available** - When applying ReShade settings (window/docking, tutorial/updates, DC shader paths), the addon now passes the current effect runtime to `get_config_value`/`set_config_value` when one is available (e.g. from `OnInitEffectRuntime`). Each runtime’s .ini (ReShade.ini, ReShade2.ini, etc.) is updated correctly instead of always writing to the global/current config. Call sites without a runtime still pass `nullptr`. Details: OverrideReShadeSettings(runtime) and helpers take optional runtime; addon.hpp declaration; main_entry.cpp, main_new_tab.cpp call sites.

## v0.12.575
- [compatibility] **Name, author, and description in ReShade Add-ons tab** - The addon now exports NAME, AUTHOR, and DESCRIPTION (in addition to WEBSITE and ISSUES) so ReShade can show addon name, author, and description in the Add-ons tab. ReShade's addon manager was updated to load the AUTHOR export via GetProcAddress when present; name and description were already loaded. Users see Display Commander's author and description in the overlay. Details: addon.cpp exports AUTHOR; external/reshade/source/addon_manager.cpp loads AUTHOR like WEBSITE/ISSUES.

## v0.12.574
- [compatibility] **ReShade settings re-applied on every new runtime** - Display Commander’s ReShade overrides (window/docking config, tutorial and updates, DC shader/texture paths) are now applied every time a new ReShade effect runtime is created, not only at first load. Games that create multiple runtimes (e.g. main swapchain + VR or multiple windows) get consistent DC settings in each runtime’s config (ReShade.ini, ReShade2.ini, etc.). Details: OverrideReShadeSettings() is called from OnInitEffectRuntime in main_entry.cpp.

## v0.12.573
- [compatibility] **Website and Issues URLs in ReShade Add-ons tab** - The addon now exports WEBSITE and ISSUES so ReShade can show clickable links in the Add-ons tab (project page and issues page). Users can open the Display Commander repo and report issues directly from the overlay. Details: addon.cpp exports WEBSITE and ISSUES; ReShade addon_manager.cpp reads them via GetProcAddress.

## v0.12.572
- [ui] **VRR Cap button shows green when within 0.002** - In the FPS limit quick changer, the "VRR Cap" button (and other preset buttons) now show as selected (green) when the current FPS limit is within 0.002 of that preset value, so slight floating-point differences no longer hide the selection. Details: main_new_tab.cpp DrawQuickFpsLimitChanger selected_epsilon.
- [cleanup] **SafeRemoveAll extension whitelist** - `SafeRemoveAll` no longer removes all files in a directory. It now takes a whitelist of file extensions and only removes files with those extensions (case-insensitive), then removes empty directories. Reduces risk of deleting unintended files in temp/staging dirs. Callers pass the extensions they expect: post-ReShade addon temp (`.dc64r`, `.dc32r`, `.dcr`), ReShade update/download temp (`.exe`, `.dll`), Debug staging (`.dll`). Details: utils/safe_remove.hpp, utils/safe_remove.cpp; main_entry.cpp, cli_standalone_ui.cpp, reshade_version_download.cpp, version_check.cpp; docs/safe_remove_extension_whitelist_plan.md.
- [bugfix] [ui] **Backbuffer colorspace display with RenoDX** - Fixed the UI so backbuffer color space is shown correctly when RenoDX is used to upgrade the backbuffer (e.g. SDR→HDR). The displayed color space now reflects the actual swapchain/backbuffer state after the upgrade instead of showing stale or incorrect values.

## v0.12.570
- [ui] **Main tab backbuffer from runtime** - The Main tab Display Settings "Render resolution" line and the Brightness/AutoHDR 8-bit backbuffer warning now use the ReShade runtime passed into the overlay when available: backbuffer size from `effect_runtime::get_screenshot_width_and_height`, format (and bit depth) from `get_back_buffer(0)` + `get_resource_desc`. When no runtime is provided (e.g. standalone UI) or runtime queries fail, the UI falls back to `g_game_render_width`/`g_game_render_height` and `g_last_swapchain_desc_post` as before. Color space is not exposed on the effect_runtime API (it lives on the swapchain), so it is not shown in this section. Details: DrawMainNewTab and DrawDisplaySettings take an optional `effect_runtime*`; DrawDisplaySettings_DisplayAndTarget uses runtime for size/format; 8-bit warning uses runtime for format when non-null; new_ui_tabs.cpp passes runtime into DrawMainNewTab.
- [bugfix] [ui] **ReShade runtime list fallback** - The runtime list (used by the Main tab runtime selector and the Experimental → Runtimes tab) could stay empty when `init_effect_runtime` was missed (e.g. addon load order, or present path running before init). The overlay draw callback now ensures the current runtime is added to the list when the overlay is drawn, so the selector and Runtimes tab show at least the current runtime. Details: OnRegisterOverlayDisplayCommander calls AddReShadeRuntime(runtime); AddReShadeRuntime already deduplicates.
- [ui] [experimental] **Runtimes debug sub-tab** - Added a **Runtimes** sub-tab under Experimental (Debug) that lists all enumerated ReShade runtimes with per-runtime info: HWND, API (D3D9/D3D11/D3D12/OpenGL/Vulkan), back buffer size (width x height), back buffer count and current index, back buffer format (e.g. R8G8B8A8_UNORM, R10G10B10A2_UNORM), and color space (N/A — not exposed on effect_runtime). Useful for debugging multi-swapchain games. Details: experimental_tab.hpp DrawRuntimesDebugSubTab; experimental_tab.cpp EnumerateReShadeRuntimes callback, RuntimeSnapshot, FormatToRuntimeFormatString.

## v0.12.569
- [ui] **Notes tab: Open button and icons** - Notes tab now has an **Open** button that opens the current game's notes file in the default text editor (creates and saves the file first if it doesn't exist). Save, Open, and Open folder buttons use ForkAwesome icons (floppy, file, folder-open). Details: notes_tab.cpp; res/forkawesome.h.
- [bugfix] [ui] [settings] **Games and Hotkeys tab checkboxes** - Main → Show Individual Tabs includes "Show Games Tab" and "Show Hotkeys Tab" (both default on). The tab bar now respects these checkboxes: Games and Hotkeys (and the NVIDIA Profile tab) show or hide when you toggle them; previously they only appeared when "Show All Tabs" was on. Standalone settings window also respects these settings. Details: new_ui_tabs.cpp tab-bar visibility loop now checks show_games_tab, show_hotkeys_tab, show_nvidia_profile_tab; main_tab_settings, cli_standalone_ui.cpp.
- [cleanup] **ImGui wrapper and general_utils (Notes support)** - InputTextMultiline added to IImGuiWrapper (ReShade and standalone) for Notes tab multiline input; GetGameNotesFilePath() in general_utils returns per-game notes path (Games\<game>\notes.txt). Details: imgui_wrapper_base.hpp, imgui_wrapper_reshade.hpp, imgui_wrapper_standalone.cpp/hpp; general_utils.cpp/hpp.

## v0.12.568
- [ui] [settings] **NVIDIA Profile tab opt-in** - The NVIDIA Profile tab is no longer shown by default. Use Main → Show Individual Tabs → "Show NVIDIA Profile Tab" to show it (or enable "Show All Tabs"). Default for the new setting is off. Details: main_tab_settings show_nvidia_profile_tab (default false); new_ui_tabs treats NVIDIA Profile as an advanced tab gated by this setting.
- [bugfix] [ui] **Standalone settings (no ReShade): Notes tab and tab visibility** - The standalone settings window (Display Commander -s or Settings (No ReShade)) now shows the **Notes** tab when "Show Notes Tab" or "Show All Tabs" is enabled. It also respects **Show All Tabs** and **Show &lt;tab&gt; Tab** settings: advanced tabs (Advanced, Controller, Performance, Performance Overlay, Vulkan, ReShade, Notes, Debug, NVIDIA Profile) are only shown when "Show All Tabs" is on or the corresponding individual checkbox is on. Main, Games, and Hotkeys remain always visible. Details: cli_standalone_ui.cpp RunStandaloneSettingsUI uses settings::g_mainTabSettings.advanced_settings_enabled and per-tab show_*_tab; added Notes tab and notes_tab.hpp include.
- [new feature] [ui] [settings] **Notes tab** - Added an optional Notes tab (hidden by default) where you can write plain-text notes about the current game. Notes are stored in a separate file per game: `%LocalAppData%\Programs\Display_Commander\Games\<GAME_NAME>\notes.txt`. Game name is derived from the game folder (e.g. `D:\...\SAMURAI MAIDEN` → `SAMURAI MAIDEN`). Enable the tab via Main → Show Individual Tabs → "Show Notes Tab", or when "Show All Tabs" is on. Save is automatic when the input loses focus; a Save button is also available. Details: utils/general_utils GetGameNotesFilePath; ui/new_ui/notes_tab.hpp, notes_tab.cpp; main_tab_settings show_notes_tab; InputTextMultiline in imgui wrapper.

## v0.12.567
- [ui] **Native Reflex (DXGI) status on same line as Reflex combo** - When the game uses D3D11/D3D12 and NvAPI Reflex, the addon now shows compact stats on the same line as the "Reflex" combo: NvAPI_D3D_Sleep count, NvAPI_D3D_SetLatencyMarker count, last marker (by type) with g_global_frame_id, and **Status: OK / FAIL**. OK when all 6 markers and NvAPI_D3D_Sleep were seen within the last 50 frames (g_global_frame_id). Per marker type (0..5) we store the last g_global_frame_id when we received that marker; we also store g_nvapi_d3d_last_sleep_global_frame_id in the Sleep detour. Same layout as the NvLL (Vulkan) status; shown when device is D3D11/D3D12 and Reflex is available. Details: DrawDxgiNativeReflexStatusOnSameLine, kDxgiNativeReflexStatusFrameWindow; g_nvapi_d3d_last_sleep_global_frame_id in globals; set in NvAPI_D3D_Sleep_Detour.

## v0.12.566
- [ui] **Native Reflex (NvLL VK) status on same line as Reflex combo** - When the game uses NvLowLatencyVk.dll (Vulkan native Reflex), the addon now shows compact stats on the same line as the "Reflex" combo: Sleep count, total Markers count, and last marker type + frame ID. Data comes only from NvLL_VK_Sleep_Detour and NvLL_VK_SetLatencyMarker_Detour, so you can see whether the game's native Reflex implementation is correct (calling Sleep and sending markers). Tooltip lists per-marker-type counts (SIMULATION_START, PRESENT_START, etc.). Shown in both OnPresent and Reflex FPS limiter sections when NvLL hooks are installed. Details: DrawNvllNativeReflexStatusOnSameLine in main_new_tab.cpp; nvlowlatencyvk_hooks already exposed GetNvllVkHookCallCounts, GetNvLowLatencyVkMarkerCountsByType, GetNvLowLatencyVkLastMarkerState.

## v0.12.565
- [ui] **Injected Reflex status on same line as checkbox** - Next to the "Inject Reflex" checkbox the addon now shows "Status: OK" (green) or "Status: FAILED" (red). OK when all 6 Reflex markers (Sim Start/End, Render Submit Start/End, Present Start/End) and Reflex sleep were observed in the last 1 s. Tooltip explains the condition and shows Reflex sleep time (rolling average) in ms.

## v0.12.564
- [bugfix] [hooks] **Fixed injected Reflex to call NvAPI_D3D_Sleep** - When using the addon's injected Reflex (FPS limiter mode Reflex + Reflex Enable Sleep), the addon now correctly invokes NvAPI_D3D_Sleep so the driver performs frame-pacing sleep. Users get proper low-latency frame pacing when the game has no native Reflex. Details: injected path uses ReflexProvider::Sleep() → ReflexManager::Sleep() → NvAPI_D3D_Sleep_Direct; GetReflexSleepEnabled() in swapchain_events.cpp.

## v0.12.563
- [settings] [ui] **Default settings template: more commented examples** - The template for `default_settings.toml` (created when the file does not exist) now includes commented examples and short explanations for: window mode (0–3), max anisotropic filtering (max_anisotropy, 0–16), PresentMon ETW tracing (EnablePresentMonTracing), and FPS limiter (fps_limiter_enabled, fps_limit, fps_limiter_mode, fps_limit_background). Makes it easier to set global defaults without hunting for config key names. Details: config/default_settings_file.cpp DEFAULT_SETTINGS_TEMPLATE.

## v0.12.562
- [cleanup] [compatibility] **Auto-rename unused DC proxy DLLs and unused DLLs detection** - When Display Commander is loaded as a `.dll` proxy (e.g. `dxgi.dll`, `d3d11.dll`), it now detects other Display Commander proxy DLLs in the game folder (by version resource `ProductName`), logs how many were detected and their paths, then renames them to `*.dll.unused` so only the active proxy stays in place. This reduces confusion from leftover proxy copies and lowers the risk of games or tools picking up an unintended DC DLL. Details: `GetFileProductNameW` improved with null-terminator reading and English-US fallback; `RenameUnusedDcProxyDlls` in main_entry.cpp.

## v0.12.561
- [bugfix] [compatibility] **ReShade Vulkan layer detection: UTF-8 BOM and debug** - ReShadeApps.ini saved with a UTF-8 BOM caused the "Apps" key to not match; the parser now strips a leading UTF-8 BOM so the Apps list is read correctly. When parse fails, debug log includes file size and first 1000 bytes (printable preview) for diagnostics. Details: utils/reshade_vulkan_layer_detector.cpp StripUtf8Bom, LogReShadeAppsIniFileDebugInfo; IsReShadeRegisteredAsVulkanLayerForCurrentExe LogDebug at each step (Debug log level only).

## v0.12.560
- [cleanup] **DllMain refactor** - Refactored `DllMain` in main_entry.cpp for clearer structure and flow. Behavior unchanged.

## v0.12.559
- [compatibility] **ReShade Vulkan layer detection (log only)** - When the current game exe is listed in ReShade's Vulkan layer apps list (`C:\ProgramData\ReShade\ReShadeApps.ini`, `Apps=`), the addon now logs a single line: "ReShade registered as Vulkan layer for this exe." No change to load or registration behavior. Details: `utils/reshade_vulkan_layer_detector.hpp`, `utils/reshade_vulkan_layer_detector.cpp`; `main_entry.cpp` calls `IsReShadeRegisteredAsVulkanLayerForCurrentExe()` and logs when true.

## v0.12.558
- [cleanup] **Addon registration refactor** - Moved addon/store module and ReShade register/unregister logic into `FinishAddonRegistration(addon_module, reshade_module, do_unregister)`, declared in addon.hpp and returning the result of `register_addon`. AddonInit now returns that result. Code cleanup needed before making winmm.dll proxy compatible with ReShade loaded as Vulkan layer.

## v0.12.557
- [cleanup] **RegisterReShadeEvents rename** - Renamed `DoInitializationWithoutHwnd` to `RegisterReShadeEvents` so the name reflects that it registers all ReShade addon events (overlay, device/swapchain, present, draw, etc.) and conditionally installs API hooks. Behavior unchanged.Moved copy default files to only happen once.

## v0.12.556
- [bugfix] [ui] **Fixed hotkeys UI to not have out of bounds text** - Replaced magic indices (0–22) with a HotkeyId enum and use it when mapping hotkey definitions to settings. Ensures the hotkeys table and load/save logic stay in sync and avoids out-of-bounds or misaligned text. Details: hotkeys_tab.hpp HotkeyId enum; hotkeys_tab.cpp switch and index uses.

## v0.12.555
- [bugfix] [compatibility] **ReShade unload: wait for continuous monitoring before returning** - When ReShade unloads Display Commander (FreeLibrary path), the addon now waits until the continuous monitoring thread is in its sleep phase before returning. This ensures the monitoring loop sees `g_reshade_module == nullptr` on its next iteration and avoids using ReShade/DC state during or after unload, reducing crash risk. Uses a shared SRWLOCK held by the monitoring thread while the loop body runs and released when sleeping; FreeLibrary_Detour acquires it exclusive to wait. Details: utils/srwlock_registry g_continuous_monitoring_loop_lock; continuous_monitoring.cpp holds shared lock for loop body; loadlibrary_hooks.cpp FreeLibrary_Detour waits exclusive then returns.

## v0.12.554
- [ui] **UI tweaks** - Minor UI improvements and polish in the main tab and related screens.

## v0.12.553
- [new feature] [ui] [settings] **SDR content brightness (Windows) in Brightness and AutoHDR** - When Windows HDR is on for the game's display, the Main tab (Brightness and AutoHDR) shows a slider "SDR content brightness (Windows)" to set SDR white level in nits (80–480). Uses undocumented DwmpSDRToHDRBoost (dwmapi ordinal 171). Value is persisted; applied when the user changes the slider. No read-back of current value from Windows. Details: display/sdr_white_level.hpp, display/sdr_white_level.cpp; main_tab_settings sdr_content_brightness_nits; main_new_tab.cpp.

## v0.12.552
- [bugfix] **Crash fix for RSCP3** - Avoids crashes when ReShade is unloaded: do not call GetAsyncKeyState_Direct when ReShade is already unloaded (prevents use of unloaded code). When ReShade requests to unload Display Commander (FreeLibrary or FreeLibraryAndExitThread), the addon now calls reshade::unregister_addon first so events and overlays are cleaned up before the module unloads. Details: windows_message_hooks.cpp GetAsyncKeyState_Direct checks g_reshade_module; loadlibrary_hooks.cpp FreeLibrary_Detour and FreeLibraryAndExitThread_Detour call unregister_addon when ReShade is unloading the addon. Note: Also fixes Display Commander not unregister error in reshade logs.

## v0.12.551
- [hooks] **Private user32 copy for GetAsyncKeyState_Direct** - A private copy of user32.dll (e.g. `user32_dc64.dll`) is created under `%LocalAppData%\Programs\Display_Commander\dlls\` (same folder as dbghelp_dc64 / future private XInput copies). When Windows message hooks are installed, this copy is loaded and **GetAsyncKeyState_Direct** calls **GetAsyncKeyState** from the private copy instead of the process user32, so the "direct" path always uses the real API. The game's **GetAsyncKeyState** remains hooked in the process user32. If the private copy is unavailable, GetAsyncKeyState_Direct falls back to the trampoline or the linked GetAsyncKeyState. Details: hooks/user32_private_loader.hpp, hooks/user32_private_loader.cpp; InstallWindowsMessageHooks calls LoadUser32PrivateCopy; UninstallWindowsMessageHooks calls UnloadUser32PrivateCopy.
- [cleanup] [hooks] **Timeslowdown hooks: table-driven install/uninstall** - The 10 timer hooks (8 kernel32: QueryPerformanceCounter/Frequency, GetTickCount/64, GetSystemTime/AsFileTime/PreciseAsFileTime, GetLocalTime; 1 winmm: timeGetTime; 1 ntdll: NtQuerySystemTime) now use HookEntry tables and InstallHooksFromModule (kernel32, winmm) and InstallHooksFromResolver (ntdll). Uninstall no longer uses MH_DisableHook(MH_ALL_HOOKS); it uses RemoveHooksFromModule and RemoveHooksByOriginalTable so only timeslowdown hooks are removed. Details: timeslowdown_hooks.cpp; docs/timeslowdown_hooks_install_migration_plan.md.
- [settings] **global_overrides.toml replaces global_settings.toml** - The file is renamed to `global_overrides.toml` and works like `default_settings.toml` (same format: `[DisplayCommander]` and keys that match config), but values in it **override** the game's DisplayCommander.toml even when the game config already has the key. Keys in the file now match what they override: `auto_reshade_config_backup` (global "Auto-enable ReShade config backup") and `SuppressWgiEnabled` (global "Enable Windows Gaming Input suppression globally"). Old `global_settings.toml` is migrated once (AutoEnableReshadeConfigBackup → auto_reshade_config_backup, SuppressWgiGlobally → SuppressWgiEnabled). Details: config/global_overrides_file.hpp/cpp; display_commander_config Get checks override first then game config; Set goes to game config; Advanced tab uses OverrideBoolSetting for the two global overrides.
- [ui] **CheckboxSetting overload for OverrideBoolSetting** - Advanced tab global-override checkboxes (Auto-enable ReShade config backup, Enable WGI suppression globally) now use a dedicated `CheckboxSetting(OverrideBoolSetting&, ...)` overload so they build and behave correctly with global_overrides.toml. Details: settings_wrapper.hpp/cpp.

## v0.12.550
- [new feature] [settings] **default_settings.toml in AppData** - You can set your preferred Display Commander defaults in `%LocalAppData%\Programs\Display_Commander\default_settings.toml`. When a game's DisplayCommander.toml does not contain a setting, the addon uses the value from this file (after embedded per-game overrides). If the file does not exist, it is created with instructions and commented examples. Main tab DC folders: added "Default settings" button to open the file in the default editor. Details: config/default_settings_file.hpp/cpp; get_config_value_or_default uses it after embedded game_default_overrides; main_new_tab.cpp DC folders button row.
- [cleanup] **Shared ParseTomlLine** - Moved TOML key=value line parsing into config/toml_line_parser.hpp; chords_file, default_settings_file, global_settings_file, and hotkeys_file now use the shared helper. Details: toml_line_parser.hpp, chords_file.cpp, global_settings_file.cpp, hotkeys_file.cpp.

## v0.12.549
- [cleanup] **Complete from_wrapper → frame_generation_aware rename** - Renamed the present-path parameter from `from_wrapper` to `frame_generation_aware` in swapchain_events (HandleFpsLimiterPre/Post, OnPresentUpdateAfter2, OnPresentFlags2), d3d9/ddraw/dxgi present hook externs and HandlePresentAfter, and docs/OnPresentSync_DelayBias_Formulas.md. Log messages updated accordingly. .clang-tidy: disabled modernize-use-designated-initializers. Display settings hooks: line formatting for long increment_unsuppressed calls. Details: swapchain_events.hpp/cpp, d3d9_present_hooks.cpp, ddraw_present_hooks.cpp, dxgi_present_hooks.hpp/cpp, docs/OnPresentSync_DelayBias_Formulas.md, .clang-tidy, display_settings_hooks.cpp.

## v0.12.548
Reverted to v0.12.535

## v0.12.535 (reverted to)
- **Reverted to v0.12.535** - Tree reverted to this version; later work (e.g. early logger init in DllMain) reverted.
- [cleanup] [hooks] **CALL_GUARD_NO_TS(); for _Detour functions that lacked a call guard** - Added `CALL_GUARD_NO_TS();` to all detours that were missing it so crash/exit reports can attribute in-progress calls: hid_suppression_hooks.cpp (`ReadFile_Detour`, `ReadFileEx_Detour`, `ReadFileScatter_Detour`, `HidD_GetInputReport_Detour`, `HidD_GetAttributes_Detour`, `CreateFileA_Detour`, `CreateFileW_Detour`); loadlibrary_hooks.cpp (`GetModuleHandleW_Detour`, `GetModuleHandleA_Detour`, `GetModuleHandleExW_Detour`, `GetModuleHandleExA_Detour`, `GetProcAddress_Detour`); api_hooks.cpp `GetWindowPlacement_Detour`; nvapi_hooks.cpp `NvAPI_D3D_SetLatencyMarker_Detour` (guard moved to function start). Details: hid_suppression_hooks.cpp, loadlibrary_hooks.cpp, api_hooks.cpp, nvapi_hooks.cpp.
- [cleanup] **CALL_GUARD_NO_TS(); for _direct / _Direct helpers** - Applied `CALL_GUARD_NO_TS();` to all `_direct`/`_Direct` helpers that lacked a call guard: api_hooks.cpp (`IsIconic_direct`, `IsWindowVisible_direct`, `GetForegroundWindow_Direct`, `SetWindowPos_Direct`, `CreateWindowW_Direct`, `SetCursor_Direct`, `ShowCursor_Direct`, `AddVectoredExceptionHandler_Direct`, `CreateDXGIFactory1_Direct`); windows_message_hooks.cpp (`ClipCursor_Direct`, `GetAsyncKeyState_Direct`); display_settings_hooks.cpp (`ShowWindow_Direct`); loadlibrary_hooks.cpp (`LoadLibraryW_Direct`); nvapi_hooks.cpp (`NvAPI_D3D_SetSleepMode_Direct`, `NvAPI_D3D_Sleep_Direct`, `NvAPI_D3D_SetLatencyMarker_Direct`, `NvAPI_D3D_GetLatency_Direct`, `NvAPI_D3D_GetSleepStatus_Direct`); hid_suppression_hooks.cpp (`HidD_GetInputReport_Direct`). Crash/exit reports can now attribute in-progress calls at these sites. Details: utils/detour_call_tracker.hpp; added detour_call_tracker include in hid_suppression_hooks.cpp.
- [cleanup] **Static link to user32** - Added static link to user32 so the addon explicitly depends on user32.dll. Ensures user32 is available for window/input APIs without relying on load order.

## v0.12.532 (reverted)
- [cleanup] [hooks] **Paired uninstall for Windows API hooks** - Added `UninstallWindowsApiHooks()` and `UninstallKernel32Hooks()` so user32 and kernel32 hooks are torn down in matching install/uninstall pairs. `UninstallApiHooks()` calls both.
- [cleanup] [hooks] **Kernel32 hooks from module + table** - SetThreadExecutionState and AddVectoredExceptionHandler are installed via `GetProcAddress(kernel32, name)` and a small table `kKernel32ApiHooks` with enum `Kernel32ApiHook`; kernel32 install/uninstall live in `InstallKernel32Hooks()` / `UninstallKernel32Hooks()`.
- [cleanup] **Shared hook entry type** - Replaced `User32WindowApiHookEntry` and `Kernel32ApiHookEntry` with a single `ModuleApiHookEntry` (name, detour, original) used for both user32 and kernel32 tables.
- [cleanup] **Docs** - project_structure.md and hook_statistics_manager.md updated to describe table-driven install/uninstall per module and correct function names.

## v0.12.531 (reverted)
- [cleanup] [hooks] **User32/kernel32 API hooks: table-driven install via HMODULE** - User32 window APIs (GetFocus, GetForegroundWindow, CreateWindowExW, SetWindowLong*, SetWindowPos, SetCursor, ShowCursor, etc.) are installed from `kUser32WindowApiHooks`; kernel32 (SetThreadExecutionState, AddVectoredExceptionHandler) from `kKernel32ApiHooks`. Both use shared `ModuleApiHookEntry` (name, detour, original). Hooks are created via `GetModuleHandleW` / `GetProcAddress(module, name)`; aliased user32 exports share one trampoline to avoid MH_ERROR_ALREADY_CREATED. Paired uninstall: `UninstallWindowsApiHooks()`, `UninstallKernel32Hooks()`. Details: api_hooks.cpp InstallWindowsApiHooks, InstallKernel32Hooks, UninstallWindowsApiHooks, UninstallKernel32Hooks.
- [bugfix] [hooks] **SetWindowLongW / SetWindowLongPtrA MH_ERROR_ALREADY_CREATED** - On 64-bit Windows, `SetWindowLongW` and `SetWindowLongPtrW` can point to the same implementation (and similarly `SetWindowLongPtrA` / `SetWindowLongA`). Hooking both caused MinHook to return `MH_ERROR_ALREADY_CREATED` for the second. The installer now checks for shared addresses and reuses the trampoline from the first hook instead of creating a duplicate; uninstall only calls `MH_RemoveHook` once per address. Details: api_hooks.cpp InstallWindowsApiHooks and UninstallApiHooks.

## v0.12.530 (reverted)
- [cleanup] **Detour debug info on ReShade unload** - When ReShade is unloaded (e.g. FreeLibrary on the ReShade module), the addon now logs the same detour debug info as in a crash report: recent detour calls and undestroyed guards. Helps diagnose in-progress detours or leaks when the user or game unloads ReShade. Details: OnReshadeUnload() in globals.cpp calls FormatRecentDetourCalls, FormatUndestroyedGuards, and exit_handler::WriteMultiLineToDebugLog.

## v0.12.529 (reverted)
- **Readded static linking for setupapi, tdh, advapi32, bcrypt, user32** - The addon DLL again statically links setupapi (device enumeration), tdh (PresentMon ETW), advapi32 (ETW EventRegister/EventWriteTransfer), bcrypt (SHA256), and user32 (window/input APIs). WinINet remains loaded at runtime via wininet_loader so the addon can still be used as a wininet.dll proxy without LNK2005. Details: CMakeLists.txt target_link_libraries, res/link_libraries.hpp.

## v0.12.528 (reverted)
- [cleanup] **CALL_GUARD_NO_TS(); for direct/thin detours** - Added macro `CALL_GUARD_NO_TS();` (no timestamp) for crash/exit call-site tracking where timing is not needed. All _Direct and thin _Detour functions now use it instead of `CALL_GUARD(0)`, so crash reports can attribute in-progress calls without requiring a timestamp. Details: utils/detour_call_tracker.hpp; call sites updated across api_hooks, loadlibrary_hooks, display_settings_hooks, windows_message_hooks, hid_suppression_hooks, nvapi_hooks, d3d11_device_hooks, standalone_ui_settings_bridge.

## v0.12.527 (reverted)
- **Static linking for user32 and ETW (advapi32)** - The addon DLL now statically links user32 (window/input APIs) and advapi32 (ETW: EventRegister/EventWriteTransfer used by PCLStats and PresentMon-style tracing). ETW is linked via advapi32.lib; the Windows SDK does not provide a separate etw.lib. Details: CMakeLists.txt target_link_libraries, res/link_libraries.hpp updated to match.

## v0.12.526 (reverted)
- **Reverted changes to v0.12.520** - Reverted to the state of v0.12.520.

## v0.12.520  (reverted)
- **wininet.dll proxy support added** - Display Commander can be used as a wininet.dll proxy: all WinINet API exports are forwarded to the system wininet.dll. Enables games or tools that load wininet.dll from the game folder to work when using DC as a proxy.
- **No longer link wininet/tdh/opengl32/version; load at runtime** - The project no longer links wininet.lib, tdh.lib, opengl32.lib, or version.lib. WinINet (version_check downloads), TDH (PresentMon ETW), OpenGL (wgl/gl for ImGui), and version (GetFileVersionInfo*) are loaded at runtime from system DLLs. Avoids LNK2005 when the addon is also used as a proxy (e.g. wininet.dll) and keeps builds independent of those libs. Details: utils/wininet_loader, utils/tdh_loader, utils/opengl_loader_standalone; version_check.cpp, presentmon_manager.cpp, cli_standalone_ui.cpp use the loaders; general_utils GetFileProductNameW, GetDLLVersionString used from main_entry and cli; InstallRealDXGIMinHookHooks skipped in exe build (proxy_dll not linked).

## v0.12.519  (reverted)
- **wininet.dll proxy support** - Display Commander can be used as a wininet.dll proxy: all WinINet API exports are forwarded to the system wininet.dll. Enables games or tools that load wininet.dll from the game folder to work when using DC as a proxy. Details: proxy_dll/wininet_proxy.hpp, wininet_proxy.cpp, exports.def (wininet block). Group 8 entry count corrected to 15 in comments (exports.def, wininet_proxy.hpp, wininet_proxy.cpp).

## v0.12.518
- [cleanup] **Safe directory removal requires full path** - The safe directory removal wrapper (`SafeRemoveAll` / `IsAllowedForRemoveAll`) now requires the path to be absolute (e.g. `C:\...`). Relative paths are refused and logged, reducing the risk of deleting the wrong directory when a relative path is passed by mistake. Details: utils/safe_remove.cpp, utils/safe_remove.hpp.

## v0.12.517
- [ui] **winhttp.dll proxy warning on Main tab** - When Display Commander is loaded as winhttp.dll (proxy in the game folder), the Main tab now shows a warning that the DLL is not signed by Microsoft and may cause network connection issues (e.g. blocked traffic, login failures). Tooltip explains the risk and suggests using another proxy (e.g. dxgi.dll) if network problems occur. Details: utils/dc_load_path.hpp IsLoadedAsWinHttpProxy, main_new_tab.cpp warning block.

## v0.12.516
- [cleanup] **Safe directory removal wrapper** - All recursive directory removal now goes through a whitelist: `utils/safe_remove.hpp` exposes `SafeRemoveAll(path, ec)` and `IsSafeTempSubdirPath(path)`. Only these paths may be removed: `.../tmp/<numeric_pid>` (post-ReShade addon temp), `<GetTempPath()>/dc_reshade_update`, `<GetTempPath()>/dc_reshade_download`, and `<GetDownloadDirectory()>/Debug/_staging_latest_debug`. Direct `std::filesystem::remove_all` calls were replaced in `main_entry.cpp`, `cli_standalone_ui.cpp`, `version_check.cpp`, and `reshade_version_download.cpp`. Reduces risk of deleting wrong directories.

## v0.12.515
- [bugfix] **Display_Commander folder wipe safeguard** - Post-ReShade addon temp cleanup could theoretically target the wrong path (e.g. when the Display Commander base path is empty or in edge cases). Added strict guards: (1) skip all global temp create/iterate/remove when the Display Commander base path is empty (avoids using relative path tmp\pid under current working directory). (2) Only treat a path as a safe temp dir when it has the form .../tmp/numeric_pid; refuse to create, iterate, or remove from any other path so the Display_Commander root can never be wiped. Applied in ProcessAttach_LoadLocalAddonDllsAfterReShade and CleanupPostReShadeAddonTempDir. Details: main_entry.cpp IsSafeTempSubdirPath, early return when base_dc.empty(), and try_remove_dir only when path is safe.

## v0.12.514
- **WinMM proxy audit** - Audited winmm_proxy against official Microsoft documentation (mmiscapi.h, mmeapi.h). The header (`winmm_proxy.hpp`) is the source of truth; the .cpp matches the .hpp. Ensures consistency on both 32-bit and 64-bit. Details: docs-private/winmm_proxy_audit_mistakes.md.
- **WinMM proxy MMIO types (official docs)** - Updated `winmm_proxy.hpp` and `winmm_proxy.cpp` so MMIO function signatures match Microsoft docs (mmiscapi.h): error-returning MMIO APIs now use **MMRESULT** (UINT); **mmioRead**, **mmioSeek**, and **mmioWrite** use **LONG** (bytes/position); **mmioSendMessage** remains **LRESULT**. Added local `MMRESULT` typedef so the header stays independent of mmiscapi.h.

## v0.12.513
- [bugfix] **BCryptSetContextFunctionProperty parameter order in bcrypt proxy** - The last two parameters were reversed: the proxy had (..., pbValue, cbValue) but the official API is (..., cbValue, pbValue). Typedef and proxy now match the official signature to avoid misaligned arguments. Details: bcrypt_proxy.hpp PFN_BCryptSetContextFunctionProperty, bcrypt_proxy.cpp BCryptSetContextFunctionProperty.
- [bugfix] **BCryptEnumProviders wrong signature in bcrypt proxy** - The proxy used `ULONG dwAlgOperations` as the first parameter; the official API uses `LPCWSTR pszAlgId` (algorithm identifier string). Callers passing a string pointer would have been misinterpreted, or vice versa. Typedef and proxy now match the official BCryptEnumProviders signature. Details: bcrypt_proxy.hpp PFN_BCryptEnumProviders, bcrypt_proxy.cpp BCryptEnumProviders.

## v0.12.512
- **WinHTTP proxy (winhttp.dll)** - Display Commander can now be used as a winhttp.dll proxy: all WinHTTP API exports are forwarded to the system winhttp.dll loaded from the system directory. Enables games or tools that load winhttp.dll from the game folder to work when using DC as a proxy. Signatures in winhttp_proxy.hpp and proxy stubs were verified against the official Microsoft WinHTTP API (winhttp.h). Details: proxy_dll/winhttp_proxy.hpp, winhttp_proxy.cpp, exports.def (winhttp block), loadlibrary_hooks GetProxyDllNames, dc_load_path known DLLs.
- **WinHTTP proxy signatures header** - Added `winhttp_proxy.hpp` with function pointer typedefs (signatures) for the full WinHTTP API, extracted from the official winhttp.h. Enables a future winhttp.dll proxy that forwards to the system WINHTTP.dll. Details: proxy_dll/winhttp_proxy.hpp (PFN_WinHttp* types, HINTERNET as void*).

## v0.12.511
- [bugfix] **Static imports logging in 32-bit** - The "[OnModuleLoaded] … static imports: …" line was only produced for 64-bit; in 32-bit builds it returned empty. PE optional header layout is now chosen from the module’s Machine field (IMAGE_FILE_MACHINE_AMD64 vs 32-bit) and the optional header is cast explicitly to IMAGE_OPTIONAL_HEADER64 or IMAGE_OPTIONAL_HEADER32, matching the pattern used in addon.cpp. An out-of-bounds check for the import directory RVA was added. Details: utils/pe_static_imports.cpp GetStaticImportDllNamesSingleLineImpl.
- **Known DLLs marked with * in static imports log** - The "[OnModuleLoaded] … static imports: …" line now appends an asterisk (*) to each imported DLL name that is in the Windows Known DLLs list (e.g. kernel32.dll*, user32.dll*). Those DLLs are always loaded from the system directory, never from the application folder. The list is hardcoded from HKLM\\…\\KnownDLLs. Details: utils/pe_static_imports.cpp GetKnownDllNamesLowercase, GetStaticImportDllNamesSingleLineImpl.
- **Known DLLs: * before module name on [OnModuleLoaded] line** - When the loaded module itself is a Known DLL (e.g. mswsock.dll), the main log line now shows "*" before the module name (e.g. "[OnModuleLoaded] *mswsock.dll (0x71AD0000) - …"). Same logic for "ReShade module set" and "Other module loaded" lines. Added IsKnownDllName() and mswsock.dll to the hardcoded list. Details: utils/pe_static_imports.hpp IsKnownDllName, loadlibrary_hooks.cpp OnModuleLoaded module_display_name.

## v0.12.510
- [bugfix] **BCryptHash wrong signature in bcrypt proxy** - The proxy used 8 parameters (pbInput, cbInput, pbHashObject, cbHashObject, pbOutput, cbOutput, dwFlags) but the official API has 7: (pbSecret, cbSecret, pbInput, cbInput, pbOutput, cbOutput) with no dwFlags. Corrected typedef and proxy to match the official BCryptHash signature to avoid crashes. Details: bcrypt_proxy.hpp PFN_BCryptHash, bcrypt_proxy.cpp BCryptHash.
- [cleanup] **Remove Wine bcrypt.spec** - The Wine bcrypt.spec was wrong for several functions (e.g. BCryptResolveProviders, BCryptExportKey, BCryptHash). Removed `scripts/specs/bcrypt.spec`; the bcrypt proxy is maintained manually against the official Windows API only. Updated gen_proxy_from_spec.py, bcrypt_proxy.cpp header, verification plan, and docs/uptodate/bcrypt_proxy_official_comparison.md.

## v0.12.509
- [bugfix] **BCryptResolveProviders crash in bcrypt proxy** - The proxy’s signature was missing two parameters (`dwMode`, `dwFlags`) that the real Windows API has. Callers passed 8 arguments but the proxy only accepted 6 and forwarded 6, so the real bcrypt.dll saw misaligned arguments (e.g. buffer pointer in the `dwMode` slot) and crashed. The proxy and typedef now match the official 8-parameter signature. Details: bcrypt_proxy.cpp, bcrypt_proxy.hpp PFN_BCryptResolveProviders.

---

## v0.12.508
- **Static imports on each OnModuleLoaded** - For every module that triggers OnModuleLoaded (LoadLibrary, LdrLoadDll, or enumeration), the log now prints one line with that module's statically imported DLLs (e.g. `[OnModuleLoaded] d3d11.dll static imports: kernel32.dll, user32.dll, ...`). Uses in-memory PE import directory via utils/pe_static_imports. Details: loadlibrary_hooks.cpp OnModuleLoaded, utils/pe_static_imports.hpp and .cpp.

---

## v0.12.507
- **Game executable static imports in load log** - When the DLL load function call stack is written to DisplayCommander.log and DebugView (after process attach), the list of statically imported DLLs from the game executable is now appended (e.g. kernel32.dll, d3d11.dll). Read from the main module in memory via PE import directory; no file open or DbgHelp. Helps see which DLLs the game links against at a glance. Details: main_entry.cpp LogGameExeStaticImports, ResolveAndLogDllMainFunctionStack.

---

## v0.12.506
- [ui] [compatibility] **Multiple swapchains warning hidden when RenoDX is loaded** - The "WARNING: Multiple swapchains detected (N ReShade runtimes)" message on the Main tab is no longer shown when a RenoDX addon is detected. Multiple runtimes are expected with RenoDX, so the warning was misleading. Details: main_new_tab.cpp uses `g_is_renodx_loaded` to skip the warning.

---

## v0.12.505
- [hooks] [compatibility] **Prevent ReShade from unloading Display Commander** - When ReShade calls FreeLibrary or FreeLibraryAndExitThread on the Display Commander addon, the hooks ignore the call so the addon stays loaded (FreeLibrary returns TRUE, FreeLibraryAndExitThread returns without exiting). Only requests from the ReShade module are ignored; other callers can still unload the addon. Details: loadlibrary_hooks.cpp IsReshadeTryingToFreeDisplayCommander, FreeLibrary_Detour, FreeLibraryAndExitThread_Detour.

---
## v0.12.504
- [settings] **Turn off pinning Display Commander module** - Pinning the addon in memory can be disabled via config (DisplayCommander.Safemode, SuppressPinModule). When enabled, the addon is no longer kept loaded by an extra refcount from GetModuleHandleEx(PIN). Instead, ReShade is prevented from unloading the addon via the FreeLibrary hooks (see next). Details: main_entry.cpp pin/unpin on init and unregister.

---
## v0.12.503
- **Caller shows who requested the load** - The "Caller" in DisplayCommander.log and DebugView now reports the module that requested the DLL load (e.g. game exe or another DLL), not the loader. The stack walk skips loader modules (ntdll, kernel32, KernelBase, wow64, wow64win, wow64cpu), uses a 256-frame backtrace to reach the requestor, and leaves Caller empty when only loader frames are present (no longer shows ntdll). Details: main_entry.cpp CaptureDllLoadCallerPath, IsLoaderModule.

- **Load call stack list** - On each DLL load, DisplayCommander.log and DebugView now print a full "Call stack (outer first)" list of all module paths seen in the backtrace (consecutive duplicates merged). Helps debug who loaded the DLL when Caller is empty. Details: g_dll_load_call_stack_list, EnsureDisplayCommanderLogWithModulePath.

- **DLL load function call stack** - The load call stack is now shown as function names (e.g. `ntdll!LdrpCallInitRoutine+0x123`) instead of module paths only. The backtrace is captured in DllMain; symbol resolution runs after init (no loader lock) via DbgHelp (SymFromAddr, SymGetModuleInfo64). Output is appended to DisplayCommander.log and DebugView. If DbgHelp is unavailable, module paths are written as fallback. Details: main_entry.cpp ResolveAndLogDllMainFunctionStack, CaptureDllLoadCallerPath, g_dll_main_backtrace, g_dll_main_log_path.

---
## v0.12.502
- [bugfix] **DllMain log message and file write** - The "[DisplayCommander] DisplayCommander module path: ..." line is now always sent to DebugView on every load, even when the log file cannot be created or written. Removed create_directories from DllMain so directory creation no longer runs during process attach (avoids exceptions/failures that prevented any message or file write). File append still happens when the DLL directory is writable. Details: main_entry.cpp EnsureDisplayCommanderLogWithModulePath.

---
## v0.12.501
- **Logger shows load caller** - The "DisplayCommander Logger initialized" line now includes the path of the module that caused this DLL to load (e.g. the game exe or DbgHelp.dll) when available: "Path: ... Caller: ...". Helps see which binary triggered the load. Caller is determined during DLL_PROCESS_ATTACH via a short stack walk (first frame outside our DLL and the loader). Details: main_entry.cpp CaptureDllLoadCallerPath, g_dll_load_caller_path, display_commander_logger.cpp Initialize().

- **DisplayCommander.log in exe dir always appends** - The file in the game executable's folder (DisplayCommander.log) now has a line appended on every DLL load, not only when the file was missing. Each line is "DisplayCommander module path: ..." plus " Caller: ..." when the load caller is known. Details: main_entry.cpp EnsureDisplayCommanderLogWithModulePath (append mode, no early return when file exists).

---
## v0.12.500
- [new feature] [hooks] **Block GameOverlayRenderer (Steam overlay DLL)** - Optional blocking of gameoverlayrenderer.dll / gameoverlayrenderer64.dll from loading. When enabled (Advanced tab checkbox), LoadLibrary/LoadLibraryEx/LdrLoadDll return failure for these DLLs so the Steam overlay does not load. UI shows current status: "GameOverlayRenderer: Loaded" or "Not loaded". Setting is persisted; takes effect on next load attempt (e.g. after game restart). Details: loadlibrary_hooks.cpp ShouldBlockGameOverlayRendererDLL, advanced_tab_settings block_gameoverlayrenderer, Advanced tab UI.

---
## v0.12.499
- [hooks] **GetProcAddress(our proxy): log each resolved symbol once** - When something in the process resolves an export from one of Display Commander's proxy DLLs via GetProcAddress and the symbol is found, the addon now logs that symbol name once per session (no repeated lines for the same name). Helps see which proxy exports are actually used by the game or other loaders. Uses a dedicated SRWLOCK and per-name deduplication. Details: loadlibrary_hooks.cpp GetProcAddress_Detour, utils/srwlock_registry (g_proxy_getproc_logged_srwlock).

---
## v0.12.498
- [hooks] **GetProcAddress hook for proxy missing exports** - When something in the process calls GetProcAddress on one of Display Commander's proxy DLLs (e.g. bcrypt.dll, hid.dll, dxgi.dll in the game folder) and the requested export is not found, an error is now logged with the module path and symbol name. Helps identify missing exports so they can be added to the proxy. Only applies to proxy DLLs we ship (not system copies in System32/SysWOW64). Details: loadlibrary_hooks.cpp GetProcAddress_Detour, InstallLoadLibraryHooks.

- [cleanup] **copy_addon_to_dc_proxies scripts** - Pure CMD scripts that copy the Display Commander addon to the 11 proxy DLL names DC supports (d3d9, d3d11, d3d12, ddraw, dinput8, opengl32, dxgi, version, winmm, dbghelp, vulkan-1). Use when deploying the addon as proxy DLLs in a game folder. Separate 32-bit and 64-bit scripts; optional target folder as first argument. Details: scripts/copy_addon_to_dc_proxies/.

- [cleanup] **try_all_proxies scripts reorganized**

---
## v0.12.497
- [compatibility] **bcrypt.dll proxy** - Display Commander proxy DLL can now be used as bcrypt.dll: all BCrypt* and Get*Interface exports from Wine's bcrypt.spec are forwarded to the system bcrypt.dll; stubs return NTSTATUS 0. Enables games or tools that load bcrypt.dll (e.g. for CNG hashing or DRM) to work when using DC as a proxy. BCryptFreeBuffer returns void per official API. copy_addon_to_dc_proxies scripts now include bcrypt.dll (13 proxy names). Details: proxy_dll/bcrypt_proxy.cpp, proxy_dll/exports.def (bcrypt block), scripts/specs/bcrypt.spec, scripts/gen_proxy_from_spec.py (bcrypt return types), README.md, scripts/copy_addon_to_dc_proxies/.
- [cleanup] **bcrypt proxy vs official API** - Added docs/uptodate/bcrypt_proxy_official_comparison.md comparing every bcrypt proxy export to Microsoft bcrypt.h documentation. All BCrypt* return types and parameter types match (NTSTATUS = LONG, BCryptFreeBuffer = void, handles = LPVOID); Get*Interface are undocumented stubs returning 0. No proxy code changes required.

---
## v0.12.496
- [cleanup] **hid.dll proxy CALL_GUARD and copy_addon hid** - All HID proxy APIs now use CALL_GUARD for crash/exit reporting. The proxy generator (gen_proxy_from_spec.py) emits CALL_GUARD and the detour_call_tracker/timing includes for all generated proxies. copy_addon_to_dc_proxies scripts now include hid.dll (12 proxy names). Details: proxy_dll/hid_proxy.cpp, scripts/gen_proxy_from_spec.py, scripts/copy_addon_to_dc_proxies/.

---
## v0.12.495
- [bugfix] [compatibility] **hid.dll proxy aligned with official API** - HidD_* functions that take a device handle now use HANDLE (pointer-sized) for the first parameter instead of LONG, fixing 64-bit builds where the handle was truncated. All HidP_* functions now return LONG (NTSTATUS) as in the official API instead of BOOL. Added docs/uptodate/hid_proxy_official_comparison.md comparing each export to Microsoft documentation. Details: proxy_dll/hid_proxy.cpp.

---
## v0.12.494
- [compatibility] **hid.dll proxy** - Display Commander proxy DLL can now be used as hid.dll: all HidD_* and HidP_* exports from Wine's hid.spec are forwarded to the system hid.dll. Generated from scripts/gen_proxy_from_spec.py and scripts/specs/hid.spec; stubs return FALSE. Enables games or tools that load hid.dll to work when using DC as a proxy. Details: proxy_dll/hid_proxy.cpp, proxy_dll/exports.def (hid block), gen_proxy_from_spec.py (hid return type BOOL).

---
## v0.12.493
- **DisplayCommander.log created in exe folder when missing** - On DLL load, if DisplayCommander.log does not exist in the game executable's folder, it is created and the full path of the loaded Display Commander module is written into it. Helps confirm which DLL is loaded when debugging. Details: main_entry.cpp DllMain (before the logger is initialized).

---
## v0.12.492
- **Message box when loaded as .dll (unsupported)** - If Display Commander is loaded as a .dll file (e.g. renamed as dxgi.dll in a game folder) and load is refused (e.g. helper process, version too old, multiple instances), a message box now shows the full path of the loaded DLL so you can see exactly which file was loaded. Title: "Display Commander - loaded as .dll (unsupported loader)". Details: main_entry.cpp DllMain RefuseLoad branch, only when IsLoadedWithDLLExtension is true.

---
## v0.12.491
- **Logger prints full DC path** - The "DisplayCommander Logger initialized" log line now includes the full path of the Display Commander addon DLL (e.g. the .addon64 file), so you can see which binary is logging at a glance. Details: display_commander_logger.cpp Initialize().

---
## v0.12.490
- [cleanup] **README proxy list corrected** - The "Proxy loading" bullet in README.md now matches the proxy DLL names supported at runtime: dxgi, d3d11, d3d12, dinput8, version, opengl32, dbghelp, vulkan-1. Removed d3d9, ddraw, winmm (not in proxy_dlls); added dinput8, version, vulkan-1.

---
## v0.12.489
- [hooks] **slUpgradeInterface detour bypass** - The slUpgradeInterface detour now returns the original result immediately (`disabled = true`), skipping DXGI proxy factory/swapchain vtable hooking, event counter, and config-driven prevent flag. The detour remains installed; re-enabling the logic is a single flag change. Details: streamline_hooks.cpp slUpgradeInterface_Detour.
- [cleanup] [hooks] **Vulkan loader hooks table-driven** - Vulkan loader hook install/rollback and names now use a single table (`kVulkanLoaderHooks`); `GetVulkanLoaderHookName` indexes the table; install success log is built from the table; range-for used for rollback and install; dead code and unused constants removed from `vkSetLatencyMarkerNV_Detour`; hook count uses `VulkanLoaderHook::Count` directly. Details: vulkan_loader_hooks.cpp/hpp.
- [cleanup] [hooks] **Streamline loader hooks table-driven** - The five sl.interposer exports (slInit, slUpgradeInterface, slIsFeatureSupported, slGetNativeInterface, slGetFeatureFunction) are now installed via a single table (`kStreamlineLoaderHooks`); added `RollbackStreamlineLoaderHooks` and call it on any install failure; `g_streamline_hooks_installed` is set only after all hooks succeed. Details: streamline_hooks.cpp.

---
## v0.12.488
- [bugfix] **FPS limiter post-sleep 100 ms failsafe** - The On-Present FPS limiter now caps the post-sleep wait in HandleFpsLimiterPost at 100 ms (same as pre-sleep). If the requested wait would exceed 100 ms, the wait is limited to 100 ms and a warning is logged ("Post-sleep capped at 100 ms (requested wait was longer); timing may be off."). Avoids long freezes after present. Details: swapchain_events.cpp HandleFpsLimiterPost.

---
## v0.12.487
- [bugfix] [hooks] **Frame limiter: revert SIMULATION_START guard** - Removed the `marker_type == marker_types.simulation_start` check from the max-queued-frames wait block so the wait runs for the appropriate marker type. Details: nvapi_hooks.cpp ProcessReflexMarkerFpsLimiter.

---
## v0.12.486
- [bugfix] **FPS limiter pre-sleep 100 ms failsafe** - The On-Present FPS limiter now caps the pre-sleep wait in HandleFpsLimiterPre at 100 ms. If the requested wait would exceed 100 ms, the wait is limited to 100 ms and a warning is logged ("Pre-sleep capped at 100 ms (requested wait was longer); timing may be off."). This avoids excessively long blocks that could cause freezes or unresponsive behavior. Details: swapchain_events.cpp HandleFpsLimiterPre.

---
## v0.12.485
- [bugfix] [hooks] **Frame limiter: add missing SIMULATION_START guard** - Frame limiter logic that depends on SIMULATION_START now correctly checks `marker_type == marker_types.simulation_start` before running, avoiding incorrect behavior when other marker types are processed. Details: nvapi_hooks.cpp ProcessReflexMarkerFpsLimiter.

---
## v0.12.484
- [settings] **Game volume no longer stored in config** - Game volume (audio_volume_percent) is no longer saved or loaded from DisplayCommander.toml. The value is read by querying Windows audio (WASAPI) for the current process session volume. A non-persisted in-memory cache (`s_game_volume_percent`) is updated by continuous monitoring and when volume is changed, so the overlay and UI show the current level without extra COM calls. Details: main_tab_settings (removed audio_volume_percent, added s_game_volume_percent), audio_management.cpp, continuous_monitoring.cpp, main_new_tab.cpp, hotkeys_tab.cpp, input_remapping.cpp.

---
## v0.12.483
- [cleanup] [hooks] **DbgHelp SymLoadModule64 via table-driven loader** - SymLoadModule64 is now loaded through the same table-driven DbgHelp loader as the other symbol APIs (enum, function table, wrapper). PreloadSymbolsForAllModules uses the SymLoadModule64 wrapper instead of ad-hoc GetProcAddress, and UnloadDbgHelp clears the trampoline. Details: dbghelp_private_loader.hpp/cpp.

---
## v0.12.482
- [ui] **HDR10 / scRGB color fix checkbox only when applicable** - The "HDR10 / scRGB color fix" checkbox on the Main tab is shown only when it can be applied to the current swapchain (e.g. DXGI), so the UI stays relevant to the active display/game state. Details: globals.cpp/hpp (`g_show_auto_colorspace_fix_in_main_tab`), main_new_tab.cpp.

---
## v0.12.481
- [bugfix] [hooks] **Reflex/native frame pacing: FG toggling and deadlock (Wuthering Waves)** - Fixed frame generation (FG) turning on and off unexpectedly and a deadlock when using native frame pacing. Present-path and delay logic no longer depend on the FPS limiter being enabled: SIMULATION_START handling and PRESENT_START delay run consistently, avoiding inconsistent state that could cause FG toggling or a deadlock in games such as Wuthering Waves. Details: nvapi_hooks.cpp ProcessReflexMarkerFpsLimiter.

---
## v0.12.480
- [ui] **HDR10 / scRGB color fix independent of Load DC's shaders** - The "HDR10 / scRGB color fix" checkbox in Brightness and AutoHDR is no longer disabled when "Load DC's shaders (Brightness, AutoHDR)" is off. The fix only sets DXGI swap chain and ReShade color space and does not require DC's ReShade effects. Details: main_new_tab.cpp (temporary EndDisabled/BeginDisabled around the fix checkbox).

---
## v0.12.479
- [cleanup] [hooks] **Call guards on Vulkan and NvLL detours** - All Vulkan loader (vkGetInstanceProcAddr, vkCreateDevice, vkCreateSwapchainKHR, vkQueuePresentKHR, vkBeginCommandBuffer, vkSetLatencyMarkerNV) and NvLowLatencyVk (InitLowLatencyDevice, SetLatencyMarker, SetSleepMode, Sleep) detours now use CALL_GUARD for crash detection; undestroyed guards will appear in exit/crash reports. Details: vulkan_loader_hooks.cpp, nvlowlatencyvk_hooks.cpp, detour_call_tracker.

---
## v0.12.478
- [cleanup] **Vulkan loader hooks enum** - VulkanLoaderHook now uses Count as the last enum value instead of a separate kVulkanLoaderHookCount constant; hook count is derived from the enum. Details: vulkan_loader_hooks.hpp/cpp, vulkan_tab.cpp.

---
## v0.12.477
- [ui] [settings] **Brightness / Auto HDR section off by default** - The "Enable Brightness, AutoHDR and ReShade paths" subsection on the Main tab now defaults to disabled for new configs. Existing configs keep their current choice. Details: main_tab_settings.cpp brightness_autohdr_section_enabled (default false).

---
## v0.12.476
- [cleanup] **LogWarnThrottled** - Added LogWarnThrottled(throttle_count, ...) macro in utils/logging.hpp for throttled warning logs (same pattern as LogErrorThrottled/LogInfoThrottled). Used in window_management.cpp ApplyWindowChange.
- [cleanup] **DisplayCache::Refresh log spam removed** - Removed verbose [DisplayCache::Refresh] trace LogInfo calls (entry, before/after GetDisplayConfigBufferSizes, QueryDisplayConfig, EnumDisplayMonitors, monitor loop, exit). Error logs and rare config-fix messages kept. Details: display/display_cache.cpp.

---
## v0.12.475
- [ui] **"Important Info" renamed to "Performance Overlay"** - The Main tab collapsible section and the Experimental tab tab that contain performance overlay controls (enable overlay, what to show, position, frame time graph, refresh rate monitor) are now labeled "Performance Overlay" instead of "Important Info". Details: main_new_tab.cpp CollapsingHeader and g_rendering_ui_section; experimental_tab.cpp BeginTabItem.

---
## v0.12.474
- [ui] **NVAPI stats overlay disabled on 32-bit** - The performance overlay "NVAPI stats" subsection (VRR Status, VRR Debug Mode, Refresh rate, Refresh rate time graph/stats) is now disabled on 32-bit builds; options are greyed out and the description notes "not available on Intel/AMD, Linux, or 32-bit builds." Details: main_new_tab.cpp DrawNvapiStatsOverlaySubsection, nvapi_stats_available = nvapi_initialized && is_64_bit().
- [bugfix] **DbgHelp loader x86 callbacks** - SymFunctionTableAccess64 and SymGetModuleBase64 wrappers are declared and defined with WINAPI so they match PFUNCTION_TABLE_ACCESS_ROUTINE64 / PGET_MODULE_BASE_ROUTINE64 on x86 (stdcall). Fixes StackWalk64 build error C2664 on 32-bit. Details: dbghelp_private_loader.hpp/cpp.

---
## v0.12.473
- [ui] **IsReflexAvailable for Reflex controls** - Reflex mode selector (OnPresent FPS limiter) and Advanced tab "NVIDIA Reflex (Minimal)" section visibility are now determined by `IsReflexAvailable()` instead of `is_64_bit()` alone. Reflex controls are shown when the process is 64-bit and either native Reflex was called (game used SetLatencyMarker) or NVAPI was initialized with a D3D device. This avoids showing Reflex UI when Reflex cannot be used. Details: `IsReflexAvailable()` in utils/general_utils.hpp/cpp; main_new_tab.cpp DrawDisplaySettings_FpsLimiterOnPresentSync; advanced_tab.cpp DrawNvapiSettings.

---
## v0.12.472
- [cleanup] [hooks] **DbgHelp symbol options in one place** - Stack trace generation no longer defines its own symbol options (SYMOPT_*); it now calls `dbghelp_loader::EnsureSymbolsInitialized(process)`, so the option list lives only in the loader. Removed duplicate `InitializeSymbolsOnce` from stack_trace.cpp. Details: stack_trace.cpp, dbghelp_private_loader.cpp.

---
## v0.12.471
- [cleanup] [hooks] **DbgHelp ABI wrappers** - Callers (e.g. stack trace) no longer use `*_Original` pointers directly or perform `!= nullptr` checks. The loader now exposes wrapper functions (`SymGetModuleInfo64`, `SymFromAddr`, `StackWalk64`, etc.) that match the DbgHelp API and return a safe value (FALSE/0/nullptr) when DbgHelp is unavailable. Use the wrappers in code; reserve `*_Original` for the hook layer (trampolines). Details: dbghelp_private_loader.hpp/cpp, stack_trace.cpp.

---
## v0.12.470
- [cleanup] [hooks] **DbgHelp symbol preloading for stack traces** - When generating a stack trace, Display Commander now uses its private DbgHelp instance to enumerate all loaded modules and call `SymLoadModule64` once up front, so subsequent symbol lookups have a better chance of resolving full function names and file/line info from PDBs. Combined with richer `SymSetOptions` flags, this gives fuller stack traces while keeping overhead low (work runs only on first stack-trace generation).

---
## v0.12.469
- [cleanup] [hooks] **DbgHelp private copy: bitness-specific name and loader cleanup** - The private DbgHelp DLL under `%LocalAppData%\Programs\Display_Commander\dbghelp` is now named `dbghelp_dc64.dll` on 64-bit builds and `dbghelp_dc32.dll` on 32-bit builds, matching the addon architecture more clearly. The DbgHelp loader and original hooks were also cleaned up to use small descriptor tables and designated initializers, making it easier to add or audit symbol APIs without hand-written `GetProcAddress` / hook wiring.

---
## v0.12.468
- [cleanup] [hooks] **DbgHelp original hooks: table-driven and moved under hooks/dbghelp** - The hooks that attach to the game’s original `dbghelp.dll` are now in `hooks/dbghelp/dbghelp_original_hooks.*` and use an enum + data table to describe symbol hooks (`SymSetOptions`, `SymInitialize`, `SymCleanup`, `SymFromAddr`, `SymGetModuleInfo64`, `SymGetLineFromAddr64`). This removes hand-written repetition when installing hooks and wiring trampolines into `dbghelp_loader::..._Original`, making it easier to audit and extend how we log stack traces from the game’s own DbgHelp copy.

---
## v0.12.467
- [cleanup] [hooks] **DbgHelp: use private copy only under AppData** - DbgHelp is now always loaded from a private copy `dbghelp_dc.dll` under `%LocalAppData%\Programs\Display_Commander\dbghelp`, copied once from `dbghelp.dll` next to the addon if present. If the private DLL is missing or fails to load, DbgHelp is treated as unavailable; we do not fall back to the game’s or system `dbghelp.dll`, so stack tracing uses only Display Commander’s own instance.

---
## v0.12.466
- [cleanup] [hooks] **Stack trace: helpers + log symbol search path** - Stack trace generation now uses small helpers to initialize DbgHelp symbols once and to configure the symbol search path / PDB warning, reducing duplication and making the code easier to maintain. The effective DbgHelp symbol search path is logged (UTF-8) each time a stack trace is generated so missing or incorrect paths can be diagnosed more easily; behavior of crash logs and traces is otherwise unchanged.

---
## v0.12.465
- [cleanup] [hooks] **DbgHelp loader and hooks moved and table-driven** - The DbgHelp loader code is now under `hooks/dbghelp/` next to the DbgHelp hook implementation, with all consumers updated to include the new path. Loading of DbgHelp APIs uses a small enum + `std::array` table so `LoadDbgHelp()` iterates over entries instead of hardcoding calls to `GetProcAddress`, and optional search-path helpers are marked non-required. Behavior of stack tracing and symbol lookup is unchanged; this is an internal cleanup for organization and maintainability.

---
## v0.12.464
- [cleanup] [hooks] [ui] **NvLowLatencyVk hooks: enum, table-driven install, simplified API** - NvLL VK hooks now use an `NvllVkHook` enum and a single hook table (like vulkan_loader_hooks): table-driven install with rollback, call counts in one array, and `GetNvllVkHookName` / `GetNvllVkHookCallCounts` for the Vulkan tab. Removed `GetNvLowLatencyVkDetourCallCounts` (replaced by `GetNvllVkHookCallCounts`). Replaced `GetNvLowLatencyVkDebugState` with `GetNvLowLatencyVkLastMarkerState` (last marker type and frame ID only; marker count is already shown in detour call counts). Vulkan tab NvLL stats use the same loop pattern as loader hooks. Details: nvlowlatencyvk_hooks.hpp/cpp, vulkan_tab.cpp.

---
## v0.12.463
- [ui] [hooks] **Vulkan loader hook stats and enum** - Vulkan tab Debug section now shows call counts for all six vulkan-1 loader hooks: vkGetInstanceProcAddr, vkCreateDevice, vkCreateSwapchainKHR, vkQueuePresentKHR, vkBeginCommandBuffer, vkSetLatencyMarkerNV. Added `VulkanLoaderHook` enum (with `kVulkanLoaderHookCount`) and `GetVulkanLoaderHookName` / `GetVulkanLoaderHookCallCounts` so stats are driven from a single array and easy to extend. Details: vulkan_loader_hooks.hpp/cpp, vulkan_tab.cpp.

---
## v0.12.462
- [ui] **Reflex UI only on 64-bit** - The Reflex mode selector (OnPresent FPS limiter) is now shown only when running the 64-bit addon; it is hidden on 32-bit builds where NVIDIA Reflex is not available. Details: `is_64_bit()` in utils/general_utils.hpp (delegates to `Is64BitBuild()`); main_new_tab.cpp DrawDisplaySettings_FpsLimiterOnPresentSync.
- [ui] [settings] **Global settings at top of Advanced tab** - The "Global settings" section is now the first collapsible section on the Advanced tab (above "Features Enabled By Default") so shared settings are easier to find.
- [new feature] [ui] [settings] **Auto-enable ReShade config backup** - Added global option "Auto-enable ReShade config backup" in Advanced → Global settings. When enabled, ReShade config backup is effectively on for all games (same behavior as the per-game "Auto ReShade config backup" on the Main tab). Stored in global_settings.toml. The Main tab Backup button and backup behavior are shown when either the global or the per-game setting is on. Enabling the global checkbox triggers one backup for the current game. **Auto-backup runs in the exit handler** (exit_handler::OnHandleExit): when backup is enabled (global or per-game), .ini files are copied to the ReShade config backup folder once on process exit (DLL_PROCESS_DETACH, ATEXIT, WM_CLOSE, etc.). Details: AutoEnableReshadeConfigBackup in global_settings_file; auto_enable_reshade_config_backup in advanced_tab_settings; DrawGlobalSettingsSection; main_new_tab uses global || per-game for show_backup_btn; exit_handler.cpp calls CopyGameIniFilesToReshadeConfigBackupFolder on exit when enabled.

---
## v0.12.461
- [new feature] [ui] [settings] **Auto ReShade config backup** - Replaced "Per-game ReShade config folder" with "Auto ReShade config backup". When enabled, all .ini files from the game folder are copied to `%LocalAppData%\Programs\Display_Commander\Reshade\Configs\<GameName>` only if they do not already exist there (no overwrite). ReShade's config path is no longer overridden; this is a backup-only feature. A "Backup" button in the DC folders row opens the backup folder. Details: auto_reshade_config_backup setting; CopyGameIniFilesToReshadeConfigBackupFolder in utils/general_utils; RESHADE_BASE_PATH_OVERRIDE no longer set in DllMain or when loading ReShade from Documents.

---
## v0.12.460
- [new feature] [ui] [settings] **Per-game ReShade config folder** - Added checkbox "Per-game ReShade config folder" in DC folders. When enabled, before ReShade loads we set `RESHADE_BASE_PATH_OVERRIDE` to `%LocalAppData%\Programs\Display_Commander\Reshade\Configs\<GameName>` (e.g. Sekiro from `...\steamapps\common\Sekiro`), so ReShade uses a separate config folder per game. Tooltip shows game name and path; requires restart. Details: per_game_reshade_config_folder setting; ApplyPerGameReshadeConfigOverrideIfNeeded in LoadLibrary hooks; GetDisplayCommanderReshadeConfigsFolder, GetGameNameFromProcess in utils/general_utils.
- [ui] **DC folders: Game config button** - When "Per-game ReShade config folder" is enabled, a "Game config" button appears in the folder row that opens this game's ReShade config folder (Configs\<GameName>); folder is created if missing.

---
## v0.12.459
- [ui] **DC folders: Addons folder button** - Main tab DC folders row now includes an "Addons" button that opens `%LocalAppData%\Programs\Display_Commander\Reshade\Addons` in Explorer (where .addon64/.addon32 files are loaded from). The folder is created if missing when you click the button. Details: GetDisplayCommanderAddonsFolder in utils/general_utils; main_new_tab.cpp five-column folder buttons (Shaders/Textures, Addons, Default Files, Global Reshade, DLSS Overrides).

---
## v0.12.458
- [ui] **DC folders: dlss_override button and layout** - Added "DLSS Overrides" folder button; shortened all folder button labels to "Shaders/Textures", "Default Files", "Global Reshade", "DLSS Overrides"; arranged all four buttons on one line in four columns.
- [cleanup] **Fork Awesome: icon source and submodule** - Documented in res/forkawesome.h that folder icons are from Fork Awesome (fa-folder, fa-folder-open); added external/ForkAwesome git submodule for reference.

---
## v0.12.457
- [new feature] [ui] **DC folders section and DefaultFiles** - Main tab "Updates" is renamed to "DC folders". The section now has a top block: checkbox "Add DC Shaders/Textures to ReShade paths" and open-folder buttons (Shaders/Textures, Default Files, Global Reshade; later DLSS Overrides). The checkbox and Shaders/Textures were moved from Brightness and AutoHDR; the global ReShade "Open folder" was removed from the Reshade subsection. **DefaultFiles:** Files in `%LocalAppData%\Programs\Display_Commander\DefaultFiles` are copied into the game folder at startup only when missing (e.g. ReShadeProfile.ini). No overwrite. Details: GetDefaultFilesFolder/CopyDefaultFilesToGameFolder in utils/general_utils; addon init calls copy once per launch.

---
## v0.12.456
- [hooks] **Reflex FPS limiter: improve FPS in case of deadlock** - The failsafe that breaks out of the PRESENT_START sync spin now triggers after 1 frame time instead of 2, so when the sync hits a deadlock-like stall we recover sooner and FPS is not lowered as much. Details: nvapi_hooks.cpp ProcessReflexMarkerFpsLimiter.

---
## v0.12.455
- [hooks] **Reflex FPS limiter failsafe: less FPS impact** - The failsafe that breaks out of the PRESENT_START sync spin now triggers after 1 frame time instead of 2, so when it fires we spend less time in the busy-wait and FPS is not lowered as much. Details: nvapi_hooks.cpp ProcessReflexMarkerFpsLimiter.

---
## v0.12.454
- [hooks] **PCLStats ETW and Vulkan latency marker: temporarily disabled** - PCLStats ETW handling in `EventWriteTransfer_Detour` and Vulkan `vkSetLatencyMarkerNV_Detour` interception are temporarily disabled (early return to original / forward to real). Hooks remain installed; behavior is pass-through until re-enabled. Vulkan loader: minor comment and line-wrap formatting. Details: pclstats_etw_hooks.cpp, vulkan_loader_hooks.cpp.

---
## v0.12.453
- [bugfix] [hooks] **FPS limiter for Vulkan** - Fixed the FPS limiter so it works correctly with Vulkan games. Vulkan present/marker path now respects the limiter and applies the same pacing logic as DXGI/Reflex.

---
## v0.12.452
- [cleanup] [ui] [settings] **FPS limiter preset: use enum in code** - The FPS limiter preset is now handled as `FpsLimiterPreset` in code instead of raw `int`. `ComboSettingEnum` gained `GetEnumValue()` and `SetValue(EnumType)` so the main tab and settings use type-safe comparisons and apply logic; storage and config remain int. Details: settings_wrapper.hpp ComboSettingEnum; main_new_tab.cpp preset/new_preset/fps_limiter_preset as enum; main_tab_settings.cpp LoadSettings ApplyNativeReflexPreset(preset).

---
## v0.12.451
- [hooks] **Reverted changes** - Reverted the Reflex marker deduplication and related changes from v0.12.450.

---
## v0.12.446
- [ui] [hooks] **Vulkan: reflex_marker_vk_nvll call counts by marker type** - The Vulkan tab Debug section now shows the number of NvLL_VK_SetLatencyMarker (reflex_marker_vk_nvll) calls per marker type in a collapsible "reflex_marker_vk_nvll by marker type" block. Counts are shown for SIMULATION_START, SIMULATION_END, RENDERSUBMIT_START/END, PRESENT_START/END, INPUT_SAMPLE, TRIGGER_FLASH, and PC_LATENCY_PING. Only types with non-zero counts are listed. Details: nvlowlatencyvk_hooks per-marker-type atomics and GetNvLowLatencyVkMarkerCountsByType / GetNvLowLatencyVkMarkerTypeName; vulkan_tab.cpp Debug collapsible.

---
## v0.12.445
- [hooks] [bugfix] **Reflex markers: early return when FPS limiter off** - When the FPS limiter is disabled, `ProcessReflexMarkerFpsLimiter` now forwards the latency marker to the driver immediately and skips buffer recording, thread tracking, and PRESENT_START delay logic. Reflex low-latency continues to work with the driver when the limiter is off, and we avoid unnecessary work. Cyclic buffer and delay logic run only when the limiter is in use; duplicate `GetChosenFpsLimiter` calls and dead commented code removed. Details: nvapi_hooks.cpp ProcessReflexMarkerFpsLimiter.

---
## v0.12.444
- [hooks] [cleanup] **NGX: hook only Init_with_ProjectID; remove name_alt** - NVSDK_NGX_*_Init_with_ProjectID and NVSDK_NGX_*_Init_ProjectID are different ABIs. We now hook only the SDK export name Init_with_ProjectID (no fallback to Init_ProjectID). Removed the name_alt field from NGXHookEntry and the GetProcAddress fallback. NGX hook table uses designated initializers (.name, .detour, .original). Details: ngx_hooks.cpp NGXHookEntry, kNGXHooks, InstallNGXHooks; docs/ngx_hooks_signature_audit.md.

---
## v0.12.443
- [ui] **FPS limiter preset: warnings for native pacing and max queued=1** - When "Low-latency (native frame pacing)" is selected, a warning suggests it may offer poor frame pacing and to consider Reflex markers (max queued 1, 2, or 3). When "Low-latency (Reflex markers, max queued=1)" is selected, a warning suggests it may reduce FPS and to consider Balanced or Stability. Details: main_new_tab.cpp FPS limiter preset block.

## v0.12.442
- [ui] [settings] **FPS limiter preset: combo order by max queued** - The native Reflex FPS limiter preset combo is reordered so presets follow "Low-latency (native pacing)" then Reflex markers by max queued frames (1, 2, 3), then pace generated options, then Custom. Stored value 0–6 is unchanged; existing configs may refer to a different preset after this change. Details: FpsLimiterPreset in globals.hpp.
- [new feature] [hooks] [ui] **Vulkan: optional extension injection (Reflex / low latency)** - Added a Vulkan tab checkbox "Inject Vulkan extensions (Reflex / low latency)" to add VK_KHR_present_id, VK_KHR_timeline_semaphore, and VK_NV_low_latency2 in vkCreateDevice when the application did not request them. When enabled and vulkan-1 loader hooks are active, each missing extension is appended. The UI shows a warning if VK_NV_low_latency or VK_NV_low_latency2 is already enabled by the application. Details: main_tab_settings vulkan_inject_extensions_enabled (default off); vulkan_loader_hooks.cpp HasExtension, vkCreateDevice_Detour inject path (all three extensions); vulkan_tab.cpp checkbox and warning.

---
## v0.12.441
- [cleanup] [compatibility] **Vulkan-1 proxy: full proxy from official ABI (734 APIs)** - The vulkan-1.dll proxy is now generated from the Khronos Vulkan headers and covers **734 Vulkan entry points** (vulkan_core.h + vulkan_win32.h). Each stub uses the correct ABI (real types, VKAPI_CALL), includes Windows.h before Win32 types so HANDLE/PFN resolve, and forwards to the system vulkan-1.dll. Array parameters (e.g. blendConstants[4]) are forwarded by name correctly. Regenerate with `python scripts/gen_vulkan_proxy_from_abi.py --win32 --update-exports-def src/addons/display_commander/proxy_dll/exports.def` after header updates. Details: vulkan-1_proxy.cpp, vulkan_proxy_abi.hpp, exports.def, scripts/gen_vulkan_proxy_abi.py, scripts/gen_vulkan_proxy_from_abi.py, docs/vulkan_proxy_audit_plan.md.

---
## v0.12.440
- [bugfix] [compatibility] **Vulkan-1 proxy: return types aligned with official API** - The vulkan-1.dll proxy had 45 return-type mismatches versus the Khronos Vulkan headers. All are fixed: functions that return VkResult (e.g. vkFreeDescriptorSets, vkResetEvent, vkSetEvent, vkUnmapMemory2) now return int; vkGetInstanceProcAddr and vkGetDeviceProcAddr return LPVOID so function pointers are not truncated on 64-bit; all void-returning query/update functions (vkGet* memory/device/physical device, vkUpdateDescriptorSets, vkResetQueryPool, etc.) now return void. Ensures correct ABI and prevents callers from misreading return values. Details: vulkan-1_proxy.cpp.
- [cleanup] **Vulkan proxy: doc comparison scripts and audit plan** - Added scripts to compare the vulkan-1 proxy against official Khronos headers and to extract the API list from headers. `scripts/compare_vulkan_proxy_to_doc.py` reports missing/extra APIs, parameter count and return type mismatches. `scripts/extract_vulkan_api_from_headers.py` generates `scripts/specs/vulkan-1_official_api_list.txt`. `docs/vulkan_proxy_audit_plan.md` describes the audit process; `docs/vulkan_proxy_vs_doc_report.txt` is the latest comparison output. Details: no spec file used for comparison; doc is vulkan_core.h + vulkan_win32.h.

---
## v0.12.439
- [bugfix] **PCLStats for injected reflex: initialize when setting is on** - With "Inject Reflex" and "PCL stats for injected reflex" enabled, PCLStats was never initialized (tooltip showed "PCLStats initialized: no" even though PCLSTATS_MARKER was called). Initialization now uses only the "PCL stats for injected reflex" setting instead of the full PCLStatsReportingAllowed() check, so the ETW provider is registered and reporting works. Details: reflex_provider.cpp EnsurePCLStatsInitialized() condition.

---
## v0.12.438
- [hooks] **Vulkan loader: hook from exports only, no vkGetDeviceProcAddr** - Vulkan loader hooks are now installed by hooking vulkan-1.dll exports directly: vkGetInstanceProcAddr, vkCreateDevice, vkCreateSwapchainKHR, vkQueuePresentKHR, vkBeginCommandBuffer, vkSetLatencyMarkerNV. We no longer hook or use vkGetDeviceProcAddr to intercept device procs; all targets come from GetProcAddress(module, name). Missing exports (e.g. vkSetLatencyMarkerNV on some loaders) are skipped so hooking is correct and verifiable. Details: vulkan_loader_hooks.cpp kVulkanLoaderHooks extended to 6 entries; vkGetDeviceProcAddr_Detour removed; install loop uses GetProcAddress + CreateAndEnableHook, skips null; RollbackVulkanLoaderHooks() iterates all entries.
- [removal] [hooks] **Vulkan: remove Reflex injection, keep loader hooks for logging/stats only** - Removed all Vulkan Reflex injection to reduce crash risk (e.g. NVSDK_NGX_VULKAN_Shutdown in RDR2). We no longer add VK_NV_low_latency2 extensions in vkCreateDevice, do not add VkSwapchainLatencyCreateInfoNV in vkCreateSwapchainKHR, and do not inject present ID, markers, or vkLatencySleepNV in vkQueuePresentKHR or vkBeginCommandBuffer. Vulkan loader hooks (vkGetInstanceProcAddr, vkGetDeviceProcAddr, vkCreateDevice, vkSetLatencyMarkerNV, vkQueuePresentKHR, vkCreateSwapchainKHR, vkBeginCommandBuffer) remain installed for logging, call counts, extension capture, and FPS limiter only. VulkanInjectedReflexDebugState fields are kept for UI compatibility but are always zero/false. Details: vulkan_loader_hooks.cpp remove append_extensions, ResolveInjectedReflexProcs, swapchain latency and semaphore creation, inject blocks in vkQueuePresentKHR and vkBeginCommandBuffer; vulkan_loader_hooks.hpp comment updates.

---
## v0.12.437
- [ui] [settings] **Brightness/AutoHDR: split into two checkboxes** - The single "Enable Brightness, AutoHDR and ReShade paths" checkbox is now two: "Add DC Shaders/Textures to ReShade paths" (controls adding/removing DC's folder from ReShade's EffectSearchPaths and TextureSearchPaths) and "Load DC's shaders (Brightness, AutoHDR)" (controls whether Brightness, AutoHDR and related effects are applied). You can add paths without enabling DC effects, or enable DC effects with paths added elsewhere. Details: main_tab_settings add_dc_to_reshade_shader_paths; main_entry.cpp OverrideReShadeSettings_AddDisplayCommanderPaths/OverrideReShadeSettings use add_dc_to_reshade_shader_paths; main_new_tab.cpp two checkboxes with separate tooltips.

---
## v0.12.436
- [cleanup] **display_settings_hooks moved to hooks/system/** - display_settings_hooks.cpp and .hpp are now under `hooks/system/` with the other system-level hooks. All consumer includes and docs updated.

## v0.12.435
- [cleanup] **System hooks moved to hooks/system/** - sleep_hooks, timeslowdown_hooks, rand_hooks, debug_output_hooks, and process_exit_hooks (MinHook detours) are now under `hooks/system/`. All consumer includes and docs updated.

## v0.12.434
- [cleanup] **api_hooks, window_proc_hooks, dpi_hooks moved to hooks/windows_hooks/** - Windows API hooks (focus/foreground), WindowProc hooks, and DPI hooks are now under `hooks/windows_hooks/` alongside windows_message_hooks. All consumer includes and docs updated.

## v0.12.433
- [cleanup] **Input activity stats moved to hooks/input/** - input_activity_stats.cpp and input_activity_stats.hpp are now under `hooks/input/` alongside the other input-related hooks. All consumer includes and docs updated.

## v0.12.432
- [cleanup] **Input and HID hooks moved to hooks/input/** - XInput, DirectInput, Windows.Gaming.Input, DualSense, Game Input, and HID (install, additional, suppression, statistics) hook sources are now under `hooks/input/` for clearer structure. All consumer includes and docs updated.

## v0.12.431
- [cleanup] **DXGI factory wrapper moved to hooks/dxgi/** - dxgi_factory_wrapper.cpp and dxgi_factory_wrapper.hpp are now under `hooks/dxgi/` alongside dxgi_present_hooks for consistency. All consumer includes and docs updated.

## v0.12.430
- [cleanup] **OpenGL hooks moved to hooks/opengl/** - OpenGL (WGL) hook sources (opengl_hooks.cpp, opengl_hooks.hpp) are now under `hooks/opengl/` for consistency with `hooks/dxgi/`, `hooks/nvidia/`, `hooks/vulkan/`, etc. All consumer includes and docs updated.

## v0.12.429
- [cleanup] **NVIDIA-related hooks moved to hooks/nvidia/** - NGX, NVAPI, Streamline, and PCLStats ETW hook sources (ngx_hooks, nvapi_hooks, streamline_hooks, pclstats_etw_hooks) are now under `hooks/nvidia/` for clearer structure alongside `hooks/dxgi/`, `hooks/vulkan/`, etc. All consumer includes and docs updated. Details: docs-private/feature_nvidia_hooks_folder.md.

## v0.12.428
- [ui] [settings] **Brightness / Auto HDR section on by default** - The Brightness and Auto HDR subsection (including adding Display Commander's Shaders/Textures to ReShade's EffectSearchPaths and TextureSearchPaths) now defaults to enabled for new configs. The setting uses a new config key (`brightness_autohdr_section_enabled`) so existing users keep their current choice. Details: main_tab_settings.cpp brightness_autohdr_section_enabled (default true, key brightness_autohdr_section_enabled).

## v0.12.427
- [bugfix] **x86 (32-bit) build fixed** - The 32-bit addon build was failing in CI (Build Debug x86, Build x86) because MSVC does not allow multiple `/arch` options on the same compilation. The addon now uses a single architecture flag: `/arch:SSE2` for 32-bit and `/arch:AVX2` for 64-bit. Details: CMakeLists.txt DC_MSVC_ARCH set from CMAKE_SIZEOF_VOID_P.
- [hooks] [bugfix] **NGX Init/Init_Ext hook signatures aligned with DLL** - NGX initialization hooks were disabled due to crashes caused by signature mismatch: the addon used the SDK "App" interface (5-param Init with FeatureCommonInfo, Init_Ext with FeatureCommonInfo + void*) while the NGX DLL exports the "Core" interface (4-param Init, 5-param Init_Ext with InSDKVersion + const NVSDK_NGX_Parameter*). Typedefs and detours for NVSDK_NGX_D3D12/11_Init and NVSDK_NGX_D3D12/11_Init_Ext were updated to match the DLL; Init_ProjectID hook now tries NVSDK_NGX_*_Init_with_ProjectID then Init_ProjectID. NGX Init, Shutdown1, CreateFeature, ReleaseFeature, and EvaluateFeature hooks are re-enabled. Details: docs/ngx_hooks_signature_audit.md; ngx_hooks.cpp typedefs, detours, and InstallNGXHooks.
- [cleanup] **NGX hooks: table-driven install** - NGX hook installation now uses a single table of triples (name, optional alternate name, detour, original) and a for-loop, matching the Vulkan loader hooks pattern. Init_ProjectID uses name_alt for the fallback symbol. Adding a new NGX hook is a single table entry. Details: ngx_hooks.cpp NGXHookEntry, kNGXHooks, kNGXHookCount, InstallNGXHooks loop.

## v0.12.426
- [new feature] [hooks] [ui] **Vulkan injected Reflex (VK_NV_low_latency2)** - Added optional injection of NVIDIA Reflex for Vulkan games that do not use native Reflex (NvLowLatencyVk.dll). When "Enable injected Reflex for Vulkan" is on in the Vulkan tab (default off), the addon appends VK_NV_low_latency2 extensions in vkCreateDevice, adds swapchain latency mode in vkCreateSwapchainKHR, injects present ID and latency markers in vkQueuePresentKHR and vkBeginCommandBuffer, and calls vkLatencySleepNV with a timeline semaphore to reduce input latency. Injection is skipped when NvLowLatencyVk.dll is loaded. A new "Injected Reflex (debug)" section in the Vulkan tab shows metrics: setting/hooks/NvLL status, injecting flag, present ID, markers injected, sleep calls, swapchain latency creates, device/swapchain/semaphore and procs resolved. Details: spec in spec_vulkan_injected_reflex.md; main_tab_settings vulkan_injected_reflex_enabled (default false); vulkan_loader_hooks.cpp vkCreateSwapchainKHR/vkBeginCommandBuffer detours and vkQueuePresentKHR injection path; vulkan_loader_hooks.hpp VulkanInjectedReflexDebugState, GetVulkanInjectedReflexDebugState; vulkan_tab.cpp checkbox and debug header.

## v0.12.425
- [new feature] [hooks] **Vulkan FPS limiter via vkQueuePresentKHR** - When Vulkan loader hooks are enabled, the addon now intercepts `vkQueuePresentKHR` (when the game looks it up via `vkGetDeviceProcAddr`) and runs the same FPS limiter flow as the DXGI Present detour: ChooseFpsLimiter, OnPresentFlags2, RecordNativeFrameTime, RecordFrameTime, then call the real present, then HandlePresentAfter. Vulkan games without Reflex markers can use the FPS limiter from this present path. A new FPS limiter call site `vk_queue_present_khr` was added; it is preferred over DXGI/ReShade when active (after Reflex paths). Details: vulkan_loader_hooks.cpp vkQueuePresentKHR_Detour and vkGetDeviceProcAddr interception; globals.hpp/cpp FpsLimiterCallSite::vk_queue_present_khr, priority order, FpsLimiterSiteName, GetChosenFrameTimeLocation.

## v0.12.424
- [hooks] **Vulkan: hook vkCreateDevice export directly** - vkCreateDevice is now hooked on the vulkan-1.dll export as well as via vkGetInstanceProcAddr. Games that resolve vkCreateDevice with GetProcAddress(module, "vkCreateDevice") instead of vkGetInstanceProcAddr(instance, "vkCreateDevice") will now be intercepted, so call counts and Reflex extension injection work for both code paths. Details: vulkan_loader_hooks.cpp kVulkanLoaderHooks + vkCreateDevice entry; vkGetInstanceProcAddr still returns detour for "vkCreateDevice".
- [settings] [hooks] **Vulkan loader hooks enabled by default** - The "Enable vulkan-1 loader hooks" setting now defaults to true so Vulkan loader hooks install automatically for Vulkan games. Users who previously saw "VulkanLoader: hooks disabled by setting" with no config change will now get hooks enabled by default. Details: main_tab_settings.cpp vulkan_vk_loader_hooks_enabled default true.
- [new feature] [compatibility] **vulkan-1.dll proxy** - Display Commander can be used as a vulkan-1.dll proxy (rename/copy the addon DLL to vulkan-1.dll in the game directory). All Vulkan loader exports (262 functions from Wine’s vulkan-1.spec) are forwarded to the real system vulkan-1.dll. Enables loading the addon into Vulkan games the same way as with d3d9, d3d11, or dinput8. Proxy exports and C++ stub are generated by `scripts/gen_proxy_from_spec.py` from `scripts/specs/vulkan-1.spec`. Details: proxy_dll/vulkan-1_proxy.cpp, exports.def vulkan-1 block; main_entry.cpp proxy_dlls vulkan-1 entry; gen_proxy_from_spec.py vulkan-1 loader and return-type handling.

## v0.12.423
- [cleanup] **Vulkan loader hooks: rename wrappers to _Detour** - In vulkan_loader_hooks.cpp, `vkCreateDevice_Wrapper` and `VkSetLatencyMarkerNV_Wrapper` are renamed to `vkCreateDevice_Detour` and `vkSetLatencyMarkerNV_Detour` so naming matches other hook files (e.g. api_hooks.cpp). Log and comment wording updated from "wrapper" to "detour". Behavior unchanged. Details: vulkan_loader_hooks.cpp.
- [cleanup] **Vulkan loader hooks: table-driven install** - Vulkan loader hook installation now uses a single loop over a `kVulkanLoaderHooks` table (name, detour, original) and `CreateAndEnableHookFromModule`, with `RollbackVulkanLoaderHooks` on failure. Same pattern as other hook installers; adding a new Vulkan loader hook is a single table entry. Details: vulkan_loader_hooks.cpp VulkanLoaderHookEntry, InstallVulkanLoaderHooksImpl.
- [cleanup] **Vulkan loader: simplify detours, remove dummies** - Vulkan loader detours now simply return error or null when the original function is not available; all dummy implementations (Dummy_vkSetLatencySleepModeNV, Dummy_vkLatencySleepNV, Dummy_vkSetLatencyMarkerNV, Dummy_vkGetLatencyTimingsNV) and `ReturnDummyIfNull` / `GetVulkanLoaderDummyCallCounts` are removed. The Vulkan tab no longer shows "Dummy procs (loader returned null)". Details: vulkan_loader_hooks.cpp, vulkan_loader_hooks.hpp, vulkan_tab.cpp.
- [ui] **Vulkan tab: reason when no extension data** - When the "Enabled extensions" list is empty, the Vulkan tab now shows a specific reason: enable vulkan-1 loader hooks, vkCreateDevice has not been called yet, or vkCreateDevice was called but no extensions were reported. Uses `HasVulkanCreateDeviceBeenCalled()`. Details: vulkan_tab.cpp; vulkan_loader_hooks g_vkCreateDevice_detour_ever_called.
- [ui] **Vulkan tab: call counts per loader function** - The Vulkan tab Debug section now shows call counts for each Vulkan loader detour: vkGetInstanceProcAddr, vkGetDeviceProcAddr, vkCreateDevice, and vkSetLatencyMarkerNV. Helps see how often the game uses these paths. Details: GetVulkanLoaderCallCounts; vulkan_loader_hooks.cpp g_calls_*; vulkan_tab.cpp.
- [new feature] [hooks] **Vulkan loader hook suppression** - Vulkan loader hooks (vkGetInstanceProcAddr, vkGetDeviceProcAddr on vulkan-1.dll) can be suppressed like other hook types. When suppressed, the addon does not install these hooks. Use Debug → Hooks and enable "Suppressed" for "Vulkan Loader", or set `VulkanLoaderHooks = true` under `[DisplayCommander.HookSuppression]` in DisplayCommander.toml. Takes effect on next vulkan-1.dll load or when the loader is already loaded and you enable the Vulkan checkbox. Details: HookType::VULKAN_LOADER; suppress_vulkan_loader_hooks / vulkan_loader_hooks_installed; InstallVulkanLoaderHooksImpl checks ShouldSuppressHook and calls MarkHookInstalled on success.
- [ui] [removal] **Vulkan: always append Reflex extensions, remove checkbox** - Reflex extensions (VK_NV_low_latency2, VK_KHR_present_id, VK_KHR_timeline_semaphore) are now always appended in vkCreateDevice when vulkan-1 loader hooks are active; the "Append Reflex extensions in vkCreateDevice" checkbox is removed from the Vulkan tab. Simplifies the UI; behavior is the same as previously with the option enabled. Details: vulkan_loader_hooks.cpp append_extensions = true; main_tab_settings remove vulkan_append_reflex_extensions; vulkan_tab.cpp remove checkbox.

## v0.12.422
- [new feature] **dinput8.dll proxy** - Display Commander can be used as a dinput8.dll proxy (rename/copy the addon DLL to dinput8.dll in the game directory). All DirectInput8 exports (DirectInput8Create, DllCanUnloadNow, DllGetClassObject, DllRegisterServer, DllUnregisterServer) are forwarded to the real system dinput8.dll. Exports are generated from Wine’s dinput8.spec; the spec parser now supports `-private` in @ stdcall lines. Details: proxy_dll/dinput8_proxy.cpp, dinput8_proxy_init.hpp; exports.def; scripts/specs/dinput8.spec; gen_proxy_from_spec.py -private support.

## v0.12.421
- [new feature] **PresentMon ETW tracing re-enabled** - PresentMon ETW tracing is enabled again. Enable "Enable PresentMon ETW Tracing" in the Advanced tab; the continuous monitoring thread starts the worker after a 5s delay (start/creation does not run from the UI or DllMain). Details: presentmon_manager.hpp kPresentMonEnabled = true.

## v0.12.420
- [new feature] **Stack trace: set symbol search path and warn if PDB missing** - Before each stack trace, the addon sets DbgHelp’s symbol search path to include the addon directory (and any existing path) so Display Commander’s PDB can be found. If the addon’s `.pdb` file is not present at the expected path, a warning is logged: "Display Commander debug symbols ('...') not found, stack trace may be inaccurate." This makes crash and exit logs more informative when symbols are missing. Details: dbghelp_loader SymSetSearchPathW/SymGetSearchPathW; stack_trace.cpp sets path and checks PDB before each GenerateStackTrace.

## v0.12.419
- [bugfix] **No HWND_NOTOPMOST or window style changes when Window mode is No changes** - When Main tab window mode is "No changes", the addon no longer forces the game window to non–always-on-top (HWND_NOTOPMOST) in `SetWindowPos`, and no longer modifies window styles in the `SetWindowLong*` detours. Previously we could still override `hWndInsertAfter` to HWND_NOTOPMOST and call `ModifyWindowStyle` when the swapchain window was targeted. Now all of these detours check `window_mode != kNoChanges` before applying any change, so the game window is left fully unchanged. Details: api_hooks.cpp SetWindowPos_Detour and SetWindowLongPtrW, SetWindowLongA, SetWindowLongW, SetWindowLongPtrA_Detour.

## v0.12.418
- [cleanup] **DXGI/D3D11/D3D12 hook installers moved to dxgi_hooks** - The functions that install DXGI factory and D3D11/D3D12 device creation hooks (`InstallDxgiFactoryHooks`, `InstallD3D11DeviceHooks`, `InstallD3D12DeviceHooks`) are now implemented in `hooks/dxgi/dxgi_hooks.cpp` with declarations in `hooks/dxgi/dxgi_hooks.hpp`. Behavior is unchanged; this is a code-organization refactor to group DXGI-related hook installation in one place. Details: api_hooks.hpp includes dxgi/dxgi_hooks.hpp; loadlibrary_hooks and dxgi_proxy still call the same functions.

## v0.12.417
- [bugfix] **Window style: skip when No changes mode** - When Main tab window mode is set to "No changes", the addon no longer modifies the game window’s style (caption, frame, topmost, etc.). Previously, `ModifyWindowStyle` could still strip styles even in that mode. Now it returns immediately when `WindowMode::kNoChanges` is selected, so the game window is left unchanged. Details: general_utils.hpp `ModifyWindowStyle` early return.

## v0.12.416
- [new feature] [hooks] **D3D9 hook suppression** - D3D9 hooks (Direct3DCreate9/CreateDeviceEx and present) can be suppressed like other hook types. When suppressed, Display Commander does not install hooks on d3d9.dll. Use Debug → Hooks and enable "Suppressed" for "D3D9", or set `D3D9Hooks = true` under `[DisplayCommander.HookSuppression]` in DisplayCommander.toml. Takes effect on next game start. Details: HookType::D3D9; suppress_d3d9_hooks / d3d9_hooks_installed in hook_suppression_settings; InstallDX9Hooks checks ShouldSuppressHook(HookType::D3D9) and calls MarkHookInstalled on success.

## v0.12.415
- [cleanup] **PresentMon: start worker only from continuous monitoring thread** - The PresentMon ETW worker is no longer started from the UI thread (Main tab "click to enable" or Advanced tab checkbox). Enabling the setting only saves the option; the continuous monitoring thread starts the worker on its next loop. This avoids starting the worker from the overlay/render thread or, when LoadFromDllMain=1, from DllMain. Stopping still runs from the UI when the user disables the option. Details: main_new_tab.cpp, advanced_tab.cpp remove CreateAndStartPresentMon() on enable; continuous_monitoring.cpp calls CreateAndStartPresentMon when enabled and not running.
- [cleanup] **PresentMon: 5s delay after continuous monitoring starts** - The continuous monitoring thread now waits 5 seconds after it starts before starting the PresentMon worker (when the setting is enabled). This defers ETW/thread creation until after early process and DllMain-related activity has settled. Details: continuous_monitoring.cpp kPresentMonStartDelaySec, elapsed_ns check.
- [ui] [settings] **Brightness / Auto HDR section off by default** - The Brightness and Auto HDR subsection on the Main tab is now disabled by default for new configs. The setting uses a new config key so existing users keep their current choice; new installs see the section collapsed until they enable it. Details: main_tab_settings.cpp brightness_autohdr_section_enabled (default false, key brightness_autohdr_section_enabled_doff).

## v0.12.414
- [compatibility] [hooks] **Prevent D3D11 hooking when ReFramework is detected** - When the ReFramework plugin (e.g. for Monster Hunter Rise, other REF games) is present, Display Commander no longer installs its D3D11 device hooks on d3d11.dll. This avoids conflicts and instability when both mods hook the same API. A log line is written when hooks are skipped. Details: loadlibrary_hooks.cpp OnModuleLoaded d3d11.dll branch checks HasReframeworkPluginModule() before InstallD3D11DeviceHooks.

## v0.12.413
- [new feature] [hooks] **Override game’s exception handler** - The AddVectoredExceptionHandler detour now registers the addon’s own vectored exception handler so Display Commander’s crash reporting runs even when the game registers its own. Process exit hooks use Initialize/Shutdown. Details: process_exit_hooks.hpp; api_hooks.cpp.

## v0.12.412
- [cleanup] **Vulkan NVLL: use shared Reflex-marker FPS limiter** - The NvLowLatencyVk (reflex_marker_vk_nvll) path now uses the same Reflex-marker FPS limiter as the NVAPI path. Vulkan games that use NvLowLatencyVk.dll SetLatencyMarker get centralized handling via `ProcessReflexMarkerFpsLimiter`: FPS limiter choice, max-queued-frames throttling, OnPresentFlags2, HandlePresentAfter, and latency buffer recording. `NotifyGameSetLatencyMarkerCall` is now invoked for Vulkan NVLL as well, so PCLStats / "Inject Reflex" visibility is consistent with native Reflex. Details: ProcessReflexMarkerFpsLimiter declared in globals.hpp (int return, std::function<int()> callback); nvlowlatencyvk_hooks.cpp delegates to it; NVAPI and Vulkan share one implementation.

## v0.12.411
- [cleanup] **NVAPI SetLatencyMarker refactor** - Reflex marker handling is centralized in `ProcessReflexMarkerFpsLimiter`; the detour now delegates to it with a callback. The callback type was changed from a function pointer to `std::function<NvAPI_Status()>` so a capturing lambda can be passed. Details: nvapi_hooks.cpp (ProcessReflexMarkerFpsLimiter, NvAPI_D3D_SetLatencyMarker_Detour).

## v0.12.410
- [bugfix] **Reflex FPS limiter: max queued frames only when limiter active** - The `reflex_fps_limiter_max_queued_frames` wait (throttling until the previous frame's SIMULATION_START is after PRESENT_START) now runs only when the Reflex-marker FPS limiter is the active limiter. Previously it could run for every marker even when another FPS limiter was in use, which was incorrect. Details: nvapi_hooks.cpp — block moved inside `use_fps_limiter` and PRESENT_END branch.

## v0.12.409
- [bugfix] **Reflex markers: fix double-send and missing sends** - Fixed bugs where Reflex latency markers were sometimes sent twice (e.g. from both DXGI Present and NVAPI SetLatencyMarker paths), causing frame generation (FG) to repeatedly turn on and off, and in other cases were not sent when they should have been. The addon now coordinates marker injection so markers are sent exactly once and reliably. Details: reflex marker injection / PCLStats and NVAPI SetLatencyMarker coordination.

## v0.12.408
- [removal] **PresentMon feature removed** - PresentMon ETW tracing and related UI (flip state, debug info, Advanced tab option) are disabled. The feature is gated behind `kPresentMonEnabled` (set to false in presentmon_manager.hpp). Details: presentmon_manager.hpp kPresentMonEnabled = false; all PresentMon UI and logic already guarded by this flag.

## v0.12.407
- [new feature] [ui] **Performance overlay: FPS limiter source** - Added an optional line in the performance overlay that shows which path is currently applying the FPS limiter (e.g. reflex_marker, dxgi_swapchain). Enable via the new "FPS limiter src" checkbox under Main tab → overlay controls (CPU / limiter section). Same value as "(src: xxx)" in the Main tab FPS limiter section. Details: show_fps_limiter_src in main_tab_settings; DrawPerformanceOverlayContent uses GetChosenFpsLimiterSiteName().

## v0.12.406
- [new feature] [hooks] **AddVectoredExceptionHandler detour** - The addon hooks `AddVectoredExceptionHandler` so the game cannot override Display Commander’s crash-reporting vectored exception handler. Our handler is registered via `AddVectoredExceptionHandler_Direct` (real API), and the detour forwards game registrations to the real API while keeping our handler in place. Details: api_hooks (AddVectoredExceptionHandler_Detour, AddVectoredExceptionHandler_Direct); process_exit_hooks uses _Direct for registration.

## v0.12.405
- [settings] [ui] **FPS limiter preset: enum and default change** - The FPS limiter preset (when the game has native Reflex) is now a typed enum `FpsLimiterPreset` in code. "Pace real frames Low-latency (Use native frame pacing)" is **slot 0** and the **default** for new configs; the combo order and default in main tab settings updated accordingly. Stored config value is unchanged (0–6); existing configs are not migrated, so a previously saved preset index may refer to a different preset after this release.
- [bugfix] **FPS limiter preset: Low-latency (native frame pacing) fixed** - The "Pace real frames Low-latency (Use native frame pacing)" preset now correctly does not use the Reflex Latency Markers as FPS limiter (`use_reflex_markers_as_fps_limiter` is set off); it uses native frame pacing as intended. Details: ApplyNativeReflexPreset (FpsLimiterPreset::kLowLatencyNativePacing).

## v0.12.404
- [ui] **Tooltips: default max width (SetTooltipEx)** - All UI tooltips now use `SetTooltipEx` with a default max width (800px), so long tooltips wrap and are easier to read instead of stretching across the screen. Details: migrated ~673 `SetTooltip` calls to `SetTooltipEx` across 21 files.
- [cleanup] **Window message rate logs: throttled** - When the window receives very high message rates, the debug dump and threshold messages from `CheckMessageRateAndLogIfHigh` are now throttled (LogErrorThrottled with 40 ms) so the log is not flooded. Details: window_proc_hooks.cpp.
- [new feature] [ui] [hooks] **Debug tab: Hooks sub-tab** - Added debug menu: Debug tab now has a **Hooks** sub-tab listing all hook types with **Suppressed** and **Installed** per line, and a **checkbox** to turn suppression on/off for each hook (saved to [DisplayCommander.HookSuppression]; takes effect on next hook install, e.g. game restart).
- [ui] **WGI suppression: networking warning** - Advanced tab "Enable Windows Gaming Input suppression globally" now shows a warning on the same line: suppressing Windows Gaming Input may break networking in some games. Tooltip updated with the same warning.

## v0.12.403
- **OnModuleLoaded log: ProductName and Version** - The [OnModuleLoaded] log line now includes the module’s version resource ProductName and Version (e.g. " - Display Commander 0.12.403.0" or " - NVIDIA DLSS 3.7.0.0") when available, making it easier to identify loaded DLLs from the log. Details: GetDLLProductNameUtf8 in general_utils; loadlibrary_hooks.cpp OnModuleLoaded uses GetModuleFileNameW then GetDLLProductNameUtf8 and GetDLLVersionString.

## v0.12.402
- **DirectInput hooks disabled by default** - DirectInput and DirectInput8 hooks are now off by default. New installs and users who have not changed the setting will no longer have these hooks active, reducing risk of input or compatibility issues. You can enable them in Experimental (Suppress DirectInput Hooks — uncheck to enable) or in Hook Stats if you need DirectInput device tracking or debugging. Details: suppress_dinput_hooks / suppress_dinput8_hooks default true in experimental_tab_settings, hook_suppression_settings, and s_suppress_dinput_hooks in globals.

## v0.12.401
- **Version bump** - Bump to 0.12.401 after revert of 0.12.399 / 0.12.400.

## v0.12.398
- **PCLStats / Inject Reflex: hide when game uses native Reflex** - When the game is actively calling NvAPI SetLatencyMarker (native Reflex), the addon no longer offers or shows "Inject Reflex" / PCLStats injection. PCLStatsReportingAllowed() returns false if the game has called SetLatencyMarker in the last second, so the Inject Reflex option and related UI are hidden when native Reflex is detected. Details: pclstats_etw_hooks (NotifyGameSetLatencyMarkerCall, g_last_game_set_latency_marker_ns); nvapi_hooks.cpp (notify from detour); PCLStatsReportingAllowed() checks recent game marker time.

## v0.12.397
- **ReShade addon mode: global version and upgrade button** - When Display Commander runs as an addon (ReShade loaded the game first), the ReShade section in Updates now always shows the **Global ReShade version** (or "(none)" if no global install), and the same **Version to download** combo plus **Download** button used to upgrade the global ReShade folder. You can see which version is installed globally and download a different version without switching to proxy mode. Details: main_new_tab.cpp DrawUpdatesReshadeHeader (!g_hooked_before_reshade branch).

## v0.12.396
- **Replace with global ReShade after game closes** - When Display Commander runs as an addon (ReShade loaded the game first), the ReShade section no longer shows "Reshade updates not possible unless running DC as dll proxy." Instead you see: (1) **ReShade loaded as: &lt;dll&gt; (&lt;version&gt;)** (e.g. dxgi.dll (5.12.2)), showing the current loaded ReShade version, and (2) a **Replace with global after game closes** button. Clicking the button starts a background .cmd script immediately (no setting is saved). The script waits for the game process to exit, then copies the global ReShade DLL to the target path in a loop until successful. Details: utils/reshade_replace_after_exit.hpp/cpp (GetReshadeLoadedModulePath, StartReplaceWithGlobalAfterExitScript); main_new_tab.cpp (ReShade header when !g_hooked_before_reshade, version via GetDLLVersionString).
- **Update status above Updates** - Above the Updates section you now see whether a newer debug build is available ("New version available on GitHub") or "Display Commander: using latest". The check runs once when you open the addon; if it fails, nothing is shown.
- **Version check uses the release page only** - When checking for a newer Display Commander, the addon only opens the public latest-debug release page and reads the version from it. No extra API calls or downloads; the Download button still works when you click it.
- **"Use global version" and simplified download** - A single **"Use global version"** checkbox (off by default) replaces the old version selector. When off, Display Commander loads from the game folder if present, otherwise from the global folder. When on, it always loads from the global folder. One **"Download latest version"** button installs the latest build to the global Display Commander folder.

## v0.12.395
- **FPS limiter preset label and Reflex settings visibility** - The OnPresent FPS limiter preset is renamed from "Native Reflex FPS preset" to "FPS limiter preset" in the UI and comments. The Reflex control (Low latency / Low latency + boost / Off / Game Defaults) is now always shown when the OnPresent sync FPS limiter section is visible, so it is no longer hidden when using the FPS limiter preset with native Reflex in sync. Details: main_new_tab.cpp (DrawDisplaySettings_FpsLimiterOnPresentSync); main_tab_settings.hpp/cpp (comments).

## v0.12.394
- **Main tab: Updates section only when hooked before ReShade** - The "Updates" section (ReShade, Display Commander, Addons) on the Main tab is now shown only when Display Commander was hooked before ReShade loaded. When DC loads after ReShade, the section is hidden. Details: main_new_tab.cpp (g_hooked_before_reshade guard).

## v0.12.393
- **DualSense/HID no longer integrated in Display Commander** - HID.dll and DualSense are no longer integrated: no HID hooks, no DualSense init, and related UI is hidden.

## v0.12.392
- **Open Display Commander global folder: fix button not working** - The "Open folder" button for the Display Commander global folder (Updates section) now creates the folder if it does not exist, then opens it in Explorer using ShellExecuteW with the "open" verb. Previously it used ShellExecuteA "explore" on a path that might not exist, which could fail. Details: main_new_tab.cpp.

## v0.12.391
- **Global DC version: detailed status instead of (none)** - The Main tab "Global DC version" line now shows a specific message when no version is available: "Global folder missing" when the Display Commander app data folder does not exist, "No addon in global folder" when the folder exists but has no zzz_display_commander.addon64/.addon32, or "Version unknown" when the addon file exists but has no version resource. The tooltip path shows the global folder or addon path as appropriate. Details: main_new_tab.cpp.
- **OnModuleLoaded log: mark DC proxy modules** - When a loaded module exports GetDisplayCommanderState, the LoadLibrary hook now appends " (DC proxy)" to the [OnModuleLoaded] log line so logs clearly identify Display Commander proxy DLLs (e.g. dxgi.dll, version.dll) versus system or other DLLs. Details: loadlibrary_hooks.cpp.

## v0.12.390
- **Local Proxy DC version: only treat DLLs with GetDisplayCommanderState as DC proxy** - "Local Proxy DC version" was sometimes showing 10.0.x (e.g. 10.0.26100.1150) because we considered any loaded module whose filename matched a known proxy name (e.g. version.dll, dxgi.dll). The system version.dll from Windows has that file version and no DC export, so it was incorrectly reported. We now require the module to export `GetDisplayCommanderState` before treating it as a DC proxy; only actual Display Commander proxy DLLs have that export. Details: utils/dc_load_path.cpp (ModuleHasGetDisplayCommanderState, GetDcProxyModulePathImpl).

## v0.12.389
- **App Data folders: ensure they exist before use** - `GetDisplayCommanderAppDataFolder`, `GetDisplayCommanderReshadeRootFolder`, `GetDefaultDlssOverrideFolder`, and `GetEffectiveDefaultDlssOverrideFolder` now create their directories if missing, then return the path. Callers no longer need to create the base folders; on creation failure an empty path is returned. Details: utils/general_utils.cpp.

## v0.12.388
- **Game default overrides: ContinueRendering enabled for supported games** - Per-game defaults now set "Continue rendering when unfocused" (ContinueRendering = 1) for RE2, RE3, RE7, RE8, Sekiro, Elden Ring, Armored Core 6, Hitman 3, and Devil May Cry 5 when the user has not yet saved a config. Details: built-in per-exe defaults in `src/addons/display_commander/config/default_overrides.cpp`.

## v0.12.387
- **Fixed continue rendering in background crashing in Sekiro** - Switched fake activation and related window messages from PostMessage back to SendMessage so the game processes them synchronously. This fixes crashes when "Continue rendering when unfocused" is enabled in Sekiro (and may help other games). Details: DetourWindowMessageNonBlocking (SendMessage again; deadlock avoided by sending from another thread or by throttle), Window Info tab Quick Send buttons, and any other paths that had been changed to PostMessage for continue-rendering.

## v0.12.386
- **Window message rate detection and debug logs** - When the hooked window receives too many messages per second, the addon now logs errors at logarithmic thresholds (128, 256, 512, 1024, … messages/sec). After the first threshold is reached, the next N messages are dumped to the log (N starts at 128 and doubles each time the limit is hit, capped at 65536). Dump lines show message type by name where possible (e.g. WM_PAINT, WM_SETFOCUS) plus hwnd, uMsg, wParam, and lParam to help diagnose message floods. Details: window_proc_hooks (CheckMessageRateAndLogIfHigh, GetWindowMessageNameForLog, static thresholds and print-next count).

## v0.12.385
- **Continue rendering: WM_SETFOCUS from another thread** - When "Continue rendering when unfocused" is on, fake WM_SETFOCUS is now sent from a separate thread instead of from inside the window procedure. This avoids deadlocks that can occur when SendMessage is called from the same thread as the window proc. Calls are throttled: if one was already sent in the last 100 ms, the new one is skipped. Details: `DetourWindowMessageNonBlocking` (renamed from `DetourWindowMessage`), window_proc_hooks.

## v0.12.384
- **Native Reflex FPS presets** - When the game has native Reflex (FPS limiter markers in sync), a new preset selector offers seven options: Pace real frames Balanced (Reflex markers, max queued=2, default), Pace real frames Stability (max queued=3), Pace real frames Low-latency (Reflex markers, max queued=1), Pace real frames Low-latency (native frame pacing), Pace generated frames (FPS limiter on generated frames), Pace generated (safe) - Use Reshade APIs as fallback, and Custom (manual configuration). Selecting a preset applies the corresponding settings; Custom shows all options. Preset is applied on config load so stored values always match the selected preset. Details: main_tab_settings (ApplyNativeReflexPreset, LoadSettings); main_new_tab.cpp; reflex_fps_limiter_max_queued_frames default changed to 2 to match Balanced preset.

## v0.12.383
- **Max queued frames: combo with "Game default"** - The Reflex FPS limiter "Max queued frames" setting is now a combo (like VSync) instead of a slider. The first option shows "Game default" instead of "0"; options 1–6 remain. Stored value is unchanged (0 = game default, 1–6 = limit). Details: main_tab_settings (ComboSetting with labels "Game default", "1" … "6"); main_new_tab.cpp ComboSettingWrapper.

## v0.12.382
- **Main tab: SliderIntSetting for integer sliders** - Max queued frames, Scanline Offset, VBlank Sync Divisor, and Anisotropic Level now use `SliderIntSetting` instead of raw ImGui SliderInt. Values are persisted via IntSetting and a reset-to-default button appears when the value differs from the setting default. Details: main_new_tab.cpp.
- **Max queued frames: 0 = game default, range 0–6** - The Reflex FPS limiter "Max queued frames" setting now uses 0 for game default (no override). Slider range is 0–6; default is 0. When 0, the addon does not apply the queued-frames wait; 1–6 limits max queued frames. "Native frame pacing" and "Delay (frames)" are only editable when the value is 0. Details: main_tab_settings (default 0, min 0, max 6); nvapi_hooks.cpp (game default when == 0, limiter when > 0); main_new_tab.cpp.

## v0.12.381
- **Steam achievement list and notification: show description** - The Steam achievement list in the Advanced tab now shows each achievement’s localized description in the hover tooltip (API name + description). The achievement-unlocked overlay notification also shows the description of the last-unlocked achievement when available (below the achievement name). The “Achievement name lookup” section in the Advanced tab displays the description for the last-unlocked achievement. Descriptions come from Steam’s GetAchievementDisplayAttribute(..., "desc"). Details: steam_achievements.hpp/cpp (SteamAchievementEntry.description, SteamLastUnlockedInfo.description); steam_achievement_cache (bump description buffer and GetSteamAchievementBumpTextNonBlocking out_description); advanced_tab.cpp tooltip and name lookup; main_entry.cpp overlay.

## v0.12.380
- **Max queued frames: default 0, revert button, slider width** - The "Max queued frames" setting (default FPS limiter when Reflex is available) now defaults to 0 instead of 5 (game default). The slider has fixed width 400 (like other sliders) and a "Revert to default" button when the value is not 0. Users can still set the slider to 5 for game default. Details: main_tab_settings reflex_fps_limiter_max_queued_frames; main_new_tab.cpp slider + SameLine revert button.

## v0.12.379
- **Steam achievement notifications: run only on background thread** - The logic that detects an achievement unlock and updates the "bump" state (including the Steam API call to resolve the last-unlocked achievement name) no longer runs on the main/render thread. It now runs only in the ContinuousMonitoring thread inside `RefreshSteamAchievementCacheFromBackground()`. The overlay (`OnSteamAchievementOverlay`) on the main thread only reads precomputed bump state and draws; it no longer calls `SetSteamAchievementBumpFromUnlock` or `ClearSteamAchievementLastUnlocked`. This avoids blocking the game’s render thread on Steam API. Details: steam_achievement_cache.cpp (bump update and clear in RefreshSteamAchievementCacheFromBackground); main_entry.cpp OnSteamAchievementOverlay (removed bump/clear; comment that main thread only reads and draws); steam_achievement_cache.hpp (SetSteamAchievementBumpFromUnlock thread contract).
- **Steam achievement API naming: NonBlocking / Blocking suffixes** - Cache and overlay APIs now use consistent suffixes: `GetSteamAchievementCountCachedNonBlocking()` (overlay/UI); blocking Steam helpers `GetSteamAchievementCountBlocking`, `GetSteamAchievementListBlocking`, `GetSteamAchievementExportsDebugBlocking`, `GetLastUnlockedAchievementInfoBlocking`; overlay-only bump APIs `IsSteamAchievementBumpActiveNonBlocking`, `GetSteamAchievementBumpDisplayNonBlocking`, `GetSteamAchievementBumpTextNonBlocking`. Makes it explicit which functions are safe to call from the main thread. Details: steam_achievement_cache.hpp/cpp, steam_achievements.hpp/cpp, main_entry.cpp, advanced_tab.cpp, continuous_monitoring.cpp.

## v0.12.378
- **PresentMon: fix MSVC C2712 (SEH and object unwinding)** - On MSVC, `__try/__except` cannot be used in functions that have C++ object unwinding (destructors or temporaries). PresentMon’s SEH-protected paths were moved into POD-only helpers: `CallPresentMonMainSEH` (calls `PresentMonMain` under SEH; friend of `PresentMonManager`) and `GetSessionNameInfoSafe` (reads ETW session name under SEH). This fixes build failures with MSVC (error C2712). Details: presentmon_manager.cpp, presentmon_manager.hpp (friend declaration).
- **Main tab: ReShade runtime list when multiple runtimes exist** - When more than one ReShade runtime (swapchain) is present, a "ReShade runtime" combo appears below the Safe Mode fps limiter checkbox. You can select which runtime (0 = first, 1 = second, …) Display Commander uses for input blocking, Reflex, and other features. When a non-zero runtime is selected, that runtime is used instead of the first. Details: GetSelectedReShadeRuntime(), GetReShadeRuntimeByIndex(); main tab setting selected_reshade_runtime_index; all previous GetFirstReShadeRuntime() call sites now use GetSelectedReShadeRuntime().

## v0.12.377
- **DXGI refresh rate monitor: fixed race condition** - GetCurrentVBlankTime now takes the stored swap chain with exchange(nullptr) instead of loading it. The next SignalPresent sets it again, avoiding a race between the monitor thread using the swap chain and the render thread overwriting it. Refcount: we release the ref taken from the atomic after GetFrameStatistics. Details: refresh_rate_monitor.cpp GetCurrentVBlankTime.

## v0.12.376
- **DXGI VRR / refresh rate detection (non-NVIDIA, default off)** - Optional DXGI-based refresh rate and Variable Refresh Rate (VRR) detection using the game's swap chain frame statistics. Works on any DXGI game (NVIDIA, AMD, Intel); no NVAPI or vendor-specific APIs required. Off by default: enable "DXGI refresh rate / VRR detection" in Advanced tab to start the monitor. When enabled, Present hooks signal a background thread that measures current/min/max Hz from the native swap chain (using private_data so ReShade proxy swap chains are unwrapped). Main tab shows current DXGI VRR status and refresh rate in the overlay section and optionally in the performance overlay. Details: latent_sync/refresh_rate_monitor*, refresh_rate_monitor_integration; Advanced tab enable checkbox and debug stats; Present hooks pass data.dxgi_swapchain to SignalRefreshRateMonitor.
- **Warning: unstable** - The DXGI refresh rate / VRR detection feature is experimental and may be unstable in some games; disable it if you see issues.

## v0.12.375
- **Auto color space: run at most once per swapchain** - Auto color space (HDR/scRGB from back buffer format) is now applied at most once per swapchain. A new flag in per-swapchain private data (`DCDxgiSwapchainData::auto_colorspace_applied`) records when it has been run, so we no longer re-apply or re-check every present. This removes redundant SetColorSpace1 calls and simplifies the code.
- **Removed kDcSwapChainColorSpace** - The separate DXGI private-data GUID used to store "last set color space" on the swap chain has been removed. Tracking is now done only via `DCDxgiSwapchainData` (one blob per swapchain). D3D10 auto color space path fixed: the outer DXGI swapchain reference is now set so the once-per-swapchain logic and private data save/load apply to D3D10 as well. Details: hooks/dxgi/dxgi_present_hooks.hpp (auto_colorspace_applied); swapchain_events.cpp (AutoSetColorSpace, OnPresentUpdateBefore).

## v0.12.374
- **Main tab: Backbuffer count selector** - Replaced "Increase Backbuffer Count to 3" checkbox with a "Backbuffer count" combo: No override (game default), 1, 2, 3, 4. Applied at swapchain creation for D3D9, DXGI, OpenGL, and Vulkan, and for D3D9 no-ReShade (CreateDevice present params). Requires restart. Config key: backbuffer_count_override (was increase_backbuffer_count_to_3); users who had the checkbox on should select "3".
- **Main tab: Max frame latency override** - New combo "Max frame latency" in the Main tab (VSync section, DXGI only): No override or 1–16. Overrides IDXGISwapChain2::SetMaximumFrameLatency per swapchain at runtime. 1 = lowest input latency; 2–16 = more CPU–GPU parallelism. Last applied value stored in DCDxgiSwapchainData (applied_max_frame_latency). Details: main_tab_settings (max_frame_latency_override); swapchain_events.cpp OnPresentUpdateBefore; main_new_tab.cpp.

## v0.12.373
- **DXGI swapchain: per-swapchain private data (potentially breaking)** - We migrated to storing present-update state per swapchain via IDXGISwapChain::SetPrivateData/GetPrivateData instead of a single global. This avoids crashes when multiple swapchains exist (e.g. with Smooth Motion / NVIDIA frame generation). Code rewrite: load private data at the start of Present/Present1/OnPresentUpdateBefore, use a local DCDxgiSwapchainData, save at the end only when changed. If you see new issues with FPS limiter, flush-before-sleep, or GPU completion on multi-swapchain setups, report them. Details: DCDxgiSwapchainData, LoadDCDxgiSwapchainData, SaveDCDxgiSwapchainData; hooks/dxgi/dxgi_present_hooks; swapchain_events.cpp OnPresentUpdateBefore; EnqueueGPUCompletionFromRecordedState(dxgi_swapchain, &data).

## v0.12.372
- **Smooth Motion: global atomic and skip enqueue GPU completion** - Smooth Motion (nvpresent64/nvpresent32.dll) is now tracked via global `g_smooth_motion_dll_loaded`, set once in `OnModuleLoaded` when the DLL is loaded; the Main tab "Active APIs" line reads this atomic instead of calling GetModuleHandleW each frame. When Smooth Motion is loaded, enqueue GPU completion (from present-update) is skipped so frame-generation timing does not produce misleading latency metrics; a one-time log message "Enqueue GPU completion suppressed due to Smooth Motion (nvpresent DLL loaded)." is printed when suppression occurs. Details: globals.hpp/cpp (g_smooth_motion_dll_loaded); hooks/loadlibrary_hooks.cpp OnModuleLoaded; ui/new_ui/main_new_tab.cpp; swapchain_events.cpp.

## v0.12.371
- **Active APIs: show Smooth Motion when nvpresent DLL is loaded** - The Main tab "Active APIs" line now includes "Smooth Motion" when nvpresent64.dll or nvpresent32.dll is loaded in the process (NVIDIA driver frame generation). Tooltip explains that Smooth Motion is shown when the nvpresent DLL is present. Details: ui/new_ui/main_new_tab.cpp DrawDisplaySettings.

## v0.12.370
- **Performance overlay: Show latency checkbox restored** - The "Show latency" toggle is back in the Main tab overlay controls (with FPS Counter, FG Mode, VRAM, etc.). It is always available; no longer gated by experimental compile features. Controls GPU completion measurement (Present to GPU done) shown as "GPU Duration" in timing metrics. Details: ui/new_ui/main_new_tab.cpp DrawImportantInfo_OverlayControls.

## v0.12.369
- **DX11/DX12: improved latency by flushing command queue before FPS limiter sleep** - When a command queue is available from the last present-update, the DXGI Present and Present1 detours now flush that queue before running the FPS limiter. This ensures GPU work is submitted before any sleep, reducing input-to-display latency when the limiter is active. Details: hooks/dxgi/dxgi_present_hooks.cpp (flush_immediate_command_list in both detours using GetLastPresentUpdateModeData).
- **Advanced tab: flush before sleep and enqueue GPU completion are now optional (default on)** - Two new checkboxes under "Features enabled by default": "Flush command queue before FPS limiter sleep" and "Enqueue GPU completion (from present-update)". Both are on by default; users can disable either to avoid issues or reduce overhead. Details: settings/advanced_tab_settings (flush_command_queue_before_sleep, enqueue_gpu_completion); hooks/dxgi/dxgi_present_hooks.cpp (flush gated by setting); swapchain_events.cpp (enqueue gated by setting); ui/new_ui/advanced_tab.cpp DrawFeaturesEnabledByDefault.

## v0.12.368
- **DXGI swapchain mode: fix for games using proxy swapchains (e.g. Hollow Knight)** - When the game or runtime uses a different pointer to the same swapchain (e.g. ReShade proxy vs native, or IDXGISwapChain1* vs IDXGISwapChain*), the present hooks no longer skip our logic. We now set private data on the swapchain in RecordPresentUpdateSwapchain and, when the stored pointer does not match the Present caller, we check that private data; if it matches the current recorded swapchain we still run FPS limiter and present handling. Details: hooks/dxgi/dxgi_present_hooks.cpp (kDcPresentUpdateSwapchain, IsRecordedPresentUpdateSwapchain, RecordPresentUpdateSwapchain).

## v0.12.367
- **Performance overlay: removed show latency option** - The "show latency" toggle has been removed from the performance overlay controls; latency is no longer configurable from the overlay. Details: main tab overlay controls (e.g. ui/new_ui/main_new_tab.cpp).

## v0.12.366
- **Steam achievement count: non-blocking overlay, refresh only in ContinuousMonitoring** - The performance overlay and Advanced tab no longer call the Steam API for achievement count; they use a cache-only API so the main thread never blocks. A new `GetSteamAchievementCountCachedNonBlocking()` returns only the cached value. Only the ContinuousMonitoring thread refreshes the cache (every 1s when Steam achievement notifications are on) via `RefreshSteamAchievementCacheFromBackground()`, which is the single call site for `GetSteamAchievementCount()`. The dedicated Steam achievement cache thread was removed. Details: utils/steam_achievement_cache.hpp, steam_achievement_cache.cpp; continuous_monitoring.cpp; main_entry.cpp OnSteamAchievementOverlay; advanced_tab.cpp.

## v0.12.365
- **Display Settings: show host graphics APIs before DXGI section** - In the Display tab, the "graphics/API libraries loaded by the host" section now appears first, followed by the DXGI display/swap chain settings and then VSync/tearing. Makes it clearer which APIs the game loaded before showing swap chain details. Details: DrawDisplaySettings order in ui/new_ui/main_new_tab.cpp.

## v0.12.364
- **Game default overrides: window_mode = 1 for more games** - Per-game defaults now set "Prevent exclusive fullscreen / no resize" (window_mode = 1) for Re2.exe, Re3.exe, Re7.exe, Re8.exe, Sekiro.exe, eldenring.exe, armoredcore6.exe, hitman3.exe, and devilmaycry5.exe when the user has not yet saved a config. New players of these games get the recommended window mode by default. Details: built-in per-exe defaults in `src/addons/display_commander/config/default_overrides.cpp`.

## v0.12.363
- **ReShade path: check only DLL for current bitness** - A folder is now treated as a valid ReShade location if it contains the DLL that will actually be loaded: 64-bit builds require only Reshade64.dll, 32-bit only Reshade32.dll. Previously both DLLs were required, which could hide valid locations when only one architecture was installed. Details: `DirectoryHasReshadeDll` in utils/reshade_load_path.cpp.

## v0.12.362
- **ADHD: no init when both options off** - When both "ADHD on game display" and "ADHD Multi-Monitor Mode" are disabled, the ADHD manager no longer initializes: the background window class is not registered and the message-pump thread is not started. Initialization happens only when the user enables at least one option. Details: adhd_multi_monitor.cpp SetEnabled().

## v0.12.361
- **Brightness/AutoHDR and ReShade paths default off** - The "Enable Brightness, AutoHDR and ReShade paths" setting now defaults to off. New installs will not add Display Commander's Shaders/Textures folder to ReShade's EffectSearchPaths/TextureSearchPaths until the user enables it. Details: config key `brightness_autohdr_section_enabled_doff`, default false in settings/main_tab_settings.cpp.

## v0.12.360
- **PresentMon disabled by default** - PresentMon ETW tracing is disabled and hidden from the UI due to crash reports.

## v0.12.359
- **Cleanup: remove unused MainTabSettings::GetAllSettings** - The method was never called; MainTabSettings::LoadSettings() uses all_settings_ directly via LoadTabSettingsWithSmartLogging. Removed declaration from main_tab_settings.hpp and implementation from main_tab_settings.cpp. Details: settings/main_tab_settings.hpp, settings/main_tab_settings.cpp.
- **Cleanup: remove more dead commented code** - Removed commented "already wrapped" / QuerySwapChainWrapper block in CreateSwapChainWrapper (dxgi_factory_wrapper.cpp). Replaced obsolete commented guard in swapchain_events presentBefore device-name block with a short clarifying comment. Details: hooks/dxgi_factory_wrapper.cpp, swapchain_events.cpp.
- **Cleanup: remove dead commented code and unused ASPECT_OPTIONS export** - Removed commented `return false` lines in Streamline hook setup (streamline_hooks.cpp). Removed redundant commented ClipCursor input-block block and SetCapture block in windows_message_hooks.cpp. Removed commented init/QuerySwapChainWrapper block in swapchain_events.cpp and condensed D3D9Ex return comment. Removed commented else/brace and ReleaseCapture() in continuous_monitoring.cpp. Made ASPECT_OPTIONS file-static in general_utils.cpp and removed unused extern from general_utils.hpp. Details: hooks/streamline_hooks.cpp, hooks/windows_hooks/windows_message_hooks.cpp, swapchain_events.cpp, continuous_monitoring.cpp, utils/general_utils.hpp, utils/general_utils.cpp.
- **Cleanup: remove unused IntSettingRef using** - advanced_tab_settings.hpp had `using ui::new_ui::IntSettingRef;` but no member uses IntSettingRef (the only related member enable_d3d9e_upgrade is commented out and was BoolSettingRef). Removed the unused using. Details: settings/advanced_tab_settings.hpp.
- **Cleanup: remove unused XInput widget Cleanup API** - The free function `CleanupXInputWidget()` and the class method `XInputWidget::Cleanup()` were never called (no shutdown path invokes them). Removed declaration from xinput_widget.hpp, implementation and the free function from xinput_widget.cpp. Details: widgets/xinput_widget/xinput_widget.hpp, widgets/xinput_widget/xinput_widget.cpp.
- **Cleanup: remove unused DrawDisplaySettings_VSyncAndTearing_FpsSliders** - The static function in main_new_tab.cpp was never called. The same Background FPS / background FPS limit UI is already shown in the FPS limiter section (DrawDisplaySettings_FpsLimiter). Removed the dead function. Details: ui/new_ui/main_new_tab.cpp.
- **Cleanup: remove unused settings wrapper helpers** - Four UI helpers in settings_wrapper were never called: `SliderFloatSettingRef`, `SliderIntSetting(IntSettingRef& ...)`, `ComboSettingRefWrapper`, and `CheckboxSetting(BoolSettingRef& ...)`. No settings use the Ref types. Removed declarations and implementations. Details: ui/new_ui/settings_wrapper.hpp, ui/new_ui/settings_wrapper.cpp.
- **Cleanup: remove junk file utils/Untitled** - The file contained only "sekiro.exe" and was not source code; removed as accidental/temporary file. Details: utils/Untitled deleted.
- **Cleanup: remove unused DrawDisplaySettings_FpsAndBackground** - The function was never called; its content had been moved to DrawDisplaySettings_FpsLimiter / DrawDisplaySettings_FpsLimiterAdvanced. Removed declaration from main_new_tab.hpp and implementation from main_new_tab.cpp.
- **Cleanup: remove unused TryHardLinkOrCopyFile** - The function in utils/general_utils was never called. Removed declaration and implementation. Details: utils/general_utils.hpp, utils/general_utils.cpp.
- **Cleanup: remove unused ReShade version dropdown state in standalone UI** - Three static variables in cli_standalone_ui.cpp (s_reshadeVersions, s_reshadeVersionIndex, s_reshadeVersionsInitialized) were never read or written after their declarations; the version list/selection UI that would have used them was removed or never completed. Removed the dead variables. Details: ui/cli_standalone_ui.cpp.
- **Cleanup: remove more unused standalone UI code** - Six static functions and one cache in cli_standalone_ui.cpp had no callers: GetExeProductNameUtf8, FindLargestExeInDir, WstringToUtf8, GetPidByExePath, RedactPathForDisplay, GetCachedFileSha256, and the ReshadeSha256CacheEntry struct with s_sha256Cache64/32. Removed them and the now-unused includes (file_sha256.hpp, helper_exe_filter.hpp, reshade_sha256_database.hpp). Details: ui/cli_standalone_ui.cpp.
- **Cleanup: remove unused VBlankMonitor::GetThreadPhase and vblank_monitor_integration** - GetThreadPhase() had no callers. The file vblank_monitor_integration.cpp (dxgi::fps_limiter::StartVBlankMonitoring/StopVBlankMonitoring/IsVBlankMonitoringActive) was never called; VBlank monitoring is done via LatentSyncLimiter and its embedded VBlankMonitor. Removed the getter from vblank_monitor.hpp and deleted vblank_monitor_integration.cpp. Details: latent_sync/vblank_monitor.hpp; removed latent_sync/vblank_monitor_integration.cpp; docs/project_structure.md.
- **Cleanup: remove unused logger force_auto_flush_count_** - The DisplayCommanderLogger member force_auto_flush_count_ was never written (no code ever incremented or set it); the branch in Log() that pushed a flush sentinel when it was > 0 was dead. Removed the member and the branch. Details: utils/display_commander_logger.hpp, utils/display_commander_logger.cpp.
- **Cleanup: remove unused standalone UI helpers** - Six static functions and three name arrays in cli_standalone_ui.cpp had no callers: IsReshadeApiProxyDll, CollectReShadeDllsInDir, CollectDisplayCommanderAddonsInDir, RemoveWrongArchitectureFiles, DllHasExport, ShowReshadeCoreVersionsForDir, and the arrays s_reshadeDllNames, s_reshadeApiProxyNames, s_reshadeCoreNames. Removed to reduce dead code. Details: ui/cli_standalone_ui.cpp.
- **Cleanup: remove unused LogWarnThrottled macro** - The throttled-warning macro in utils/logging.hpp was never used; LogInfoThrottled, LogErrorThrottled, and LogDebugThrottled remain. Removed the macro and its comment. Details: utils/logging.hpp.
- **Cleanup: remove unused LogInfoDirectSynchronized and FormatMessageDirectRelativeTime** - The logger member LogInfoDirectSynchronized and any free-function overload had no callers. Removed the member, the helper FormatMessageDirectRelativeTime, and the now-unused baseline_ns_ field from DisplayCommanderLogger. Details: utils/display_commander_logger.hpp, utils/display_commander_logger.cpp.
- **Cleanup: remove unused LatentSyncManager init/shutdown API** - `InitializeLatentSyncSystem` and `ShutdownLatentSyncSystem` were declared in latent_sync_manager.hpp and implemented in latent_sync_manager.cpp but never called; only `GetLatentLimiter()` is used. Removed both methods and the now-unused logging include from latent_sync_manager.cpp. Details: latent_sync/latent_sync_manager.hpp, latent_sync/latent_sync_manager.cpp.
- **Cleanup: remove unused stack_trace include from experimental_tab.cpp** - The file included utils/stack_trace.hpp but did not use GenerateStackTrace or any other symbol from it. Removed the include. Details: ui/new_ui/experimental_tab.cpp.
- **Cleanup: remove unused UninstallDX9Hooks** - The function was declared in hooks/d3d9/d3d9_hooks.hpp and implemented in d3d9_hooks.cpp but never called (no teardown path for D3D9 hooks; UninstallApiHooks does not call it). Removed declaration and implementation. Details: hooks/d3d9/d3d9_hooks.hpp, hooks/d3d9/d3d9_hooks.cpp.
- **Cleanup: remove unused UninstallNvLowLatencyVkHooks** - The function was declared in hooks/vulkan/nvlowlatencyvk_hooks.hpp and implemented in nvlowlatencyvk_hooks.cpp but never called (no teardown path for NvLowLatencyVk hooks). Removed declaration and implementation. Details: hooks/vulkan/nvlowlatencyvk_hooks.hpp, hooks/vulkan/nvlowlatencyvk_hooks.cpp.
- **Cleanup: remove unused UninstallDisplaySettingsHooks** - The function was declared in display_settings_hooks.hpp and implemented in display_settings_hooks.cpp but never called (no teardown path for display settings hooks). Removed declaration and implementation. Details: hooks/display_settings_hooks.hpp, hooks/display_settings_hooks.cpp.
- **Cleanup: remove unused XInput widget Recenter API** - Six class methods (DrawRecenterSettings, ClearRecenterData, StartRecenterRecording, StopRecenterRecording, ProcessRecenterData, ApplyRecenterCalibration) and the free function ProcessRecenterData were declared in widgets/xinput_widget/xinput_widget.hpp but had no implementations and no callers. Removed all seven dead declarations. Details: widgets/xinput_widget/xinput_widget.hpp.
- **Cleanup: remove unused UninstallVulkanLoaderHooks** - The function was declared in hooks/vulkan/vulkan_loader_hooks.hpp and implemented in vulkan_loader_hooks.cpp but never called (no teardown path for Vulkan loader hooks). Removed declaration and implementation. Details: hooks/vulkan/vulkan_loader_hooks.hpp, hooks/vulkan/vulkan_loader_hooks.cpp.
- **Cleanup: remove unused WGI CoreWindowProxy module** - The hooks/wgi/corewindow_proxy.cpp and .hpp were never referenced outside the file; no other code includes or uses CoreWindowProxy. Removed both files. Details: hooks/wgi/corewindow_proxy.cpp, hooks/wgi/corewindow_proxy.hpp.
- **Cleanup: remove unused GetReshadeInstalledVersionList** - The function in utils/reshade_load_path was never called. Removed declaration and implementation. Details: utils/reshade_load_path.hpp, utils/reshade_load_path.cpp.
- **Cleanup: remove unused GetReshadeLoadFallbackVersionInfo** - The function in utils/reshade_load_path was never called. The fallback version strings were stored but never read. Removed the getter, the two static strings, and the assignments to them; ChooseReshadeVersionResult still carries fallback info for logging. Details: utils/reshade_load_path.hpp, utils/reshade_load_path.cpp.
- **Cleanup: remove unused IsReshadeLoadDisabledByConfig and CopyCurrentReshadeToDll** - Both functions in utils/reshade_load_path had no callers. Removed declarations from reshade_load_path.hpp and implementations from reshade_load_path.cpp.
- **Cleanup: remove unused LatentSyncLimiter OnFrameBegin/OnFrameEnd** - The two empty inline hooks had no callers; only OnPresentEnd is used for present timing. Removed from latent_sync_limiter.hpp.
- **Cleanup: remove unused ADHD IsFocusDisengage API** - IsFocusDisengage was declared in adhd_simple_api.hpp and adhd_multi_monitor.hpp and implemented in adhd_simple_api.cpp but never called. Focus disengagement is always enabled with no UI control. Removed from all three files.
- **Cleanup: remove unused UninstallDDrawHooks** - The function was declared in ddraw_present_hooks.hpp and implemented in ddraw_present_hooks.cpp but never called (no teardown path for DDraw hooks). Removed declaration and implementation. Details: hooks/ddraw/ddraw_present_hooks.hpp, hooks/ddraw/ddraw_present_hooks.cpp.
- **Cleanup: remove unused IsNvngxUpdateRunning** - The function in utils/stack_trace was never called. Removed declaration, implementation, and the now-unused includes (tlhelp32.h, cstring). Details: utils/stack_trace.hpp, utils/stack_trace.cpp.
- **Cleanup: remove unused NeedsWindowAdjustment** - The function was declared in addon.hpp but had no implementation and no callers. Removed the dead declaration. Details: addon.hpp.
- **Cleanup: remove unused GetStackTraceString** - The two overloads (no-arg and CONTEXT*) in utils/stack_trace were never called; callers use GenerateStackTrace() and format frames themselves. Removed declarations and implementations. Details: utils/stack_trace.hpp, utils/stack_trace.cpp.
- **Cleanup: remove unused IsSteamAPIInitExportPresent** - The function in utils/platform_api_detector was never called; callers use IsSteamAPIModuleLoaded and IsSteamAPIExportPresent directly. Removed declaration and implementation. Details: utils/platform_api_detector.hpp, utils/platform_api_detector.cpp.
- **Cleanup: remove unused ShouldApplyWindowedForBackbuffer** - The function was declared in addon.hpp and window_management.hpp but had no implementation and no callers. Removed both declarations. Details: addon.hpp, window_management/window_management.hpp.
- **Cleanup: remove unused IsHIDSuppressionEnabled** - The function was declared in hid_suppression_hooks.hpp and implemented in hid_suppression_hooks.cpp but never called; callers use ShouldSuppressHIDInput() for the same setting or SetHIDSuppressionEnabled/AreHIDSuppressionHooksInstalled for UI. Removed declaration and implementation. Details: hooks/hid_suppression_hooks.hpp, hooks/hid_suppression_hooks.cpp.
- **Cleanup: remove unused DirectInput device-state hook API** - `HookDirectInputDeviceVTable`, `DInputDevice_GetDeviceState_Detour`, and `DInputDevice_GetDeviceData_Detour` were declared in dinput_hooks.hpp but never implemented or called; device-state hooking was planned but not implemented. Also removed the unused type alias `DirectInputCreateDevice_pfn`. Details: hooks/dinput_hooks.hpp.
- **Cleanup: remove unused includes from hid_suppression_hooks.cpp** - The file did not use symbols from `hid_hooks_install.hpp` or `hook_suppression_manager.hpp`; removed both includes. Details: hooks/hid_suppression_hooks.cpp.
- **Cleanup: remove redundant timing.hpp include from display_settings_hooks.cpp** - The file already includes `../utils.hpp`, which pulls in `utils/timing.hpp`; removed the duplicate explicit include. Details: hooks/display_settings_hooks.cpp.
- **Cleanup: remove duplicate or redundant timing/general_utils includes** - nvapi_hooks.cpp had `timing.hpp` twice (../utils/ and utils/); removed the duplicate. opengl_hooks.cpp and windows_message_hooks.cpp already include `utils.hpp` (which pulls in timing and general_utils); removed redundant explicit timing.hpp and, in windows_message_hooks.cpp, redundant general_utils.hpp. Details: hooks/nvapi_hooks.cpp, hooks/opengl_hooks.cpp, hooks/windows_hooks/windows_message_hooks.cpp.
- **Cleanup: remove redundant utils/general_utils and utils/timing includes** - globals.cpp already includes `utils.hpp` (which includes general_utils.hpp); removed redundant `utils/general_utils.hpp`. main_new_tab.cpp already includes `../../utils.hpp`; removed redundant `../../utils/general_utils.hpp` and `utils/timing.hpp`. Details: globals.cpp, ui/new_ui/main_new_tab.cpp.
- **Cleanup: remove unused get_timer_resolution_ms declaration** - The function was declared in utils/timing.hpp but had no implementation (timing.cpp has get_timer_resolution_qpc instead) and no callers. Removed the dead declaration. Details: utils/timing.hpp.
- **Cleanup: remove unused RemoveExtraReshadeApiProxyDlls and cli_detect_exe include** - The static function in cli_standalone_ui.cpp was never called; the file did not use any symbol from ui/cli_detect_exe.hpp. Removed the dead function and the redundant include. Details: ui/cli_standalone_ui.cpp.
- **Cleanup: remove redundant utils.hpp and fix includes in four hook files** - process_exit_hooks.cpp already had general_utils.hpp and timing.hpp; removed utils.hpp. hid_statistics.cpp used only algorithm/string; removed utils.hpp. corewindow_proxy.cpp used only logging; removed utils.hpp. hid_suppression_hooks.cpp needed srwlock_registry for g_hid_suppression_mutex; removed utils.hpp and added explicit utils/srwlock_registry.hpp. Details: hooks/process_exit_hooks.cpp, hooks/hid_statistics.cpp, hooks/wgi/corewindow_proxy.cpp, hooks/hid_suppression_hooks.cpp.
- **Cleanup: remove unused DDS texture dump 1D/3D APIs** - `DumpTexture1DToDDS` and `DumpTexture3DToDDS` in utils/dds_texture_dump were never called; only `DumpTexture2DToDDS` is used by the D3D11 texture dump feature. Removed the two unused declarations and implementations and the `DDSCAPS2_VOLUME` constant that was only used by the 3D path. Details: utils/dds_texture_dump.hpp, utils/dds_texture_dump.cpp.
- **Cleanup: remove duplicate timing.hpp include from dinput_hooks.cpp** - The file had `#include "../utils/timing.hpp"` twice; removed the duplicate. Details: hooks/dinput_hooks.cpp.
- **Cleanup: remove unused include from sleep_hooks.cpp** - Dropped `../utils.hpp` (file uses only general_utils for CreateAndEnableHook; no timing). Details: hooks/sleep_hooks.cpp.
- **Cleanup: remove unused IsWindowWithTitleVisible** - The function was declared in overlay_window_detector.hpp but had no implementation and no callers. Removed the dead declaration. Details: utils/overlay_window_detector.hpp.
- **Fix: restore detour_call_tracker include in addon.cpp** - addon.cpp uses CALL_GUARD(utils::get_now_ns()) and must include utils/detour_call_tracker.hpp for the macro. The include was incorrectly removed in a prior cleanup. Details: addon.cpp.
- **Cleanup: remove unused UI color constant** - TEXT_BRIGHT in res/ui_colors.hpp had no references. Removed to reduce dead code.
- **Cleanup: remove unused DetectExeForPath** - The function was declared in ui/cli_detect_exe.hpp and implemented in addon.cpp but never called (DetectExe CLI uses find_largest_exe_in_dir + detect_exe_impl). Removed declaration and implementation. Details: ui/cli_detect_exe.hpp, addon.cpp.
- **Cleanup: remove unused UI color constants from ui_colors.hpp** - Removed six unused constants: ICON_CAUTION, ICON_DANGER, ICON_INFO, ICON_NEUTRAL, ICON_MUTED, TEXT_BRIGHT. All other colors and helpers remain in use. Details: res/ui_colors.hpp.
- **Cleanup: remove unused includes from windows_gaming_input_hooks.cpp** - Dropped `../utils.hpp` (file uses only general_utils and srwlock_wrapper) and `globals.hpp` (no globals used in this file). Details: hooks/windows_gaming_input_hooks.cpp.
- **Cleanup: remove unused #include detour_call_tracker.hpp from addon.cpp** - addon.cpp did not use any symbol from detour_call_tracker; the include was redundant. Details: addon.cpp.
- **Cleanup: remove unused g_d3d9_present_hooks_installed_internal** - The atomic in the d3d9 present hooks anonymous namespace was never read or written; hook state uses g_d3d9_present_hooks_installed. Removed the dead variable. Details: hooks/d3d9/d3d9_present_hooks.cpp.
- **Cleanup: remove unused UnhookD3D9Present** - The function was declared in d3d9_present_hooks.hpp and implemented in d3d9_present_hooks.cpp but never called (no teardown path wires it). Removed declaration and implementation. Details: hooks/d3d9/d3d9_present_hooks.hpp, hooks/d3d9/d3d9_present_hooks.cpp.
- **Cleanup: remove unused ProcessStickInput declaration** - ProcessStickInput(value, deadzone, max_input, min_output) was declared in general_utils.hpp but had no implementation and no callers; callers use ProcessStickInputRadial and ProcessStickInputSquare. Removed the dead declaration. Details: utils/general_utils.hpp.
- **Cleanup: remove unused WIDTH_OPTIONS, HEIGHT_OPTIONS** - The width/height option arrays in general_utils were never referenced; only ASPECT_OPTIONS (used by GetAspectByIndex) remains. Removed from general_utils.hpp and general_utils.cpp.
- **Cleanup: remove dead monitor list (MonitorEnumProc, MonitorInfo, g_monitors)** - MonitorEnumProc was never called (all EnumDisplayMonitors call sites use lambdas). The global g_monitors was never populated or read. Removed MonitorEnumProc, struct MonitorInfo, and g_monitors from general_utils and globals. Details: utils/general_utils.hpp, utils/general_utils.cpp; globals.hpp, globals.cpp.
- **Cleanup: remove unused GetLocalDcVersion and GetDcVersionInDirectory** - GetLocalDcVersion was never called (UI uses GetDLLVersionString on paths from GetDcAddonPathInDirectory). GetDcVersionInDirectory was only used by GetLocalDcVersion. Removed both declarations from dc_load_path.hpp and implementations from dc_load_path.cpp. Details: utils/dc_load_path.hpp, utils/dc_load_path.cpp.
- **Cleanup: remove obsolete OnSetFullscreenState comments** - Removed the "FORWARD DECLARATIONS" section and OnSetFullscreenState note from swapchain_events.hpp, and the trailing duplicate comment from swapchain_events.cpp. Fullscreen prevention is already documented in main_entry where the event was unregistered. Details: swapchain_events.hpp, swapchain_events.cpp.
- **Cleanup: remove unused AutoSetColorSpace(swapchain) declaration** - The single-parameter overload was declared in swapchain_events.hpp but never defined or called; only the two-parameter AutoSetColorSpace(swapchain, dxgi_swapchain) in swapchain_events.cpp is used. Removed the dead declaration and left a short comment. Details: swapchain_events.hpp.
- **Cleanup: remove unused GetAddonDirectory** - The function was declared in general_utils.hpp and implemented in general_utils.cpp but had no callers. Removed declaration and implementation. Details: utils/general_utils.hpp, utils/general_utils.cpp.
- **Cleanup: remove unused GetSyncIntervalCoefficient** - The function in swapchain_events.cpp mapped sync interval values to FPS coefficients but was never called. Removed the dead implementation.
- **Cleanup: remove redundant OnPresentUpdateAfter2 forward declaration** - swapchain_events.hpp had both a forward and a full declaration of OnPresentUpdateAfter2; the forward was redundant. Details: swapchain_events.hpp.
- **Cleanup: remove unused LoadRealDXGIFromDllMain** - The function was declared in dxgi_proxy_init.hpp and implemented in dxgi_proxy.cpp but never called. Removed declaration and implementation. Details: proxy_dll/dxgi_proxy_init.hpp, proxy_dll/dxgi_proxy.cpp.
- **Cleanup: remove unused GetLastColorSpaceSupportForUI** - The function and the two atomics it read (`g_last_color_space_support_dxgi`, `g_last_color_space_support_result`) had no callers; the state was written in SetSwapChainColorSpace but never used. Removed declaration from swapchain_events.hpp, implementation and atomics from swapchain_events.cpp, and the two store calls in SetSwapChainColorSpace.
- **Cleanup: remove unused resolution_helpers declarations** - `GetSelectedRefreshRateRational` and `ApplyDisplaySettingsModern` were declared in resolution_helpers.hpp but had no implementation and no callers. Removed the dead declarations; `ApplyDisplaySettingsDXGI` remains and is used. Details: resolution_helpers.hpp.
- **Cleanup: remove unused dc_load_path APIs** - `GetDcSelectedVersionFromConfig`, `SetDcSelectedVersionInConfig`, `GetDcInstalledVersionList` (legacy alias), and `GetDcProxyDirectory` had no callers (migration uses config keys directly; UI uses `GetDcInstalledVersionListStable`/`Debug` and `GetDcProxyModulePath`). Removed from utils/dc_load_path.hpp and dc_load_path.cpp.
- **Cleanup: remove deprecated texture tracker duplicate 2D fields** - The five deprecated fields in `TextureTrackerStats` (texture_cache_hits, texture_cache_lookups, texture_cache_lookup_misses, texture_cache_inserts, texture_cache_total_bytes) were duplicates of texture_cache_2d and were never read by the UI (which uses texture_cache_1d/2d/3d). Removed from the struct and from TextureTrackerGetStats. Details: utils/texture_tracker.hpp, utils/texture_tracker.cpp.
- **Cleanup: remove obsolete commented hookToSwapChain in OnPresentUpdateBefore** - Removed the leftover "how to check" comment and commented-out hookToSwapChain(swapchain) call; swapchain hooking is done elsewhere (initSwapchain). Details: swapchain_events.cpp.
- **Cleanup: remove no-op QueryDxgiCompositionState and unused g_last_swapchain_ptr_unsafe** - The DXGI composition / independent flip query was already a no-op and no longer shown in UI. Removed the function, its declaration in swapchain_events.hpp, and all four call sites from the DXGI present detours. Removed the unused global `g_last_swapchain_ptr_unsafe` (store had been removed earlier; the only reader was commented-out device cleanup), the commented-out cleanup block, and related comments. Details: swapchain_events.cpp/.hpp; hooks/dxgi/dxgi_present_hooks.cpp; globals.hpp; globals.cpp.
- **Cleanup: remove unused CopyCurrentVersionToDll and CopyCurrentVersionToGlobal** - These version_check APIs had no callers. Removed declarations from version_check.hpp and implementations from version_check.cpp.
- **Cleanup: remove no-op MarkAdditionalHIDHooksInstalled** - The function was write-only (no readers). Removed the function, its declaration in hid_additional_hooks.hpp, and both call sites in hid_hooks_install.cpp.
- **Cleanup: remove unused texture tracker *2D() APIs** - Five dimension-specific 2D functions (TextureCacheLookupRecord2D, TextureCacheLookupMissRecord2D, TextureCacheInsertRecord2D, TextureCacheAddBytes2D, TextureCacheHitRecord2D) were never called; callers use the non-suffixed "same as 2D" versions. Removed from texture_tracker.hpp and texture_tracker.cpp.
- **Cleanup: remove unused version_check APIs** - `FetchLatestDebugRelease` and `DownloadDcLatestDebugToDll` had no callers (UI uses `FetchLatestDebugReleaseVersion` and `DownloadDcLatestDebugToDebugFolder`). Removed declarations and implementations. Details: utils/version_check.hpp, utils/version_check.cpp.
- **Cleanup: remove unused texture tracker total_misses** - `TextureTrackerStats.total_misses` and `g_total_misses` were written but never read by any UI or other code. Removed the field and atomic; `RecordMiss()` is now a no-op kept as a hook for future stats. Details: utils/texture_tracker.hpp, utils/texture_tracker.cpp.
- **Cleanup: remove unused texture tracker misses-per-sec EMA** - The exponential moving average of "misses per second" was computed and stored in `TextureTrackerStats.misses_per_sec_ema` but never read by any UI or other code. Removed the field, the `g_misses_per_sec_ema` and `g_last_miss_time_ns` atomics, the EMA update logic in `RecordMiss()`, and the `timing.hpp` include from texture_tracker. Details: utils/texture_tracker.hpp, utils/texture_tracker.cpp.
- **Cleanup: remove write-only additional HID hooks flag** - `g_additional_hid_hooks_installed` was only ever written via `MarkAdditionalHIDHooksInstalled` and never read. Removed the static variable and made the setter a no-op; removed unused `<atomic>` include from hid_additional_hooks.cpp.
- **Cleanup: remove unused ReShade config constant** - KEY_SHARED_PATH ("ReshadeSharedPath") in reshade_load_path.cpp was legacy and never referenced; removed.
- **Cleanup: remove unused NGX hook count getters** - GetNGXHookCount and GetTotalNGXHookCount had no callers (deprecated; UI uses g_ngx_counters directly). Removed declarations and implementations; removed unused cstdint include from ngx_hooks.hpp.
- **Cleanup: remove unused counters after DLSS-fix removal** - Six NGX counter members (d3d12/d3d11 shutdown1, evaluatefeature_c, getcapabilityparameters) and four Streamline call counters (slSetD3DDevice, slSetTag, slSetTagForFrame, slEvaluateFeature) were only read by the removed DLSS-fix getters; they are now removed from globals and hooks. Removed unused `#include <vector>` from ngx_hooks.hpp. Details: globals.hpp NGXCounters; ngx_hooks.cpp detours; streamline_hooks.cpp statics and detours; ngx_hooks.hpp.
## v0.12.358
- **DLSS-fix UI and state removed** - The "DLSS-fix" subsection in the Advanced tab (Unsupported/unfinished features) and all related code have been removed. This includes the DLSS-fix API state header, the getters that reported NGX/Streamline hook state and call counts, and the collapsing UI section. NGX and Streamline hooks themselves are unchanged. Details: removed utils/dlss_fix_api_state.hpp; GetDLSSFixNGXAPIEntries / GetDLSSFixStreamlineAPIEntries and their declarations; Advanced tab DLSS-fix block.
- **NGX hooks disabled** - The addon no longer installs NGX (DLSS/NGX SDK) hooks. This avoids instability or conflicts when the game or other layers use NGX; DLSS and related features are unchanged for the game. Details: ngx_hooks installation skipped or not called from api_hooks/main_entry.
- **Crash handlers: ignore CLR unhandled .NET exception (0xE0434F4D)** - The vectored and unhandled exception handlers no longer log a full "CRASH DETECTED" report when the process raises the standard CLR code for unhandled .NET exceptions. Such exceptions originate from managed code (game or components), not from Display Commander. Both VectoredExceptionHandler and UnhandledExceptionHandler now use the same ignore list (CLR, C++ throw, SetThreadName, breakpoint, etc.). Details: process_exit_hooks.cpp.
- **Fix AutoHDR shader** - PerceptualBoost (DisplayCommander_PerceptualBoost.fx) now uses Main tab "Color Space" for both decode and encode; "Decode" only affects DisplayCommander_Control.fx. Details: ApplyDisplayCommanderAutoHdr in main_entry.cpp.

## v0.12.357
- **Brightness shader when brightness 100% and decode/encode not Auto** - The Display Commander brightness effect (DisplayCommander_Control.fx) is now enabled when decode or encode method is not Auto, even if brightness is 100%. This ensures the shader's decode → process → encode pass runs so manual color space settings are applied correctly. Details: ApplyDisplayCommanderBrightness in main_entry.cpp sets technique state using need_decode_encode_pass when swapchain_colorspace or brightness_colorspace is non-zero.

## v0.12.356
- **Advanced/Hotkeys SaveAll use setting lists** - SaveAll for the Advanced and Hotkeys tabs now iterates over setting lists instead of manually calling Save on each setting. Advanced tab uses a dedicated `GetSettingsToSave()` list (only settings that should be persisted); Hotkeys tab uses `GetAllSettings()`. Adding or removing a saved setting is done in one place. Details: advanced_tab_settings GetSettingsToSave(), SaveAll() loops; hotkeys_tab_settings SaveAll() uses GetAllSettings() after SyncHotkeySettingsFromParsed().
- **.NO_EXIT: block game exit for debugging** - Place a `.NO_EXIT` or `.NOEXIT` file (or any filename with that segment, e.g. `.NO_EXIT.off`) in the game executable directory to prevent the game from exiting. Useful when the game has crashed and you want to inspect state or attach a debugger. Exit attempts via ExitProcess, TerminateProcess (current process), or WM_CLOSE/WM_QUIT/WM_DESTROY on the last window are blocked and the independent settings UI is opened automatically if not already open. Details: `g_no_exit_mode`; ProcessAttach_CheckNoReShadeMode; process_exit_hooks (ExitProcess_Detour, TerminateProcess_Detour); window_proc_hooks (WM_CLOSE, WM_QUIT, WM_DESTROY suppressed when .NO_EXIT active).
- **.UI: start with independent UI open** - Place a `.UI` file (or `.UI.*`) in the game executable directory to have the independent settings window open automatically when the game starts (ReShade path only). Details: `g_start_with_independent_ui`; ProcessAttach_CheckNoReShadeMode; continuous_monitoring applies it on first tick.
- **PresentMon: defensive null and bounds checks** - Null and bounds validation added to avoid null pointer and OOB issues: `ProviderGuidByName` rejects null `provider_name`, caps provider iteration using buffer size and `TRACE_PROVIDER_INFO`, and skips entries with invalid `ProviderNameOffset`; `TryGetEventPropertyString` and `TryGetEventPropertyU64` return false when `event_record` is null; `WorkerThread` and `CleanupThread` return immediately when `manager` is null. Details: presentmon_manager.cpp.

## v0.12.355
- **PresentMon GetEtwSessionsWithPrefix: validation and SEH** - Enumeration of ETW sessions by prefix now validates `LoggerNameOffset` and caps session name length so corrupt or malicious ETW data cannot cause out-of-bounds reads. Per-session name reads are wrapped in SEH so one bad entry does not crash the addon. Details: presentmon_manager.cpp `GetEtwSessionsWithPrefix` — bounds check on offset, `wcsnlen_s` with max chars, __try/__except around name read and prefix compare.

## v0.12.354
- **PresentMon: SEH guard for worker ETW loop** - The PresentMon worker thread now runs the ETW main loop (PresentMonMain) under SEH. If an access violation or other SEH exception occurs inside StartTraceW, ProcessTrace, OpenTraceW, or other ETW/Windows APIs, the addon no longer crashes; the worker marks status as "Crashed", logs the exception code, and exits. OnEtwEventImpl also has a defensive null check for the event record. Details: `RunPresentMonMainSEHProtected()` in presentmon_manager.cpp/.hpp; `OnEtwEventImpl` null check.

## v0.12.353
- **Achievement sound not on startup** - The achievement notification sound no longer plays when the overlay first runs; it only plays when the unlocked count actually increases from a previously known value. Fixes a startup chime when "Play sound on new achievement" was on. Details: steam_achievement_cache.cpp SetSteamAchievementBumpFromUnlock only calls PlayAchievementSoundImpl when prev >= 0.
- **Steam API UI caching** - The Advanced tab Steam API section is more responsive: achievement count is fetched once per frame and reused, export presence and exports debug string are cached for 1 second, and last-unlocked achievement name lookup is cached until the achievement count changes. Reduces repeated Steam API and cache calls while the section is open. Details: advanced_tab.cpp Steam API block uses single GetSteamAchievementCountCached() result, 1 s TTL for GetSteamAchievementExportsDebug/IsSteamAPIExportPresent, and cached GetLastUnlockedAchievementInfo by (unlocked, total).

## v0.12.352
- **Play sound on new Steam achievement** - When a new Steam achievement is detected (counter increased), Display Commander can play a short system sound. Advanced tab → Steam API: new checkbox "Play sound on new achievement" (off by default) and "Test sound" button to preview the sound. Sound is played via winmm.dll PlaySoundW (SystemAsterisk), loaded dynamically so no static link to winmm. Details: advanced_tab_settings play_sound_on_achievement; steam_achievement_cache PlayAchievementSound/PlayAchievementSoundImpl, called from SetSteamAchievementBumpFromUnlock and TriggerSteamAchievementTestBump when the setting is on.

## v0.12.351
- **Textures subsection in Advanced tab** - Under "Unsupported/unfinished features", texture-related options (D3D11 vtable hooks, track loaded texture size, texture caching 2D/1D/3D, content hash cap, dump textures, and texture stats) are now grouped under a "Textures" collapsing sub-header, matching the structure of the Steam API subsection.
- **DLSS-fix: hook all affected NGX and Streamline APIs** - All 14 NGX and 6 Streamline APIs that need proxy→native conversion for DLSS-fix compatibility are now hooked. NGX: the six Init variants (D3D11/D3D12 Init, Init_Ext, Init_with_ProjectID) are enabled again; Shutdown1 and EvaluateFeature_C for D3D11/D3D12 were added with detours and call counters. Streamline: slSetD3DDevice, slSetTag, slSetTagForFrame, and slEvaluateFeature were added with detours and call counters. Details: globals.hpp NGXCounters (d3d11/d3d12_shutdown1_count, evaluatefeature_c_count); ngx_hooks.cpp types, Originals, Detours, InstallNGXHooks uncommented Init + new hooks; streamline_hooks.cpp slSetD3DDevice/slSetTag/slSetTagForFrame/slEvaluateFeature hooks and counters.
- **DLSS-fix subsection in Advanced tab** - Under "Unsupported/unfinished features", a new "DLSS-fix" collapsing section shows the state of each affected API: one line per API in the form `<API_NAME> HOOKED: true/false: <call count>`. Covers the 14 NGX and 6 Streamline APIs. Details: utils/dlss_fix_api_state.hpp (DLSSFixAPIEntry, getter declarations); GetDLSSFixNGXAPIEntries / GetDLSSFixStreamlineAPIEntries in ngx_hooks and streamline_hooks; advanced_tab.cpp DLSS-fix subsection.

## v0.12.350
- **Controller tab: WGI warning and Enable suppression button** - When Windows Gaming Input is not suppressed, the Controller tab now shows a warning that controller remapping for XInput may not work, with an "Enable suppression" button on the same line. Clicking the button enables the master switch and the appropriate game-type option (Unity or non-Unity) and reminds that a restart is needed. Details: xinput_widget.cpp warning text, SameLine, button handler.
- **Global settings subsection in Advanced tab** - A new "Global settings" collapsing header was added at the top of the Advanced tab. It contains a checkbox "Enable Windows Gaming Input suppression globally" that applies WGI suppression to all games. The value is stored in the Display Commander folder in `global_settings.toml` (same location as `hotkeys.toml`), so it is shared across games. When enabled, WGI is suppressed for every game without needing the per-game checkbox in the Controller tab. Details: config/global_settings_file.hpp and global_settings_file.cpp; display_commander_config routes `SuppressWgiGlobally` to the global file; advanced_tab_settings suppress_wgi_globally; DrawGlobalSettingsSection in advanced_tab.cpp; windows_gaming_input_hooks uses global_on in should_suppress logic.

## v0.12.349
- **Windows Gaming Input suppression: Controller tab checkbox, off by default** - A single "Suppress Windows Gaming Input" checkbox was added in the Controller tab. WGI suppression is now disabled by default; enable it and the game-type option (Unity or non-Unity) so games fall back to XInput when needed. The previous per-game-type options (Unity / non-Unity) remain and only take effect when the master switch is on. Details: `suppress_wgi_enabled` in advanced_tab_settings; hook logic in windows_gaming_input_hooks; checkbox and tooltip in xinput_widget (Controller tab). Defaults for `suppress_wgi_for_unity` and `suppress_wgi_for_non_unity_games` set to false.

## v0.12.348
- **Steam achievements: list and overlay improvements** - The Advanced tab Steam API section now shows a scrollable achievement list sorted by last unlocked (most recent first). The performance overlay always shows "X / Y achievements" when the achievement-unlock notification is active (in addition to the achievement name when available). Export debug in the Steam API tab reports which exports are present for achievements (SteamUserStats, SteamClient, SteamUser). The overlay no longer shows the "SteamUserStats export not found" line. Details: steam_achievements.hpp/cpp (GetSteamAchievementList, SteamAchievementEntry.unlock_time, sort by unlock time; GetSteamAchievementExportsDebug); advanced_tab achievement list + exports debug; main_entry OnSteamAchievementOverlay X/Y line and filtered debug.

## v0.12.347
- **Steam achievement count: background thread, at most once per second** - Steam achievement count is no longer queried on every overlay or UI frame. A dedicated background thread updates the count at most once per second; the overlay and Advanced tab read from this cache. Reduces per-frame Steam API calls and keeps the UI responsive. Details: `utils/steam_achievement_cache.hpp`, `steam_achievement_cache.cpp` with SRWLOCK-protected cache and lazy-started thread; `GetSteamAchievementCountCached()` used from main_entry overlay and advanced_tab.
- **Hooking into more slUpgradeInterface classes** - Streamline proxy factory hooking now covers additional interfaces returned by slUpgradeInterface (e.g. IDXGIFactory, IDXGIFactory1 and related), so CreateSwapChain/CreateSwapChainForHwnd go through the addon’s detours (logging and swapchain tracking) for more games using Streamline. Details: streamline_hooks.cpp slUpgradeInterface_Detour — QueryInterface for IDXGIFactory and hook of proxy factory vtable for D3D11/D3D12 device and swapchain creation.

## v0.12.346
- **Skip D3D12 hooks when ReFramework is detected** - When loading d3d12.dll, the addon no longer installs D3D12 device hooks if a ReFramework plugin module is present (any loaded module with "reframework\\plugins" in its path). Avoids conflicts when both Display Commander and ReFramework hook D3D12. Details: loadlibrary_hooks.cpp d3d12.dll branch uses HasReframeworkPluginModule() to skip InstallD3D12DeviceHooks.

## v0.12.345
- **Max queued frames for Use Reflex markers as FPS limiter** - Under "Use Reflex Latency Markers as fps limiter" a slider (0–5) was added for max queued frames. Value 5 is shown as "Game default". The setting is persisted as `reflex_fps_limiter_max_queued_frames`. Details: main_tab_settings reflex_fps_limiter_max_queued_frames; main_new_tab.cpp slider with tooltip.
- **FPS limiter setting for Frame Generation** - Added a new FPS limiter option for Frame Generation (DLSS-G): when enabled, the limiter hooks the Streamline proxy swap chain’s OnPresent so it limits real (native) frames. The checkbox appears in the FPS limiter section when native frame pacing is in sync.

## v0.12.344
- **Separate SL Proxy DXGI Swapchain hook type** - Streamline proxy swapchain hooks (sl_proxy_dxgi_swapchain / sl_proxy_dxgi_swapchain1) now use their own hook type `SL_PROXY_DXGI_SWAPCHAIN` instead of sharing `DXGI_SWAPCHAIN`. You can suppress only the Streamline proxy Present/Present1 hooks via `SlProxyDxgiSwapchainHooks=1` in `[DisplayCommander.HookSuppression]` without affecting main DXGI swapchain hooks. Details: HookType::SL_PROXY_DXGI_SWAPCHAIN; hook_suppression_settings suppress_sl_proxy_dxgi_swapchain_hooks / sl_proxy_dxgi_swapchain_hooks_installed; HookStreamlineProxyFactory and HookStreamlineProxySwapchain use the new type.

## v0.12.343
- **Fixed PCL stats decoding** - PCLStats ETW events from games (NVIDIA Reflex / Streamline) are now decoded correctly even when the TraceLogging payload no longer includes the event name in a descriptor. Marker and frame ID are read using the documented layout (metadata-first or payload-only), so latency markers are counted and the FPS limiter path works again. Details: pclstats_etw_hooks.cpp — `DecodePclStatsEvent()` handles Layout A and B; `DecodedPclStatsEvent`, `ReadMarkerFromDescriptor`, `ReadFrameIdFromDescriptor`, `ClassifyPclStatsEventName`.

## v0.12.342
- **Native frame pacing for FG: disabled by default** - The "Native frame pacing" option (limits native frame rate when Frame Generation / DLSS-G is active) is now off by default. You can still enable it in the FPS limiter section when native frame pacing is in sync if you want to try improved frame pacing with FG. Details: `use_reflex_markers_as_fps_limiter` default changed to false in main_tab_settings.

## v0.12.341
- **Window Control: Focus button** - A "Focus" button was added next to "Minimize Window" in the Main tab Window Control section. It brings the game window to the foreground and restores it if minimized (ShowWindow SW_RESTORE then SetForegroundWindow). Details: main_new_tab.cpp DrawWindowControls.
- **Window Control: Close button** - A "Close" button was added in the Main tab Window Control section. It requests a graceful close of the game window by posting WM_CLOSE (same behavior as the Games tab Stop button). Details: main_new_tab.cpp DrawWindowControls, PostMessageW(..., WM_CLOSE, 0, 0).

## v0.12.340
- **Standalone Settings window title: show current game** - The independent/standalone settings window title is now "Display Commander - \<game window title\> vX.Y.Z" (e.g. "Display Commander - Hollow Knight v0.12.340") when a game window is known (`g_last_swapchain_hwnd`). When no game window or no title is available it falls back to "Display Commander - Settings (No ReShade) vX.Y.Z". The title is updated each frame so it stays in sync if the game changes its window title. Details: cli_standalone_ui.cpp RunStandaloneSettingsUI — title built from GetWindowTextW(g_last_swapchain_hwnd), SetWindowTextW when title changes.
- **Standalone Settings (No ReShade): same tabs and order as in-game UI** - The "Display Commander - Settings (No ReShade)" window now shows the same tabs in the same order as the UI inside ReShade: Main, Games, Advanced, Hotkeys, Controller, Performance, Performance Overlay, Vulkan (Experimental), ReShade, NVIDIA Profile, Debug. The Games tab was previously missing; it is now included, and the ReShade (addons/shaders) tab was added. Tab order matches the in-game overlay for consistency. Details: cli_standalone_ui.cpp RunStandaloneSettingsUI tab bar; addons_tab.hpp include and DrawAddonsTab call.
- **Hotkeys in independent UI window** - Hotkeys (and exclusive key groups) now work when the independent settings window is focused, not only when the game is in foreground or the ReShade overlay is open. So you can use shortcuts (e.g. toggle overlay, Independent UI toggle, Win+Down) while the standalone settings window has focus. Details: ProcessHotkeys and ProcessExclusiveKeyGroups in hotkeys_tab.cpp treat "independent UI window is foreground" as an allowed condition (same as game in foreground or show_display_commander_ui); Hotkeys tab debug section shows "Independent UI window: In foreground" when applicable.

## v0.12.339
- **Independent UI hotkey: open/focus/minimize (no close)** - The Independent UI hotkey (default PgDn) now has three-way behavior instead of open/close: (1) if the independent window is not open, it opens and gets focus; (2) if the independent window is focused, it minimizes and focus returns to the game; (3) if the game (or another window) is focused, the independent window gets focus. The hotkey no longer closes the window—use the window’s X button or uncheck "Show independent window" in the Main tab to close. Details: hotkeys_tab.cpp independent_ui action uses g_standalone_ui_hwnd, GetForegroundWindow_Direct, g_last_swapchain_hwnd; ShowWindow_Direct(SW_MINIMIZE) and SetForegroundWindow for focus/minimize.
- **OpenGL FPS limiter: skip independent UI window** - When the FPS limiter uses the OpenGL swap-buffers path, swaps from the standalone independent settings window are no longer limited or counted as game presents. The addon resolves the window from the device context (WindowFromDC) and skips FPS limiter, present tracking, and frame-time recording when the swap belongs to the independent UI, so that window stays responsive. Details: wglSwapBuffers_Detour in opengl_hooks.cpp checks hwnd against g_standalone_ui_hwnd and bypasses ChooseFpsLimiter, g_last_opengl_swapbuffers_time_ns update, HandlePresentAfter, HandleOpenGLGPUCompletion, and OnPresentUpdateAfter2 for that window.
- **Independent UI: hotkey** - A new hotkey "Independent UI Toggle" (default: PgDown) opens or closes the standalone independent settings window from the Hotkeys tab. Only active when running under ReShade; you can change or clear the shortcut in the Hotkeys tab. Details: hotkeys_tab.cpp new definition independent_ui; hotkeys_tab_settings hotkey_independent_ui (default "pagedown"); action toggles show_independent_window and calls RequestShowIndependentWindow/CloseIndependentWindow.

## v0.12.338
- **Independent UI: fix closing** - Closing the independent settings window (X or Alt+F4) now correctly unchecks the "Show independent window" checkbox in the ReShade overlay, and the game no longer quits when that window is closed. The window-proc hook ignores the independent UI window so exit logic and other game-window handling are never applied to it. Details: WM_CLOSE in cli_standalone_ui WndProc sets show_independent_window to false when the window is DisplayCommanderSettingsUI and running in ReShade; ProcessWindowMessage in window_proc_hooks returns early for g_standalone_ui_hwnd so WM_CLOSE/WM_QUIT/WM_DESTROY never trigger OnHandleExit for that window.

## v0.12.337
- **Independent UI: more usable** - The standalone "Show independent window" is easier to use: (1) the settings window opens at a larger default size (1000×1600) so more content is visible without resizing; (2) the addon no longer injects overlays or game logic into that window—no performance overlay, present tracking, FPS limiter, or effect logic runs there, so it behaves like a separate settings app; (3) the Main tab tooltip for "Show independent window" shows the window HWND and full window stats (rect, size, class, style) when the window is open, using SetTooltipEx for readable wrapping. Details: default size constants `kStandaloneSettingsWindowDefaultWidth`/`Height` in cli_standalone_ui.cpp; no-inject list in `utils/no_inject_windows` (skip overlay + all ReShade HWND callbacks for independent UI); tooltip in main_new_tab.cpp.

## v0.12.336
- **RAM usage: show game (process) memory** - The Main tab and performance overlay now display RAM as **X (Y) / Z** MiB: X = system physical memory in use, Y = current process (game) working set, Z = total system RAM. This makes it easy to see both total system usage and how much the game is using. If process memory cannot be read, the display falls back to X / Z. Details: main_new_tab.cpp — GetProcessMemoryInfo(GetCurrentProcess(), WorkingSetSize) for Y; tooltip explains all three values.

## v0.12.335
- **Vulkan: re-enabled native frame pacing** - Native frame pacing (Reflex-style FPS limiting via Vulkan latency markers) is enabled again for Vulkan games. The addon can again use the NvLowLatencyVk and/or Vulkan loader paths to apply the FPS limiter when Reflex mode is selected, improving frame pacing on Vulkan. Details: Vulkan hooks and ChooseFpsLimiter integration for reflex_marker_vk_nvll / reflex_marker_vk_loader.

## v0.12.334
- **FPS limiter: show active entry points in tooltip** - Hovering over the "(src: …)" label next to FPS Limiter Mode now shows a list of all FPS limiter entry points (reflex_marker, dxgi_swapchain1, reshade_addon_event, etc.) with per-path status: **Active** (path currently applying the limiter), **OK** (path called in the last ~1s), or **-** (not called recently). Status text is color-coded (green for Active/OK, dimmed for inactive). Makes it easy to see which path is in use and which paths are available without opening the Experimental tab. Details: main_new_tab.cpp — tooltip uses BeginTooltip/EndTooltip with TextColored per line; status from g_chosen_fps_limiter_site and g_fps_limiter_last_timestamp_ns.

## v0.12.333
- **Multi-window exit fix** - TLDR: Ignores window close message if app has multiple windows. When the game has more than one window, closing one window (WM_CLOSE, WM_DESTROY, WM_QUIT) no longer triggers the addon exit handler; exit is only triggered when the last window is closed. Prevents premature shutdown when one of several game windows is closed. Details: window_proc_hooks.cpp — CountOtherProcessWindows() excludes the closing HWND and standalone UI; OnHandleExit only called when no other process windows remain.
- **Show independent window: setting-driven** - The "Show independent window" checkbox in the Main tab is now a persisted BooleanSetting. The checkbox only toggles the setting; the continuous monitoring thread opens or closes the standalone settings window based on that setting, so the window state stays in sync across restarts. Details: show_independent_window in main_tab_settings; main_new_tab uses CheckboxSetting only; continuous_monitoring per-second block calls RequestShowIndependentWindow/CloseIndependentWindow when setting and window state differ.

## v0.12.332
- **Show Independent window: fixed crash** - Opening the "Show independent window" option from the ReShade overlay no longer crashes. The standalone settings window and all related UI (performance overlay, Display Commander window, tab bar) now use the ImGui wrapper instead of calling ImGui directly, so the correct ImGui context is used and symbol/ABI clashes are avoided. Details: cli_standalone_ui.cpp (RunStandaloneSettingsUI, RunStandaloneGamesOnlyUI, DrawLauncherSettingsTab use ImGuiWrapperStandalone); main_entry.cpp (OnPerformanceOverlay_DisplayCommanderWindow, OnPerformanceOverlay_TestWindow, DrawCustomCursor use ImGuiWrapperReshade); new_ui_tabs.cpp TabManager::Draw and NewUISystem::Draw take IImGuiWrapper&; wrapper gains SetNextWindowBgAlpha, GetWindowPos, GetForegroundDrawList.

## v0.12.331
- **Auto-hide Windows taskbar: Window Control selector** - The auto-hide Windows taskbar option is now a three-way selector in the Window Control section: "No changes" (do not hide), "In foreground" (hide taskbar while game is in foreground), "Always" (always hide taskbar while game is running). Replaces the previous checkbox in the ADHD section. If you had the old checkbox enabled, choose "In foreground" for the same behavior. Details: `TaskbarHideMode` enum in globals.hpp; `taskbar_hide_mode` (ComboSettingEnum) in main_tab_settings; `UpdateTaskbarVisibility(in_foreground, mode)` in utils/taskbar_helper; UI in main_new_tab Window Control section.
- **Auto-hide Windows taskbar: recheck on every background update** - The auto-hide Windows taskbar feature now rechecks visibility whenever the continuous monitoring thread updates the game's foreground/background state, not only in the high-frequency block. The same UpdateTaskbarVisibility call is run after the per-second check_is_background() so that taskbar hide/show stays in sync with background status even when only the 1s path runs (e.g. before high-freq interval has elapsed). Details: continuous_monitoring.cpp — taskbar update block added after check_is_background() in the per-second block.
- **Auto-hide Windows taskbar (when in foreground)** - New option (now in Window Control as selector "No changes" / "In foreground" / "Always"). When "In foreground" or "Always" is selected, the Windows taskbar (main and secondary monitors) is hidden accordingly and shown again when appropriate or when the addon unloads. Details: `taskbar_hide_mode` in main_tab_settings; `utils/taskbar_helper` (UpdateTaskbarVisibility, RestoreTaskbarIfHidden); exit_handler calls RestoreTaskbarIfHidden.
- **Main tab DXGI subsection: Force Flip Discard upgrade** - When the game uses FLIP_SEQUENTIAL, a new "DXGI" subsection appears under Display Settings with an option "Force Flip Discard upgrade". When enabled, the addon upgrades the swap chain to FLIP_DISCARD in OnCreateSwapchainCapture2 (better frame pacing; requires restart). Status line shows "Upgrade applied (FLIP_SEQUENTIAL -> FLIP_DISCARD)" when the upgrade was done. The option is only shown when the last swap chain desc (pre-modification) was FLIP_SEQUENTIAL. Details: `g_last_swapchain_desc_pre` / `g_last_swapchain_desc_post` store desc before/after create; `g_force_flip_discard_upgrade_done` for status; main_tab_settings `force_flip_discard_upgrade`; swapchain_events.cpp FLIP_SEQUENTIAL block; main_new_tab.cpp DrawDisplaySettings_DXGI.

## v0.12.330
- **NvAPI_D3D_SetLatencyMarker: null-argument guard** - The NVAPI latency marker detour now returns early when the device or params pointer is null, forwarding the call to the original API instead of processing. Avoids potential crashes or undefined behavior when callers pass invalid arguments. Details: nvapi_hooks.cpp NvAPI_D3D_SetLatencyMarker_Detour.
- **Advanced tab: remove Enable flip chain checkbox** - The "Enable flip chain" option has been removed from the HDR Display Settings section in the Advanced tab. Details: advanced_tab.cpp DrawHdrDisplaySettings.

## v0.12.329 (2026-03-07)
- **Game default overrides: log once per process** - The "resource not found", "checking against exe", and "No game default override" messages are now emitted at most once per process to avoid log spam when the embedded resource is missing or when many callers check overrides. Details: default_overrides.cpp — atomic flags in LoadFromResource (per failure type) and in EnsureLoaded (exe check block).

## v0.12.328
- **Brightness/AutoHDR ReShade paths: remove when unchecked** - Unchecking "Enable Brightness, AutoHDR and ReShade paths" now removes the Display Commander Shaders and Textures paths from ReShade's EffectSearchPaths and TextureSearchPaths (previously they were only not re-added). ReShade config is updated immediately when the checkbox is toggled. Tooltip updated to state that paths are removed when off. Details: `OverrideReShadeSettings_RemoveDisplayCommanderPaths` in main_entry.cpp; OverrideReShadeSettings calls add or remove based on setting; UI invokes OverrideReShadeSettings on checkbox change; addon.hpp declares OverrideReShadeSettings for UI.

- **Auto color space: DXGI format, skip when already set, debug log** - Auto color space now reads the back buffer format from the DXGI swap chain (GetDesc or GetDesc1) instead of ReShade’s cached swapchain desc, so the correct format is used even when the desc is out of sync. The addon only calls SetColorSpace1 when the current color space does not already match the desired one: it stores the last set color space on the swap chain via SetPrivateData (GUID kDcSwapChainColorSpace) and skips apply when GetPrivateData shows it already matches. Before applying, a debug log line prints the reason (no stored color space, stored size mismatch, or stored color space does not match desired) and the desired vs stored values to help diagnose issues. Details: `AutoSetColorSpace`, `SetSwapChainColorSpace` in swapchain_events.cpp.

## v0.12.327
- **Advanced tab: Unsupported features section** - D3D11 vtable hooks, texture tracking, texture caching (1D/2D/3D), content hash cap, dump textures, and texture stats are now grouped under a collapsible "Unsupported features" header at the bottom of the Advanced tab. Behavior unchanged; only UI location and grouping changed. Details: advanced_tab.cpp DrawAdvancedTabSettingsSection.

## v0.12.326
- **Texture cache: separate 1D/2D/3D stats** - Texture cache stats are now reported per dimension. Advanced tab and performance overlay (Tex stats) show lookups, hit, miss, entries, and stored MiB for 1D, 2D, and 3D caches separately. Details: `TextureCacheDimStats`, `texture_cache_1d`/`texture_cache_2d`/`texture_cache_3d` in `TextureTrackerStats`; dimension-specific record functions (e.g. `TextureCacheLookupRecord1D`); `texture_tracker.hpp`/`texture_tracker.cpp`; Advanced tab and main_new_tab overlay UI.

## v0.12.324
- **Dump textures to DDS (fixed texture dumping)** - Optional "Dump textures" checkbox in the Advanced tab (off by default). When enabled, dumping is passive: only when CreateTexture2D adds a **new** texture to the 2D cache (i.e. cache insert, not on cache hit). Requires D3D11 Texture Caching (2D) and vtable hooks. Files are written to a `dumped_textures` subfolder in the **current game folder** (directory of the process executable) as .dds (DX10 header). Filenames use the texture cache key (content hash), e.g. `tex2d_<16-char-hex>.dds`, so identical content overwrites the same file. 2D texture pixel data is written correctly (D3D11 sets SysMemSlicePitch to 0 for 2D textures; dump uses SysMemPitch × Height for the data size). Details: `dump_textures_enabled`; dump runs inside the TextureCachePut success block in CreateTexture2D_Detour; path from GetCurrentProcessPathW().parent_path() / "dumped_textures"; `utils/dds_texture_dump.cpp` DumpTexture2DToDDS.

## v0.12.326
- **Texture cache key: all subresources and SysMemSlicePitch** - The D3D11 texture cache key now hashes all subresources (MipLevels × ArraySize), not just the first, so multi-mip and texture-array textures get correct keys and no longer risk wrong cache hits. Per-subresource slice size uses SysMemSlicePitch when set, with fallback to SysMemPitch × mip height when zero. Fixed typo `cacheabel` → `cacheable` in the CreateTexture2D detour. Details: `HashTexture2DCacheKey` in d3d11_device_hooks.cpp.
- **dbghelp_loader: include windows.h before dbghelp.h** - Fixed include order in dbghelp_loader.hpp so <windows.h> is included before <dbghelp.h>; dbghelp.h requires Windows types (PSTR, HANDLE, etc.). Resolves Clang build failures. Details: utils/dbghelp_loader.hpp.
- **download_dc_as_addon.bat** - New script in `scripts/dc_service/` that downloads the latest Display Commander addon builds (zzz_display_commander.addon64 and .addon32) from the latest_build release. Only downloads when the release asset is newer (checks via HTTP HEAD: ETag or Last-Modified+Content-Length). Can copy the addon as dc_installer64.dll and run SetupDC via rundll32. Uses curl when available (Windows 10+), falls back to PowerShell.

## v0.12.325
- **Stack trace PDB indicator** - Each line in logged stack traces now shows whether symbol/line info came from a PDB for that frame: `[pdb]` when line information was resolved (SymGetLineFromAddr64 succeeded), `[no pdb]` otherwise. Helps see which modules have debug symbols loaded when diagnosing crashes. Details: `utils/stack_trace.cpp` — per-frame `has_pdb` from GetSourceInfo result, suffix appended to each frame line.

## v0.12.324
- **PresentMon OnEtwEvent: fix C2712 (__try and object unwinding)** - MSVC error C2712 ("Cannot use __try in functions that require object unwinding") is resolved by moving the ETW event body into `OnEtwEventImpl` and keeping `OnEtwEvent` as a thin wrapper that only uses `__try`/`__except` with no C++ objects with destructors. This allows the GitHub (MSVC) build to succeed; behavior and SEH handling are unchanged. Details: `presentmon_manager.cpp` / `presentmon_manager.hpp` — `OnEtwEventImpl` holds CALL_GUARD and the former __try body; `OnEtwEvent` calls it inside __try/__except.

## v0.12.323
- **Brightness and AutoHDR tooltips use SetTooltipEx** - Long tooltips in the Brightness and AutoHDR section now use SetTooltipEx (800px wrap) so they wrap instead of stretching off-screen. Covers the section master switch, Brightness %, colorspace, Swapchain HDR Upgrade, HDR mode, RenoDX, AutoHDR Perceptual Boost, HDR10/scRGB color fix, Auto HDR strength, and Misc (Gamma, Contrast, Saturation, Hue). Details: main_new_tab.cpp.

## v0.12.322
- **Brightness and AutoHDR section master switch** - A checkbox "Enable Brightness, AutoHDR and ReShade paths" (default on) at the top of the Brightness and AutoHDR section controls the whole block: when off, Brightness, AutoHDR, and all related controls are disabled, and Display Commander no longer adds global shader/texture paths (EffectSearchPaths, TextureSearchPaths) to ReShade config. Tooltip explains the behavior; an "Open Shaders/Textures folder" button opens the DC ReShade root folder. Details: `brightness_autohdr_section_enabled` in main_tab_settings; gating in ApplyDisplayCommanderBrightness, ApplyDisplayCommanderAutoHdr, OverrideReShadeSettings_AddDisplayCommanderPaths; UI in main_new_tab.cpp with BeginDisabled/EndDisabled; GetDisplayCommanderReshadeRootFolder() in general_utils for the folder path.

## v0.12.321
- **SetTooltipEx: tooltips with configurable wrap width** - Added `SetTooltipEx` to the base ImGui wrapper so tooltips can use a maximum text width (default 800px), making long tooltips wrap instead of stretching across the screen. Use `imgui.SetTooltipEx("text")` for default width or `imgui.SetTooltipEx(width, "text")` for a custom width. The "When on: one set of 4 sliders..." (XInput) and "Override DXGI Present SyncInterval..." (Main tab) tooltips now use SetTooltipEx. Details: `imgui_wrapper_base.hpp` (SetTooltipExV + overloads), ReShade and standalone implementations.

## v0.12.320
- **PresentMon ETW tracing defaults to off** - The "Enable PresentMon tracing" setting now defaults to false so ETW tracing is off until the user enables it. Details: `enable_presentmon_tracing` in advanced_tab_settings.cpp.
- **Texture stats** - When texture tracking is enabled (Advanced tab), stats show texture count, total/peak memory, and in the overlay: min unique keys, lookups, cache hit, cache miss, entries, cache stored (MiB). Skip reasons (no init, track off, cache off, ppNull, key0, size0) explain why CreateTexture2D did not attempt a cache lookup. Details: texture_tracker, advanced_tab.cpp, main_new_tab.cpp.
- **Texture caching 2D** - Optional D3D11 CreateTexture2D cache (Advanced tab, off by default): cacheable textures (with initial data) are stored by content hash; no per-texture size limit, no eviction. A subsequent CreateTexture2D with the same (desc + initial data) returns the cached texture. Normalized desc hashing; cache-hit handouts are added to the tracker so Release is tracked correctly. Details: d3d11_device_hooks.cpp, TextureCacheGet/Put, HashTexture2DDescNormalized, `d3d11_texture_caching_enabled`.

## v0.12.319
- **Enable D3D11 vtable hooks (Advanced tab)** - Added a checkbox "Enable D3D11 vtable hooks (HookD3D11Device)" in the Advanced tab, placed just above "Track loaded texture size", off by default. This controls installation of D3D11 device vtable hooks (e.g. CreateTexture2D) and is required for D3D11 texture stats. If "Track loaded texture size" is enabled without this option, the UI shows a warning. Details: `enable_dx11_vtable_hooks` in advanced_tab_settings; HookD3D11Device called from api_hooks (D3D11CreateDeviceAndSwapChain, D3D11CreateDevice, D3D11On12CreateDevice) and swapchain_events when enabled.

## v0.12.318
- **Texture stats: total memory, peak, cache misses on overlay and Advanced tab** - Performance overlay and Advanced tab now both show total memory used, peak memory used, and total cache misses for the texture tracker. The Main tab "Tex stats" overlay checkbox is shown only when Advanced → "Track loaded texture size" is enabled, so the overlay option does not appear when texture tracking is off. Details: overlay block in `main_new_tab.cpp` shows current/peak MiB and cache misses; Advanced tab line extended with "Cache misses"; Tex stats checkbox wrapped in `texture_tracking_enabled` check.

- **PresentMon OnEtwEvent: SEH guard and full error capture** - The ETW event callback `OnEtwEvent` is now wrapped in `__try`/`__except` so access violations and other SEH exceptions during event parsing do not crash the addon; the faulty event is skipped and a warning is logged. A call guard (`CALL_GUARD`) was added so this callback is tracked for crash reporting. All SEH exception codes are captured and logged with both the raw code (hex) and a readable name for known types (e.g. ACCESS_VIOLATION, STACK_OVERFLOW). Details: `presentmon_manager.cpp` — `OnEtwEvent` with CALL_GUARD, __try/__except, and GetExceptionCode() switch for exception names.

## v0.12.317
- **Texture memory tracking (optional)** - Optional feature (off by default) that tracks the size of loaded D3D11 textures and hooks their `IUnknown::Release`. When enabled in the Advanced tab, stats show current texture count, current memory (MB), and peak memory with a reset button. Only textures created after enabling are tracked. Details: `utils/texture_tracker.hpp` / `texture_tracker.cpp`; D3D11 CreateTexture1D/2D/3D detours and per-type Release hooks in `hooks/d3d11/d3d11_device_hooks.cpp`; Advanced tab setting `texture_tracking_enabled` and stats UI in `ui/new_ui/advanced_tab.cpp`.
- **Texture tracker miss stats and performance overlay** - Texture tracker records "misses" (Release when the texture was not in the map). Total misses and misses-per-second (exponential moving average, geometric decay 0.9) are exposed. Main tab performance overlay has a "Tex stats" checkbox; when enabled the overlay shows total texture misses and misses/s. Details: `TextureTrackerStats.total_misses`, `misses_per_sec_ema`; `RecordMiss()` in `utils/texture_tracker.cpp`; `show_overlay_texture_stats` and overlay line in `main_new_tab.cpp`.

## v0.12.316 (2026-03-06)
- **IsLoadedWithDLLExtension** - Loader mode now runs only when Display Commander was loaded as a proxy DLL (e.g. dxgi.dll, d3d11.dll) — i.e. the module filename ends with .dll. When loaded as the ReShade addon (.addon64/.addon32), the loader path is skipped. Details: `utils/dc_load_path.hpp` / `dc_load_path.cpp` — `IsLoadedWithDLLExtension(void* h_module)`; `main_entry.cpp` uses it to gate the loader-only branch.
- **Auto color space: skip when RenoDX addon is loaded** - When a ReShade addon whose path contains "renodx-" (e.g. renodx-silenthill2remake.addon64) has been detected, the HDR10/scRGB auto color space fix no longer runs, avoiding conflicts with RenoDX’s own color handling. Details: `AutoSetColorSpace` in `swapchain_events.cpp` returns early when `g_is_renodx_loaded` is true (set when `IsRenoDxAddonPath` succeeds in loadlibrary hooks).

## v0.12.315 (2026-03-06)
- **ID3D11Device vtable indices corrected** - D3D11 device vtable indices now match the Windows SDK: in d3d11.h, ID3D11Device inherits only from IUnknown, so CreateBuffer is index 3, CreateTexture2D is 5, CreateDepthStencilView is 10. Previously wrong indices could hook the wrong methods. Details: `d3d11_vtable_indices.hpp` — indices and static_asserts updated to SDK order.
- **D3D11 device hooks in all creation APIs** - D3D11 device vtable hooks (e.g. CreateTexture2D logging) are now installed when the device is created via `D3D11CreateDevice` or `D3D11On12CreateDevice`, not only `D3D11CreateDeviceAndSwapChain`. Games that use the former APIs now get the same device hooks. Details: `api_hooks.cpp` — `HookD3D11Device(*ppDevice)` added on success in `D3D11CreateDevice_Detour` and `D3D11On12CreateDevice_Detour`.
- **api_hooks: add d3d11_device_hooks include** - Fixed compile error "No member named 'd3d11' in namespace 'display_commanderhooks'" by including `d3d11/d3d11_device_hooks.hpp` in `api_hooks.cpp`.

## v0.12.314 (2026-03-05)
- **Don't set colorspace to sRGB on failure** - When SetColorSpace1 fails, the addon no longer falls back to sRGB; it logs the error and returns.

## v0.12.313 (2026-03-05)
- **D3D11On12CreateDevice hook** - Display Commander now hooks `D3D11On12CreateDevice` in d3d11.dll in addition to `D3D11CreateDevice` and `D3D11CreateDeviceAndSwapChain`. Games that create a D3D11 device on top of D3D12 (D3D11on12) are now intercepted for debug layer, logging, and DXGI factory hook installation, matching ReShade’s coverage. Details: `api_hooks.hpp` / `api_hooks.cpp` — `D3D11On12CreateDevice_pfn`, detour, and install in `InstallD3D11DeviceHooks`; `#include <d3d11on12.h>`.

## v0.12.312
- **DXGI factory vtable enum and CreateSwapChainForComposition hook** - Factory vtable indices are now a single enum (`IDXGIFactoryVTable`) covering IDXGIFactory, IDXGIFactory1, and IDXGIFactory2, aligned with ReShade’s indices (CreateSwapChain 10, CreateSwapChainForHwnd/CoreWindow 15/16, CreateSwapChainForComposition 24). IDXGIFactory2::CreateSwapChainForComposition is hooked so swap chains created for composition (e.g. WinUI/XAML) are tracked and hooked like other factory-created swap chains. Details: `dxgi_present_hooks.hpp` enum; `dxgi_present_hooks.cpp` HookFactory + CreateSwapChainForComposition detour.

## v0.12.311
- **HookFactory: ComPtr, single hook, CreateSwapChainForHwnd/CoreWindow** - HookFactory now uses ComPtr for IDXGIFactory and IDXGIFactory1 so interfaces are released correctly and use-after-free is avoided. Factory hooks are installed only once per process via a static flag. Hooking of IDXGIFactory1::CreateSwapChainForHwnd and CreateSwapChainForCoreWindow is re-enabled so swapchain creation through these paths is tracked. Details: `dxgi_present_hooks.cpp` HookFactory.

## v0.12.310
- **Factory hook crash fix** - Fixed a crash that could occur when hooking into the DXGI factory. Details: `api_hooks.cpp`, `dxgi_present_hooks.cpp` / `dxgi_present_hooks.hpp`.

## v0.12.309 (2026-03-05)
- **CreateDXGIFactory2 fix** - The CreateDXGIFactory2 hook no longer forces IDXGIFactory7 for every caller. It only overrides the requested interface to IDXGIFactory2 when the application asks for IDXGIFactory or IDXGIFactory1; for IDXGIFactory2 and newer (through IDXGIFactory7) the requested interface is passed through to the real API. This avoids breaking applications that expect a specific factory version. Details: `api_hooks.cpp` — use requested riid unless highest_rrid_found <= 1, then override to IDXGIFactory2; removed E_NOINTERFACE for unknown interfaces and forced upgrade to Factory7.

## v0.12.308 (2026-03-05)
- **DXGI hooked by default when loading before ReShade (breaking change)** - When Display Commander loads before ReShade, the addon now hooks into DXGI by default so display and swapchain features work correctly. Previously this path could skip hooking; the new behavior may affect load order or compatibility with other injectors. Details: `api_hooks.cpp` — early return only when `g_hooked_before_reshade` is set.

## v0.12.307 (2026-03-05)
- **Color space default** - The default for the Main tab **Color Space** (brightness/output encode) setting is now **Auto** instead of scRGB(default), so new installs and resets match pipeline behavior by default.

## v0.12.306 (2026-03-05)
- **Dynamic Vibrance - Enable in NVIDIA Control** - Added the NVIDIA driver setting **Dynamic Vibrance - Enable** (0x00980880, group "0.2.0 - Graphic | Post-Process") as a checkbox in the Main tab **NVIDIA Control** → RTX HDR section. When **On**, the two sliders **RTX Dynamic Vibrance - Saturation** and **RTX Dynamic Vibrance - Value** are shown; when **Off**, those sliders are hidden. A tooltip warns that enabling globally affects normal apps and may cause graphic bugs. Details: `nvpi_reference.hpp` NVPI_RTX_DYNAMIC_VIBRANCE_ENABLE_ID; `nvidia_profile_search.cpp` new SettingData entry, `GetRtxHdrSettingIds()`; `main_new_tab.cpp` checkbox + conditional visibility for the two vibrance sliders.

## v0.12.305 (2026-03-05)
- **NVIDIA profile FPS limit moved to NVIDIA Control** - The FPS limiter mode no longer includes "NVIDIA Profile (driver FPS limit)". Driver-based FPS limiting is now configured in the Main tab under **NVIDIA Control**: use the "FPS limit (driver profile)" combo to set the value in the NVIDIA profile for the current game. Restart the game for the change to take effect. Details: removed `FpsLimiterMode::kNvidiaProfile`; FPS limit (driver) UI moved from FPS limiter section to NVIDIA Control; `main_tab_settings`, `main_new_tab`, `swapchain_events` updated.

## v0.12.304 (2026-03-05)
- **Ref settings migration: single source of truth** - All main-tab, advanced-tab, and streamline-tab settings that used "Ref" types (storing values in global atomics) now use non-Ref types and store values directly in the setting object. Main tab: scanline offset, vblank divisor, FPS limits, vsync/prevent-tearing, audio volume/mute/background, no-render/no-present in background, CPU cores, brightness/colorspace/gamma/contrast/saturation/hue, auto HDR strength, and window aspect width now use `IntSetting`/`FloatSetting`/`BoolSetting`/`ComboSetting`; readers use `settings::g_mainTabSettings.<name>.GetValue()` or `SetValue()`. Removed the corresponding global atomics and `s_aspect_width` (replaced by `window_aspect_width.GetValue()`). Advanced tab: shortcut toggles and Reflex (auto-configure, logging, suppress native) are now `BoolSetting`; streamline tab: DLSS override checkboxes are now `BoolSetting`. Added `IntSetting::SetMax()` for the CPU cores slider. No user-visible behavior change; settings load/save and UI work as before.
- Details: `settings_wrapper.hpp` — `IntSetting::SetMax`; `main_tab_settings` / `advanced_tab_settings` / `streamline_tab_settings` — Ref→non-Ref, atomics removed; all readers (swapchain_events, latent_sync_limiter, audio_management, continuous_monitoring, hotkeys_tab, main_new_tab, swapchain_tab, input_remapping, reflex_manager, general_utils, etc.) updated to use settings object.

## v0.12.303 (2026-03-05)
- **Sekiro HDR fix** - Fixed HDR handling for Sekiro: Shadows Die Twice.
- **Combo enum settings: store in settings, not globals** - All main-tab combo enum settings (Window Mode, Reflex modes, Input Blocking, Frame Time Mode, Screensaver Mode, Log Level) now use `ComboSettingEnum` and store their value directly in the setting object instead of syncing to global atomics. Callers read via `settings::g_mainTabSettings.<name>.GetValue()` or helpers `GetCurrentWindowMode()` and `GetMinLogLevel()`. Removed `ComboSettingEnumRef` and the global atomics `s_window_mode`, `g_min_log_level`, `s_keyboard_input_blocking`, `s_mouse_input_blocking`, `s_gamepad_input_blocking`, `s_screensaver_mode`, `s_onpresent_reflex_mode`, `s_reflex_limiter_reflex_mode`, `s_reflex_disabled_limiter_mode`, `s_frame_time_mode`. Details: `settings_wrapper.hpp`/`.cpp` — added `ComboSettingEnum` and `ComboSettingEnumWrapper`, removed `ComboSettingEnumRef`; `main_tab_settings` and all readers updated.

## v0.12.302 (2026-03-05)
- **PresentMon on by default** - PresentMon (ETW-based present and flip mode tracking) is now enabled by default when you open the addon, so flip mode and present stats are available without clicking to enable. You can still turn it off in the Main tab if needed.

## v0.12.301 (2026-03-05)
- **Game default overrides: fixed loading** - Per-game defaults were not applied in the TOML-based path because nested tables were parsed incorrectly; the loader now recursively collects leaf tables and builds exe/section keys correctly, so overrides load and apply for matching games. Details: `config/default_overrides.cpp` — `CollectLeafTables`; diagnostic logging (exe checked, resource load result, bounded format for exe name).
- **Game default overrides: window_mode and combo settings** - Combo/enum settings (e.g. Window Mode) now use game default overrides when the key is missing in config: load uses `get_config_value_or_default`, and **Reset to default** uses the effective default (override or constructor default) so reset no longer reverts to 0. Details: `ComboSettingEnumRef::Load()` and `GetDefaultValue()` in `settings_wrapper.cpp`; `window_mode` display name in `default_overrides.cpp`.

## v0.12.300 (2026-03-05)
- **PresentMon exception handling** - PresentMon paths are now wrapped in try-catch so exceptions do not crash the addon. `CreateAndStartPresentMon` and `StopAndDestroyPresentMon` catch and log; `StartWorker` catches during thread setup and leaves manager in a consistent "not running" state; `WorkerThread` catches so a thrown exception in the ETW loop is logged and the thread exits cleanly with status "Crashed"; `EtwEventRecordCallback` catches so a bad event does not propagate to ETW; `CleanupThread` catches so one failed cleanup iteration does not kill the thread. Details: `presentmon_manager.cpp` — exception handling in all entry points and callbacks.
- **CALL_GUARD rename** - Renamed macro `RECORD_DETOUR_CALL` to `CALL_GUARD` everywhere (detour call-site tracking for crash reports). Behavior unchanged.

## v0.12.299 (2026-03-05)
- **PresentMon ETW: thread-safe flip state and debug info** - Fixed a use-after-free when the UI read PresentMon flip state or debug info while the ETW callback was updating the same strings. All shared string state is now stored in `std::atomic<std::shared_ptr<const std::string>>`; readers load the shared_ptr and copy the string, so no pointer is used after the writer updates. PresentMonFlipState and PresentMonDebugInfo are filled safely from this storage. EventTypeEntry string fields use the same pattern. Details: `presentmon_manager.hpp` / `presentmon_manager.cpp` — raw `std::string*` atomics replaced with `shared_ptr<const std::string>`; no `delete` in callback path.

## v0.12.298 (2026-03-05)
- **D3D9 FlipEx: fixed log noise for non-D3D9 games** - Fixed unnecessary logging when the game does not use D3D9. The D3D9 to D3D9Ex upgrade path now returns early for DX11/DX12/Vulkan/etc., so "OnCreateDevice" and "D3D9 to D3D9Ex upgrade disabled" are only printed for D3D9 games. Details: `swapchain_events.cpp` `OnCreateDevice` early return before logging for non-D3D9.
- **D3D9 API version constants** - Replaced magic values 0x9000 and 0x9100 with `display_commander::D3D9ApiVersion` enum (D3D9, D3D9Ex) in `utils/d3d9_api_version.hpp`. Used in swapchain_events, main tab, and experimental tab for create_device version and UI. Details: `utils/d3d9_api_version.hpp`; `swapchain_events.cpp`, `main_new_tab.cpp`, `experimental_tab.cpp`.

## v0.12.297 (2026-03-05)
- **Flip / PresentMon label** - When PresentMon is off, the Main tab Flip line now shows "(click to enable)" instead of "(enable PresentMon if needed)" for the clickable link that enables PresentMon.

## v0.12.296 (2026-03-05) IDXGISwapChain3::SetColorSpace1 returned
- **Wine/Proton detection** - Wine detection is now done on first use and cached inside a function (`IsUsingWine()`), instead of using a global variable set at DLL load. Callers no longer depend on init order; behavior is unchanged for users (audio and per-channel volume still skip under Wine when unsupported).

## v0.12.295 (2026-03-05)
- **Vertical Sync in NVIDIA profile and NVIDIA Control** (placeholder to align changelog with version; see Unreleased for latest) - **Vertical Sync** (0x00A879CF, group "2 - Sync and Refresh") option labels and group are aligned with NvidiaProfileInspectorRevamped CustomSettingNames.xml: Force off, Force on, Fast Sync, Use the 3D application setting, 1/2–1/4 Refresh Rate. The setting appears in the NVIDIA Profile tab (Important list) and on the Main tab under **NVIDIA Control** → Low latency (combo + Default when set). Details: `nvidia_profile_search.cpp` Vertical Sync entry + `GetRtxHdrSettingIds()`; `nvpi_reference.hpp` NVPI_VSYNCMODE_ID; `main_new_tab.cpp` Low latency subsection.

## v0.12.294 (2026-03-05)
- **NVIDIA Control layout (Main tab)** - RTX HDR and Low latency controls use consistent widths: RTX HDR sliders (Contrast, Middle Grey, Peak Brightness, Saturation, RTX Dynamic Vibrance Saturation/Value) have a 300px label column and 500px slider width; Ultra Low Latency and Vertical Sync selectors are 500px wide and start at 500px/600px label column; Max pre-rendered frames slider is 500px wide. Details: `main_new_tab.cpp` `nvidia_slider_label_width`, `nvidia_slider_width`, `low_latency_ull_label_width`, `low_latency_slider_width`, ULL combo width in `draw_combo_or_checkbox`.
- **NVIDIA profile "Default" only when value is set** - Every NVIDIA profile setting (Main tab NVIDIA Control and NVIDIA Profile tab) now shows a **Default** control only when the value is set in the profile. Clicking **Default** removes the setting from the profile (unsets it) so the driver uses the global default. When the value is not set, **Default** is hidden. Applies to combo/checkbox settings and to all sliders (RTX HDR Contrast, Middle Grey, Peak Brightness, Saturation; RTX Dynamic Vibrance Saturation/Value; Max pre-rendered frames). Details: `main_new_tab.cpp` `draw_combo_or_checkbox` and each slider; `nvidia_profile_tab_shared.cpp` Important settings and All driver settings table.
- **RTX Dynamic Vibrance in NVIDIA profile** - Two new NVIDIA driver profile settings are supported: **RTX Dynamic Vibrance - Saturation** (0x00ABAB13) and **RTX Dynamic Vibrance - Value** (0x00ABAB22), both in group "0.2.1 - Graphic | HDR". Each has values 0–100 (steps 0, 5, …, 100) plus Custom (0-100). They appear in the NVIDIA Profile tab (Important list) and on the Main tab under **RTX HDR** when RTX HDR is enabled, as 0–100 sliders. Details: `nvpi_reference.hpp` new IDs; `nvidia_profile_search.cpp` `k_settings_data` +2 entries, `GetRtxHdrSettingIds()`; `main_new_tab.cpp` sliders for both.
- **NVIDIA Control UI redesign (Main tab)** - The Main tab **NVIDIA Control** section is now grouped into three subsections (like "DLSS indicator (Registry)"): **Smooth Motion**, **RTX HDR**, and **Low latency**. RTX HDR - Enable and Smooth Motion - Enable are checkboxes; RTX HDR tuning (Contrast, Middle Grey, Peak Brightness, Saturation) is shown only when RTX HDR is enabled and uses sliders. Max pre-rendered frames is a 0–8 slider in the Low latency subsection. Ultra Low Latency (CPL State, Enabled) remain combos in Low latency. Use global (Default) and Default buttons are kept. Details: `main_new_tab.cpp` — flat table replaced with TreeNodeEx subsections; spec: `docs/specs/nvidia_control_ui_redesign.md`.

## v0.12.293 (2026-03-05)
- **Freestyle Filters - Enable in NVIDIA profile and NVIDIA Control** - The NVIDIA driver setting for enabling Freestyle filters (HexSettingID 0x1075D972, same as Ansel enable) is now exposed as **Freestyle Filters - Enable** with group "0.2.1 - Graphic | HDR" in the NVIDIA Profile tab (advanced list) and in Main tab NVIDIA Control. Matches NvidiaProfileInspectorRevamped CustomSettingNames.xml. Details: `nvidia_profile_search.cpp` — renamed "Ansel enable" entry to "Freestyle Filters - Enable", added `group_name`, normalized option hex values.

## v0.12.292 (2026-03-05)
- **NVIDIA Control: restart warning** - When you change any setting in the Main tab **NVIDIA Control** section (combo, Use global, or Default), or change the FPS limit via **NVIDIA Profile** FPS limiter mode, a warning is shown: "Restart the game for profile changes to take effect." Details: `main_new_tab.cpp` file-scope `s_nvidiaProfileChangeRestartNeeded`, set on successful SetProfileSetting/DeleteProfileSettingForCurrentExe and SetProfileFpsLimit; warning shown below the NVIDIA Control table and below the driver FPS combo in FPS limiter section.

## v0.12.291 (2026-03-05)
- **Internal DRS_RestoreProfileDefaultSetting** - Loader now resolves internal (0x7DD5B261) and public (0x53F0381E) RestoreProfileDefaultSetting; wrapper `DRS_RestoreProfileDefaultSetting(p, hSession, hProfile, settingId)` prefers internal. Not yet used (Default button still uses SetProfileSetting to default value). NPI GetDelegate pattern.
- **Internal DRS_GetSettingNameFromId** - Setting name lookup now uses the internal NVAPI (0x1EB13791) when available, with fallback to public (0xD61CBE6E). Matches NvidiaProfileInspectorRevamped. Details: `nvapi_loader` DRS_GetSettingNameFromIdInternal + wrapper; all GetSettingNameFromId call sites use the wrapper.
- **Internal DRS_DeleteProfileSetting for unset** - "Use global (Default)" / unset now uses the internal NVAPI delete-setting API (0xD20D29DF) when available, with fallback to the public API (0xE4A26362). Some settings cannot be unset with the public API alone (NvidiaProfileInspectorRevamped uses the same internal API). Details: `nvapi_loader` queries both, `DRS_DeleteProfileSetting()` wrapper prefers internal then public; `nvidia_profile_search.cpp` calls the wrapper.
- **Use global (Default) for NVIDIA profile settings** - Each NVIDIA profile setting now has a **Use global (Default)** option in the dropdown (like the NVIDIA app). Selecting it removes the setting from the profile so the driver uses the global default. When a setting is not in the profile, the UI shows "Use global - X (Default)" where X is the default value (e.g. Off). Details: `ImportantProfileSetting.set_in_profile`, backend sets "Use global - X (Default)" when DRS_GetSetting fails; combo in NVIDIA Profile tab (Important/advanced and All driver settings) and Main tab NVIDIA Control prepend "Use global (Default)" and call `DeleteProfileSettingForCurrentExe` when selected.

## v0.12.290 (2026-03-05)
- **Ultra Low Latency on Main tab NVIDIA Control** - **Ultra Low Latency - CPL State** and **Ultra Low Latency - Enabled** are now shown in the Main tab **NVIDIA Control** section (same combo + Default as other profile settings). Details: `GetRtxHdrSettingIds()` includes `ULL_CPL_STATE_ID` and `ULL_ENABLED_ID`; Main tab builds the settings list from both `important_settings` and `advanced_settings` so advanced-only entries in rtx_ids appear.

## v0.12.289 (2026-03-05)
- **Min driver version and Ultra Low Latency - CPL State** - Profile settings can now show a minimum required driver version (e.g. "Requires driver 430.00 or newer") in the tooltip on the NVIDIA Profile tab and NVIDIA Control (Main tab). Added the **Ultra Low Latency - CPL State** driver setting (0x0005F543, Off/On/Ultra) to the advanced list with min version 430.00. Details: `ImportantProfileSetting.min_required_driver_version`, `SettingData.min_required_driver_version` propagated in ReadImportantSettings, ReadAdvancedSettings, ReadAllSettings, GetDriverSettingsWithProfileValuesImpl; tooltip in `nvidia_profile_tab_shared.cpp` and `main_new_tab.cpp`; `nvpi_reference.hpp` `ULL_CPL_STATE_ID`, `k_settings_data` +1 entry.
- **Ultra Low Latency - Enabled** - Added driver setting **Ultra Low Latency - Enabled** (0x10835000, Off/On, min driver 430.00) to the NVIDIA Profile tab advanced list. Details: `nvpi_reference.hpp` `ULL_ENABLED_ID`, `k_settings_data` +1 entry.

## v0.12.288 (2026-03-05)
- **NVIDIA Control (Main tab)** - The Main tab section is renamed from "NVIDIA" to **NVIDIA Control**. It now includes a **Refresh** button to reload profile data, shows **Smooth Motion - Allowed APIs** and **Smooth Motion - Enable** (same as NVIDIA Profile tab), and uses the same "Allow - All [DX11/12, VK]" button for Smooth Motion Allowed APIs. Admin-only settings are shown in warning color with tooltip. Details: `main_new_tab.cpp` (header rename, Refresh button, GetRtxHdrSettingIds() order), `nvidia_profile_search.cpp` (Smooth Motion IDs in GetRtxHdrSettingIds(), keep Allowed APIs when filtering requires_admin).
- **Auto-refresh on first open** - The first time you expand **NVIDIA Control** on the Main tab or open the **NVIDIA Profile** tab, profile data is refreshed automatically so the list is up to date. Details: `main_new_tab.cpp` (static s_nvidiaControlOpenedOnce), `nvidia_profile_tab_shared.cpp` (static s_nvidiaProfileTabOpenedOnce).

## v0.12.287 (2026-03-05)
- **Main tab: hide RTX HDR Debanding and Allow** - RTX HDR - Debanding and RTX HDR - Allow are no longer shown in the Main tab NVIDIA section because they require admin privileges and would show privilege errors. They remain available in the NVIDIA Profile tab. Details: `SettingData.requires_admin` in `nvidia_profile_search.cpp`, `GetRtxHdrSettingIds()` filters out requires_admin settings.
- **NVIDIA Profile tab: color for admin-only settings** - Settings that require admin (e.g. Smooth Motion - Allowed APIs, RTX HDR - Debanding, RTX HDR - Allow) are shown in warning color (orange) in the Important, All settings, and All driver settings tables. Tooltip includes "Requires admin to change." Details: `ImportantProfileSetting.requires_admin`, `nvidia_profile_tab_shared.cpp` uses `TEXT_WARNING` for label when `s.requires_admin`.

## v0.12.286 (2026-03-05)
- **Max Pre-Rendered Frames options and Main tab** - The NVIDIA profile setting "Latency - Max Pre-Rendered Frames" (0x007BA09E) now has correct dropdown options: "Use the 3D application setting", 1–8 (matching NPI CustomSettingNames.xml). It is also shown on the Main tab under the NVIDIA section, after RTX HDR - Saturation. Details: `nvidia_profile_search.cpp` (`k_settings_data` option_values for PRERENDERLIMIT_ID, `GetRtxHdrSettingIds()` includes PRERENDERLIMIT_ID).
- **NVIDIA subheader on Main tab with RTX HDR** - When NVAPI is initialized (NVIDIA GPU), the Main tab now shows a collapsible **NVIDIA** section with RTX HDR profile controls: Enable, Debanding, Allow, Contrast, Middle Grey, Peak Brightness, and Saturation. Same behavior as the NVIDIA Profile tab (combo + Default per setting; changes apply to the driver profile). If no profile exists for the current game, a "Create profile" button is shown. Details: `GetRtxHdrSettingIds()` in `nvidia_profile_search`, Main tab draw after DLSS Information block; spec: `docs-private/specs/main_tab_nvidia_subheader_rtx_hdr.md`.

## v0.12.285 (2026-03-05)
- **Simplified smooth motion controls** - In the NVIDIA Profile tab, Smooth Motion controls are simplified: "Smooth Motion (AFR) [40 series]" was removed; "Smooth Motion - Enable [50 series]" is now "Smooth Motion - Enable"; "Smooth Motion - Allowed APIs [40 series]" shows the current value and a single **Allow - All [DX11/12, VK]** button (no per-API toggles or disallow). Details: `nvidia_profile_search.cpp`, `nvidia_profile_tab_shared.cpp`, `nvpi_reference.hpp`.

## v0.12.284 (2026-03-05)
- **FPS Limiter: NVIDIA Profile mode** - Main tab FPS limiter now has a fourth mode: **NVIDIA Profile (driver FPS limit, requires restart)**. When selected, the limit is read from and written to the NVIDIA driver profile (FPS Limiter V3) for the current game; no in-game limiter runs from the addon. The UI shows a dedicated driver FPS selector (Off or 20–1000 FPS), a restart notice, and profile status. If no profile exists, you can create one with a "Create profile" button. Details: `FpsLimiterMode::kNvidiaProfile`, `GetProfileFpsLimit` / `SetProfileFpsLimit` / `GetProfileFpsLimitOptions` in `nvidia_profile_search`, Main tab FPS limiter section and `swapchain_events` (no in-game limiter when this mode is active).

## v0.12.283 (2026-03-05)
- **FPS Limiter V3 in NVIDIA Profile tab** - The NVIDIA Profile tab now includes **FPS Limiter V3** (driver setting 0x10835002, "2 - Sync and Refresh"). You can view and edit the driver FPS limit (Off or 20–1000 FPS) for the first matching profile from the Important profile settings list. Details: `nvidia_profile_search.cpp` (new `k_settings_data` entry for `FRL_FPS_ID`, `FormatImportantValue` and `GetSettingAvailableValues` handle Off + 20–1000 FPS).

## v0.12.282 (2026-03-05)
- **RTX HDR controls in NVIDIA Profile tab** - The NVIDIA Profile tab now includes full RTX HDR (TrueHDR) controls: Enable, Debanding, Allow, Contrast, Middle Grey, Peak Brightness, and Saturation. You can view and edit these per-profile from the same list as other driver settings. Details: `nvpi_reference.hpp` (new setting IDs), `nvidia_profile_search.cpp` (`k_settings_data` extended with six RTX HDR entries and option values from NPI CustomSettingNames.xml).

## v0.12.281 (2026-03-05)
- **NVIDIA Profile internal settings** - The addon now shows NVIDIA Profile internal settings (e.g. RTX HDR status, TrueHDR controls, Driver Fps limit) when available (not editable).

## v0.12.280 (2026-03-04)
- **Removed old reflex UI**

## v0.12.279 (2026-03-04)
- **VSync override combo width** - The VSync override dropdown on the Main tab (Display settings) no longer stretches too wide; it uses a fixed width so the control is compact. Details: `ComboSettingWrapper` now accepts an optional `combo_width` parameter; both VSync combo call sites pass a width. `settings_wrapper.hpp`/`.cpp`, `main_new_tab.cpp`.
- **Gamma 2.2 decode checkbox removed** - The "Gamma 2.2 decode" checkbox was removed from the Main tab (Brightness and AutoHDR). The effect uniform is always set to 0 (disabled). Details: `main_tab_settings` (setting removed), `main_new_tab.cpp` (UI removed), `main_entry.cpp` (always pass 0 to ExtraGamma22Decode).

## v0.12.278 (2026-03-04)
- **Brightness slider range 0–500%** - Main tab brightness slider maximum increased from 200% to 500% for stronger brightness boost. Tooltips and hotkey descriptions updated. Details: `main_tab_settings.cpp` (FloatSettingRef max 500), `main_new_tab.cpp`, `hotkeys_tab.cpp`, `hotkeys_tab_settings.hpp`, `main_entry.cpp`, `DisplayCommander_Control.fx`.

## v0.12.277 (2026-03-04)
- **Swapchain colorspace default 0 (Auto)** - Swapchain colorspace selector now defaults to Auto instead of scRGB. New users and reset-to-default get pipeline-based decode detection.
- **Swapchain colorspace (decode) selector** - Main tab → Brightness and AutoHDR now has a separate **Swapchain colorspace** combo for decode only (default scRGB). **Color Space** controls encode only. DECODE_METHOD is driven by Swapchain colorspace; ENCODE_METHOD by Color Space. Same split applied to DisplayCommander_PerceptualBoost.fx (AutoHDR). Details: `main_tab_settings` (`swapchain_colorspace`, default 1), `ApplyDisplayCommanderBrightness` / `ApplyDisplayCommanderAutoHdr`.

## v0.12.276 (2026-03-04)
- **Fixed missing tooltips** - Tooltips that were not showing for some settings or controls are now displayed correctly when hovering. Details: `settings_wrapper.cpp`.
- **Settings wrapper: reset-to-default button grouping** - The undo (reset to default) button next to sliders, checkboxes, and combo settings is now wrapped in ImGui `BeginGroup`/`EndGroup` so it stays correctly grouped with the control for layout. Details: `SliderFloatSetting`, `SliderFloatSettingRef`, `SliderIntSetting`, `SliderIntSettingRef`, `CheckboxSetting`, `CheckboxSettingRef`, `ComboSettingWrapper`, `ComboSettingRefWrapper`, `ComboSettingEnumRefWrapper` in `settings_wrapper.cpp`.


## v0.12.275 (2026-03-04)
- **D3D9 Ex factory hook: correct vtable index and detour logic / Fixed Steins;Gate support in No Reshade Mode when loaded as dbghelp.dll** - Fixes hooking to Direct3D 9Ex in games such as Steins;Gate. The CreateDeviceEx vtable slot was wrong (index 17 instead of 20): IDirect3D9Ex adds GetAdapterModeCountEx, EnumAdapterModesEx, GetAdapterDisplayModeEx before CreateDeviceEx, so the correct slot is 20. The CreateDeviceEx detour also had an erroneous early return that skipped present-param upgrades, device callback, and success tracking. D3D9FactoryVTable now lists all IDirect3D9/IDirect3D9Ex factory methods (enum class to avoid name clashes with device VTable). Details: `d3d9_vtable_indices.hpp` (CreateDeviceEx = 20, full factory enum), `d3d9_hooks.cpp` (detour flow fixed, vtable index cast).

## v0.12.273 (2026-03-04)
- **D3D9 No-ReShade: FlipEx factory hook gated by setting** - When running without ReShade, the D3D9 Ex factory (Direct3DCreate9Ex) is only hooked when the experimental "D3D9 FlipEx (no ReShade)" setting is enabled. When the setting is off, the factory is not hooked so D3D9 games are left untouched. Reduces impact when the feature is disabled. Details: `Direct3DCreate9Ex_Detour` in `d3d9_hooks.cpp` checks `d3d9_flipex_enabled_no_reshade` before calling `HookD3D9FactoryVtable`.
- **D3D9 logging** - D3D9 PresentParams logging is commented out to reduce log noise; DisplayModeEx log is null-safe for the prefix parameter. Details: `LogD3D9PresentParams`, `LogD3D9DisplayModeEx` in `d3d9_hooks.cpp`.
- **DllMain init logging** - At process attach the addon logs the executable path and current module path; when DllMain exits early or completes, the exit reason is logged (RefuseLoad, EarlySuccess, LoaderOnly, .NO_RESHADE, .NODC, ReShade register failed, RegisterAndPostInit complete). Helps diagnose load order and early-exit behavior. Details: scope guard in `DLL_PROCESS_ATTACH` in `main_entry.cpp`.
- **Logger: IsInitialized** - `DisplayCommanderLogger::IsInitialized()` and global `IsInitialized()` were added so callers can check whether the logger is ready before logging. Details: `display_commander_logger.hpp`/`.cpp`, `logging.hpp`/`.cpp`.

## v0.12.272 (2026-03-04)
- **Display Commander loadable as dbghelp.dll proxy** - When renamed to dbghelp.dll and placed where a game or tool loads it, Display Commander loads as a proxy: all DbgHelp API exports (SymInitialize, StackWalk64, MiniDumpWriteDump, etc.) are forwarded to the system dbghelp.dll, and the addon/ReShade logic runs as usual. Allows loading DC in scenarios that use dbghelp (e.g. crash reporting, symbol resolution). Details: `proxy_dll/dbghelp_proxy.cpp` (generated), `scripts/specs/dbghelp.spec` from Wine; `scripts/gen_proxy_from_spec.py` extended for Wine dbghelp.spec format (-arch=win32/win64, -import, alias, int64 type).
- **exports.def note for proxy regeneration** - A comment at the top of `proxy_dll/exports.def` documents that proxy export blocks (winmm, d3d11, dbghelp, etc.) can be regenerated from Wine .spec files using `scripts/gen_proxy_from_spec.py`.

## v0.12.271 (2026-03-04)
- **DLL detector mode: copy self to dlls_loaded when .DLL_DETECTOR exists** - If a file named `.DLL_DETECTOR` (or e.g. `.DLL_DETECTOR.off`) exists in the same folder as the Display Commander DLL (current module), at the very start of `DLL_PROCESS_ATTACH` the addon copies itself into a **`dlls_loaded`** subfolder under the same filename and **returns TRUE** from DllMain (no further Display Commander initialization). Used with `copy_dc64_to_wine_proxies.py`: run the script, create `.DLL_DETECTOR` in the game folder, then run the game; after exit, `dlls_loaded` contains one copy per DLL name the game actually loaded. Details: `DllDetectorCopyToLoadedIfEnabled` in `main_entry.cpp`, called first in `case DLL_PROCESS_ATTACH`; when it returns true, DllMain returns TRUE immediately.
- **Reset FPS stats: no longer breaks overlay / frametime graph** - Clicking "Reset Stats" in the performance overlay could race with the overlay and frametime graph readers: the ring buffer head was reset to 0 while readers were still iterating, causing wrong indices (underflow) and garbage or zero data so the frametime graph and FPS measurement stopped working until restart. Readers now take a single snapshot of the ring head and use it for both count and sample indexing, so a concurrent reset no longer corrupts the read. Details: `utils/ring_buffer.hpp` (GetCountFromHead, GetSampleWithHead); all readers in `main_new_tab.cpp` and `continuous_monitoring.cpp` use the snapshot pattern.

## v0.12.270 (2026-03-04)
- **VRR/Reflex cap: actual NVIDIA formula** - The VRR Cap button and refresh-rate monitor threshold now use the **actual NVIDIA formula for the Reflex cap**: **3600 × refresh / (refresh + 3600)** (replacing the previous refresh − refresh²/3600). Example: at 144 Hz the cap is ~138.46 FPS. The same formula is used in the Main tab VRR Cap button and in the latent-sync refresh-rate monitor for "samples below threshold" stats. The **×0.995** headroom is applied only when the Reflex FPS limiter is enabled; otherwise the raw cap is used. Details: `main_new_tab.cpp` (VRR Cap uses `ShouldReflexBeEnabled()` for 0.995), `refresh_rate_monitor.cpp`, `refresh_rate_monitor_integration.cpp`, `refresh_rate_monitor.hpp`.

## v0.12.269 (2026-03-04)
- **D3D11 hooks to d3d11.dll when running before ReShade** - When Display Commander runs as a DLL proxy and installs LoadLibrary hooks before loading ReShade, it now installs hooks to the game’s **d3d11.dll** (D3D11CreateDevice and D3D11CreateDeviceAndSwapChain) when that DLL is loaded. This allows intercepting device/swapchain creation and paves the way for fixing “upgrade to flip swapchain” crashes in the future. When ReShade was already loaded before the addon (e.g. injected), D3D11 hooks are not installed so existing behavior is unchanged. Details: `InstallD3D11DeviceHooks` only skips when `g_reshade_module != nullptr && !g_hooked_before_reshade`; LoadLibrary detour calls `InstallD3D11DeviceHooks` on d3d11.dll load (`api_hooks.cpp`, `loadlibrary_hooks.cpp`).
- **LoadLibrary hooks installed before loading ReShade (DLL proxy) — potentially breaking** - When Display Commander is used as a DLL proxy (e.g. renamed to dxgi.dll) and loads ReShade itself (reshade64.dll/reshade32.dll), LoadLibrary hooks are now installed **before** calling LoadLibrary for ReShade, and ReShade is loaded via **LoadLibraryW_Direct** (bypassing the detour). This ensures the ReShade load is observed by the hook system and preserves GetLastError() on failure. **Breaking:** If you rely on ReShade being loaded before any LoadLibrary hooks are active (e.g. custom load order or tools that assume no hooks during ReShade load), behavior changes: hooks are now in place first. A global flag `g_hooked_before_reshade` (atomic) is set when hooks were installed before we loaded ReShade in this path. Details: `main_entry.cpp` (InstallLoadLibraryHooks + g_hooked_before_reshade before LoadLibraryW_Direct), `loadlibrary_hooks.hpp`/`.cpp` (LoadLibraryW_Direct, g_hooked_before_reshade).

## v0.12.268 (2026-03-04)
- **Improved hooking to D3D11 device** - D3D11 device vtable hooking is no longer hard-disabled. When the game uses D3D11, the addon can hook the D3D11 device (e.g. for future vtable logging) in the same way it hooks the swapchain: from present flow, get the device from the DXGI swapchain via `IDXGISwapChain::GetDevice` and call the existing D3D11 device hook, with fallback to ReShade’s device when the DXGI path is not available. Whether the D3D11 device hook is installed is controlled by the existing **Hook Suppression** setting (suppress D3D11 device hooks): when that is off, hooking runs; when on, it is skipped. Details: `hookToD3D11Device` early return removed; D3D11 branch in `OnPresentUpdateBefore` uses `dxgi_swapchain->GetDevice(IID_PPV_ARGS(&d3d11_device))` then `HookD3D11Device`; fallback still uses `swapchain->get_device()->get_native()`.
- **Proxy DLLs: game can load d3d11.dll + d3d12.dll + dxgi.dll at the same time** - The addon no longer statically links d3d11, d3d12, or dxgi. When used as a proxy (renaming Display Commander to d3d11.dll, d3d12.dll, or dxgi.dll), the game can now load multiple of these proxies simultaneously (e.g. d3d11.dll and dxgi.dll in the same folder), so the addon can hook and work with games that load more than one of these DLLs. Details: CMake no longer links d3d11, dxgi, version, or hid for the addon or Launcher exe.
- **NVAPI: load system nvapi64.dll at runtime (no static link)** - The addon no longer links to nvapi64.lib. It loads the system **nvapi64.dll** (installed with the NVIDIA driver) at runtime via a new NVAPI loader. All NVAPI use (driver version, profile search, VRR/refresh rate, DRS settings, RunDLL profile apply) goes through this loader, so the addon works with whatever NVAPI version the driver provides and avoids import-library dependency. Details: `nvapi_loader.hpp` / `nvapi_loader.cpp` (LoadLibrary, nvapi_QueryInterface, resolve and cache function pointers); `nvapi_init`, `nvidia_profile_search`, `nvapi_actual_refresh_rate_monitor`, `continuous_monitoring`, `main_entry` call through loader; CMake no longer links nvapi64.lib for addon or Launcher exe.
- **Developer Tools: link dependencies list** - In Experimental → Developer Tools, a new collapsible **"Link dependencies (addon DLL)"** section lists the libraries linked into the addon (setupapi, tdh, advapi32, wininet, bcrypt, minhook) with short descriptions. Helps users and developers see which system and static libraries are included. Details: `res/link_libraries.hpp` (maintained list), `experimental_tab.cpp` (TreeNode and bullet list).

## v0.12.267 (2026-03-03)
- **Quick FPS selector: always show /1–/6 at 60 Hz+ (175 Hz fix)** - On high refresh rate displays that don't divide evenly (e.g. 175 Hz), the quick FPS limit buttons no longer hide useful divisor options. When the monitor refresh rate is at least 60 Hz, the selector now always shows the first six divisor options (refresh/1 through refresh/6)—e.g. 175, 87, 58, 43, 35, 29 for 175 Hz—instead of only those that divided evenly or yielded ≥60 FPS. Details: `DrawQuickFpsLimitChanger` uses `max_divisor = 6` and skips the divisibility check when refresh ≥ 60 (`main_new_tab.cpp`).

## v0.12.266 (2026-03-03)
- **NVIDIA profile: RTX HDR and driver-resolved settings** - "RTX HDR - Enable" (and any setting marked resolve-from-driver) now uses the **driver’s** setting ID via `NvAPI_DRS_GetSettingIdFromName`, so it works when the driver exposes the setting under a different ID (e.g. in group 5 like Nvidia Profile Inspector Revamped). The lookup name is stored in NVAPI’s expected format (wide string `L"RTX HDR - Enable"`) to avoid UTF-8 conversion issues. When the driver doesn’t expose the setting, the row shows "Not available for this driver" with the queried name and fallback ID. When adding a new setting to a profile, the addon gets the setting name from the driver (`GetSettingNameFromId`) when possible. Details: `SettingData.resolve_id_from_driver`, `driver_lookup_name_wide`, `ResolveSettingIdByDriverName` (wide + UTF-8 overloads), `FindSettingData` and Read* use resolved ID; SetSetting uses `GetSettingNameFromId` before hardcoded names.
- **SetSetting error: show key and value on NVAPI_SETTING_NOT_FOUND** - When changing an NVIDIA profile setting fails with NVAPI_SETTING_NOT_FOUND, the "Last change failed" message now includes the key and value that were tried (e.g. `[key 0xdd48fb, value 0x1]`) so you can correlate with the driver or NPI. Details: `MakeSetSettingError` in `nvidia_profile_search.cpp`.

## v0.12.265 (2026-03-03)
- **Apply as administrator: fixed setting NVIDIA profile when admin required** - "Apply as administrator" in the NVIDIA Profile tab now works correctly when changing settings that require elevated privileges. The addon passes the **full path** of the game executable to the elevated process; that process looks up the profile by path with `NvAPI_DRS_FindApplicationByName` instead of the current process, so the correct game profile is updated even when the current process is rundll32. The button is shown when a privilege error occurred and a profile path is available; RunDLL trims quoted paths so paths with spaces are handled. Details: `SetOrDeleteProfileSettingForExe` takes full exe path and uses `NvAPI_DRS_FindApplicationByName` directly; UI passes `current_exe_path` to `RunNvApiSetDwordAsAdmin`; `main_entry.cpp` quote trimming for exe path argument.

## v0.12.259 (2026-03-03)
- **NVIDIA profile settings: single k_settings_data, use option_values for presentation** - All important and advanced profile settings are now defined in one `k_settings_data` array (22 entries) with a `SettingData` struct: user_friendly_name, hex_setting_id, default_value, is_bit_field, is_advanced, and **option_values** (value/label pairs). Presentation uses `.option_values` when present: `FormatImportantValue` looks up the value in option_values for the display string; `GetSettingAvailableValues` returns option_values for combo boxes. Removed `k_important_settings` and `k_advanced_settings`; `ReadImportantSettings` and `ReadAdvancedSettings` iterate over `k_settings_data` (first 19 = important, last 3 = advanced). PRERENDERLIMIT and REFRESH_RATE_OVERRIDE keep fallback formatting for numeric/low-latency values. Details: `nvidia_profile_search.cpp` (SettingData.is_advanced, FindSettingData, full k_settings_data, FormatImportantValue/GetSettingAvailableValues/Read* use it).
- **Apply as administrator: result from elevated process** - When you click "Apply as administrator", the elevated rundll32 process now writes its outcome to a temp file (path passed as an extra argument). After the process exits, the addon reads that file and shows the real NVAPI error in the UI (e.g. "NVAPI_INVALID_USER_PRIVILEGE" or "Profile not found") instead of no feedback. The RunDLL entry point accepts an optional fourth argument `resultFilePath` and writes "OK" or "ERROR: &lt;message&gt;" to it; the UI generates a temp path, passes it to the admin command, and the wait thread reads the file and sets the "Last change failed" message. Details: `RunDLL_NvAPI_SetDWORD` (optional result path, fopen_s/fprintf), `RunNvApiSetDwordAsAdmin` (optional `resultFilePath` param), `nvidia_profile_tab_shared.cpp` (temp path, `AdminWaitParams`, wait thread reads file, `s_adminApplyResultMessage`/`s_adminApplyResultReady`).
- **Apply as administrator: show why it failed** - When "Apply as administrator" is used in the NVIDIA Profile tab and the elevated process fails to start, the UI now shows a clear error message instead of no feedback. Reasons include: could not get module/DLL path, or ShellExecuteEx failure with the system message (e.g. "Access is denied", or "The operation was canceled by the user" with a note that UAC was cancelled). Details: `RunNvApiSetDwordAsAdmin` now accepts an optional `outError` string; `main_entry.cpp` fills it on failure (including GetLastError/FormatMessage for ShellExecuteEx); `nvidia_profile_tab_shared.cpp` passes the string and displays it in the existing "Last change failed" area.
- **Swapchain HDR Upgrade warning** - When "Swapchain HDR Upgrade" is enabled (Main tab → Brightness and AutoHDR), a warning is now shown: it may cause a black screen, and for best compatibility users can use "RenoDX Unity mod" for generic SDR→HDR upgrade (for non-Unity games). Details: `main_new_tab.cpp` (TextColored with TEXT_WARNING when the setting is on).

## v0.12.258 (2026-03-03)
- **All driver settings (editable)** - In the NVIDIA Profile tab, a new "All driver settings (editable)" section lists every setting recognized by the current driver (same list as the dump file), including settings not yet set in the profile (shown as "Not set"). You can change values via dropdown or bit-field checkboxes, reset to driver default (Default), or remove from profile (Delete). List is loaded when you expand the section and is cached until you click Refresh or change a setting. A "Show only settings with values set" checkbox (default on) filters the table to only settings that have a value in this profile; turn it off to see all driver settings. **Unknown keys:** settings that are in the profile but not in the driver's recognized list (e.g. deprecated or future IDs) are now included: they show the key (name from profile or hex) and value, with Delete only (no combo/Default). Details: `ImportantProfileSetting.known_to_driver`, `GetDriverSettingsWithProfileValues()` (appends profile-only from EnumSettings), `nvidia_profile_tab_shared.cpp` (collapsible section, table, filter checkbox, unknown-key rows).

- **Driver settings enumeration and dump** - The addon can now query all setting IDs recognized by the current NVIDIA driver (same approach as Nvidia Profile Inspector Revamped). New API: `GetDriverAvailableSettings()` returns (setting ID, name) for every setting the driver supports; `DumpDriverSettingsToFile(path)` writes a text file with ID (hex), name, type, and allowed values per setting. In the NVIDIA Profile tab, a "Dump driver settings to file" button writes `nvidia_driver_settings_dump.txt` next to the addon DLL. Use this to see which settings are valid for your driver (e.g. to find new Smooth Motion or other options) or to compare driver versions. Details: `nvidia_profile_search.hpp` (DriverAvailableSetting, GetDriverAvailableSettings, DumpDriverSettingsToFile), `nvidia_profile_search.cpp` (NvAPI_DRS_EnumAvailableSettingIds, NvAPI_DRS_GetSettingNameFromId, dump loop), `nvidia_profile_tab_shared.cpp` (button and result message).

- **Smooth Motion settings label (591 or below 4000 series)** - In the NVIDIA Profile tab, the two Smooth Motion–related settings ("Smooth Motion (AFR)" and "Smooth Motion - Allowed APIs") now show the suffix "(591 or below 4000 series)" so users know these options apply to driver 591 or pre–4000-series GPUs. Details: `nvidia_profile_search.cpp` (k_important_settings labels only; driver setting name unchanged).

- **Reflex mode: single "Inject Reflex" checkbox** - When the FPS limiter mode is set to Reflex, the "Inject Reflex" checkbox was shown twice (next to the Reflex combo and again under PCL stats). It is now shown only once: next to the Reflex combo when PCL stats reporting is allowed, or as a standalone checkbox when PCL stats is not allowed.

- **NVIDIA Profile tab: setting key in tooltip** - Hovering over a setting name in the "Important profile settings" or "All settings in profile" table now shows a tooltip with the driver setting key (e.g. `Key: 0x101AE763`), so users can correlate with NVIDIA Profile Inspector or documentation. Details: `nvidia_profile_tab_shared.cpp` (tooltip on Setting column), `nvidia_profile_search.cpp` (ReadAllSettings now fills `setting_id` and `value_id` for "All settings" rows).


## v0.12.257 (2026-03-03)
- **DXGI VSync override** - For DXGI (D3D10/11/12) games, the Main tab "VSync & Tearing" section now shows a single **VSync** dropdown instead of the two "Force VSync ON" / "Force VSync OFF" checkboxes. Options: No override, Force ON, FORCED 1/2, FORCED 1/3, FORCED 1/4 (NO VRR), FORCED OFF. The chosen value is applied at **Present** time (runtime, no game restart). Vulkan/OpenGL keep the existing two checkboxes (applied at swap chain creation).

## v0.12.256 (2026-03-03)
- **Main tab: Native FPS checkbox disabled without native Reflex** - The "Native FPS" overlay checkbox is now grayed out (BeginDisabled) when the game does not have native Reflex, since native FPS is derived from native Reflex sleep calls. The tooltip when disabled explains that a game with native Reflex is required.
- **Main tab: DLSS/NGX overlay checkboxes disabled until game uses DLSS/NGX** - The DLSS/NGX overlay block (FG Mode, DLSS Res, DLSS Status, DLSS Quality Preset, DLSS Render Preset) is now grayed out (BeginDisabled) until the addon has seen the game use DLSS/NGX (either a DLSS feature was active at least once or a DLSS DLL is loaded). Avoids enabling overlay options that would show no data. The FG Mode tooltip when disabled explains that a game that uses DLSS/NGX is required.

## v0.12.255 (2026-03-03)
- **Main tab: Flip Status checkbox disabled when PresentMon off** - The "Flip Status" overlay checkbox is now grayed out (BeginDisabled) when PresentMon tracing is not enabled, since flip mode is shown from PresentMon data. The tooltip when disabled explains that PresentMon must be enabled in the Advanced tab.

## v0.12.254 (2026-03-03)
- **Main tab: NVAPI stats subsection refactor** - The NVAPI stats overlay block (VRR Status, VRR Debug Mode, Refresh rate, Refresh rate time graph, Refresh rate time stats plus warning and Refresh poll slider) is now drawn by a dedicated subfunction `DrawNvapiStatsOverlaySubsection`, shortening the main tab and keeping the subsection in one place. The entire subsection is grayed out (BeginDisabled) when NVAPI is not initialized (e.g. non-NVIDIA GPU or init failure), so users cannot enable options that would do nothing. Details: `main_new_tab.cpp` (DrawNvapiStatsOverlaySubsection, nvapi_init.hpp include).

## v0.12.253 (2026-03-03)
- **Main tab: overlay checkboxes grouped with labels** - Performance overlay options on the main tab are now grouped with separators and section labels: FPS & core display, CPU / limiter, Frame timing & graphs, DLSS / NGX, GPU & memory, Misc, then NVAPI stats at the bottom. Makes it easier to find related options (e.g. all frame-timing toggles or all DLSS toggles in one place). Details: `main_new_tab.cpp` (overlay checkboxes reorder and group labels).

## v0.12.252 (2026-03-03)
- **Main tab: NVAPI overlay options at bottom with hiccup notice** - VRR Status, VRR Debug Mode, Refresh rate, Refresh rate time graph, and Refresh rate time stats are now grouped at the bottom of the overlay checkboxes under a clear "NVAPI stats (NVIDIA only)" label. The UI states that these options may cause occasional hiccups and are not available on Intel/AMD or Linux, so users can avoid confusion and expect possible frame-time spikes when enabling them. Details: `main_new_tab.cpp` (overlay checkboxes reorder and subsection).

## v0.12.251 (2026-03-03)
- **Continuous monitoring: fixed constants** - The continuous monitoring triggers and intervals (high-frequency updates, per-second tasks, display cache refresh, screensaver/FPS/volume/VRR/Reflex/auto-apply toggles) are no longer user-configurable. They are now compile-time constants so users cannot change them and break behavior. The "Triggers Settings (for debugging purposes)" section has been removed from the Advanced tab. Details: `continuous_monitoring.cpp` (anonymous-namespace constants), `advanced_tab_settings`, `advanced_tab.cpp` (section removed).

## v0.12.250 (2026-03-03)
- **VRR overlay: "NO NVAPI" when NVAPI unavailable** - When VRR status is shown in the performance overlay but NVAPI VRR data is not available (e.g. non-NVIDIA GPU or NVAPI not initialized), the label now shows "VRR: NO NVAPI" instead of "VRR: Off", so users can tell that the addon is not using NVIDIA's VRR query rather than reporting VRR as disabled.

## v0.12.249 (2026-03-03)

- **VBlank Monitor tooltip: debug details and time-in-state** - The Main tab tooltip for "VBlank Monitor: ACTIVE" and "VBlank Monitor: STARTING" now shows debug-oriented details: current thread phase (waiting for Latent Sync, binding to display, or collecting scanlines), how long the monitor has been in that state (e.g. "in this state 12.34s"), and phase index for correlation with code. Helps diagnose why the monitor might be stuck in a given state. Details: `latent_sync/vblank_monitor.cpp` (phase timestamps, `GetStatusStringForTooltip`), `latent_sync_limiter` (`GetVBlankMonitorStatusString`), Main tab tooltip text.

## v0.12.248 (2026-03-03)

- **D3D11 device vtable logging** - Added optional vtable hooks on ID3D11Device for CreateBuffer, CreateTexture1D/2D/3D, CreateShaderResourceView, CreateRenderTargetView, and CreateDepthStencilView. On first call per method a single log line is emitted; on failures a throttled error is logged and the first failure per method gets extra detail (e.g. desc fields). Install once per process when hooking the D3D11 device from the swapchain init path. Details: `hooks/d3d11/d3d11_device_hooks.cpp`, `d3d11_vtable_indices.hpp`.
- **D3D11 hooks: first-call/first-error flags in detours** - First-call and first-error flags for the D3D11 device detours are now function-local `static std::atomic<bool>` inside each detour instead of file-scope variables, keeping state encapsulated per method.

## v0.12.247 (2026-03-03)

- **Main tab: simplified Flip / PresentMon line** - The Main tab now shows a single "Flip: &lt;mode&gt;" line (Composed, Overlay, Independent Flip) when PresentMon is running; full surface and compatibility details remain in the tooltip. When PresentMon is off, the line shows "Flip: (enable PresentMon if needed)" and clicking the parenthetical enables PresentMon (same as Advanced tab). Specs added: `docs-private/specs/flip_state_main_tab.md`, `docs-private/specs/main_tab_spec.md`.

## v0.12.246 (2026-03-03)

- **Don't load DC into helper/crash-handler processes (bug fix)** - Display Commander now refuses to load into helper/crash-handler processes (e.g. UnityCrashHandler, PlatformProcess.exe), not just UnityCrashHandler64.exe, so the addon does not run in launcher subprocesses or crash reporters.

## v0.12.245 (2026-03-03)

- **NVIDIA driver 595 / Hollow Knight** - Fixed the addon not working with NVIDIA driver 595 when playing Hollow Knight; the game should now run correctly with this driver. Details: Disabled **EnqueueGPUCompletion** in the present path (presentBefore). The call that enqueued GPU fence completion for latency/Reflex timing is no longer invoked there, avoiding compatibility issues. Perf measurement can still suppress it via Experimental → Performance; the present path simply no longer calls it by default.

## v0.12.244 (2026-03-03)

- (none)

## v0.12.243 (2026-03-03)

- **.NODC file** - When a `.NODC` file (or `.NODC.<any extension>`) is present in the game executable directory, Display Commander loads ReShade only and does not register as an addon (proxy-only).
- **.NORESHADE / .NODC matching** - Both flags match by splitting the filename by `.` (like an array): any file whose first segment after the leading dot is `NO_RESHADE`, `NORESHADE`, or `NODC` is recognized (e.g. `.NORESHADE`, `.NORESHADE.off`, `.NODC.disabled`).
- **PresentMon disabled by default** - PresentMon tracing (`EnablePresentMonTracing_defoff`) is now off by default; enable it in the Advanced tab if needed.


## v0.12.242 (2026-03-03)
- **Init stage limit removed** - Removed binary-search debug feature: `ENTER_INIT_STAGE()`, `REACH_MAX_ALLOWED_STAGE()`, `ProcessAttachEarlyResult::MaxStageReached`, and `utils/init_stage_limit.hpp/.cpp`. Init now always runs to completion.
- **WriteToDebugLog replaced with LogInfo** - Removed `WriteToDebugLog`; exit and crash-report paths now call `LogInfo` directly. `exit_handler` no longer exposes `WriteToDebugLog`; `WriteMultiLineToDebugLog` still exists and logs line-by-line via `LogInfo`. `process_exit_hooks.cpp` includes `utils/logging.hpp` and uses `LogInfo` for all former `exit_handler::WriteToDebugLog` calls.
- **Exit handler: use normal LogInfo** - Added `#include "utils/logging.hpp"` in exit_handler.cpp so the exit path logs with `LogInfo` for the initial "[exit_handler] OnHandleExit..." message, making it easier to confirm the standard log path during shutdown.
- **PresentMon: two AddonShutdown stop reasons** - Replaced single `PresentMonStopReason::AddonShutdown` with `AddonShutdownExitHandler` (exit handler / OnHandleExit path) and `AddonShutdownUnload` (main_entry addon unload path). Log message "Stopping worker thread (reason: ...)" now distinguishes exit-handler shutdown from normal DLL unload.

## v0.12.241 (2026-03-03)

- **NVAPI one-time init centralization** - Moved one-time NVAPI initialization into `nvapi/nvapi_init.hpp` and `nvapi/nvapi_init.cpp` as `nvapi::EnsureNvApiInitialized()`. Replaces the previous implementation in an anonymous namespace in `continuous_monitoring.cpp`. All addon code that calls NvAPI now ensures init before use: ReflexManager (ApplySleepMode, SetMarker, Sleep, GetSleepStatus, RestoreSleepMode, Shutdown), VRR status and display-id resolution in continuous monitoring, and the actual refresh rate monitor (`NvAPI_DISP_GetAdaptiveSyncData`). Fixes the missing `display_commander::continuous_monitoring::EnsureNvApiInitialized` symbol that ReflexManager had been calling.

## v0.12.240 (2026-03-03)

- **NVIDIA driver version in logs** - After the first successful NVAPI init, the addon logs the NVIDIA driver version (and optional branch string) via `NvAPI_SYS_GetDriverAndBranchVersion` so logs show e.g. "NVIDIA driver version (NVAPI): 560.94 (branch: r560_94)".

## v0.12.238 (2026-03-02)

- **PresentMon: stop other DC_ ETW sessions even when PIDs exist** - `StopAllDcEtwSessions` and `StopOtherDcEtwSessions` no longer skip DC_PresentMon_&lt;pid&gt; sessions whose process is still running. Only our own session (by PID) is skipped; all other DC_ sessions are stopped so they get cleaned up. Stopping an ETW session does not terminate the process.
- **Fix: crash in DX11 when using SM** - Removed `FlushCommandQueueFromSwapchain` (D3D11 immediate context flush from swapchain); it could crash in DX11 when using ReShade/SM. Present path now relies on existing present/EnqueueGPUCompletion logic only.

## v0.12.236 (2026-03-02)

- **GetSharedDXGIFactory** - Fixed shared DXGI factory not working when used before process attach completed; factory creation is deferred until `g_process_attached` is true so callers (display cache, resolution helpers, VRAM info) no longer get null or invalid factory during early init.
- **NVIDIA submodules** - Updated external/Streamline, external/nvapi, and external/nvidia-dlss to latest remote; discarded local changes in nvidia-dlss.

## v0.12.235 (2026-03-02)

- (none)

## v0.12.234 (2026-03-02)

- (none)

## v0.12.233 (2026-03-02)

- **Launcher: Japanese font support** - Standalone launcher and no-ReShade settings UI now merge Japanese glyphs from a Windows system font (Meiryo, MS Gothic, or Yu Gothic) into the default ImGui font so Japanese text (e.g. game names, paths) displays correctly.
- **Deadlock fix on startup** - Fixed a deadlock that could occur during addon startup; initialization order and locking are adjusted so startup completes without hanging.

## v0.12.232

- **Launcher: Win32 Jump List for recently launched games** - When running the standalone Display Commander Launcher exe, the taskbar Jump List (right-click the taskbar icon) shows a "Recently launched" category. Items from: (1) Steam games launched from the launcher (steam_launch_history), (2) games in the game launcher registry (last run with Display Commander). Up to 16 items, sorted by most recent. Uses SetCurrentProcessExplicitAppUserModelID so the custom list is shown. Steam items use launcher exe + `--steam-run <appid>` (IShellLink does not accept steam:// URLs); registry items use game exe path + arguments. Clicking a Jump List item launches the game; for Steam the exe handles `--steam-run` and exits after starting the game.
- **Shared DXGI factory: defer until process attach** - `GetSharedDXGIFactory()` no longer creates the shared DXGI factory until `g_process_attached` is true. This avoids calling `CreateDXGIFactory1` (and getting DXGI_ERROR_INVALID_CALL / 0x887a0001) during early init before process attach has completed. Callers (display cache, resolution helpers, VRAM info) already handle a null factory and skip DXGI work.
- **Crash fix: shared DXGI factory** - The shared DXGI factory (used for VRAM info, display enumeration, and resolution helpers) now uses `CreateDXGIFactory1_Direct`, which bypasses the CreateDXGIFactory1 detour and calls the original API. This avoids going through the redirect-to-CreateDXGIFactory2 path and prevents crashes that could occur when the addon created the shared factory via the hooked path.

## v0.12.230 (2026-03-02)

- **Games tab: Add to Favorites / Remove from Favorites** - Right-click context menu on Steam search results now shows "Add to Favorites" or "Remove from Favorites" depending on whether the game is in the favorites list. Favorites are stored in HKCU\\Software\\Display Commander\\SteamFavorites.
- **Games tab: Favorites first, star and highlight** - Steam search list shows favorited games first (then by last opened, then name). Favorites are marked with a ★ prefix and highlighted text color so they are easy to spot.

## v0.12.229 (2026-03-02)

- **Games tab: Hide Game in Steam search** - Right-click context menu on a Steam game in "Launch Steam game" search results now includes "Hide Game". Adds the game to a persisted hidden list (HKCU\\Software\\Display Commander\\SteamHiddenGames); hidden games are excluded from the search list.
- **Games UI: type-to-search and Ctrl+A** - On the Games tab (Steam "Launch Steam game" section), typing anywhere in the tab (without clicking the search box first) now focuses the search box and delivers the typed characters so you can quickly type a game name. Ctrl+A anywhere in the Games tab focuses the search box (then Ctrl+A again selects all text in the box). Uses `SetKeyboardFocusHere` and `IsKeyPressed` on the ImGui wrapper; type-ahead is detected via `!WantCaptureKeyboard` and `InputQueueCharacters` / Ctrl+A.
- **Launcher exe icon** - Display Commander Launcher exe now embeds an application icon (Explorer, taskbar, window title bar). Vector source: `res/launcher_icon.svg` (monitor + play symbol). Build generates `res/launcher_icon.ico` via `res/make_launcher_icon.ps1` (ImageMagick if available, else .NET fallback). Icon resource ID 1; window class sets `hIcon`/`hIconSm` in exe build so the window shows the icon.
- **Launcher window position/size persistence** - Launcher (Games + Settings) window position and size are saved to config (Launcher section: WindowX, WindowY, WindowWidth, WindowHeight) when the window is closed and restored on next launch. Size is clamped to 400–4096 for width and 300–4096 for height.
- **Launcher Settings: newest available versions** - Settings tab now shows "Newest available" for both ReShade and Display Commander. A one-time background fetch (ReShade from reshade.me, DC from GitHub releases/latest) runs when the tab is first drawn; installed version and newest available are shown for each. Shows "(checking...)" until the fetch completes, or "(unavailable)" if the fetch failed.
- **Launcher: Games + Settings tabs** - When running via Launcher (rundll32 or exe), the window now has two tabs: "Games" (default) and "Settings". Settings tab includes: font size slider (0.5–2.0, persisted in config section Launcher/FontScale); ReShade (global install) status and version with an **Update** button (downloads latest ReShade Addon to global folder); Display Commander (global install) path and version with an **Update** button (runs CheckForUpdates for GitHub release).
- **Launcher single-instance mutex** - The Games-only UI (rundll32 Launcher and standalone exe) uses a named mutex (`Local\DisplayCommander_LauncherMutex64` / `...32`) so only one instance runs. If another is already running, the new process brings the existing window to focus (ShowWindow SW_RESTORE, SetForegroundWindow) and exits.
- **Games window (Launcher/exe): resize both ways, non-movable, more list rows** - Inner Games window now uses GetClientRect every frame so it grows and shrinks with the outer window. Added NoTitleBar so the tab cannot be dragged. Steam "Launch Steam game" search list uses remaining vertical space (BeginChild 0,0) so more rows are visible when the window is large.

## v0.12.226

- **Games window (Launcher/exe): stretch to borders** - The standalone Games-only UI window now fills the full client area; position and size are set every frame to the display size so the content stretches when the window is resized. Replaced AlwaysAutoResize with NoResize/NoMove/NoCollapse so the inner ImGui window stays full-client-area.

## v0.12.225

- **Build: shared object library and common options** - DLL and exe now share an object library (`display_commander_objs`) for all sources except `main_entry.cpp` and `main_exe.cpp`, so common code is compiled once and linked into both targets. A single interface library (`display_commander_common_options`) holds compile definitions, include directories, and compiler flags for both; flags are no longer duplicated. Build time improves when building both targets (e.g. `ninja zzz_display_commander display_commander_exe`).

## v0.12.224

- **SetupDC and installer UI removed** - Removed the `SetupDC` command from CommandLine (rundll32) and the standalone installer UI (`RunStandaloneUI`). The "Display Commander - Installer" window (Setup tab, Games tab, ReShade install) is no longer available. Use the standalone exe or rundll32 Launcher for the Games-only UI; use ReShade overlay or no-ReShade settings window for configuration.
- **Standalone .exe build** - Project builds both the ReShade addon DLL and a standalone Launcher executable (Display Commander Launcher.exe / Display Commander Launcher32.exe) from the same codebase. EXE uses the same init path as the DLL in no-ReShade mode then runs the standalone settings UI on the main thread. New CMake target `display_commander_exe`; entry in `main_exe.cpp` (wWinMain → RunDisplayCommanderStandalone). DllMain is compiled only for the DLL (guarded with DISPLAY_COMMANDER_BUILD_EXE).
- **Standalone Launcher: Games + Settings** - Display Commander Launcher.exe shows Games and Settings tabs (RunStandaloneGamesOnlyUI superseded by full Launcher UI): running games table, Steam list, Focus/Mini/Rest/Stop/Kill; Settings for font size, install status, etc. Window title "Display Commander - Games"; default size 960×900.
- **Standalone exe: running games list** - Exe sets `g_display_commander_state` to HOOKED so DoInitializationWithoutHwndSafe_Late runs and StartContinuousMonitoring starts; the monitoring thread fills the running-games cache so the Games tab shows other processes with the addon loaded.
- **CI: latest_debug ships exe** - GitHub Actions build-debug job collects Display Commander Launcher_x64.exe (64-bit only) and includes it in the Latest Debug Build release assets and release body.
- **bd.ps1 builds DLL and exe** - `build_display_commander.ps1` builds both `zzz_display_commander` and `display_commander_exe`; `bd_core.ps1` copies Display Commander Launcher.exe to `build\` after a successful build.
- **rundll32 Launcher export** - Addon DLL exports `Launcher` for use with rundll32 (e.g. `rundll32.exe zzz_display_commander.addon64,Launcher`). Opens the same Games-only standalone UI without running the full exe. `RunDisplayCommanderStandalone` is built for both DLL and exe; Launcher is DLL-only.
- **Games tab: Open Games UI (standalone) button** - Button copies or hardlinks the current addon (.addon64/.addon32) to `%LocalAppData%\Programs\Display_Commander`, then launches the Games-only window via rundll32 Launcher. When running as the addon (ReShade) uses the loaded DLL path; when running as the standalone exe uses the addon next to the exe. Shows launch errors in the tab if the operation fails.

---

## v0.12.222 (2026-03-02)

- **Injection service control (32/64-bit)** - Added `GetAddonPathForArch`, `StartService`, `StopService` in `dc_service_status`. Top-right indicators `[32]` and `[64]` in Advanced tab; inline on same line as "(Session-wide...)" in Games tab. Green when running, red when stopped; greyed-out red when addon binary not available (32 or 64-bit). Click to start (rundll32 addon,Start) or stop (TerminateProcess). Addon path resolution: DC load path, AppData, stable/Debug subdirs.
- **Rest button (Games tab)** - Added Rest column: close then relaunch for other processes; launch first then close for current process. Requires exe path and either main window or can_terminate.
- **Games tab moved after Main** - Games tab is now the second tab (right after Main) for quicker access to running games and Steam launch.

---

## v0.12.221 (2026-03-02)

- **Steam games launch section (Games tab)** - Below the running games table: search bar for installed Steam games, list ordered by most recently launched, Start button (launches via steam://run), Open button (opens game folder in Explorer). Launch history stored in `HKCU\Software\Display Commander\SteamLaunchHistory`; "Last opened" column shows relative time (today, this week, this month, X months ago). Right-click context menu with "Open details".
- **Stop button (Games tab)** - Graceful close via WM_CLOSE; works for the current process as well.
- **Running games: Mini, Stop, right-click details** - Renamed Minimize to Mini. Added Stop button. Right-click on title opens context menu with "Open details" (modal shows PID, path, main window, can_terminate).
- **Steam list: duplicate and path fixes** - Deduplicate library paths (case-insensitive) and games by app_id. Normalize install paths to uppercase drive letter (e.g. C:\).
- **Steam games section: removed Refresh button** - List loads automatically on first view; manual refresh no longer needed.
- **Steam games: left-click to launch, details modal for folder** - Removed Dir and Open buttons from the list. Left click on game name launches; right click → "Open details" opens modal with app_id, name, install path, and "Open folder" button.

---

## v0.12.220 (2026-03-02)

- **New Games tab (running games overview)** - Added a Games tab that lists all processes currently running with Display Commander loaded, detected via a per-PID named mutex. Shows PID and game title/executable, auto-refreshes every second while the tab is open, and updates immediately after kill actions.
- **Per-game Focus, Minimize, and Kill controls** - Each row exposes a Focus button that restores and brings the game window to the foreground, a Minimize button that minimizes the game to the taskbar, and a Kill button with confirmation dialog and permission checks (cannot kill the current DC process, and handles access-denied/terminated races gracefully).
- **Running games discovery on dedicated thread** - Mutex access (OpenMutexW) and process/window enumeration run only on the continuous monitoring thread; the Games tab reads from a cached list. Avoids blocking the UI thread and respects the requirement that mutex access be done from a dedicated thread.
- **Focus, Minimize, Kill run off UI thread** - Focus (ShowWindow, SetForegroundWindow), Minimize (ShowWindow SW_MINIMIZE), and Kill (OpenProcess, TerminateProcess) are executed on detached worker threads to avoid deadlock when the overlay is rendered inside the game's window message loop.
- **Kill confirmation modal fix** - Fixed the confirmation dialog not appearing when clicking Kill; the modal now opens and displays correctly.

---

## v0.12.219 (2026-03-02)

- **Subscribe to fewer PresentMon events by default** - PresentMon ETW now subscribes only to DWM by default; DxgKrnl, DXGI, and D3D9 providers are off. Reduces event volume and overhead unless the user enables additional providers in Advanced → PresentMon ETW Tracing.

---

## v0.12.218 (2026-03-02)

- **Cleaned up ReShade loading logic** - ReShade location selection and fallbacks: added debug logging for selected setting, all considered locations (type, version, dir), and chosen result (dir, fallback_selected, fallback_loaded). When setting is "global" and the global base folder has no ReShade DLLs, we now fall back to the highest versioned location (e.g. Reshade\\Dll\\X.Y.Z) and set fallback_selected/fallback_loaded so the UI can show that global was requested but a versioned path was used; avoids returning a path with no DLLs. Logic aligned with "local" fallback behavior.

---

## v0.12.217 (2026-03-02)

- **Refuse to load in UnityCrashHandler64.exe** - When the process executable is `UnityCrashHandler64.exe` (case-insensitive), Display Commander refuses to load (`ProcessAttachEarlyResult::RefuseLoad`) and logs to OutputDebugString. Avoids running the addon in Unity's crash reporter helper process.
- **PresentMon getting stopped** - Fix presentmon not working in Hollow Knight.

---

## v0.12.215 (2026-03-02)

- **PresentMon ETW providers: DxgKrnl and DXGI off by default** - The Advanced tab checkboxes "Subscribe to DxgKrnl" and "Subscribe to DXGI" now default to **off**. "Subscribe to DWM" remains on by default so PresentMon still starts with one provider. Users can enable DxgKrnl/DXGI for more event coverage. Config keys `PresentMonProviderDxgKrnl` and `PresentMonProviderDXGI`; existing configs keep their saved values.

---

## v0.12.214 (2026-03-02)

- **PresentMon: show all ETW sessions from all apps** - In Advanced → PresentMon ETW Tracing, added a collapsible subheader **"Show all sessions from all apps"** (closed by default). When opened, it lists all ETW sessions on the system (from any app) and provides a **Stop** button for each so the user can stop any session. Enumeration uses `GetEtwSessionsWithPrefix(L"")`; empty prefix now returns all sessions instead of returning early. Tooltip warns that stopping a session may affect the app that created it.

---

## v0.12.213 (2026-03-02)

- **TerminateProcess hook: only trigger exit when terminating this process** - The TerminateProcess detour was calling the exit handler (and thus stopping PresentMon, flushing logs, etc.) on every TerminateProcess call. That is wrong when the app is terminating another process (e.g. a child or helper); it caused PresentMon to stop and duplicate "[Exit Handler] Detected exit from PROCESS_TERMINATE_HOOK" logs while the game was still running. We now trigger the exit handler only when the target of TerminateProcess is the current process (GetProcessId(GetCurrentProcess()) == GetProcessId(hProcess)). When the target is another process we only log which process was targeted (target pid, current pid, target image path) for debugging.

---

## v0.12.212 (2026-03-02)

- **Updates: tooltip showing source of version info** - "Up to date" and "Newer version available" in the Updates section now show a tooltip with the source of the version information: ReShade (GitHub crosire/reshade, reshade.me), Display Commander stable (GitHub Display Commander stable releases), and the main-tab version check (GitHub Display Commander stable releases). Spec: `docs/ui_specs/updates_ui_spec.md`.

---

## v0.12.211 (2026-03-02)

- **Game default config override by exe** - Per-game default overrides for Display Commander settings: when a setting is not yet in the game's DisplayCommander.toml, the addon uses values from the built-in per-exe defaults (e.g. `hitman3.exe` → ContinueRendering = 1). Overrides apply only when the key is missing (never overwrite existing config). Main tab shows an info banner when overrides are in use, with a tooltip listing active overrides and an "Apply to config" button to persist them to DisplayCommander.toml. Logs once at load whether an override was found for the current exe.

---

## v0.12.210 (2026-03-02)

- **Addon directory DLL loading** - Added support for loading DLL files from the game (addon) directory **after** ReShade is registered. Extensions **.dc64 / .dc32 / .dc / .asi** are loaded before ReShade; **.dc64r / .dc32r / .dcr** are loaded after ReShade so they can use ReShade APIs. DLLs are loaded in a non-blocking way: the originals can be replaced while the game is running (e.g. update `renodx-hollownight.addon64.dcr` to a newer version); the new version is loaded on the next game start.

---

## v0.12.209 (2026-03-02)

- **HDR10 / scRGB color fix** - "Auto adjust color space" was renamed to **"HDR10 / scRGB color fix"** and applies when the back buffer is 10-bit HDR10 (R10G10B10A2) or 16-bit FP scRGB (R16G16B16A16): sets DXGI swap chain and ReShade color space to HDR10 (ST2084) or scRGB (Linear) respectively. No change for 8-bit (SDR). Improves compatibility with RenoDX HDR10 mode. Config key unchanged; existing configs keep their saved value.

---

## v0.12.208 (2026-03-02)

- **Start without ReShade** - Display Commander now starts with the standalone (independent) UI when ReShade is not found, same as when `.NORESHADE` is present. After attempting to load ReShade, if it is still not loaded we set no-ReShade mode and run the usual standalone init so the game runs and the user can open Display Commander’s UI and download ReShade from there.

---

## v0.12.207 (2026-03-02)

- **Window mode default: No changes** - Default window mode is now "No changes" (kNoChanges) instead of "Prevent exclusive fullscreen / no resize". New users and fresh config get no window-mode intervention; existing configs keep their saved value. Config key `window_mode` unchanged.
- **Restart warning when enabling fullscreen prevention** - When the user switches from "No changes" to any other window mode (e.g. "Prevent exclusive fullscreen / no resize"), the Main tab shows a warning: "Restart may be needed for preventing fullscreen." The warning appears only if the user had "No changes" at some point in the session, then changed away from it.

---

- **NVAPI fullscreen prevention removed** - Removed the NVAPIFullscreenPrevention module and all related code: `nvapi_fullscreen_prevention.cpp`/`.hpp`, NVAPI Settings UI block in Advanced tab (auto-enable for games, NVAPI Library status), `nvapi_auto_enable_enabled` setting, `CheckAndAutoEnable()`/`Cleanup()` call sites from main_entry and swapchain_events, and helpers `IsGameInNvapiAutoEnableList`/`GetNvapiAutoEnableGameStatus`/`GetCurrentProcessName` from general_utils. The "Game restart required to apply NVAPI changes" message now appears in the AntiLag 2 / XeLL (fakenvapi) section when toggling fake NVAPI. Unused includes removed from advanced_tab (`<algorithm>`, `<cstring>`, `<set>`). Docs updated: NVAPI_FUNCTIONS_LIST, KNOWN_ISSUES, nvidia_profile_search_simplification_plan (historical note). Window mode and DXGI/D3D9 "prevent exclusive fullscreen" behavior (ShouldPreventExclusiveFullscreen, SetFullscreenState detour) unchanged.

---

## v0.12.205 (2026-03-01)

- **Auto adjust color space: default on, moved to Main tab** - "Auto adjust color space" (renamed from "Auto color space") is now on by default. The checkbox was moved from Advanced → HDR and Display Settings to Main tab → Brightness and AutoHDR, directly under "AutoHDR Perceptual Boost" (shown only for DXGI). Tooltip clarifies that both DXGI swap chain and ReShade color space are set to match the back-buffer format (HDR10/scRGB/sRGB). Config key `AutoColorspace` unchanged; existing configs keep their saved value.

---

## v0.12.204 (2026-03-01)

- **Manual color space removed** - Removed the manual color space selector (combo) and related logic. Color space is now set only when "Auto color space" is enabled (format-based: R10G10B10A2 → HDR10, R16G16B16A16 → scRGB, R8G8B8A8 → sRGB). Removed: `GetManualColorSpaceIndex`/`SetManualColorSpaceIndex`, manual color space setting, manual table and cache, and the Advanced tab "Color space" combo. DXGI swap chain wrapper `SetColorSpace1` no longer overrides the color space; it forwards the game's request to the original swap chain.

---

## v0.12.203 (2026-03-01)

- **Background detection runs at least once** - `check_is_background()` no longer returns early when the swapchain window is null. Foreground/background detection and the update of `g_app_in_background` and `g_last_foreground_background_switch_ns` now always run at least once, so downstream logic (e.g. NVAPI VRR cache in `Every1sVrrStatus`) gets an initial timestamp and can run. Clip-cursor and apply-window-change actions remain gated on a non-null swapchain window.
- **AutoHDR default colorspace** - Fixed default colorspace for AutoHDR to auto.  (AutoHDR didn't work properly with HDR10/SDR)

---

## v0.12.201 (2026-03-01)

- **Updates UI redesign (Main tab)** - ReShade and Display Commander sections simplified: "Prefer global ReShade" / "Prefer global DC" checkboxes (config: `ReshadeSelectedVersion`, `dc_selector_mode`); version status green when up to date, red when newer available (tooltip shows current → new version). ReShade download overwrites single global folder; version combo remote-only (GitHub + reshade.me). DC: newest stable and newest debug fetched automatically; latest debug version parsed from release body ("Version in binaries"); no "Check debug" button. Open folder buttons: tooltips show full path (ReShade global, DC global). Spec: `docs/ui_specs/updates_ui_spec.md`; task: `docs/tasks/reshade_dc_updates_redesign.md`.
- **Display Commander preference order** - When "Prefer global DC" is off, load resolution order is: (1) local addon (game folder with dc64/dc32 addon), (2) global, (3) local proxy (folder of the loader when it is a proxy DLL, e.g. dxgi.dll/winmm.dll). `GetDcDirectoryForLoading(void* current_module)` takes optional loader HMODULE for proxy fallback. Tooltip explains the order and that the checkbox switches to global > local.
- **Local DC version and Local Proxy DC version (Updates)** - "Local DC version" shows the version in the game folder only when the dc64/dc32 addon is present there; otherwise shows **None** with tooltip: addon missing, install there or use proxy/prefer global. New line "Local Proxy DC version" shows the version in the proxy DLL folder (e.g. dxgi.dll, winmm.dll) when loaded as a proxy. Helpers: `GetLocalDcAddonDirectory()`, `GetDcProxyDirectory()` (enumerates modules, prefers proxy in game folder).
- **Stable versions: latest only + cached list** - Removed API that listed all stable versions from GitHub. Updates UI now shows only the latest stable from GitHub (`releases/latest`) and a list of cached local versions under `Display_Commander/stable/X.Y.Z`. Stable download is a single "Download latest stable" button (fetches latest then saves to `stable\`). Replaced `FetchDisplayCommanderReleasesFromGitHub` with `FetchLatestStableReleaseVersion`.
- **DC stable cache folder renamed to stable** - Display Commander stable cache path changed from `Display_Commander/Dll` to `Display_Commander/stable`. All load paths, version_check downloads, loader check, and UI labels updated. Existing `Dll\` folders are no longer read; users can move `Dll` to `stable` once or re-download.
- **Detailed fetch errors** - `DownloadTextFromUrl` now accepts optional `out_error` and sets detailed messages (e.g. "Connection failed (error 12029)", "Empty response"). DC and ReShade fetch paths pass it through; UI shows the detailed error instead of generic "Fetch failed". CheckForUpdates also stores the detailed error in version check state.
- **Download errors in logs** - DC stable and DC debug download failures are logged with `LogError` (e.g. "DC stable download: ...", "DC debug download: ...") in addition to being shown in the UI.
- **TryHardLinkOrCopyFile for copy-then-load** - `CopyCurrentVersionToDll` and `CopyCurrentVersionToGlobal` in version_check now use `TryHardLinkOrCopyFile` (hard link when possible, else copy). `general_utils.hpp` documents that any "copy then load" path should use this helper.
- **DirectoryHasDcAddonDlls** - Removed redundant `dir.empty()` check; logic only depends on presence of addon files.
- **Display Commander "Up to date"** - Updates section now shows green "Up to date" or red "Newer version available" for Display Commander (like ReShade), comparing current DC version with latest stable from GitHub; tooltip shows current → latest when newer is available.
- **VRR Debug Mode tooltip** - Tooltip for the VRR Debug Mode checkbox now explains each NVAPI field from `NvAPI_Disp_GetVRRInfo` (NV_GET_VRR_INFO): enabled, req, poss, in_mode (per NVIDIA NVAPI documentation).

---

## v0.12.200 (2026-03-01)

- **Display Commander selector and upgrades** - New source selector: Local (injection DLL), Global (base path), Debug (Debug\X.Y.Z), Stable (Dll\X.Y.Z). Config: `dc_selector_mode`, `dc_version_for_debug`, `dc_version_for_stable`; legacy `DcSelectedVersion` is migrated once to stable mode + version. Debug builds install to `Debug\X.Y.Z` via "Download to Debug"; stable to `Dll\X.Y.Z`. Loader skips central load when mode is Local; treats runs under both Dll\ and Debug\ as versioned (no double load). UI: mode combo, per-mode version combos (Latest + installed), "Set as global" (copy running addon to base), "Copy current to Dll", Fetch/Download for stable, Check/Download for debug. Fallbacks when selected version is missing: latest in same folder, then base.

---

## v0.12.199 (2026-03-01)

- **Unified ReShade load path** - Single list of all ReShade locations (`GetReshadeLocations`) with type enum: Local (game folder), Global (fixed base), SpecificVersion (Dll\X.Y.Z). Selection via `ChooseReshadeVersion` so override (e.g. 6.7.3) is always respected even when the game folder has a different version (e.g. 6.7.2). Removed "try CWD first" load; ReShade is loaded only from the chosen directory.
- **ReShade config: "global" and "local"** - Config now uses keyword `"global"` for the fixed base folder (replaces empty string); added `"local"` (prefer game-folder ReShade, else global, else latest). Legacy empty config is migrated to `"global"`.
- **ReShade version display** - Strip trailing dot from versions parsed from reshade.me (e.g. "6.7.3." → "6.7.3") so the download-another-version list and UI show clean version strings.

---

## v0.12.198 (2026-03-01)

- **RenoDX: disable and hide Swapchain HDR Upgrade** - When a ReShade addon whose name contains "renodx" (e.g. renodx-hollowknight.addon64, rennodx-silenthill2remake.addon64) is loaded, Display Commander sets `g_is_renodx_loaded`, auto-disables the Swapchain HDR Upgrade setting, skips HDR upgrade logic in create/init swapchain and create_resource_view, and hides the "Swapchain HDR Upgrade" checkbox and HDR mode combo in the Main tab so the option is not shown when RenoDX is loaded.

---

## v0.12.197 (2026-03-01)

- **Main tab Updates: DC and ReShade via selectors only** - In the Main tab Updates section, both Display Commander and ReShade are now controlled by a single version selector each (no override, latest installed, or a specific X.Y.Z); load source and DC loader behaviour (load from Dll when Latest or X.Y.Z is selected) follow from that choice.
- **ReShade version list and auto-backup** - The ReShade version list is supplemented with the latest version from reshade.me (fetched once per session), and the currently loaded ReShade is auto-copied to Reshade\\Dll\\X.Y.Z when the Updates section is opened.

---

## v0.12.196 (2026-03-01)

- **ReShade version selection simplified** - ReShade load config now uses a single value like Display Commander: `""` (no override / base folder), `"latest"` (Reshade\Dll\highest), `"X.Y.Z"` (Reshade\Dll\X.Y.Z), or `"no"` (do not load ReShade). Removed Local/Shared/Specific version combo and shared path. Main tab ReShade: single combo "No ReShade", "No override", "Latest installed", then installed versions.
- **ReShade auto-backup** - When the Updates → ReShade section is opened and ReShade is loaded, the currently loaded ReShade is copied to `Reshade\Dll\X.Y.Z` (version from DLL) once if that folder does not already contain the DLLs and the loaded path is not already under Reshade\Dll\.
- **Load DC from Dll: no separate checkbox** - Removed "Load DC from Dll folder on start" checkbox. Loader behavior is implied by the Display Commander version selection: when "Latest installed" or a specific "X.Y.Z" is selected and the instance is loaded from root/game (not under Dll\), it acts as loader and loads the addon from Dll\version; "No override" means run as addon from current location.
- **Override ReShade location removed** - Removed "Override ReShade location" checkbox and path; ReShade is loaded only from the selected source (no override / latest / X.Y.Z).

---

## v0.12.195 (2026-03-01)

- **Multi-version: ignore loader when resolving conflicts** - When "Load DC from Dll folder on start" is used, the loader (e.g. WINMM.dll) sets itself to `DC_STATE_DLL_LOADER`. Multi-version detection now queries `GetDisplayCommanderState()` from each other DC module; if the other instance is the loader, it is not treated as a conflict. The addon loaded from `Dll\X.Y.Z` is allowed to run instead of refusing to load.
- **Minimum allowed version to load** - Display Commander now refuses to load if its version is below 0.12.194. Versions older than 0.12.194 log a message and return without hooking.

---

## v0.12.194 (2026-03-01)

- **Latest debug download to Dll\X.Y.Z** - "Check latest (debug)" / "Download to Dll" now extracts the release to a staging folder, reads the version from the downloaded addon DLLs, and moves files to `Dll\X.Y.Z` (version from build) instead of `Dll\latest_debug`.
- **Copy current version to Dll** - Main tab Display Commander: new "Copy current version to Dll" button copies the running addon to `Dll\X.Y.Z` if that version folder does not already contain it.
- **DisplayCommanderState enum and loader mode** - `g_display_commander_state` is now `std::atomic<DisplayCommanderState>`. New state `DC_STATE_DLL_LOADER`: when "Load DC from Dll folder on start" is enabled, the instance loaded from root (or game dir) sets itself to DLL_LOADER, loads the addon from `Dll\<selected version>`, and does not hook; the loaded addon becomes the hooking instance.
- **Load DC from Dll folder on start** - Main tab Display Commander: checkbox (default off). When on, the root/game copy acts as a loader and loads DC from `Dll\X.Y.Z` without installing hooks.
- **Override ReShade location** - Main tab ReShade: checkbox "Override ReShade location" (default off) and path input. When enabled, ReShade is loaded from the given path instead of the selected source (Local/Shared/Specific version).

---

## v0.12.193 (2026-03-01)

- **Display Commander loads even if loaded multiple times** - Addon initialization and load paths tolerate being invoked multiple times (e.g. dxgi.dll + winmm.dll as proxies, or repeated ReShade load); DC registers and runs correctly instead of failing or crashing when already loaded.

---

## v0.12.192 (2026-03-01)

- **Main tab FPS limiter quick selector** - When the FPS limiter checkbox is enabled, a quick FPS limit selector is shown just under the FPS limit slider. When monitor refresh rate is known, it shows "No Limit", divisors of refresh (e.g. 72, 48 for 144 Hz), and "VRR Cap"; when refresh rate is unknown, fixed presets only (No Limit, 30, 60, 120, 144) with no fallback.

---

## v0.12.191 (2026-03-01)

- **Multi-proxy state export** - Added `GetDisplayCommanderState()` export (returns `Undecided`, `PROXY_DLL_ONLY`, `HOOKED`, or `DO_NOTHING`) so multiple Display Commander proxy DLLs (e.g. dxgi.dll + winmm.dll + version.dll) can coexist. On load, each instance scans loaded modules; if another module reports `HOOKED`, this instance becomes `PROXY_DLL_ONLY` (registers as addon but does not install hooks). Only the first instance becomes `HOOKED` and runs multi-version detection and hook installation. Enables using Display Commander as several proxies in the same process without crashing.

---

## v0.12.190 (2026-03-01)

- **Main tab Updates: ReShade and Display Commander** - ReShade "Specific version" now shows installed versions only in the version selector; added "Download another version" (list of non-installed versions + Download). Display Commander update source: Local / Shared folder / Specific version (shared path fixed to `%localappdata%\\Programs\\Display_Commander`). Specific version: installed-only version combo, "Download latest" (to root), "Check latest (debug)" from GitHub `latest_debug` release with "Download to Dll" when not installed, and "Fetch available versions" + download selected to `Dll\\X.Y.Z`. Added "Open folder" buttons to open the ReShade and Display Commander containing folders in Explorer.

---

## v0.12.189 (2026-03-01)

- **CI: Latest Build / Latest Debug release body** - The GitHub Actions workflow now reads the version (MAJOR.MINOR.PATCH) from `CMakeLists.txt` and writes it into the release body for [Latest Build](https://github.com/pmnoxx/display-commander/releases/tag/latest_build) and [Latest Debug Build](https://github.com/pmnoxx/display-commander/releases/tag/latest_debug). "Version in binaries" and "Commit" on those releases now reflect the built version and the triggering commit instead of a fixed 0.11.0 and stale commit.

---

## v0.12.188 (2026-03-01)

- **g_reshade_module robustness** - `g_reshade_module` is now `std::atomic<HMODULE>` for thread-safe access. It is set in every ReShade load path (main_entry, addon Init, proxy LoadReShadeDll, LoadLibrary hooks) and never overwritten when already set (compare_exchange_strong). When ReShade is loaded via LoadLibrary (e.g. by the game), `OnModuleLoaded` detects ReShade64/32.dll or the ReShadeRegisterAddon export and sets `g_reshade_module`. Optional clear in `OnReshadeUnload` (commented) uses `.store(nullptr)` when re-enabled.

---

## v0.12.187 (2026-03-01)

- **ReShade load source improvements** - When "Specific version" is selected but that version is not installed, Display Commander now loads the highest available version instead of failing; the Main tab shows a warning (e.g. "Loaded ReShade 6.7.3 (selected 6.7.1 was not installed)"). Added "No ReShade" option to the load source selector so the proxy can run without loading ReShade. When ReShade is not found (empty path or DLL missing at configured path), the addon now starts in no-ReShade mode instead of showing an error message box.

---

## v0.12.186 (2026-03-01)

- **Main tab UI refactor** - Add UI for upgrading Reshade from main tab.

---

## v0.12.185 (2026-03-01)

- **ReShade load source** - Add feature to download reshade / choose local / shared reshade folder.

---

## v0.12.184 (2026-03-01)

- **Skip loading ReShade and Display Commander from addon directory when already loaded** - When loading .dc/.dc64/.dc32/.asi DLLs from the addon directory (`ProcessAttach_LoadLocalAddonDlls`), skip `LoadLibrary` for files whose version resource ProductName is "ReShade" (if ReShade is already loaded) or "Display Commander" (avoid loading ourselves or a second copy). Uses `GetFileProductNameW` (version info API) to read ProductName; comparisons are case-insensitive.

---

## v0.12.183 (2026-03-01)

- **Project structure reorganization** - Moved feature-specific modules from addon root into existing subdirs: `gpu_completion_monitoring` → `latency/`; `display_initial_state`, `display_cache`, `display_restore` → `display/`; `rundll_injection`, `rundll_injection_helpers.hpp`, `dbghelp_loader` → `utils/`. Root now holds only cross-cutting pieces (main_entry, addon, globals, swapchain_events, continuous_monitoring, resolution_helpers, process_exit_hooks, exit_handler). All includes updated; `docs/project_structure.md` and folder-by-folder move plan updated.

---

## v0.12.182 (2026-03-01)

- **RunDLL injection entry points moved** - `StartAndInject` and `WaitAndInject` (implementations and exports) moved from `main_entry.cpp` to `rundll_injection.cpp`. New `rundll_injection_helpers.hpp` declares `GetReShadeDllPath`, `InjectIntoProcess`, and `WaitForProcessAndInject` (still implemented in main_entry). Simplifies main_entry and makes future injection refactors easier.

---

## v0.12.181 (2026-03-01)

- **main_entry refactor** - Split the large `DLL_PROCESS_ATTACH` block into DllMain-safe helpers (`ProcessAttach_EarlyChecksAndInit`, `ProcessAttach_DetectReShadeInModules`, `ProcessAttach_LoadLocalAddonDlls`, `ProcessAttach_CheckNoReShadeMode`, `ProcessAttach_TryLoadReShadeFromCwd`, `ProcessAttach_DetectEntryPoint`, `ProcessAttach_TryLoadReShadeWhenNotLoaded`, `ProcessAttach_NoReShadeModeInit`, `ProcessAttach_RegisterAndPostInit`). Split `WaitForProcessAndInject` into `WaitForProcessAndInject_MarkExistingProcesses` and `WaitForProcessAndInject_ProcessSnapshot`. DllMain switch case is now a short, readable sequence.
- **ReShade state via g_reshade_module** - Removed `g_reshade_loaded`; ReShade load state is inferred from `g_reshade_module != nullptr`. All code that checked `g_reshade_loaded` now uses `g_reshade_module`. When ReShade is detected or loaded (module enum, LoadLibrary from cwd, LocalAppData, or already loaded), `g_reshade_module` is set to the ReShade HMODULE so hooks and UI have a single source of truth.

---

## v0.12.180 (2026-03-01)
Remove unused code.

---

## v0.12.179 (2026-03-01)

- **Fixed crash due to invalid arguments** - XInput hook could crash when Steam overlay (or other code) called XInput with an pState being nullptr to check whenever device is connected.

---

## v0.12.178 (2026-03-01)

- **CI: Latest Debug Build** - GitHub Actions now builds a Debug configuration with PDB symbols on every push to main and publishes it as the "Latest Debug Build" release (tag `latest_debug`). README and Continuous Integration section updated with a link to the debug release for debugging and crash analysis.

---

## v0.12.177 (2026-03-01)

- **FPS limiter UI reorganized** - Main tab display settings: FPS limiter section now shows (1) enable checkbox + FPS limit slider, (2) enable background checkbox + background FPS limit slider, (3) FPS limiter mode combo, then a subheader "Advanced FPS limiter settings" with all mode-specific options (Reflex/OnPresent/Latent Sync), Limit Real Frames, No Render/Present in Background, and Quick FPS limit changer. Single `DrawDisplaySettings_FpsLimiter` entry point; VSync & Tearing no longer draws the FPS sliders (moved into FPS limiter block).

---

## v0.12.176 (2026-03-01)

- **FPS limiter: enable checkbox instead of "Disabled" mode** - Replaced the "Disabled" option in the FPS limiter mode combo with a separate "FPS limiter enabled" checkbox (default on). The combo now has three modes only: Default (OnPresent sync), Reflex, and Sync to Display Refresh Rate (Latent Sync). Unchecking the checkbox disables all FPS limiting; the selected mode applies only when the limiter is enabled. Removed `FpsLimiterMode::kDisabled` from the enum; Reflex "when limiter off or Latent Sync" uses the same Reflex combo as before. Safemode sets the checkbox to off instead of the removed Disabled mode. No migration: existing configs with old mode value 3 are clamped to 2 (Latent Sync).

---

## v0.12.175 (2026-03-01)

- **Window mode and prevent fullscreen merged** - Combined the Main tab "Window Mode" dropdown and the Advanced tab "Prevent Fullscreen" checkbox into a single setting. Window Mode now has four options: "No changes" (no prevent fullscreen, no resize), "Prevent exclusive fullscreen / no resize" (new default; prevent fullscreen only), "Borderless fullscreen", and "Borderless windowed" (last two prevent fullscreen and apply resize as before). Removed the separate Prevent Fullscreen option from the Advanced tab. Safemode now sets window mode to "No changes" instead of toggling the removed checkbox. Move-to-display hotkeys (Win+Left/Right, primary/secondary) temporarily switch to borderless fullscreen when in "No changes" or "Prevent exclusive fullscreen / no resize" so the move is applied. No migration; existing saved window_mode values (0/1/2) unchanged.

---

## v0.12.174 (2026-03-01)

- **32-bit build: Ninja preset and parallel builds** - Added `CMakePresets.json` with single-config Ninja preset for 32-bit (`ninja-x86`). `bd32.ps1` / `bd32_core.ps1` now prefer Ninja when `vcvars32.bat` is available (via vswhere), running configure and build in a 32-bit environment for full parallel compilation. Fallback remains Visual Studio generator with MSBuild intra-project parallelism (`CL_MPCount`). Switched from Ninja Multi-Config to single-config Ninja to avoid object-order dependency errors with generated `.rc` files; build type is passed as `CMAKE_BUILD_TYPE` at configure time.

---

## v0.12.173 (2026-03-01)

- **dc_service: ReShade download and DLL in script folder** - `download_dc32_winmm.bat` and `download_dc64_winmm.bat` now download ReShade Addon installer (ReShade_Setup_6.7.3_Addon.exe) to shared folder `Display_Commander/Reshade_Setup` when missing, and ensure `Reshade32.dll` / `Reshade64.dll` are present in the script folder (extracted from the installer when needed). Shared folder avoids redownload when running either script.

---

## v0.12.172 (2026-03-01)

- **Add Swapchain HDR Upgrade (scRGB / HDR10)** - Main tab (Brightness and AutoHDR): checkbox "Swapchain HDR Upgrade" and "HDR mode" selector (scRGB default, HDR10). Upgrades swap chain to HDR on creation for DXGI; requires Windows HDR or HDR-capable display. Credits: approach inspired by [AutoHDR-ReShade](https://github.com/EndlesslyFlowering/AutoHDR-ReShade) (EndlesslyFlowering).

---

## v0.12.171 (2026-02-28)

- **AutoHDR UI** - Warning shown only when AutoHDR is on and backbuffer is 8-bit: "Recommend RenoDX for SDR->HDR swapchain upgrade." Removed RenoDX link button and "only applies" wording; simplified checkbox tooltip.

---

## v0.12.170 (2026-02-28)

- **Windows Gaming Input: remove __try/__except** - Removed MSVC SEH from `HStringToNarrowSafe` in `windows_gaming_input_hooks.cpp` so the addon builds on toolchains that do not support `__try`/`__except`. HSTRING-to-UTF-8 conversion for RoGetActivationFactory logging is unchanged; invalid HSTRING is no longer caught (defensive only).

---

## v0.12.169 (2026-02-28)

- **AutoHDR UI warning and RenoDX link** - Main tab Brightness and AutoHDR: added visible warning that AutoHDR only applies the Perceptual Boost shader and requires an external addon (e.g. RenoDX) to upgrade swapchain from SDR to HDR; updated checkbox tooltip; added "RenoDX (open in browser)" button linking to recommended addon (https://github.com/clshortfuse/renodx). Future: autodownload option for addon.

---

## v0.12.168 (2026-02-28)

- **Bug fixes (detour safety and validation)** - Addressed items from the bug-detection audit: null checks before calling `_Original` in detours (SetWindowLong*, GetModuleHandleEx, Rand_s, SendInput, slUpgradeInterface, D3D9 Present, NvLL Vulkan SetSleepMode, DXGI Present/Present1 early-return paths); null checks for output pointers before calling original API (GetGUIThreadInfo pgui, CreateDXGIFactory2 ppFactory, GetCursorPos lpPoint, GetKeyboardState lpKeyState, GetFullscreenState pFullscreen, WM_WINDOWPOSCHANGED pWp); early return with error when input is invalid (GetModuleHandleEx phModule, Rand_s randomValue, SendInput pInputs when nInputs > 0); REFIID logging fixed via FormatRefIid() in CreateDXGIFactory2/D3D12CreateDevice; ReleaseDC(swapchain_hwnd, hdc) in window_management; WStringToUtf8 size <= 1 guard in audio_management; ApplyDisplaySettingsDXGI LogInfo format/argument count; main_entry snprintf %ls for wide strings; DXGI GetDesc/GetDesc1/CheckColorSpaceSupport and DInput/display_settings/TranslateMessage/DispatchMessage/GetMessage/PeekMessage validation or _Original guards as documented in `docs/tasks/bug_detection_task.md`.

---

## v0.12.167 (2026-02-28)

- **Reflex-only latency** - Removed the LatencyManager abstraction; latency is now Reflex-only. Replaced `g_latencyManager` with `g_reflexProvider` (ReflexProvider). Deleted `latency_manager.cpp` and `latency_manager.hpp` (ILatencyProvider, LatencyTechnology, LatencyConfig). ReflexProvider is the single public API: Initialize, InitializeNative, Shutdown, SetMarker, ApplySleepMode, Sleep, UpdateCachedSleepStatus, GetSleepStatus; marker counting and sleep/ApplySleepMode stats moved into ReflexProvider. SleepStatusUnavailableReason simplified (kNoReflex, kReflexNotInitialized); SleepStatusUnavailableReasonToString moved to globals.hpp. PCLSTATS_DEFINE() moved to reflex_provider.cpp.

---

## v0.12.166 (2026-02-28)

- **Dead code removal** - Removed unused/orphaned API and declarations: GetQPCallingModules(), GetHookIdentifierByName() (timeslowdown_hooks); LatencyManager::GetCurrentTechnology(), GetCurrentTechnologyName(), SetConfig(), GetConfig(), IncreaseFrameId() (latency_manager); ReflexManager::IncreaseFrameId() (reflex_manager); extern GetTargetFps() from latency_manager. Audit and checklist updated (runs 68–78).

---

## v0.12.165 (2026-02-28)

- **Dead code removal** - Too long to count.

---

## v0.12.164 (2026-02-28)

- **Dead code removal** - Removed unused code and one hook module: (1) Orphaned comment `// #define TRY_CATCH_BLOCKS` in `continuous_monitoring.cpp`. (2) `HookSuppressionManager::WasHookInstalled()` (never called). (3) **WinMM joystick hooks** — deleted `hooks/winmm_joystick_hooks.cpp` and `.hpp`; removed WINMM_JOYSTICK from DllGroup, HookType, hook suppression settings, and hook stats UI; removed `InstallWinMMJoystickHooks` call from loadlibrary; removed `HOOK_joyGetPos`/`HOOK_joyGetPosEx` and `InputApiId::WinMmJoystick` from windows_message_hooks and input_activity_stats. WinMM proxy DLL and timeslowdown’s `timeGetTime` (winmm.dll) are unchanged. Audit doc `docs/tasks/dead_code_and_unused_files_audit.md` and checklist updated.

---

## v0.12.163 (2026-02-28)

- **DualSense HID vibration (rumble)** - When "Use DualSense as XInput" is enabled, XInputSetState(0) now drives the first DualSense via HID output report (USB report ID 0x02, rumble flags + left/right motor 0–255). DualSenseHIDWrapper::SetRumble(device_index, left_speed, right_speed) sends the report; Bluetooth rumble (report 0x31 + CRC) not implemented yet. Vibration amplification applies before sending.
- **Vibration test for DualSense** - XInput tab vibration test (Test Left/Right Motor, Stop Vibration) now uses XInputSetState_Detour instead of XInputSetState_Direct so controller 0 uses the same path as in-game (DualSense HID rumble when enabled). Added public XInputSetState_Detour and fallback to XInputSetState_Direct when no XInput DLL is hooked so the test works before any game loads XInput.

---

## v0.12.162 (2026-02-28)

- **DualSense: remove Battery & Power subsection** - Removed the "Battery & Power" collapsing section from DualSense Data in both the DualSense widget (Input Report) and the XInput widget to fix a crash-to-desktop when expanding that section. The subsection displayed battery percent, power state, USB/headphones/mic flags, etc.; the crash was likely from invalid or uninitialized data when opening it.

---

## v0.12.161 (2026-02-28)

- **DualSense HID: background poll thread** - ReadFile_Direct for DualSense now runs on a dedicated background thread instead of the game thread. The thread starts when DualSensePollingOnce (or UpdateDeviceStates) is called at least once. XInputGetState path reads cached state via RunWithDevicesSharedLock; no ReadFile on the game thread after the thread is running. Reduces input latency by moving HID I/O off the critical path.
- **DualSense: devices_lock_** - SRWLOCK protects device list/state: background thread holds exclusive lock while updating from HID; readers use RunWithDevicesSharedLock for shared access. Thread is stopped and joined in Cleanup().

---

## v0.12.160 (2026-02-28)

- **DualSense HID: setBufferCount(2)** - After opening a DualSense HID device we now call `DeviceIoControl(IOCTL_SET_NUM_DEVICE_INPUT_BUFFERS, 2)`. Caps the HID input queue to 2 reports so the "latest" report stays fresher and can reduce latency when reading at high rate or with a background polling thread.

---

## v0.12.159 (2026-02-28)

- **DualSense HID: setPollingFrequency(0)** - After opening a DualSense HID device we now call `DeviceIoControl(IOCTL_HID_SET_POLL_FREQUENCY_MSEC, 0)`. Poll interval 0 means irregular reads: each ReadFile returns the latest report without waiting for a fixed interval, reducing latency when we poll at our own rate.
- **DualSense: HID report rate and "ever called"** - Per-device rate (reports/sec) for the packet-number-changed path; `packet_rate_ever_called` records whether that path has run at least once. DualSense widget device details show "HID reports: X.X/sec" or "HID reports: never" with tooltips.
- **Controller tab: Input polling rates** - New "Input polling rates" section shows XInput GetState(0) calls/sec (rolling 1s) and DualSense HID reports/sec (first device). Uses GetOriginalTickCount64 so time-slowdown does not skew rates.
- **Controller tab: single entry point** - Full Controller tab content is drawn by `DrawControllerTab()` in the XInput widget (Active input APIs, Input polling rates, XInput widget, Remapping widget). New UI calls only this so adding widgets in one place keeps both UIs in sync.

---

## v0.12.157 (2026-02-28)

- **XInputGetState(0) last duration (Event Counters)** - Controller tab → Event Counters now shows "XInputGetState(0) last duration: X.XXX ms" for the most recent call when the game polls controller 0. A RAII scoped timer runs only when `dwUserIndex == 0`; on scope exit a lambda records the elapsed time so the UI can display it. Helps gauge detour overhead.

---

## v0.12.156 (2026-02-28)

- **Dead code removal** - Removed unused/orphaned code: (1) Display Settings Debug tab (`display_settings_debug_tab.cpp`/`.hpp`, never wired into UI). (2) `#if 0` block in `dinput_hooks.cpp` (~165 lines of disabled DirectInput device-state detours). (3) `#ifdef TRY_CATCH_BLOCKS` blocks in `main_entry.cpp` and `continuous_monitoring.cpp` (macro never defined). (4) Unused `ParseDisplayNumberFromDeviceIdUtf8()` in `display_cache.cpp`. Audit doc `docs/tasks/dead_code_and_unused_files_audit.md` updated.

---

## v0.12.155 (2026-02-28)

- **RoGetActivationFactory: log all classes** - The Windows.Gaming.Input hook now logs every distinct (IID, activatableClassId) pair seen from RoGetActivationFactory once (e.g. "RoGetActivationFactory new pair: riid=... activatableClassId=..."). HSTRING is read via crash-safe HStringToNarrowSafe (SEH and WindowsGetStringRawBuffer from combase.dll) so invalid HSTRINGs do not cause AVs. Helps diagnose which WinRT classes games request.

---

## v0.12.154 (2026-02-28)

- **HID suppression: crash fix in CreateFile detours** - CreateFileA/CreateFileW detours no longer update HID device stats or call XInputWidget shared state when HID suppression is disabled. Previously the stats block ran for any HID device path, which could run before the XInput widget was initialized and cause a crash. The block is now gated with `ShouldSuppressHIDInput()` so it only runs when HID suppression is enabled.

---

## v0.12.153 (2026-02-28)

- **Removed global "Suppress Windows.Gaming.Input" setting** - The single global `suppress_windows_gaming_input` option was removed from Advanced tab and XInput widget. WGI suppression is now controlled only by the per-game-type options ("Suppress WGI for Unity games" / "Suppress WGI for non-Unity games") and by the hook suppression setting (Windows.Gaming.Input in Hook Stats / Advanced). WGI hook installation no longer checks the removed setting; only `HookSuppressionManager` and the per-game-type logic apply.

---

## v0.12.152 (2026-02-28)

- **Active input APIs (Controller tab)** - Controller tab now shows "Active input APIs (last 10s)" derived from a single `InputActivityStats` class: XInput, DirectInput 8/7, Raw Input, HID, Windows.Gaming.Input, winmm joystick, and **GameInput (IGameInput)**. All existing input hooks update activity via `MarkActiveByHookIndex`; WGI and GameInput have dedicated hooks that call `MarkActive`. GameInput is detected by hooking `GameInputCreate` when the game loads **GameInput.dll** (Microsoft Game Input redist); LoadLibrary handling now installs GameInput hooks for `gameinput.dll` and WGI hooks only for `windows.gaming.input` modules.

---

## v0.12.151 (2026-02-28)

- **Hook statistics cleanup** - Removed duplicate `g_hid_api_stats`; HID hooks now use only `g_hook_stats` (Hook Stats tab). Kept `g_hid_device_stats` for HID device-type counts (DualSense/Xbox/generic). Display Settings hooks (ChangeDisplaySettings*, ShowWindow, SetWindowPos, SetWindowLong*) now update `g_hook_stats` so they appear in Hook Stats. Added `HookIndex hook_index` to `HookInfo` and a compile-time `static_assert` so `g_hook_info` array order stays aligned with the `HookIndex` enum.

---

## v0.12.150 (2026-02-28)

- **Controller tab added** - New Controller tab (XInput monitoring, remapping, HID devices, Battery Status, DualSense Input Report, etc.). Collapsible sections use indent/unindent at call site so the ImGui stack stays balanced and early returns cannot leave indent unmatched.

---

## v0.12.149 (2026-02-27)

- **Fix DX11 games not working with ReShade loaded** - DX11 games now work correctly when ReShade is loaded (addressing CreateDXGIFactory/CreateDXGIFactory1/CreateDXGIFactory2 hook resolution and DX11 device/swapchain creation with ReShade in the chain).

---

## v0.12.148 (2026-02-27)

- **D3D11 hooking in no-ReShade mode** - Added fps limiter support for DX11 in "no reshade mode".

---

## v0.12.147 (2026-02-27)

- **DXGI proxy: factory vtable hooking from CreateDXGIFactory1/2** - When a factory is returned from CreateDXGIFactory1 or CreateDXGIFactory2, the proxy now installs the IDXGIFactory::CreateSwapChain (vtable+10) hook on that factory before returning. Added `TryHookFactoryVtableFromPointer` and shared `InstallFactoryCreateSwapChainVtableHook`; hooking runs only when experimental features are enabled and skips if the vtable is already hooked.
- **DXGI proxy: IDXGIFactory4–7 includes** - Added includes for `<dxgi1_4.h>`, `<dxgi1_5.h>`, and `<dxgi1_6.h>` so `__uuidof(IDXGIFactory4)` through `IDXGIFactory7` are declared. Fixed CreateDXGIFactory2 call to pass all three arguments (Flags, riid, ppFactory).

---

## v0.12.146 (2026-02-27)

- **XInput stick mapping: 8 sliders + same-axes** - Stick mapping now uses four parameters per axis: Min Input, Max Input, Min Output (anti-deadzone), Max Output. Input range [min%, max%] is mapped to output [min%, max%] (e.g. 30%-70% → 10%-80%). Left and right stick each have 4 sliders when "Same for both axes" is on (default), or 8 sliders (4 for X, 4 for Y) when off. Radial and square processing modes both use the new mapping. Settings and curve view updated; config backward compatible with previous deadzone/sensitivity/min-output keys.

---

## v0.12.145 (2026-02-27)

- **Block WGI for Unity only** - Windows.Gaming.Input (WGI) factory suppression now applies only when the game is Unity. Unity is detected by the presence of UnityPlayer.dll only (no other Unity DLLs are checked). When "Suppress Windows.Gaming.Input" and "Continue rendering when unfocused" are on, RoGetActivationFactory requests for three IIDs (IGamepadStatics, IGamepadStatics2, IRawGameControllerStatics) are failed with E_NOTIMPL using hardcoded GUIDs, so Unity games (e.g. Hollow Knight) fall back to XInput. Non-Unity games are unaffected and keep full WGI support.

---

## v0.12.144 (2026-02-27)

- **XInput vibration test: auto-stop and timer** - Vibration test (Left/Right/Both motors) now auto-stops after 10 s. While running, the UI shows a countdown ("Stopping in X.X s"). The 10 s check runs whenever the XInput tab is visible; Stop button still ends vibration immediately.

---

## v0.12.143 (2026-02-27)

- **D3D9 prevent fullscreen: fix D3DERR_INVALIDCALL** - When forcing windowed mode (prevent fullscreen) for D3D9 CreateDevice, the addon now sets `FullScreen_RefreshRateInHz` to 0. Leaving it at the game's fullscreen refresh rate (e.g. 180) with `Windowed=1` caused D3DERR_INVALIDCALL (0x8876086C) with some drivers (e.g. NVIDIA). In windowed mode the refresh rate must be 0 per D3D9 semantics.

---

## v0.12.142 (2026-02-27)

- **D3D11 and DXGI error logging** - When D3D11CreateDevice or D3D11CreateDeviceAndSwapChain fails, the addon now logs `[D3D11 error] <api> returned 0x<hr>` so failures appear in the log. DXGI factory swapchain creation (CreateSwapChain, CreateSwapChainForHwnd, CreateSwapChainForCoreWindow, CreateSwapChainForComposition) in the factory wrapper now logs `[DXGI error] <method> returned 0x<hr>` on failure (up to 10 times per method to avoid spam).
- **DXGI factory swapchain hooks (CreateSwapChainForHwnd, CreateSwapChainForCoreWindow)** - Added vtable detours for IDXGIFactory1::CreateSwapChainForHwnd and CreateSwapChainForCoreWindow (indices 14 and 15) with the same error logging and swapchain hooking as the existing CreateSwapChain path. Implemented `HookFactory`: when a factory is created via CreateDXGIFactory2, the addon now hooks the factory vtable at CreateSwapChain (10), CreateSwapChainForHwnd (14), and CreateSwapChainForCoreWindow (15). New swapchains created via any of these paths are hooked and get the same DXGI error logging for subsequent calls.

---

## v0.12.141 (2026-02-27)

- **D3D9 CreateTexture experimental fix** - Experimental fix for CreateTexture (D3D9 pool upgrade / D3D9Ex path).

---

## v0.12.140 (2026-02-27)

- **D3D9 CreateDevice/CreateDeviceEx full-argument logging** - CreateDevice and CreateDeviceEx detours now log all arguments before any modifications, after present-parameter upgrades, and on success or failure. Logged: Adapter, DeviceType, hFocusWindow, BehaviorFlags, ppReturnedDeviceInterface; full D3DPRESENT_PARAMETERS (BackBufferWidth/Height/Format/Count, MultiSampleType/Quality, SwapEffect, hDeviceWindow, Windowed, EnableAutoDepthStencil, AutoDepthStencilFormat, Flags, FullScreen_RefreshRateInHz, PresentationInterval); for CreateDeviceEx also D3DDISPLAYMODEEX when non-null. Success/failure lines include hr and device pointer. Enables diagnosing D3D9 device creation failures (e.g. when creation appeared to hang after "Forcing windowed mode" with no outcome log).

---

## v0.12.139 (2026-02-27)

- **XInput hooks fix (e.g. Hollow Knight)** - XInput hooks were previously disabled by a stub in `InstallXInputHooks`; the stub was removed so hooks install correctly. Added a retry of `InstallXInputHooks(nullptr)` in `DoInitializationWithHwnd` so games that load XInput before the first present get hooked. Added "Suppress Windows.Gaming.Input (use XInput)" option in the XInput widget so games that use Windows.Gaming.Input can be forced to use XInput instead (with a warning when XInput is on but WGI is not suppressed). Exposed `IsXInputHooksInstalled()` for UI/status.

---

## v0.12.138 (2026-02-27)

- **DXGI error logging and re-enabled swapchain hooks** - All IDXGISwapChain / IDXGISwapChain1–4 and IDXGIOutput HRESULT-returning methods now log failures: each method logs up to 10 times per session via an internal static counter, using a shared `LogDxgiErrorUpTo10` helper and `[DXGI error] <method> returned 0x<hr>`. Re-enabled all vtable hooks in `HookSwapchain`: GetBuffer (9), GetDesc (12), GetFrameStatistics (16), GetLastPresentCount (17), GetDesc1/GetFullscreenDesc/GetHwnd/GetCoreWindow (18–21), IsTemporaryMonoSupported/GetRestrictToOutput/SetGetBackgroundColor/SetGetRotation (23–28), full IDXGISwapChain2 block (29–35), GetCurrentBackBufferIndex (36), SetHDRMetaData (40). Non-critical hook failures no longer abort hooking.

---

## v0.12.137 (2026-02-27)

- **D3D9 → D3D9Ex / flip swapchain upgrade in no-ReShade mode** - Full support for upgrading D3D9 games to D3D9Ex and FLIPEX when running without ReShade. Separate settings: "Enable D3D9 FLIPEX (with ReShade)" vs "Enable D3D9 FLIPEX (no-ReShade mode)" so ReShade and standalone paths can be configured independently. D3D9Ex resource creation: when the game passes D3DPOOL_MANAGED (1), the addon now passes the D3D9Ex managed pool (6) to CreateTexture/CreateVertexBuffer/CreateIndexBuffer/CreateVolumeTexture/CreateCubeTexture/CreateOffscreenPlainSurface so creation succeeds on IDirect3DDevice9Ex. Main tab no-ReShade section shows "Last D3D9 (no-ReShade)" state (CreateDevice vs CreateDeviceEx, swap effect, back buffer count, sync interval, windowed/fullscreen). PresentEx hook uses the appropriate FLIPEX setting based on whether ReShade is loaded.

---

## v0.12.136 (2026-02-27)

- **VSync & Tearing: Reshade vs no-ReShade UI** - Main tab "VSync & Tearing" checkboxes are split into two code paths. `DrawDisplaySettings_VSyncAndTearing_Checkboxes` was renamed to `DrawDisplaySettings_VSyncAndTearing_Checkboxes_Reshade` (used when ReShade is loaded). New `DrawDisplaySettings_VSyncAndTearing_Checkboxes_NoReshadeMode` is used when running without ReShade (e.g. D3D9 FLIPEX from CreateDevice upgrade): same options (Force VSync ON/OFF, Prevent Tearing, Increase Backbuffer to 3, Enable Flip Chain, Enable Flip State) are shown; DXGI vs D3D9 visibility is derived from present traffic and D3D9 present hooks instead of ReShade swapchain/device API.

---

## v0.12.135 (2026-02-27)

- **D3D9 FPS limiter in no-ReShade mode** - When the addon is used without ReShade (e.g. standalone or proxy d3d9), D3D9 device creation is now hooked via Direct3DCreate9/Direct3DCreate9Ex and IDirect3D9::CreateDevice / IDirect3D9Ex::CreateDeviceEx. The first created device gets Present/PresentEx and vtable hooks, so the FPS limiter works for D3D9 games even when ReShade is not loaded. The FPS counter does not work in this mode (it relies on ReShade swapchain/overlay); only the limiter is active.

---

## v0.12.134 (2026-02-27)

- **VRAM info: create DXGI factory and adapter once** - `GetVramInfo` (used by Main tab and overlay for VRAM used/total) no longer calls `CreateDXGIFactory1` and `EnumAdapters1` every frame. It now uses the shared DXGI factory and caches the first adapter (IDXGIAdapter3); only `QueryVideoMemoryInfo` runs per query. Cache is thread-safe (SRWLOCK) and is cleared on query failure (e.g. device removed) so the next call re-creates the adapter.

---

## v0.12.133 (2026-02-27)

- **D3D9 device error logging (59 methods)** - Hook all HRESULT-returning IDirect3DDevice9/IDirect3DDevice9Ex methods and log every failure; on first failure per method also log full arguments and HRESULT name (e.g. D3DERR_INVALIDCALL). Covers Reset, BeginScene, EndScene, Clear, TestCooperativeLevel, CreateAdditionalSwapChain, GetBackBuffer, GetSwapChain, all Create* (texture, VB, IB, render target, depth stencil, offscreen surface, state block, vertex declaration, vertex/pixel shader, query), UpdateSurface, UpdateTexture, GetRenderTargetData, GetFrontBufferData, StretchRect, ColorFill, SetRenderTarget, GetRenderTarget, SetDepthStencilSurface, GetDepthStencilSurface, CreateStateBlock, BeginStateBlock, EndStateBlock, SetStreamSource, SetIndices, SetVertexDeclaration, SetFVF, SetStreamSourceFreq, DrawPrimitive, DrawIndexedPrimitive, DrawPrimitiveUP, DrawIndexedPrimitiveUP, ProcessVertices, SetViewport, SetTransform, SetRenderState, GetTexture, SetTexture, SetVertexShader, SetPixelShader, and Device9Ex: CheckDeviceState, CreateRenderTargetEx, CreateOffscreenPlainSurfaceEx, CreateDepthStencilSurfaceEx, ResetEx, GetDisplayModeEx. Plan and optional future methods documented in `docs/tasks/d3d9_error_logging_plan.md`.
- **D3D9 vtable install log** - `InstallD3D9DeviceVtableLogging` now logs the device pointer when installing hooks (after the "already installed" check).

---

## v0.12.132 (2026-02-27)

- **D3D9 CreateTexture error diagnostics** - When `IDirect3DDevice9::CreateTexture` fails, the first failure in a session now logs full arguments (device, Width, Height, Levels, Usage, Format, Pool, ppTexture, pSharedHandle) and the HRESULT name (e.g. D3DERR_INVALIDCALL for 0x8876086C). Later failures still log only the short error line to avoid log spam.

---

## v0.12.131 (2026-02-27)

- **Log level filter** - When the logging level is set to "Warning" (or "Error Only"), INFO and Debug lines were still written because some code called the logger directly (`display_commander::logger::LogInfo`, `LogInfoDirectSynchronized`, or `DisplayCommanderLogger::Log`) and bypassed the level check in `utils/logging.cpp`. The minimum log level is now enforced inside the logger: `DisplayCommanderLogger::Log()` and the namespace helpers (`LogInfo`, `LogWarning`, `LogDebug`, `LogInfoDirectSynchronized`) all respect `g_min_log_level`, so only messages at or above the selected severity are written.

---

## v0.12.130 (2026-02-27)

- **Fix DX9 UI crash in Main tab (VSync & Tearing)** - Crash occurred in the present-mode line when calling Discord overlay visibility check (`IsWindowWithTitleVisible`) on the D3D9 path. Discord overlay check and warning are now skipped when the API is D3D9 so the UI no longer crashes or hangs when the overlay is open with a D3D9 game.
- **VSync & Tearing tooltip and checkboxes** - Tooltip context now keeps the swapchain desc alive (`desc_holder`) to avoid use-after-free if the desc is updated while the tooltip is open. "Enable Flip Chain" / `is_flip` is computed only for DXGI APIs (not D3D9) to avoid comparing D3D9 present_mode to DXGI constants.
- **Main tab crash diagnosis** - Added `RECORD_DETOUR_CALL` at entry of all main-tab draw functions (DrawMainNewTab, DrawDisplaySettings, DrawDisplaySettings_*, DrawAudioSettings, DrawWindowControls, DrawImportantInfo, frame graphs, overlay, etc.) and granular points inside `DrawDisplaySettings_VSyncAndTearing_PresentModeLine` so crash reports show the last reached call site (function:line).

---

## v0.12.129 (2026-02-27)

- **D3D9 vtable indices** - Fixed IDirect3DDevice9 vtable indices to match d3d9.h / ReShade declaration order. CreateTexture..CreateDepthStencilSurface are 23-29 (was 21-27); CreateOffscreenPlainSurface is 36 (was 28). Added `d3d9_vtable_indices.hpp` with a full `VTable` enum for all IDirect3DDevice9/IDirect3DDevice9Ex slots; Present and PresentEx hooks now use `VTable::Present` and `VTable::PresentEx` instead of magic 17 and 121.
- **D3D9 detour first-call logging** - Each D3D9 device vtable detour (CreateTexture, CreateVolumeTexture, CreateCubeTexture, CreateVertexBuffer, CreateIndexBuffer, CreateOffscreenPlainSurface, CreateRenderTarget, CreateDepthStencilSurface) logs once on first call: `[D3D9] First call: IDirect3DDevice9::<Method>`.

---

## v0.12.128 (2026-02-27)

- **DXGI flip state removal** - Removed `GetIndependentFlipState`, `DxgiBypassMode`, and `GetFlipStateForAPI`. DXGI flip state is no longer queried or shown in the main tab, swapchain tab, overlay, or Reflex section. PresentMon still reports flip state from ETW using a simpler `PresentMonFlipMode` enum (Unset, Composed, Overlay, IndependentFlip, Unknown) in the PresentMon ETW subsection only.

---

## v0.12.127 (2026-02-27)

- **Fix D3D9 device vtable logging crash** - Install D3D9 device vtable logging (CreateTexture, CreateRenderTarget, etc.) only when Present hooks were installed successfully (i.e. when the device is IDirect3DDevice9Ex). On base IDirect3DDevice9 the device from ReShade's get_native() can be a proxy whose vtable layout may not match, causing ACCESS_VIOLATION in the game (e.g. Assassin's Creed Brotherhood). Vtable logging is now skipped for non-Ex D3D9 devices.

---

## v0.12.126 (2026-02-27)

- **Fix controller support in Death Stranding** - Default for "Suppress Windows.Gaming.Input" (Advanced tab) changed to off; setting key renamed to SuppressWindowsGamingInput2 so existing configs pick up the new default. Restores controller input when using the addon with Death Stranding.

---

## v0.12.125 (2026-02-27)

- **OpenGL FPS limiter** - Use **wglSwapBuffers** as an FPS limiter call site (same pattern as D3D9 Present). Added `FpsLimiterCallSite::opengl_swapbuffers`; when chosen, custom FPS limiter and frame-time recording run from the OpenGL present path (ChooseFpsLimiter, OnPresentFlags2, RecordNativeFrameTime, RecordFrameTime, HandlePresentAfter). OpenGL games can use the same FPS limiter as D3D9/DXGI with automatic source selection.

---

## v0.12.124 (2026-02-27)

- **D3D9 device vtable logging** - Hook all IDirect3DDevice9 resource-creation methods that ReShade wraps: CreateTexture, CreateVolumeTexture, CreateCubeTexture, CreateVertexBuffer, CreateIndexBuffer (in addition to existing CreateRenderTarget, CreateDepthStencilSurface, CreateOffscreenPlainSurface). Each detour uses RECORD_DETOUR_CALL and logs on FAILED(hr).
- **D3D9 Active APIs in Main tab** - When IDirect3DDevice9::Present or PresentEx is called, D3D9 now appears under "Active APIs" in the Main tab (present traffic timestamp was already updated for Present; PresentEx detour now updates it as well).

---

## v0.12.123 (2026-02-27)

- **OpenGL and PCLStats ETW hooks take HMODULE** - `InstallOpenGLHooks` and `InstallPCLStatsEtwHooks` now take an `HMODULE` argument (the loaded module). Call sites in the LoadLibrary/OnModuleLoaded path pass the module handle so hooks are installed on the correct DLL when the addon is used as a proxy (e.g. opengl32 or advapi32). Aligns with the existing DirectInput/DirectInput8/DbgHelp pattern.

---

## v0.12.122 (2026-02-27)

- **D3D9 proxy (Wine d3d9.spec parity)** - Added missing d3d9.dll exports: `Direct3DShaderValidatorCreate9` and `DebugSetMute`, with forwarding to the real system d3d9.dll. Fixed exports.def typo (`EXPORTS` was written as `` `XPORTS ``), which caused linker failures when building the addon as a proxy DLL.

---

## v0.12.121 (2026-02-27)

- **Background FPS** - Default background FPS limit changed from 30 to 60. Added "Background FPS" checkbox (default off): when off, the game uses the same FPS limit in background as in foreground; when on, the background limit slider applies. Checkbox and limit slider are on the same line; slider is greyed out when the checkbox is off.

---

## v0.12.120 (2026-02-27)

- **Frame timeline (Reflex path)** - Added placeholder UI message when native Reflex is active: "Frame timeline: not implemented yet for Reflex path." in the performance overlay section.

---

## v0.12.119 (2026-02-27)

- **Crash handler refactor** - Removed duplication between `VectoredExceptionHandler` and `UnhandledExceptionHandler`. Shared logic moved into `LogCrashReport(PEXCEPTION_POINTERS, header_line, log_section_context)` and `WriteMultiLineToDebugLog`; both handlers now call `LogCrashReport` with the appropriate header and section-context flag. Unhandled report now also logs system memory load (aligned with VEH).

---

## v0.12.118 (2026-02-27)

- **Crash/exit handler logging** - Crash and vectored exception handler paths now use `LogInfoDirectSynchronized` instead of `LogInfo`. `WriteToDebugLog` and the single exit message in `OnHandleExit` write directly to the log file (synchronized, with flush), so crash reports are not lost if the logger's writer thread is blocked or the process is in a bad state.

---

## v0.12.117 (2026-02-26)

- **Inject Reflex checkbox (Main tab)** - Added "Inject Reflex" checkbox on the Main tab (default off), shown only when native Reflex is not active. When enabled, the addon injects Reflex (sleep + latency markers) for games without native Reflex support.

---

## v0.12.116 (2026-02-26)

- **DirectInput hooks split by DLL** - DirectInput install is now split into `InstallDirectInput8Hooks(HMODULE)` (dinput8.dll) and `InstallDirectInputHooks(HMODULE)` (dinput.dll). Both are called from `OnModuleLoaded` with the loaded module handle as argument, so the correct module is hooked without `GetModuleHandle` lookup.
- **Separate HookType for DirectInput 8** - Added `HookType::DINPUT8` for dinput8.dll (DirectInput8Create) alongside existing `HookType::DINPUT` for dinput.dll (DirectInputCreateA/W). Hook suppression settings now have separate `DInput8Hooks` / `SuppressDInput8Hooks` / `DInput8HooksInstalled` in `DisplayCommander.HookSuppression` and `DisplayCommander.HooksInstalled`.

---

## v0.12.115 (2026-02-26)

- **DirectInput and OpenGL hooks via OnModuleLoaded** - Fixed creating hooks when Display Commnader is used as dll proxy.
- **PCLStats ETW hooks via OnModuleLoaded** - Fixed creating hooks when Display Commander is used as dll proxy.

---

## v0.12.114 (2026-02-26)

- **Suppress Windows.Gaming.Input UI** - "Suppress Windows.Gaming.Input" checkbox moved from Advanced tab to Main tab (Window Control), shown directly below "Continue Rendering in Background". Checkbox is only visible when Windows.Gaming.Input hooks are installed for the current process (`g_windows_gaming_input` / WGI hooks active). Added global atomic `g_windows_gaming_input` (set on hook install/uninstall and when a suppressible WGI factory request is seen).

---

## v0.12.113 (2026-02-26)

- **Suppress Windows.Gaming.Input (narrower)** - "Suppress Windows.Gaming.Input" now only fails three RoGetActivationFactory requests (IGamepadStatics, IGamepadStatics2, IRawGameControllerStatics). Other Windows.Gaming.Input interfaces (racing wheel, arcade stick, flight stick, etc.) are passed through so they keep working when the option is enabled.

---

## v0.12.112 (2026-02-26)

- **Reflex RestoreSleepMode crash fix** - Fixed ACCESS_VIOLATION (0xC0000005) in dxgi when using "Game Defaults" Reflex mode. `RestoreSleepMode` was calling NVAPI with a null device when the game had never called `NvAPI_D3D_SetSleepMode`; it now returns early if the device is null and uses a default params struct when params were not stored. `NvAPI_D3D_SetSleepMode_Direct` now rejects null device or params and returns `NVAPI_INVALID_ARGUMENT` instead of calling into the driver.
- **PDB copied next to addon DLL** - CMake post-build step copies the addon PDB into the same directory as the DLL so debug symbols are available for crash dumps when deploying to ReShade.

---

## v0.12.111 (2026-02-26)

- **Stuck-report direct logging (relative time only)** - The stuck-methods / undestroyed-guards report now writes to the log file directly from the same thread that runs `CheckStuckMethodsAndLogUndestroyedGuards` via `LogInfoDirectSynchronized`, so output is visible even if the logger's writer thread is blocked. Timestamps use relative time only (`t+XX.Xs`, `X.Xs ago`) from `get_now_ns()` with no `FileTimeToLocalFileTime` or `FileTimeToSystemTime` system calls. Added `g_global_frame_id_last_updated_ns` and `g_last_window_message_processed_ns` (set alongside existing filetime globals) so the report shows "last_updated=X.Xs ago" and "last Windows message processed: X.Xs ago" without wall-clock conversion.

---

## v0.12.110 (2026-02-26)

- **LoadLibrary hooks: g_module_srwlock never held during system calls** - Module tracking now uses two helpers: `FillModuleInfoFromHandle` (system calls only, no lock) and `TryAddModuleUnderLock` (lock only, no system calls). All six detours (LoadLibraryA/W, LoadLibraryExA/W, LoadPackagedLibrary, LdrLoadDll) call the original API first, then fill module info without the lock, then update shared state under the lock only. This avoids holding `g_module_srwlock` across GetModuleFileNameW, GetModuleInformation, or GetModuleFileTime.

---

## v0.12.109 (2026-02-26)

- **Stuck methods / undestroyed guards report** - The periodic stuck-methods and undestroyed-detour-guards diagnostic now flushes logs so the output is visible in ReShade logs.

---

## v0.12.108 (2026-02-26)

- **FPS limit change in logs** - FPS limiter changes are now logged so users can see when the limit is applied or changed in ReShade logs.

---

## v0.12.107 (2026-02-26)

- **DXGI Present re-entrancy guard** - Added an atomic re-entrancy guard in the DXGI Present detours so that when the detour is already executing (e.g. Present1 calling back into Present), the inner call bypasses addon logic and calls the original directly, avoiding recursion or crashes. Present1 increments the guard before calling the original and decrements on all return paths (including when the original pointer is null).

---

## v0.12.106 (2026-02-26)

- **Added "FPS Limiter Safe mode"** - Added safe mode to fps limiter in case other modes are broken.

---

## v0.12.105 (2026-02-25)

- **Active APIs (Main tab)** - Main tab now shows "Active APIs" next to "APIs (loaded by host)": a list of graphics APIs that had present/swap traffic in the last 1 second (DXGI, D3D9, or OpenGL32). Based on calls to our present detours (IDXGISwapChain::Present, IDirect3DDevice9::Present, wglSwapBuffers). Uses lock-free timestamp tracking in `present_traffic_tracking`; tooltip explains the meaning.

## v0.12.104 (2026-02-25)

- **Removed Force FG Auto (Streamline)** - Removed the "Force FG Auto (Streamline)" option from Main → Display Settings (Misc). The slDLSSGSetOptions hook and related setting have been removed; NGX parameter updates from DLSS-G still occur via slDLSSGGetState.

## v0.12.103 (2026-02-25)

- **APIs (loaded by host)** - Main tab now shows which graphics/API libraries the game (or host process) loaded via LoadLibrary, e.g. "dxgi d3d11" or "opengl32". Uses GetCallingDLL so loads from Display Commander or ReShade are excluded. Tracks dxgi, d3d9/10/11/12, ddraw, opengl32, vulkan-1, libEGL, libGLESv2.
- **LoadLibrary host-API tracking deadlock fix** - EnumerateLoadedModules no longer holds g_module_srwlock while taking g_host_loaded_apis_srwlock; host-API names are recorded after releasing the module lock to avoid deadlock with UI or other threads.

## v0.12.102 (2026-02-25)

- **Added scripts for SK-like global injection** - Added `scripts/dc_service/`: `download_dc.bat` (downloads latest_build addon .addon64/.addon32 to the script folder, copies as dc_installer64.dll for SetupDC), and `dc_start32.cmd` / `dc_start64.cmd` / `dc_stop32.cmd` / `dc_stop64.cmd` for service control.

## v0.12.101 (2026-02-25)

- **Generic dll proxy generator from Wine .spec** - Added `scripts/gen_proxy_from_spec.py`: takes DLL name and path to a Wine .spec file, outputs `xxx_proxy.cpp` and `xxx_exports.def` (fragment to paste into proxy_dll). Supports ordinal block, `@ stdcall` / `@ stub`, winmm (winmmHooked + init), d3d11 (gdi32 fallback). Winmm proxy and exports.def winmm section are now generated from `scripts/specs/winmm.spec`; exports aligned with Wine (comment-only symbols in spec are not exported).

## v0.12.100 (2026-02-25)

- **winmm.dll proxy: ordinal exports** - Added Wine-style ordinal exports: ordinal 2 = PlaySoundA (WINMM_2), ordinals 3/4 = WINMM_3/WINMM_4 stubs (forward to real winmm or return 0). Matches [Wine winmm.spec](https://github.com/wine-mirror/wine/blob/master/dlls/winmm/winmm.spec).

## v0.12.99 (2026-02-25)

- **winmm.dll proxy: added missing APIs** - Implemented the remaining winmm exports for parity with system winmm (Wine API reference): GetDriverFlags, OpenDriverA, DrvClose, DrvDefDriverProc, DrvOpen, DrvOpenA, DrvSendMessage, mmioInstallIOProc16. All forward to the real winmm.dll (or winmmHooked.dll when present).

## v0.12.98 (2026-02-25)

- **DXGI factory hooks** - Added CreateDXGIFactory2 detour and hook installation (same pattern as CreateDXGIFactory/CreateDXGIFactory1). DXGI factory hooks are disabled for now (behind experimental / hook suppression).

## v0.12.97 (2026-02-25)

- **Supports loading Display Commander through winmm.dll**

## v0.12.96 (2026-02-25)

- **Added loading Display Commander as opengl32.dll (untested)**

## v0.12.95 (2026-02-25)

- **Version resource FileDescription shows bitness** - The addon DLL's version resource FileDescription now includes "(32-bit)" or "(64-bit)" so users can tell at a glance which build they have (e.g. in Explorer file properties).

## v0.12.94 (2026-02-25)

- **Add ability to use Display Commander as d3d9.dll proxy (untested)** - Proxy DLL can be used as d3d9.dll for Direct3D 9 games; forwards all D3D9 exports to system d3d9.dll (same pattern as ddraw/dxgi). Untested.

## v0.12.93 (2026-02-25)

- **Add ability to use Display Commander as ddraw.dll proxy** - Proxy DLL can be used as ddraw.dll for DirectDraw games; forwards to system ddraw.dll (same pattern as dxgi/d3d11/d3d12).

## v0.12.92 (2026-02-25)

- **NVIDIA profile search simplification** - Profile lookup for the current exe now uses a single path: `NvAPI_DRS_FindApplicationByName` with the full exe path (no profile enumeration). Find, create, delete, get details, and set setting all go through this. Removed `NvAPI_DRS_FindProfileByName` and profile/app enumeration for finding profiles; `SetOrDeleteProfileSettingForExe` (e.g. rundll32) supports only the current process exe. Cache and refresh behavior unchanged; UI still shows at most one matching profile.

## v0.12.90 (2026-02-24)

- **Independent window hotkey** - Optional hotkey to open/close the independent (standalone) settings window. Configurable in the Hotkeys tab as "Independent window toggle"; no default binding (empty = disabled). Toggles window visibility; does not persist a separate state.
- **Independent window hotkey fix** - Hotkeys are now processed when the ReShade overlay is open or when the independent window has focus (not only when the game is in foreground), so the independent-window toggle can close the window from the standalone window.
- **Move to secondary monitor hotkey** - New hotkey "Move to secondary monitor" (default `numpad-`) sets the target display to the first non-primary monitor. Only when game is in foreground; pairs with "Move to primary monitor" (`numpad+`).
- **Hotkeys tab** - Hotkey definition count centralized as `kHotkeyDefinitionCount` (22) in `hotkeys_tab.hpp`; load/sync checks use it instead of magic numbers.

## v0.12.89 (2026-02-24)

- **Hotkeys tab / ImGui wrapper** - `DrawHotkeysTab` now takes `IImGuiWrapper&` so the Hotkeys tab can be drawn in both the ReShade overlay and the independent (standalone) UI. Enables adding the Hotkeys tab to the independent settings window when desired.

## v0.12.88 (2026-02-24)

- **Vulkan tab / ImGui wrapper** - `DrawVulkanTab` now takes `IImGuiWrapper&` so the Vulkan (experimental) tab can be drawn in both the ReShade overlay and the independent (standalone) UI. Added a **Vulkan (Experimental)** tab to the independent settings window.

## v0.12.87 (2026-02-24)

- **Performance tab / ImGui wrapper** - `DrawPerformanceTab` now takes `IImGuiWrapper&` so the tab can be drawn in both the ReShade overlay and the independent (standalone) UI. Added a **Performance** tab to the independent settings window (alongside Main, NVIDIA Profile, Advanced, Performance Overlay).

## v0.12.86 (2026-02-24)

- **Experimental: flip swapchain upgrade crash prevention** - Added experimental support to prevent crashes when upgrading to a flip-model swap chain. Not enabled by default; enable in settings when ready to test.

## v0.12.85 (2026-02-24)

- **NVIDIA profile match score** - Match score is now +1000 per non-empty app-entry field (app name, file-in-folder, user-friendly name, launcher, command line, is_metro, is_command_line) and +1 per character in string fields. More specific and longer identifiers rank higher when sorting matching profiles.

## v0.12.84 (2026-02-24)

- **NVIDIA profile search** - Before enumerating all profiles, the addon now tries `NvAPI_DRS_FindApplicationByName` with the full exe path. If the driver returns one profile, that profile is used first and its settings are loaded; enumeration then adds any other matching profiles without duplicating the one already found by path.
- **NVIDIA profile match score and sorting** - Each matching profile now has a score (number of non-empty app-entry fields: app name, file-in-folder, user-friendly name, launcher, command line, is_metro, is_command_line). Profiles are sorted by score descending (more specific matches first). The "Matching profile(s)" list tooltip shows the match score.

## v0.12.83 (2026-02-24)

- **Prevent display sleep & screensaver** - Renamed screensaver-related UI and tooltips to "Prevent display sleep & screensaver". Main tab combo label, Advanced tab checkbox, and tooltips now use this label; note in tooltip points users to enable the option in the Advanced tab for the mode to take effect.

## v0.12.82 (2026-02-24)

- **Manual color space combo** - Advanced tab manual color space dropdown now lists all DXGI color space types (23 options) with bracket labels (sRGB, scRGB, HDR10, etc.). Dropdown is taller (~14 visible rows) and tooltip notes that the list is scrollable.

## v0.12.81 (2026-02-24)

- **Color space** - Manual color space (Advanced tab) and auto format-based color space are applied in the present path; when manual is not "No changes", it overrides auto.

## v0.12.80 (2026-02-24)

- **NVIDIA profile matching** - Profile matching is now path-aware and uses the "File in folder" rule. When a profile stores a full application path (e.g. `...\KingdomComeDeliverance\Bin\Win64\KingdomCome.exe`), only that path or paths under it match, so games with the same exe name in different folders (e.g. KCD1 vs KCD2) no longer share the wrong profile. When a profile has "File in folder" set, the match requires at least one of those files to exist in the current process directory.
- **NVIDIA Profile tab tooltip** - Hovering a row in the "Matching profile(s)" list shows a tooltip with the full profile application entry: App (exe), User-friendly name, Launcher, File in folder, Metro/UWP, and Command line when set.

## v0.12.79 (2026-02-24)

- **DXGI swapchain wrapper** - When Display Commander is loaded as a DXGI proxy DLL, swap chains created via the wrapped factory are now wrapped in `DXGISwapChain4Wrapper`. The wrapper forwards all IDXGISwapChain4 methods to the real swap chain and fixes a use-after-free by having `DXGIFactoryWrapper` AddRef the original factory in its constructor so the real factory stays alive after the proxy releases its reference.

## v0.12.78 (2026-02-24)

- **Manual color space / DXGI wrapper** - When Display Commander is loaded as dxgi.dll or as a proxy DLL, the DXGI swap chain wrapper now overrides `SetColorSpace1` so that the Advanced-tab manual color space selection (No changes, sRGB, scRGB, HDR10 ST2084, HDR10 HLG) is applied. The selected option is mapped to the corresponding `DXGI_COLOR_SPACE_TYPE` (e.g. sRGB → G22_P709, scRGB → G10_P709, HDR10 ST2084 → G2084_P2020, HDR10 HLG → YCBCR_STUDIO_G2084_P2020). Only active when DC is in the DXGI load path; ReShade overlay color space logic is unchanged.

## v0.12.77 (2026-02-24)

- **Loading** - Fixed Doom Dark Ages not loading.

## v0.12.76 (2026-02-24)

- **Performance Overlay / independent UI** - Added a **Performance Overlay** tab to the independent (standalone) settings window.
- **Independent window** - Fixed interacting with the independent window when clip_cursor is enabled.

## v0.12.75 (2026-02-24)

- **Main tab** - Added "Show independent window" checkbox (when running in ReShade). Check to open the standalone settings window (Main, Profile, Advanced) in a separate window; uncheck to close it. Only visible in the ReShade overlay, not in the standalone UI.

## v0.12.74 (2026-02-24)

- **Manual color space** - Default set to "No changes" (0); first option label renamed from "Unknown" to "No changes". Manual color space is now a `ManualColorSpace` enum (NoChanges, sRGB, scRGB, HDR10_ST2084, HDR10_HLG) with `GetManualColorSpace()`/`SetManualColorSpace()`; Advanced tab combo and swapchain color-space logic use the enum. Config still stores 0–4.

## v0.12.73 (2026-02-24)

- **Standalone UI (independent window)** - Switched the installer and "Settings (No ReShade)" window from DirectX 9 to Win32 + OpenGL (WGL).

## v0.12.72 (2026-02-24)

- **Standalone UI (Main tab)** - Further fixes for crashes (0xC0000005) in standalone/installer UI: Resolution widget now takes `IImGuiWrapper&` and uses it for all ImGui calls (no direct `ImGui::*`). Settings wrapper uses `imgui->GetIO()` when the wrapper is passed so slider logic never touches the wrong ImGui context. `DrawDisplaySettings` now takes `GraphicsApi` instead of `effect_runtime*`; when API is `Unknown` (standalone) it skips API-dependent sections without dereferencing a runtime. Wrapper gained `InputInt`, `Button(label, size)`, `GetDisplaySize`, `GetIO`, `SetNextWindowPos`, `SetNextWindowSize`.

## v0.12.71 (2026-02-24)

- **ImGui wrapper** - `GetWindowDrawList()` now returns a proxy object (`IImDrawList*`) instead of raw `ImDrawList*`. Avoids crashes when the addon and runtime use different ImGui/ImDrawList layouts (linker using wrong object). Main tab draw-list call sites (audio VU bars, etc.) use the proxy; ReShade and standalone wrappers each provide an implementation that forwards to their ImGui draw list.

## v0.12.70 (2026-02-24)

- **Window management** - Added 21.5:9 aspect ratio option to the Borderless Windowed (Aspect Ratio) dropdown (between 21:9 and 32:9).

## v0.12.69 (2026-02-24)

- **Loading** - Add loading libraries through .dc64/.dc32/.dc/.asi (in addition to .dc64/.dc32, now also load .dc and .asi from the addon directory).

## v0.12.68 (2026-02-24)

- **Standalone UI (Main tab)** - Fixed crashes (0xC0000005) when opening the Main tab in the standalone/installer UI. All UI color helpers (nested headers, selected button, icon) now use the ImGui wrapper when available: added `ui::colors::*` overloads taking `IImGuiWrapper*` in `res/ui_colors.hpp`. When runtime is null (standalone), the Frame Time Graph section in Important Info is skipped and shows "Frame timing and graphs are only available when running in-game." instead of calling table/draw-list code. Audio VU bars (per-channel, overlay, and main strip) now null-check `GetWindowDrawList()` before calling `AddRectFilled`/`AddRect` so standalone does not crash when the draw list is unavailable.

## v0.12.67 (2026-02-24)

- **Color space selector** - Added a color space dropdown below "Auto color space" in Advanced → HDR and Display Settings. When Auto color space is off, the selected space (Unknown, sRGB, scRGB, HDR10 ST2084, HDR10 HLG) is applied to the swap chain on present. When Auto is on, format-based behavior is unchanged.

## v0.12.66 (2026-02-24)

- **ImGui wrapper / UI colors** - Switched wrapper to use `ImVec4`/`ImVec2` only; removed `wrapper_colors` and custom wrapper color/vec types. Shared UI (Advanced tab, Nvidia Profile tab) now uses `ui::colors::*` from `res/ui_colors.hpp` directly (e.g. `ui::colors::TEXT_WARNING`, `ICON_SUCCESS`). Standalone wrapper matches the same interface.

## v0.12.65 (2026-02-24)

- **Advanced tab / standalone UI** - Migrated Advanced tab to standalone UI. The Advanced tab is now available in both the No-ReShade settings window and the installer (SetupDC) window as an "Advanced" tab alongside Settings, Profile, Setup, and Games.

## v0.12.64 (2026-02-24)

- **Main tab / standalone UI** - Migrated CPU Control from the main tab to a shared implementation using the ImGui wrapper (same pattern as the Nvidia Profile tab). CPU Control now works in both the ReShade overlay and the standalone UI. Added a **Settings** tab to the standalone installer UI and to the No-ReShade settings window; the tab shows the shared CPU Control (core affinity slider and status). Wrapper gained `Indent`, `Unindent`, and `SliderInt`; standalone settings bridge gained `GetCpuCoreCount`, `GetCpuCores`, and `SetCpuCores`.

## v0.12.63 (2026-02-24)

- **Nvidia Profile tab / ImGui wrapper** - Migrated the Nvidia Profile (Inspector) tab to use an ImGui abstraction so it can run in both the ReShade overlay and the standalone UI. Introduced a common base (`IImGuiWrapper`), a ReShade-backed wrapper (header-only), and a standalone-backed wrapper; the shared tab takes API version (dx11, dx12, etc.) and the wrapper. Added a **Profile** tab to the standalone installer UI (SetupDC) and to the No-ReShade settings window as the second tab.

## v0.12.62 (2026-02-24)

- **Standalone UI without ReShade** - Added support for running the standalone settings UI without ReShade. Activate by creating a `.NO_RESHADE` file in the game directory.

## v0.12.61 (2026-02-24)

- **Run without ReShade** - Code refactor to allow running Display Commander without ReShade in the future.

## v0.12.60 (2026-02-23)

- **FPS limiter** - Simplified FPS limiter logic for frame generation.

## v0.12.59 (2026-02-23)

- **PCLStats reporting** - Fixed and re-enabled PCL stats reporting for injected reflex.

## v0.12.58 (2026-02-23)

- **ADHD on game display** - Fixed bug where the background window was still created/shown when the game was fullscreen and already covered the monitor. The overlay is now hidden when the game window covers 100% of its monitor (fullscreen); it is shown only when the game is windowed or does not cover the screen.

## v0.12.57 (2026-02-23)

- **Stuck detection** - When no new frame is generated for 15s, the log now also prints the last time a Windows message was processed (game window WndProc). Helps distinguish a stuck message queue (no messages dispatched → old timestamp) from other causes of frame stall.

## v0.12.56 (2026-02-23)

- **ADHD Multi-Monitor** - Tooltip for "ADHD Multi-Monitor Mode" now shows background window debug info on hover: HWND (and null/not null), window position, size, and visibility. Added thread-safe `GetBackgroundWindowDebugInfo` API and made `background_hwnd_` atomic for safe reads from the UI thread.

## v0.12.55 (2026-02-23)

- **Reflex FPS limiter** - Implemented `ShouldUseReflexAsFpsLimiter()`: Reflex `minimumIntervalUs` (frame-rate limit) is now applied only when FPS limiter mode is Reflex. Other modes (OnPresentSync, Disabled, LatentSync) keep Reflex low-latency/boost but do not use Reflex for FPS limiting. Used in NVAPI Reflex manager, NvLowLatencyVk SetSleepMode, and Vulkan loader SetSleepMode paths.

## v0.12.54 (2026-02-23)

- **ADHD Multi-Monitor** - Fixed crashes caused by not processing messages for the ADHD overlay window. The background window is now created and destroyed on the message-pump thread so that thread owns the window and receives its messages; position/show requests are published from the monitoring thread and applied on the pump thread.

## v0.12.53 (2026-02-23)

- **ADHD Multi-Monitor** - Made ADHD multi-monitor feature more reliable (V2).

## v0.12.52 (2026-02-23)

- **ADHD Multi-Monitor** - Background overlay window is now created hidden; shown only when ADHD is enabled and game is in foreground (PositionBackgroundWindow).

## v0.12.51 (2026-02-23)

- **ADHD Multi-Monitor** - Initialize and SetEnabled are now delayed until frame 500 (ReShade present count). Avoids early-present issues by not running ADHD init during the first 500 frames.

## v0.12.50 (2026-02-23)

- **DLSS Render Profile override (Main tab)** - When a driver profile has a DLSS Render Profile override (DLSS-SR or DLSS-RR preset not default), a "Clear" button is shown. Clicking it sets both DLSS-SR and DLSS-RR preset to default on the first matching NVIDIA profile and refreshes the status.

## v0.12.49 (2026-02-23)

- **DLSS Information (Main tab)** - Show override status for DLSS Render Profile: whether a driver profile exists for this game, profile name(s), and for DLSS-SR and DLSS-RR preset the current driver value (Not set, Preset A–O, Latest). A warning is shown when the profile overrides the default. Uses the same cached data as the NVIDIA Profile tab.

## v0.12.48 (2026-02-22)

- **DLSS** - Added warning when NVIDIA App override is used.

## v0.12.47 (2026-02-22)

- **DLSS module tracking** - Display Commander detects DLSS version when using Nvidia App override (tracks .bin and DLL loads; shows paths in Main tab → DLSS Information).

## v0.12.46 (2026-02-22)

- **ReShade base path** - Before loading Reshade64.dll/Reshade32.dll, Display Commander now sets `RESHADE_BASE_PATH_OVERRIDE` to the same folder used for DisplayCommander.toml (game exe directory). ReShade.ini and related files are therefore stored next to the game, alongside DisplayCommander.toml.

## v0.12.45 (2026-02-22)

- **Main tab** - Config and log file buttons: "Config" opens DisplayCommander.toml, "Log" opens DisplayCommander.log, plus buttons for reshade.log and reshade.ini. All show full path in tooltip on hover.

## v0.12.44 (2026-02-22)

- **Main tab (Vulkan/OpenGL)** - Hovering over "Current Present Mode" for Vulkan/OpenGL now shows the full swapchain tooltip (present mode, flags, back buffer, format, sync interval, etc.), same as DXGI. Tooltip content is API-aware (Vulkan/OpenGL get a short API line; DXGI flip state only for DXGI).
- **Swapchain tooltip** - DXGI flip state explanation (Composed/Independent/query failed) moved to a dedicated function for clarity; Vulkan/OpenGL tooltips no longer show DXGI flip-state text.

## v0.12.43 (2026-02-22)

- **Main tab (Vulkan/OpenGL)** - For non-DXGI APIs, the main tab now shows current present mode (e.g. FIFO, MAILBOX, IMMEDIATE for Vulkan) instead of only the DXGI "Prevent Tearing" option. Present mode line in VSync & Tearing section shows VkPresentModeKHR names for Vulkan.
- **Swapchain tooltip** - Present flags label and interpretation are now API-aware per ReShade: DXGI (DXGI_SWAP_CHAIN_FLAG), Vulkan (VkSwapchainCreateFlagsKHR), or generic for other APIs.

## v0.12.42 (2026-02-22)

- **Main tab** - "Prevent Tearing" checkbox is shown only for DXGI (DirectX 10/11/12); it has no effect on Vulkan/OpenGL.

## v0.12.41 (2026-02-22)

- **Hotkeys tab** - Brightness Up/Down hotkey step is now configurable (slider at bottom of Hotkeys tab, 1–50%). Default 5%.

## v0.12.40 (2026-02-22)

- **Main tab (Vulkan)** - When the graphics API is Vulkan, the DLSS subsection now shows NvLowLatencyVk.dll and vulkan-1.dll load and hook status (loaded / loaded (hooks active) / not loaded), matching the Vulkan tab.

## v0.12.39 (2026-02-22)

- **Hotkeys tab** - Each shortcut row has a "..." (Capture) button: click it, then press the key combination you want (numpad and modifiers supported). Existing shortcuts in config still load.
- **Hotkeys tab** - Added hotkey for moving to primary monitor (default: numpad+).
- **ADHD hotkey** - Fixed ADHD Multi-Monitor Mode hotkey so the Main tab checkbox stays in sync when toggled via shortcut.
- **Hotkeys config** - Shortcuts in hotkeys.toml are now stored as readable space-separated strings (e.g. `"ctrl a"`, `"alt numpad+"`). Defaults use this format. Plus-separated form (e.g. `ctrl+shift+m`) still loads for compatibility.

## v0.12.38 (2026-02-22)

- **Auto color space** - Madew "Auto Color Space" setting available only on dxgi, to prevent crashes.

## v0.12.37 (2026-02-22)

- **PCL stats (ETW)** - Disabled PCL Stats reporting for new, due to conflict with Native Frame Pacing code for Vulkan.

## v0.12.36 (2026-02-21)

- **SRWLOCK registry** - Added `g_wndproc_map_lock` (window proc HWND→WNDPROC map) so stuck-detection reports it; registry now has 16 global locks (18 total with logger + swapchain_tracking).

## v0.12.35 (2026-02-21)

- **ADHD Multi-Monitor** - The background overlay's message pump (PeekMessage/DispatchMessage) now runs on a dedicated thread instead of inside the continuous-monitoring Update() loop. If continuous monitoring stops, the overlay window still processes messages so the game is less likely to hang or crash from a full message queue.

## v0.12.34 (2026-02-21)

- **SRWLOCK registry** - All 15 global/static SRWLOCKs are now declared in `utils/srwlock_registry.hpp` and defined in `utils/srwlock_registry.cpp`. Stuck-detection log reports every lock (HELD/free) via `LogAllSrwlockStatus()`, making it easier to see which lock is hanging when diagnosing deadlocks.

## v0.12.33 (2026-02-21)

- **ADHD Multi-Monitor** - Background overlay is shown only when the game is in the foreground. Uses the same logic as `g_app_in_background`: extracted `IsAppInBackground()` (foreground PID vs current process PID via `GetForegroundWindow_Direct`) and use it for ADHD show/hide and in continuous monitoring.

## v0.12.31 (2026-02-21)

- **Load library hooks** - Release `g_module_srwlock` before calling `OnModuleLoaded` in all six load paths (LoadLibraryA/W, LoadLibraryExA/W, LoadPackagedLibrary, LdrLoadDll) to avoid deadlock or re-entrancy if the callback takes locks or triggers further loads.

## v0.12.25 (2026-02-21)

- **Changelog** - Deduplicate window restore/minimize entries (throttle, continue-rendering SIZE_RESTORED).
- **ApplyWindowChange** - Do not apply window position/size when the window is minimized; use `IsIconic_direct` (original API) so Continue Rendering’s spoof does not hide the real minimized state, avoiding incorrect SetWindowPos on minimized windows.

## v0.12.24 (2026-02-21)

- **Window minimize/restore (Win+Down / Win+Up)** - Throttle in ShowWindow_Direct: minimize and restore each limited to once per 100 ms per message type. When continue rendering is on, only WM_SIZE SIZE_MINIMIZED is suppressed; SIZE_RESTORED is delivered so the game can react when the user restores the window. Log when Win+Down minimizes the game window.

## v0.12.23 (2026-02-21)

- **Hotkeys tab** - Window and display hotkeys (Win+Down/Win+Up for minimize/restore, Win+Left/Win+Right for previous/next display) are now configurable in the Hotkeys tab; you can change or disable each shortcut (defaults: win+down, win+up, win+left, win+right). Hotkey parser supports the Win modifier.

## v0.12.22 (2026-02-21)

- **Win+Up grace period** - Win+Up (restore) works for a configurable time after the game lost focus (Advanced tab: 0–60 s or Forever).

## v0.12.21 (2026-02-21)

- **Improvements** - More reliable foreground/background detection for hotkeys, ADHD mode, and input handling.

## v0.12.20 (2026-02-21)

- **ADHD Multi-Monitor Mode** - Now reacts when the game window is moved to another display: the black background overlay is repositioned so it covers all monitors except the one the game is on.

## v0.12.19 (2026-02-21)

- **Prevent Minimize** - Default on (Advanced tab). Prevents game window minimize on alt-tab (e.g. Doom Dark Ages).

## v0.12.18 (2026-02-21)

- **Prevent Minimize** - Default changed from off to on (Advanced tab). When enabled, the game window is not minimized when it loses focus (e.g. alt-tab).

## v0.12.17 (2026-02-21)

- **Continue rendering in background** - When enabled, the game no longer sees that it is minimized (e.g. after alt-tab), so it keeps rendering as if it were in the foreground.

## v0.12.16 (2026-02-21)

- **Win+Left / Win+Right** - Fix target display on game load: when loading from config, validate target/selected display IDs against current monitors; if stored ID is empty or stale (e.g. after reboot), set from game window and sync both so Win+Left/Win+Right works reliably.

## v0.12.15 (2026-02-21)

- **Win+Left / Win+Right** - Fix hotkeys not working sometimes: order displays by Windows display number (DISPLAY1 → DISPLAY2 → DISPLAY4); fallback match by display number when stored ID format differs (extended vs simple); when no target/selected display is set, use the game window's display so Win+Left/Right works from current monitor; keep Target Display combo and `target_extended_display_device_id` in sync when user changes selection.
- **GetAdjacentDisplayDeviceId** - Fix match failure when current extended device ID has a different UID (e.g. UID4357) than cached entries (e.g. UID4353/UID4355) for the same display: add fallback that normalizes extended IDs by stripping the UID number so same-display IDs compare equal; only log "Failed to match" when all fallbacks fail; return empty instead of wrong first entry when no match.


## v0.12.14 (2026-02-21)

- **Continue rendering in background** - Fix for games that call SetWindowLongPtr(GWLP_WNDPROC) to subclass the window: intercept that call on our hooked game window, update our chained "original" to their new WNDPROC, and do not call the real SetWindowLongPtr so our detour stays in place and continue rendering keeps working (SetWindowLongPtrW/SetWindowLongPtrA).

## v0.12.13 (2026-02-21)

- **Windows.Gaming.Input** - Auto-suppress Windows.Gaming.Input.dll by default, forcing the game to use XInput so continue rendering in background works with gamepad. Toggle in Advanced tab (default on).
- **Win+Down / Win+Up** - Minimize and restore borderless games (handled in ProcessHotkeys when app is in foreground; uses ShowWindow_Direct to prevent spoofing).

## v0.12.12 (2026-02-21)

- **Win+Left / Win+Right** - Move game to previous/next display (updates Target Display); if window mode is "No changes", automatically switches to Borderless fullscreen so the move is applied.

## v0.12.11 (2026-02-21)

- **Reflex and Vulkan** - Do not suppress NvAPI_D3D_Sleep in Default FPS limiter mode so Reflex works correctly; make Reflex configurable in Vulkan.

## v0.12.10 (2026-02-20)

- **VRR and triggers** - Change -0.05% to only affect VRR cap (not general FPS); add triggers configuration for continuous monitoring.
- **Stability** - Fix crash in Crimson Freedom Demo; fix general crash; reduce log spam.
- **UI** - Add warning that Changing Display is not implemented in "No Changes" mode.
- **Vulkan** - Reorganize Vulkan hooks and loader files.

## v0.12.9 (2026-02-19)

- **Load library hooks** - Add hooks to LdrLoadDll; add LoadPackagedLibrary; monitor modules every 10s for late-loaded modules; log missed modules that loaded in unknown way.
- **Vulkan** - Add Native Frame Pacing for Vulkan; fix DLSS information tab for Vulkan.

## v0.12.8 (2026-02-18)

- **Image adjustment** - Rewritten brightness adjustment; add gamma, saturation, and hue sliders; add AutoHDR.
- **Build** - Fix GitHub build.

## v0.12.7 (2026-02-18)

- **Config** - Migrate Display Commander to TOML; store keyboard hotkeys in Display_Commander\\hotkeys.toml; add chords global file.
- **NVIDIA profile** - Auto refresh after apply as administrator.
- **Code** - Code cleanup; fix GitHub build.

## v0.12.6 (2026-02-18)

- **Controller remapping** - Add controller remapping to main tab; add more remapping keys; fix L preset; fix setting correct render presets.
- **UI** - Add UI to debug controllers; rework main tab UI; update README with correct Discord links.

## v0.12.5 (2026-02-17)

- **NVIDIA profile** - Create NVIDIA profile; add extender XML info; show advanced settings in NVIDIA profile; option to apply NVIDIA profile settings as administrator.
- **System info** - Show VRAM usage (using DXGI adapter); show RAM usage.
- **DLSS** - Add overrides to slDLSSGetOptimalSettings.
- **Experimental** - Add experimental feature to see/edit NVIDIA Profile Inspector features.
- **Loading** - Add loading libraries through .dc64/.dc32.
- **Reflex** - Add reflex settings selector to default FPS limiter mode.
- **UI** - UI improvements.

## v0.12.4 (2026-02-17)

- **Install and config** - Move central location to Display_Commander folder; rewrite SetupDC code.

## v0.12.3 (2026-02-16)

- **UI** - UI fixes (advanced tab and related).

## v0.12.2 (2026-02-16)

- **Game launcher** - Add game launcher support.
- **Frame pacing** - Turn on by default "Schedule present start N frame times after simulation start" (improves frame pacing at minimal latency cost).
- **Reflex** - Remove "use Reflex as FPS limiter" option.

## v0.12.1 (2026-02-21)

- **Borderless window minimize/restore** - Support for minimizing and restoring borderless games using standard Windows keybinds (Win+Down to minimize, Win+Up to restore). ShowWindow hook only blocks minimize for bordered windows so borderless Win+Down/Win+Up works. Handled in ProcessHotkeys when app is in foreground only; ShowWindow_Direct used to prevent spoofing.

## v0.12.0

- **DLSS overrides** - Added DLSS override feature with loading from dlss_override folder, Quality Preset setting, internal resolution scale slider, and M–Z presets; re-enabled DLSS-G profile setting; hook to slDLSSGetOptimalSettings
- **DLSS UI** - Show DLSS information tab when DLSS was active at least once; button to force internal resolution / render preset change; option to control DLSS auto-exposure; DLSS indicator on/off via registry
- **Window and Input** - Added Window Control section; moved screensaver settings to Window Control and Continue Rendering to Input Control; borderless fullscreen support for DOOM The Dark Ages; “ugly” cursor when DC opens
- **Native frame pacing** - Added native frame pacing using simulation thread (present-start+present-end); made native frame pacing and sim-start-only defaults; thread tracking; fixed disabling reflex FPS limit and reporting FPS for FG; Force FG + Auto option
- **Performance overlay** - Added frame timeline bar and frame latency bars; refresh pooling rate adjustment; fixed DLSS resolution display; renamed “CPU usage” to “CPU busy”
- **Audio** - Per-channel VU meters on main tab and performance overlay; left/right speaker volume adjustment; Audio info in Audio Control; rewrite stats generation; fixed GetVolumeForCurrentProcess crash and Proton per-channel volume
- **Stability** - Fixed crashes (Proton, NVAPI, 0/100 low-latency mode, log spam); rewritten crash logs with dbghelp hooks and tab logging; stuck-thread checks and process stuck detection
- **Reflex and low latency** - Fixed reflex state clearing and reflex library init in some conditions; fixed low latency mode 0/100 bug; disabled reflex shutdown code
- **DXGI / Vulkan** - Skip dxgifactory hooks when using DXVK; do not hook DXGI swapchain if DX9 is detected; hide kQueryFailedNomedia in DXGI; show flip status in Vulkan
- **VRR and refresh** - No VRR poll shortly after background→foreground; no refresh rate poll when overlay hidden; atomic vrr_status cache; fix refresh rate on main tab
- **HDR** - HDR10 metadata: CTA-861 scale 50000 and correct Rec. 709 primaries; tooltip for HDR metadata override
- **Build and tooling** - Command-line support; DC installed script; warning when DC is loaded too late; version ID in build metadata; bleeding-edge “latest_build” release; updater only when new build is found
- **UI and cleanup** - Removed Experimental features from UI; refactor and UI improvements; FPS limiter tooltip update; reshade runtime > 1 warning; dedicated logger thread; remove dead/unused code; always flush in ReShade API

## v0.11.0 (2026-01-26)

- **Vulkan support** - Added comprehensive Vulkan API support with FPS limiter, frame time statistics, and latency reduction features
- **DLSS information display** - Added DLSS status display on main tab showing active DLSS features, quality preset, scaling ratio, and internal/output resolution
- **Frame Generation status** - Added Frame Generation (FG) status display in performance overlay and main tab when DLSS-G is active
- **Low latency mode** - Added new low latency mode feature with configurable ratio selector for on-present sync latency reduction
- **PCL Stats reporting** - Added PCLStats ETW reporting support with configurable enable/disable option
- **ReShade integration** - Added dedicated ReShade tab and Addons tab for managing ReShade packages and addons, with auto-disable of ReShade's clock
- **Multiple loading methods** - Added support for loading Display Commander as version.dll, dxgi.dll, d3d11.dll, or d3d12.dll proxy from Documents folder
- **rundll32 injection support** - Added Start/Stop/StartAndInject/WaitAndInject commands for rundll32.exe injection method
- **Clip cursor feature** - Added "Clip cursor to game window" option (enabled by default) to prevent cursor from leaving game window
- **Window mode improvements** - Added "no changes" window mode as default option and auto-apply resolution change option
- **Performance overlay enhancements** - Added frame time graph for native frames, VRR status display, FG status display, and improved chart scaling
- **VRR detection improvements** - Improved VRR detection reliability and brought back VRR status display in a safe way
- **Reflex status display** - Added reflex status information display in UI
- **Exception handling improvements** - Enhanced crash reporting with AddVectoredExceptionHandler hooks and improved exception handling
- **Logging improvements** - Added DisplayCommander.log rotation, log file location display, and "Open DisplayCommander.log" button in UI
- **UI enhancements** - Added X button to close Display Commander UI, vertical spacing overlay option, and improved tab visibility controls
- **Input blocking fixes** - Fixed game input being blocked under some conditions and improved input handling
- **Stability fixes** - Fixed crashes related to _mm_mwaitx, DXVK crashes, GetRawInputBuffer_Detour, and various other stability issues
- **Code quality** - Removed usage of std::mutex (replaced with SRWLOCK), extensive code cleanup, and removed unused features
- **Build system fixes** - Fixed GitHub Actions build errors by removing __try/__except blocks that caused compilation issues

## v0.10.0 (2026-01-XX)

- **Performance monitoring** - Added experimental Performance tab with detailed timing measurements for overlay draw, present handlers, and frame statistics
- **PresentMon integration** - Added PresentMon thread support with comprehensive debug information and frame analysis
- **System volume control** - Added system volume slider and hotkeys for volume up/down control
- **CPU management** - Added UI to set CPU affinity (number of cores used) and process priority adjustment
- **Limit real frames** - Added limit real frames feature for frame generation to all FPS limiters
- **DLL loading enhancements** - Added "Load DLL Early" option, DllsToLoadBefore, and DllLoadingDelayMs settings for better compatibility
- **Window management improvements** - Added SuppressWindowChanges config setting to fix black screen issues in games with DPI scaling
- **VRR debugging** - Added VRR debug mode to performance overlay for variable refresh rate monitoring
- **Hotkey expansion** - Added support for F13-F24 hotkeys, system volume controls, and gamepad shortcuts
- **ReShade 6.6.2 support** - Updated requirements to ReShade 6.6.2 with improved compatibility
- **Hooking improvements** - Enhanced hooking to d3d11.dll, d3d12.dll, and dxgi.dll with better ReShade integration
- **XInput enhancements** - Improved XInput support for multiple libraries and added XInputGetCapabilities hooks
- **Reflex improvements** - Fixed reflex boost mode, improved reflex sleep suppression, and better integration with frame limiters
- **Memory leak fixes** - Fixed multiple memory leaks in DXGI swapchain hooks and reference counting
- **Stability fixes** - Fixed crashes in WuWa, DNA games, Yakuza 4 Remastered, and various other games
- **Swapchain improvements** - Fixed reference counting issues, improved GetIndependentFlipState measurement, and better swapchain wrapper handling
- **UI enhancements** - Improved hotkeys UI, added gamepad chord support, and various UI cleanup and organization improvements
- **Streamline integration** - Improved Streamline upgrade interface integration and NGX parameter adjustment API

## v0.9.0 (2025-10-18)

- **FPS limiter enhancements** - Added fps limiter for DLSS-g through native reflex
- **Reflex integration** - Added "reflex" fps limiter mode, which can either control native reflex or inject reflex
- **HDR compatibility fixes** - Added a fix for HDR in NVAPI HDR games (Sekiro, Resident Evil, Hitman, etc.)
- **DLSS Profile controls** - Added controls for overriding DLSS Profile A/B/C/D/E/...
- **Stability improvements** - Fixed various stability issues
- **DX9 support** - Added DX9 support
- **ReShade compatibility** - Added support for stable ReShade 6.5.1/6.6.0
- **UE4/UE5 compatibility** - Fixed compatibility issues with UE4/UE5 UUU

## v0.3.1 (2025-08-26)

- **Tearing control improvements** - Removed "Allow Tearing" feature to simplify VSync controls
- **Reflex enhancements** - Upgraded 95% button to 96% to match Reflex standards and renamed to 'Reflex Cap' button
- **Latency reduction** - Added experimental feature to delay CPU sim thread by fixed amount to reduce latency
- **Input shortcuts** - Added experimental Ctrl+M mute/unmute shortcut for quick audio control
- **Backbuffer customization** - Added experimental feature to override backbuffer size
- **UI improvements** - Fixed 96% button color and added warning about restarting games after changing v-sync/tearing options
- **Performance optimizations** - Used shader_ptr instead of spinlock and fixed race conditions related to g_window_state
- **Code quality** - Extensive code cleanup and removal of sync interval setting

## v0.3.0 (2025-08-24)

- **Complete UI modernization** - Migrated from legacy settings-based UI to modern ImGui-based interface
- **New tabbed interface** - Reorganized UI into logical tabs: Main, Device Info, Window Info, Swapchain, and Developer
- **Enhanced developer features** - Complete rewrite of developer tab with improved NVAPI status display and HDR controls
- **Improved settings management** - New settings wrapper system for better organization and persistence
- **Better user experience** - More responsive UI with immediate feedback and better visual organization
- **Enhanced monitor management** - Improved multi-monitor support with better resolution and refresh rate handling
- **Developer tool improvements** - Better NVAPI integration, HDR10 colorspace fixes, and comprehensive debugging tools
- **Code architecture improvements** - Streamlined addon structure with better separation of concerns
- **Performance optimizations** - Improved caching and reduced unnecessary operations for better responsiveness

## v0.2.4 (2025-08-23)

- **Improved compatibility** - Dropped custom DLL requirement, making addon more accessible to all users
- **New developer toggle** - Added "Enable unstable ReShade features" checkbox for advanced users who need custom dxgi.dll
- **Input control gating** - Input blocking features now require explicit opt-in via developer toggle for safety
- **Better user experience** - Clear separation between stable and experimental features
- **Enhanced safety** - Prevents accidental use of potentially unstable features by default

## v0.2.3 (2025-08-23)

- **V-Sync 2x-4x implementation** - Implemented v-sync 2x, 3x, 4x functionality in supported games
- **Swapchain improvements** - Enhanced swapchain event handling for better v-sync compatibility
- **Window management updates** - Improved window management system for v-sync modes
- **Code optimization** - Streamlined addon structure and removed unnecessary code

## v0.2.2 (2025-08-23)

- **Critical bug fix** - Fixed sync interval crashes by preventing invalid Present calls on flip-model swap chains
- **DXGI swap effect detection** - Added detection of swap effect type to avoid invalid sync intervals
- **Multi-vblank safety** - Clamp multi-vblank (2-4) to 1 on flip-model chains to prevent crashes
- **V-Sync 2x-4x compatibility** - Only allow 2-4 v-blanks on bitblt swap effects (SEQUENTIAL/DISCARD)
- **Stability improvements** - Removed present_mode override that could cause compatibility issues
- **Crash prevention** - Fixes games crashing with sync_value == 3 (V-Sync 2x)
.

## v0.2.1 (2025-08-23)

- **Documentation improvements** - Added direct download links to latest builds in README for easier access
- **Build accessibility** - Users can now directly download the latest x64 and x86 builds from the README

## v0.2.0 (2025-08-23)

- **Complete UI rewrite** - New modern interface with improved tabs and better organization
- **Per-display persistent settings** - Support for up to 4 displays with individual resolution and refresh rate settings
- **Sync interval feature** - Added V-sync 2x-4x modes support for enhanced synchronization
- **Input blocking** - Implemented background input blocking functionality
- **32-bit build support** - Added support for 32-bit builds with dedicated build script
- **Build system improvements** - Removed renodx- prefix from build outputs, improved build scripts and CI
- **Enhanced monitor management** - Better multi-monitor support with per-display settings persistence
- **Bug fixes** - Fixed v-sync 2x-4x modes and various build issues
- **Documentation updates** - Added comprehensive known bugs section and improved README

## v0.1.1 (2025-08-23)

- Added FPS counter with Min FPS and 1% Low metrics to Important Information section
- Enhanced performance monitoring with real-time FPS statistics

## v0.1.0 (2025-08-23)

- Initial release of Display Commander addon
- Added Audio settings (volume, manual mute, background mute options)
- Unmute-on-start when "Audio Mute" is unchecked
- Custom FPS limiter integration and background limit
- Basic window mode/resolution controls and monitor targeting
- NVIDIA Reflex toggle and status display
