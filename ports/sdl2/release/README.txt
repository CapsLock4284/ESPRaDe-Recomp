ESP Ra.De. (arcade) for Windows and Linux - version {VERSION}
=============================================================

A native Windows and Linux version of Cave's 1998 arcade shooter ESP Ra.De.,
rebuilt from the arcade program. It does not come with the game's graphics, sound
or data: you need your own copy of the arcade ROM set.


GETTING STARTED
---------------
On Windows (ESPRaDe-{VERSION}-win64.zip):
1. Unzip this folder somewhere you can write to (your Documents or Desktop, for
   example; not inside "Program Files").
2. Double-click esprade.exe.
   Windows may say "Windows protected your PC" the first time, because the program
   is not signed. Click "More info", then "Run anyway".

On Linux (ESPRaDe-{VERSION}-linux-x64.tar.gz; a 64-bit Linux):
1. Unpack it somewhere in your home folder:
       tar xzf ESPRaDe-{VERSION}-linux-x64.tar.gz
2. Run ./esprade in that folder (or double-click it in your file manager).
   It uses your system's SDL2. If it says libSDL2-2.0.so.0 is missing, install it:
       Debian / Ubuntu / Mint:  sudo apt install libsdl2-2.0-0
       Ubuntu 25.10 and later:  sudo apt install libsdl2-compat
       Fedora:                  sudo dnf install SDL2
       Arch:                    sudo pacman -S sdl2

Then, on both:
3. A window asks for the ROM set. Drag MAME's esprade.zip (the International
   version, 1998 4/22) onto it. The game takes what it needs from it once and
   saves it as esprade.dat beside the program; after that the .zip isn't
   needed. Merged and non-merged MAME sets both work. If your set is incomplete,
   the window lists the files it is missing.

THE JAPANESE VERSION
The game also has the Japanese release (MAME's espradej, 1998 4/21): choose
VERSION on the main menu. A merged esprade.zip already has it inside, and the
first run takes both. With separate sets, put espradej.zip beside esprade.zip
in the rom folder, or drag it onto the first run's window after esprade.zip
(or skip it there, and drag it on when you first choose JAPAN). It is saved as
esprade_jpn.dat. Each version keeps its own high scores, stage bests and arcade
settings; achievements and statistics are shared.


CONTROLS (change them in SETTINGS > CONTROLS)
---------------------------------------------
                  Player 1        Player 2        Gamepad
  Move            Arrow keys      R F D G         D-pad / left stick
  Shot (A)        Z               A               A
  Laser (B)       X               S               B
  Guard barrier   C               Q               X
   (C)
  Auto fire       V               W               Y
  Start           1               2               Start
  Coin            5               6               -

  Esc / gamepad Back     the menu (pause, settings, save states, training)
  F3                     reset the game
  F4                     the arcade's test (service) menu
  F5 / F8                save state / load state (for this session)
  F6 / F7                the save state slot before / after (100 slots;
                         the menu's STATE SLOT lists them, to name or delete)
  F9                     the FPS meter (on the right side panel)
  Tab / LB (held)        fast forward
  F11 or Alt+Enter       full screen

Free play is on by default: Start drops in the credits a game needs.

Auto fire works as MAME's: while it is held, the shot is pressed and let go
over and over (SETTINGS > CONTROLS sets how fast: AUTOFIRE ON and OFF frames).

Other gamepads and arcade sticks: the game knows most gamepads by their
layout (more of them from gamecontrollerdb.txt in this folder). One it doesn't
know still works, read as it is: its d-pad and stick move, buttons 1, 2 and 3
are A, B and C, its last button is Start and the one before Coin. Set its
buttons in SETTINGS > CONTROLS (they show as BTN 1, AXIS 2+, HAT UP); its first
button also chooses in the menus and its second goes back. Open the menu with
Esc. esprade.log names each device the game found and how it reads it.


FEATURES
--------
  - The arcade's slowdown: when the screen is busy the game slows down at the
    same moments as the real board, as it counts the 68000's time instruction by
    instruction (checked frame by frame against MAME's 68000).
    GAME OPTIONS > SLOWDOWN turns it off
  - Training (main menu > TRAINING): any stage from its start or at its boss,
    by its place in the order (a stage is harder the later it comes), with
    your choice of esper, power and barrier; RETRY ON MISS goes back to the
    place a second after a miss, and SPEED slows the game to 50-90% to learn it
  - Side panels on wide screens (SETTINGS > GRAPHICS > SIDE PANELS: CLASSIC or
    GADGETS): your esper's shot and power shot levels, the barrier's energy, the
    cubes counter against its mark, the score multiplier (x2 to x16) and its
    time running out, the board's speed and slowdown, the enemy bullets on
    screen with a graph of the last seconds, your stick and buttons; the score
    chasing the high score table, the next extra life, the all clear bonus as
    it stands, the last points scored, and each stage's score against your best
    for it
  - Difficulty (GAME OPTIONS > DIFFICULTY): the arcade's own, from EASY to VERY
    HARD, without going into the test menu (it takes effect after F3 or a restart)
  - A CRT look (SETTINGS > GRAPHICS > CRT): a curved arcade screen with its
    scanlines, phosphor stripes and glow
  - Pixel-art filters (SETTINGS > GRAPHICS > FILTER): Scale2x, Scale3x, xBR 2x,
    3x and 4x, and MMPX, smoothing the picture's edges while keeping it sharp;
    BY LAYER runs it on each of the game's layers and its sprites on their own,
    so sprite outlines stay clean against the background
  - Save states, fast forward, scanlines, borderless or exclusive full screen
  - Hitbox display (GAME OPTIONS > HITBOX): your esper's real hitbox (much
    smaller than the character)
  - Bullet points (GAME OPTIONS > BULLETS): the one point of each enemy bullet
    the game tests; a bullet hits only when that point is inside your hitbox
  - High scores kept between sessions (not while cheats or save states were used)
  - Achievements (main menu > ACHIEVEMENTS): 20 goals of ESP Ra.De.'s own,
    from clearing your first stage to a one credit clear without a miss, 400
    cubes, the multiplier at x16 and the hidden 1UP; shown as you earn them
  - Statistics (main menu > STATISTICS): your games, play time, stages
    cleared, deaths, barriers and cubes, your records, and each stage and
    esper. Only games without cheats or save states count, for both
  - Replays (main menu > REPLAYS): every arcade game is recorded; when it ends
    you're asked whether to save it (in the replays folder). Watch or delete
    them from the menu, or share the .esreplay files. A replay begins at its
    own game: pressing Start outside a game restarts the board and goes
    straight to the player select, so replays are short and load at once
  - Sound (SETTINGS > SOUND): VOLUME for all of it, and MUSIC, EFFECTS and
    VOICES each on their own
  - Updates: as it starts, the game looks for a newer release on GitHub. If
    there is one, UPDATE TO V... shows at the top of the main menu: it asks
    first, then downloads it, checks it and starts the game again. Your files
    below are kept. GAME OPTIONS > CHECK FOR UPDATES turns the look-up off


CHEATS
------
The cheats page (SETTINGS > GAME OPTIONS > CHEATS) has the game's own:
P1 INVINCIBLE and P2 INVINCIBLE (nothing can hit that player). For more cheats,
add MAME's cheat file for ESP Ra.De. (not included here); its cheats are listed
after the game's own:
  1. Download MAME's cheat collection, cheat.7z (from Pugsy's Cheats,
     https://www.mamecheat.co.uk).
  2. Open it with 7-Zip and take out esprade.xml.
  3. Make a folder called "cheats" beside the program (esprade.exe on Windows,
     esprade on Linux) and put esprade.xml in it, so you have
     cheats/esprade.xml in the same folder as the program. (Or set the full path
     as "cheats =" under [files] in esprade.ini.)
A game with a cheat on counts for nothing: no high scores or replay.


FILES THE GAME KEEPS BESIDE THE PROGRAM
---------------------------------------
  esprade.dat        the game data taken from your ROM set
  esprade.ini        your settings (delete it to go back to the defaults)
  esprade.eeprom     the arcade board's own settings (the test menu's, and the
                     difficulty)
  esprade.hiscore    the high score table
  esprade.stages     your best score for each stage
  esprade_jpn.dat, esprade_jpn.eeprom, esprade_jpn.hiscore, esprade_jpn.stages
                     the same for the Japanese version
  esprade.achievements  the achievements earned, with their dates
  esprade.stats      your statistics
  esprade.log        the program's messages (and esprade_previous.log, the last
                     run's): if the game ever closes by itself, this says why, so
                     it helps to send it with a report (with any
                     esprade_crash_*.inp file: the inputs that led there)
  replays\           your replays (.esreplay files: share them, or delete the
                     ones you don't want)
  *.old, update_old.txt   left by an update for a moment: the program's old
                     files, deleted when the game next starts

Keep these if you move the game to another folder or computer. Don't share
esprade.dat: it is the contents of the ROM set.

esprade.eeprom is in MAME's format: to bring your settings over from MAME,
copy MAME's nvram\esprade\eeprom beside the program as esprade.eeprom (and
the other way round).

If the game's folder can't be written to (installed somewhere read-only), it
keeps them in your own folder instead: ~/.local/share/ESPRaDe/ on Linux,
%APPDATA%\ESPRaDe\ on Windows.


LICENSES
--------
See the licenses folder: this program's notices, and SDL2's license.
ESP Ra.De. is (c) 1998 Cave / Atlus. This is an unofficial fan project, not
connected with or endorsed by them.
