#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_custom_timer_reference.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_custom_timer_reference.h"
#include "blamlib\megalogamengine.h"
#include "networkinglib\simulation_game_action_megalo.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_time.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_object_data.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\game_interface\simulation_game_engine_globals.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_game_engine_timer * c_custom_timer_reference::get_timer(void) const
{
    assert_tag_debug_untracked_jul_11_2011(25, is_writeable());
    return get_timer_internal(true);
}

c_game_engine_timer const * c_custom_timer_reference::get_const_timer(void) const
{
    return get_timer_internal(false);
}

long c_custom_timer_reference::get_max_value_ticks(void) const
{
    s_custom_game_engine_definition const * game_engine = get_custom_game_engine_variant()->get_game_engine();
    long seconds = 0;
    switch (m_type)
    {
    case _custom_timer_type_global_variable:
        seconds = game_engine->m_global_variables.m_timer_variables[m_variable_index].evaluate();
        break;
    case _custom_timer_type_player_variable:
        seconds = game_engine->m_player_variables.m_timer_variables[m_variable_index].evaluate();
        break;
    case _custom_timer_type_team_variable:
        seconds = game_engine->m_team_variables.m_timer_variables[m_variable_index].evaluate();
        break;
    case _custom_timer_type_object_variable:
        seconds = game_engine->m_object_variables.m_timer_variables[m_variable_index].evaluate();
        break;
    case _custom_timer_type_round_timer:
        seconds = current_game_variant()->get_active_variant()->get_miscellaneous_options()->get_round_time_limit_seconds();
        break;
    case _custom_timer_type_sudden_death_timer:
        seconds = current_game_variant()->get_active_variant()->get_miscellaneous_options()->get_sudden_death_time_limit_option()->get_value();
        break;
    case _custom_timer_type_grace_period_timer:
        seconds = current_game_variant()->get_active_variant()->get_miscellaneous_options()->get_grace_period_time_limit_option()->get_value();
        break;
    }
    return game_seconds_integer_to_ticks(seconds);
}

void c_custom_timer_reference::mark_for_networking_update(void) const
{
    switch (m_type)
    {
    case _custom_timer_type_global_variable:
        simulation_update_global_megalo_variable(_variable_type_timer, m_variable_index);
        break;
    case _custom_timer_type_player_variable:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                simulation_update_game_engine_player_megalo_variable(player_index, _variable_type_timer, m_variable_index);
            }
        }
        break;
    case _custom_timer_type_team_variable:
        {
            e_multiplayer_team_designator team_designator = m_explicit_team.get_team_designator();
            if (team_designator != _multiplayer_team_designator_none)
            {
                simulation_update_team_megalo_variable(team_designator, _variable_type_timer, m_variable_index);
            }
        }
        break;
    case _custom_timer_type_object_variable:
        {
            long object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, false);
            if (megalo_object)
            {
                simulation_update_object_megalo_variable(object_index, megalo_object, _variable_type_timer, m_variable_index);
            }
        }
        break;
    case _custom_timer_type_round_timer:
        simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_round_timer_bit));
        break;
    case _custom_timer_type_sudden_death_timer:
        simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_sudden_death_timer_bit));
        break;
    case _custom_timer_type_grace_period_timer:
        simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_grace_period_timer_bit));
        break;
    }
}

long c_custom_timer_reference::try_and_get_seconds_left_for_display(void) const
{
    c_game_engine_timer const * timer = get_const_timer();
    return timer ? timer->get_seconds_left_for_display() : 0;
}

c_game_engine_timer * c_custom_timer_reference::get_timer_internal(bool writeable) const
{
    c_game_engine_timer * timer = NULL;
    switch (m_type)
    {
    case _custom_timer_type_global_variable:
        timer = &get_custom_game_engine_globals()->m_global_variables.m_timer_variables[m_variable_index];
        break;
    case _custom_timer_type_player_variable:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                timer = &get_custom_game_engine_globals()->get_player_data(player_index)->m_variables.m_timer_variables[m_variable_index];
            }
        }
        break;
    case _custom_timer_type_team_variable:
        {
            e_multiplayer_team_designator team_designator = m_explicit_team.get_team_designator();
            if (team_designator != _multiplayer_team_designator_none)
            {
                timer = &get_custom_game_engine_globals()->get_team_data(team_designator)->m_variables.m_timer_variables[m_variable_index];
            }
        }
        break;
    case _custom_timer_type_object_variable:
        {
            long object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, writeable);
            if (megalo_object)
            {
                timer = &megalo_object->m_variables.m_timer_variables[m_variable_index];
            }
        }
        break;
    case _custom_timer_type_round_timer:
        timer = &game_engine_globals->round_timer;
        break;
    case _custom_timer_type_sudden_death_timer:
        timer = &game_engine_globals->sudden_death_timer;
        break;
    case _custom_timer_type_grace_period_timer:
        timer = &game_engine_globals->grace_period_timer;
        break;
    }
    return timer;
}

bool c_custom_timer_reference::is_writeable(void) const
{
    return true;
}

bool c_custom_timer_reference::operator==(c_custom_timer_reference const & other) const
{
    bool equal = m_type == other.m_type;
    if (equal)
    {
        switch (m_type)
        {
        case _custom_timer_type_global_variable:
            equal = m_variable_index == other.m_variable_index;
            break;
        case _custom_timer_type_player_variable:
            equal = m_explicit_player == other.m_explicit_player && m_variable_index == other.m_variable_index;
            break;
        case _custom_timer_type_team_variable:
            equal = m_explicit_team == other.m_explicit_team && m_variable_index == other.m_variable_index;
            break;
        case _custom_timer_type_object_variable:
            equal = m_explicit_object == other.m_explicit_object && m_variable_index == other.m_variable_index;
            break;
        }
    }
    return equal;
}

bool c_custom_timer_reference::operator!=(c_custom_timer_reference const & other) const
{
    return !(*this == other);
}

void c_custom_timer_reference::encode(c_bitstream * packet) const
{
    packet->write_enum("timer-reference-type", m_type);
    switch (m_type)
    {
    case _custom_timer_type_global_variable:
        packet->write_integer("global-variable-index", m_variable_index, 3);
        break;
    case _custom_timer_type_player_variable:
        m_explicit_player.encode(packet);
        packet->write_integer("player-variable-index", m_variable_index, 2);
        break;
    case _custom_timer_type_team_variable:
        m_explicit_team.encode(packet);
        packet->write_integer("team-variable-index", m_variable_index, 2);
        break;
    case _custom_timer_type_object_variable:
        m_explicit_object.encode(packet);
        packet->write_integer("object-variable-index", m_variable_index, 2);
        break;
    }
}

void c_custom_timer_reference::decode(c_bitstream * packet)
{
    packet->read_enum("timer-reference-type", &m_type);
    switch (m_type)
    {
    case _custom_timer_type_global_variable:
        m_variable_index = static_cast<unsigned char>(packet->read_integer("global-variable-index", 3));
        break;
    case _custom_timer_type_player_variable:
        m_explicit_player.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("player-variable-index", 2));
        break;
    case _custom_timer_type_team_variable:
        m_explicit_team.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("team-variable-index", 2));
        break;
    case _custom_timer_type_object_variable:
        m_explicit_object.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("object-variable-index", 2));
        break;
    }
}
