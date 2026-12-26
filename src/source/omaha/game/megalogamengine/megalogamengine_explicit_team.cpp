#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_explicit_team.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_explicit_team.h"

#include "blamlib\megalogamengine.h"
#include "networkinglib\simulation_game_action_megalo.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\objects.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

e_multiplayer_team_designator c_explicit_team::get_team_designator(void) const
{
    e_multiplayer_team_designator team_designator = _multiplayer_team_designator_none;
    if (is_named_team())
    {
        team_designator = static_cast<e_multiplayer_team_designator>(static_cast<e_explicit_team_type>(m_type));
    }
    else if (is_global_team_variable())
    {
        long variable_index = get_global_team_variable_index();
        team_designator = get_custom_game_engine_globals()->m_global_variables.m_team_variables[variable_index];
    }
    else if (m_type == _explicit_team_type_current_team)
    {
        team_designator = static_cast<e_multiplayer_team_designator>(get_custom_game_engine_globals()->current_team);
    }
    else if (m_type == _explicit_team_type_hud_player_team)
    {
        if (get_custom_game_engine_globals()->current_local_player != NONE)
        {
            team_designator = current_game_engine()->get_player_team_designator(get_custom_game_engine_globals()->current_local_player);
        }
    }
    else if (m_type == _explicit_team_type_hud_target_team)
    {
        if (get_custom_game_engine_globals()->current_target_player != NONE)
        {
            team_designator = current_game_engine()->get_player_team_designator(get_custom_game_engine_globals()->current_target_player);
        }
        else if (get_custom_game_engine_globals()->current_target_object != NONE)
        {
            team_designator = object_get_multiplayer(get_custom_game_engine_globals()->current_target_object)->get_team_designator();
        }
    }
    else
    {
#line 65
        halt_tag_debug_untracked_jul_11_2011(65, "unreachable");
    }
    return team_designator;
}

void c_explicit_team::set_value(e_multiplayer_team_designator team_designator) const
{
#line 74
    assert_tag_debug_untracked_jul_11_2011(74, is_writeable());
    assert_tag_debug_untracked_jul_11_2011(75, game_is_authoritative() || !is_networked(get_custom_game_engine_definition()));
    if (is_global_team_variable())
    {
        long variable_index = get_global_team_variable_index();
        get_custom_game_engine_globals()->m_global_variables.m_team_variables[variable_index] = team_designator;
        simulation_update_global_megalo_variable(_variable_type_team, variable_index);
    }
}

bool c_explicit_team::is_writeable(void) const
{
    return is_global_team_variable();
}

bool c_explicit_team::is_networked(s_custom_game_engine_definition const * definition) const
{
    bool networked = false;
    if (is_global_team_variable())
    {
        networked = definition->m_global_variables.get_variable_network_state(_variable_type_team, static_cast<unsigned char>(get_global_team_variable_index())) != _megalo_variable_network_state_0;
    }
    else if (m_type == _explicit_team_type_hud_player_team)
    {
        networked = true;
    }
    return networked;
}

void c_explicit_team::initialize_from_global_variable(long variable_index)
{
#line 126
    assert_tag_debug_untracked_jul_11_2011(126, VALID_INDEX(variable_index, s_global_variable_traits::k_number_of_team_variables));
    m_type = static_cast<e_explicit_team_type>(_explicit_team_type_global_team_variable_0 + variable_index);
}

void c_explicit_team::initialize_from_team_designator(e_multiplayer_team_designator team_designator)
{
    m_type = static_cast<e_explicit_team_type>(team_designator);
}

void c_explicit_team::encode(c_bitstream * packet) const
{
    packet->write_enum("explicit-team-type", m_type);
}

void c_explicit_team::decode(c_bitstream * packet)
{
    packet->read_enum("explicit-team-type", &m_type);
}

/* ---------- private code */
