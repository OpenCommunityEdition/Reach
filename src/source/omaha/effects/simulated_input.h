#pragma once
#ifndef __SIMULATED_INPUT_H__
#define __SIMULATED_INPUT_H__

/* ---------- headers */

#include "omaha\effects\player_effects.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    SIMULATED_INPUT_DEFINITION_TAG = 'sidt',
    k_maximum_simulated_input_count = 8
};

enum e_simulated_input_mapping_type
{
    _simulated_input_mapping_type_top_down = 0,
    _simulated_input_mapping_type_screen_space = 1,
    k_simulated_input_mapping_type_count = 2
};

enum e_simulated_input_direction_type
{
    _simulated_input_direction_type_none = 0,
    _simulated_input_direction_type_hit_vector = 1,
    _simulated_input_direction_type_inverse_hit_vector = 2,
    _simulated_input_direction_type_attacker_to_victim = 3,
    _simulated_input_direction_type_victim_to_attacker = 4,
    k_simulated_input_direction_type_count = 5
};

/* ---------- definitions */

struct s_simulated_input_stick_definition
{
    short direction_type;
    short mapping_type;
    float minimum_angle;
    float maximum_angle;
    c_function_definition scale_function;
    float duration;
};

struct s_simulated_input_definition
{
    s_simulated_input_stick_definition move;
    s_simulated_input_stick_definition look;
};

struct s_simulated_input_impulse_datum
{
    long definition_index;
    float scale;
    vector2d move_direction;
    vector2d look_direction;
    s_area_control_datum area_control;
};

struct s_simulated_input_player_datum
{
    s_simulated_input_impulse_datum impulses[k_maximum_simulated_input_count];
    float elapsed_times[k_maximum_simulated_input_count];
};

struct s_simulated_input_global_data
{
    s_simulated_input_player_datum players[k_maximum_players];
};

/* ---------- prototypes */

extern void __tls_set_g_simulated_input_globals_allocator(void * new_address);
extern void simulated_input_initialize(void);
extern void simulated_input_dispose(void);
extern void simulated_input_initialize_for_new_map(void);
extern void simulated_input_dispose_from_old_map(void);
extern void simulated_input_update(float dt);
extern s_simulated_input_player_datum * simulated_input_get(long datum_index);
extern void simulated_input_player_impulse(long unit_index, long definition_index, long damage_owner_unit_index, vector3d const * direction, float scale, s_area_control_datum const * area_control);
extern long simulated_input_find_available_impulse_index(long player_datum_index);
extern float simulated_input_compute_desired_input_stick_angle(e_input_user_index user_index, vector3d const * direction, e_simulated_input_mapping_type mapping_type);
extern void simulated_input_compute_base_direction(long tag_index, short direction_type, long victim_unit_index, long damage_owner_unit_index, vector3d const * hit_vector, vector3d * result_direction);
extern void simulated_input_clear_impulse(long player_datum_index, long impulse_index);
extern void simulated_input_clear(long player_datum_index);
extern bool simulated_input_apply(long player_index, float dt, euler_angles2d * aim_angles, vector2d * move_vector);

/* ---------- globals */

extern __declspec(thread) s_simulated_input_global_data * simulated_input_globals;

/* ---------- public code */

#endif // __SIMULATED_INPUT_H__

