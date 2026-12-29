#pragma once
#ifndef __COLLISION_USAGE_H__
#define __COLLISION_USAGE_H__

/* ---------- headers */

/* ---------- constants */

enum e_collision_period
{
    _collision_period_game_tick = 0,
    _collision_period_render_frame = 1,
    _collision_period_sound_frame = 2,
    _collision_period_network_receive = 3,
    _collision_period_network_send = 4,
    _collision_period_player_input = 5,
    _collision_period_camera = 6,
    NUMBER_OF_COLLISION_TIME_PERIODS = 7,
};

enum
{
    MAXIMUM_COLLISION_USER_STACK_DEPTH = 32,
    MAXIMUM_COLLISION_PERIOD_STACK_DEPTH = 8,
    k_collision_period_total = NUMBER_OF_COLLISION_TIME_PERIODS,
};

enum
{
    _collision_user_unknown = 0,
    _collision_user_ai_look,
    _collision_user_ai_lineofsight,
    _collision_user_ai_comms,
    _collision_user_ai_lineoffire,
    _collision_user_ai_melee,
    _collision_user_ai_path,
    _collision_user_ai_move,
    _collision_user_aim_assist,
    _collision_user_bipeds,
    _collision_user_melee,
    _collision_user_decals,
    _collision_user_area_damage,
    _collision_user_items,
    _collision_user_observer,
    _collision_user_particles,
    _collision_user_point_physics,
    _collision_user_projectiles,
    _collision_user_structure_lighting,
    _collision_user_sounds,
    _collision_user_vehicles,
    _collision_user_ragdoll,
    _collision_user_objects,
    _collision_user_ui,
    _collision_user_effects,
    _collision_user_debugging,
    _collision_user_units,
    _collision_user_creature_lightmap_shadows,
    _collision_user_game_engine,
    NUMBER_OF_COLLISION_USER_TYPES,
};

enum
{
    _collision_function_vector = 0,
    _collision_function_vector_early_out,
    _collision_function_vector_structure,
    _collision_function_vector_media,
    _collision_function_vector_instanced_geometry,
    _collision_function_vector_objects,
    _collision_function_vector_bounds_object,
    _collision_function_vector_bounds_instance,
    _collision_function_vector_intersect_model,
    _collision_function_vector_intersect_bsp_object,
    _collision_function_vector_intersect_bsp_instance,
    _collision_function_vector_intersect_bsp_structure,
    NUMBER_OF_COLLISION_FUNCTION_TYPES,
};

/* ---------- definitions */

struct collision_bsp;
struct large_collision_bsp;
struct collision_period;

struct s_collision_log_data
{
    long calls[NUMBER_OF_COLLISION_FUNCTION_TYPES];
    float milliseconds[NUMBER_OF_COLLISION_FUNCTION_TYPES];
};

/* ---------- prototypes */

extern void collision_log_begin_period(short period);
extern void collision_log_end_period(void);
extern void collision_log_initialize(void);
extern void collision_log_dispose(void);
extern bool collision_log_is_enabled(void);
extern void collision_log_enable(bool enable);
extern void collision_log_begin_frame(void);
extern void collision_log_end_frame(void);
extern void collision_log_render(void);
extern void collision_log_start_time(__int64 * start_time);
extern void collision_log_end_time(short collision_function, __int64 start_time);
extern void collision_log_usage(short collision_function);
extern void collision_log_display(char * buffer, long buffer_size);
extern bool collision_log_fetch(s_collision_log_data * out_data);
extern bool collision_log_query_functions(char const *** out_names, float * out_times_msec, long * out_calls);
extern bool collision_log_query_users(long function_index, char const *** out_names, float * out_times_msec, long * out_calls);
extern long collision_log_function_from_bsp(collision_bsp const * bsp);
extern long collision_log_function_from_bsp(large_collision_bsp const * bsp);

/* ---------- globals */

extern char const * global_collision_function_names[NUMBER_OF_COLLISION_FUNCTION_TYPES];
extern char const * global_collision_user_names[NUMBER_OF_COLLISION_USER_TYPES];
extern collision_period collision_usage_last_frame_buffer[k_collision_period_total + 1];
extern collision_period collision_usage_this_frame_buffer[k_collision_period_total + 1];
extern collision_period collision_usage_current;
extern short global_collision_periods[MAXIMUM_COLLISION_PERIOD_STACK_DEPTH];
extern short global_current_collision_users[MAXIMUM_COLLISION_USER_STACK_DEPTH];
extern bool collision_log_render_enable;
extern bool collision_log_detailed;
extern bool collision_log_extended;
extern bool collision_log_totals_only;
extern bool collision_log_time;
extern bool global_collision_log_enable;
extern bool global_collision_log_switch_pending;
extern bool global_collision_log_switch_pending_value;
extern short global_current_collision_user_depth;
extern short global_collision_period_depth;

/* ---------- public code */

#endif // __COLLISION_USAGE_H__

