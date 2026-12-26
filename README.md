# Crash Tag Team Racing for Mac

Crash Tag Team Racing (PS2) running natively on Mac. Recompiled, not emulated. Built on the same runtime as the
[Wrath of Cortex Mac port](https://github.com/HAB3X/Crash-Wrath-of-Cortex-Mac).

Work in progress: expect bugs.

## Play

Apple-silicon Macs. Download `Crash-Tag-Team-Racing-macOS.zip` from
[Releases](https://github.com/HAB3X/Crash-Tag-Team-Racing-Mac/releases), unzip and open it. The first time, right-click it and
choose Open, then pick your own USA disc image (SLUS-21191). No game data is included.

Controls and options: [docs/PLAYING.md](docs/PLAYING.md).

## RecompLauncher

The game is set up to work with [RecompLauncher](https://recomplauncher.com), a free app that sets up and starts recompiled
games. This starts with the first release after 0.1.0: older downloads don't have the file it reads
(`recomplauncher.json`).

1. Unzip the download into a folder of its own. In RecompLauncher, open Settings, Developers and turn on Developer tools. Then
   choose **Add a build** and pick that folder. (This project isn't in RecompLauncher's catalog yet. The entry there for the
   same game is someone else's project.)
2. Choose your own USA disc image (SLUS-21191), as an `.iso`.
   RecompLauncher checks its serial number.
3. Press Play. The game opens straight away.

You need an Apple-silicon Mac with macOS 26 or later. RecompLauncher keeps your saves and settings in the game's own folder and
backs them up. It doesn't bring over saves you made by opening the app yourself.

## What works

- Menus, the park on foot and the races
- Up to 8x resolution on the GPU
- Sound, music, movies, saving and loading
- Keyboard, mouse and controllers, all remappable; mouse in the menus; type your name
- Button hints show your keys or your controller's buttons
- PC Settings inside the game's own pause menu
- No memory card or console wording ([PC_TEXT.md](PC_TEXT.md))

## To do

- Races at full speed (the park holds 30 fps; races dip below)
- Online play
- Intel Macs, Linux, Windows

## Building

See [docs/BUILDING.md](docs/BUILDING.md).

## Credits

Shares its runtime, graphics, sound and PC menus with the [Crash Twinsanity](https://github.com/HAB3X/Crash-Twinsanity-Mac)
and [Wrath of Cortex](https://github.com/HAB3X/Crash-Wrath-of-Cortex-Mac) Mac ports. Thanks to the PCSX2 and PS2SDK projects.

Crash Tag Team Racing is by Radical Entertainment and Vivendi Universal Games. You need your own copy of the game.
