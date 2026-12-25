#pragma once
#ifndef __GAME_TIME_H__
#define __GAME_TIME_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long game_time_get(void);
extern float game_ticks_to_seconds(float ticks);
extern long game_seconds_to_ticks_round(float seconds);
extern bool game_time_initialized(void);
extern bool game_time_get_paused(void);
extern float game_time_get_speed(void);
extern float game_tick_length(void);
extern long game_tick_rate(void);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_TIME_H__
