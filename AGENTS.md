# Display Commander repository guidance

## Releases and CHANGELOG.md

- A push to main is only built. `.github/workflows/build.yml` publishes "Latest" once a day if the program has changed, or right away when the tag is moved: `git push -f origin <commit>:refs/tags/latest`. A version that has no release yet gets one of its own (vX.Y.Z) with its text from CHANGELOG.md.
- Version: only in `src/addons/display_commander/CMakeLists.txt` (`DISPLAY_COMMANDER_VERSION_MAJOR` / `MINOR` / `PATCH`), never in `version.hpp`.
- Write only changes an end user notices, in plain, non-technical words: what was broken or new, in which games, what they see now. Leave out internal changes, code details and API names.
- Newest version first. One line per change: `- [tag] **Short title** - What changed.` Several tags are fine:
  - `[new feature]`: something users can do now.
  - `[bugfix]`: something was broken; `[critical]`: badly (crashes, lost data).
  - `[ui]`: only looks or texts. `[settings]`: settings, defaults, or what is saved.
  - `[removal]`: a feature is gone. `[experimental]`: optional and not finished.
  - `[compatibility]`: works together with other software (ReShade, REFramework).
