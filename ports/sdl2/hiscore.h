/**
 *    Name:        hiscore.h
 *    Description: the high score table kept in a file (esprade.hiscore beside the program), as MAME's high score
 *                 plugin does: the arcade board keeps only its settings (the EEPROM), and its table goes back to
 *                 the defaults each time it is switched on
 *    Version:     0.1.0 (draft)
 *    Created:     17-11-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's hiscore.c, with ESP Ra.De.'s table. The table, in the game's memory ($1023B0-$102403, set
 *    up once at boot, in 0421D4, the system task's first run):
 *      $1023B0  the five scores (BCD longs, #1 first: 300000 ... 100000 by default, shown with a 0 after)
 *      $1023C4  the five names (3 words each: the font's tiles)
 *      $1023E2  $1023EC  $1023F6  five words each for the five: the ranking's other columns (the stage reached and
 *               the player's character); $102402 a word the boot sets with them
 *      $1022EC  the HIGH the game shows: #1's score, until a player's goes over it
 *    (found from the boot's code and the work RAM of the test runs: tests/slowdown_check RAMLOG)
 *    The file's table is put back over the defaults as soon as the game has set them up (after its boot, and
 *    after each reset); then the table is saved whenever the game changes it. Nothing else is touched.
 */
#ifndef ESPRADE_HISCORE_H
#define ESPRADE_HISCORE_H

#include <stdbool.h>

/* The file ('path', or NULL: esprade.hiscore beside the program), read now: NULL, or what was wrong with it (a
   file that is not there is no problem: the game keeps its defaults until there is one) */
const char *hiscore_open(const char *path);

/* The board was reset: its table is set up again (to put the file's back over) */
void hiscore_reset(void);

/* A save state was gone back to (cave/program.h): the file's table put back over the game's (its scores stay the
   file's), and kept as it is */
void hiscore_state_loaded(void);

/* A game that went back to a save state, or had a cheat on, is over: the file's table put back, and its HIGH (#1's
   score: none of that game's) */
void hiscore_game_not_kept(void);

/* After each of the game's frames. 'enabled': the table is put back and saved ([game] save_high_scores); 'saving':
   changes may go into the file (not in a game that had a cheat on or went back to a save state) */
void hiscore_frame(bool enabled, bool saving);

/* The file's table as the game's bytes (HISCORE_TABLE_SIZE), or NULL with no file: what goes back after a boot */
#define HISCORE_TABLE_SIZE 84
const unsigned char *hiscore_table(void);

/* The table to put back, given (tests/replay_crash: a run's inputs played again), not from a file; nothing saved */
void hiscore_use_table(const unsigned char *table);

/* No game is being played (the attract mode, the title: the byte at $102409 is $80 then, 0 in a game), or a new one
   is beginning (the player select, $10240A = $B: a game can start from the ranking after a game over, without the
   attract mode between) */
bool hiscore_between_games(void);

#endif
