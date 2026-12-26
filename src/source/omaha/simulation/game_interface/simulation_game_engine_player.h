#ifndef __SIMULATION_GAME_ENGINE_PLAYER_H__
#define __SIMULATION_GAME_ENGINE_PLAYER_H__
#pragma once

/* ---------- headers */

#include "networkinglib\simulation_game_object_index_state_data.h"
#include "omaha\game\game_engine_loadout_traits.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\players.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\game_interface\simulation_game_engine_megalo_state_data.h"

/* ---------- constants */

enum e_simulation_game_engine_player_update_flag
{
    _simulation_game_engine_player_update_waypoint_action_bit = 0,
    _simulation_game_engine_player_update_respawn_timer_bit = 1,
    _simulation_game_engine_player_update_shield_vitality_traits_bit = 2,
    _simulation_game_engine_player_update_weapons_traits_bit = 3,
    _simulation_game_engine_player_update_movement_traits_bit = 4,
    _simulation_game_engine_player_update_appearance_traits_bit = 5,
    _simulation_game_engine_player_update_sensor_traits_bit = 6,
    _simulation_game_engine_player_update_soft_kill_timer_bit = 7,
    _simulation_game_engine_player_update_account_balance_bit = 8,
    _simulation_game_engine_player_update_unsafe_respawn_timer_bit = 9,
    _simulation_game_engine_player_update_respawn_safety_status_bit = 10,
    _simulation_game_engine_player_update_desired_respawn_player_bit = 11,
    _simulation_game_engine_player_update_fireteam_index_bit = 12,
    _simulation_game_engine_player_update_button_press_required_to_spawn_bit = 13,
    _simulation_game_engine_player_update_last_death_was_friendly_fire_bit = 14,
    _simulation_game_engine_player_update_loadout_palette_bit = 15,
    _simulation_game_engine_player_update_primary_respawn_object_bit = 16,
    _simulation_game_engine_player_update_blocking_teleporter_bit = 17,
    _simulation_game_engine_player_update_lives_remaining_bit = 18,
    _simulation_game_engine_player_update_last_betrayer_bit = 19,
    _simulation_game_engine_player_update_vehicle_entrance_ban_bit = 20,
    _simulation_game_engine_player_update_player_control_aiming_bit = 21,
    _simulation_game_engine_player_update_active_in_game_bit = 22,
    _simulation_game_engine_player_update_sitting_out_bit = 23,
    _simulation_game_engine_player_update_megalo_low_priority_variables_bit = 24,
    _simulation_game_engine_player_update_megalo_high_priority_variables_bit = 25,
    _simulation_game_engine_player_update_megalo_navpoint_and_boundary_bit = 26,
    _simulation_game_engine_player_update_megalo_objective_bit = 27,
    _simulation_game_engine_player_update_megalo_misc_bit = 28,
    k_simulation_game_engine_player_update_flag_count = 29
};

/* ---------- definitions */

struct s_simulation_game_engine_player_state_data
{
    char waypoint_action; // 0x0
    bool initial_spawn; // 0x1
    long total_respawn_time_in_ticks; // 0x4
    unsigned short respawn_timer_seconds; // 0x8
    real_point3d last_living_location; // 0xC
    long dead_unit_index; // 0x18
    unsigned short unsafe_respawn_timer; // 0x1C
    bool button_press_required_to_spawn; // 0x1E
    c_enum<e_player_respawn_failure, unsigned char, 0, k_player_respawn_failure_count> respawn_safety_status; // 0x1F
    c_player_traits player_traits; // 0x20
    bool blocking_teleporter; // 0x4C
    short lives_remaining; // 0x4E
    long last_betrayer_absolute_index; // 0x50
    bool last_death_was_friendly_fire; // 0x54
    bool vehicle_entrance_ban; // 0x55
    bool active_in_game; // 0x56
    bool sitting_out; // 0x57
    s_game_engine_timer_state_data soft_kill_timer; // 0x58
    short desired_respawn_player_absolute_index; // 0x5C
    vector3d desired_aiming_vector; // 0x60
    s_megalo_player_variable_state_data megalo_variables; // 0x6C
    s_megalogamengine_player_navpoint_and_boundary_state_data megalo_navpoint_and_boundary; // 0xBC
    s_megalogamengine_player_objective_state_data megalo_objective; // 0xF4
    s_megalogamengine_player_misc_state_data megalo_misc; // 0x114
    long account_balance; // 0x118
    long fireteam_index; // 0x11C
    c_enum<e_loadout_palette_type, char, _loadout_palette_type_none, k_loadout_palette_type_count> loadout_palette_type; // 0x120
    long loadout_index; // 0x124
    c_simulation_object_index_state_data primary_respawn_object; // 0x128
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ENGINE_PLAYER_H__

