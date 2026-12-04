/**
 *    Name:        later.c
 *    Description: the parts of DoDonPachi Recomp's port not yet made for ESP Ra.De., as nothing: the achievements,
 *                 the statistics, training, the hitbox, the port's own cheats and --playtest. Each needs the game's
 *                 memory watched its own way (game_memory.h has what is known so far); their headers are DoDonPachi
 *                 Recomp's, kept so the port around them stays the same
 *    Version:     0.1.0 (draft)
 *    Created:     28-11-2026
 *    Modified:    04-12-2026
 *
 *    license:BSD-3-Clause
 *    The menus don't offer them (menu.c), and the settings' hitbox, aura and bullets are always off (main.c). The
 *    side panels are made (widgets.c, gadgets.c: 04-12-2026).
 */
#include "achievements.h"
#include "game_watch.h"
#include "hitbox.h"
#include "own_cheats.h"
#include "playtest.h"
#include "stats.h"
#include "training.h"

#include <string.h>

/* ---- achievements.h ---- */
void achievements_load(const char *path) { (void)path; }
void achievements_frame(bool counts) { (void)counts; }
const char *achievements_next_shown(void) { return NULL; }
int achievements_waiting(void) { return 0; }
int achievements_count(void) { return 0; }
int achievements_done(void) { return 0; }
const char *achievements_name(int index) { (void)index; return ""; }
const char *achievements_text(int index) { (void)index; return ""; }
const char *achievements_date(int index) { (void)index; return NULL; }
int achievements_find(const char *id) { (void)id; return -1; }
bool achievements_goal(int index, achievement_goal *out) { (void)index; (void)out; return false; }

/* ---- game_watch.h ---- */
game_watch_state game_watch;
void game_watch_frame(bool counts) { (void)counts; }
void game_watch_reset(void) { memset(&game_watch, 0, sizeof(game_watch)); }

/* ---- hitbox.h ---- */
void hitbox_record(void) {}
void hitbox_draw(uint32_t *picture, int frames_ago, bool hitboxes, bool auras, bool bullets)
{
	(void)picture; (void)frames_ago; (void)hitboxes; (void)auras; (void)bullets;
}

/* ---- own_cheats.h ---- */
void own_cheats_add(void) {}

/* ---- playtest.h ---- */
bool playtest_choose(const char *which) { (void)which; return false; }
void playtest_begin(const char *path, int version) { (void)path; (void)version; }
unsigned playtest_inputs(void) { return 0; }
int playtest_frame(void) { return PLAYTEST_FAILED; }
const char *playtest_status(void) { return ""; }
const char *playtest_finish(double seconds, bool stopped_by_player) { (void)seconds; (void)stopped_by_player; return ""; }
const char *playtest_summary(void) { return "not yet made for ESP Ra.De."; }

/* ---- stats.h ---- */
void stats_load(const char *path) { (void)path; }
void stats_save(void) {}
void stats_frame(void) {}
int stats_lines(void) { return 0; }
const char *stats_label(int line) { (void)line; return ""; }
const char *stats_value(int line) { (void)line; return NULL; }

/* ---- training.h ---- */
const char *training_prepare(const training_setup *setup) { (void)setup; return "training is not made for ESP Ra.De. yet"; }
int training_place(int stage, int point) { (void)stage; return point; }
const char *training_name(const training_setup *setup) { (void)setup; return ""; }
int training_on_pace(int stage, int point) { (void)stage; (void)point; return 0; }
int training_lives(void) { return 0; }
