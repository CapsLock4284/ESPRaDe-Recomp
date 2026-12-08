/**
 *    Name:        training.h
 *    Description: the main menu's TRAINING: the game started straight at a chosen place (a stage's start or its
 *                 boss), the stage chosen by its place in the order the esper plays them, with the esper, its power
 *                 and its barrier chosen, as a save state to go back to
 *    Version:     0.1.0 (draft)
 *    Created:     07-12-2026
 *
 *    license:BSD-3-Clause
 *    DoDonPachi Recomp's training (ports/sdl2/training.h), made again for ESP Ra.De. The order matters there (the
 *    owner, 05-12-2026: a stage played first is not the one it is played second or third): each esper plays its own
 *    stage first (A Houoh High School Yusuke's, B the Shopping Mall at Night J-B 5th's, C the Bay Area Irori's), then
 *    the other two in one of two orders (the program's table at $4FCA, a pointer for each esper to its two lists of
 *    5: the arcade takes the list at random, or as button B or C held at the player select says), then stages 4-6 the
 *    same for all. The game keeps the stage being played ($102566), its place in the order ($1025A6: the stages are
 *    harder later in it) and a pointer to the next in the list ($1025A8). So a place is reached as the game itself
 *    would: run unseen from the board's reset, a coin and Start, the esper chosen, and as the game's play begins the
 *    pointer set to the order chosen and each stage cleared at once as it begins (its byte at $102408 set as by its
 *    boss going down), until the place's: the game's own clear sets each next one up, its intro, graphics and place
 *    in the order, as in a game played through (checked: each stage's music, its picture and its boss's coming).
 *    The boss: from its WARNING, as the boss's music (#7) begins, the esper kept from harm and not firing on the
 *    way. There the run is made a fresh one: score 0 (the HUD's digits blanked with it), the lives, the next extra
 *    life and the cubes as a game starts, the power and barrier chosen, a moment without harm.
 */
#ifndef ESPRADE_TRAINING_H
#define ESPRADE_TRAINING_H

#include <stdbool.h>

/* the places in a stage: its start, its boss (from its WARNING). TRAINING_TRUE_LAST: DoDonPachi's, none here */
enum { TRAINING_START, TRAINING_BOSS, TRAINING_TRUE_LAST, TRAINING_POINTS };

/* the stage choices: by their place in the order, the 2nd and 3rd each one of the other two stages (which also
   decides the order): 0 the 1st, 1-2 the 2nd, 3-4 the 3rd, 5-7 the 4th to the 6th */
#define TRAINING_STAGES 8
#define TRAINING_AREA_7 -1          /* (DoDonPachi's 2-7: none here) */
#define TRAINING_MAX_POWER 4        /* the power: 0-3 levels 1-4, 4 MAX */
#define TRAINING_POWER_ON_PACE 5    /* (DoDonPachi's: not offered here) */

typedef struct
{
	int stage;                  /* 0-7: a stage choice (above) */
	int point;                  /* TRAINING_START, TRAINING_BOSS */
	int ship;                   /* the esper, 0-2: Yusuke, J-B 5th, Irori */
	bool laser;                 /* (DoDonPachi's style: none here) */
	int power;                  /* 0-4: the shot's and the power shot's level, 1-4 and MAX */
	bool max_bombs;             /* the barrier full; else as a game starts */
} training_setup;

/* The game run to the place: NULL (the game is there, between frames: the port saves its state), or what went
   wrong. The game is reset first */
const char *training_prepare(const training_setup *setup);

/* The place a stage has for 'point' (START or BOSS) */
int training_place(int stage, int point);

/* A stage choice for an esper, for the menu ("2ND  BAY AREA", "5TH") */
const char *training_stage_text(int esper, int stage);

/* The place's name for the screen ("3RD STAGE  MALL BOSS") */
const char *training_name(const training_setup *setup);

/* (DoDonPachi's ON PACE: MAX here) */
int training_on_pace(int stage, int point);

/* Player 1's lives left (the one in play counted): a miss is when they go down (retry on miss) */
int training_lives(void);

#endif
