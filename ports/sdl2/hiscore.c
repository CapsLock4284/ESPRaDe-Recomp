/**
 *    Name:        hiscore.c
 *    Description: the high score table kept in a file (hiscore.h)
 *    Version:     0.1.0 (draft)
 *    Created:     17-11-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's, with ESP Ra.De.'s table (hiscore.h). The file: "ESHISC01", then the table's 84 bytes as the
 *    game has them.
 */
#include "hiscore.h"
#include "file_save.h"
#include "paths.h"

#include "cave/machine.h"
#include "cave/program.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define TABLE       0x1023B0u
#define TABLE_SIZE  0x54u           /* to $102403 */
#define HUD_HIGH    0x1022ECu       /* the HIGH the game shows: a BCD long */
#define NO_GAME     0x102409u       /* $80 in the attract mode and on the title, 0 in a game */
#define GAME_MODE   0x10240Au       /* 0xB the player select */

static const char magic[8] = { 'E', 'S', 'H', 'I', 'S', 'C', '0', '1' };

/* the default scores, BCD (as the game counts them: shown with a 0 after): what the game's boot (0421D4) writes */
static const uint32_t default_scores[5] = { 0x300000u, 0x250000u, 0x200000u, 0x150000u, 0x100000u };

static char path[1024];
static uint8_t file_data[TABLE_SIZE];   /* the file's table, as the game's bytes */
static bool have_file;
static uint8_t saved[TABLE_SIZE];       /* the table as last saved (or put back) */
static bool pending = true;             /* waiting for the game to set its table up */
static bool restored;                   /* the file's table was put back this boot: the table may be saved */

static void read_table(uint8_t *out)
{
	for (uint32_t at = 0; at < TABLE_SIZE; at++)
		out[at] = *cave_work_ram_byte(TABLE + at);
}

static uint32_t long_at(uint32_t address)
{
	uint32_t value = 0;

	for (uint32_t at = 0; at < 4u; at++)
		value = value << 8 | *cave_work_ram_byte(address + at);
	return value;
}

static bool defaults_set(void)
{
	for (int entry = 0; entry < 5; entry++)
		if (long_at(TABLE + 4u * (uint32_t)entry) != default_scores[entry])
			return false;
	return long_at(HUD_HIGH) == default_scores[0];
}

const char *hiscore_open(const char *file_path)
{
	FILE *file;
	uint8_t header[sizeof(magic)];

	if (file_path)
		snprintf(path, sizeof(path), "%s", file_path);
	else
		snprintf(path, sizeof(path), "%sesprade.hiscore", paths_folder());
	have_file = false;
	if (!(file = fopen(path, "rb")))
		return NULL;
	if (fread(header, 1, sizeof(header), file) != sizeof(header) || memcmp(header, magic, sizeof(magic))
			|| fread(file_data, 1, TABLE_SIZE, file) != TABLE_SIZE)
	{
		fclose(file);
		return "not a ESP Ra.De. high score file: the game's defaults are used (and saved over it)";
	}
	fclose(file);
	have_file = true;
	return NULL;
}

void hiscore_reset(void)
{
	pending = true;
	restored = false;
}

const unsigned char *hiscore_table(void)
{
	return have_file ? file_data : NULL;
}

void hiscore_use_table(const unsigned char *table)
{
	path[0] = '\0';
	have_file = table != NULL;
	if (table)
		memcpy(file_data, table, TABLE_SIZE);
}

bool hiscore_between_games(void)
{
	/* (or the player select: a game can start from the ranking after a game over, without the attract mode between) */
	return (*cave_work_ram_byte(NO_GAME) & 0x80u) != 0 || (*cave_work_ram_byte(GAME_MODE) << 8
		| *cave_work_ram_byte(GAME_MODE + 1u)) == 0xBu;
}

static void save(const uint8_t *table)
{
	uint8_t bytes[sizeof(magic) + TABLE_SIZE];

	memcpy(file_data, table, TABLE_SIZE);
	have_file = true;
	memcpy(saved, table, TABLE_SIZE);
	if (!path[0])
		return;    /* (a table given, not a file's) */
	/* (written by file_save's helper: the frame doesn't wait for the disk) */
	memcpy(bytes, magic, sizeof(magic));
	memcpy(bytes + sizeof(magic), file_data, TABLE_SIZE);
	file_save(path, bytes, sizeof(bytes));
}

/* #1's score as the game's HIGH */
static void put_high_back(void)
{
	for (uint32_t at = 0; at < 4u; at++)
		*cave_work_ram_byte(HUD_HIGH + at) = file_data[at];
}

static void put_table_back(bool high_too)
{
	uint32_t high = 0;

	if (!restored || !have_file)
		return;
	for (uint32_t at = 0; at < TABLE_SIZE; at++)
		*cave_work_ram_byte(TABLE + at) = file_data[at];
	/* the HIGH: the file's #1, or (a game going on) the player's score already over it */
	for (uint32_t at = 0; at < 4u; at++)
		high = high << 8 | file_data[at];
	if (high_too || long_at(HUD_HIGH) < high)
		put_high_back();
	read_table(saved);
}

void hiscore_state_loaded(void)
{
	put_table_back(false);
}

void hiscore_game_not_kept(void)
{
	put_table_back(true);
}

void hiscore_frame(bool enabled, bool saving)
{
	uint8_t table[TABLE_SIZE];

	if (pending)
	{
		/* (the boot clears the memory, then the game writes its defaults, once) */
		if (!defaults_set())
			return;
		pending = false;
		if (!enabled)
			return;    /* (this boot's table is the game's own: it is not saved) */
		if (have_file)
		{
			for (uint32_t at = 0; at < TABLE_SIZE; at++)
				*cave_work_ram_byte(TABLE + at) = file_data[at];
			put_high_back();
		}
		read_table(saved);
		restored = true;
		return;
	}
	if (!enabled || !restored || !saving || program_frame_lagged())
		return;    /* (a frame of slowdown: the table may be half written) */
	read_table(table);
	if (memcmp(table, saved, TABLE_SIZE))
		save(table);
}
