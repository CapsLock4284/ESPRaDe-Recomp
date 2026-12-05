/**
 *    Name:        game_watch.h
 *    Description: the arcade game watched from its memory (game_memory.h) after each frame: what happened in that
 *                 frame (a stage cleared, a miss, the barrier put up, the cubes' mark reached, ...) and the game so
 *                 far, for the achievements and the statistics (achievements.h, stats.h)
 *    Version:     0.1.0 (draft)
 *    Created:     18-11-2026
 *    Modified:    05-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's, made again for ESP Ra.De. A game: from its player select to the mode's next other value than
 *    playing or the continue's count down. Player 1 is watched (player 2 for joining in: a stage cleared with both). A
 *    frame of slowdown is skipped (the game's memory is half way through its frame then): its events come with the
 *    next. The stages are counted in the order they are played ($1025A6, 0-5): which stage is which ($102566)
 *    depends on the character, its own first, so "STAGE 2" is the second stage played.
 */
#ifndef ESPRADE_GAME_WATCH_H
#define ESPRADE_GAME_WATCH_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
	/* this frame's events */
	bool begun;                 /* a game's player select */
	bool ended;                 /* the game over (its last count down run out), or its end after the last stage */
	int cleared;                /* the stage cleared (0-5), or -1; and its misses, barriers, both players in it */
	unsigned cleared_misses, cleared_barriers;
	bool cleared_two_players;
	bool died, extended, barrier_used, continued, powered_up;
	bool hidden_extend;         /* the extend was the hidden 1UP item's (not the score's) */
	unsigned mark_reached;      /* the cubes' mark the counter reached in this frame (200, 300 ...), or 0 */
	unsigned cubes_taken;       /* cubes picked up (the counter's rises, not its fall into the barrier) */
	/* the game so far */
	bool on;                    /* a game being played, from its player select */
	bool counts;                /* not a replay, a cheat or a save state, all through */
	bool playing;               /* the mode is play (not the select, nor a count down) */
	int stage;                  /* the stage being played (0-5, in the order played), or -1 */
	unsigned stage_misses, stage_barriers;    /* in it */
	bool stage_two_players;     /* both played in it */
	unsigned game_misses;       /* the game's misses */
	bool continued_ever;
	int character;              /* 0 Yusuke, 1 J-B 5th, 2 Irori */
	uint32_t score;             /* player 1's (as the game counts it: a tenth of what it shows) */
	unsigned best_multiplier;   /* the most it has been in this game (x1: 1) */
	unsigned shot_level, sub_level;    /* 0-4 (4: MAX) */
	uint32_t play_frames, life_frames;    /* frames of play, and since the last miss */
} game_watch_state;

extern game_watch_state game_watch;

/* After each frame of the game: 'counts' false while the game may not count */
void game_watch_frame(bool counts);

/* The board was reset: no game */
void game_watch_reset(void);

#endif
