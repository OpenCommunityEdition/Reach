#pragma once
#ifndef __NETWORK_UTILITIES_H__
#define __NETWORK_UTILITIES_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_statistics.h"

/* ---------- constants */

enum e_network_executable_type
{
    _network_executable_type_tags = 0,
    _network_executable_type_debug = 1,
    _network_executable_type_test = 2,
    _network_executable_type_play = 3,
    _network_executable_type_profile = 4,
    _network_executable_type_release = 5,
    k_network_executable_type_count = 6,
};

enum e_bandwidth_usage_type
{
    _bandwidth_usage_type_0 = 0,
    _bandwidth_usage_type_1 = 1,
    _bandwidth_usage_type_message_queue = 2,
    _bandwidth_usage_type_first_simulation_event = 3,
    _bandwidth_usage_type_simulation_entity_creation_first = 55,
    _bandwidth_usage_type_simulation_entity_update_first = 71,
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

struct s_bandwidth_profiler_globals
{
    s_static_array<c_network_time_statistics, k_bandwidth_usage_type_count> bandwidth;
    s_static_array<float, k_bandwidth_usage_type_count> cached_bandwidth_kbps;
    e_bandwidth_usage_type current_type;
    long current_bits;
    bool pop_expected;
    bool enabled;
    e_bandwidth_usage_context usage_context;
};

struct s_bandwidth_profiler_element
{
    e_bandwidth_usage_type usage_type;
    float bandwidth_kbps;
};

/* ---------- prototypes */

extern long const get_network_compatible_version(void);
extern long get_network_protocol_version(void);
extern rgb_color network_get_team_color(e_multiplayer_team team_index);
extern void network_get_player_colors(e_player_model_choice player_model_choice, c_enum_no_init<e_player_color_index, char, -1, 32, s_default_enum_string_resolver> const * const color_indices, rgb_color * const colors);
extern bool network_get_machine_name(wchar_t * name, long maximum_name_length);
extern bool network_is_random_player_name(wchar_t const * name);
extern bool network_get_random_player_name(wchar_t * name, long name_length);
extern bool network_get_unique_player_name(wchar_t * name, long maximum_name_length, long player_count, wchar_t const ** player_names);
extern long network_get_unique_player_color(long desired_color, long existing_color_count, long const * existing_colors);
extern void network_set_machine_name_ascii(char const * name);
extern void network_set_machine_name(wchar_t const * name);
extern void network_remote_reporting_initialize(void);
extern void network_remote_reporting_dispose(void);
extern void network_get_build_identifiers(long * executable_type, long * compatible_version, long * minor_version);
extern bool network_build_is_compatible(long executable_type, long executable_version, long compatible_version);
extern char const * network_describe_executable_type(long executable_type);
extern bool network_joining_should_be_disabled(void);
extern long network_compute_sample_average(long sample_count, long const * samples, float drop_fraction);
extern void bandwidth_profiler_record_push(e_bandwidth_usage_type type, e_bandwidth_usage_context context, c_bitstream * packet);
extern void bandwidth_profiler_record_pop(e_bandwidth_usage_type type, e_bandwidth_usage_context context, c_bitstream * packet);
extern void bandwidth_profiler_render(void);
extern void bandwidth_profiler_enable(bool enabled);
extern void bandwidth_profiler_set_context(bool send);

extern void bandwidth_profiler_update(void);

enum e_player_color_index;
enum e_player_model_choice;
extern void network_get_player_colors(e_player_model_choice player_model_choice, c_enum_no_init<e_player_color_index, char, -1, 32> const color_indices[], union rgb_color colors[]);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_UTILITIES_H__
