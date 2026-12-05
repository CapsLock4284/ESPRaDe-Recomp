/**
 *    Name:        game_memory.h
 *    Description: ESP Ra.De.'s memory as the port reads it: the places, and small readers of them
 *    Version:     0.1.0 (draft)
 *    Created:     28-11-2026
 *    Modified:    04-12-2026
 *
 *    license:BSD-3-Clause
 *    Found from the boot's code and the work RAM of the test runs (tests/slowdown_check's RAMLOG, the attract mode
 *    played and the INVINCIBLE run through both loops):
 *      $10240A  the game's mode (a word): 2 the attract mode, 4 the title (a credit in), $B the player select, 7
 *               playing, 8 the continue's count down and the game over; 0 the warning, the ending and the ranking
 *      $102409  $80 when no game is being played (the attract mode, the title), 0 in a game
 *      $10240C  the continue's state (a word: 1 counting down, 2 continued)    $10240D the players in the game
 *      $1025A6  the stage, 0-5 in the order played (6: the ending, after the last)    $102566 which stage it is (its
 *               own number, 0-5: the first played is the character's own, from $10125C as the game begins, and the
 *               order of the first three differs with it)    $102564 how far into it
 *      $1011F0  the games begun since the board was switched on (one more at each player select's end: 05-12-2026,
 *               a game over and a new game raise it as the ending does; ESP Ra.De. has one loop, no second)
 *      $10125C / $10125E  the players' characters (0 Yusuke Sagami, 1 J-B 5th, 2 Irori Mimasaka): the player
 *               select's cursor, kept
 *      $1022E4 / $1022E8  the scores (BCD longs, as the game counts them: shown with a 0 after)    $1022EC the HIGH
 *      $10254F  player 1's lives (a byte, the one in play counted)
 *      $10270A / $10275A  the players' records (+$3E: the time without harm after a life, counted down from 239)
 *      $1023B0-$102403  the high score table (hiscore.h)
 *    And for the side panels (04-12-2026: from the program, src/, checked against the test player's games and the
 *    HUD in their pictures), player 1's (player 2's beside it, as the record's +$50, or the next word):
 *      the record's +$1E / +$1F  the power-ups taken toward the next level of the shot and of the sub weapon
 *               (the power-up taken: src/game_11.c); +$20 / +$22 (words) their levels, 0-4; the power-ups each level
 *               takes: a byte a level in the program's tables at the longs $4AB28 / $4AB34 (by the character: 15
 *               each in the set as dumped)
 *      the record's +$46 (a word)  the barrier's energy, 0-4000 ($FA0 full: the cyan gauge on the HUD's foot);
 *               +$3F not 0 while the barrier is up (C); +$48 the most bubbles the B shot leaves on an enemy (7 at the
 *               start: the multiplier's most is one more)
 *      $1026F8 / $1026FA  the cubes counter (the HUD's box: one a cube taken)    $102704 / $102706 the counter's
 *               mark, 200 at a game's start: reached, $1038AE / $1038B0 is set to it and the cubes go into the
 *               barrier, one a frame while it is not full (the mark 100 more as that begins), until it is 0 again;
 *               a life lost takes a quarter of the counter
 *      $1026FC / $102700  the multiplier's time left, frames (71 at least as an enemy dies with bubbles on it, more
 *               for more bubbles; 3 or 5 more for each cube taken)    $1026FE / $102702 the bubbles on the enemy
 *               that set it: the score is multiplied by one more (seen: 5 bubbles, 3,000 for a 500 enemy)
 *      $10253A / $10253E  the score of the next extra life (BCD as the score: 4,000,000 then 8,000,000 on the
 *               default DIP switches; $FFFF none left)
 *      $10254E / $102550  the lives (words)    $102552 / $102554 the lives bonus count: the all clear bonus (the
 *               ending: src/game_00.c) is 1,000,000 a life, 500,000 a count of this, 1,000 for each 4 of the
 *               barrier's energy (1,000,000 for a full one) and 3,000 a cube on the counter
 *      $106E5C  the enemies' bullets' records, $40 each: +0 bit 15 in play (func at src/game_01.c's 5071 tests 201
 *               of them, 301 while $10DC7A is set)
 */
#ifndef ESPRADE_GAME_MEMORY_H
#define ESPRADE_GAME_MEMORY_H

#include "cave/machine.h"

#include <stdbool.h>
#include <stdint.h>

#define GM_MODE         0x10240Au
#define GM_NO_GAME      0x102409u   /* (a byte: bit 7) */
#define GM_STAGE        0x1025A6u
#define GM_GAMES        0x1011F0u   /* (the games begun: not a loop) */
#define GM_STAGE_MAP    0x102566u
#define GM_CHARACTER_1  0x10125Cu
#define GM_SCORE_1      0x1022E4u
#define GM_HIGH         0x1022ECu
#define GM_LIVES_1      0x10254Fu
#define GM_RECORD_1     0x10270Au
#define GM_RECORD_STEP  0x50u

/* in a player's record */
#define GM_SHOT_ITEMS   0x1Eu       /* (bytes: the shot's, then the sub weapon's) */
#define GM_SHOT_LEVEL   0x20u       /* (words, 0-4) */
#define GM_SUB_LEVEL    0x22u
#define GM_BARRIER_UP   0x3Fu
#define GM_BARRIER      0x46u
#define GM_BUBBLES_MOST 0x48u
#define GM_BARRIER_FULL 4000u
#define GM_POWER_MOST   4u
#define GM_SHOT_TABLE   0x4AB28u    /* (the program's: longs by the character, to a byte a level) */
#define GM_SUB_TABLE    0x4AB34u

/* player 1's; player 2's the next word */
#define GM_CUBES_1      0x1026F8u
#define GM_CUBES_MARK_1 0x102704u
#define GM_CUBES_FULL_1 0x1038AEu
#define GM_MULT_TIME_1  0x1026FCu   /* (player 2's: $102700, the next long) */
#define GM_MULT_1       0x1026FEu
#define GM_EXTEND_1     0x10253Au   /* (a long; player 2's the next) */
#define GM_LIVES_WORD_1 0x10254Eu
#define GM_BONUS_LIVES_1 0x102552u
#define GM_BULLETS      0x106E5Cu
#define GM_BULLET_STEP  0x40u
#define GM_BULLETS_MORE 0x10DC7Au   /* (set: 301 of them tested, else 201) */

enum { GM_MODE_ATTRACT = 2, GM_MODE_TITLE = 4, GM_MODE_SELECT = 0xB, GM_MODE_PLAY = 7, GM_MODE_CONTINUE = 8 };

static inline unsigned gm_byte(uint32_t address)
{
	return *cave_work_ram_byte(address);
}

static inline unsigned gm_word(uint32_t address)
{
	return gm_byte(address) << 8 | gm_byte(address + 1u);
}

static inline uint32_t gm_bcd(uint32_t address)
{
	uint32_t value = 0;

	for (uint32_t at = 0; at < 4u; at++)
	{
		const unsigned bcd = gm_byte(address + at);

		value = value * 100u + (bcd >> 4) * 10u + (bcd & 15u);
	}
	return value;
}

static inline uint32_t gm_record(int player)
{
	return GM_RECORD_1 + GM_RECORD_STEP * (uint32_t)player;
}

/* the stage being played, 0-5 in the order played, or -1 (the ending). (It was loop * 6 + stage, with $1011F0
   taken for a loop: the third game since the board was switched on had no stage then; 05-12-2026) */
static inline int gm_area(void)
{
	const unsigned stage = gm_word(GM_STAGE);

	return stage < 6u ? (int)stage : -1;
}

#endif
