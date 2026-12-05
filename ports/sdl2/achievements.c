/**
 *    Name:        achievements.c
 *    Description: goals met in the arcade game, kept in esprade.achievements (achievements.h)
 *    Version:     0.1.0 (draft)
 *    Created:     18-11-2026
 *    Modified:    05-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's, with ESP Ra.De.'s own goals (no bees, bombs or hit combos here: the barrier, the cubes and
 *    the multiplier instead; one loop). From the game watched (game_watch.h). The file: "; ..." then
 *    "[achievements]" and "id = date" for each earned, and "espers_cleared" (bits: the characters stage 1 was cleared
 *    with).
 */
#include "achievements.h"
#include "file_save.h"
#include "game_watch.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

enum {
	A_STAGE1, A_STAGE3, A_ALL, A_ONE_CREDIT, A_NO_MISS_STAGE, A_NO_MISS_GAME, A_NO_GUARD_STAGE, A_CUBES200,
	A_CUBES400, A_MULT8, A_MULT16, A_SCORE1M, A_SCORE10M, A_SCORE20M, A_FULL_POWER, A_EXTEND, A_HIDDEN_EXTEND,
	A_TEAM, A_EVERY_ESPER, A_SURVIVOR,
	ACHIEVEMENTS
};

static const struct { const char *id, *name, *text; } list[ACHIEVEMENTS] = {
	{ "stage1",         "FIRST STEP",       "CLEAR STAGE 1" },
	{ "stage3",         "HALFWAY THERE",    "CLEAR STAGE 3" },
	{ "all_clear",      "ALL CLEAR",        "CLEAR THE LAST STAGE" },
	{ "one_credit",     "ONE CREDIT CLEAR", "ALL CLEAR WITHOUT CONTINUES" },
	{ "no_miss_stage",  "UNTOUCHABLE",      "CLEAR A STAGE WITHOUT DYING" },
	{ "no_miss_game",   "PERFECT GAME",     "ALL CLEAR WITHOUT DYING" },
	{ "no_guard_stage", "NO GUARD NEEDED",  "CLEAR A STAGE WITHOUT THE BARRIER" },
	{ "cubes200",       "CUBE COLLECTOR",   "FILL THE CUBES TO THEIR MARK, 200" },
	{ "cubes400",       "CUBE HOARDER",     "FILL THE CUBES TO A MARK OF 400" },
	{ "mult8",          "MULTIPLIER X8",    "SCORE AT X8" },
	{ "mult16",         "MAX MULTIPLIER",   "SCORE AT X16" },
	{ "score1m",        "ONE MILLION",      "SCORE 1,000,000" },
	{ "score10m",       "TEN MILLION",      "SCORE 10,000,000" },
	{ "score20m",       "TWENTY MILLION",   "SCORE 20,000,000" },
	{ "full_power",     "FULL POWER",       "SHOT AND POWER SHOT MAX" },
	{ "extend",         "EXTRA LIFE",       "EARN AN EXTRA LIFE" },
	{ "hidden_extend",  "HIDDEN 1UP",       "FIND THE HIDDEN 1UP" },
	{ "team",           "TEAM WORK",        "CLEAR A STAGE WITH 2 PLAYERS" },
	{ "every_esper",    "ESP TRIO",         "CLEAR STAGE 1 WITH ALL 3 ESPERS" },
	{ "survivor",       "SURVIVOR",         "5 MINUTES WITHOUT DYING" },
};

static char dates[ACHIEVEMENTS][16];    /* when each was earned ("" not yet) */
static unsigned espers_cleared;         /* (bits: the characters stage 1 was cleared with) */
static char achievements_path[1024];
static int shown_queue[ACHIEVEMENTS], queued;

#define LAST_STAGE 5

/* ---- the file ---- */

static void save(void)
{
	file_text text = { 0 };

	if (!achievements_path[0])
		return;
	/* (built in memory, written by file_save's helper: an achievement earned in play doesn't wait for the disk) */
	file_text_add(&text, "; ESP Ra.De.'s achievements: when each was earned (arcade games only)\n[achievements]\n");
	for (int index = 0; index < ACHIEVEMENTS; index++)
		if (dates[index][0])
			file_text_add(&text, "%s = %s\n", list[index].id, dates[index]);
	file_text_add(&text, "espers_cleared = %u\n", espers_cleared);
	file_text_save(&text, achievements_path);
}

void achievements_load(const char *path)
{
	char line[256];
	FILE *file;

	snprintf(achievements_path, sizeof(achievements_path), "%s", path);
	if (!(file = fopen(path, "r")))
		return;
	while (fgets(line, sizeof(line), file))
	{
		char id[64], date[16];

		if (sscanf(line, " %63[a-z0-9_] = %15s", id, date) != 2)
			continue;
		if (!strcmp(id, "espers_cleared"))
			sscanf(date, "%u", &espers_cleared);
		for (int index = 0; index < ACHIEVEMENTS; index++)
			if (!strcmp(id, list[index].id))
				snprintf(dates[index], sizeof(dates[index]), "%s", date);
	}
	fclose(file);
}

static void earn(int index)
{
	time_t now = time(NULL);
	const struct tm *const local = localtime(&now);

	if (dates[index][0])
		return;
	if (local)
		strftime(dates[index], sizeof(dates[index]), "%Y-%m-%d", local);
	else
		snprintf(dates[index], sizeof(dates[index]), "yes");
	if (queued < ACHIEVEMENTS)
		shown_queue[queued++] = index;
	save();
}

/* ---- the game, watched ---- */

#define SURVIVOR_FRAMES (5u * 60u * 57u)

void achievements_frame(bool counts)
{
	const game_watch_state *const g = &game_watch;

	(void)counts;    /* (game_watch has it, from the game's player select on) */
	if (!g->on || !g->counts)
		return;
	if (g->cleared >= 0)
	{
		const int stage = g->cleared;

		earn(A_STAGE1);
		if (stage == 0)
		{
			espers_cleared |= 1u << g->character;
			save();
			if (espers_cleared == 7u)
				earn(A_EVERY_ESPER);
		}
		if (stage == 2)
			earn(A_STAGE3);
		if (g->cleared_misses == 0)
			earn(A_NO_MISS_STAGE);
		if (g->cleared_barriers == 0)
			earn(A_NO_GUARD_STAGE);
		if (g->cleared_two_players)
			earn(A_TEAM);
		if (stage == LAST_STAGE)
		{
			earn(A_ALL);
			if (!g->continued_ever)
				earn(A_ONE_CREDIT);
			if (g->game_misses == 0 && !g->continued_ever)
				earn(A_NO_MISS_GAME);
		}
	}
	/* (the all clear bonus comes in the ending, after the last stage: the score's own still counted then) */
	if (g->score >= 100000u)
		earn(A_SCORE1M);
	if (g->score >= 1000000u)
		earn(A_SCORE10M);
	if (g->score >= 2000000u)
		earn(A_SCORE20M);
	if (!g->playing)
		return;
	if (g->extended)
		earn(A_EXTEND);
	if (g->hidden_extend)
		earn(A_HIDDEN_EXTEND);
	if (g->mark_reached >= 200u)
		earn(A_CUBES200);
	if (g->mark_reached >= 400u)
		earn(A_CUBES400);
	if (g->best_multiplier >= 8u)
		earn(A_MULT8);
	if (g->best_multiplier >= 16u)
		earn(A_MULT16);
	if (g->shot_level >= 4u && g->sub_level >= 4u)
		earn(A_FULL_POWER);
	if (g->life_frames >= SURVIVOR_FRAMES)
		earn(A_SURVIVOR);
}

const char *achievements_next_shown(void)
{
	int index;

	if (queued == 0)
		return NULL;
	index = shown_queue[0];
	memmove(shown_queue, shown_queue + 1, sizeof(shown_queue[0]) * (size_t)(queued - 1));
	queued--;
	return list[index].name;
}

int achievements_waiting(void)
{
	return queued;
}

int achievements_count(void)
{
	return ACHIEVEMENTS;
}

int achievements_done(void)
{
	int done = 0;

	for (int index = 0; index < ACHIEVEMENTS; index++)
		done += dates[index][0] != '\0';
	return done;
}

const char *achievements_name(int index)
{
	return index >= 0 && index < ACHIEVEMENTS ? list[index].name : "";
}

const char *achievements_text(int index)
{
	return index >= 0 && index < ACHIEVEMENTS ? list[index].text : "";
}

int achievements_find(const char *id)
{
	for (int index = 0; index < ACHIEVEMENTS; index++)
		if (!strcmp(list[index].id, id))
			return index;
	return -1;
}

const char *achievements_date(int index)
{
	return index >= 0 && index < ACHIEVEMENTS && dates[index][0] ? dates[index] : NULL;
}

/* (the gadget panels' goals: ESP Ra.De.'s panels show none, achievements.h) */
bool achievements_goal(int index, achievement_goal *out)
{
	(void)index;
	(void)out;
	return false;
}
