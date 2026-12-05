/**
 *    Name:        game_watch.c
 *    Description: the arcade game watched from its memory (game_watch.h)
 *    Version:     0.1.0 (draft)
 *    Created:     18-11-2026
 *    Modified:    05-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's, made again for ESP Ra.De. (game_memory.h has the places). Seen over games played by the
 *    test player (05-12-2026): the last stage cleared, the stage goes to 6 (the ending, the all clear bonus added) and
 *    the mode to 0: the game is over then (ESP Ra.De. has one loop). A life lost: the lives go down while the
 *    esper's record is out of play ($0100), so a miss is counted whatever the record says. An extra life from the
 *    score moves the next extend's score on in the same frame ($10253A); the hidden 1UP item's (the 4th stage's on
 *    the test run) leaves it as it is.
 */
#include "game_watch.h"
#include "game_memory.h"

#include "cave/program.h"

#include <string.h>

game_watch_state game_watch;

static struct
{
	unsigned mode, lives, power, cubes, full;
	uint32_t next_extend;
	bool barrier_up, in_play;
} last;

void game_watch_reset(void)
{
	memset(&game_watch, 0, sizeof(game_watch));
	memset(&last, 0, sizeof(last));
	game_watch.stage = game_watch.cleared = -1;
}

static void stage_begin(int stage)
{
	game_watch.stage = stage;
	game_watch.stage_misses = game_watch.stage_barriers = 0;
	game_watch.stage_two_players = false;
}

static bool in_play(int player)
{
	return (gm_word(gm_record(player)) & 0x8000u) != 0;
}

void game_watch_frame(bool counts)
{
	game_watch_state *const g = &game_watch;
	unsigned mode;
	int area;

	g->begun = g->ended = g->died = g->extended = g->barrier_used = g->continued = g->powered_up = false;
	g->hidden_extend = false;
	g->cleared = -1;
	g->mark_reached = g->cubes_taken = 0;
	if (program_frame_lagged())
		return;    /* (the game's memory half way through its frame: looked at next) */
	mode = gm_word(GM_MODE);
	area = gm_area();
	if (mode == GM_MODE_SELECT && last.mode != GM_MODE_SELECT)
	{
		/* a game begins: its player select */
		memset(g, 0, sizeof(*g));
		g->on = g->begun = true;
		g->counts = true;
		g->stage = g->cleared = -1;
		g->best_multiplier = 1u;
		last.lives = 0;
		last.in_play = false;
	}
	if (!counts)
		g->counts = false;
	if (g->on && mode != GM_MODE_SELECT && mode != GM_MODE_PLAY && mode != GM_MODE_CONTINUE)
	{
		g->on = false;
		g->ended = last.mode == GM_MODE_PLAY || last.mode == GM_MODE_CONTINUE;
	}
	if (!g->on)
	{
		last.mode = mode;
		return;
	}
	if (last.mode == GM_MODE_CONTINUE && mode == GM_MODE_PLAY)
		g->continued = g->continued_ever = true;
	g->playing = mode == GM_MODE_PLAY;

	/* the stage: cleared as it moves on from it during play (to the next, or to the ending) */
	if (area != g->stage)
	{
		if (g->stage >= 0 && last.mode == GM_MODE_PLAY && (area == g->stage + 1 || area == -1))
		{
			g->cleared = g->stage;
			g->cleared_misses = g->stage_misses;
			g->cleared_barriers = g->stage_barriers;
			g->cleared_two_players = g->stage_two_players;
		}
		if (area >= 0)
			stage_begin(area);
		else
			g->stage = -1;
	}
	if (mode == GM_MODE_PLAY)
	{
		const uint32_t record = gm_record(0);
		const unsigned lives = gm_word(GM_LIVES_WORD_1);
		const unsigned shot = gm_word(record + GM_SHOT_LEVEL), sub = gm_word(record + GM_SUB_LEVEL);
		const unsigned cubes = gm_word(GM_CUBES_1), full = gm_word(GM_CUBES_FULL_1);
		const bool barrier_up = gm_byte(record + GM_BARRIER_UP) != 0u;
		const bool flying = in_play(0);
		const uint32_t next_extend = (uint32_t)gm_word(GM_EXTEND_1) << 16 | gm_word(GM_EXTEND_1 + 2u);

		if (last.mode == GM_MODE_PLAY)
		{
			if (lives < last.lives)
			{
				g->died = true;
				g->stage_misses++;
				g->game_misses++;
				g->life_frames = 0;
			}
			else if (lives == last.lives + 1u && flying && last.in_play)
			{
				g->extended = true;    /* (one more life in play: an extend; a continue comes from the count) */
				g->hidden_extend = next_extend == last.next_extend;
			}
			if (barrier_up && !last.barrier_up && flying)
			{
				g->barrier_used = true;
				g->stage_barriers++;
			}
			if (shot + sub > last.power && lives == last.lives)
				g->powered_up = true;
			/* (the counter rises a cube at a time as they are picked up; it falls into the barrier, a life lost takes
			   a quarter: neither counted) */
			if (cubes > last.cubes && !full && last.in_play)
				g->cubes_taken = cubes - last.cubes;
			if (full && !last.full && last.in_play)
				g->mark_reached = full;    /* (the counter's mark, as the game copies it there) */
		}
		{
			const unsigned now = gm_word(GM_MULT_TIME_1) ? gm_word(GM_MULT_1) + 1u : 1u;

			if (now > g->best_multiplier && now <= 16u)
				g->best_multiplier = now;
		}
		last.next_extend = next_extend;
		last.lives = lives;
		last.power = shot + sub;
		last.cubes = cubes;
		last.full = full;
		last.barrier_up = barrier_up;
		last.in_play = flying;
		g->play_frames++;
		g->life_frames++;
		if (in_play(1) && flying)
			g->stage_two_players = true;
		g->character = (int)(gm_word(GM_CHARACTER_1) % 3u);
		g->score = gm_bcd(GM_SCORE_1);
		g->shot_level = shot > GM_POWER_MOST ? GM_POWER_MOST : shot;
		g->sub_level = sub > GM_POWER_MOST ? GM_POWER_MOST : sub;
	}
	last.mode = mode;
}
