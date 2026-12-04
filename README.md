# ESP Ra.De. Recomp

A native PC port of **ESP Ra.De.** (Cave, 1998), the arcade shooter, made by translating the arcade board's 68000
program into C ahead of time and running it on [Cave68kSDK](https://github.com/CapsLock4284/Cave68kSDK), a model of
Cave's 68000 board. It is the third game of the family, after
[DonPachi Recomp](https://github.com/CapsLock4284/DonPachi-Recomp) and
[DoDonPachi Recomp](https://github.com/CapsLock4284/DoDonPachi-Recomp), and uses the same tools.

**Status: early.** The whole program translates to C (1,844 routines) and runs on Cave68kSDK headless: it boots
through the warning, the score ranking and the title to the player select. Checked against MAME's 68000 frame by
frame (`tools/cref`, `tests/slowdown_check`), slowdown included: 300,000 VBLANKs (83 minutes: the first loop to its
end and the second into its 5th stage) the same at every frame. A first window port (DoDonPachi Recomp's, cut to
what is known of ESP Ra.De.'s memory so far). Not yet checked against the real MAME, and no sound checks. See
`TODO.md` for the plan.

You need your own ROM set: MAME's `esprade` (World, 1998 4/22 International Ver.) or one of its Japanese clones
`espradej` (1998 4/21) and `espradejo` (1998 4/14). No ROMs, and nothing extracted from them, are part of this
repository.

## Project layout

| Folder | What's in it |
|---|---|
| `runtime/` | Cave68kSDK (submodule): the board model and the ports' shared parts |
| `tools/core/` | arcade-decomp (submodule): the translator |
| `tools/` | this game's profile for the translator (`game_profile.py`), its ROM set reader (`esprade_rom.py`), `decompile.py` |
| `tools/cref/` | `cref_timed`: the original program on MAME's 68000 core, for the frame-by-frame check (`build.sh`) |
| `tests/` | headless tools: `boot`, `sprite_sheet`, `slowdown_check` (+ `slowdown_compare.py`), built by `build.sh` |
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

The window port has DoDonPachi Recomp's window and video settings, sound, controls (keys and gamepads, remappable),
the EEPROM, save states, fast forward, free play, the high scores kept, replays, MAME's cheat files and the main and
options menus, and the side panels (below). Not yet for ESP Ra.De. (`ports/sdl2/later.c`): training,
achievements, statistics, the hitbox, the port's own cheats and `--playtest`, the test mode's settings from the menus,
and the music, effects and voices volumes. Controls: Z button A (the shot), X button B (the laser), C button C (the
guard barrier), V autofire, 1 start, 5 coin, F2 the test switch; Esc the menu.

The side panels (SETTINGS > GRAPHICS > SIDE PANELS: CLASSIC, GADGETS or OFF), on a screen wider than the game, read
the game's memory and never touch it. Left: the esper (the character, the shot's and the sub weapon's power level and
the power-ups toward the next, the barrier's energy), the cubes counter against its mark (200 at the start, then
higher), the score multiplier (x2 up to x16) and its time running out, and the board (the game's frames a second, the
slowdown, the bullets on screen and their last 5 seconds); the controls under them (in GADGETS, on the right). Right:
the score chasing the high score table, the next extra life, the all clear bonus as it stands now (1,000,000 a life,
and more for the barrier's energy and the cubes counted), a graph of the score, the last points scored with the
multiplier they had, and the loop's six stages against your best for each (kept in `esprade.stages`, from clean games
only: no cheat, no save state, the slowdown on). Save states keep the panels' measures with them.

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
players). A PASS, FAIL or SKIP line a check at the end; logs in `tests/bin/soak/logs`. The commands: `tests/SOAK.md`.

## Licence

BSD-3-Clause: see `LICENSE`. ESP Ra.De. is Cave's; this project contains none of its data.
