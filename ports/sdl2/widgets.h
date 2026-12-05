/**
 *    Name:        widgets.h
 *    Description: the side panels: what the game is doing, from its memory, beside the picture on a wide screen. Left:
 *                 the esper (the character, the shot's and the power shot's power, the barrier's energy, the B
 *                 shot's most bubbles), the cubes counter against its mark, the score multiplier and its time,
 *                 and the board's speed (the game's frames a second, the slowdown, the bullets), the controls under
 *                 it. Right: the score chasing the high score table (#5 first, then #4 ... #1), the next extra life,
 *                 the all clear bonus as it stands, a graph of the run, the last points scored, and the
 *                 stages one under the other, each one's score against the best ever for it (+ or -)
 *    Version:     0.1.0 (draft)
 *    Created:     18-11-2026
 *    Modified:    04-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's side panels (ports/sdl2/widgets.c), made again for ESP Ra.De. (the design agreed with the
 *    owner, 04-12-2026: ESPER for the ship, CUBES for the rank, MULTIPLIER for the chain; no bees), and as wide as the
 *    screen leaves room for (main.c works the width out: WIDGET_W at least). What they read is in game_memory.h.
 *    The game is not touched: the panels only read. The stages' best scores are kept in esprade.stages beside the
 *    program, from clean games only (no cheat, no save state, the slowdown on).
 */
#ifndef ESPRADE_WIDGETS_H
#define ESPRADE_WIDGETS_H

#include <stdbool.h>
#include <stdint.h>

#define WIDGET_W        120     /* a panel's least width, in the game's pixels: drawn at the picture's scale */
#define WIDGET_MAX_W    256     /* and its most (a very wide screen keeps some black at its sides) */
#define WIDGET_H        320
#define WIDGET_GAP      8       /* between the picture and a panel */

/* The stages' best scores from 'path' (or NULL: esprade.stages beside the program); a file that is not there is no
   problem. NULL, or what was wrong with it */
const char *widgets_open(const char *path);

/* After each of the board's frames (not the look-ahead's): 'clean' the game counts (no cheat, no save state, the
   slowdown on): only then are the stages' best scores kept */
void widgets_frame(bool clean);

/* Forgets the run (the board was reset) */
void widgets_reset(void);

/* A game begins where the game is now, its player select unseen (a game came there unseen) */
void widgets_game_begun(void);

/* A place put back (a save state with no panels kept): the run's panels begin again from it */
void widgets_retried(void);

/* The panels' own account of the game where it is now (the stage's measures, the score graph, the last points
   scored), kept with a save state and put back when it is loaded (as DoDonPachi Recomp's, its issue #9); the
   session's counts go on as they are. NULL: no memory */
typedef struct widgets_saved widgets_saved;
widgets_saved *widgets_save(void);
void widgets_load(const widgets_saved *saved);
void widgets_saved_free(widgets_saved *saved);

/* An achievement earned (achievements.h): "ACHIEVEMENT UNLOCKED" and its name over the right panel's top (never over
   the game) for 4 seconds; busy while one is shown, so the next waits ('more': waiting after it, "+2 MORE") */
void widgets_toast(const char *name, int more);
bool widgets_toast_busy(void);

/* The FPS meter (main.c, F9: its second's figures), shown on the right panel (over the score's graph) while the
   panels are shown, so it never covers the game: 'on' false, not shown */
typedef struct
{
	bool on;
	double game, board, windows;    /* frames a second: the game's own, the board's, the pictures shown */
	unsigned late;                  /* frames the PC came to late */
	double work, work_most;         /* a frame's work and picture, ms: on average, at most */
} widgets_meter;

void widgets_set_meter(const widgets_meter *meter);

/* A panel ('width' as widgets_draw's) of the menu's help instead of the game's: the chosen entry's name and what it
   does, in lines that fit */
void widgets_draw_help(uint32_t *pixels, int width, const char *title, const char *text);

/* Both panels, 'width' x WIDGET_H each (WIDGET_W to WIDGET_MAX_W), upright as the player sees them; a row is 'width'
   pixels */
void widgets_draw(uint32_t *left, uint32_t *right, int width);

/* ---- what the gadget panels show (gadgets.h): the panels' run, read as it is now ---- */

#define WIDGET_HISTORY 288      /* the bullets graph's frames: 5 seconds */
#define WIDGET_GRAPH_POINTS 512 /* the score graph's points (widgets.c's POINTS) */
#define WIDGET_GRAPH_MARKS  32
#define WIDGET_MULT_TIME 120    /* the multiplier's time shown as a full bar (frames: about the most it gets) */

enum { WIDGET_STAGE_TODO, WIDGET_STAGE_LIVE, WIDGET_STAGE_DONE };
enum { WIDGET_CUBES_COUNTING, WIDGET_CUBES_TO_BARRIER, WIDGET_CUBES_FULL };

typedef struct
{
	bool on;                    /* a game seen from its start (the last one's, through the attract mode) */
	bool showing;               /* a game being played now */
	int player;                 /* the one followed: 0, or 1 playing alone */
	/* the esper */
	int character;              /* 0 Yusuke, 1 J-B 5th, 2 Irori */
	unsigned shot_level, shot_items, shot_needed;   /* the level 0-4 (4 MAX), the power-ups toward the next of it */
	unsigned sub_level, sub_items, sub_needed;
	unsigned barrier;           /* 0-4000 (GM_BARRIER_FULL) */
	bool barrier_up;
	unsigned bubbles_most;      /* the B shot's most bubbles on an enemy: the multiplier's most is one more */
	/* the cubes */
	unsigned cubes, cubes_mark;
	int cubes_state;            /* WIDGET_CUBES_*: counting to the mark, going into the barrier, the barrier full */
	/* the score multiplier: 0 none (x1), else x(multiplier + 1) for its time left (frames) */
	unsigned multiplier, multiplier_time;
	/* the last points scored (as the game counts them: shown with a 0 after), the multiplier then (x1: 1) */
	bool gained;
	uint32_t last_gain;
	unsigned last_gain_times;
	/* the board */
	double game_rate, board_rate;
	unsigned slowdown_now;      /* percent, over the last second */
	int bullets_now, history_count;
	uint8_t bullets[WIDGET_HISTORY];    /* oldest first */
	bool lagged[WIDGET_HISTORY];
	unsigned stage_lagged, stage_frames, game_lagged, game_frames;
	/* the score (as the game counts it, as the others: shown with a 0 after) and what it chases */
	uint32_t score;
	int chasing;                /* the high score table's place, 0 (#1) ... 4 (#5), or -1 all passed */
	uint32_t chase;
	uint32_t next_extend;       /* the score of the next extra life, or 0: none left */
	uint32_t clear_bonus;       /* the all clear bonus were the game cleared now (as the game counts it) */
	/* the score graph (the gadgets' SCORE GRAPH): the score through the game, oldest first (as the game counts it),
	   where each stage began, and the high score table as the game began, with where each place was passed */
	uint32_t table[5];
	int passed_at[5];           /* -1: not passed */
	int graph_count;
	uint32_t graph[WIDGET_GRAPH_POINTS];
	int marks[WIDGET_GRAPH_MARKS], mark_count;
	/* the stages */
	int loop_shown;             /* 0: ESP Ra.De. has one loop (kept for the stages' places) */
	struct
	{
		int state;              /* WIDGET_STAGE_* */
		uint32_t made;          /* its score (as the game counts it: no last digit) so far or in all */
		uint32_t best;          /* the best before it, or 0 */
		bool counts, new_best;  /* it counts for a best (clean, no continue); it beat it */
	} stages[6];
	/* the controls as the board was given them (1 held) */
	uint16_t held;
	/* an achievement's box ("" none), its frames left, the ones waiting after it */
	char toast[32];
	int toast_frames, toast_more;
	widgets_meter meter;
} widgets_view;

void widgets_view_now(widgets_view *out);

#endif
