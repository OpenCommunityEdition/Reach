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


extern void main_time_initialize(void);
extern float main_time_update(void);
extern long main_time_get_vblank_rate(void);
extern long main_time_get_native_tick_rate(void);
extern __int64 main_time_get_absolute_milliseconds(void);
extern void main_time_throttle(__int64 target_vblank_index);
extern bool main_time_running_at_infinite_framerate(void);
extern bool main_time_is_throttled(void);
extern void main_time_frame_rate_debug(void);
extern void main_time_mark_input_collection_time(void);
extern void main_time_mark_publishing_start_time(void);
extern void main_time_mark_publishing_end_time(void);
extern long main_time_get_time_since_input_collection(__int64 time);
extern __int64 main_time_get_target_display_vblank_index(void);
extern long main_time_get_current_frame_rate(void);
extern void main_time_reset_framerate_datamining(void);
extern void main_time_update_framerate_datamining(void);

#endif // __MAIN_TIME_H__
