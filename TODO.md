# ESP Ra.De. Recomp: the plan

## Players' requests (GitHub issues, 28-11-2026: first on the list)

In this order; each goes to all three games (DonPachi, DoDonPachi, ESP Ra.De.): the CRT and the background dimming
in Cave68kSDK's port kit and drawing, the inputs in each port. New menu entries kept short: the menus are getting
full, so no label or value may run into another.

- [ ] **The gadgets in TATE** (owner, 10-12-2026; LumenCrest's TATE play in DoDonPachi Recomp #13): with the picture
      rotated for a monitor on its side, the side panels' gadgets have no room beside it and aren't shown. The owner's
      plan: the left panel's gadgets above the picture and the right panel's below it (the screen's long side, where
      the room is), laid out in rows to fit the width; the HELP and the achievement box with them
- [x] **The achievements' descriptions** (DoDonPachi Recomp #13, LumenCrest, 09-12-2026; done 10-12-2026, all three
      games): the HELP gadget shows the chosen achievement's description, when it was earned, then the rule
      (menu.c item_help); a description longer than the page's 30 letters scrolls along its line (put_ticker_y:
      28 letters at a time, a letter every 6 frames, 75 frames' pause at each end). The page's list 8 pixel lines
      lower and 14 rows (were 15), so its first entry isn't against the EARNED line (the owner's look, 10-12-2026). Only ESP Ra.De. has such (4, up
      to 33 letters); DonPachi's and DoDonPachi's longest are 28. To see on the owner's PC
- [x] **The EEPROM saved over with the ROM set's** (DonPachi Recomp #9, Chvddling; found 10-12-2026, all three games):
      their donpachi.eeprom was the ROM set's own (000C FFFB, word 4 0000: not the home defaults' FFFF and C
      FULL-AUTO), written that day. The one way it gets there: switch_version's failure (no ROM set for the version
      chosen, or its drop window closed) calls program_switch(), which puts the ROM set's EEPROM on the board for the
      reset, and returns without eeprom_open: the next EEPROM check (a second on) saved it over the player's file.
      Now that branch reopens the player's EEPROM and high scores, as the switch that works does (main.c)
- [x] **The crash log names the module** (Cave68kSDK #1, 10-12-2026, all three games): "crashed: ... (FILE+OFFSET)",
      the DLL's own name (it said "the program's" for any, and Enio-Perceval's crash was in a DLL at 00007FFF...);
      "window: exclusive full screen" and "renderer: making NAME (setting S)" logged before each is done
- [x] **The CRT's curve on its own** (DonPachi Recomp #6, Saul-Santana): GRAPHICS > CRT CURVE (AS CRT, FLAT,
      then 10-100%) beside CRT, so FULL's lines, stripes and glow can be had on a flat screen; by default the curve its
      CRT level has now (Cave68kSDK `port/crt.c`: crt_set_curve). DonPachi's tried and pushed by the owner
      (28-11-2026); DoDonPachi's and ESP Ra.De.'s the same code, to try
- [x] **CRT and CRT CURVE as percentages** (the owner, 28-11-2026): CRT is OFF or 10-100% in steps of 10, CRT
      CURVE AS CRT, FLAT or 10-100%; the ini takes any number from 0 to 100 (`light` and `full` still read, as 60
      and 100%, the same look as before). Cave68kSDK `port/crt.c`: between the old looks, 60% LIGHT, 100% FULL; to try
- [x] **The menus' entries fit their pages** (the owner: the menus getting full): a page with more entries than fit
      puts them closer together (never under 10 pixel lines apart), so none runs into the hints at the foot (the
      GRAPHICS and CONTROLS pages did), and a label too long for its value is cut short with a '.' (28-11-2026)
- [x] **The last direction pressed wins** (DoDonPachi Recomp #3, Chvddling): left and right held together, the one
      pressed last counts (the other again when it is let go), the same for up and down; keys and gamepads together;
      on by default, CONTROLS > OPPOSITE DIRS (LAST WINS / BOTH: the board's own way), [game] last_direction_wins;
      in all three ports' read_keys (28-11-2026), to try
- [x] DonPachi and DoDonPachi on the newest Cave68kSDK (with ESP Ra.De.'s VBLANK fix): their slowdown the same as
      before, every frame (DonPachi 200,000 VBLANKs, DoDonPachi 300,000 through both loops, old and new runtime)
- [x] **The backgrounds dimmed** (DoDonPachi Recomp #4, Chvddling): GRAPHICS > BACKGROUND DIM, OFF or 10-70%
      (Cave68kSDK video_set_dim, 28-11-2026): the layers darkened before the sprites go over them. DonPachi and
      DoDonPachi dim layers 0 and 1 (layer 2 is their text, and DoDonPachi's life bar frame; a few big enemies are
      background tiles and dim with it); ESP Ra.De. all three (its score and text are sprites). Checked on pictures
      of each at 50%; to try
- [x] **A drawing tablet read as a joystick** (DoDonPachi Recomp #6, rncar: a Wacom Bamboo Pad on Arch Linux, its
      axes resting at one end, the menus cycling): pads.c leaves alone a device named as a tablet, pen or touchpad
      (wacom, huion, xp-pen, tablet, stylus, digitizer, touchpad, trackpad, " pen"), and a joystick read as it is
      has an axis resting at one end (SDL_JoystickGetAxisInitialState) not read as held. All three ports (28-11-2026);
      confirmed fixed by rncar (01-12-2026)
- [x] A release of each game with them: DonPachi Recomp v0.17.0 (closes #6), DoDonPachi Recomp v0.8.0 (closes #3
      and #4; with moopa's Mac build, #5), 28-11-2026. ESP Ra.De. Recomp's first release still to come
- [x] **The bees back when training is retried** (DoDonPachi Recomp #8, rncar): RETRY TRAINING (and RETRY ON MISS) put
      the place's save state back, the game's bees with it, but the side panels kept counting the bees taken before
      (and a score falling back to 0 read as a continue). widgets_retried() begins the panels' run again from the
      place, the session's games and credits left as they are. Checked (headless: three bees taken, retried: 3 on
      the panel before, 0 after), 02-12-2026. DoDonPachi only (DonPachi's retry already puts its panels back with the place)
- [x] **Save states: more slots, names, and in training** (DoDonPachi Recomp #7, Chvddling; the owner: "rather large,
      some people like to have a bunch"): DoDonPachi's done, 02-12-2026: 100 slots (STATE_SLOTS; a used one about
      0.3 MB, still in memory only: a state holds the running program's stack, no good in another run); OPTIONS >
      STATE SLOT (A) lists them (SAVE STATES, 15 at a time), each slot's page SAVE HERE, LOAD, RENAME, DELETE with
      what it holds; a name made from the game ("TR 2-3 TYPE-A LASER"), RENAME typed (SDL_TEXTINPUT) or picked
      letter by letter (up / down, the font's characters), 20 at most, kept when saved over; a training game's
      options have SAVE / LOAD STATE and STATE SLOT, a state saved in training loading as a training game with its
      own place (refcounted kept_place). The menu's pages checked headless (pictures). To try in the game
- [x] **The same save states in DonPachi Recomp and ESP Ra.De. Recomp** (03-12-2026): 100 named slots, the list
      (left / right 15), SAVE HERE / LOAD / RENAME / DELETE, in each. DonPachi's in training too, with its panels'
      run kept with each state (it already was); its training's place no longer taken into the chosen slot (a
      refcounted kept_place with its setup, for the attempts' replays), a miss back to the last state saved or
      loaded in it (F5 in training, as before) or the place; a training state loaded after its training goes on as
      it. ESP Ra.De. without training or panels (not made yet). The menus' pages checked headless (pictures); to
      try in the games
- [x] **Hands-off testing** (the owner, 02-12-2026; all three done 03-12-2026: DoDonPachi's tests/soak.sh,
      DonPachi's tests/harness/soak.sh with its save state check too, ESP Ra.De.'s tests/soak.sh with the menu and
      the slowdown only, its replays, training and HQ music not made yet; found by two bugs that night: DoDonPachi's HQ music crashed at the
      stage 2 song's first loop, and its MUSIC and EFFECTS volume changed HQ MUSIC instead): `tests/soak.sh`, one
      script run in WSL before a commit or overnight, PASS or FAIL a line at its end. (1) The tools built with
      AddressSanitizer (and UBSan), so a bad read stops at its line even where the program would go on. (2) Whole
      games played by tests/player.h with the HQ music on, both discs, both loops and the ending: every song started,
      looped and changed many times. (3) Every menu page's entries pressed left and right, each changing its own
      setting only (the settings compared before and after), new entries checked by themselves. (4) The `.inp` runs
      kept played again and ended where they did before (the game and its slowdown unchanged). Not on GitHub (the
      ROMs are needed): on the owner's machine, maybe a nightly scheduled task. DoDonPachi first, then DonPachi and
      ESP Ra.De.
- [ ] **The PS1/Saturn HQ soundtrack** (DonPachi Recomp #8, BPzeBanshee): an option (off by default) playing the
      home versions' soundtrack in place of the arcade's music, from the .zip of .wavs the community shares (as Final
      Burn Alpha/Neo did; OGG/FLAC maybe later): the port seeing which song the game starts and playing the file
      instead, the game itself untouched. The player's own files, never in the repo. DoDonPachi too, if its home
      versions' music is shared the same way. ESP Ra.De.: parked (the owner, 09-12-2026): no PS1 or Saturn version;
      its only home release is ESP Ra.De. Psi (Switch, PS4, 2019, M2), whose audio we can't get out. Its arranged
      mode is on a CD, "ESP Ra.De. Psi Drive Waves 2019" (SweepRecord, 2020: the 20 arranged tracks): a player's own
      rip of it would be the one source, if someone asks
- [x] **Replays from their own game, not the board's switch-on** (the owner, 07-12-2026, as DoDonPachi Recomp's,
      after its v0.10.0 and DonPachi Recomp's v0.19.0): main.c's quick_start, on a Start outside a game ($102409 bit
      7, the attract mode and the ranking; or the mode 4, the title with a credit in; not the test mode, its mode $D
      with the flag clear) with a credit or free play: the board reset as F3, then run unseen with the port's own
      coin and Start to the player select, every frame as the main loop's, none drawn. 180 frames (0.03 s); each
      replay's game then begins at frame 179. Older replays: DoDonPachi Recomp's LOADING THE REPLAY (replay_catch_up,
      a slice of 14 ms a frame of the window's, none drawn) carried over. And replay.c's game played: the mode 7
      (player 1 alone), 6 (player 2 alone), 8, or 0 with lives (both), as DoDonPachi Recomp's: player 2's game alone
      wasn't one, and a player 2 joining ended the recording. Checked headless: five games started at different
      moments, player 2 alone and joining among them, each replay in step and the same at its end
- [ ] **RetroArch's shaders** (DoDonPachi Recomp #12 and DonPachi Recomp #10, ericlin2522-debug, 08-12-2026: "more CRT
      TV shaders and filters, like spelunkomp"): RetroArch's slang presets (.slangp) drawn through librashader (its C
      API; MPL-2.0, fine to link from this BSD-licensed port), as Spelunkomp does: a handful built in (CRT Geom, CRT
      Lottes, CRT Guest, CRT Royale, scanlines, ...) and the player's own presets from a shaders folder beside the
      program (a RetroArch shader pack dropped in whole). librashader needs OpenGL, Direct3D 11 or Vulkan, so the
      picture drawn through one of those while a shader is on (SDL2's renderer has no shaders); our own CRT look and
      filters kept as they are when none is. The presets' own licences (mostly GPL-2.0-or-later, some public domain or
      MIT) in the downloads' notices. librashader is Rust: built for Windows and Linux into the release. Nothing taken
      from Spelunkomp's code (GPL-3). Made once in the port and carried to DoDonPachi Recomp and DonPachi Recomp
- [ ] **CRT output at the game's own lines** (Cave68kSDK #1, Enio-Perceval, 05-12-2026; the owner: "I will see what
      I can do"): on a 15 kHz CRT through CRT Emudriver (a Sony Wega, turned for TATE), exclusive full screen stays at
      the desktop's mode (480i, the highest at 15 kHz) and scales the picture. Wanted: exclusive full screen in a mode
      of the board's own 240 lines (320 x 240 at 57.445 Hz, the picture as the board sends it, no scaling, the CRT
      turned by the player). A CRT OUTPUT setting: the mode the system lists nearest the board's (SDL's display
      modes), else a "super resolution" one (2560 x 240: the columns stretched by the CRT, the lines one for one); on
      Windows a mode made as the game starts with Switchres (as GroovyMAME, and Spelunkomp's CRT output: its idea
      only, none of its code, GPL-3), synced one frame a refresh. Needs the player's report of what their card lists
- [ ] **The renderer: a crash on old graphics cards** (Cave68kSDK #1, Enio-Perceval, 05-12-2026): with CRT
      Emudriver's cards (old Radeons) the game crashed at once with the renderer on AUTO or any other but SOFTWARE
      ([video] renderer = software by hand worked). A renderer that can't be made already falls back to software
      (main.c), so it is one that is made and then crashes: on Windows AUTO asks for Direct3D 12. To ask: their
      esprade.log / crash log and the card and Windows version. And a guard whatever the cause: the renderer's
      name written to the settings as the window opens and cleared after its first frames shown, so a start that
      never got there starts the next time with SOFTWARE (and says so in the log and the menu). The guard done
      09-12-2026 (main.c, renderer_guard_start: esprade.renderer beside the program, from just before the window
      until 120 pictures shown or a proper exit; checked headless on Linux: kept by a kill, gone after the
      pictures); the cause still to find from their log. Their log (10-12-2026: Windows 10, a Radeon R7 240 on CRT
      Emudriver 2.0, Crimson 16.2.1; the desktop 640 x 480 on ARCADE_15): exception 80000003 (a breakpoint) in a DLL
      at 00007FFF6A242FDF, +942FDF into it, at board frame 0, before the renderer's line; both starts the same, and
      no guard line at the second, so likely v0.2.0. The log said "the program's" for any module: it now names the
      DLL, and logs the exclusive full screen and the renderer before each is made (10-12-2026), to ask them for
      again with v0.3.0 and the fullscreen setting they use

## Next

- [x] The board, from MAME's source (src/mame/atlus/cave.cpp, sprite013.cpp; 26-11-2026): esprade_map is
      DoDonPachi's but for layer 2, a whole layer; all three layers 8 bits a pixel (layout_8x8x8); the sprites the
      013's zooming format (set_alt_format(false)), 8 bits a pixel (layout_sprites_8bpp), granularity 256; the VBLANK's
      interrupt 2,000 us before the frame's end (init_esprade: m_time_vblank_irq = 2000; DoDonPachi's 90); a
      YMZ280B at 16.9344 MHz; the coin a 6-frame pulse (PORT_IMPULSE(6))
- [x] The ROM set read, all three versions (`tools/esprade_rom.py`): esprade (World, 1998 4/22), espradej (Japan,
      4/21) and espradejo (Japan, 4/14); the program's chips interleaved, checked by the reset vectors (stack 110000,
      start 00595A; the Japanese 00594E); the sprites as ROM_LOAD32_WORD_SWAP
- [x] The translator's profile (`tools/game_profile.py`): the memory map, the frame wait (04F37C, as DonPachi's:
      "addq.b #1, $1011f9.l; tst.w $100f04.l; beq"), the program still carrying DonPachi's version string
- [x] The translation (26-27-11-2026): DoDonPachi Recomp's `tools/call_tables.py` carried over, its addresses moved
      (DODONPACHI_TO_ESPRADE: found by `tools/match_code.py` and checked side by side; DoDonPachi's own code ESP Ra.De.
      hasn't left out), and ESP Ra.De.'s own: the object types' table (00BF24, 207 types), a two-level table of stubs
      (03FEE0), a table of 2-byte places (053016: 052FC2, 052FD6, 043B46), an octant's 8 snippets (051B3E), the stage
      routines (050938; the empty table at 05206A: UNTAKEN_JUMPS), two returns the game never takes with the stack
      uneven (RETURNS_NEVER_TAKEN: 045768, 049BAA), and a byte five routines read from their caller's stack
      (PASSED_PUSHES / PASSED_READS: 03AF1C's, through the runtime's m68k_passed). All 1,840 routines translate, no
      gotos (`python tools/decompile.py`: about 20 minutes' analysis, 36 in all)
- [x] Cave68kSDK: ESP Ra.De.'s board description (src/boards/esprade.c); 32-bit word-swapped ROM loads
      (CAVE_LOAD_LONG_SWAPPED); the 013's zooming sprites (CAVE_SPRITES_013_ZOOM, sprite013.cpp's draw_sprites and
      draw_single_sprite_zoom), 8 bits a pixel (sprite_bits); m68k_passed. DonPachi's pictures the same with it
      (panels_shot, classic and gadgets); the sprites checked by tests/sprite_sheet (the graphics read as pictures)
- [x] It boots (tests/boot.c, 27-11-2026): the warning ("1998 4/22 INTERNATIONAL VER."), the score ranking, the
      title, a coin and Start, the player select with its countdown and its demo of the shots; no unmapped reads or
      writes in 1,200 frames
- [ ] Checked frame by frame against MAME's 68000 (tools/cref, as DoDonPachi Recomp's), the slowdown with it; then
      against the real MAME (tools/mame, as DonPachi Recomp's dp_check.lua). Under way (27-11-2026, `tools/cref/build.sh`,
      `tests/slowdown_check`, `tests/slowdown_compare.py`), the attract mode played as DoDonPachi's:
  - [x] the interrupt's cause read at the very cycle the VBLANK comes (the SDK's cave_vblank_due): game frame 5
  - [x] a "returns for its caller too" flag kept past the function it was for (the core's LEFT_CALLER, cleared on the
        way back now): 045E5C lost its last 48 cycles every frame (game frame 13)
  - [x] the third "pea (d16,PC)" (0033CE, PUSHED_RETURNS): 003372 ended there (game frame 1,015)
  - [x] the last cases of five jump tables, code straight after their stubs (EXTRA_RECORDS: 012B5C, 006C74, 04A65A,
        04A078/04A13E, 04EEAC): sprites left undrawn (game frames 5,057 and 11,549). The other tables whose stubs code
        follows were looked through (that code the first case's, a branch's target too, or not code); 045E76's mask
        ($3c) is wider than its 11 records, left as it is
  - [x] 45,000 VBLANKs (`cref_timed --frames 45000 --play`, `slowdown_check 45000`): every game frame the same, the
        same 699 slowed down (27-11-2026)
  - [x] player 1 kept from harm for the longer runs (INVINCIBLE=1: $102748, the time without harm after a life,
        found from the work RAM: player 1's record at $10270A, +$3E)
  - [x] words a routine pushes in a loop and pops back (03B7D8, a boss's 32 records): the C stopped there
        (lost_stack, VBLANK 124,191); MORE_DEPTHS' copies made the translation run for hours, so the runtime keeps
        them (SAVED_WORDS, the SDK's m68k_saved)
  - [x] 300,000 VBLANKs, INVINCIBLE (83 minutes: a whole game to its end, a second game into its 5th stage),
        every game frame the same, the same 13,130 slowed down (28-11-2026; run in the cloud workspace: cref_timed
        takes about 6 minutes for it)
  - [x] deaths, the continue and both players (04-12-2026): tests/player.h's TWO=1 (player 2 in IN1: a second coin,
        its Start after player 1's, its own play; IN1 as before without it), cref_timed and slowdown_check setting
        IN1 from it. 120,000 VBLANKs not kept from harm (104 lives lost, 52 continue count downs and game overs):
        all 118,392 game frames the same, the same 1,607 VBLANKs without one; 120,000 of two players (player 2
        scoring): all 117,703 the same, the same 2,296. tests/soak.sh's mame check runs these and the 300,000 kept
        from harm against MAME's 68000 each time (QUICK: 18,000 each)
  - [ ] the real MAME (tools/mame, as DonPachi Recomp's dp_check.lua): its picture and sound
  - [ ] 0475DE (lost_stack in the C: "move (A7)+, SR; movem.l (A7)+" then rts): not yet looked at; never reached so far
  - [ ] (a nit) the sound chip's register writes: MAME's word has the register's high byte the program had in D0
        (3f09), the port's 0009; the YMZ280B reads only the low byte
- [x] The sound (the YMZ280B, as DoDonPachi's): heard; its music and voices grouped (04-12-2026: the program's
      table of 86 sounds at $65FDC; #0-#11 the music, #56-#85 the voices, told apart by ear by the owner from the
      76 a test run played; the board description's cave_sound_desc), the SOUND page's MUSIC, EFFECTS and VOICES back
  - [ ] the 10 sounds no test run played (#17, #27, #40, #44, #45 effects by their place; #62, #65, #67, #70, #81
        voices by theirs): heard, to be sure
- [ ] The window port, from DoDonPachi Recomp's (with the SDK's port kit):
  - [x] the game's memory found (28-11-2026, `ports/sdl2/game_memory.h`: from the boot's code and the test runs' work
        RAM): the mode, the between-games flag, the stage, the characters, the scores, lives, the high score
        table; the warning's end, the test switch, the buttons (A shot, B laser, C guard barrier: the game's HOW TO
        PLAY)
  - [x] carried over: the window, the video settings, the sound, the controls, the EEPROM, save states, fast
        forward, free play, the high scores kept (hiscore.c: ESP Ra.De.'s table), replays (replay.c: its stage and
        character), MAME's cheat files, the main and options menus (in the port's own font: ESP Ra.De.'s
        text is sprites), the window icon (tools/make_icon.py: recoloured); it compiles (gcc); built and played
        on Windows by the owner
  - [ ] the menus' sounds chosen by ear (ui_sound.c: the player select's cursor, a game's start, the continue's
        count down, a coin, and the SOUND page's examples: found by the voices the game starts, not listened to)
  - [x] autofire as MAME's (the owner: most players prefer it to the test mode's own): an AUTOFIRE button, button A
        pressed AUTOFIRE ON frames and let go AUTOFIRE OFF frames while held (CONTROLS; [game] autofire_on/off)
  - [x] DIFFICULTY from the menus (04-12-2026): the EEPROM's word 4, bits 8-9, as DoDonPachi's (the game reads
        words 4-9 into $1012A0 at its reset; word 1 their sum, a word: kept with it, or the game goes to the test
        mode's settings at each reset); the word's low byte has the test mode's other CONFIGURATION (bit 0
        DISCOUNT CONTINUE)
  - [ ] the test mode's A&B BUTTON FULL AUTO, EXTEND and HERO COUNTS from the menus, maybe (word 4: the extend bits
        10-11, the lives bits 12-13, CONTINUE OFF bit 15; the auto-fire's bit not found yet)
  - [x] the side panels, classic and gadgets (04-12-2026, the design agreed with the owner: ESPER, CUBES,
        MULTIPLIER, BOARD; SCORE with the all clear bonus, SCORE GRAPH, STAGES, LAST SCORED, INPUT). The memory found
        in the program (game_memory.h) and checked against the HUD in the test player's pictures
    - [ ] the B shot's bubbles left (the HUD's digit at its foot left, 0-7): not stored as a byte anywhere in the work
          RAM (searched against 47 pictures); worked out from the bubbles' objects, maybe. The panels show the
          multiplier's most instead
    - [x] the sub weapon (the record's +$22 level, +$1F power-ups): the POWER SHOT (the owner, 05-12-2026), named so
          on the panels (it was SUB)
    - [x] the cubes counter seen counting in a real game (the owner's replay, 04-12-2026: 0 to 186, matching the
          HUD's box; a quarter taken at each life lost, 186 to 140 to 105), and the multiplier's most X16 at full
          power (the HUD's 15)
    - [x] the mark reached (the owner's second replay, 04-12-2026): at 200 the mark goes to 300 and the whole counter
          runs down into the barrier, one cube every 2 frames (200 to 0 in about 7 seconds), the barrier's energy
          rising as it goes; the panels' INTO THE BARRIER shown all through it
  - [x] the hitbox and the bullets' points (GAME OPTIONS > HITBOX, BULLETS: hitbox.c, from the game's own test
        func_005E8E) and the port's own cheats, P1 / P2 INVINCIBLE (own_cheats.c: $102748 held), 04-12-2026. No AURA:
        ESP Ra.De. has no laser aura (the guard barrier's boxes, its own test at src/game_01.c's 5071, maybe later)
  - [x] ESP Ra.De. has one loop (05-12-2026): $1011F0, taken for the loop, counts the games begun since the board
        was switched on, so from the third game the panels lost the stage and replays were listed at the wrong
        stage. Stages are now 1-6 (ST1-ST6) everywhere; the stages file's old second half folded into the first
  - [x] achievements and statistics (05-12-2026: game_watch.c, achievements.c, stats.c): 20 achievements of ESP
        Ra.De.'s own, the totals, records, each stage and each esper; checked headless with tests/player.h's games
        (an INVINCIBLE one clearing all six stages, a mortal one losing lives and continuing)
  - [x] training (owner: the stage order matters: a stage played first is not the same as when it is played
        second or third, its enemies and bullets harder later; ESP Ra.De.'s order also starts with the esper's own
        stage, $102566). Done 07-12-2026 (training.c), by the stage's place in the order: 1ST (the esper's own),
        2ND and 3RD each of the other two (the order table at $4FCA: a list of 5 per esper and the other order 10
        bytes on), 4TH-6TH; START or BOSS (from its WARNING, the music's #7); the esper, the power (1-MAX) and the
        barrier (FULL or AS AT START). Played there unseen from the reset by the game's own clears (the order's
        pointer $1025A8 set to the chosen list, then $102408 bits 0-1 set as each stage on the way begins): setting
        the stage straight to place 2 and up left its graphics unloaded (the CAVE logo's tiles), so each stage comes
        with its intro and place as in a game played through. All 48 checked headless, World and Japanese (each
        stage's music, picture and boss, 0.3-2 s). The score's HUD digits ($1022F0, 4 pairs) blanked with the score
        set to 0 (the game draws them only as points come in, func_0423EC)
  - [ ] training: a MID-BOSS place (stage 3's mid-boss has its own music, #4), and ON PACE power as DoDonPachi
        Recomp's (the power-ups of the way)
  - [ ] --playtest
  - [x] the player's README for the release (ports/sdl2/release/README.txt: ESP Ra.De.'s controls, features and
        files), and tools/make_release.ps1 / .sh (ESPRaDe-<version>-win64.zip, -linux-x64.tar.gz), 04-12-2026
- [x] The Japanese version (`espradej`, 1998 4/21: its own program chips u41_ver.2 and u42_ver.2, the rest the World
      set's; a merged esprade.zip has them in espradej/). Done 05-12-2026, as DoDonPachi Recomp's:
      - The work RAM the same: the 768 addresses each program names, each named as many times (espradejo's too,
        but for one count); the code moved (the frame wait 04F37C at 04F152)
      - `python tools/decompile.py --set japan` writes src_jpn/ (58 minutes): symbols.txt's names carried over (none
        left out); RETURNS_NEVER_TAKEN's addresses now through game_profile.here as the other lists (it stopped at
        func_04553E, 045768's place, without it)
      - Checked against MAME's 68000 (VERSION=1 for tools/cref/cref_timed, frame wait 04F152, and
        tests/slowdown_check): the attract mode (30,000 VBLANKs, 29,181 game frames), the test player's game
        (60,000 VBLANKs, 58,989): the same at every frame; kept from harm (300,000 VBLANKs, 287,660 game frames):
        the same frames slowed down, every frame the same but game frame 200,090, where only $102748 differed (the
        check's own byte, held at $80: the game set it to 149 in a frame running over 3 VBLANKs, and MAME's check
        writes $80 as the interrupt is taken, after the game's write there, the port's before it); the same again
        from the next frame on
      - The port: as it was made for it (DoDonPachi Recomp's): VERSION: WORLD / JAPAN on the main menu, its own
        data, EEPROM, high scores and stage bests; the panels, achievements, statistics, cheats and hitbox as they
        are (the same work RAM)
- [ ] The older Japanese version (`espradejo`, 1998 4/14): the port has one Japanese program; its work RAM the same
      as the others' but for one count (104EBA). Maybe, if asked for
