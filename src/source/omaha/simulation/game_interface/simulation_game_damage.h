#ifndef __SIMULATION_GAME_DAMAGE_H__
#define __SIMULATION_GAME_DAMAGE_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

/* ---------- definitions */

struct s_simulation_damage_aftermath_event_data
{
    long damage_definition_index; // 0x0
    unsigned long flags; // 0x4
    short damage_owner_player_absolute_index; // 0x8
    vector3d direction; // 0xC
    bool epicenter_valid; // 0x18
    vector3d epicenter_direction; // 0x1C
    float epicenter_magnitude; // 0x28
    float scale; // 0x2C
    float shake_scale; // 0x30
    unsigned long result_flags; // 0x34
    float shield_damage; // 0x38
    float body_damage; // 0x3C
    short body_part; // 0x40
    short node_index; // 0x42
    long ping_type; // 0x44
    long special_death_type; // 0x48
    s_damage_reporting_info damage_reporting_info; // 0x4C
};

struct s_simulation_damage_section_response_event_data
{
    long damage_section_index; // 0x0
    long response_index; // 0x4
    long response_type; // 0x8
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_DAMAGE_H__

