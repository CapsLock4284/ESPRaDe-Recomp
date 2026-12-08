# ESP Ra.De. Recomp

A native PC port of **ESP Ra.De.** (Cave, 1998), the arcade shooter, made by translating the arcade board's 68000
program into C ahead of time and running it on [Cave68kSDK](https://github.com/CapsLock4284/Cave68kSDK), a model of
Cave's 68000 board. It is the third game of the family, after
[DonPachi Recomp](https://github.com/CapsLock4284/DonPachi-Recomp) and
[DoDonPachi Recomp](https://github.com/CapsLock4284/DoDonPachi-Recomp), and uses the same tools.

**Status: early, playable.** The whole program translates to C (1,844 routines), builds on Cave68kSDK and plays
in a window with its sound, and it runs exactly as the original does on MAME's 68000 core, slowdown and all
(checked frame by frame: 300,000 VBLANKs kept from harm, a whole game to its end and a second game into its
5th stage, and 120,000 each losing lives and continuing, and with two players), the Japanese version too. The window port is DoDonPachi Recomp's:
its options menu (Escape, or the gamepad's View button), a main menu with replays, achievements and statistics, high
scores kept, free play, the arcade's difficulty from the menu, and side panels made for ESP Ra.De. (the esper's power
and barrier, the cubes, the score multiplier), and training.

You need your own ROM set: MAME's `esprade` (World, 1998 4/22 International Ver.). No ROMs, and nothing extracted
from them, are part of this repository.

## Screenshots

<p align="center">
  <img src="docs/screenshots/gadgets_stage1.png" width="49%" alt="Stage 1 with the gadget side panels: the esper, cubes, multiplier and board speed on the left; score, score graph, stages against their bests, last scored and input on the right">
  <img src="docs/screenshots/gadgets_boss.png" width="49%" alt="Stage 1's boss with the gadget side panels">
</p>
<p align="center">
  <img src="docs/screenshots/classic.png" width="49%" alt="Stage 1 with the classic side panels: the cubes counter filling, the board slowing down">
</p>

## Download and play

1. Get the latest release from [**Releases**](https://github.com/CapsLock4284/ESPRaDe-Recomp/releases/latest):
   `ESPRaDe-x.y.z-win64.zip` for Windows, `ESPRaDe-x.y.z-linux-x64.tar.gz` for Linux.
2. **Windows:** unzip it somewhere you can write to (not inside *Program Files*) and run `esprade.exe`.
   Windows may show *"Windows protected your PC"* because the program isn't signed: click **More info → Run anyway**.<br>
   **Linux:** unpack it (`tar xzf ESPRaDe-x.y.z-linux-x64.tar.gz`) and run `./esprade`. It uses the system's SDL2
   (`sudo apt install libsdl2-2.0-0` on Debian/Ubuntu, `libsdl2-compat` on Ubuntu 25.10 and later, `dnf install SDL2`
   on Fedora, `pacman -S sdl2` on Arch, if it isn't there already).
3. On the first run a window asks for the ROM set: drag `esprade.zip` onto it. The game extracts what it needs once
   (`esprade.dat`, beside the program); after that the .zip isn't needed. From then on the game offers each new
   version itself (UPDATE TO V... on the main menu).

**The Japanese version:** VERSION on the main menu switches to MAME's `espradej` (Japan, 1998 4/21). It has its own
program chips only (`u41_ver.2`, `u42_ver.2`); a merged `esprade.zip` has them inside (in `espradej/`), so its data is
taken on the first run with the World one; with separate sets, put `espradej.zip` beside `esprade.zip`, or drop it on
the first run's window after `esprade.zip` (or later, when JAPAN is first chosen). It is extracted to
`esprade_jpn.dat`. Each version keeps its own high scores, stage bests and arcade settings; achievements and statistics
are shared. (The older Japanese release, `espradejo`, 1998 4/14, isn't offered.)

The release's `README.txt` has the controls, hotkeys and the list of files the game keeps. What's new in each
version: [CHANGELOG.md](CHANGELOG.md). Making a release: `tools/make_release.ps1` (Windows) and
`tools/make_release.sh` (Linux, or WSL), after a Release build; the changelog's section for the version first.

## Project layout

| Folder | What's in it |
|---|---|
| `runtime/` | Cave68kSDK (submodule): the board model and the ports' shared parts |
| `tools/core/` | arcade-decomp (submodule): the translator |
| `tools/` | this game's profile for the translator (`game_profile.py`), its ROM set reader (`esprade_rom.py`), `decompile.py` |
| `tools/cref/` | `cref_timed`: the original program on MAME's 68000 core, for the frame-by-frame check (`build.sh`) |
| `tests/` | headless tools: `boot`, `sprite_sheet`, `slowdown_check` (+ `slowdown_compare.py`), `menu_check`, `panels_shot`, built by `build.sh`; `soak.sh` |
| `docs/screenshots/` | the README's pictures |
| `ports/sdl2/` | the game in a window (SDL2), from DoDonPachi Recomp's port |
| `symbols.txt` | names for the program's routines and variables (addresses and names only) |

`rom/`, `src/`, `build/` and anything made from the ROM set are git-ignored.

## Building

Clone with the submodules:

```sh
git clone --recursive https://github.com/CapsLock4284/ESPRaDe-Recomp.git
```

Put the ROM set's .zip in `rom/`, then translate the program (Python 3.10 or newer):

```sh
python tools/decompile.py --check     # what does not translate yet
python tools/decompile.py             # the C, into src/
```

The C is made from your ROMs, so it is never committed. (A run takes a while: about 45 minutes.)

The Japanese version's program, the same way (its names carried over from the World program's, where the code is the
same: `tools/version_map.py`); the build puts it in the game beside the other when `src_jpn/` is there (about an hour):

```sh
python tools/decompile.py --set japan # the Japanese program's C, into src_jpn/
```

Then build the game in a window (CMake, a C compiler, and SDL2: on Windows its development package,
`SDL2-devel-2.x.x-VC.zip`, unpacked in `build/downloads/sdl2`; on Linux the system's, e.g. `libsdl2-dev`):

```sh
cmake -S . -B build/msvc                              # Windows (Visual Studio)
cmake --build build/msvc --config Release             # build/bin/esprade.exe
cmake -S . -B build/linux -DCMAKE_BUILD_TYPE=Release  # Linux
cmake --build build/linux -j                          # build/bin-linux/esprade
```

On its first run the game reads the ROM set from `rom/` (or asks for it to be dropped on its window) and keeps its
contents in `esprade.dat` beside the program; it reads that from then on.

The window port has DoDonPachi Recomp's window and video settings, sound, controls (keys and gamepads, remappable), the
EEPROM, save states, fast forward, free play, the high scores kept, replays, MAME's cheat files and the main and options
menus, the side panels (below), the hitbox and bullet points, P1 / P2 INVINCIBLE, and 20 achievements and lifetime
statistics of ESP Ra.De.'s own and training (below). Not yet for ESP Ra.De. (`ports/sdl2/later.c`): `--playtest`, and
the test mode's settings other than the difficulty (GAME OPTIONS > DIFFICULTY). Controls: Z button A (the shot), X
button B (the laser), C button C (the guard barrier), V autofire, 1 start, 5 coin, F2 the test switch; Esc the menu.

Training (TRAINING on the main menu): any stage from its start or at its boss (from its WARNING, as the boss
comes), by its place in the order, since a stage is harder the later it comes: the 1st is always the esper's own
stage, the 2nd and 3rd one of the other two each, the 4th to the 6th always the same. The esper, the power (levels 1
to MAX, the shot and the power shot both) and the barrier (full, or as a game starts) are chosen. The game is played
there unseen from its reset (well under two seconds), clearing each stage on the way as the game itself does, so
the stage comes with its intro, its graphics and its place in the order as in a game played through; there the run
is made a fresh one (score 0, the lives, the next extra life and the cubes as a game starts). It is kept as a save
state: RETRY TRAINING in the options goes back to it, and with RETRY ON MISS a miss goes back to it a second later.
SPEED plays the game slower, 50% to 100% in steps of 10, the game the same frame for frame. Training games don't
count for high scores, the stages' bests, achievements or statistics. Its choices are kept in `[training]` in
`esprade.ini`.

The side panels (SETTINGS > GRAPHICS > SIDE PANELS: CLASSIC, GADGETS or OFF), on a screen wider than the game, read
the game's memory and never touch it. Left: the esper (the character, the shot's and the power shot's power level and
the power-ups toward the next, the barrier's energy), the cubes counter against its mark (200 at the start, then
higher), the score multiplier (x2 up to x16) and its time running out, and the board (the game's frames a second, the
slowdown, the bullets on screen and their last 5 seconds); the controls under them (in GADGETS, on the right). Right:
the score chasing the high score table, the next extra life, the all clear bonus as it stands now (1,000,000 a life,
and more for the barrier's energy and the cubes counted), a graph of the score, the last points scored with the
multiplier they had, and the six stages against your best for each (kept in `esprade.stages`, from clean games
only: no cheat, no save state, the slowdown on). Save states keep the panels' measures with them.

Achievements and statistics (main menu > ACHIEVEMENTS, STATISTICS), from the same clean games: 20 goals of ESP Ra.De.'s
own (the stages, a one credit clear, no miss, no barrier, 200 and 400 cubes, the multiplier at x8 and x16, the score,
full power, the hidden 1UP, two players, stage 1 with each esper, ...), shown as they are earned and kept in
`esprade.achievements`; and totals and records (games, play time, stages cleared, deaths, barriers, cubes, best score,
best multiplier, longest life, each stage and each esper) in `esprade.stats`.

Autofire, as MAME's (many players use it for this game rather than the test mode's own): while the autofire button
is held (V, or Y on a gamepad), button A is pressed for AUTOFIRE ON frames, then let go for AUTOFIRE OFF frames, over
and over: 1 on and 1 off is the fastest, 3 on and 2 off another favourite. Set on the CONTROLS page (or
`autofire_on` / `autofire_off` under `[game]` in esprade.ini); it goes into the inputs as the board gets them, so
replays have it.

## Hands-off testing

`tests/soak.sh` (WSL or Linux, with SDL2's development files) builds the test tools with AddressSanitizer and UBSan,
so a bad read or write stops a run at its line even where the game would have gone on, then runs them: every options
menu entry pressed left and right, two entries changing the same setting failing (`tests/menu_check`), and the game
played through, its slowdown frame by frame against its last run (`tests/slowdown_check`), and the game against
MAME's 68000 frame by frame (`tools/cref/cref_timed`: one player kept from harm, one losing lives and continuing, two
players; the Japanese program the same way, with `VERSION=1` before `cref_timed` and `slowdown_check`). A PASS, FAIL
or SKIP line a check at the end; logs in `tests/bin/soak/logs`. The commands: `tests/SOAK.md`.

## Licence

BSD-3-Clause: see `LICENSE`. ESP Ra.De. is Cave's; this project contains none of its data.
