#pragma once
#ifndef __GAME_DAMAGE_GLOBALS_H__
#define __GAME_DAMAGE_GLOBALS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_damage_decay
{
    float current_damage_decay_delay;
    float current_damage_decay_time;
    float current_damage_decay_rate;
    float recent_damage_decay_delay;
    float recent_damage_decay_time;
};

struct s_game_globals_damage
{
    s_tag_reference falling_damage;
    s_tag_reference jumping_damage;
    s_tag_reference soft_landing_damage;
    s_tag_reference hard_landing_damage;
    s_tag_reference hs_damage;
    float terminal_velocity;
    s_tag_reference terminal_velocity_damage;
    s_tag_reference default_damage_response;
    s_tag_reference friendly_fire_damage_response;
    float player_shield_spillover;
    s_damage_decay damage_decay;
    s_damage_decay ai_damage_decay;
    s_damage_decay shield_impact_decay;
};

struct s_game_globals_shield_boost
{
    float decay;
    float recharge_time;
    float stun_time;
};

struct s_armor_modifier_definition
{
    long name;
    float damage_multiplier;
};

struct s_damage_group_definition
{
    long name;
    s_tag_block armor_modifiers;
};

struct s_damage_globals_definition
{
    s_tag_block damage_groups;
};

/* ---------- prototypes */

extern bool game_globals_damage_group_postprocess(long tag_index, void * element, bool for_editor);
extern bool damage_armor_modifier_compare_proc(void const * a, void const * b, void const * context);
extern bool game_globals_damage_globals_postprocess(long tag_index, void * element, bool for_editor);
extern bool damage_group_compare_proc(void const * a, void const * b, void const * context);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_DAMAGE_GLOBALS_H__
