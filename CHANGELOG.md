# Changelog

What has changed in each release of ESP Ra.De. Recomp, newest first.

## Unreleased

### Added
- The project: the ROM set reader (all three versions), the translator's profile and its runner.
- The translation: DoDonPachi Recomp's adaptations of the translator carried over (`tools/call_tables.py`) with ESP
  Ra.De.'s own; the whole program translates (`python tools/decompile.py` writes `src/`).
- Headless test tools (`tests/build.sh`): `boot` (the program from the reset, pictures every 100 frames) and
  `sprite_sheet` (the sprites' graphics without the program).
- The check against MAME's 68000: `tools/cref` (`cref_timed`, built by `tools/cref/build.sh`) and
  `tests/slowdown_check` with `tests/slowdown_compare.py`, as DoDonPachi Recomp's; probes for finding a difference
  (IRQLOG, WRITELOG, PROBELOG).

### Fixed
- Found by the check against MAME's 68000: a table call's "returns for its caller too" flag kept one function too far
  (045E5C's last 48 cycles lost every frame), the third "pea (d16,PC)" call (0033CE), the last cases of five jump
  tables (012B5C, 006C74, 04A65A, 04A078/04A13E, 04EEAC: sprites left undrawn). 45,000 VBLANKs now the same as MAME's
  68000 at every frame, slowdown included.
