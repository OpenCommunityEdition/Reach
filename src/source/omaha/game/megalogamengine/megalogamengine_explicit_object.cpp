#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_explicit_object.cpp"

#define BITSTREAM_H_INCLUDE_PATH "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory/bitstream.h"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_explicit_object.h"

#include "blamlib\megalogamengine.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\players.h"
#include "omaha\memory\bitstream.h"
#include "networkinglib\simulation_game_action_megalo.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_explicit_object::get_object_index(void) const
{
    long object_index = NONE;
    if (m_type == _explicit_object_type_none)
    {
        object_index = NONE;
    }
    else if (is_global_object_variable())
    {
        long variable_index = get_global_object_variable_index();
        object_index = get_custom_game_engine_globals()->m_global_variables.m_object_variables[variable_index];
    }
    else if (m_type == _explicit_object_type_current_object)
    {
        object_index = get_custom_game_engine_globals()->current_object;
    }
    else if (m_type == _explicit_object_type_hud_target_object)
    {
        object_index = get_custom_game_engine_globals()->current_target_object;
    }
    else if (m_type == _explicit_object_type_killed_object)
    {
        object_index = get_custom_game_engine_globals()->m_object_death_info.m_dead_object_index;
    }
    else if (m_type == _explicit_object_type_killer_object)
    {
        object_index = get_custom_game_engine_globals()->m_object_death_info.m_killer_object_index;
    }
    return object_index;
}

void c_explicit_object::set_value(long object_index) const
{
#line 57
    assert_tag_debug_untracked_jul_11_2011(57, is_writeable());
    assert_tag_debug_untracked_jul_11_2011(58, game_is_authoritative() || !is_networked(get_custom_game_engine_definition()));
    if (is_global_object_variable())
    {
        long variable_index = get_global_object_variable_index();
        get_custom_game_engine_globals()->m_global_variables.m_object_variables[variable_index] = object_index;
        simulation_update_global_megalo_variable(_variable_type_object, variable_index);
    }
}

void c_explicit_object::initialize_from_global_variable(long variable_index)
{
#line 75
    assert_tag_debug_untracked_jul_11_2011(75, VALID_INDEX(variable_index, s_global_variable_traits::k_number_of_object_variables));
    m_type = static_cast<e_explicit_object_type>(_explicit_object_type_global_object_variable_0 + variable_index);
}

bool c_explicit_object::is_writeable(void) const
{
    return is_global_object_variable();
}

bool c_explicit_object::is_networked(s_custom_game_engine_definition const * definition) const
{
    bool networked = false;
    if (is_global_object_variable())
    {
        networked = definition->m_global_variables.get_variable_network_state(_variable_type_object, static_cast<unsigned char>(get_global_object_variable_index())) != _megalo_variable_network_state_0;
    }
    return networked;
}

void c_explicit_object::encode(c_bitstream * packet) const
{
    packet->write_enum("explicit-object-type", m_type);
}

void c_explicit_object::decode(c_bitstream * packet)
{
    packet->read_enum("explicit-object-type", &m_type);
}

/* ---------- private code */
