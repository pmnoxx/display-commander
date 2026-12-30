# To do

## Known issues

- FPS limiter **Low latency mode - experimental** is not working.
- Dishonored renodx d3d9 -> d3d11 requires to set fps to 2x.
- Injustice 2/Mortal Kombat 11, alt-tab with prevent fullscreen + continue rendering: prevent minimize doesn't work.
- Injected reflex is broken after cleanup.
- DC's main UI when open lowers fps.
- Crimson Desert (latency estimate doesn't match nvidia overlay PCL (AV)) @fuzzy833 FGx2
- Redesign hotkeys tab, "..." is confusing.
- FPS limiter does not notice AMD FSR and Intel XeSS frame generation: the limit applies to the frames the game makes itself, so a limit of 30 shows 60 FPS.

## Feature proposals

- Add injected reflex support for Vulkan.
- Add fix for Vulkan games with broken Reflex.
- Add fix for games with broken native reflex.

## Planned

- Controller tab (stick settings, button remapping, autofire, Home button shortcuts): decide with the answers from the "Feedback" section (open until January 14, 2027) whether it stays. Remove that section afterwards. Blocking the gamepad stays in any case.
- FPS limiter: look into support for AMD FSR and Intel XeSS frame generation (not done yet, only NVIDIA DLSS frame generation is taken into account).
- Hotkeys default off / add UI to enabled/disable them globally.
- Add option (UI or config only), to not conpensave for fps in cutsecnes/UI, when FG disingegaes. (bottleneck, figured out the UI for it) @maxton
- Improve OSD, instead of (X/Y) frame rate, show text indicating what's bases fps instead.
- FG rate counter
- Show override from NPI for DLSS presets. @adap
- Support: button that shows the changelog.
- Check for updates / update button.
