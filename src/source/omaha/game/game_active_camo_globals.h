#pragma once
#ifndef __GAME_ACTIVE_CAMO_GLOBALS_H__
#define __GAME_ACTIVE_CAMO_GLOBALS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_active_camo_level
{
    _active_camo_level_none = -1,
    _active_camo_level_poor = 0,
    _active_camo_level_good,
    _active_camo_level_excellent,
    _active_camo_level_invisible,
    _active_camo_level_ai,
    k_active_camo_level_count,
};

/* ---------- definitions */

struct s_active_camo_level_definition
{
    float grenade_throw_penalty;
    float melee_penalty;
    float minimum_dinged_value;
    float interpolation_time;
    c_function_definition speed_to_maximum_camo;
};

struct s_active_camo_globals
{
    float biped_speed_reference;
    float vehicle_speed_reference;
    float camo_value_for_game_name;
    c_function_definition camo_value_to_distortion;
    c_function_definition camo_value_to_transparency;
    c_function_definition camo_value_to_first_person_transparency;
    s_tag_block camo_levels;
};

/* ---------- prototypes */

extern char * format_active_camo_level(long tag_index, __int64 locator, s_tag_block * block, long block_index, char * buffer, long buffer_size);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ACTIVE_CAMO_GLOBALS_H__
