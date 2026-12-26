#ifndef __GAME_ENGINE_INTERNAL_H__
#define __GAME_ENGINE_INTERNAL_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\player_configuration.h"

/* ---------- constants */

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
    unsigned char pad_01[0x1B];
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
    unsigned char pad_2C[0xDC - 0x2C];
    c_game_engine_timer round_timer; // 0xDC
    c_game_engine_timer sudden_death_timer; // 0xE0
    c_game_engine_timer grace_period_timer; // 0xE4
    unsigned char pad_E8[0x31F8 - 0xE8];
    s_static_array<s_player_navpoint_data, 16> player_navpoint_data;
};

/* ---------- prototypes */

/* ---------- globals */

extern __declspec(thread) s_game_engine_globals * game_engine_globals;

/* ---------- public code */

#endif // __GAME_ENGINE_INTERNAL_H__
