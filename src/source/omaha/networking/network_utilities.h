#pragma once
#ifndef __NETWORK_UTILITIES_H__
#define __NETWORK_UTILITIES_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_bandwidth_usage_type
{
    _bandwidth_usage_type_0 = 0,
    _bandwidth_usage_type_1 = 1,
    _bandwidth_usage_type_message_queue = 2,
    _bandwidth_usage_type_first_simulation_event = 3,
    k_bandwidth_usage_type_count = 87
};

enum e_bandwidth_usage_context
{
    _bandwidth_usage_context_send = 0,
    _bandwidth_usage_context_receive = 1,
    k_bandwidth_usage_context_count
};

/* ---------- definitions */

class c_bitstream;
enum e_multiplayer_team;
enum e_player_color_index;
enum e_player_model_choice;
union rgb_color;

/* ---------- prototypes */

extern long get_network_protocol_version(void);
extern rgb_color network_get_team_color(e_multiplayer_team team_index);
extern void network_get_player_colors(e_player_model_choice player_model_choice, c_enum_no_init<e_player_color_index, char, -1, 32, s_default_enum_string_resolver> const * const color_indices, rgb_color * const colors);
extern bool network_get_machine_name(wchar_t * name, long maximum_name_length);
extern bool network_is_random_player_name(wchar_t const * name);
extern bool network_get_unique_player_name(wchar_t * name, long maximum_name_length, long player_count, wchar_t const ** player_names);
extern void network_get_build_identifiers(long * executable_type, long * compatible_version, long * minor_version);
extern void bandwidth_profiler_record_push(e_bandwidth_usage_type type, e_bandwidth_usage_context context, c_bitstream * packet);
extern void bandwidth_profiler_record_pop(e_bandwidth_usage_type type, e_bandwidth_usage_context context, c_bitstream * packet);

extern void bandwidth_profiler_update(void);

enum e_player_color_index;
enum e_player_model_choice;
extern void network_get_player_colors(e_player_model_choice player_model_choice, c_enum_no_init<e_player_color_index, char, -1, 32> const color_indices[], union rgb_color colors[]);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_UTILITIES_H__
