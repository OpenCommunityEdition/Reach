#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_team_reference.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_team_reference.h"

#include "blamlib\megalogamengine.h"
#include "networkinglib\simulation_game_action_megalo.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_object_data.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

e_multiplayer_team_designator c_team_reference::get_team_designator(void) const
{
    e_multiplayer_team_designator team_designator = _multiplayer_team_designator_none;
    switch (m_type)
    {
    case _team_reference_type_explicit_team:
        team_designator = m_explicit_team.get_team_designator();
        break;
    case _team_reference_type_player_variable:
        {
            long base_player_index = m_explicit_player.get_player_index();
            if (base_player_index != NONE)
            {
                team_designator = get_custom_game_engine_globals()->get_player_data(base_player_index)->m_variables.m_team_variables[m_variable_index];
            }
        }
        break;
    case _team_reference_type_object_variable:
        {
            long base_object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(base_object_index, false);
            if (megalo_object)
            {
                team_designator = megalo_object->m_variables.m_team_variables[m_variable_index];
            }
            else if (base_object_index != NONE)
            {
                team_designator = get_custom_game_engine_variant()->get_game_engine()->m_object_variables.m_team_variables[m_variable_index];
            }
        }
        break;
    case _team_reference_type_team_variable:
        {
            e_multiplayer_team_designator base_team_designator = m_explicit_team.get_team_designator();
            if (base_team_designator != _multiplayer_team_designator_none)
            {
                team_designator = get_custom_game_engine_globals()->get_team_data(base_team_designator)->m_variables.m_team_variables[m_variable_index];
            }
        }
        break;
    case _team_reference_type_player_team:
        {
            long base_player_index = m_explicit_player.get_player_index();
            if (base_player_index != NONE)
            {
                team_designator = current_game_engine()->get_player_team_designator(base_player_index);
            }
        }
        break;
    case _team_reference_type_object_team:
        {
            long base_object_index = m_explicit_object.get_object_index();
            if (base_object_index != NONE)
            {
                team_designator = get_object_team_designator(base_object_index);
            }
        }
        break;
    }
    return team_designator;
}

void c_team_reference::set_value(e_multiplayer_team_designator team_designator) const
{
#line 106
    assert_tag_debug_untracked_jul_11_2011(106, is_writeable());
    assert_tag_debug_untracked_jul_11_2011(107, game_is_authoritative() || !is_networked(get_custom_game_engine_definition()));
    switch (m_type)
    {
    case _team_reference_type_explicit_team:
        m_explicit_team.set_value(team_designator);
        break;
    case _team_reference_type_player_variable:
        {
            long base_player_index = m_explicit_player.get_player_index();
            if (base_player_index != NONE)
            {
                get_custom_game_engine_globals()->get_player_data(base_player_index)->m_variables.m_team_variables[m_variable_index] = team_designator;
                simulation_update_game_engine_player_megalo_variable(base_player_index, _variable_type_team, m_variable_index);
            }
        }
        break;
    case _team_reference_type_object_variable:
        {
            long base_object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(base_object_index, true);
            if (megalo_object)
            {
                megalo_object->m_variables.m_team_variables[m_variable_index] = team_designator;
                simulation_update_object_megalo_variable(base_object_index, megalo_object, _variable_type_team, m_variable_index);
            }
        }
        break;
    case _team_reference_type_team_variable:
        {
            e_multiplayer_team_designator base_team_designator = m_explicit_team.get_team_designator();
            if (base_team_designator != _multiplayer_team_designator_none)
            {
                get_custom_game_engine_globals()->get_team_data(base_team_designator)->m_variables.m_team_variables[m_variable_index] = team_designator;
                simulation_update_team_megalo_variable(base_team_designator, _variable_type_team, m_variable_index);
            }
        }
        break;
    case _team_reference_type_player_team:
        {
            long base_player_index = m_explicit_player.get_player_index();
            if (base_player_index != NONE)
            {
                set_team_for_player(base_player_index, team_designator);
            }
        }
        break;
    case _team_reference_type_object_team:
        {
            long base_object_index = m_explicit_object.get_object_index();
            if (base_object_index != NONE)
            {
                set_team_for_object(base_object_index, team_designator);
            }
        }
        break;
    }
}

bool c_team_reference::resolve_references(void)
{
    e_multiplayer_team_designator team_designator = get_team_designator();
    bool changed = m_type != _team_reference_type_explicit_team || !m_explicit_team.is_named_team();
    m_type = _team_reference_type_explicit_team;
    m_explicit_team.initialize_from_team_designator(team_designator);
    m_variable_index = static_cast<unsigned char>(NONE);
    return changed;
}

bool c_team_reference::is_writeable(void) const
{
    return m_type != _team_reference_type_explicit_team || m_explicit_team.is_writeable();
}

bool c_team_reference::is_networked(s_custom_game_engine_definition const * definition) const
{
    bool networked = false;
    switch (m_type)
    {
    case _team_reference_type_explicit_team:
        networked = m_explicit_team.is_networked(definition);
        break;
    case _team_reference_type_player_variable:
        networked = definition->m_player_variables.get_variable_network_state(_variable_type_team, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _team_reference_type_object_variable:
        networked = definition->m_object_variables.get_variable_network_state(_variable_type_team, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _team_reference_type_team_variable:
        networked = definition->m_team_variables.get_variable_network_state(_variable_type_team, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _team_reference_type_player_team:
    case _team_reference_type_object_team:
        networked = true;
        break;
    }
    return networked;
}

void c_team_reference::initialize_from_global_variable(long variable_index)
{
    m_type = _team_reference_type_explicit_team;
    m_variable_index = 0;
    m_explicit_team.initialize_from_global_variable(variable_index);
}

bool c_team_reference::operator==(c_team_reference const & other) const
{
    bool equal = m_type == other.m_type;
    if (equal)
    {
        switch (m_type)
        {
        case _team_reference_type_explicit_team:
            equal = m_explicit_team == other.m_explicit_team;
            break;
        case _team_reference_type_player_variable:
            equal = m_explicit_player == other.m_explicit_player &&
                m_variable_index == other.m_variable_index;
            break;
        case _team_reference_type_object_variable:
            equal = m_explicit_object == other.m_explicit_object &&
                m_variable_index == other.m_variable_index;
            break;
        case _team_reference_type_team_variable:
            equal = m_explicit_team == other.m_explicit_team &&
                m_variable_index == other.m_variable_index;
            break;
        case _team_reference_type_player_team:
            equal = m_explicit_player == other.m_explicit_player;
            break;
        case _team_reference_type_object_team:
            equal = m_explicit_object == other.m_explicit_object;
            break;
        }
    }
    return equal;
}

bool c_team_reference::operator!=(c_team_reference const & other) const
{
    return !(*this == other);
}

void c_team_reference::encode(c_bitstream * packet) const
{
    packet->write_enum("type", m_type);
    switch (m_type)
    {
    case _team_reference_type_explicit_team:
        m_explicit_team.encode(packet);
        break;
    case _team_reference_type_player_variable:
        m_explicit_player.encode(packet);
        packet->write_integer("variable-index", m_variable_index, BITSTREAM_BIT_COUNT_FOR_MAX(s_player_variable_traits::k_number_of_team_variables));
        break;
    case _team_reference_type_object_variable:
        m_explicit_object.encode(packet);
        packet->write_integer("variable-index", m_variable_index, BITSTREAM_BIT_COUNT_FOR_MAX(s_object_variable_traits::k_number_of_team_variables));
        break;
    case _team_reference_type_team_variable:
        m_explicit_team.encode(packet);
        packet->write_integer("variable-index", m_variable_index, BITSTREAM_BIT_COUNT_FOR_MAX(s_team_variable_traits::k_number_of_team_variables));
        break;
    case _team_reference_type_player_team:
        m_explicit_player.encode(packet);
        break;
    case _team_reference_type_object_team:
        m_explicit_object.encode(packet);
        break;
    }
}

void c_team_reference::decode(c_bitstream * packet)
{
    packet->read_enum("type", &m_type);
    switch (m_type)
    {
    case _team_reference_type_explicit_team:
        m_explicit_team.decode(packet);
        break;
    case _team_reference_type_player_variable:
        m_explicit_player.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", BITSTREAM_BIT_COUNT_FOR_MAX(s_player_variable_traits::k_number_of_team_variables)));
        break;
    case _team_reference_type_object_variable:
        m_explicit_object.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", BITSTREAM_BIT_COUNT_FOR_MAX(s_object_variable_traits::k_number_of_team_variables)));
        break;
    case _team_reference_type_team_variable:
        m_explicit_team.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", BITSTREAM_BIT_COUNT_FOR_MAX(s_team_variable_traits::k_number_of_team_variables)));
        break;
    case _team_reference_type_player_team:
        m_explicit_player.decode(packet);
        break;
    case _team_reference_type_object_team:
        m_explicit_object.decode(packet);
        break;
    }
}

/* ---------- private code */
