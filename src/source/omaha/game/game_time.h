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
extern float game_seconds_to_ticks_real(float seconds);
extern bool game_time_initialized(void);
extern bool game_time_get_paused(void);
extern float game_time_get_speed(void);
extern float game_time_get_safe_in_seconds(void);
extern void game_time_set_speed(float speed);
extern float game_tick_length(void);
extern long game_tick_rate(void);
extern long game_ticks_to_seconds_ceil(long ticks);
extern long game_seconds_integer_to_ticks(int seconds);
extern long game_seconds_integer_to_ticks(long seconds);


extern void game_time_render_debug(void);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_TIME_H__
