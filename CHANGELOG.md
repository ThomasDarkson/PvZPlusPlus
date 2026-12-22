# 3.0.1
## Additions
- Added EA App GOTY support, the game now can see the EA App version of GOTY edition

## Changes
- Zombies now have a **Garlic Bite Damage** entry in the Almanac

## Fixes
- Fixed a crash at the title screen when the user has no save files

# 3.0.0
## Additions
- Added 12 Cloudy Day levels and an endless Cloudy Day level
    - Available after beating Level 4-10
- Added R.I.P Mode
    - Available after beating Adventure Mode
- Added 11 gameplay modifiers (These modifiers don't affect Versus Mode and Co-op levels)
    - ![](https://thomasdarkson.com/pvzplusplus/changelog/zen_gardenglove.png) **Gardening Gloves**: Replaces Shovel, allows you to move existing plants
    - **Sun Magnet**: Collects sun automatically
    - **Fog Everywhere**: Puts fog in every level, including minigames and other survival modes
    - **No Lawnmowers**: Removes every lawnmower in a level, including pool cleaners and roof cleaners
    - **No Utilities**: Removes Shovel, Glove, Chocolate and Butter in level
    - ![](https://thomasdarkson.com/pvzplusplus/changelog/chocolate.png) **Chocolate**: Replaces Shovel, feed it to a plant to make it 50% faster for 4 seconds, has a 24 second recharge time
    - **No Sun Drops**: Disables natural sun drops in non-night levels
    - **Butter**: Stuns zombies by buttering them for 4 seconds
    - **Zombie HP Multiplier**: Multiplies zombies' HP. Minimum is 1x, max is 10x **(doesn't affect I, Zombie levels)**
    - **Zombie Speed Multiplier**: Multiplies zombies' speed. Minimum is 1x, max is 10x **(doesn't affect I, Zombie levels)**
    - **Seed Slot**: Allows you to customize your seed slot count. Minimum is 6, max is the count of seed slots you normally have. This modifier won't appear unless you have at least 7 seed slots
- Added 4 achievements:
    - **Final Rest**: Complete all levels in a Rest in Peace run
    - **Life Well Lived**: Complete all levels in a Rest in Peace run without losing a single lawn mower
    - **You Cannot Stop Me**: Beat Level 5-9 with **Fog Everywhere**, **No Lawnmowers**, **No Utilities**, and **8** seed slots
    - **Cloud Cover**: Complete all 12 Cloudy Day levels
- Added **full controller support**
    - Controls can be checked by clicking Controls button in options menu

- Added fast seed-bank selection via numeric hotkeys
- Added Shovel to Versus Mode

## Changes
- Garlics now can be repaired if Wall-nut First Aid is bought from Crazy Dave's shop
- Icon and description is now shown on screen when you unlock an achievement
- Zombie player now gets to pick first in Versus Mode
- `main.pak` is now automatically selected, if it cannot be found or is not from GOTY edition, the user will still be asked to select one
- Update Available prompt now shows what is new
- Made it so the game is not dependent on `dependency.pak` anymore

## Fixes
### General
- Fixed an issue preventing the user from entering cheat codes like `future` and `mustache`
- Fixed an issue where entering Tree of Wisdom, then opening Crazy Dave's shop, then returning to the Tree of Wisdom would play the wrong music
- Fixed multiple achievements not unlocking even after their conditions are met

### Versus Mode
- Fixed an issue where explosive and other instant-use plants would destroy gravestones
- Fixed an issue where Ice-shroom would freeze gravestones
- Fixed an issue where hypnotized zombies would attack gravestones
- Fixed an issue where Scaredy-shroom would hide when gravestones are nearby
- Fixed an issue where catapult plants would prioritize gravestones over zombies
- Fixed an issue where Fume-shroom would attack through gravestones
- Fixed an issue where Melon-pult splash damage would affect gravestones
- Fixed an issue where Puff-shroom and Fume-shroom had extended range
- Fixed an issue where Grave Buster would instantly destroy gravestones instead of playing its usual animation
- Fixed an issue where Jack-in-the-Box Zombie would explode before crossing the red line
- Fixed an issue where Pogo Zombie would get stuck after being summoned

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
