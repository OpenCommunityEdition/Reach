#pragma once
#ifndef __OPTIONAL_CACHE_CONSTANTS_H__
#define __OPTIONAL_CACHE_CONSTANTS_H__

/* ---------- headers */

/* ---------- constants */

enum e_map_memory_configuration
{
    _map_memory_configuration_none = 0,
    _map_memory_configuration_main_menu = 1,
    _map_memory_configuration_multiplayer = 2,
    _map_memory_configuration_multiplayer_saved_film = 3,
    _map_memory_configuration_campaign = 4,
    _map_memory_configuration_campaign_saved_film = 5,
    _map_memory_configuration_campaign_epilogue = 6,
    k_map_memory_configuration_count = 7
};

enum e_optional_cache_user_priority
{
    _optional_cache_user_can_fail = 0,
    _optional_cache_user_cant_fail_nonblocking,
    _optional_cache_user_cant_fail_blocking,

    k_number_of_optional_cache_user_priorities
};

/* ---------- definitions */

struct s_optional_cache_user_memory_configuration
{
    e_optional_cache_user_priority maximum_priority;
    unsigned long maximum_size;
};

struct s_optional_cache_priority_sizes
{
    unsigned long maximum_required_size;
    unsigned long total_required_size;
    unsigned long maximum_optional_size;
    unsigned long total_optional_size;
};

template<typename t_type, long k_element_count>
class s_static_array;

/* ---------- prototypes */

extern void optional_cache_calculate_priority_sizes(
    s_static_array<s_optional_cache_user_memory_configuration, 6> const * configurations,
    s_optional_cache_priority_sizes * priority_sizes);

/* ---------- globals */

/* ---------- public code */

#endif // __OPTIONAL_CACHE_CONSTANTS_H__
