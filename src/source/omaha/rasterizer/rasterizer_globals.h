#pragma once
#ifndef __RASTERIZER_GLOBALS_H__
#define __RASTERIZER_GLOBALS_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\threadlib\multithreading\datatypes\lockfree_event_queue.h"
#include "foundation\threadlib\multithreading\datatypes\lockfree_event_fifo.h"

/* ---------- constants */

/* ---------- definitions */

enum e_profiler_pulse_types
{
    _profiler_pulse_vblank = 3,
};

struct s_rasterizer_timing_data
{
    __int64 tick_index;               // 0x00
    __int64 input_collection_time;    // 0x08
    __int64 input_adjustment_time;    // 0x10
    __int64 publishing_start_time;    // 0x18
    __int64 publishing_end_time;      // 0x20
    __int64 render_start_time;        // 0x28
    __int64 render_end_time;          // 0x30
    __int64 present_start_time;       // 0x38
    __int64 present_end_time;         // 0x40
    __int64 target_vblank_index;      // 0x48
    __int64 throttle_vblank_overrun;  // 0x50
    __int64 swap_vblank_overrun;      // 0x58
    __int64 swap_index;               // 0x60
};

struct s_rasterizer_timing_event : public s_synchronized_list_entry
{
    s_rasterizer_timing_data data;    // 0x08
};

struct s_rasterizer_timing_fifo_event
{
    s_synchronized_list_entry list_entry; // 0x00
    s_rasterizer_timing_data data;        // 0x08
};

struct __declspec(align(32)) s_rasterizer_globals
{
    c_synchronized_int64 vblank_index;                               // 0x00
    c_synchronized_int64 flip_vblank_index;                          // 0x08
    c_synchronized_int32 most_recent_delta;                          // 0x10
    c_synchronized_int32 most_recent_swap_index;                     // 0x14
    c_synchronized_int32 most_recent_input_adjustment_milliseconds;  // 0x18
    c_synchronized_int32 most_recent_total_input_lag_milliseconds;   // 0x1C
    c_synchronized_int32 most_recent_camera_input_lag_milliseconds;  // 0x20
    long volatile next_flip_delta_index;                             // 0x24
    long volatile flip_deltas[15];                                   // 0x28
    unsigned long flip_index;                                        // 0x64
    long presentation_interval;                                      // 0x68
    bool initialized;                                                // 0x6C
    bool gpu_crashed;                                                // 0x6D
    __int64 render_begin_timestamp;                                  // 0x70
    __int64 render_end_timestamp;                                    // 0x78
};

struct __declspec(align(32)) s_rasterizer_timing_globals
{
    s_rasterizer_timing_data published_time_set;                              // 0x0000
    t_event_queue<s_rasterizer_timing_event, 45> published_time_set_queue;    // 0x0080
    t_event_fifo<s_rasterizer_timing_fifo_event, 4> pending_time_set_queue;   // 0x1460
    c_synchronized_int32 pending_time_set_count;                              // 0x1640
    s_rasterizer_timing_data next_time_set;                                   // 0x1648
};

/* ---------- prototypes */

extern void rasterizer_globals_initialize(void);
extern void rasterizer_globals_vblank_callback(unsigned long swap_index);
extern float rasterizer_get_most_recent_delta(void);
extern unsigned long rasterizer_get_most_recent_swap_index(void);
extern long rasterizer_get_most_recent_input_adjustment_milliseconds(void);
extern long rasterizer_get_most_recent_total_input_lag_milliseconds(void);
extern long rasterizer_get_most_recent_camera_input_lag_milliseconds(void);
extern float rasterizer_get_average_frame_delta(void);
extern void rasterizer_render_debug_frame_deltas(void);
extern __int64 rasterizer_get_vblank_index(void);
extern void rasterizer_get_z_planes(float * z_near, float * z_far);
extern void rasterizer_reset_global_z_planes(void);
extern bool rasterizer_screenshot_in_progress(void);
extern bool rasterizer_multiple_page_screenshot_in_progress(void);
extern float rasterizer_screenshot_mipmap_lod_bias(void);
extern double rasterizer_time_get(void);
extern float rasterizer_time_get_cyclic(float phase, float period);
extern long rasterizer_presentation_interval_to_d3d(long interval);
extern void rasterizer_set_presentation_interval(long interval);
extern long rasterizer_get_presentation_interval(void);
extern long rasterizer_get_d3d_presentation_interval(void);
extern long rasterizer_get_vblank_interval(void);
extern void rasterizer_lag_timing_mark_render_start(void);
extern void rasterizer_lag_timing_mark_input_adjustment(__int64 adjustment_time);
extern void rasterizer_lag_timing_mark_render_end(void);
extern void rasterizer_lag_timing_mark_render_present(__int64 target_display_vblank);
extern long rasterizer_lag_timing_get_gamestate_delay(void);
extern void rasterizer_lag_timing_render_debug(void);
extern void rasterizer_export_published_time_stats(void);
extern long saved_film_manager_get_current_tick_estimate(void);

extern unsigned long system_milliseconds(void);
extern float screenshot_mipmap_lod_bias(void);
extern void profiler_notify_pulse(e_profiler_pulse_types pulse_type);
extern void profiler_export_io_message(char const * format, ...);
extern "C" void PIXAddNamedCounter(float value, char const * name, ...);

/* ---------- globals */

extern long const k_default_render_resolution_x;
extern long const k_default_render_resolution_y;
extern long g_rasterizer_window_stack_top;
extern float global_z_near;
extern float global_z_far;
extern bool display_lag_times;
extern s_rasterizer_globals rasterizer_globals;
extern s_rasterizer_timing_globals g_rasterizer_timing_globals;

/* ---------- public code */

#endif // __RASTERIZER_GLOBALS_H__
