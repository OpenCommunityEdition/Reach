#pragma once
#ifndef __MEGALOGAMENGINE_INTERNAL_H__
#define __MEGALOGAMENGINE_INTERNAL_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\megalogamengine\megalogamengine_variable_metadata.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_data
{
    s_variable_values<s_player_variable_traits> m_variables; // 0x0
    unsigned char m_data_3C[0xDC - 0x3C];
};

struct s_team_data
{
    s_variable_values<s_team_variable_traits> m_variables; // 0x0
    long m_simulation_object_glue_index; // 0x44
};

struct s_object_death_info
{
    long m_dead_object_index; // 0x0
    long m_killer_object_index; // 0x4
    long m_killer_player_index; // 0x8
    c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count> m_damage_reporting_type; // 0xC
};

struct s_custom_game_engine_globals
{
    long current_object; // 0x0
    long current_player; // 0x4
    long current_team; // 0x8
    bool symmetric; // 0xC
    long current_local_player; // 0x10
    long current_target_player; // 0x14
    long current_target_object; // 0x18
    s_object_death_info m_object_death_info; // 0x1C
    unsigned char m_data_2C[0x3C - 0x2C];
    s_variable_values<s_global_variable_traits> m_global_variables; // 0x3C
    unsigned char m_data_C8[0x16C - 0xC8];
    s_static_array<s_player_data, 16> m_player_data; // 0x16C
    s_static_array<s_team_data, 9> m_team_data; // 0xF2C
    s_static_array<long, 16> m_first_filtered_object_indices; // 0x11B4
    unsigned char m_data_11F4[0x12F8 - 0x11F4];

    s_player_data * get_player_data(long player_index);
    s_team_data * get_team_data(e_multiplayer_team_designator team_designator);
    long get_first_filtered_object_index(long object_filter_index) const;
};

/* ---------- prototypes */

extern long unit_index_from_player_index(long player_index);
extern e_multiplayer_team_designator get_object_team_designator(long object_index);
extern void set_team_for_object(long object_index, e_multiplayer_team_designator team_designator);
extern void set_team_for_player(long player_index, e_multiplayer_team_designator team_designator);

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_INTERNAL_H__

