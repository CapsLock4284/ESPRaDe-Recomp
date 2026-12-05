/**
 *    Name:        later.c
 *    Description: the parts of DoDonPachi Recomp's port not yet made for ESP Ra.De., as nothing: training and
 *                 --playtest. Each needs the game's memory watched its own way
 *                 (game_memory.h has what is known so far); their headers are DoDonPachi Recomp's, kept so the port
 *                 around them stays the same
 *    Version:     0.1.0 (draft)
 *    Created:     28-11-2026
 *    Modified:    05-12-2026
 *
 *    license:BSD-3-Clause
 *    The menus don't offer them (menu.c). Made since: the side panels (widgets.c, gadgets.c), the hitbox and the
 *    bullets' points (hitbox.c) and the port's own cheats (own_cheats.c), 04-12-2026; the achievements, the
 *    statistics and the game watched (achievements.c, stats.c, game_watch.c), 05-12-2026; the aura has none (main.c).
 */
#include "playtest.h"
#include "training.h"

/* ---- playtest.h ---- */
bool playtest_choose(const char *which) { (void)which; return false; }
void playtest_begin(const char *path, int version) { (void)path; (void)version; }
unsigned playtest_inputs(void) { return 0; }
int playtest_frame(void) { return PLAYTEST_FAILED; }
const char *playtest_status(void) { return ""; }
const char *playtest_finish(double seconds, bool stopped_by_player) { (void)seconds; (void)stopped_by_player; return ""; }
const char *playtest_summary(void) { return "not yet made for ESP Ra.De."; }

/* ---- training.h ---- */
const char *training_prepare(const training_setup *setup) { (void)setup; return "training is not made for ESP Ra.De. yet"; }
int training_place(int stage, int point) { (void)stage; return point; }
const char *training_name(const training_setup *setup) { (void)setup; return ""; }
int training_on_pace(int stage, int point) { (void)stage; (void)point; return 0; }
int training_lives(void) { return 0; }
