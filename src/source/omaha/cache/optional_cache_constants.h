#pragma once
#ifndef __OPTIONAL_CACHE_CONSTANTS_H__
#define __OPTIONAL_CACHE_CONSTANTS_H__

/* ---------- headers */

/* ---------- constants */

enum e_map_memory_configuration
{
    _map_memory_configuration_none = 0,
    _map_memory_configuration_main_menu = 1,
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

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __OPTIONAL_CACHE_CONSTANTS_H__
