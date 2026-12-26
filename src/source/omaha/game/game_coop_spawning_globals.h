#pragma once
#ifndef __GAME_COOP_SPAWNING_GLOBALS_H__
#define __GAME_COOP_SPAWNING_GLOBALS_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    COOP_SPAWNING_GLOBALS_TAG = 'coop',
};

enum e_coop_spawning_flags
{
    _coop_spawning_push_to_spawn_enabled_bit = 0,
    _coop_spawning_show_marker_on_respawn_player_bit,
    _coop_spawning_extermination_syncs_timers_bit,
    _coop_spawning_extermination_syncs_location_bit,
    _coop_spawning_rotation_allowed_on_player_bit,
    _coop_spawning_rotation_allowed_on_object_bit,
    _coop_spawning_display_loadouts_if_changed_bit,
    _coop_spawning_always_display_loadouts_on_death_bit,
    _coop_spawning_disable_spartan_respawn_on_player_bit,
    _coop_spawning_disable_spartan_respawn_on_backfield_bit,
    _coop_spawning_disable_elite_respawn_on_player_bit,
    _coop_spawning_disable_elite_respawn_on_backfield_bit,
    k_coop_spawning_flag_count
};

enum e_safety_check_mode
{
    _safety_check_mode_no_effect = 0,
    _safety_check_mode_displays_warning,
    _safety_check_mode_prevents_spawn,
    k_safety_check_mode_count
};

/* ---------- definitions */

struct s_coop_spawning_globals_definition
{
    short player_cooldown_time_seconds; // 0x0
    short backfield_cooldown_time_seconds; // 0x2
    short unsafe_spawn_time_seconds; // 0x4
    short teammate_damage_time_seconds; // 0x6
    short dead_body_switch_time_seconds; // 0x8
    c_flags<e_coop_spawning_flags, unsigned short, k_coop_spawning_flag_count> flags; // 0xA
    short loadout_menu_suppression_time_seconds; // 0xC
    short loadout_menu_cooldown_time_seconds; // 0xE
    short loadout_initial_choice_time_seconds; // 0x10
    short maximum_spawn_suppression_time_seconds; // 0x12
    float nearby_enemy_cylinder_height; // 0x14
    float nearby_enemy_cylinder_radius; // 0x18
    e_safety_check_mode safety_checks[k_multiplayer_respawn_failure_count]; // 0x1C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_COOP_SPAWNING_GLOBALS_H__

