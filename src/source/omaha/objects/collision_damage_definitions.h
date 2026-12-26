#pragma once
#ifndef __COLLISION_DAMAGE_DEFINITIONS_H__
#define __COLLISION_DAMAGE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"

/* ---------- constants */

enum
{
    COLLISION_DAMAGE_TAG = 'cddf',
};

/* ---------- definitions */

struct s_collision_damage_definition
{
    float apply_collision_damage_scale;
    float friendly_apply_collision_damage_scale;
    float minimum_velocity_for_game_damage;
    c_function_definition game_collision_damage;
    float game_acceleration[2];
    float apply_absolute_collision_damage_scale;
    float friendly_apply_absolute_collision_damage_scale;
    float minimum_velocity_for_absolute_damage;
    c_function_definition absolute_collision_damage;
    float absolute_acceleration[2];
};

/* ---------- prototypes */

/* ---------- globals */

extern struct s_tag_block_definition collision_damage_block;
extern struct s_tag_group collision_damage_group;

/* ---------- public code */

#endif // __COLLISION_DAMAGE_DEFINITIONS_H__

