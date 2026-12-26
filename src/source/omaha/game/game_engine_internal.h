#ifndef __GAME_ENGINE_INTERNAL_H__
#define __GAME_ENGINE_INTERNAL_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\game_engine_candy_monitor.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_maximum_rounds = 1024,
    k_maximum_engine_specific_globals_size = 0x12F8
};

enum e_game_engine_status
{
    _game_engine_status_none = -1,
    _game_engine_status_survival = 31
};

enum e_game_engine_round_condition
{
    _game_engine_round_condition_4 = 4,
    _game_engine_round_condition_6 = 6,
    k_game_engine_round_condition_count = 8
};

/* ---------- definitions */

class c_game_engine_scope_lock
{
public:
    c_game_engine_scope_lock(void);
    ~c_game_engine_scope_lock(void);
};

struct s_player_navpoint_data
{
    bool last_living_location_valid;
    real_point3d last_living_location; // 0x4
    unsigned short total_time_to_respawn_in_ticks; // 0x10
    unsigned short current_time_to_respawn_in_ticks; // 0x12
    long dead_unit_index; // 0x14
    char current_navpoint_action; // 0x18
    char current_navpoint_action_timer; // 0x19
    char next_navpoint_action; // 0x1A
};

struct s_dead_player_info
{
    long player_index; // 0x0
    long time_of_death; // 0x4
    real_point3d location; // 0x8
};

struct s_game_engine_globals
{
    unsigned char pad_00[0x06];
    c_flags<e_multiplayer_team_designator, unsigned short, k_multiplayer_team_designator_count> valid_team_designators; // 0x6
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> valid_teams; // 0x8
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> initial_teams; // 0xA
    c_flags<e_multiplayer_team_designator, unsigned short, k_multiplayer_team_designator_count> initial_team_designators; // 0xC
    s_static_array<c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum>, k_multiplayer_team_count> team_mapping; // 0xE
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> active_teams; // 0x16
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> ever_active_teams; // 0x18
    c_flags<e_multiplayer_team_designator, unsigned short, k_multiplayer_team_designator_count> active_team_designators; // 0x1A
    s_static_array<c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver>, k_multiplayer_team_count> team_index_to_team_designator; // 0x1C
    s_static_array<char, k_multiplayer_team_count> shared_team_lives; // 0x24
    unsigned char pad_2C[0xD0 - 0x2C];
    short current_state; // 0xD0
    short round_index; // 0xD2
    unsigned char pad_D4[0xD8 - 0xD4];
    c_flags<e_game_engine_round_condition, unsigned char, k_game_engine_round_condition_count> round_condition_flags; // 0xD8
    c_game_engine_timer round_timer; // 0xDC
    c_game_engine_timer sudden_death_timer; // 0xE0
    c_game_engine_timer grace_period_timer; // 0xE4
    unsigned char pad_E8[0x164 - 0xE8];
    unsigned char engine_specific_globals[k_maximum_engine_specific_globals_size]; // 0x164
    unsigned char pad_145C[0x2966 - 0x145C];
    short next_shot_id; // 0x2966
    s_static_array<s_dead_player_info, 64> dead_player_records; // 0x2968
    unsigned char pad_2E68[0x31F8 - 0x2E68];
    s_static_array<s_player_navpoint_data, 16> player_navpoint_data;
    unsigned char pad_33B8[0x33BC - 0x33B8];
    s_static_array<c_flags_no_init<long, unsigned long, 16>, 4> player_line_of_sight_flags; // 0x33BC, by e_output_user_index
    c_multiplayer_candy_monitor_manager candy_monitor_manager; // 0x33CC
    unsigned char pad_8200[0x8208 - 0x8200];
    bool game_finished; // 0x8208
    unsigned char pad_8209[0x8218 - 0x8209];
    long game_time_at_last_respawn; // 0x8218
    long respawn_count_current_tick; // 0x821C
    bool first_blood_awarded; // 0x8220
};

/* ---------- prototypes */

/* ---------- globals */

extern __declspec(thread) s_game_engine_globals * game_engine_globals;

/* ---------- public code */

#endif // __GAME_ENGINE_INTERNAL_H__
