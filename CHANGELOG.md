# Changelog

What has changed in each release of ESP Ra.De. Recomp, newest first.

## Unreleased

### Added
- The project: the ROM set reader (all three versions), the translator's profile and its runner.
- The translation: DoDonPachi Recomp's adaptations of the translator carried over (`tools/call_tables.py`) with ESP
  Ra.De.'s own; the whole program translates (`python tools/decompile.py` writes `src/`).
- Headless test tools (`tests/build.sh`): `boot` (the program from the reset, pictures every 100 frames) and
  `sprite_sheet` (the sprites' graphics without the program).
