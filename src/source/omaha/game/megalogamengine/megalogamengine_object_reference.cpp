#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_object_reference.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_object_reference.h"

#include "blamlib\megalogamengine.h"
#include "networkinglib\simulation_game_action_megalo.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_object_data.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\memory\bitstream.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_object_reference::get_object_index(void) const
{
    long object_index = NONE;
    switch (m_type)
    {
    case _object_reference_type_explicit_object:
        object_index = m_explicit_object.get_object_index();
        break;
    case _object_reference_type_player_variable:
        {
            long base_player_index = m_explicit_player.get_player_index();
            if (base_player_index != NONE)
            {
                object_index = get_custom_game_engine_globals()->get_player_data(base_player_index)->m_variables.m_object_variables[m_variable_index];
            }
        }
        break;
    case _object_reference_type_object_variable:
        {
            long base_object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(base_object_index, false);
            if (megalo_object)
            {
                object_index = megalo_object->m_variables.m_object_variables[m_variable_index];
            }
        }
        break;
    case _object_reference_type_team_variable:
        {
            e_multiplayer_team_designator base_team_designator = m_explicit_team.get_team_designator();
            if (base_team_designator != _multiplayer_team_designator_none)
            {
                object_index = get_custom_game_engine_globals()->get_team_data(base_team_designator)->m_variables.m_object_variables[m_variable_index];
            }
        }
        break;
    case _object_reference_type_explicit_player_unit:
        object_index = unit_index_from_player_index(m_explicit_player.get_player_index());
        break;
    case _object_reference_type_player_player_variable_unit:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                player_index = get_custom_game_engine_globals()->get_player_data(player_index)->m_variables.get_player_variable(m_variable_index);
                object_index = unit_index_from_player_index(player_index);
            }
        }
        break;
    case _object_reference_type_team_player_variable_unit:
        {
            e_multiplayer_team_designator base_team_designator = m_explicit_team.get_team_designator();
            if (base_team_designator != _multiplayer_team_designator_none)
            {
                long player_index = get_custom_game_engine_globals()->get_team_data(base_team_designator)->m_variables.get_player_variable(m_variable_index);
                object_index = unit_index_from_player_index(player_index);
            }
        }
        break;
    case _object_reference_type_object_player_variable_unit:
        {
            long base_object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(base_object_index, false);
            if (megalo_object)
            {
                long player_index = megalo_object->m_variables.get_player_variable(m_variable_index);
                object_index = unit_index_from_player_index(player_index);
            }
        }
        break;
    }
    return object_index;
}

long c_object_reference::get_player_index(void) const
{
#line 120
    assert_tag_debug_untracked_jul_11_2011(120, is_player_reference());
    long player_index = NONE;
    switch (m_type)
    {
    case _object_reference_type_explicit_player_unit:
        player_index = m_explicit_player.get_player_index();
        break;
    case _object_reference_type_player_player_variable_unit:
        {
            long base_player_index = m_explicit_player.get_player_index();
            if (base_player_index != NONE)
            {
                // the shipped game indexes with the result (still NONE), not with base_player_index
                player_index = get_custom_game_engine_globals()->get_player_data(player_index)->m_variables.get_player_variable(m_variable_index);
            }
        }
        break;
    case _object_reference_type_team_player_variable_unit:
        {
            e_multiplayer_team_designator base_team_designator = m_explicit_team.get_team_designator();
            if (base_team_designator != _multiplayer_team_designator_none)
            {
                player_index = get_custom_game_engine_globals()->get_team_data(base_team_designator)->m_variables.get_player_variable(m_variable_index);
            }
        }
        break;
    case _object_reference_type_object_player_variable_unit:
        {
            long base_object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(base_object_index, false);
            if (megalo_object)
            {
                player_index = megalo_object->m_variables.get_player_variable(m_variable_index);
            }
        }
        break;
    }
    return player_index;
}

void c_object_reference::set_value(long object_index) const
{
#line 174
    assert_tag_debug_untracked_jul_11_2011(174, is_writeable());
    assert_tag_debug_untracked_jul_11_2011(175, game_is_authoritative() || !is_networked(get_custom_game_engine_definition()));
    switch (m_type)
    {
    case _object_reference_type_explicit_object:
        m_explicit_object.set_value(object_index);
        break;
    case _object_reference_type_player_variable:
        {
            long base_player_index = m_explicit_player.get_player_index();
            if (base_player_index != NONE)
            {
                get_custom_game_engine_globals()->get_player_data(base_player_index)->m_variables.m_object_variables[m_variable_index] = object_index;
                simulation_update_game_engine_player_megalo_variable(base_player_index, _variable_type_object, m_variable_index);
            }
        }
        break;
    case _object_reference_type_object_variable:
        {
            long base_object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(base_object_index, true);
            if (megalo_object)
            {
                megalo_object->m_variables.m_object_variables[m_variable_index] = object_index;
                simulation_update_object_megalo_variable(base_object_index, megalo_object, _variable_type_object, m_variable_index);
            }
        }
        break;
    case _object_reference_type_team_variable:
        {
            e_multiplayer_team_designator base_team_designator = m_explicit_team.get_team_designator();
            if (base_team_designator != _multiplayer_team_designator_none)
            {
                get_custom_game_engine_globals()->get_team_data(base_team_designator)->m_variables.m_object_variables[m_variable_index] = object_index;
                simulation_update_team_megalo_variable(base_team_designator, _variable_type_object, m_variable_index);
            }
        }
        break;
    }
}

bool c_object_reference::is_writeable(void) const
{
    return (m_type != _object_reference_type_explicit_object || m_explicit_object.is_writeable()) && !is_player_reference();
}

bool c_object_reference::is_networked(s_custom_game_engine_definition const * definition) const
{
    bool networked = false;
    switch (m_type)
    {
    case _object_reference_type_explicit_object:
        networked = m_explicit_object.is_networked(definition);
        break;
    case _object_reference_type_player_variable:
        networked = definition->m_player_variables.get_variable_network_state(_variable_type_object, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _object_reference_type_object_variable:
        networked = definition->m_object_variables.get_variable_network_state(_variable_type_object, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _object_reference_type_team_variable:
        networked = definition->m_team_variables.get_variable_network_state(_variable_type_object, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _object_reference_type_explicit_player_unit:
        networked = m_explicit_player.is_networked(definition);
        break;
    case _object_reference_type_player_player_variable_unit:
        networked = definition->m_player_variables.get_variable_network_state(_variable_type_player, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _object_reference_type_object_player_variable_unit:
        networked = definition->m_object_variables.get_variable_network_state(_variable_type_player, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _object_reference_type_team_player_variable_unit:
        networked = definition->m_team_variables.get_variable_network_state(_variable_type_player, m_variable_index) != _megalo_variable_network_state_0;
        break;
    }
    return networked;
}

bool c_object_reference::is_player_reference(void) const
{
    return m_type == _object_reference_type_object_player_variable_unit ||
        m_type == _object_reference_type_player_player_variable_unit ||
        m_type == _object_reference_type_team_player_variable_unit ||
        m_type == _object_reference_type_explicit_player_unit;
}

void c_object_reference::initialize_from_global_variable(long variable_index)
{
    m_type = _object_reference_type_explicit_object;
    m_variable_index = 0;
    m_explicit_object.initialize_from_global_variable(variable_index);
}

bool c_object_reference::operator==(c_object_reference const & other) const
{
    bool equal = m_type == other.m_type;
    if (equal)
    {
        switch (m_type)
        {
        case _object_reference_type_explicit_object:
            equal = m_explicit_object == other.m_explicit_object;
            break;
        case _object_reference_type_player_variable:
            equal = m_explicit_player == other.m_explicit_player &&
                m_variable_index == other.m_variable_index;
            break;
        case _object_reference_type_object_variable:
            equal = m_explicit_object == other.m_explicit_object &&
                m_variable_index == other.m_variable_index;
            break;
        case _object_reference_type_team_variable:
            equal = m_explicit_team == other.m_explicit_team &&
                m_variable_index == other.m_variable_index;
            break;
        case _object_reference_type_explicit_player_unit:
            equal = m_explicit_player == other.m_explicit_player;
            break;
        case _object_reference_type_player_player_variable_unit:
            equal = m_explicit_player == other.m_explicit_player &&
                m_variable_index == other.m_variable_index;
            break;
        case _object_reference_type_object_player_variable_unit:
            equal = m_explicit_object == other.m_explicit_object &&
                m_variable_index == other.m_variable_index;
            break;
        case _object_reference_type_team_player_variable_unit:
            equal = m_explicit_team == other.m_explicit_team &&
                m_variable_index == other.m_variable_index;
            break;
        }
    }
    return equal;
}

bool c_object_reference::operator!=(c_object_reference const & other) const
{
    return !(*this == other);
}

void c_object_reference::encode(c_bitstream * packet) const
{
    packet->write_enum("type", m_type);
    switch (m_type)
    {
    case _object_reference_type_explicit_object:
        m_explicit_object.encode(packet);
        break;
    case _object_reference_type_player_variable:
        m_explicit_player.encode(packet);
        packet->write_integer("variable-index", m_variable_index, BITSTREAM_BIT_COUNT_FOR_MAX(s_player_variable_traits::k_number_of_object_variables));
        break;
    case _object_reference_type_object_variable:
        m_explicit_object.encode(packet);
        packet->write_integer("variable-index", m_variable_index, BITSTREAM_BIT_COUNT_FOR_MAX(s_object_variable_traits::k_number_of_object_variables));
        break;
    case _object_reference_type_team_variable:
        m_explicit_team.encode(packet);
        packet->write_integer("variable-index", m_variable_index, BITSTREAM_BIT_COUNT_FOR_MAX(s_team_variable_traits::k_number_of_object_variables));
        break;
    case _object_reference_type_explicit_player_unit:
        m_explicit_player.encode(packet);
        break;
    case _object_reference_type_player_player_variable_unit:
        m_explicit_player.encode(packet);
        packet->write_integer("variable-index", m_variable_index, BITSTREAM_BIT_COUNT_FOR_MAX(s_player_variable_traits::k_number_of_player_variables));
        break;
    case _object_reference_type_object_player_variable_unit:
        m_explicit_object.encode(packet);
        packet->write_integer("variable-index", m_variable_index, BITSTREAM_BIT_COUNT_FOR_MAX(s_object_variable_traits::k_number_of_player_variables));
        break;
    case _object_reference_type_team_player_variable_unit:
        m_explicit_team.encode(packet);
        packet->write_integer("variable-index", m_variable_index, BITSTREAM_BIT_COUNT_FOR_MAX(s_team_variable_traits::k_number_of_player_variables));
        break;
    }
}

void c_object_reference::decode(c_bitstream * packet)
{
    packet->read_enum("type", &m_type);
    switch (m_type)
    {
    case _object_reference_type_explicit_object:
        m_explicit_object.decode(packet);
        break;
    case _object_reference_type_player_variable:
        m_explicit_player.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", BITSTREAM_BIT_COUNT_FOR_MAX(s_player_variable_traits::k_number_of_object_variables)));
        break;
    case _object_reference_type_object_variable:
        m_explicit_object.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", BITSTREAM_BIT_COUNT_FOR_MAX(s_object_variable_traits::k_number_of_object_variables)));
        break;
    case _object_reference_type_team_variable:
        m_explicit_team.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", BITSTREAM_BIT_COUNT_FOR_MAX(s_team_variable_traits::k_number_of_object_variables)));
        break;
    case _object_reference_type_explicit_player_unit:
        m_explicit_player.decode(packet);
        break;
    case _object_reference_type_player_player_variable_unit:
        m_explicit_player.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", BITSTREAM_BIT_COUNT_FOR_MAX(s_player_variable_traits::k_number_of_player_variables)));
        break;
    case _object_reference_type_object_player_variable_unit:
        m_explicit_object.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", BITSTREAM_BIT_COUNT_FOR_MAX(s_object_variable_traits::k_number_of_player_variables)));
        break;
    case _object_reference_type_team_player_variable_unit:
        m_explicit_team.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", BITSTREAM_BIT_COUNT_FOR_MAX(s_team_variable_traits::k_number_of_player_variables)));
        break;
    }
}

/* ---------- private code */
