/**
 *    Name:        stats.c
 *    Description: lifetime statistics, kept in esprade.stats (stats.h)
 *    Version:     0.1.0 (draft)
 *    Created:     18-11-2026
 *    Modified:    05-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's, with ESP Ra.De.'s own (the barrier, the cubes, the multiplier; one loop). The file: "; ...",
 *    "[stats]", then "name = value" for each total and record, "stageN = played cleared deaths" for each stage (1-6, in
 *    the order played), "esper_N = games best_score play_frames" for each character (0 Yusuke, 1 J-B 5th, 2 Irori).
 */
#include "stats.h"
#include "file_save.h"
#include "game_watch.h"

#include <stdio.h>
#include <string.h>

#define STAGES      6
#define ESPERS      3
#define SAVE_EVERY  (57u * 60u)    /* frames of play between saves (a minute), besides the stages' and games' ends */
#define FRAME_USEC  17376u         /* (the board's frame: 57.55 a second) */

enum {
	T_GAMES, T_CONTINUES, T_PLAY_FRAMES, T_STAGES_CLEARED, T_ALL_CLEARS, T_ALL_1CC,
	T_DEATHS, T_EXTENDS, T_BARRIERS, T_CUBES, T_MARKS, T_POWER_UPS,
	R_BEST_SCORE, R_BEST_MULTIPLIER, R_LONGEST_LIFE, R_FURTHEST,
	COUNTERS
};

static const char *const counter_ids[COUNTERS] = {
	"games", "continues", "play_frames", "stages_cleared", "all_clears", "one_credit_clears",
	"deaths", "extra_lives", "barriers", "cubes", "cube_marks", "power_ups",
	"best_score", "best_multiplier", "longest_life_frames", "furthest_stage"
};

static const char *const esper_names[ESPERS] = { "YUSUKE", "J-B 5TH", "IRORI" };

static struct
{
	unsigned long counter[COUNTERS];
	unsigned long stage_played[STAGES], stage_cleared[STAGES], stage_deaths[STAGES];
	unsigned long esper_games[ESPERS], esper_best[ESPERS], esper_frames[ESPERS];
} kept;

static char stats_path[1024];
static unsigned since_save;
static int last_stage = -1;

static void at_least(unsigned long *kept_value, unsigned long value)
{
	if (value > *kept_value)
		*kept_value = value;
}

/* ---- the file ---- */

void stats_save(void)
{
	file_text text = { 0 };

	if (!stats_path[0])
		return;
	/* (built in memory, written by file_save's helper: the frame doesn't wait for the disk) */
	file_text_add(&text, "; ESP Ra.De.'s lifetime statistics (arcade games only: not replays, cheats or save states)\n"
		"[stats]\n");
	for (int index = 0; index < COUNTERS; index++)
		file_text_add(&text, "%s = %lu\n", counter_ids[index], kept.counter[index]);
	for (int stage = 0; stage < STAGES; stage++)
		file_text_add(&text, "stage%d = %lu %lu %lu\n", stage + 1, kept.stage_played[stage], kept.stage_cleared[stage],
			kept.stage_deaths[stage]);
	for (int esper = 0; esper < ESPERS; esper++)
		file_text_add(&text, "esper_%d = %lu %lu %lu\n", esper, kept.esper_games[esper], kept.esper_best[esper],
			kept.esper_frames[esper]);
	file_text_save(&text, stats_path);
}

void stats_load(const char *path)
{
	char line[256];
	FILE *file;

	snprintf(stats_path, sizeof(stats_path), "%s", path);
	if (!(file = fopen(path, "r")))
		return;
	while (fgets(line, sizeof(line), file))
	{
		char id[64];
		unsigned long a, b, c;
		int number;

		if (sscanf(line, " stage%d = %lu %lu %lu", &number, &a, &b, &c) == 4 && number >= 1 && number <= STAGES)
		{
			kept.stage_played[number - 1] = a;
			kept.stage_cleared[number - 1] = b;
			kept.stage_deaths[number - 1] = c;
		}
		else if (sscanf(line, " esper_%d = %lu %lu %lu", &number, &a, &b, &c) == 4 && number >= 0 && number < ESPERS)
		{
			kept.esper_games[number] = a;
			kept.esper_best[number] = b;
			kept.esper_frames[number] = c;
		}
		else if (sscanf(line, " %63[a-z0-9_] = %lu", id, &a) == 2)
			for (int index = 0; index < COUNTERS; index++)
				if (!strcmp(id, counter_ids[index]))
					kept.counter[index] = a;
	}
	fclose(file);
}

/* ---- the game, watched ---- */

void stats_frame(void)
{
	const game_watch_state *const g = &game_watch;

	if (g->ended && g->counts)
		stats_save();
	if (!g->on || !g->counts)
	{
		last_stage = -1;
		return;
	}
	if (g->begun)
		kept.counter[T_GAMES]++;
	if (g->continued)
		kept.counter[T_CONTINUES]++;
	if (g->stage >= 0 && g->stage != last_stage)
	{
		kept.stage_played[g->stage]++;
		at_least(&kept.counter[R_FURTHEST], (unsigned long)g->stage + 1u);
	}
	last_stage = g->stage;
	if (g->cleared >= 0)
	{
		const int stage = g->cleared;

		kept.counter[T_STAGES_CLEARED]++;
		kept.stage_cleared[stage]++;
		at_least(&kept.counter[R_FURTHEST], (unsigned long)stage + 2u);    /* (7: all cleared) */
		if (stage == STAGES - 1)
		{
			kept.counter[T_ALL_CLEARS]++;
			if (!g->continued_ever)
				kept.counter[T_ALL_1CC]++;
		}
		stats_save();
	}
	at_least(&kept.counter[R_BEST_SCORE], g->score);    /* (the all clear bonus too, in the ending) */
	at_least(&kept.esper_best[g->character], g->score);
	if (!g->playing)
		return;
	kept.counter[T_PLAY_FRAMES]++;
	if (g->play_frames == 1u)
		kept.esper_games[g->character]++;
	kept.esper_frames[g->character]++;
	at_least(&kept.counter[R_BEST_MULTIPLIER], g->best_multiplier);
	at_least(&kept.counter[R_LONGEST_LIFE], g->life_frames);
	if (g->died)
	{
		kept.counter[T_DEATHS]++;
		if (g->stage >= 0)
			kept.stage_deaths[g->stage]++;
	}
	kept.counter[T_EXTENDS] += g->extended;
	kept.counter[T_BARRIERS] += g->barrier_used;
	kept.counter[T_CUBES] += g->cubes_taken;
	kept.counter[T_MARKS] += g->mark_reached != 0u;
	kept.counter[T_POWER_UPS] += g->powered_up;
	if (++since_save >= SAVE_EVERY)
	{
		since_save = 0;
		stats_save();
	}
}

/* ---- the page ---- */

#define LINES_MOST 60

static char labels[LINES_MOST][32], values[LINES_MOST][32];
static bool headings[LINES_MOST];
static int line_count;

static void heading(const char *text)
{
	if (line_count >= LINES_MOST)
		return;
	snprintf(labels[line_count], sizeof(labels[0]), "%s", text);
	headings[line_count++] = true;
}

static void add(const char *label, const char *format, unsigned long value)
{
	if (line_count >= LINES_MOST)
		return;
	snprintf(labels[line_count], sizeof(labels[0]), "%s", label);
	snprintf(values[line_count], sizeof(values[0]), format, value);
	headings[line_count++] = false;
}

static void add_text(const char *label, const char *text)
{
	if (line_count >= LINES_MOST)
		return;
	snprintf(labels[line_count], sizeof(labels[0]), "%s", label);
	snprintf(values[line_count], sizeof(values[0]), "%s", text);
	headings[line_count++] = false;
}

static void add_time(const char *label, unsigned long frames)
{
	const unsigned long seconds = (unsigned long)((unsigned long long)frames * FRAME_USEC / 1000000u);
	char text[32];

	if (seconds >= 3600u)
		snprintf(text, sizeof(text), "%luH %02luM", seconds / 3600u, seconds / 60u % 60u);
	else
		snprintf(text, sizeof(text), "%luM %02luS", seconds / 60u, seconds % 60u);
	add_text(label, text);
}

static void build(void)
{
	line_count = 0;
	heading("TOTALS");
	add("GAMES", "%lu", kept.counter[T_GAMES]);
	add("CONTINUES", "%lu", kept.counter[T_CONTINUES]);
	add_time("PLAY TIME", kept.counter[T_PLAY_FRAMES]);
	add("STAGES CLEARED", "%lu", kept.counter[T_STAGES_CLEARED]);
	add("ALL CLEARS", "%lu", kept.counter[T_ALL_CLEARS]);
	add("1CC ALL CLEARS", "%lu", kept.counter[T_ALL_1CC]);
	add("DEATHS", "%lu", kept.counter[T_DEATHS]);
	add("EXTRA LIVES", "%lu", kept.counter[T_EXTENDS]);
	add("BARRIERS", "%lu", kept.counter[T_BARRIERS]);
	add("CUBES", "%lu", kept.counter[T_CUBES]);
	add("CUBE MARKS", "%lu", kept.counter[T_MARKS]);
	add("POWER-UPS", "%lu", kept.counter[T_POWER_UPS]);
	heading("RECORDS");
	add("BEST SCORE", "%lu0", kept.counter[R_BEST_SCORE]);
	add("BEST MULTIPLIER", "X%lu", kept.counter[R_BEST_MULTIPLIER] ? kept.counter[R_BEST_MULTIPLIER] : 1u);
	add_time("LONGEST LIFE", kept.counter[R_LONGEST_LIFE]);
	if (kept.counter[R_FURTHEST] > (unsigned long)STAGES)
		add_text("FURTHEST", "ALL CLEAR");
	else if (kept.counter[R_FURTHEST])
		add("FURTHEST", "STAGE %lu", kept.counter[R_FURTHEST]);
	heading("STAGES: CLEAR, DEATHS");
	for (int stage = 0; stage < STAGES; stage++)
		if (kept.stage_played[stage])
		{
			char label[16], text[32];

			snprintf(label, sizeof(label), "STAGE %d", stage + 1);
			snprintf(text, sizeof(text), "%lu/%lu  %lu", kept.stage_cleared[stage] % 100000u,
				kept.stage_played[stage] % 100000u, kept.stage_deaths[stage] % 100000u);
			add_text(label, text);
		}
	heading("ESPER: GAMES, BEST SCORE");
	for (int esper = 0; esper < ESPERS; esper++)
		if (kept.esper_games[esper])
		{
			char label[32];

			snprintf(label, sizeof(label), "%s %lu", esper_names[esper], kept.esper_games[esper] % 100000u);
			add(label, "%lu0", kept.esper_best[esper]);
		}
}

int stats_lines(void)
{
	build();
	return line_count;
}

const char *stats_label(int line)
{
	return line >= 0 && line < line_count ? labels[line] : "";
}

const char *stats_value(int line)
{
	return line >= 0 && line < line_count && !headings[line] ? values[line] : NULL;
}
