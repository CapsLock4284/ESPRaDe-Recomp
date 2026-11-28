/**
 *    Name:        game_memory.h
 *    Description: ESP Ra.De.'s memory as the port reads it: the places, and small readers of them
 *    Version:     0.1.0 (draft)
 *    Created:     28-11-2026
 *
 *    license:BSD-3-Clause
 *    Found from the boot's code and the work RAM of the test runs (tests/slowdown_check's RAMLOG, the attract mode
 *    played and the INVINCIBLE run through both loops):
 *      $10240A  the game's mode (a word): 2 the attract mode, 4 the title (a credit in), $B the player select, 7
 *               playing, 8 the continue's count down and the game over; 0 the warning, the ending and the ranking
 *      $102409  $80 when no game is being played (the attract mode, the title), 0 in a game
 *      $10240C  the continue's state (a word: 1 counting down, 2 continued)    $10240D the players in the game
 *      $1025A6  the stage of the loop, 0-5 (6: the ending)    $102566 its map (the order of stages 2 and 3 differs
 *               between the loops)    $102564 how far into it
 *      $1011F0  the loop, 1 or 2 (a game started after the ending is the second loop's)
 *      $10125C / $10125E  the players' characters (0 Yusuke Sagami, 1 J-B 5th, 2 Irori Mimasaka): the player
 *               select's cursor, kept
 *      $1022E4 / $1022E8  the scores (BCD longs, as the game counts them: shown with a 0 after)    $1022EC the HIGH
 *      $10254F  player 1's lives (a byte, the one in play counted)
 *      $10270A / $10275A  the players' records (+$3E: the time without harm after a life, counted down from 239)
 *      $1023B0-$102403  the high score table (hiscore.h)
 */
#ifndef ESPRADE_GAME_MEMORY_H
#define ESPRADE_GAME_MEMORY_H

#include "cave/machine.h"

#include <stdbool.h>
#include <stdint.h>

#define GM_MODE         0x10240Au
#define GM_NO_GAME      0x102409u   /* (a byte: bit 7) */
#define GM_STAGE        0x1025A6u
#define GM_LOOP         0x1011F0u
#define GM_CHARACTER_1  0x10125Cu
#define GM_SCORE_1      0x1022E4u
#define GM_HIGH         0x1022ECu
#define GM_LIVES_1      0x10254Fu
#define GM_RECORD_1     0x10270Au
#define GM_RECORD_STEP  0x50u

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

/* the stage being played, 0-11 (loop * 6 + stage), or -1 (the ending, no game) */
static inline int gm_area(void)
{
	const unsigned stage = gm_word(GM_STAGE), loop = gm_word(GM_LOOP);

	return stage < 6u && loop >= 1u && loop <= 2u ? (int)((loop - 1u) * 6u + stage) : -1;
}

#endif
