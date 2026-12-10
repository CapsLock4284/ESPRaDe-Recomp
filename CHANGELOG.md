# Changelog

What has changed in each release of ESP Ra.De. Recomp, newest first.

## v0.3.1 (2026-12-10)

### Fixed
- **The test mode's settings lost** (as DonPachi Recomp #9): choosing a version whose ROM set isn't there (NO
  JAPANESE ROM SET) put the arcade's factory EEPROM on the board and then saved it over yours, the difficulty and the
  other test mode settings back to the factory's. Now your own EEPROM and high scores are put back.
- **The log names where a crash happened**: the file (the program, SDL2.dll, or a graphics driver's or Windows'
  DLL) and the place in it; before, every crash was called "the program's", even one in a driver. And the start's
  steps are logged before they're taken (the exclusive full screen, the renderer being made), so a start that
  crashes on an old card's driver shows which step it was (Cave68kSDK #1).

### Added
- **The achievements' descriptions in the HELP gadget**: with an achievement chosen on the ACHIEVEMENTS page, the
  side panel's HELP shows what it asks for and when it was earned (LumenCrest's idea, DoDonPachi Recomp #13), and a
  description too long for the page's line scrolls along it (four of ESP Ra.De.'s were cut off). The page's list
  sits a little lower, clear of the EARNED line.

## v0.3.0 (2026-12-09)

### Added
- **Training** (main menu > TRAINING, as DoDonPachi Recomp's): any stage from its start or at its boss (from its
  WARNING), by its place in the order, since ESP Ra.De.'s stages get harder the later they come: 1ST STAGE (the
  esper's own), 2ND and 3RD (each of the other two), 4TH to 6TH. Choose the esper, the power (1 to MAX) and the
  barrier (FULL, or AS AT START). The game is played there unseen from its reset in well under two seconds, each
  stage on the way cleared as the game itself clears it, so the stage comes with its intro and graphics as in a game
  played through; there the run starts fresh (score 0, the lives, extra life and cubes as a game starts). RETRY
  TRAINING, RETRY ON MISS and SPEED (50-100%) as in DoDonPachi Recomp. Training games don't count for high scores,
  bests, achievements or statistics. Its choices are kept in `[training]` in esprade.ini.

### Changed
- **Replays begin at their own game** (the owner's idea, as DoDonPachi Recomp's and DonPachi Recomp's): a Start
  outside a game (the attract mode, the title, the ranking after a game over) now resets the board and takes it
  straight to the player select, unseen, in a few hundredths of a second, so every game begins from a freshly
  switched-on board and its replay holds only that short way in. Before, a replay held everything since the game was
  switched on, so one late in a session took a long while to load (with the window not answering). Now any replay
  loads at once, however long you've been playing. Older replays still play, the long way, now with LOADING THE
  REPLAY and how far it has got, the window alive. The high score table carries over as before (with SAVE HIGH SCORES
  on); the credits you put in are spent on the game.

### Fixed
- **A crash at the start on old graphics cards** (Cave68kSDK #1): if the game ends before its first pictures with
  a renderer other than SOFTWARE (as on the older cards CRT Emudriver supports), the next start uses SOFTWARE by
  itself: it says RENDERER: SOFTWARE, esprade.log says why, and esprade.ini keeps it (SETTINGS > GRAPHICS >
  RENDERER sets it back).
- **Replays with player 2**: a game played by player 2 alone was never offered as a replay, and when player 2 joined
  a game, its replay ended there. Now both are recorded to the real game over (the replay's score the better of the
  two players').

## v0.2.0 (2026-12-05)

### Added
- **The Japanese version** (main menu > VERSION: JAPAN): MAME's espradej (1998 4/21), its own program translated
  and checked against MAME's 68000 frame by frame as the World one is. A merged esprade.zip has it; otherwise
  espradej.zip beside esprade.zip, or dropped on the window when JAPAN is first chosen. Its own high scores, stage
  bests and arcade settings; the panels, achievements and statistics work on it the same.
- **HITBOX and BULLETS** (GAME OPTIONS, as DoDonPachi Recomp's): your esper's real hitbox (about 8 x 5 pixels, the
  box the game itself tests bullets against) and the one point of each enemy bullet it tests.
- **P1 INVINCIBLE and P2 INVINCIBLE**: the game's own cheats on the CHEATS page, without MAME's cheat file (nothing
  can hit that player). A game with a cheat on counts for nothing, as with the others.
- **ACHIEVEMENTS and STATISTICS** (main menu): 20 achievements of ESP Ra.De.'s own (the stages, a one credit clear, a
  stage or a whole game without a miss, a stage without the barrier, 200 and 400 cubes, the multiplier at x8 and x16, 1,
  10 and 20 million, full power, an extra life, the hidden 1UP, two players, stage 1 cleared with each esper, 5 minutes
  without dying), shown as they are earned; and lifetime statistics: totals (games, continues, play time, stages
  cleared, all clears, deaths, extra lives, barriers, cubes, the cubes' mark), records (best score, best multiplier,
  longest life, furthest stage), and each stage and esper. Only clean games count (no cheat, no save state, the slowdown
  on, not a replay).

### Changed
- The side panels call the B weapon by its name, POWER SHOT (it was SUB).

### Fixed
- The window asking for the ROM set said DODONPACHI at its top; it says ESP RA.DE.
- **The stage on the third game and after**: the side panels showed no stage (and no stage scores) from the third
  game since the program started, and the replay list could show the wrong stage. ESP Ra.De. has one loop: the
  value read as the loop counts the games begun. Stages are now shown as ST1-ST6 everywhere.

## v0.1.1 (2026-12-04)

### Fixed
- **Hitches**: now and then a frame took up to a third of a second (seen in the FPS log, and on screen). The
  look-ahead picture saved and freed the game's state every frame; the SDK now keeps that memory for the next one
  (Cave68kSDK, 04-12-2026). 40 minutes played after it: no frame over 8 ms in that step.

## v0.1.0 (2026-12-04)

### Added
- The project: the ROM set reader (all three versions), the translator's profile and its runner.
- The translation: DoDonPachi Recomp's adaptations of the translator carried over (`tools/call_tables.py`) with ESP
  Ra.De.'s own; the whole program translates (`python tools/decompile.py` writes `src/`).
- Headless test tools (`tests/build.sh`): `boot` (the program from the reset, pictures every 100 frames) and
  `sprite_sheet` (the sprites' graphics without the program).
- **The game in a window** (`ports/sdl2`, CMakeLists.txt): DoDonPachi Recomp's port with ESP Ra.De.'s memory
  (`game_memory.h`): the window and its video settings, the sound, the controls (A shot, B laser, C guard barrier),
  the EEPROM, save states, fast forward, free play, the high scores kept, replays, MAME's cheat files, the main and
  options menus. Not yet: training, achievements, statistics, the hitbox, playtest.
- **The side panels** (SETTINGS > GRAPHICS > SIDE PANELS: CLASSIC or GADGETS, as DoDonPachi Recomp's), made for ESP
  Ra.De.: ESPER (the character, the shot's and the sub weapon's power and the power-ups toward the next level, the
  barrier's energy), CUBES (the counter against its mark, and whether it is counting or going into the barrier),
  MULTIPLIER (x2 ... x16, its time, the bubbles that set it) and BOARD (the frame rate, the slowdown, the bullets);
  SCORE (the next high score, the next extra life, the all clear bonus as it stands), the SCORE GRAPH, the STAGES
  against their bests (`esprade.stages`), LAST SCORED (with its multiplier) and INPUT. Save states keep the panels'
  measures. What they read was found in the program and checked against the HUD (`ports/sdl2/game_memory.h`).
- **Hands-off testing** (for the project; as DoDonPachi Recomp's): `tests/soak.sh` builds the test tools with
  AddressSanitizer and UBSan and runs the options menu (each entry changing its own setting only), the side panels
  through a game (`tests/panels_shot`: classic and gadgets, pictures kept), the slowdown
  against its last run, and the game against MAME's 68000 frame by frame (one player kept from harm, one losing
  lives and continuing, two players), a PASS or FAIL line for each.
- **Save states with names** (as DoDonPachi Recomp's, its issue #7): 100 slots. OPTIONS > STATE SLOT (A) lists
  them, each with a name made from the game (its stage and character), left and right jumping 15 slots, and for
  each SAVE HERE, LOAD, RENAME (typed with the keys, or letter by letter with the gamepad) and DELETE; F5 / F8 and
  F6 / F7 as before. Kept until the game closes.
- **The last direction pressed wins**: left and right held together (or up and down), the one pressed last moves
  you, and the other again once it is let go, as a keyboard player expects (it used to stop the ship, as the
  arcade's wiring does). On by default; CONTROLS > OPPOSITE DIRS (LAST WINS or BOTH), or `last_direction_wins` in
  `esprade.ini`.
- **CRT CURVE**: SETTINGS > GRAPHICS > CRT CURVE sets the CRT look's curve on its own: FLAT keeps the CRT's lines,
  phosphor stripes and glow on a flat screen; or 10% to 100%; AS CRT (the default) is the curve of the CRT level
  chosen, as before.
- **The menus' entries fit their pages**: a page with more entries than fit puts them a little closer together, so
  none runs into the hints at the foot, and a label too long for its value is cut short rather than running into
  it.
- **BACKGROUND DIM**: SETTINGS > GRAPHICS > BACKGROUND DIM darkens the stages' backgrounds, OFF or 10% to 70%, so
  the bullets stand out more; the ships, bullets, items and the score stay as they are. Also `background_dim` in
  the ini. The picture only: the game, replays and the slowdown are the same.
- **Autofire, as MAME's**: an AUTOFIRE button (V, or Y on a gamepad) that presses button A for a number of frames,
  then lets it go for a number, over and over while held (CONTROLS: AUTOFIRE ON, AUTOFIRE OFF, 1-8 frames each; 1
  and 1 by default).
- The check against MAME's 68000: `tools/cref` (`cref_timed`, built by `tools/cref/build.sh`) and
  `tests/slowdown_check` with `tests/slowdown_compare.py`, as DoDonPachi Recomp's; probes for finding a difference
  (IRQLOG, WRITELOG, PROBELOG, RAMLOG, SHOTS: pictures every N VBLANKs); INVINCIBLE=1 in both for the long runs.
- **Release packages** (for the project): `tools/make_release.ps1` and `tools/make_release.sh` make
  `ESPRaDe-<version>-win64.zip` and `-linux-x64.tar.gz` from a Release build, as DoDonPachi Recomp's (an allow list
  of files, checked for no ROM, game data, saves or settings), with the player's README.txt for ESP Ra.De.
- **The side panels on by default** (CLASSIC), as in DoDonPachi Recomp.

### Changed
- **CRT as a percentage**: SETTINGS > GRAPHICS > CRT is OFF or 10% to 100% in steps of 10 (it was OFF, LIGHT
  or FULL), and `crt` in `esprade.ini` takes any number from 0 to 100 for a look between the steps. An ini
  that still says `light` or `full` reads as 60% or 100%, the same look as before.

### Fixed
- The SOUND page's EFFECTS example read past the end of its list of sounds (found by the soak's AddressSanitizer
  as the page's MUSIC, EFFECTS and VOICES came back).
- **The music, effects and voices volumes** (SETTINGS > SOUND): ESP Ra.De.'s sounds told apart (the music by their
  place in the samples, the voices by ear by the owner), so each has its own volume, as in DoDonPachi Recomp.
- **DIFFICULTY** (GAME OPTIONS): the test mode's GAME DIFFICULTY (easy, normal, hard, very hard) set from the menu,
  in the EEPROM as the test mode keeps it; it takes effect after a reset (F3) or a restart.
- **FREE PLAY works** (GAME OPTIONS, on by default): it did nothing before, as ESP Ra.De.'s credits had not been
  found. Start with no credit now drops a coin in and presses Start for you, as in DoDonPachi Recomp (the SDK's
  `boards/esprade.c`).
- **A drawing tablet no longer moves the menus by itself** (DoDonPachi Recomp issue #6: a Wacom Bamboo Pad on Linux,
  seen as a joystick): devices named as a tablet, pen or touchpad (Wacom, Huion, XP-Pen and the like) are left alone,
  and on any joystick without a known layout an axis resting at one end isn't read as held.
- Found by the check against MAME's 68000: a table call's "returns for its caller too" flag kept one function too far
  (045E5C's last 48 cycles lost every frame), the third "pea (d16,PC)" call (0033CE), the last cases of five jump
  tables (012B5C, 006C74, 04A65A, 04A078/04A13E, 04EEAC: sprites left undrawn), a boss's words pushed in a loop
  (03B7D8: the program stopped there). 300,000 VBLANKs (the first loop and most of the second) now the same as MAME's
  68000 at every frame, slowdown included.
