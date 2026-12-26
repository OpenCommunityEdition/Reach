#ifndef __SIMULATION_GAME_ENGINE_GLOBALS_H__
#define __SIMULATION_GAME_ENGINE_GLOBALS_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\player_configuration.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_simulation_game_engine_update_flag
{
    _simulation_game_engine_update_team_mapping_bit = 0,
    _simulation_game_engine_update_team_shared_lives_bit = 1,
    _simulation_game_engine_update_current_state_bit = 2,
    _simulation_game_engine_update_game_finished_bit = 3,
    _simulation_game_engine_update_current_round_bit = 4,
    _simulation_game_engine_update_round_timer_bit = 5,
    _simulation_game_engine_update_sudden_death_timer_bit = 6,
    _simulation_game_engine_update_grace_period_timer_bit = 7,
    _simulation_game_engine_update_round_condition_flags_bit = 8,
    k_simulation_game_engine_update_flag_count = 9
};

enum e_simulation_game_engine_globals_update_flag
{
    _simulation_game_engine_globals_update_team_mapping_bit = 0,
    _simulation_game_engine_globals_update_team_shared_lives_bit = 1,
    _simulation_game_engine_globals_update_round_timer_bit = 5,
    _simulation_game_engine_globals_update_sudden_death_timer_bit = 6,
    _simulation_game_engine_globals_update_grace_period_timer_bit = 7,
    _simulation_game_engine_globals_update_megalo_low_priority_variables_bit = 9,
    _simulation_game_engine_globals_update_megalo_high_priority_variables_bit = 10,
    _simulation_game_engine_globals_update_megalo_first_widget_bit = 11
};

/* ---------- definitions */

struct s_game_engine_state_data
{
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> initial_teams; // 0x0
    c_flags<e_multiplayer_team_designator, unsigned short, k_multiplayer_team_designator_count> valid_team_designators; // 0x2
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> valid_teams; // 0x4
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> active_teams; // 0x6
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> ever_active_teams; // 0x8
    s_static_array<c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver>, k_multiplayer_team_count> team_index_to_team_designator; // 0xA
    char shared_team_lives[k_multiplayer_team_count]; // 0x12
    unsigned char current_state; // 0x1A
    unsigned char game_finished; // 0x1B
    short round_index; // 0x1C
    s_game_engine_timer_state_data round_timer; // 0x1E
    s_game_engine_timer_state_data sudden_death_timer; // 0x22
    s_game_engine_timer_state_data grace_period_timer; // 0x26
    unsigned char round_condition_flags; // 0x2A
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ENGINE_GLOBALS_H__

