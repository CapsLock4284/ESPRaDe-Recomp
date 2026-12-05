/**
 *    Name:        own_cheats.c
 *    Description: the port's own cheats for ESP Ra.De. (own_cheats.h)
 *    Version:     0.1.0
 *    Created:     18-11-2026
 *    Modified:    04-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's, made again for ESP Ra.De. from what the port knows of the game's memory (game_memory.h),
 *    each for a player in play (the game's mode 7 or 8), after every frame (cave/cheats.h's cheats_apply):
 *      $10270A / $10275A the espers' records: +0 bit 15 in play; +$3E (byte) the time without harm, counted down
 *        after a life (from 239), and set by the game for a while at other times (120 as the cubes reach their mark)
 *    Held at $80, as the checks' INVINCIBLE=1 (tests/slowdown_check, cref_timed: through the first loop and into the
 *    second, the same as the original on MAME's 68000 at every frame); a higher value of the game's own is left alone.
 */
#include "own_cheats.h"
#include "game_memory.h"

#include "cave/cheats.h"
#include "cave/machine.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define GUARD       0x3Eu       /* (in the record: $102748 for player 1) */
#define GUARD_HELD  0x80u

/* a game is on (playing, or the continue's count down) and the player's esper is in it */
static bool in_play(int player)
{
	const unsigned mode = gm_word(GM_MODE);

	return (mode == GM_MODE_PLAY || mode == GM_MODE_CONTINUE) && (gm_word(gm_record(player)) & 0x8000u) != 0;
}

/* the time without harm kept up: nothing hits the esper */
static void invincible(int player)
{
	uint8_t *const guard = cave_work_ram_byte(gm_record(player) + GUARD);

	if (in_play(player) && *guard < GUARD_HELD)
		*guard = GUARD_HELD;
}

static void p1_invincible(void) { invincible(0); }
static void p2_invincible(void) { invincible(1); }

void own_cheats_add(void)
{
	cheats_add_own("P1 INVINCIBLE", "NOTHING CAN HIT PLAYER 1 (THE TIME WITHOUT HARM AFTER A LIFE KEPT UP).",
		p1_invincible);
	cheats_add_own("P2 INVINCIBLE", "NOTHING CAN HIT PLAYER 2 (THE TIME WITHOUT HARM AFTER A LIFE KEPT UP).",
		p2_invincible);
}
