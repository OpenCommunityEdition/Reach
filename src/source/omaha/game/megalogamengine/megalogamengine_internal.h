#pragma once
#ifndef __MEGALOGAMENGINE_INTERNAL_H__
#define __MEGALOGAMENGINE_INTERNAL_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\megalogamengine\megalogamengine_variable_metadata.h"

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

struct s_custom_game_engine_globals
{
    unsigned char m_data_00[0x3C];
    s_variable_values<s_global_variable_traits> m_global_variables; // 0x3C
    unsigned char m_data_C8[0x16C - 0xC8];
    s_static_array<s_player_data, 16> m_player_data; // 0x16C
    s_static_array<s_team_data, 9> m_team_data; // 0xF2C
    unsigned char m_data_11B4[0x12F8 - 0x11B4];

    s_player_data * get_player_data(long player_index);
    s_team_data * get_team_data(e_multiplayer_team_designator team_designator);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_INTERNAL_H__

