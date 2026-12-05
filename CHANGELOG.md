# 2.0.0
## Additions
- Added Linux support
- Added Mystery Sprouts to Crazy Dave's shop
- Added support for original GOTY profiles, they're imported automatically and the user will be asked if they want to overwrite any conflicting profiles (Windows only)
- Added `Report a bug` button in Options menu
- Press and hold to reset achievement feature is added
- A progress counter in Achievements menu is added

## Changes
- Replaced SexyAppFramework with SexierAppFramework
    - Sexy.TodLib -> Sexier.TodLib
    - `namespace Sexy` -> `namespace Sexier`
    - All functions that contains `sexy` in their name has the `sexy` part renamed to `sexier`
- Changed `Window size` option to `Resolution` and added back and forward buttons so you can switch between resolutions easier

## Fixes
- Fixed a freeze happening on World 2 where Crazy Dave asks you to upgrade your seed slot
- Fixed Gravestone's shadow in Versus Mode
- Fixed Gravestone producing brain immediately at the start of a match
- Fixed a bug where you get illegal plants in replays of levels 1-1 and 1-4
- Reduced overall memory usage