/* slowdown_check VBLANKS: the port (its timing: the arcade's slowdown) from the power on, played by tests/player.h
   (the same inputs as tools/cref/cref_timed --play, by the VBLANK alone), for VBLANKS of the board's frames. Writes a
   line per frame of the game as it comes to its wait, "game_frame vblank hash" (slowdown_waits.txt), as cref_timed
   --waits writes the original's on MAME's 68000, by the same rule; and counts the VBLANKs lagged (no frame of the game
   since the last one: slowdown). Compare with tests/slowdown_compare.py:
     cref_timed --rom rom/esprade.zip --frames 18000 --play --waits mame_waits.txt
     slowdown_check 18000
     python3 tests/slowdown_compare.py mame_waits.txt slowdown_waits.txt
   NOPLAY=1: no inputs (the attract mode, as cref_timed without --play). TWO=1: player 2 too (tests/player.h; cref_timed
   the same). INVINCIBLE=1: player 1 kept
   from harm from VBLANK 1,500 ($102748, the time without harm after a life, held at $80; cref_timed the same).
   CYCLELOG=FILE: each game frame's cycle as it comes to its wait (cref_timed CYCLELOG the same).
   DUMPFRAME=N: the board's memories at game frame N's wait in port_dump.bin (cref_timed's: mame_dump.bin).
   RAMLOG=FILE RAMFROM=A RAMTO=B: the work RAM at the waits of game frames A to B, 64 KB each, in FILE.
   SHOTS=N: the picture every N VBLANKs (shot_NNNNNN.ppm; it draws only: the run is the same) */
#include "cave/board.h"
#include "cave/boards.h"
#include "cave/machine.h"
#include "cave/program.h"
#include "cave/rom_set.h"
#include "cave/sound.h"
#include "cave/video.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define READY 0x1011BAu    /* bit 0: the frame made ready for the interrupt (wait_for_frame, 04F35E) */

static unsigned player_inputs(uint64_t frame)
{
#include "player.h"
}

static FILE *waits;

/* the VBLANKs come by the start of the instruction the program is at (every 278,016 cycles from the power on), as
   cref_timed counts them: the runtime has a VBLANK that comes part way into an instruction come at the instruction's
   end, so its count (cave_board.frame) is one short there until then */
extern uint64_t m68k_time;

static uint64_t vblanks_by_now(void)
{
	/* (the VBLANKs a lead early, as the runtime has them: cave/program.h's program_set_vblank_lead) */
	const uint64_t lead = program_vblank_lead()
		? (uint64_t)cave_board_description->vblank_lead_usec * (CAVE_CPU_CLOCK / 1000000u) : 0u;

	return (m68k_time + lead) / ((uint64_t)CAVE_CPU_CLOCK * CAVE_FRAME_USEC / 1000000u);
}
static uint64_t game_frames;
static bool arrived;

static void at_wait(void)
{
	/* (a wait the program has made ready, once: cref_timed's rule) */
	if (arrived || !(*(uint16_t *)cave_work_ram_at(READY, 2) & 1u))
		return;
	arrived = true;
	game_frames++;
	{
		static FILE *cycles;
		if (!cycles && getenv("CYCLELOG"))
			cycles = fopen(getenv("CYCLELOG"), "w");
		if (cycles)
			fprintf(cycles, "%" PRIu64 " %" PRIu64 "\n", game_frames, m68k_time);
	}
	if (getenv("DUMPFRAME") && game_frames == strtoull(getenv("DUMPFRAME"), NULL, 10))
		cave_dump("port_dump.bin");
	if (getenv("RAMLOG") && game_frames >= strtoull(getenv("RAMFROM") ? getenv("RAMFROM") : "0", NULL, 10)
			&& game_frames <= strtoull(getenv("RAMTO") ? getenv("RAMTO") : "0", NULL, 10))
	{
		/* (a probe: the work RAM at each game frame's wait from RAMFROM to RAMTO, 64 KB a frame, one after another) */
		static FILE *ram;
		if (!ram)
			ram = fopen(getenv("RAMLOG"), "wb");
		for (uint32_t address = CAVE_WORK_RAM; ram && address < CAVE_WORK_RAM + CAVE_WORK_RAM_SIZE; address++)
			fputc(*cave_work_ram_byte(address), ram);
	}
	if (waits)
		fprintf(waits, "%" PRIu64 " %" PRIu64 " %016" PRIx64 "\n", game_frames, vblanks_by_now(), cave_state_hash());
}


/* IRQLOG=FILE (a probe): each read of the interrupt's cause, "cycle vblank_began word value" */
static FILE *irq_log;
static void log_cause(uint32_t word, uint16_t value)
{
	if (irq_log)
		fprintf(irq_log, "%llu %llu %u %x\n", (unsigned long long)m68k_time, (unsigned long long)cave_board.vblank_began, (unsigned)word, (unsigned)value);
}

/* PROBELOG=FILE (a probe, for hand-placed probe_at calls in src/): "NAME cycle" */
static FILE *probe_log;
void probe_at(const char *name)
{
	extern uint64_t m68k_time;
	if (probe_log)
		fprintf(probe_log, "%s %llu\n", name, (unsigned long long)m68k_time);
}

/* WRITELOG=FILE (a probe): each write to the board's devices, "cycle address data mask" */
static FILE *write_log;
static void log_write(uint32_t address, uint16_t data, uint16_t mask)
{
	if (write_log)
		fprintf(write_log, "%llu %06x %04x %04x\n", (unsigned long long)m68k_time, (unsigned)address, (unsigned)data, (unsigned)mask);
}

int main(int argc, char **argv)
{
	const uint64_t vblanks = argc > 1 ? strtoull(argv[1], NULL, 10) : 18000;
	const char *const rom = argc > 2 ? argv[2] : "rom/esprade.zip";
	const char *problem;
	uint64_t lagged = 0;

	irq_log = getenv("IRQLOG") ? fopen(getenv("IRQLOG"), "w") : NULL;
	cave_irq_cause_read = log_cause;
	probe_log = getenv("PROBELOG") ? fopen(getenv("PROBELOG"), "w") : NULL;
	write_log = getenv("WRITELOG") ? fopen(getenv("WRITELOG"), "w") : NULL;
	cave_write_seen = log_write;
	cave_board_describe(&cave_board_esprade);
	/* (VERSION=1: the Japanese set's program, espradej's, as cref_timed's VERSION) */
	if ((problem = rom_set_load_version(rom, getenv("VERSION") ? atoi(getenv("VERSION")) : 0)) != NULL
			|| (problem = program_start()) != NULL)
	{
		printf("%s\n", problem);
		return 1;
	}
	waits = fopen("slowdown_waits.txt", "w");
	program_at_wait = at_wait;
	cave_board.in0 = cave_board.in1 = 0xFFFFu;
	while (cave_board.frame < vblanks)
	{
		program_run_frame();
		cave_sound_drop();
		if (!arrived && cave_board.frame > 1u)
			lagged++;
		arrived = false;
		cave_board.in0 = (uint16_t)~(getenv("NOPLAY") ? 0u : player_inputs(cave_board.frame));
		cave_board.in1 = (uint16_t)~(getenv("NOPLAY") ? 0u : player_inputs(cave_board.frame) >> 16);    /* (TWO=1) */
		if (getenv("INVINCIBLE") && cave_board.frame > 1500u)
			*cave_work_ram_byte(0x102748u) = 0x80u;    /* (player 1's time without harm after a life: held) */
		if (getenv("SHOTS") && cave_board.frame % strtoull(getenv("SHOTS"), NULL, 10) == 0u)
		{
			/* (a probe: the picture every SHOTS VBLANKs, shot_NNNNNN.ppm, as the cabinet shows it) */
			static uint32_t screen[VIDEO_WIDTH * VIDEO_HEIGHT], turned[VIDEO_WIDTH * VIDEO_HEIGHT];
			char name[32];
			FILE *file;

			video_latch_sprites();
			video_draw(screen);
			video_rotated(screen, turned);
			snprintf(name, sizeof(name), "shot_%06" PRIu64 ".ppm", cave_board.frame);
			if ((file = fopen(name, "wb")) != NULL)
			{
				fprintf(file, "P6 %d %d 255\n", VIDEO_HEIGHT, VIDEO_WIDTH);
				for (int i = 0; i < VIDEO_WIDTH * VIDEO_HEIGHT; i++)
				{
					fputc(turned[i] >> 16 & 255, file);
					fputc(turned[i] >> 8 & 255, file);
					fputc(turned[i] & 255, file);
				}
				fclose(file);
			}
		}
	}
	if (waits)
		fclose(waits);
	printf("vblanks %" PRIu64 ", game frames %" PRIu64 ", lagged %" PRIu64 "\n", vblanks, game_frames, lagged);
	return 0;
}
