#ifndef __MEGALOGAMENGINE_VARIABLE_METADATA_H__
#define __MEGALOGAMENGINE_VARIABLE_METADATA_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_variable_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_variable_values.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

struct s_global_variable_traits
{
    enum
    {
        k_number_of_numeric_variables = 12,
        k_number_of_timer_variables = 8,
        k_number_of_team_variables = 8,
        k_number_of_player_variables = 8,
        k_number_of_object_variables = 16,

        k_maximum_numeric_variables = k_number_of_numeric_variables,
        k_maximum_timer_variables = k_number_of_timer_variables,
        k_maximum_team_variables = k_number_of_team_variables,
        k_maximum_player_variables = k_number_of_player_variables,
        k_maximum_object_variables = k_number_of_object_variables
    };
};

struct s_player_variable_traits
{
    enum
    {
        k_number_of_numeric_variables = 8,
        k_number_of_timer_variables = 4,
        k_number_of_team_variables = 4,
        k_number_of_player_variables = 4,
        k_number_of_object_variables = 4,

        k_maximum_numeric_variables = k_number_of_numeric_variables,
        k_maximum_timer_variables = k_number_of_timer_variables,
        k_maximum_team_variables = k_number_of_team_variables,
        k_maximum_player_variables = k_number_of_player_variables,
        k_maximum_object_variables = k_number_of_object_variables
    };
};

struct s_object_variable_traits
{
    enum
    {
        k_number_of_numeric_variables = 8,
        k_number_of_timer_variables = 4,
        k_number_of_team_variables = 2,
        k_number_of_player_variables = 4,
        k_number_of_object_variables = 4,

        k_maximum_numeric_variables = k_number_of_numeric_variables,
        k_maximum_timer_variables = k_number_of_timer_variables,
        k_maximum_team_variables = k_number_of_team_variables,
        k_maximum_player_variables = k_number_of_player_variables,
        k_maximum_object_variables = k_number_of_object_variables
    };
};

struct s_team_variable_traits
{
    enum
    {
        k_number_of_numeric_variables = 8,
        k_number_of_timer_variables = 4,
        k_number_of_team_variables = 4,
        k_number_of_player_variables = 4,
        k_number_of_object_variables = 6,

        k_maximum_numeric_variables = k_number_of_numeric_variables,
        k_maximum_timer_variables = k_number_of_timer_variables,
        k_maximum_team_variables = k_number_of_team_variables,
        k_maximum_player_variables = k_number_of_player_variables,
        k_maximum_object_variables = k_number_of_object_variables
    };
};

template<typename t_traits>
struct s_variable_metadata
{
    c_static_stack<c_custom_variable_reference, t_traits::k_number_of_numeric_variables> m_numeric_variables;
    c_static_stack<c_custom_variable_reference, t_traits::k_number_of_timer_variables> m_timer_variables;
    c_static_stack<c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver>, t_traits::k_number_of_team_variables> m_team_variables;
    s_static_array<c_enum<e_megalo_variable_network_state, unsigned char, _megalo_variable_network_state_0, k_megalo_variable_network_state_count>, t_traits::k_number_of_numeric_variables> m_numeric_variable_network_states;
    s_static_array<c_enum<e_megalo_variable_network_state, unsigned char, _megalo_variable_network_state_0, k_megalo_variable_network_state_count>, t_traits::k_number_of_player_variables> m_player_variable_network_states;
    s_static_array<c_enum<e_megalo_variable_network_state, unsigned char, _megalo_variable_network_state_0, k_megalo_variable_network_state_count>, t_traits::k_number_of_object_variables> m_object_variable_network_states;
    s_static_array<c_enum<e_megalo_variable_network_state, unsigned char, _megalo_variable_network_state_0, k_megalo_variable_network_state_count>, t_traits::k_number_of_team_variables> m_team_variable_network_states;
    long m_player_variable_count;
    long m_object_variable_count;

    void initialize(void);
    bool is_valid(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    long get_variable_count(e_variable_type variable_type) const;
    e_megalo_variable_network_state get_variable_network_state(e_variable_type variable_type, unsigned char variable_index) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_VARIABLE_METADATA_H__
