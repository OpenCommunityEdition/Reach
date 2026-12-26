#ifndef __MEGALOGAMENGINE_VARIABLE_VALUES_H__
#define __MEGALOGAMENGINE_VARIABLE_VALUES_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\simulation_entity_update_throttler.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_variable_values.h"

/* ---------- constants */

enum e_megalo_variable_network_state
{
    _megalo_variable_network_state_0 = 0,
    _megalo_variable_network_state_1 = 1,
    _megalo_variable_network_state_2 = 2,
    k_megalo_variable_network_state_count = 3
};

enum e_variable_type
{
    _variable_type_numeric = 0,
    _variable_type_player = 1,
    _variable_type_object = 2,
    _variable_type_team = 3,
    _variable_type_timer = 4,
    k_variable_type_count = 5
};

/* ---------- definitions */

template<typename t_traits>
struct s_variable_metadata;

template<typename t_traits>
struct s_variable_values
{
    s_static_array<long, t_traits::k_number_of_object_variables> m_object_variables;
    s_static_array<c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver>, t_traits::k_number_of_team_variables> m_team_variables;
    s_static_array<short, t_traits::k_number_of_numeric_variables> m_numeric_variables;
    s_static_array<c_game_engine_timer, t_traits::k_number_of_timer_variables> m_timer_variables;
    s_static_array<char, t_traits::k_number_of_player_variables> m_player_variables;
    c_entity_update_throttler<15> m_low_priority_update_throttler;

    long get_player_variable(long variable_index) const
    {
        return player_index_from_absolute_player_index(m_player_variables[variable_index]);
    }

    void set_player_variable(long variable_index, long player_index)
    {
        m_player_variables[variable_index] = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
    }

    void variable_updated(e_variable_type variable_type, long variable_index, s_variable_metadata<t_traits> const * metadata, bool * high_priority_updated, bool * low_priority_updated);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename t_traits>
void s_variable_values<t_traits>::variable_updated(e_variable_type variable_type, long variable_index, s_variable_metadata<t_traits> const * metadata, bool * high_priority_updated, bool * low_priority_updated)
{
    *high_priority_updated = false;
    *low_priority_updated = false;
#line 288
    assert_tag_debug_untracked_jul_11_2011(288, VALID_INDEX(variable_index, metadata->get_variable_count(variable_type)));
    switch (metadata->get_variable_network_state(variable_type, static_cast<unsigned char>(variable_index)))
    {
    case _megalo_variable_network_state_0:
        break;
    case _megalo_variable_network_state_1:
        *low_priority_updated = m_low_priority_update_throttler.notify_update_desired();
        break;
    case _megalo_variable_network_state_2:
        *high_priority_updated = true;
        break;
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __MEGALOGAMENGINE_VARIABLE_VALUES_H__
