/**
 *    Name:        widgets.c
 *    Description: the side panels (widgets.h)
 *    Version:     0.1.0 (draft)
 *    Created:     18-11-2026
 *    Modified:    04-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's, made again for ESP Ra.De. The font is the port's own (font5x7.h, as the menu's: ESP Ra.De.
 *    has no layer of ASCII tiles), here also twice as large. Every panel is laid out for any width from WIDGET_W to
 *    WIDGET_MAX_W: text against the panel's sides or centred, bars and the graph as wide as it is.
 *    The stages' file: "ESSTGB01", then 12 scores (little-endian longs, as the game counts the score: without its last
 *    digit), the 6 stages in the order played, then 6 more no longer used (0.1.x's "second loop", kept: each folded
 *    into its stage as the file is read, the better of the two); 0 none yet.
 */
#include "widgets.h"
#include "file_save.h"
#include "font5x7.h"
#include "game_memory.h"
#include "paths.h"

#include "cave/board.h"
#include "cave/machine.h"
#include "cave/program.h"
#include "cave/rom_set.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BACKGROUND  0x0A0A14u
#define HEADER      0x14142Au
#define FRAME       0x2A2A44u
#define GOLD        0xFFC83Cu
#define WHITE       0xF0F0F0u
#define GREY        0x8C8C9Cu
#define DIM         0x40404Cu
#define ORANGE      0xFF7A1Eu
#define CYAN        0x6CD8FFu
#define GREEN       0x5CE05Cu
#define YELLOW      0xFFE040u
#define RED         0xFF4040u
#define MAGENTA     0xFF5CE0u
#define TEAL        0x2FD3C7u
#define FILL        0x2E4A82u   /* the graph's area under the score */
#define EXTEND_COLOUR 0xC8FFC8u /* (pale: the places' colours are the graph's other lines) */

/* the high score table's places as the graph marks them: #1 ... #5 */
static const uint32_t rank_colours[5] = { GOLD, MAGENTA, ORANGE, GREEN, CYAN };

#define STAGES      6           /* in the game, in the order played */
#define AREAS       12          /* (the file's: 6 more, from when a second game since the switch-on was taken for a
                                   second loop; folded into the first 6 as it is read) */

static bool attract_seen;      /* the attract mode, the title or the player select seen since the reset: before it,
                                   the game's memory is still being set up (its warning) */

/* a game being played: from the player select to its last game over (its continues' count downs in it) */
static bool in_game(void)
{
	const unsigned mode = gm_word(GM_MODE);

	return attract_seen && (mode == GM_MODE_PLAY || mode == GM_MODE_CONTINUE);
}

static uint32_t score_of(int player)
{
	return gm_bcd(GM_SCORE_1 + 4u * (unsigned)player);
}

static bool player_in(int player)
{
	return (gm_word(gm_record(player)) & 0x8000u) || score_of(player) != 0;
}

/* the player the panels follow: player 1, or player 2 playing alone */
static int followed(void)
{
	return !player_in(0) && player_in(1) ? 1 : 0;
}

/* ---- the board's speed: its frames, and those of slowdown (the game's frame not done in time) ---- */

#define SECOND_FRAMES 58        /* the board's frames in about a second (57.55 a second) */

static struct
{
	bool lagged[SECOND_FRAMES];
	int at, filled, lagged_now;
	unsigned stage_frames, stage_lagged, game_frames, game_lagged;
} speed;

static void speed_frame(bool lagged, bool counting)
{
	if (speed.filled == SECOND_FRAMES)
		speed.lagged_now -= speed.lagged[speed.at];
	else
		speed.filled++;
	speed.lagged[speed.at] = lagged;
	speed.lagged_now += lagged;
	speed.at = (speed.at + 1) % SECOND_FRAMES;
	if (counting)
	{
		speed.stage_frames++;
		speed.stage_lagged += lagged;
		speed.game_frames++;
		speed.game_lagged += lagged;
	}
}

/* ---- the enemies' bullets on screen, and the last seconds of them with the slowdown ---- */

#define HISTORY       WIDGET_HISTORY    /* the board's frames the graph shows: 5 seconds */

static struct
{
	uint8_t bullets[HISTORY];
	bool lagged[HISTORY];
	int at, filled, now;
} history;

static int bullets_now(void)
{
	const uint32_t slots = gm_byte(GM_BULLETS_MORE) ? 301u : 201u;
	int count = 0;

	for (uint32_t slot = 0; slot < slots; slot++)
		if (gm_byte(GM_BULLETS + slot * GM_BULLET_STEP) & 0x80u)
			count++;
	return count > 255 ? 255 : count;
}

/* a board frame: its bullets (a frame of slowdown: the last count, the game's memory being half way through its
   frame) and whether it was slowed */
static void history_frame(bool lagged)
{
	if (!lagged)
		history.now = bullets_now();
	history.bullets[history.at] = (uint8_t)history.now;
	history.lagged[history.at] = lagged;
	history.at = (history.at + 1) % HISTORY;
	if (history.filled < HISTORY)
		history.filled++;
}

/* ---- the stages' best scores (the file) ---- */

static const char stages_magic[8] = { 'E', 'S', 'S', 'T', 'G', 'B', '0', '1' };
static char stages_path[1024];
static uint32_t best[AREAS];

const char *widgets_open(const char *path)
{
	FILE *file;
	uint8_t data[sizeof(stages_magic) + 4 * AREAS];

	memset(best, 0, sizeof(best));
	if (path)
		snprintf(stages_path, sizeof(stages_path), "%s", path);
	else
		snprintf(stages_path, sizeof(stages_path), "%sesprade.stages", paths_folder());
	if (!(file = fopen(stages_path, "rb")))
		return NULL;
	if (fread(data, 1, sizeof(data), file) != sizeof(data) || memcmp(data, stages_magic, sizeof(stages_magic)))
	{
		fclose(file);
		return "not an ESP Ra.De. stage scores file: started again (and saved over it)";
	}
	fclose(file);
	for (int area = 0; area < AREAS; area++)
	{
		const uint8_t *const at = data + sizeof(stages_magic) + 4 * area;

		best[area] = (uint32_t)at[0] | (uint32_t)at[1] << 8 | (uint32_t)at[2] << 16 | (uint32_t)at[3] << 24;
	}
	for (int area = 0; area < STAGES; area++)
	{
		/* (a "second loop" stage of 0.1.x's: the same stage, in another game) */
		if (best[area + STAGES] > best[area])
			best[area] = best[area + STAGES];
		best[area + STAGES] = 0;
	}
	return NULL;
}

static void stages_save(void)
{
	uint8_t data[sizeof(stages_magic) + 4 * AREAS];

	memcpy(data, stages_magic, sizeof(stages_magic));
	for (int area = 0; area < AREAS; area++)
	{
		uint8_t *const at = data + sizeof(stages_magic) + 4 * area;

		at[0] = (uint8_t)best[area];
		at[1] = (uint8_t)(best[area] >> 8);
		at[2] = (uint8_t)(best[area] >> 16);
		at[3] = (uint8_t)(best[area] >> 24);
	}
	file_save(stages_path, data, sizeof(data));    /* (by file_save's helper: the frame doesn't wait for the disk) */
}

/* ---- the run: the stage being played, the graph, the high scores chased ---- */

#define POINTS  WIDGET_GRAPH_POINTS    /* the graph's points kept (two become one when it is full) */
#define MARKS   WIDGET_GRAPH_MARKS

static struct
{
	bool on;                    /* a game seen from its start (the panels show the last one through the attract) */
	int player;
	/* the stage */
	int area;                   /* -1: none */
	uint32_t stage_start;       /* the score as it began */
	bool stage_counts;          /* clean all through, from its start, no continue */
	/* each stage finished in this game: its score, the best before it, whether it counted (and was a new best) */
	bool done[AREAS], counted[AREAS], new_best[AREAS];
	uint32_t made[AREAS], best_before[AREAS];
	/* the graph */
	uint32_t table[5];          /* the high score table as the game began */
	int chasing;                /* the place chased: 4 (#5) ... 0 (#1), -1 all passed */
	uint32_t points[POINTS];
	int count;
	unsigned interval, frames;  /* the game's frames a point, and those since the last */
	int passed_at[5];           /* the point where each place was passed (-1 not yet) */
	int stage_marks[MARKS], mark_count;
	uint32_t last_score_seen;
	/* the last points scored, and the multiplier then */
	bool gained;
	uint32_t last_gain;
	unsigned last_gain_times;
} run;

static bool was_in_game;

/* the multiplier now: 1 (none), or the bubbles of the enemy that set it and one more, while its time lasts */
static unsigned times_now(int player)
{
	const uint32_t at = 4u * (uint32_t)player;

	return gm_word(GM_MULT_TIME_1 + at) ? gm_word(GM_MULT_1 + at) + 1u : 1u;
}

static void gain_frame(int player, uint32_t score)
{
	if (score > run.last_score_seen && run.last_score_seen)
	{
		run.last_gain = score - run.last_score_seen;
		run.last_gain_times = times_now(player);
		run.gained = true;
	}
}

void widgets_game_begun(void)
{
	attract_seen = true;
	was_in_game = false;
}

void widgets_reset(void)
{
	memset(&run, 0, sizeof(run));
	run.area = -1;
	for (int place = 0; place < 5; place++)
		run.passed_at[place] = -1;
	memset(&speed, 0, sizeof(speed));
	attract_seen = was_in_game = false;
}

/* the run's panels from nothing, where the game is now */
static void run_fresh(void)
{
	memset(&run, 0, sizeof(run));
	run.area = -1;
	speed.stage_frames = speed.stage_lagged = speed.game_frames = speed.game_lagged = 0;
	run.on = true;
	run.player = followed();
	for (int place = 0; place < 5; place++)
	{
		/* (the high score table's scores: hiscore.h's, five BCD longs from $1023B0, #1 first) */
		run.table[place] = gm_bcd(0x1023B0u + 4u * (unsigned)place);
		run.passed_at[place] = -1;
	}
	run.chasing = 4;
	run.interval = 4;
}

void widgets_retried(void)
{
	if (was_in_game)
		run_fresh();
}

struct widgets_saved
{
	unsigned char run[sizeof(run)];
	unsigned stage_frames, stage_lagged, game_frames, game_lagged;
	bool attract_seen, was_in_game;
};

widgets_saved *widgets_save(void)
{
	widgets_saved *const saved = malloc(sizeof(*saved));

	if (saved)
	{
		memcpy(saved->run, &run, sizeof(run));
		saved->stage_frames = speed.stage_frames;
		saved->stage_lagged = speed.stage_lagged;
		saved->game_frames = speed.game_frames;
		saved->game_lagged = speed.game_lagged;
		saved->attract_seen = attract_seen;
		saved->was_in_game = was_in_game;
	}
	return saved;
}

void widgets_load(const widgets_saved *saved)
{
	if (!saved)
	{
		widgets_retried();    /* (none kept: the panels from where the game is now) */
		return;
	}
	memcpy(&run, saved->run, sizeof(run));
	speed.stage_frames = saved->stage_frames;
	speed.stage_lagged = saved->stage_lagged;
	speed.game_frames = saved->game_frames;
	speed.game_lagged = saved->game_lagged;
	attract_seen = saved->attract_seen;
	was_in_game = saved->was_in_game;    /* (a game saved in: not begun again) */
}

void widgets_saved_free(widgets_saved *saved)
{
	free(saved);
}

static void graph_point(uint32_t score)
{
	if (run.count == POINTS)
	{
		for (int at = 0; at < POINTS / 2; at++)
			run.points[at] = run.points[2 * at + 1];
		run.count = POINTS / 2;
		run.interval *= 2;
		for (int place = 0; place < 5; place++)
			if (run.passed_at[place] >= 0)
				run.passed_at[place] /= 2;
		for (int mark = 0; mark < run.mark_count; mark++)
			run.stage_marks[mark] /= 2;
	}
	run.points[run.count++] = score;
}

static void stage_begin(int area, uint32_t score, bool clean)
{
	run.area = area;
	run.stage_start = score;
	run.stage_counts = clean;
	speed.stage_frames = speed.stage_lagged = 0;
	if (run.count > 0 && run.mark_count < MARKS)
		run.stage_marks[run.mark_count++] = run.count;
}

static void stage_end(uint32_t score)
{
	const int area = run.area;
	const uint32_t made = score - run.stage_start;

	run.done[area] = true;
	run.made[area] = made;
	run.best_before[area] = best[area];
	run.counted[area] = run.stage_counts;
	run.new_best[area] = run.stage_counts && made > best[area];
	if (run.new_best[area])
	{
		best[area] = made;
		stages_save();
	}
}

/* ---- an achievement earned: a box over the right panel's top ---- */

#define TOAST_FRAMES 230    /* 4 seconds */

static char toast_name[32];
static int toast_frames, toast_more;

void widgets_toast(const char *name, int more)
{
	snprintf(toast_name, sizeof(toast_name), "%s", name);
	toast_frames = TOAST_FRAMES;
	toast_more = more;
}

bool widgets_toast_busy(void)
{
	return toast_frames > 0;
}

void widgets_frame(bool clean)
{
	if (toast_frames > 0)
		toast_frames--;
	const bool lagged = program_frame_lagged();

	if (!lagged && ((gm_byte(GM_NO_GAME) & 0x80u) || gm_word(GM_MODE) == GM_MODE_SELECT))
		attract_seen = true;
	if (!lagged && gm_word(GM_MODE) == GM_MODE_SELECT)
		was_in_game = false;    /* (the player select: a new game, its own run) */
	history_frame(lagged);
	if (!in_game())
	{
		/* (the last game's panels stay through the attract mode) */
		was_in_game = false;
		run.area = -1;
		speed_frame(lagged, false);
		return;
	}
	if (!was_in_game)
		run_fresh();    /* (a game begins) */
	was_in_game = true;
	speed_frame(lagged, true);
	if (lagged)
		return;    /* (the game's memory is half way through its frame: looked at again next) */
	{
		const int player = run.player = followed();
		const uint32_t score = score_of(player);
		const int area = gm_area();

		gain_frame(player, score);
		if (score < run.last_score_seen)
		{
			/* a continue (the score starts again from 0): this stage doesn't count, and is measured from here */
			run.stage_start = score;
			run.stage_counts = false;
		}
		run.last_score_seen = score;
		if (!clean)
			run.stage_counts = false;
		if (area != run.area)
		{
			if (run.area >= 0 && (area == run.area + 1 || area == -1))
				stage_end(score);    /* (finished: on to the next, or the ending) */
			if (area >= 0)
				stage_begin(area, score, clean);
			else
				run.area = -1;
		}
		while (run.chasing >= 0 && score > run.table[run.chasing])
			run.passed_at[run.chasing--] = run.count;
		if (++run.frames >= run.interval)
		{
			run.frames = 0;
			graph_point(score);
		}
	}
}

/* ---- what the game holds now, for both looks ---- */

static const char *const character_names[3] = { "YUSUKE", "J-B 5TH", "IRORI" };

/* the power-ups a level takes (the program's table, by the character), 15 when the program can't be read */
static unsigned items_needed(uint32_t table, unsigned character, unsigned level)
{
	const uint8_t *const program = rom_set.program;
	const uint32_t size = rom_set_region_size(CAVE_ROM_PROGRAM);
	uint32_t at;

	if (!program || table + 4u * character + 4u > size)
		return 15u;
	at = table + 4u * character;
	at = (uint32_t)program[at] << 24 | (uint32_t)program[at + 1u] << 16 | (uint32_t)program[at + 2u] << 8
		| program[at + 3u];
	return at + level < size && program[at + level] ? program[at + level] : 15u;
}

/* the all clear bonus as it would be now (as the game counts the score: src/game_00.c at the ending) */
static uint32_t clear_bonus(int player)
{
	const uint32_t two = 2u * (uint32_t)player;
	const unsigned lives = gm_word(GM_LIVES_WORD_1 + two), counts = gm_word(GM_BONUS_LIVES_1 + two);
	const unsigned barrier = gm_word(gm_record(player) + GM_BARRIER), cubes = gm_word(GM_CUBES_1 + two);

	return (uint32_t)lives * 100000u + (uint32_t)counts * 50000u + (uint32_t)(barrier >> 2) * 100u
		+ (uint32_t)cubes * 300u;
}

/* the score of the player's next extend, as the score is kept, or 0 when there are none left ($FFFF) */
static uint32_t next_extend(int player)
{
	const uint32_t at = GM_EXTEND_1 + 4u * (uint32_t)player;

	return gm_word(at) == 0xFFFFu || gm_word(at + 2u) == 0xFFFFu ? 0u : gm_bcd(at);
}

/* ---- drawing on a panel ---- */

typedef struct
{
	uint32_t *pixels;
	int w;
} panel;

static void dot(panel *p, int x, int y, uint32_t colour)
{
	if (x >= 0 && x < p->w && y >= 0 && y < WIDGET_H)
		p->pixels[y * p->w + x] = colour;
}

static void box(panel *p, int x0, int y0, int x1, int y1, uint32_t colour)
{
	for (int y = y0; y < y1; y++)
		for (int x = x0; x < x1; x++)
			dot(p, x, y, colour);
}

static void outline(panel *p, int x0, int y0, int x1, int y1, uint32_t colour)
{
	box(p, x0, y0, x1, y0 + 1, colour);
	box(p, x0, y1 - 1, x1, y1, colour);
	box(p, x0, y0, x0 + 1, y1, colour);
	box(p, x1 - 1, y0, x1, y1, colour);
}

static uint32_t shade(uint32_t colour, int percent)
{
	uint32_t r = (colour >> 16 & 255u) * (uint32_t)percent / 100u, g = (colour >> 8 & 255u) * (uint32_t)percent / 100u,
		b = (colour & 255u) * (uint32_t)percent / 100u;

	r = r > 255u ? 255u : r;
	g = g > 255u ? 255u : g;
	b = b > 255u ? 255u : b;
	return r << 16 | g << 8 | b;
}

/* a letter in an 8 x 8 cell ('size' times): the 5 x 7 font, shaded from light at its top to darker at its foot, with
   a dark outline (as the menu's) */
static void put_char(panel *p, int x, int y, char ch, uint32_t colour, int size)
{
	const glyph *const g = glyph_of(ch);

	if (!g)
		return;
	for (int pass = 0; pass < 2; pass++)    /* (the outline first, the letter over it) */
		for (int row = 0; row < 7; row++)
			for (int column = 0; column < 5; column++)
			{
				if (g->rows[row][column] != '#')
					continue;
				for (int oy = pass ? 0 : -1; oy <= (pass ? 0 : 1); oy++)
					for (int ox = pass ? 0 : -1; ox <= (pass ? 0 : 1); ox++)
					{
						const int px = 1 + column + ox, py = row + oy;

						if (px < 0 || px > 7 || py < 0 || py > 7)
							continue;
						box(p, x + px * size, y + py * size, x + (px + 1) * size, y + (py + 1) * size,
							pass ? shade(colour, 100 - row * 6) : 0x101018u);
					}
			}
}

static int text_width(const char *text, int size)
{
	return (int)strlen(text) * 8 * size;
}

static void put_text(panel *p, int x, int y, const char *text, uint32_t colour, int size)
{
	for (; *text; text++, x += 8 * size)
		put_char(p, x, y, *text, colour, size);
}

static void put_centre(panel *p, int y, const char *text, uint32_t colour, int size)
{
	put_text(p, (p->w - text_width(text, size)) / 2, y, text, colour, size);
}

static void put_right(panel *p, int y, const char *text, uint32_t colour, int size)
{
	put_text(p, p->w - 8 - text_width(text, size), y, text, colour, size);
}

static void line(panel *p, int x0, int y0, int x1, int y1, uint32_t colour)
{
	const int dx = x1 > x0 ? x1 - x0 : x0 - x1, dy = y1 > y0 ? y1 - y0 : y0 - y1;
	const int sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
	int error = dx - dy;

	for (;;)
	{
		dot(p, x0, y0, colour);
		if (x0 == x1 && y0 == y1)
			break;
		if (2 * error > -dy)
		{
			error -= dy;
			x0 += sx;
		}
		if (2 * error < dx)
		{
			error += dx;
			y0 += sy;
		}
	}
}

/* a score as the game shows it (its last digit, the continues, left as 0), with commas when they fit in 'room' */
static void score_text(char *out, size_t size, uint32_t value, int room)
{
	char digits[16], grouped[24];
	int length, at = 0;

	snprintf(digits, sizeof(digits), "%lu0", (unsigned long)value);
	if (value == 0)
		snprintf(digits, sizeof(digits), "0");
	length = (int)strlen(digits);
	for (int i = 0; i < length; i++)
	{
		grouped[at++] = digits[i];
		if ((length - 1 - i) % 3 == 0 && i < length - 1)
			grouped[at++] = ',';
	}
	grouped[at] = '\0';
	snprintf(out, size, "%s", text_width(grouped, 1) <= room ? grouped : digits);
}

static void frame_panel(panel *p, const char *title)
{
	box(p, 0, 0, p->w, WIDGET_H, BACKGROUND);
	outline(p, 0, 0, p->w, WIDGET_H, FRAME);
	box(p, 1, 1, p->w - 1, 15, HEADER);
	put_centre(p, 4, title, GOLD, 1);
}

static void section(panel *p, int y, const char *title)
{
	box(p, 8, y + 3, p->w - 8, y + 4, FRAME);
	box(p, (p->w - text_width(title, 1)) / 2 - 4, y, (p->w + text_width(title, 1)) / 2 + 4, y + 8, BACKGROUND);
	put_centre(p, y, title, GREY, 1);
}

/* 'count' cells across the panel, 'filled' of them lit */
static void pips(panel *p, int y, int height, int count, int filled, uint32_t colour, uint32_t last_colour)
{
	const int room = p->w - 16, gap = 3, cell = (room - gap * (count - 1)) / count;
	const int left = 8 + (room - (cell * count + gap * (count - 1))) / 2;

	for (int at = 0; at < count; at++)
	{
		const int x = left + at * (cell + gap);

		if (at < filled)
			box(p, x, y, x + cell, y + height, at == count - 1 ? last_colour : colour);
		else
			outline(p, x, y, x + cell, y + height, DIM);
	}
}

/* a bar across the panel, 'part' (0-1) of it filled */
static void meter_bar(panel *p, int y, int height, double part, uint32_t colour, bool showing)
{
	outline(p, 8, y, p->w - 8, y + height, showing ? GREY : DIM);
	if (showing && part > 0.0)
	{
		const int filled = (int)((double)(p->w - 18) * (part > 1.0 ? 1.0 : part) + 0.5);

		box(p, 9, y + 1, 9 + filled, y + height - 1, colour);
	}
}

/* ---- the left panel: the esper, the cubes, the multiplier, the board's speed, the controls ---- */

static void draw_power(panel *p, int y, const char *name, unsigned level, unsigned items, unsigned needed,
	bool showing)
{
	char text[16];

	if (level >= GM_POWER_MOST)
		snprintf(text, sizeof(text), "MAX");
	else
		snprintf(text, sizeof(text), "%u/%u LV%u", items, needed, level + 1u);
	if (8 + text_width(name, 1) + 8 + text_width(text, 1) > p->w - 8 && level < GM_POWER_MOST)
		snprintf(text, sizeof(text), "LV%u", level + 1u);    /* (narrow: the power-ups left out) */
	if (8 + text_width(name, 1) + 8 + text_width(text, 1) > p->w - 8 && !strcmp(name, "POWER SHOT"))
		name = "POWER";    /* (narrower still: the name's first word) */
	put_text(p, 8, y, name, showing ? WHITE : DIM, 1);
	put_right(p, y, showing ? text : "-", !showing ? DIM : level >= GM_POWER_MOST ? GOLD : WHITE, 1);
	pips(p, y + 9, 5, (int)GM_POWER_MOST + 1, showing ? (int)level + 1 : 0, ORANGE, GOLD);
}

static void draw_percent(panel *p, int y, const char *name, unsigned lagged, unsigned frames)
{
	char text[16];

	put_text(p, 8, y, name, GREY, 1);
	if (frames)
		snprintf(text, sizeof(text), "%u%%", (lagged * 100u + frames / 2u) / frames);
	else
		snprintf(text, sizeof(text), "-");
	put_right(p, y, text, WHITE, 1);
}

static void draw_input(panel *p, int top);

/* The last 5 seconds (the newest at the right): a bar for the bullets on screen, red where the board slowed down
   (gold where it didn't), against the most there were in that time (40 at least) */
#define HISTORY_HEIGHT 15

static void draw_history(panel *p, int top)
{
	const int columns = p->w - 18;
	int most = 40;

	outline(p, 8, top, p->w - 8, top + HISTORY_HEIGHT, FRAME);
	for (int age = 0; age < history.filled; age++)
	{
		const int value = history.bullets[(history.at - 1 - age + HISTORY) % HISTORY];

		if (value > most)
			most = value;
	}
	most = (most + 19) / 20 * 20;
	for (int column = 0; column < columns; column++)
	{
		/* (the frames this column stands for: the oldest at the left) */
		const int first = column * HISTORY / columns, last = (column + 1) * HISTORY / columns;
		int bullets = 0, height;
		bool lagged = false, seen = false;

		for (int frame = first; frame < last; frame++)
		{
			const int age = HISTORY - 1 - frame;

			if (age >= history.filled)
				continue;
			{
				const int at = (history.at - 1 - age + HISTORY) % HISTORY;

				seen = true;
				if (history.bullets[at] > bullets)
					bullets = history.bullets[at];
				lagged = lagged || history.lagged[at];
			}
		}
		if (!seen)
			continue;
		height = (bullets * (HISTORY_HEIGHT - 2) + most - 1) / most;
		if (lagged && height < 2)
			height = 2;    /* (a slowed frame shows, whatever its bullets) */
		box(p, 9 + column, top + HISTORY_HEIGHT - 1 - height, 10 + column, top + HISTORY_HEIGHT - 1,
			lagged ? RED : shade(GOLD, 70));
	}
}

static void draw_left(panel *p)
{
	static const uint32_t character_colours[3] = { CYAN, GREEN, MAGENTA };
	widgets_view v;
	char text[32];

	widgets_view_now(&v);
	frame_panel(p, v.player ? "2P ESPER" : "1P ESPER");
	/* the esper: the character, the B shot's most (the multiplier's), the power, the barrier */
	put_text(p, 8, 20, v.showing ? character_names[v.character] : "------",
		v.showing ? character_colours[v.character] : DIM, 1);
	snprintf(text, sizeof(text), "X%u", v.bubbles_most + 1u);
	put_right(p, 20, v.showing && v.bubbles_most ? text : "", GREY, 1);
	draw_power(p, 32, "SHOT", v.shot_level, v.shot_items, v.shot_needed, v.showing);
	draw_power(p, 50, "POWER SHOT", v.sub_level, v.sub_items, v.sub_needed, v.showing);
	put_text(p, 8, 68, "BARRIER", v.showing ? WHITE : DIM, 1);
	snprintf(text, sizeof(text), "%u%%", (v.barrier * 100u + GM_BARRIER_FULL / 2u) / GM_BARRIER_FULL);
	put_right(p, 68, v.showing ? (v.barrier_up ? "UP" : text) : "-",
		!v.showing ? DIM : v.barrier_up ? GOLD : v.barrier >= GM_BARRIER_FULL ? GOLD : WHITE, 1);
	meter_bar(p, 78, 7, (double)v.barrier / GM_BARRIER_FULL, v.barrier_up ? WHITE : TEAL, v.showing);

	/* the cubes: the counter against its mark, and what it is doing */
	section(p, 90, "CUBES");
	put_text(p, 8, 101, "COUNT", v.showing ? GREY : DIM, 1);
	snprintf(text, sizeof(text), "%u/%u", v.cubes, v.cubes_mark);
	put_right(p, 101, v.showing ? text : "-", v.showing ? WHITE : DIM, 1);
	meter_bar(p, 111, 7, v.cubes_mark ? (double)v.cubes / v.cubes_mark : 0.0,
		v.cubes_state == WIDGET_CUBES_COUNTING ? YELLOW : TEAL, v.showing);
	if (v.showing)
		put_centre(p, 121, v.cubes_state == WIDGET_CUBES_COUNTING ? "TO THE MARK"
			: v.cubes_state == WIDGET_CUBES_TO_BARRIER ? "INTO BARRIER" : "BARRIER FULL",
			v.cubes_state == WIDGET_CUBES_COUNTING ? GREY : v.cubes_state == WIDGET_CUBES_FULL ? GOLD : TEAL, 1);

	/* the multiplier: x2 ... x16 for its time */
	section(p, 133, "MULTIPLIER");
	{
		const bool live = v.showing && v.multiplier_time > 0u;

		snprintf(text, sizeof(text), "X%u", live ? v.multiplier + 1u : 1u);
		put_text(p, 8, 144, text, !v.showing ? DIM : live ? GOLD : GREY, 2);
		snprintf(text, sizeof(text), "%u.%02uS", v.multiplier_time * 100u / 5755u,
			v.multiplier_time * 10000u / 5755u % 100u);    /* (57.55 frames a second) */
		put_right(p, 152, live ? text : "-", live ? WHITE : DIM, 1);
		meter_bar(p, 163, 6, (double)v.multiplier_time / WIDGET_MULT_TIME, CYAN, v.showing);
	}

	/* the board's speed: the game's frames a second now (the board's 57.55, less its frames of slowdown in the last
	   second), and the slowdown now, this stage and this game */
	section(p, 175, "BOARD");
	{
		const unsigned percent = v.slowdown_now;

		snprintf(text, sizeof(text), "%.1f", v.game_rate);
		put_text(p, 8, 186, text, percent == 0 ? GREEN : percent < 25 ? YELLOW : RED, 2);
		put_text(p, 8 + text_width(text, 2) + 4, 194, "FPS", GREY, 1);
		put_text(p, 8, 205, "SLOWDOWN", GREY, 1);
		snprintf(text, sizeof(text), "%u%%", percent);
		put_right(p, 205, text, percent == 0 ? WHITE : percent < 25 ? YELLOW : RED, 1);
		put_text(p, 8, 215, "BULLETS", GREY, 1);
		snprintf(text, sizeof(text), "%d", v.bullets_now);
		put_right(p, 215, text, WHITE, 1);
		draw_history(p, 225);
		draw_percent(p, 243, "THIS STAGE", v.showing ? v.stage_lagged : 0u, v.showing ? v.stage_frames : 0u);
		draw_percent(p, 253, "THIS GAME", v.on ? v.game_lagged : 0u, v.on ? v.game_frames : 0u);
	}
	draw_input(p, 266);
}

/* ---- the controls (as DonPachi Recomp's): what the board is given, the stick and the three buttons ---- */

#define INPUT_CELL  8           /* the stick's cells, 8 apart (7 wide: a pixel between them) */

static void draw_input(panel *p, int top)
{
	const bool showing = run.on && in_game();
	const uint16_t held = (uint16_t)~(run.player ? cave_board.in1 : cave_board.in0);
	const uint32_t frame = showing ? GREY : DIM;
	/* the stick: a 3 x 3 of cells, the one it points to lit */
	const int dx = held & CAVE_LEFT ? -1 : held & CAVE_RIGHT ? 1 : 0, dy = held & CAVE_UP ? -1 : held & CAVE_DOWN ? 1 : 0;
	static const struct { uint16_t bit; char name; } buttons[3] = {
		{ CAVE_BUTTON1, 'A' }, { CAVE_BUTTON2, 'B' }, { CAVE_BUTTON3, 'C' }
	};
	/* (the stick and the buttons together centred: 23 + 10 + 3 x 20 + 2 x 4 pixels) */
	const int left = (p->w - 101) / 2;

	box(p, 8, top, p->w - 8, top + 1, FRAME);
	for (int row = -1; row <= 1; row++)
		for (int column = -1; column <= 1; column++)
		{
			const int x = left + (column + 1) * INPUT_CELL, y = top + 4 + (row + 1) * INPUT_CELL;

			if (showing && row == dy && column == dx)
				box(p, x, y, x + INPUT_CELL - 1, y + INPUT_CELL - 1, row == 0 && column == 0 ? GREY : GOLD);
			else
				outline(p, x, y, x + INPUT_CELL - 1, y + INPUT_CELL - 1, row == 0 && column == 0 ? DIM : frame);
		}
	for (int button = 0; button < 3; button++)
	{
		const int x = left + 33 + button * 24, y = top + 9;
		const bool on = showing && (held & buttons[button].bit);

		if (on)
			box(p, x, y, x + 20, y + 13, GOLD);
		else
			outline(p, x, y, x + 20, y + 13, frame);
		put_char(p, x + 6, y + 3, buttons[button].name, on ? WHITE : frame, 1);
	}
}

/* ---- the right panel: the score chasing the high scores, its graph, the stages ---- */

#define GRAPH_TOP    114
#define GRAPH_HEIGHT 46
#define LAST_TOP     (GRAPH_TOP + GRAPH_HEIGHT + 6)
#define STAGES_TOP   182
#define STAGE_ROWS   18

static void draw_graph(panel *p, uint32_t score)
{
	const int left = 8, width = p->w - 16, bottom = GRAPH_TOP + GRAPH_HEIGHT;
	const int count = run.count;
	uint32_t top = run.chasing >= 0 ? run.table[run.chasing] : score;

	box(p, left, GRAPH_TOP, left + width, bottom, 0x000000u);
	outline(p, left - 1, GRAPH_TOP - 1, left + width + 1, bottom + 1, FRAME);
	if (!run.on)
		return;
	for (int at = 0; at < count; at++)
		if (run.points[at] > top)
			top = run.points[at];
	if (top == 0)
		top = 1;
	/* (the points: one a column while they fit, then the columns share them out) */
	{
		int previous_y = -1;

		for (int column = 0; column < width; column++)
		{
			const int at = count <= width ? column : (int)((long)column * count / width);
			int height, y;

			if (at >= count)
				break;
			height = (int)((double)run.points[at] / (double)top * (GRAPH_HEIGHT - 1));
			y = bottom - 1 - height;
			box(p, left + column, y, left + column + 1, bottom, FILL);
			if (previous_y >= 0)
				line(p, left + column - 1, previous_y, left + column, y, WHITE);
			previous_y = y;
		}
	}
	/* the stages' beginnings: faint marks along the bottom */
	for (int mark = 0; mark < run.mark_count; mark++)
	{
		const int column = count <= width ? run.stage_marks[mark] : (int)((long)run.stage_marks[mark] * width / count);

		box(p, left + column, bottom - 4, left + column + 1, bottom, GREY);
	}
	/* the places: the one chased as a dashed line at its score (the graph's top), those passed as their level
	   (dotted) and a line in their colour where they were passed */
	for (int place = 4; place >= 0; place--)
	{
		const uint32_t colour = rank_colours[place];
		const int y = bottom - 1 - (int)((double)run.table[place] / (double)top * (GRAPH_HEIGHT - 1));

		if (run.passed_at[place] >= 0)
		{
			const int column = count <= width ? run.passed_at[place] : (int)((long)run.passed_at[place] * width / count);

			for (int x = left; x < left + width; x += 4)
				dot(p, x, y, shade(colour, 70));
			box(p, left + column, GRAPH_TOP, left + column + 1, bottom, colour);
			put_char(p, left + column + 2 > left + width - 8 ? left + column - 9 : left + column + 2,
				GRAPH_TOP + 1 + 9 * (4 - place), (char)('1' + place), colour, 1);
		}
		else if (place == run.chasing)
			for (int x = left; x < left + width; x += 6)
				box(p, x, y, x + 3, y + 1, colour);
	}
	/* the next extra life's score, dotted, when it is under the graph's top */
	{
		const uint32_t extend = next_extend(run.player);

		if (extend != 0 && extend > score && extend <= top)
		{
			const int y = bottom - 1 - (int)((double)extend / (double)top * (GRAPH_HEIGHT - 1));

			for (int x = left + 1; x < left + width; x += 3)
				dot(p, x, y, EXTEND_COLOUR);
		}
	}
}

/* a difference against a best: "+N" or "-N" */
static void difference(char *out, size_t size, uint32_t made, uint32_t against, int room)
{
	char value[32];

	score_text(value, sizeof(value), made > against ? made - against : against - made, room - 8);
	snprintf(out, size, "%c%s", made > against ? '+' : '-', value);
}

/* the game's six stages, one under the other: each finished one's score and how it went against the
   best for that stage before it (a new best in gold), the one being played as it goes (against its best so far),
   those to come dim */
static void draw_stages(panel *p, const widgets_view *v)
{
	const int room = p->w - 16;

	section(p, STAGES_TOP, "STAGES");
	for (int stage = 0; stage < STAGES; stage++)
	{
		const int y = STAGES_TOP + 12 + stage * STAGE_ROWS;
		const uint32_t made = v->stages[stage].made, against = v->stages[stage].best;
		char label[16], value[32], text[40];

		snprintf(label, sizeof(label), "ST%d", stage + 1);
		if (v->stages[stage].state == WIDGET_STAGE_LIVE)
		{
			put_text(p, 8, y, label, YELLOW, 1);
			score_text(value, sizeof(value), made, room - 32);
			put_right(p, y, value, WHITE, 1);
			if (!v->stages[stage].counts)
				put_right(p, y + 9, "UNRANKED", DIM, 1);
			else if (against)
			{
				difference(text, sizeof(text), made, against, room);
				put_right(p, y + 9, text, made > against ? GOLD : GREY, 1);
			}
		}
		else if (v->stages[stage].state == WIDGET_STAGE_DONE)
		{
			put_text(p, 8, y, label, GREY, 1);
			score_text(value, sizeof(value), made, room - 32);
			put_right(p, y, value, v->stages[stage].new_best ? GOLD : WHITE, 1);
			if (!v->stages[stage].counts)
				put_right(p, y + 9, "UNRANKED", DIM, 1);
			else if (!against)
				put_right(p, y + 9, "NEW BEST", GOLD, 1);
			else
			{
				difference(text, sizeof(text), made, against, room);
				put_right(p, y + 9, text, v->stages[stage].new_best ? GOLD : RED, 1);
			}
		}
		else
		{
			put_text(p, 8, y, label, DIM, 1);
			if (against)
			{
				/* (to come: its best, to beat) */
				score_text(value, sizeof(value), against, room - 32);
				put_right(p, y, value, DIM, 1);
			}
		}
	}
}

/* a label at the left and its value at the right, the label shortened to 'short_label' when both don't fit */
static void label_value(panel *p, int y, const char *label, const char *short_label, uint32_t label_colour,
	const char *value, uint32_t value_colour)
{
	const int room = p->w - 16;

	put_text(p, 8, y, text_width(label, 1) + 8 + text_width(value, 1) > room ? short_label : label, label_colour, 1);
	put_right(p, y, value, value_colour, 1);
}

static void draw_right(panel *p)
{
	widgets_view v;
	const int room = p->w - 16;
	char text[40], value[32];

	widgets_view_now(&v);
	frame_panel(p, "SCORE");
	/* the stage */
	if (v.on && run.area >= 0)
		snprintf(text, sizeof(text), "STAGE %d", run.area + 1);
	else
		snprintf(text, sizeof(text), "STAGE -");
	put_text(p, 8, 20, text, v.on ? WHITE : DIM, 1);
	/* the score, and the next place chased: how much more it takes */
	score_text(value, sizeof(value), v.score, room);
	put_right(p, 32, value, v.on ? WHITE : DIM, 1);
	if (!v.on)
		put_text(p, 8, 44, "NO GAME", DIM, 1);
	else if (v.chasing >= 0)
	{
		const uint32_t colour = rank_colours[v.chasing];

		snprintf(text, sizeof(text), "NEXT #%d", v.chasing + 1);
		score_text(value, sizeof(value), v.chase, room - text_width(text, 1) - 8);
		label_value(p, 44, text, text, colour, value, colour);
		score_text(value, sizeof(value), v.chase > v.score ? v.chase - v.score : 0u, room - 48);
		label_value(p, 56, "TO GO", "TO GO", GREY, value, WHITE);
	}
	else
		put_centre(p, 50, "PAST #1!", GOLD, 1);
	if (v.on)
	{
		/* the next extra life: how much more score it takes (none left after the last) */
		if (v.next_extend)
			score_text(value, sizeof(value), v.next_extend > v.score ? v.next_extend - v.score : 0u,
				room - text_width("1UP", 1) - 8);
		label_value(p, 70, "1UP IN", "1UP", v.next_extend ? EXTEND_COLOUR : DIM, v.next_extend ? value : "NO MORE",
			v.next_extend ? WHITE : DIM);
		/* the all clear bonus as it would be now: the lives, the barrier, the cubes */
		score_text(value, sizeof(value), v.clear_bonus, room - text_width("BONUS", 1) - 8);
		label_value(p, 82, "CLEAR BONUS", "BONUS", GREY, value, WHITE);
	}
	/* the last points scored, and the multiplier then */
	put_text(p, 8, 96, "LAST", v.on && v.gained ? GREY : DIM, 1);
	if (v.on && v.gained)
	{
		char shown[48];

		score_text(value, sizeof(value), v.last_gain, room - 48);
		if (v.last_gain_times > 1u)
			snprintf(shown, sizeof(shown), "+%s X%u", value, v.last_gain_times);
		else
			snprintf(shown, sizeof(shown), "+%s", value);
		if (text_width(shown, 1) > room - 40)
			snprintf(shown, sizeof(shown), "+%s", value);
		put_right(p, 96, shown, v.last_gain_times > 1u ? GOLD : WHITE, 1);
	}
	draw_graph(p, v.score);
	draw_stages(p, &v);
}

static void draw_toast(panel *p)
{
	const int top = 18, bottom = 102, w = p->w;
	/* the frame flashes for its first half second */
	const uint32_t rim = TOAST_FRAMES - toast_frames < 30 && (TOAST_FRAMES - toast_frames) / 5 % 2 ? WHITE : GOLD;
	char first[32], second[32] = "";

	box(p, 4, top, w - 4, bottom, HEADER);
	outline(p, 4, top, w - 4, bottom, rim);
	outline(p, 6, top + 2, w - 6, bottom - 2, FRAME);
	put_centre(p, top + 20, "ACHIEVEMENT", GOLD, 1);
	put_centre(p, top + 30, "UNLOCKED", GOLD, 1);
	/* the name: on two lines when it is wider than the panel (at its last space that fits) */
	snprintf(first, sizeof(first), "%s", toast_name);
	if (text_width(first, 1) > w - 16)
	{
		char *space = NULL;

		for (char *at = first; *at && text_width(first, 1) - text_width(at, 1) <= w - 16; at++)
			if (*at == ' ')
				space = at;
		if (space)
		{
			snprintf(second, sizeof(second), "%s", space + 1);
			*space = '\0';
		}
	}
	put_centre(p, top + (second[0] ? 46 : 51), first, WHITE, 1);
	if (second[0])
		put_centre(p, top + 56, second, WHITE, 1);
	if (toast_more > 0)
	{
		char more[24];

		snprintf(more, sizeof(more), "+%d MORE", toast_more);
		put_centre(p, top + 70, more, GREY, 1);
	}
}

/* ---- the FPS meter, on the right panel over the score's graph (the stages' list left as it is) ---- */

static widgets_meter meter;

void widgets_set_meter(const widgets_meter *now)
{
	meter = *now;
}

static void draw_meter(panel *p)
{
	const int top = 94, bottom = STAGES_TOP - 4, w = p->w;    /* (over the last points, the graph) */
	char text[24];
	const struct { const char *name; double value; const char *format; uint32_t colour; } rows[6] = {
		{ "GAME", meter.game, "%.1f", meter.game < meter.board - 0.5 ? YELLOW : GREEN },
		{ "BOARD", meter.board, "%.1f", meter.board < 57.0 ? RED : WHITE },
		{ "WINDOW", meter.windows, "%.1f", WHITE },
		{ "LATE", (double)meter.late, "%.0f", meter.late ? RED : WHITE },
		{ "WORK MS", meter.work, "%.1f", WHITE },
		{ "MOST MS", meter.work_most, "%.1f", meter.work_most > 17.4 ? YELLOW : WHITE },
	};

	box(p, 4, top, w - 4, bottom, HEADER);
	outline(p, 4, top, w - 4, bottom, FRAME);
	put_centre(p, top + 4, "FPS METER", GOLD, 1);
	for (int row = 0; row < 6; row++)
	{
		const int y = top + 16 + row * 11;

		put_text(p, 10, y, rows[row].name, GREY, 1);
		snprintf(text, sizeof(text), rows[row].format, rows[row].value);
		put_right(p, y, text, rows[row].colour, 1);
	}
}

/* ---- the menu's help, on the right panel while a page is up ---- */

/* 'text' in lines broken at its spaces to the panel's width, from 'y': the y under the last */
static int put_wrapped(panel *p, int y, const char *text, uint32_t colour)
{
	const int most = (p->w - 12) / 8;
	char line_text[40];

	while (*text && y < WIDGET_H - 12)
	{
		int length = (int)strlen(text), take = length;

		if (length > most)
		{
			/* (the last space that fits; a word too long for a line is cut) */
			take = most;
			while (take > 0 && text[take] != ' ')
				take--;
			if (take == 0)
				take = most;
		}
		snprintf(line_text, sizeof(line_text), "%.*s", take, text);
		put_text(p, 6, y, line_text, colour, 1);
		y += 11;
		text += take;
		while (*text == ' ')
			text++;
	}
	return y;
}

void widgets_draw_help(uint32_t *pixels, int width, const char *title, const char *text)
{
	panel p;
	int y;

	p.w = width < WIDGET_W ? WIDGET_W : width > WIDGET_MAX_W ? WIDGET_MAX_W : width;
	p.pixels = pixels;
	frame_panel(&p, "HELP");
	y = put_wrapped(&p, 26, title, GOLD);
	box(&p, 6, y + 2, p.w - 6, y + 3, FRAME);
	put_wrapped(&p, y + 10, text, WHITE);
}

void widgets_view_now(widgets_view *v)
{
	const int player = run.player;
	const uint32_t record = gm_record(player), two = 2u * (uint32_t)player, four = 4u * (uint32_t)player;
	const int frames = speed.filled ? speed.filled : 1;
	const double rate = 1000000.0 / (double)CAVE_FRAME_USEC;

	memset(v, 0, sizeof(*v));
	v->on = run.on;
	v->showing = run.on && in_game();
	v->player = player;
	v->character = (int)(gm_word(GM_CHARACTER_1 + two) % 3u);
	v->shot_level = gm_word(record + GM_SHOT_LEVEL);
	v->sub_level = gm_word(record + GM_SUB_LEVEL);
	v->shot_level = v->shot_level > GM_POWER_MOST ? GM_POWER_MOST : v->shot_level;
	v->sub_level = v->sub_level > GM_POWER_MOST ? GM_POWER_MOST : v->sub_level;
	v->shot_items = gm_byte(record + GM_SHOT_ITEMS);
	v->sub_items = gm_byte(record + GM_SHOT_ITEMS + 1u);
	v->shot_needed = items_needed(GM_SHOT_TABLE, (unsigned)v->character, v->shot_level);
	v->sub_needed = items_needed(GM_SUB_TABLE, (unsigned)v->character, v->sub_level);
	v->barrier = gm_word(record + GM_BARRIER);
	v->barrier = v->barrier > GM_BARRIER_FULL ? GM_BARRIER_FULL : v->barrier;
	v->barrier_up = gm_byte(record + GM_BARRIER_UP) != 0u;
	v->bubbles_most = gm_byte(record + GM_BUBBLES_MOST);
	v->cubes = gm_word(GM_CUBES_1 + two);
	v->cubes_mark = gm_word(GM_CUBES_MARK_1 + two);
	v->cubes_state = !gm_word(GM_CUBES_FULL_1 + two) ? WIDGET_CUBES_COUNTING
		: v->barrier < GM_BARRIER_FULL ? WIDGET_CUBES_TO_BARRIER : WIDGET_CUBES_FULL;
	v->multiplier_time = gm_word(GM_MULT_TIME_1 + four);
	v->multiplier = v->multiplier_time ? gm_word(GM_MULT_1 + four) : 0u;
	v->gained = run.gained;
	v->last_gain = run.last_gain;
	v->last_gain_times = run.last_gain_times;
	v->board_rate = rate;
	v->game_rate = rate * (double)(frames - speed.lagged_now) / (double)frames;
	v->slowdown_now = (unsigned)(speed.lagged_now * 100 + frames / 2) / (unsigned)frames;
	v->bullets_now = history.now;
	v->history_count = history.filled;
	for (int at = 0; at < history.filled; at++)
	{
		const int from = (history.at - history.filled + at + 2 * HISTORY) % HISTORY;

		v->bullets[at] = history.bullets[from];
		v->lagged[at] = history.lagged[from];
	}
	v->stage_lagged = speed.stage_lagged;
	v->stage_frames = speed.stage_frames;
	v->game_lagged = speed.game_lagged;
	v->game_frames = speed.game_frames;
	v->score = run.on ? score_of(player) : 0u;
	v->chasing = run.chasing;
	v->chase = run.chasing >= 0 ? run.table[run.chasing] : 0u;
	memcpy(v->table, run.table, sizeof(v->table));
	memcpy(v->passed_at, run.passed_at, sizeof(v->passed_at));
	v->graph_count = run.count;
	memcpy(v->graph, run.points, sizeof(uint32_t) * (size_t)run.count);
	v->mark_count = run.mark_count;
	memcpy(v->marks, run.stage_marks, sizeof(v->marks));
	v->next_extend = run.on ? next_extend(player) : 0u;
	v->clear_bonus = run.on ? clear_bonus(player) : 0u;
	v->loop_shown = 0;    /* (one loop: widgets.h) */
	for (int stage = 0; stage < STAGES; stage++)
	{
		const int area = stage;

		if (run.on && area == run.area && in_game())
		{
			v->stages[stage].state = WIDGET_STAGE_LIVE;
			v->stages[stage].made = v->score - run.stage_start;
			v->stages[stage].best = best[area];
			v->stages[stage].counts = run.stage_counts;
		}
		else if (run.on && run.done[area])
		{
			v->stages[stage].state = WIDGET_STAGE_DONE;
			v->stages[stage].made = run.made[area];
			v->stages[stage].best = run.best_before[area];
			v->stages[stage].counts = run.counted[area];
			v->stages[stage].new_best = run.new_best[area];
		}
		else
		{
			v->stages[stage].state = WIDGET_STAGE_TODO;
			v->stages[stage].best = best[area];
		}
	}
	v->held = (uint16_t)~(player ? cave_board.in1 : cave_board.in0);
	if (toast_frames > 0)
		snprintf(v->toast, sizeof(v->toast), "%s", toast_name);
	v->toast_frames = toast_frames;
	v->toast_more = toast_more;
	v->meter = meter;
}

void widgets_draw(uint32_t *left, uint32_t *right, int width)
{
	panel p;

	if (width < WIDGET_W)
		width = WIDGET_W;
	if (width > WIDGET_MAX_W)
		width = WIDGET_MAX_W;
	p.w = width;
	p.pixels = left;
	draw_left(&p);
	p.pixels = right;
	draw_right(&p);
	if (meter.on)
		draw_meter(&p);
	if (toast_frames > 0)
		draw_toast(&p);
}
