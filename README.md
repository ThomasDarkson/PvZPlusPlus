[![](https://thomasdarkson.com/assets/stickers/sticker.png)](https://thomasdarkson.com)

[<p align="center"><img src="https://thomasdarkson.com/pvzplusplus/new_shit_logo.png"></p>](https://thomasdarkson.com)

<p align="center"><img src="https://stats.thomasdarkson.com/?repo=ThomasDarkson/PvZPlusPlus"></p>

## Disclaimer
PvZ Plus Plus's own code is licensed under the Apache 2.0 license. The license does not cover any game assets.

**This is a fan project. It is not affiliated with or endorsed by PopCap Games or EA.**

PvZ Plus Plus doesn't redistribute assets from the GOTY Edition. However, it **does include some assets from the console editions**, mainly from the PS3 version, plus the cage from the Nintendo DS version for Zombie Trap, and the zombie eating the Xbox 360 gamepad image for the VS Mode from the Xbox 360 version. These are needed for features like widescreen, VS Mode and Co-op. These assets belong to EA and PopCap Games. If you are a rights holder and want them removed, please [contact me](mailto:thomasdarkson0@gmail.com) and I'll take down the project and cease development.

# Plants vs. Zombies Plus Plus

Plants vs. Zombies Plus Plus is a fork of [stabledecompile](https://github.com/InLiothixi/stabledecompile), aimed to make modding Plants vs. Zombies easier with Just-in-Time compilation. Basically, you can edit the source code of the game without having to install any C++ building tools, the code is compiled when you start the game. The game is also not dependent on `.pak` files, so you can edit the assets without extracting and repacking .pak files.  

> [!NOTE]
> For both using and developing mods with this project, **you must own GOTY Edition from Steam or the EA App**. Any other edition will not work, and the copy must be genuine.
> The game automatically checks the usual Steam and EA App install locations for a genuine GOTY `main.pak` and copies the GOTY assets from it. It will ask you to select the file yourself only if it cannot find and verify one.

> [!WARNING]
> Some antiviruses may flag PvZ Plus Plus as a threat (for example, `Trojan:Script/Wacatac.C!ml`). This is a **100% false-positive**: PvZ Plus Plus is **100% safe** and it doesn't run any malicious code. Only download it from [the official website](https://pvzplusplus.thomasdarkson.com) or the [official GitHub releases](https://github.com/ThomasDarkson/PvZPlusPlus/releases). The source code is public in this repository if you want to check it.

## Requirements
- Windows 10 x64 or Windows 11 or Linux x64 **with glibc 2.27 or higher**
- Any GPU that supports DirectX 11 (or OpenGL on Linux)
- **Legal copy of [Plants vs. Zombies GOTY Edition](https://store.steampowered.com/app/3590/Plants_vs_Zombies_GOTY_Edition/) on Steam or the [EA App](https://www.ea.com/games/plants-vs-zombies/plants-vs-zombies)**

## Installation
1. [Download](https://github.com/ThomasDarkson/PvZPlusPlus/releases/latest) the latest zip from Releases for your platform, and unpack it anywhere.
2. Run `PvZ++.exe` (`PvZ++` on Linux).
3. The game checks the usual Steam and EA App install locations and automatically uses `main.pak` if it finds and verifies a genuine GOTY copy. If it cannot, select `main.pak` from your GOTY installation when prompted.
  - For the Steam version, `main.pak` is usually located at `C:\Program Files (x86)\Steam\steamapps\common\Plants Vs Zombies\main.pak` on Windows.
  - For the EA App version, it is usually located at `C:\Program Files\EA Games\Plants vs. Zombies\Plants vs. Zombies EN\main.pak`.
  - The Linux directory can be one of these:
    - `~/.steam/steam/steamapps/common/Plants Vs Zombies/main.pak`
    - `~/.local/share/Steam/steamapps/common/Plants Vs Zombies/main.pak`
    - `~/.var/app/com.valvesoftware.Steam/.local/share/Steam/steamapps/common/Plants Vs Zombies/main.pak`
4. Wait for the game to compile, then play.

## New Features
### Easier Modding
> [!NOTE]
PvZ Plus Plus compiles the game's code when you run the executable, with what we call a JIT (Just-in-Time) compiler. If you are not a modder, this doesn't concern you at all and you can skip reading this part.

Since the code is compiled when the game boots, this means you can edit the source code to your heart's content and the game will run without recompiling the executable. It only rebuilds code. You don't even need to have any C++ compiling tools installed on your PC because the compiling tools are shipped with PvZ Plus Plus. The game is written in C++ and PvZ Plus Plus compiles the C++ code in **C++23**, meaning you can use C++23's features if you are editing the source code.

The source code of the game is in `pvz-src/`.

The original game's assets are in main.pak, which you need to extract and repack to make any changes to it. PvZ Plus Plus extracts the assets from the main.pak you provide from your legal copy, and you can edit the assets directly. 

The extracted assets are in `game-data\imported-assets`.

### Full Widescreen Support
stabledecompile has widescreen, but it is unfinished. PvZ Plus Plus has full widescreen support, for gameplay and all menus.

<details>
  <summary><strong>Click to Show Images</strong></summary>
  <br>
  
  ![](https://thomasdarkson.com/pvzplusplus/widescreen/1.png)
  ![](https://thomasdarkson.com/pvzplusplus/widescreen/2.png)
</details>

### VS and Co-op
The original VS and Co-op experiences are added from the console editions. One player uses the mouse and the other uses a keyboard (or a controller, see [Full Controller Support](#full-controller-support)). Versus Mode also has the Shovel.

<details>
  <summary><strong>Click to Show Images (VS)</strong></summary>
  <br>
  
  ![](https://thomasdarkson.com/pvzplusplus/vs/2.png)
  ![](https://thomasdarkson.com/pvzplusplus/vs/3.png)
  ![](https://thomasdarkson.com/pvzplusplus/vs/1.png)
  ![](https://thomasdarkson.com/pvzplusplus/vs/4.png)
</details>

Co-op is extended to normal levels, so you can play either normal Co-op levels or the full adventure mode with a friend!

To join Adventure mode as Player 2, while in game, press any button on a controller.

<details>
  <summary><strong>Click to Show Images (Co-op)</strong></summary>
  <br>
  
  ![](https://thomasdarkson.com/pvzplusplus/coop/1.png)
  ![](https://thomasdarkson.com/pvzplusplus/coop/2.png)
  ![](https://thomasdarkson.com/pvzplusplus/coop/3.png)
</details>

### Gameplay Modifiers
PvZ Plus Plus includes 11 gameplay modifiers that change the game substantially.

> [!NOTE]
> Gameplay Modifiers do not affect Versus Mode and Co-op levels.

| Modifier | Description |
|---|---|
| **Gardening Gloves** | Replaces the Shovel with the Gardening Gloves. You can't remove plants, but you can move them around as you wish. |
| **Sun Magnet** | Automatically collects all sun on screen. |
| **Fog Everywhere** | Puts fog in every level, including mini-games and other survival modes. |
| **No Lawnmowers** | Removes all lawnmowers, pool cleaners and roof cleaners in every level. |
| **No Utilities** | Removes the Shovel, Gardening Gloves, Chocolate and Butter, so you cannot interact with your plants after planting them. |
| **Chocolate** | Replaces the Shovel with Chocolate. Feed it to a plant to give it a 50% speed boost for 4 seconds. Shooter plants shoot 50% faster and Chomper chews zombies 50% faster. It has a 24 second cooldown, and feeding it to some plants (for example, Pumpkin) may do nothing. |
| **No Sun Drops** | Disables natural sun drops in day levels. Sunflowers and Sun-shrooms are unaffected. |
| **Butter** | Replaces the Shovel with Butter. Butter stuns zombies for 4 seconds. |
| **Zombie HP Multiplier** | Multiplies all zombies' HP by 1x to 10x. Does not apply to I, Zombie levels. |
| **Zombie Speed Multiplier** | Multiplies all zombies' walking speed by 1x to 10x. Does not apply to I, Zombie levels. |
| **Seed Slots** | Lets you change your maximum seed slot count. The minimum is 6 and the maximum is the number of seed slots you currently have. Not available if you only have 6 seed slots. |

<details>
  <summary><strong>Click to Show Images</strong></summary>
  <br>

  ![](https://thomasdarkson.com/pvzplusplus/modifiers/fog.png)
  ![](https://thomasdarkson.com/pvzplusplus/modifiers/no_lawnmowers.png)
  ![](https://thomasdarkson.com/pvzplusplus/modifiers/no_utilities.png)
  ![](https://thomasdarkson.com/pvzplusplus/modifiers/chaos.png)
</details>

### Cloudy Day
All 13 Cloudy Day levels from Plants vs. Zombies Replanted are implemented. It unlocks after Level 4-10 and has 12 normal levels and 1 Endless level. More information about Cloudy Day mode can be found [here](https://plantsvszombies.wiki.gg/wiki/Cloudy_Day).

![](https://thomasdarkson.com/pvzplusplus/cloudy_day/selector.png)

### Rest in Peace Mode
Rest in Peace mode is added from Plants vs. Zombies Replanted. If you lose a level, you go back to the beginning. You also get one random lawn mower per level. It unlocks after beating Adventure Mode and can be toggled from the Level Selector.

<details>
  <summary><strong>Click to Show Images</strong></summary>
  <br>

  ![](https://thomasdarkson.com/pvzplusplus/rest_in_piss/1.png)
  ![](https://thomasdarkson.com/pvzplusplus/rest_in_piss/2.png)
</details>

### Full Controller Support
Controllers are fully supported, both via Bluetooth and USB.

PvZ Plus Plus aims to retain the original experience even when you're playing with a controller. Instead of using traditional gamepad controls, you move the cursor, letting you click, hold items, and even hit Escape to go back. It works in menus too!

Versus Mode and Co-op also support controllers, though they use a different control scheme. You can check the controls for Xbox and PlayStation controllers by clicking the Controls button in the options menu.

### Extra Mini-games
2 mini-games are added.

| Platform | Game |
|---|---|
| Xbox 360, PlayStation 3 and Vita | Heavy Weapon |
| Nintendo DS | Zombie Trap |

Zombie Trap existed in stabledecompile, but it was not functional. It is fully playable now.

<details>
  <summary><strong>Click to Show Images</strong></summary>
  <br>
  
  ![](https://thomasdarkson.com/pvzplusplus/minigames/heavy_weapon.png)
  ![](https://thomasdarkson.com/pvzplusplus/minigames/trap.png)
</details>

### Full GOTY Support
Full support for Zombatar and GOTY achievements.

![](https://thomasdarkson.com/pvzplusplus/zombatar.png)

### More Achievements
54 achievements are added from console, mobile and other editions, 75 achievements in total.

| Platform | Count | Achievements |
|---|---:|---|
| **iOS and Android** | 27 | 20 Below Zero, Blind Faith, Chilli Free, Chill Out, Diamond Beghouler, Enlightened, Flower Power, Gotcha!, Greenfingers, I, Win, Last Mown Standing, Lawn Mower Man, Lucky Spin, Melon-y Lane, Monster Mash, Peking Express, Pool’s Closed, Pyromaniac, Second Life, Shooting Star, Smashing!, Sol Invictus, Sproing! Sproing!, Still Standing, The Stuff of Legends, Wall-Not Attack, Where the Sun Don’t Shine  |
| **Mobile and console** | 2 | Alive and Planting and Defcorn 5 |
| **Xbox 360 / PlayStation** | 7 | Close Shave, Crash of the Titan, Nom Nom Nom, Shopaholic, Soil Your Plants, ZFF's 4 Evr, Versus vs. Versus |
| **Nintendo DS / DSiWare** | 5 | Book Learner, Nebulaphile, Photosensitive, Think Hard, Tough Beans |
| **Replanted** | 3 | Final Rest, Life Well Lived, Cloud Cover |
| **Android, version 0.1.75** | 1 | Future Star |
| **Endless Edition (China)** | 8 | Purple Card Master 1, Purple Card Master 2, Purple Card Master 3, Purple Card Master 4, Purple Card Master 5, Purple Card Master 6, Purple Card Master 7, Purple Card Master 8  |
| **Original** | 1 | You Cannot Stop Me |

A reset feature for achievements is also added. By pressing and holding an achievement, you can reset it so you can unlock it again. Some achievements cannot be reset.

<details>
  <summary><strong>Click to Show Images</strong></summary>
  <br>

  ![](https://thomasdarkson.com/pvzplusplus/achievements/11.png)
  ![](https://thomasdarkson.com/pvzplusplus/achievements/22.png)
</details>

### Level Selector
A level selector is added, so you can replay any level at any time.

![](https://thomasdarkson.com/pvzplusplus/new_level_selector.png)

### More Graphics Options
The original game rendered at 800x600. It is safe to say that this is pretty low by today's standards. PvZ Plus Plus renders the game at 1280x720 by default, and can render up to 8K. Available resolution options are 1280x720, 1600x900, 1920x1080, 2560x1440, 3840x2160 and 7680x4320. Note that the game is still using assets from the original GOTY edition, so the original low resolution artwork can limit sharpness.

PvZ Plus Plus features an **FPS Limit** option that supports up to 360 FPS. The game's engine was updated to support high FPS numbers.

PvZ Plus Plus also features a **Sharpness** slider, which applies a sharpness filter over the whole game. 100% sharpness may make the edges harsh.

![](https://thomasdarkson.com/pvzplusplus/newer_options.png)

### Mystery Sprouts
[Mystery Sprouts](https://plantsvszombies.wiki.gg/wiki/Mystery_Sprout) from the mobile versions are added to the game. Since the GOTY edition didn't have micro-transactions, their prices are reduced and the limit of one sprout per day is removed.

You can't buy any Mystery Sprout if you don't have any space in your garden. You also can't buy a Gold Mystery Sprout if you have space but already have every unique Zen Garden plant.

| Type | Cost | Reward |
|---|---:|---|
| Mystery Sprout | 2500$ | Gives you a random plant for your Zen Garden |
| Bronze Mystery Sprout | 5000$ | Gives you a random plant for your Zen Garden, 25% chance it is a plant that you don't have in your garden |
| Silver Mystery Sprout | 7500$ | Gives you a random plant for your Zen Garden, 50% chance it is a plant that you don't have in your garden |
| Gold Mystery Sprout | 10000$ | Gives you a random plant for your Zen Garden, guaranteed to be a plant you don't have in your garden |

![](https://thomasdarkson.com/pvzplusplus/zen_garden.png)

### Extended Almanac
The Suburban Almanac now shows plants' and zombies' health, their special ability and their range, as well as zombies' Garlic Bite Damage.

![](https://thomasdarkson.com/pvzplusplus/almanac/1.png)
![](https://thomasdarkson.com/pvzplusplus/almanac/2.png)

### Limbo Page
The Limbo section is available on the mini-games and survival page, containing unused mini-games and survival modes from the original game.

![](https://thomasdarkson.com/pvzplusplus/limbo/1.png)
![](https://thomasdarkson.com/pvzplusplus/limbo/2.png)

<details>
  <summary><strong>Click to Show More Images</strong></summary>
  <br>

  ![](https://thomasdarkson.com/pvzplusplus/limbo/3.png)
  ![](https://thomasdarkson.com/pvzplusplus/limbo/4.png)
  ![](https://thomasdarkson.com/pvzplusplus/limbo/5.png)
  ![](https://thomasdarkson.com/pvzplusplus/limbo/6.png)
</details>

## Compiling
*This step is for compiling the PvZ Plus Plus project itself, you don't need to do this if you aim to mod Plants vs. Zombies.*

PvZ Plus Plus is built with Haxe, which is why you need it. [hxcpp_JIT](https://lib.haxe.org/p/hxcpp_JIT/) is the library that compiles the game's C++ code at runtime.

Clone [this repository](https://github.com/ThomasDarkson/PvZPlusPlus) with Git or GitHub Desktop and enter:
```
cd path/to/PvZ Plus Plus
```

### Windows

Requirements:
- Latest version of [Haxe](https://haxe.org/) and the libraries below
    - [hxcpp](https://lib.haxe.org/p/hxcpp/)
    - [OpenFL](https://lib.haxe.org/p/openfl/)
    - [Lime](https://lib.haxe.org/p/lime/)
    - [hxcpp_JIT](https://lib.haxe.org/p/hxcpp_JIT/)
    - [HxSysInfo](https://lib.haxe.org/p/HxSysInfo/)
- [Visual Studio 2019](https://aka.ms/vs/16/release/vs_community.exe)
    - MSVC v142 - VS 2019 C++ x64/x86 build tools (Available in Individual components)
    - Windows 10 SDK (10.0.19041.0) (Available in Individual components)
- Windows 10 (x64 only) or Windows 11

#### Setting up the Haxe libraries
*You can skip this step if you know how to set up Haxelib and install the libraries, or if they are already installed.*

After installing Haxe, run Command Prompt **as administrator** and enter this command to set up Haxelib.

`haxelib setup`

It will ask for a path with write access. Leave it blank and press Enter.

After this, installing the libraries is easy. Just enter `haxelib install <library>`.

```
haxelib install hxcpp
haxelib install openfl
haxelib install lime
haxelib install hxcpp_JIT
haxelib install HxSysInfo
```

After all of these are installed, run:
```
haxelib run lime setup
```

This will install the `lime` command, which is needed to build the game.

Now to build the game, run:
```
lime test windows
```

This will take a while and your CPU usage might spike, because it is compiling the game. After it is done, the game will launch and your executable will be in `export\windows\bin\PvZ++.exe`.

### Linux

On Linux you don't install Haxe or any libraries yourself. The build runs inside a container, so the result runs on any distro with glibc 2.27 or higher.

Requirements:
- Linux x86_64
- [Docker](https://docs.docker.com/engine/install/)
- `python3` and `flock` (from the `util-linux` package)
- A few GB of free disk space

> [!IMPORTANT]
> **Do not run the build as root.** If Docker complains about permissions, follow
> [Manage Docker as a non-root user](https://docs.docker.com/engine/install/linux-postinstall/).

From the repository root, run:
```
bash openfl/tools/build-portable-linux.sh
```

The first run will build Haxe and the game so it will take some time.

When it finishes, your executable will be in `export/linux/bin/PvZ++`. If the build fails, the previous `export/linux/bin` is restored.

## Credits

Credits are also available in-game.

### [Thomas Darkson](https://thomasdarkson.com)
- Made Plants vs. Zombies Plus Plus

### [InLiothixi](https://github.com/InLiothixi)
- Made stabledecompile, PvZ Plus Plus wouldn't be possible without it

### [PopCap Games](https://www.ea.com/ea-studios/popcap)
- Made Plants vs. Zombies. The game's code and assets belong to EA and PopCap Games.

### [PvZWidescreen Mod](https://github.com/HenryJk/PvZWidescreen)
- Some of the widescreen assets were taken from this mod

### That_one_Zombie ([YouTube](https://www.youtube.com/@that_one_zombie-c1i)) ([Reddit](https://www.reddit.com/user/That_one_guy-n/))
- Created the logo for update 3.0.0

### [Haxe](https://haxe.org/) and [OpenFL](https://www.openfl.org/)
- PvZ Plus Plus's code is written in Haxe and uses OpenFL to render the game
