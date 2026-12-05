/**
 *    Name:        hitbox.h
 *    Description: the espers' hitboxes shown over the picture (a white glowing dot, the box the game itself tests the
 *                 enemies' bullets against), and the enemies' bullets' points
 *    Version:     0.1.0 (draft)
 *    Created:     18-11-2026
 *    Modified:    04-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's, made again for ESP Ra.De. The game's test (func_005E8E, for each esper in play: its callers
 *    in src/game_01.c): a bullet's point (the bullets from $106E5C, $40 bytes each: 201 of them, 301 while
 *    $10DC7A is set, five a pass of its loop) against the esper's box, from its record (player 1 at $10270A, player 2
 *    at $10275A): position +02 (along the board's x: up the cabinet's screen) and +04 (the board's y:
 *    across it), in 64ths of a pixel; the box reaches +10 above +02 and +12 below it, +14 above +04 and +16 below it
 *    (seen: 4 and 3 pixels, 1 and 3: a box of about 8 x 5). An esper is in play while bit 15 of its word +00 is set.
 *    The bullets (BULLETS): each one's point, +02 and +04 as the esper's, drawn while its +00 has bit 15 (in play)
 *    and none of bits 14, 12, 11 and 8 (the test's mask: $59 on the top byte; a bullet with one of them is passed
 *    over). Checked on the test player's pictures: the box on the esper's middle, the points on the bullets.
 *    The sprites shown are two frames behind the game's memory (three with arcade timing, as DoDonPachi's), so what
 *    is drawn is the boxes of the frame the esper shown is from. No aura: ESP Ra.De. has no laser aura.
 */
#ifndef ESPRADE_HITBOX_H
#define ESPRADE_HITBOX_H

#include <stdbool.h>
#include <stdint.h>

/* After each of the game's frames (its sprites latched): both ships' boxes and auras, kept for a few frames */
void hitbox_record(void);

/* The boxes of 'frames_ago' frames ago drawn on 'picture' (240 x 320, as the cabinet shows it): the hitboxes, the
   auras, the bullets' points, as asked */
void hitbox_draw(uint32_t *picture, int frames_ago, bool hitboxes, bool auras, bool bullets);

#endif
