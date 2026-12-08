# 2.0.1
## Additions
- Added a new entry to the Report a Bug Menu: `Also include a ZIP file of your save folder`

## Changes
- The Limbo page is now available by default
- Adjusted the entries in the options menu so they can fit the menu
- Improved Crazy Dave's animations

## Fixes
- Fixed an issue where the game would freeze on levels such as 4-4, 4-5 and 5-1
- Fixed an issue where the game would freeze when you click Shop in the seed selection screen
- Fixed an issue where you would get softlocked in the Zen Garden tutorial
- Fixed a freeze that occurred after completing Adventure Mode for the first time
- Fixed an issue where achievements you didn't unlock would show up after you beat a level
- Fixed an issue where in the mystery sprouts page, if Adventure Mode had not been beaten at least once, it would say Page 5 of 4
- Fixed an issue where the background would appear black on the screen where a new plant is unlocked
- Fixed an issue where zombie portraits would appear glitched when returning to the almanac after playing or entering a level (Linux only)

# 2.0.0
## Additions
- Added Linux support
- Added Mystery Sprouts to Crazy Dave's shop
- Added support for original GOTY profiles, they're imported automatically and the user will be asked if they want to overwrite any conflicting profiles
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