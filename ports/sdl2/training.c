/**
 *    Name:        training.c
 *    Description: the main menu's TRAINING (training.h)
 *    Version:     0.1.0 (draft)
 *    Created:     07-12-2026
 *
 *    license:BSD-3-Clause
 */
#include "training.h"
#include "game_memory.h"

#include "cave/board.h"
#include "cave/machine.h"
#include "cave/program.h"
#include "cave/rom_set.h"
#include "cave/sound.h"

#include <stdint.h>
#include <stdio.h>

#define ORDER_NEXT  0x1025A8u   /* (a long) the next stage in the esper's list: the program's table, 5 words */
#define CLEARED     0x102408u   /* (a byte) bits 0-1 set as a stage's boss goes down (1, then 3): the stage clear,
                                   its tally, then the next stage set up (stage, place, its graphics: game_00 3078) */
#define ORDER_LIST  10u         /* (a list's bytes: the other order is the next 5 words) */
#define GUARD       (GM_RECORD_1 + 0x3Eu)    /* (a byte) the time without harm, as after a life */
#define SCORE_SHOWN 0x1022F0u   /* player 1's score as the HUD shows it: 4 pairs of digits, 8 bytes each, a pair's
                                   long 0 where it is blank (func_04246C, func_0424AC; the game writes it only as
                                   points come in, func_0423EC) */
#define SCORE_PAIRS 4u
#define ARRIVAL_GUARD 0xB4u     /* (180 frames: the game counts it down a frame at a time) */
#define BOSS_MUSIC  7           /* the bosses' music: their WARNING */
#define MAX_FRAMES  30000L      /* (the way to the farthest boss: about 12,000 frames) */

/* the program's music samples (esprade.c's groups: #0-#11), their starts in bytes */
static const uint32_t music[12] = { 0x000000u, 0x06E823u, 0x10075Bu, 0x1684F0u, 0x184C22u, 0x1C0361u, 0x1DE361u,
	0x25281Du, 0x2AB278u, 0x2D601Du, 0x2E2B5Cu, 0x2E604Bu };

/* (A Houoh High School, B the Shopping Mall at Night, C the Bay Area, the 4th the Wangan Subway Line; the 5th and
   6th by their place alone) */
static const char *const stage_names[6] = { "SCHOOL", "MALL", "BAY AREA", "SUBWAY", "", "" };
static const char *const places[6] = { "1ST", "2ND", "3RD", "4TH", "5TH", "6TH" };
static const int songs[6] = { 0, 1, 2, 3, 6, 5 };    /* (each stage's music: its start, the stage begun) */

static unsigned word(uint32_t address)
{
	return gm_word(address);
}

static void set_word(uint32_t address, unsigned value)
{
	*cave_work_ram_byte(address) = (uint8_t)(value >> 8);
	*cave_work_ram_byte(address + 1u) = (uint8_t)value;
}

static uint32_t ram_long(uint32_t address)
{
	return (uint32_t)word(address) << 16 | word(address + 2u);
}

static void set_long(uint32_t address, uint32_t value)
{
	set_word(address, value >> 16);
	set_word(address + 2u, value & 0xFFFFu);
}

/* a choice's place in the order (0-5), and which of the two orders (0 the first list, 1 the other; the 2nd and
   3rd's) */
static int place_of(int stage)
{
	static const int place[TRAINING_STAGES] = { 0, 1, 1, 2, 2, 3, 4, 5 };

	return stage >= 0 && stage < TRAINING_STAGES ? place[stage] : 0;
}

static int order_of(int stage)
{
	return stage == 2 || stage == 4;    /* (the 2nd's second choice, the 3rd's second: the other order) */
}

/* the stage at a choice, for an esper: its own first; the 2nd and 3rd from the two orders the program has for it (the
   first: Yusuke B C, J-B 5th C A, Irori A B; the other the reverse); then 3, 4, 5 */
static int stage_at(int esper, int stage)
{
	static const int others[3][2] = { { 1, 2 }, { 2, 0 }, { 0, 1 } };
	const int place = place_of(stage), order = order_of(stage), e = esper >= 0 && esper < 3 ? esper : 0;

	if (place == 0)
		return e;
	if (place <= 2)
		return others[e][(place - 1) ^ order];
	return place;
}

const char *training_stage_text(int esper, int stage)
{
	static char text[24];

	snprintf(text, sizeof(text), "%s%s%s", places[place_of(stage)], stage_names[stage_at(esper, stage)][0] ? "  " : "",
		stage_names[stage_at(esper, stage)]);
	return text;
}

int training_on_pace(int stage, int point)
{
	(void)stage;
	(void)point;
	return TRAINING_MAX_POWER;
}

int training_lives(void)
{
	return (int)gm_byte(GM_LIVES_1);
}

int training_place(int stage, int point)
{
	(void)stage;
	return point == TRAINING_BOSS ? TRAINING_BOSS : TRAINING_START;
}

const char *training_name(const training_setup *setup)
{
	static char name[40];

	snprintf(name, sizeof(name), "%s STAGE%s%s%s", places[place_of(setup->stage)],
		stage_names[stage_at(setup->ship, setup->stage)][0] ? "  " : "", stage_names[stage_at(setup->ship, setup->stage)],
		setup->point == TRAINING_BOSS ? " BOSS" : "");
	return name;
}

/* a music begun on one of the chip's voices (the bosses': a boss's WARNING) */
static bool music_playing(int song)
{
	for (int voice = 0; voice < 8; voice++)
	{
		const cave_ymz_voice *const v = &cave_board.sound.ymz280b.voice[voice];

		if (v->playing && v->start == music[song] * 2u)
			return true;
	}
	return false;
}

/* a word of the program (big endian, as the 68000 reads it) */
static unsigned program_word(uint32_t address)
{
	return rom_set.program ? (unsigned)rom_set.program[address] << 8 | rom_set.program[address + 1u] : 0u;
}

const char *training_prepare(const training_setup *setup)
{
	const int place = place_of(setup->stage), stage = stage_at(setup->ship, setup->stage);
	const uint32_t record = GM_RECORD_1;
	long frame = 0, select_frames = 0;
	bool playing = false, begun = place == 0, there = false, done = false;
	unsigned hopped = 0;    /* (the last place on the way cleared at once) */
	unsigned start_lives = 0, start_bonus = 0, start_barrier = 0, start_mark = 0;
	uint32_t start_extend = 0, start_high = 0;

	program_reset();
	cave_board.in0 = cave_board.in1 = 0xFFFFu;
	program_run_frame();    /* (the reset takes place: the board starts again) */
	cave_sound_drop();
	for (; frame < MAX_FRAMES && !done; frame++)
	{
		const unsigned mode = word(GM_MODE);
		unsigned held = 0;

		if (mode == GM_MODE_SELECT)
		{
			/* the player select: the esper (right presses from Yusuke), then A */
			select_frames++;
			if ((select_frames >= 60 && select_frames < 64 && setup->ship >= 1)
					|| (select_frames >= 90 && select_frames < 94 && setup->ship >= 2))
				held = CAVE_RIGHT;
			else if (select_frames >= 150 && select_frames < 154)
				held = CAVE_BUTTON1;
		}
		else if (mode == GM_MODE_PLAY && select_frames > 0)
		{
			if (!playing)
			{
				/* the game's first frame of play: as it began (to put back there), and the place set */
				const uint32_t next = ram_long(ORDER_NEXT);
				const unsigned esper = word(GM_CHARACTER_1) % 3u;
				uint32_t list = next;

				playing = true;
				if (esper != (unsigned)setup->ship)
					return "the esper chosen was not the one asked for";
				start_lives = word(GM_LIVES_WORD_1);
				start_bonus = word(GM_BONUS_LIVES_1);
				start_extend = ram_long(GM_EXTEND_1);
				start_high = ram_long(GM_HIGH);
				start_barrier = word(record + GM_BARRIER);
				start_mark = word(GM_CUBES_MARK_1);
				/* (the list the game took: the first of the esper's two, or the other, 10 bytes on: told by its first
				   stage, the first order's 2nd) */
				if (program_word(next) != (unsigned)stage_at(setup->ship, 1))
					list = next - ORDER_LIST;
				if (place > 0)
				{
					/* another place: the order chosen (the list's pointer), and this stage cleared at once; the
					   game's own clear then sets the next up (its stage, place, intro and graphics) and each stage on
					   the way is cleared as it begins, until the place's. (Set straight to the place, or cleared from
					   the first stage to it, the stages from the 3rd on played on with no picture: the game's state
					   between stages wants each one begun) */
					set_long(ORDER_NEXT, list + (order_of(setup->stage) ? ORDER_LIST : 0u));
					*cave_work_ram_byte(CLEARED) |= 3u;
				}
				else if (setup->point == TRAINING_START)
				{
					there = done = true;
					break;
				}
			}
			if (!begun && word(GM_STAGE) < (unsigned)place && word(GM_STAGE) > hopped
					&& music_playing(songs[word(GM_STAGE_MAP) % 6u]))
			{
				hopped = word(GM_STAGE);
				*cave_work_ram_byte(CLEARED) |= 3u;    /* (a stage on the way begun: cleared at once, on to the next) */
			}
			if (!begun && word(GM_STAGE) == (unsigned)place)
			{
				if (word(GM_STAGE_MAP) != (unsigned)stage)
					return "the game went to another stage";
				begun = music_playing(songs[stage]);    /* (the stage begun: its music) */
				if (begun && setup->point == TRAINING_START)
				{
					there = done = true;
					break;
				}
			}
			/* on the way: kept from harm, not firing (the stage scrolls on to its boss all the same; the HUD's score
			   is drawn only as the score changes, so points scored here would stay on it after the score is put
			   back to 0), moving from side to side */
			*cave_work_ram_byte(GUARD) = 0x80u;
			held = (frame / 60) % 2 ? CAVE_LEFT : CAVE_RIGHT;
			if (begun && music_playing(BOSS_MUSIC))
			{
				there = done = true;
				break;
			}
		}
		else if (!playing && ((gm_byte(GM_NO_GAME) & 0x80u) || mode == GM_MODE_TITLE))
		{
			/* the attract mode or the title: a coin, then Start, until the player select comes */
			const long beat = frame % 40;

			if (beat < 5)
				held = CAVE_COIN;
			else if (beat >= 20 && beat < 25)
				held = CAVE_START;
		}
		cave_board.in0 = (uint16_t)~held;
		cave_board.in1 = 0xFFFFu;
		program_run_frame();
		cave_sound_drop();
		if (playing && word(GM_MODE) != GM_MODE_PLAY)
			return "the game left the stage on the way (game over?)";
		if (begun && word(GM_STAGE) != (unsigned)place)
			return "the stage was cleared on the way";
	}
	if (!there)
		return "the place was not reached";
	if (playing && (setup->point == TRAINING_BOSS || place > 0))
	{
		/* (the boss's way, or the stage cleared to get here: its bonus) */
		/* a fresh run from here: as the game began, but the power and the barrier chosen. The score 0, and the
		   HUD's digits blank as the game makes them for 0 (it redraws them only as points come in: the few hundred
		   of the way here would stay on it otherwise) */
		set_long(GM_SCORE_1, 0u);
		for (unsigned i = 0; i < SCORE_PAIRS; i++)
			set_long(SCORE_SHOWN + i * 8u, 0u);
		set_long(GM_HIGH, start_high);
		set_word(GM_LIVES_WORD_1, start_lives);
		set_word(GM_BONUS_LIVES_1, start_bonus);
		set_long(GM_EXTEND_1, start_extend);
		set_word(GM_CUBES_1, 0);
		set_word(GM_CUBES_MARK_1, start_mark);
		set_word(GM_CUBES_FULL_1, 0);
		set_word(GM_MULT_TIME_1, 0);
		set_word(GM_MULT_1, 0);
	}
	*cave_work_ram_byte(record + GM_SHOT_ITEMS) = 0;
	*cave_work_ram_byte(record + GM_SHOT_ITEMS + 1u) = 0;
	set_word(record + GM_SHOT_LEVEL, (unsigned)setup->power);
	set_word(record + GM_SUB_LEVEL, (unsigned)setup->power);
	set_word(record + GM_BARRIER, setup->max_bombs ? GM_BARRIER_FULL : start_barrier);
	/* 3 seconds without harm, as the game gives after a life: what the way to the boss left on the screen (its
	   enemies the unseen run never shot, their bullets) can't take a life as play begins */
	if (setup->point == TRAINING_BOSS)
		*cave_work_ram_byte(GUARD) = ARRIVAL_GUARD;
	cave_board.in0 = 0xFFFFu;
	return NULL;
}
