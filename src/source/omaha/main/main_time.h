#pragma once
#ifndef __MAIN_TIME_H__
#define __MAIN_TIME_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void main_time_restore(long game_state_proc_flags);
extern void main_time_reset(void);
extern __int64 main_time_get_absolute(void);
extern long main_time_get_absolute_rate(void);
extern float main_time_compute_frame_rate_average(void);

extern void main_time_frame_rate_display(void);
extern bool main_time_halted(void);
extern __int64 main_time_get_input_collection_time(void);
extern __int64 main_time_get_publishing_start_time(void);
extern __int64 main_time_get_publishing_end_time(void);

/* ---------- globals */

extern bool debug_disable_frame_rate_throttle;
extern bool display_framerate;

/* ---------- public code */

#endif // __MAIN_TIME_H__
