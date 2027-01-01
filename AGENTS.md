# Display Commander repository guidance

## Releases and CHANGELOG.md

- A push to main is only built. `.github/workflows/build.yml` publishes "Latest" when nothing was pushed for 1 day (cut-off or no release: variable `RELEASE_PLAN`, see the top of that file), or right away when the tag is moved: `git push -f origin <commit>:refs/tags/latest`. A version that has no release yet gets one of its own (vX.Y.Z) with its text from RELEASE_NOTES.md.
- `RELEASE_NOTES.md` is for users and short: for each version 3 to 8 lines of one sentence, `- **Topic** what is better now.` Only new features, fixes that many people notice, and what is gone; the rest is one line ("More than 20 smaller improvements"). Other programs show this text. `CHANGELOG.md` has every change:
- Version: only in `src/addons/display_commander/CMakeLists.txt` (`DISPLAY_COMMANDER_VERSION_MAJOR` / `MINOR` / `PATCH`), never in `version.hpp`.
- Write only changes an end user notices, in plain, non-technical words: what was broken or new, in which games, what they see now. Leave out internal changes, code details and API names.
- Newest version first. One line per change: `- [tag] **Short title** - What changed.` Several tags are fine:
  - `[new feature]`: something users can do now.
  - `[bugfix]`: something was broken; `[critical]`: badly (crashes, lost data).
  - `[ui]`: only looks or texts. `[settings]`: settings, defaults, or what is saved.
  - `[removal]`: a feature is gone. `[experimental]`: optional and not finished.
  - `[compatibility]`: works together with other software (ReShade, REFramework).
- A commit that fixes a bug ends its title with the issue: `(DC-305)` is number 305 of our private list, `(#16)` is number 16 of this repository. One commit for each bug.
