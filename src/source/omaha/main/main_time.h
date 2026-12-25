#pragma once
#ifndef __MAIN_TIME_H__
#define __MAIN_TIME_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void main_time_restore(long game_state_proc_flags);
extern void main_time_reset(void);

/* ---------- globals */

extern bool debug_disable_frame_rate_throttle;
extern bool display_framerate;

/* ---------- public code */

#endif // __MAIN_TIME_H__
