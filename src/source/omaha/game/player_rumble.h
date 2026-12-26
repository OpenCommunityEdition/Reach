#pragma once
#ifndef __PLAYER_RUMBLE_H__
#define __PLAYER_RUMBLE_H__

/* ---------- headers */

#include "omaha\effects\player_effects.h"
#include "omaha\game\players.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_maximum_rumble_impulses = 8,
};

enum e_rumble_frequency
{
    _rumble_frequency_low = 0,
    _rumble_frequency_high,
    k_rumble_frequency_count,
};

enum
{
    k_rumble_definition_group_tag = 'rmbl',
};

/* ---------- definitions */

struct player_rumble_impulse
{
    long rumble_definition_index;
    real scale;
    s_area_control_datum area_control;
};

struct player_rumble_datum
{
    player_rumble_impulse impulses[k_maximum_rumble_impulses];
    real time_elapsed[k_maximum_rumble_impulses];
    real left_frequency_continuous;
    real right_frequency_continuous;
};

struct scripted_rumble_datum
{
    real left_frequency;
    real right_frequency;
    real scale;
};

struct rumble_global_data
{
    player_rumble_datum player_rumble_data[k_number_of_output_users];
    scripted_rumble_datum scripted_rumble;
};

struct rumble_data
{
    unsigned short left_frequency;
    unsigned short right_frequency;
};

struct rumble_frequency_definition
{
    real duration;
    c_function_definition function;
};

struct rumble_definition
{
    rumble_frequency_definition frequencies[k_rumble_frequency_count];
};

/* ---------- prototypes */

extern void __tls_set_g_rumble_globals_allocator(void * new_address);
extern void rumble_initialize(void);
extern void rumble_dispose(void);
extern void rumble_initialize_for_new_map(void);
extern void rumble_dispose_from_old_map(void);
extern void rumble_player_clear_scripted_effect(void);
extern void rumble_player_set_scripted_values(real left, real right);
extern void rumble_player_set_scripted_values_for_player(long player_index, real left, real right);
extern player_rumble_datum * rumble_get(e_output_user_index output_user_index);
extern void rumble_player_set_scripted_scale(real scale);
extern void rumble_update(real dt);
extern void rumble_player_impulse(e_output_user_index output_user_index, long rumble_definition_index, real scale, s_area_control_datum const * area_control);
extern long rumble_find_available_impulse_index(e_output_user_index output_user_index);
extern void rumble_player_clear(e_output_user_index output_user_index);
extern void rumble_player_clear_all(void);
extern void rumble_clear_all_now(void);
extern void rumble_player_continuous(e_output_user_index output_user_index, real low_frequency, real high_frequency);
extern void rumble_handle_deleted_object(long object_index);

/* ---------- globals */

extern bool g_rumble_enable_in_playback;

/* ---------- public code */

#endif // __PLAYER_RUMBLE_H__

