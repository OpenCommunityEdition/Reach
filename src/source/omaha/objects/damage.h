#pragma once
#ifndef __DAMAGE_H__
#define __DAMAGE_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

enum e_object_damage_aftermath_special_damage_type
{
    _object_damage_aftermath_special_damage_none = 0,
};

enum e_damage_aftermath_result_flags
{
    _damage_aftermath_body_depleted_bit = 0,
    _damage_aftermath_outside_area_of_effect_damage_range_bit = 8,
};

enum e_damage_section_response_type
{
    _damage_section_response_fire = 0,
    _damage_section_response_effect_only,
    k_damage_section_response_type_count
};

/* ---------- definitions */

struct s_damage_aftermath_result_data
{
    s_damage_reporting_info damage_reporting_info; // 0x0
    unsigned long flags; // 0x4
    long damage_definition_index; // 0x8
    s_damage_owner damage_owner; // 0xC
    vector3d direction; // 0x18
    bool epicenter_valid; // 0x24
    real_point3d epicenter; // 0x28
    float scale; // 0x34
    float shake_scale; // 0x38
    long body_part; // 0x3C
    short node_index; // 0x40
    unsigned char pad_42[0x48 - 0x42];
    float body_damage; // 0x48
    float shield_damage; // 0x4C
    unsigned char pad_50[0x58 - 0x50];
    long ping_type; // 0x58
    long special_death_type; // 0x5C
};

/* ---------- prototypes */

struct s_damage_owner;
struct s_damage_reporting_info;

extern void object_kill_instantly(long object_index, bool silent, bool no_statistics, bool act_of_god, s_damage_owner const * damage_owner, s_damage_reporting_info const & damage_reporting_info);
extern void object_deplete_shield(long object_index, bool permanently, s_damage_owner const * damage_owner);
extern void object_deplete_body_silent(long object_index, s_damage_owner const * damage_owner, s_damage_reporting_info const & damage_reporting_info);

/* ---------- globals */

extern s_string_list_definition object_damage_aftermath_special_damage_type_enum;

/* ---------- public code */

#endif // __DAMAGE_H__

