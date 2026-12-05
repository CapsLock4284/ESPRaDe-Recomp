/**
 *    Name:        hitbox.c
 *    Description: the espers' hitboxes and the enemies' bullets' points shown over the picture (hitbox.h)
 *    Version:     0.1.0 (draft)
 *    Created:     18-11-2026
 *    Modified:    04-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's, made again for ESP Ra.De. (hitbox.h has what the game tests). No aura: ESP Ra.De. has no
 *    laser aura (the guard barrier's own boxes are another test, not drawn yet).
 */
#include "hitbox.h"
#include "game_memory.h"

#include "cave/machine.h"
#include "cave/program.h"
#include "cave/video.h"

#include <string.h>

#define PICTURE_W   VIDEO_HEIGHT    /* 240 */
#define PICTURE_H   VIDEO_WIDTH     /* 320 */
#define HISTORY     5
#define GLOW        2               /* pixels of glow around the box */
#define BULLETS_MOST 301            /* the most the game tests: 201, or 301 while $10DC7A is set */
#define BULLET_COLOUR 0x50FF70u

typedef struct
{
	bool active;
	int x0, x1, y0, y1;             /* the board's pixels, both ends in */
} box;

/* the bullets that can hit an esper this frame: their points, the board's pixels */
typedef struct
{
	int count;
	int16_t x[BULLETS_MOST], y[BULLETS_MOST];
} bullets;

static box history[HISTORY][2];
static bullets bullet_history[HISTORY];
static unsigned recorded;

/* 64ths of a pixel to pixels, rounding down */
static int pixels(int units)
{
	return units >= 0 ? units >> 6 : -((-units + 63) >> 6);
}

/* a record's box: position +02, +04; reaching +10 above +02, +12 below, +14 above +04, +16 below (func_005E8E) */
static void box_of(uint32_t record, box *b)
{
	const int x = (int)gm_word(record + 0x02u), y = (int)gm_word(record + 0x04u);

	b->x0 = pixels(x - (int)gm_word(record + 0x12u));
	b->x1 = pixels(x + (int)gm_word(record + 0x10u));
	b->y0 = pixels(y - (int)gm_word(record + 0x16u));
	b->y1 = pixels(y + (int)gm_word(record + 0x14u));
}

void hitbox_record(void)
{
	box *const now = history[recorded++ % HISTORY];
	bullets *const shots = &bullet_history[(recorded - 1u) % HISTORY];
	const bool playing = gm_word(GM_MODE) == GM_MODE_PLAY;

	if (program_frame_lagged())
	{
		/* (a frame of slowdown: the picture is the last one again, and so are its boxes; the records are half way
		   through the frame) */
		if (recorded > 1u)
		{
			memcpy(now, history[(recorded - 2u) % HISTORY], sizeof(history[0]));
			*shots = bullet_history[(recorded - 2u) % HISTORY];
		}
		return;
	}
	/* the bullets the game tests (func_005E8E): in play (+00 bit 15), and none of +00's bits 14, 12, 11 and 8 (the
	   test's mask $59 on its top byte: a bullet that has hit, or one that can't) */
	shots->count = 0;
	if (playing)
	{
		const int most = gm_byte(GM_BULLETS_MORE) ? 301 : 201;

		for (int index = 0; index < most; index++)
		{
			const uint32_t record = GM_BULLETS + GM_BULLET_STEP * (uint32_t)index;
			const unsigned flags = gm_byte(record);

			if ((flags & 0x80u) && !(flags & 0x59u))
			{
				shots->x[shots->count] = (int16_t)pixels((int)gm_word(record + 0x02u));
				shots->y[shots->count] = (int16_t)pixels((int)gm_word(record + 0x04u));
				shots->count++;
			}
		}
	}
	for (int player = 0; player < 2; player++)
	{
		const uint32_t record = gm_record(player);

		now[player].active = playing && (gm_word(record) & 0x8000u) != 0;
		box_of(record, &now[player]);
	}
}

/* 'percent' of 'colour' over the pixel at the picture's (column, row) */
static void tint(uint32_t *picture, int column, int row, uint32_t colour, int percent)
{
	uint32_t *pixel;
	uint32_t out = 0;

	if (column < 0 || column >= PICTURE_W || row < 0 || row >= PICTURE_H)
		return;
	pixel = &picture[row * PICTURE_W + column];
	for (int shift = 0; shift <= 16; shift += 8)
	{
		const uint32_t from = *pixel >> shift & 255u, to = colour >> shift & 255u;

		out |= (from + (to > from ? (to - from) * (uint32_t)percent / 100u : 0u)
			- (to < from ? (from - to) * (uint32_t)percent / 100u : 0u)) << shift;
	}
	*pixel = out;
}

/* a box's place on the cabinet's picture: its column is the board's y, its row the board's x from the far side */
static void picture_box(const box *b, int *left, int *right, int *top, int *bottom)
{
	*left = b->y0;
	*right = b->y1;
	*top = (PICTURE_H - 1) - b->x1;
	*bottom = (PICTURE_H - 1) - b->x0;
}

void hitbox_draw(uint32_t *picture, int frames_ago, bool hitboxes, bool show_auras, bool show_bullets)
{
	const box *now;

	(void)show_auras;
	if (recorded <= (unsigned)frames_ago || frames_ago >= HISTORY)
		return;
	now = history[(recorded - 1u - (unsigned)frames_ago) % HISTORY];
	if (show_bullets)
	{
		/* each bullet's point: what the game tests against the espers' boxes (a bullet hits as its point comes
		   inside one), a white pixel in a small green cross so it shows on any bullet */
		const bullets *const shots = &bullet_history[(recorded - 1u - (unsigned)frames_ago) % HISTORY];

		for (int index = 0; index < shots->count; index++)
		{
			const box point = { true, shots->x[index], shots->x[index], shots->y[index], shots->y[index] };
			int left, right, top, bottom;

			picture_box(&point, &left, &right, &top, &bottom);
			tint(picture, left - 1, top, BULLET_COLOUR, 85);
			tint(picture, left + 1, top, BULLET_COLOUR, 85);
			tint(picture, left, top - 1, BULLET_COLOUR, 85);
			tint(picture, left, top + 1, BULLET_COLOUR, 85);
			tint(picture, left, top, 0xFFFFFFu, 100);
		}
	}
	for (int player = 0; player < 2; player++)
	{
		int left, right, top, bottom;

		if (!hitboxes || !now[player].active)
			continue;
		/* the hitbox: white, its middle half (the esper shows through), a glow with rounded corners */
		picture_box(&now[player], &left, &right, &top, &bottom);
		for (int row = top - GLOW; row <= bottom + GLOW; row++)
			for (int column = left - GLOW; column <= right + GLOW; column++)
			{
				const int dx = column < left ? left - column : column > right ? column - right : 0;
				const int dy = row < top ? top - row : row > bottom ? row - bottom : 0;
				const int distance = dx > dy ? dx : dy;
				const bool edge = row == top || row == bottom || column == left || column == right;

				if (distance == 0)
					tint(picture, column, row, 0xFFFFFFu, edge ? 100 : 50);
				else if (dx + dy <= GLOW + 1)
					tint(picture, column, row, 0xFFFFFFu, distance == 1 ? 50 : 20);
			}
	}
}
