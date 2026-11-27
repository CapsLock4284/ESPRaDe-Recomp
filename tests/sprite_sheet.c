/* sprite_sheet [FIRST [ROM [WIDTH]]]: Cave68kSDK's picture of ESP Ra.De.'s board without its program: the sprites' graphics
   from code FIRST (hex, 256 pixels a code), each a 16 x 16 sprite drawn by the 013's zooming format, a grid of 20 x
   15 of them at zoom 1, then a row at zoom 1/2 and 2, with a grey palette (sprite_sheet.ppm, the board's own 320 x
   240, not rotated). To see that the 8-bit sprites decode as the board has them before the program runs */
#include "cave/boards.h"
#include "cave/machine.h"
#include "cave/rom_set.h"
#include "cave/video.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
	const unsigned long first = argc > 1 ? strtoul(argv[1], NULL, 16) : 0;
	const char *const rom = argc > 2 ? argv[2] : "rom";
	static uint32_t frame[VIDEO_WIDTH * VIDEO_HEIGHT];
	const char *problem;
	uint16_t *sprite;
	FILE *file;

	cave_board_describe(&cave_board_esprade);
	if ((problem = rom_set_load(rom)) != NULL)
	{
		printf("%s\n", problem);
		return 1;
	}
	cave_reset();
	for (unsigned pen = 0; pen < 0x8000u; pen++)
	{
		/* (xGRB 555: each bank of 256 a ramp of grey, the pen's own value) */
		const unsigned level = (pen & 0xFFu) >> 3;

		cave_board.palette[pen] = (uint16_t)(level << 10 | level << 5 | level);
	}
	sprite = cave_board.sprite_ram;
	if (argc > 3)
	{
		/* (WIDTH: one sprite WIDTH x 16 pixels wide, the screen's height, from FIRST) */
		const unsigned width = (unsigned)atoi(argv[3]);

		sprite[0] = 0;
		sprite[1] = 0;
		sprite[2] = (uint16_t)((first >> 16 & 3u) | 0x0030u);
		sprite[3] = (uint16_t)first;
		sprite[4] = sprite[5] = 0x100;
		sprite[6] = (uint16_t)(width << 8 | 15u);
		goto draw;
	}
	for (unsigned index = 0; index < 20u * 13u; index++)
	{
		sprite[0] = (uint16_t)(index % 20u * 16u);
		sprite[1] = (uint16_t)(index / 20u * 16u);
		sprite[2] = (uint16_t)(((first + index) >> 16 & 3u) | 0x0030u);
		sprite[3] = (uint16_t)(first + index);
		sprite[4] = sprite[5] = 0x100;
		sprite[6] = 0x0101;
		sprite += 8;
	}
	for (unsigned index = 0; index < 8u; index++)
	{
		sprite[0] = (uint16_t)(index * 40u);
		sprite[1] = (uint16_t)(index & 1u ? 208u : 216u);
		sprite[2] = 0x0030u;
		sprite[3] = (uint16_t)(first + index);
		sprite[4] = sprite[5] = index & 1u ? 0x200 : 0x80;
		sprite[6] = 0x0101;
		sprite += 8;
	}
draw:
	video_latch_sprites();
	video_draw(frame);
	if (!(file = fopen("sprite_sheet.ppm", "wb")))
		return 1;
	fprintf(file, "P6 %d %d 255\n", VIDEO_WIDTH, VIDEO_HEIGHT);
	for (int i = 0; i < VIDEO_WIDTH * VIDEO_HEIGHT; i++)
	{
		fputc(frame[i] >> 16 & 255, file);
		fputc(frame[i] >> 8 & 255, file);
		fputc(frame[i] & 255, file);
	}
	fclose(file);
	printf("sprite_sheet.ppm: codes %05lX on\n", first);
	return 0;
}
