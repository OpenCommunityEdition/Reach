#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_explicit_player.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_explicit_player.h"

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

long c_explicit_player::get_player_index(void) const
{
    long player_index = NONE;
    if (m_type == _explicit_player_type_none)
    {
        player_index = NONE;
    }
    else if (is_global_player_variable())
    {
        long variable_index = get_global_player_variable_index();
        player_index = get_custom_game_engine_globals()->m_global_variables.get_player_variable(variable_index);
    }
    else if (m_type == _explicit_player_type_current_player)
    {
        player_index = get_custom_game_engine_globals()->current_player;
    }
    else if (m_type == _explicit_player_type_hud_player)
    {
        player_index = get_custom_game_engine_globals()->current_local_player;
    }
    else if (m_type == _explicit_player_type_hud_target_player)
    {
        player_index = get_custom_game_engine_globals()->current_target_player;
    }
    else if (m_type == _explicit_player_type_killer_player)
    {
        player_index = get_custom_game_engine_globals()->m_object_death_info.m_killer_player_index;
    }
    else if (is_absolute_player_index())
    {
        player_index = player_index_from_absolute_player_index(m_type - _explicit_player_type_absolute_player_0);
    }
    return player_index;
}

void c_explicit_player::set_value(long player_index) const
{
#line 62
    assert_tag_debug_untracked_jul_11_2011(62, is_writeable());
    assert_tag_debug_untracked_jul_11_2011(63, game_is_authoritative() || !is_networked(get_custom_game_engine_definition()));
    if (is_global_player_variable())
    {
        long variable_index = get_global_player_variable_index();
        get_custom_game_engine_globals()->m_global_variables.set_player_variable(variable_index, player_index);
        simulation_update_global_megalo_variable(_variable_type_player, variable_index);
    }
}

void c_explicit_player::initialize_from_absolute_player_index(long absolute_player_index)
{
#line 78
    assert_tag_debug_untracked_jul_11_2011(78, absolute_player_index==NONE || VALID_INDEX(absolute_player_index, k_maximum_multiplayer_players));
    m_type = static_cast<e_explicit_player_type>(_explicit_player_type_absolute_player_0 + absolute_player_index);
}

bool c_explicit_player::is_writeable(void) const
{
    return is_global_player_variable();
}

bool c_explicit_player::is_networked(s_custom_game_engine_definition const * definition) const
{
    bool networked = false;
    if (is_global_player_variable())
    {
        networked = definition->m_global_variables.get_variable_network_state(_variable_type_player, static_cast<unsigned char>(get_global_player_variable_index())) != _megalo_variable_network_state_0;
    }
    return networked;
}

void c_explicit_player::initialize_from_global_variable(long variable_index)
{
#line 109
    assert_tag_debug_untracked_jul_11_2011(109, VALID_INDEX(variable_index, s_global_variable_traits::k_number_of_player_variables));
    m_type = static_cast<e_explicit_player_type>(_explicit_player_type_global_player_variable_0 + variable_index);
}

void c_explicit_player::encode(c_bitstream * packet) const
{
    packet->write_enum("explicit-player-type", m_type);
}

void c_explicit_player::decode(c_bitstream * packet)
{
    packet->read_enum("explicit-player-type", &m_type);
}

/* ---------- private code */
