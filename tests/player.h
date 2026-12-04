/* The test player's inputs for the board's VBLANK 'frame' (active high: CAVE_UP 0x01, DOWN 0x02, LEFT 0x04, RIGHT
   0x08, BUTTON1 0x10, BUTTON2 0x20, START 0x80, COIN 0x100), by the frame alone: the same in tests/slowdown_check.c
   and tools/cref/cref_timed.cpp (included as the body of their player_inputs), whatever the game does. Every 600
   VBLANKs a coin and Start; between them, the shot tapped (and held a while: the laser), sweeping left and right.
   TWO=1 (the environment): player 2 too, its inputs in the high 16 bits (IN1): a second coin after the first, its
   Start after player 1's, then its own fire, sweeping the other way and down now and then (02-12-2026: the two
   players' game compared). Without it, the high bits are 0: IN1 as before */
unsigned held = 0, second = 0;
const unsigned long long in_cycle = frame % 600u;
const int two = getenv("TWO") != 0;

if (in_cycle >= 100u && in_cycle < 104u)
	held = 0x0100u;
else if (two && in_cycle >= 120u && in_cycle < 124u)
	held = 0x0100u;    /* (the second credit) */
else if (in_cycle >= 160u && in_cycle < 164u)
	held = 0x0080u;
else
{
	held = (frame / 2u) % 2u ? 0x0010u : 0u;
	if ((frame / 240u) % 4u == 3u)
		held |= 0x0010u;
	held |= (frame / 90u) % 2u ? 0x0004u : 0x0008u;
	if ((frame / 45u) % 3u == 0u)
		held |= 0x0001u;
}
if (two)
{
	if (in_cycle >= 180u && in_cycle < 184u)
		second = 0x0080u;
	else if (in_cycle < 100u || in_cycle >= 190u)
	{
		second = (frame / 3u) % 2u ? 0x0010u : 0u;
		second |= (frame / 70u) % 2u ? 0x0008u : 0x0004u;
		if ((frame / 50u) % 3u == 1u)
			second |= 0x0002u;
	}
}
return held | second << 16;
