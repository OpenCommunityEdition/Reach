#pragma once
#ifndef __DAMAGE_REPORTING_H__
#define __DAMAGE_REPORTING_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_damage_reporting_type
{
    _damage_reporting_type_none = -1,
    _damage_reporting_type_unknown = 0,
    _damage_reporting_type_guardians = 1,
    _damage_reporting_type_script = 2,
    _damage_reporting_type_falling = 42,
    _damage_reporting_type_energy_blade = 21,
    _damage_reporting_type_collision_damage = 42,
    _damage_reporting_type_melee = 43,
    _damage_reporting_type_generic_explosion = 44,
    _damage_reporting_type_bomb_explosion = 48,
    _damage_reporting_type_teleporter = 50,
    _damage_reporting_type_airstrike = 53,
    _damage_reporting_type_proximity_mine = 81,
    k_damage_reporting_type_count = 82
};

enum e_damage_reporting_modifier
{
    _damage_reporting_modifier_none = 0,
    _damage_reporting_modifier_headshot = 1,
    _damage_reporting_modifier_silent_melee = 2,
    _damage_reporting_modifier_collision_damage = 3,
    _damage_reporting_modifier_attached_damage = 4,
    _damage_reporting_modifier_fancy_assassination = 5,
    k_damage_reporting_modifier_count = 6
};

enum e_damage_reporting_breakdown_type
{
    _damage_reporting_breakdown_type_none = 0,
    _damage_reporting_breakdown_type_weapon = 2,
    _damage_reporting_breakdown_type_melee = 3,
    _damage_reporting_breakdown_type_grenade = 4,
    _damage_reporting_breakdown_type_vehicle = 5,
};

/* ---------- definitions */

struct s_damage_reporting_info
{
    s_damage_reporting_info(void);

    c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count, s_default_enum_string_resolver> type;
    c_enum<e_damage_reporting_modifier, unsigned char, 0, k_damage_reporting_modifier_count, s_default_enum_string_resolver> modifier;
};

/* ---------- prototypes */

extern void damage_reporting_get_description(s_damage_reporting_info const & damage_reporting_info, char * buffer, long buffer_size);
extern void damage_reporting_info_build(s_damage_reporting_info * damage_reporting_info, e_damage_reporting_type damage_reporting_type, e_damage_reporting_modifier damage_reporting_modifier);
extern e_damage_reporting_type damage_reporting_info_get_type(s_damage_reporting_info const & damage_reporting_info);
extern void damage_reporting_info_build(s_damage_reporting_info * info, e_damage_reporting_type type, e_damage_reporting_modifier modifier);
extern c_enum<e_damage_reporting_modifier, unsigned char, 0, k_damage_reporting_modifier_count, s_default_enum_string_resolver> damage_reporting_info_get_modifier(s_damage_reporting_info const & damage_reporting_info);
extern e_damage_reporting_breakdown_type damage_reporting_get_breakdown_type(e_damage_reporting_type damage_reporting_type);

/* ---------- globals */

struct s_string_list_definition;
extern s_string_list_definition global_damage_reporting_enum_definition;
extern long const g_damage_reporting_type_string_list[];

/* ---------- public code */

inline s_damage_reporting_info::s_damage_reporting_info(void)
{
}

inline void damage_reporting_info_build(s_damage_reporting_info * damage_reporting_info, e_damage_reporting_type type, e_damage_reporting_modifier modifier)
{
    damage_reporting_info->type = type;
    damage_reporting_info->modifier = modifier;
}

#endif // __DAMAGE_REPORTING_H__
