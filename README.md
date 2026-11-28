# ESP Ra.De. Recomp

A native PC port of **ESP Ra.De.** (Cave, 1998), the arcade shooter, made by translating the arcade board's 68000
program into C ahead of time and running it on [Cave68kSDK](https://github.com/CapsLock4284/Cave68kSDK), a model of
Cave's 68000 board. It is the third game of the family, after
[DonPachi Recomp](https://github.com/CapsLock4284/DonPachi-Recomp) and
[DoDonPachi Recomp](https://github.com/CapsLock4284/DoDonPachi-Recomp), and uses the same tools.

**Status: early.** The whole program translates to C (1,844 routines) and runs on Cave68kSDK headless: it boots
through the warning, the score ranking and the title to the player select. Checked against MAME's 68000 frame by
frame (`tools/cref`, `tests/slowdown_check`), slowdown included: 300,000 VBLANKs (83 minutes: the first loop to its
end and the second into its 5th stage) the same at every frame. Not yet checked against the real MAME, no sound checks, and there is no window port yet. See `TODO.md` for
the plan.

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
| `symbols.txt` | names for the program's routines and variables (addresses and names only) |

`rom/`, `src/`, `build/` and anything made from the ROM set are git-ignored.

## Licence

BSD-3-Clause: see `LICENSE`. ESP Ra.De. is Cave's; this project contains none of its data.
