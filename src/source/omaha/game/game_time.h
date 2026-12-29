#pragma once
#ifndef __GAME_TIME_H__
#define __GAME_TIME_H__

/* ---------- headers */

#include "foundation\baselib\multithreading\primitives\synchronized_list_windows.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_time_pause_reason
{
    _game_time_pause_recursion_lock_internal = 0,
    _game_time_pause_debug = 1,
    _game_time_pause_ui = 2,
    _game_time_pause_controller0_removal = 3,
    _game_time_pause_controller1_removal = 4,
    _game_time_pause_controller2_removal = 5,
    _game_time_pause_controller3_removal = 6,
    _game_time_pause_xbox_guide_ui = 7,
    _game_time_pause_postgame = 8,
    k_game_time_pause_reason_count = 9
};

/* ---------- definitions */

struct game_time_globals_definition
{
    bool initialized;
    c_flags_no_init<e_game_time_pause_reason, unsigned short, k_game_time_pause_reason_count> paused_flags;
    short tick_rate;
    float tick_length;
    long time;
    float speed;
    float leftover_ticks;
    float rate_scale_timer;
    float rate_scale_duration;
    float rate_scale_initial;
    float rate_scale_final;
    long game_message_tick;
    unsigned long last_vblank_slip_time;
    unsigned long last_bias_reset_time;
    float game_time_bias;
    float average_game_ticks_limit;
};

struct s_game_time_statistics
{
    struct _iobuf * file;
    bool active;
    bool reset;
    bool first_line;
    unsigned long last_milliseconds;
};

struct __declspec(align(16)) s_game_time_record : public s_synchronized_list_entry
{
    long ticks_elapsed;
    float world_dt;
    float game_dt;
    float ticks_desired;
    float ticks_leftover;
};

/* ---------- prototypes */

extern void __tls_set_g_game_time_globals_allocator(void * new_address);
extern void game_time_initialize(void);
extern void game_time_initialize_for_new_map(void);
extern void game_time_dispose_from_old_map(void);
extern void game_time_dispose(void);
extern void game_time_set(long game_time);
extern bool game_time_update(float world_dt, float * elapsed_game_dt, long * elapsed_game_ticks);
extern void game_time_discard(long desired_ticks, long actual_ticks, float * elapsed_game_dt);
extern void game_time_advance(void);
extern bool game_time_get_paused_for_reason(e_game_time_pause_reason reason);
extern void game_time_set_paused(bool paused, e_game_time_pause_reason reason);
extern void game_time_set_rate_scale(float rate_scale_initial, float rate_scale_final, float interpolation_seconds);
extern void game_time_events_format_function(long buffer_size, char * buffer);
extern void game_time_toggle_history_gather(void);
extern void game_time_toggle_history_render(void);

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
extern bool game_time_matching_remote_time(void);
extern long game_tick_rate(void);
extern long game_ticks_to_seconds_ceil(long ticks);
extern long game_seconds_integer_to_ticks(int seconds);
extern long game_seconds_integer_to_ticks(long seconds);


extern void game_time_render_debug(void);

/* ---------- globals */

extern float debug_game_speed;
extern bool debug_use_omaha_synchronous_game_time_matching;
extern bool debug_game_time_statistics;
extern bool debug_game_time_lock;
extern bool debug_pause_game_active;
extern bool debug_pause_game;
extern bool debug_render_game_time_history;
extern bool debug_gather_game_time_history;
extern bool g_use_halo3_and_atlas_shipping_leftover_ticks_approach;
extern __declspec(thread) game_time_globals_definition * game_time_globals;

/* ---------- public code */

#endif // __GAME_TIME_H__
