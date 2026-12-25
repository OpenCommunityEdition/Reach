/* ---------- headers */

#include "networkinglib\simulation_game_action_megalo.h"

#include "blamlib\megalogamengine.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_object_data.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\game_interface\simulation_game_engine_globals.h"
#include "omaha\simulation\game_interface\simulation_game_engine_megalo_team.h"
#include "omaha\simulation\game_interface\simulation_game_engine_player.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"
#include "omaha\simulation\game_interface\simulation_game_objects.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void simulation_update_global_megalo_variable(e_variable_type variable_type, long variable_index)
{
    bool high_priority_updated = false;
    bool low_priority_updated = false;
    get_custom_game_engine_globals()->m_global_variables.variable_updated(
        variable_type,
        variable_index,
        &get_custom_game_engine_variant()->get_game_engine()->m_global_variables,
        &high_priority_updated,
        &low_priority_updated);
    if (low_priority_updated)
    {
        simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_megalo_low_priority_variables_bit));
    }
    if (high_priority_updated)
    {
        simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_megalo_high_priority_variables_bit));
    }
}

void simulation_update_game_engine_player_megalo_variable(long player_index, e_variable_type variable_type, long variable_index)
{
    bool high_priority_updated = false;
    bool low_priority_updated = false;
    get_custom_game_engine_globals()->get_player_data(player_index)->m_variables.variable_updated(
        variable_type,
        variable_index,
        &get_custom_game_engine_variant()->get_game_engine()->m_player_variables,
        &high_priority_updated,
        &low_priority_updated);
    if (low_priority_updated)
    {
        simulation_action_game_engine_player_update(
            DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index),
            c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_low_priority_variables_bit));
    }
    if (high_priority_updated)
    {
        simulation_action_game_engine_player_update(
            DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index),
            c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_high_priority_variables_bit));
    }
}

void simulation_update_object_megalo_variable(long object_index, s_megalo_object_datum * megalo_object, e_variable_type variable_type, long variable_index)
{
    bool high_priority_updated = false;
    bool low_priority_updated = false;
    megalo_object->m_variables.variable_updated(
        variable_type,
        variable_index,
        &get_custom_game_engine_variant()->get_game_engine()->m_object_variables,
        &high_priority_updated,
        &low_priority_updated);
    if (low_priority_updated)
    {
        simulation_action_object_update(object_index, _simulation_object_update_megalo_low_priority_variables_bit);
    }
    if (high_priority_updated)
    {
        simulation_action_object_update(object_index, _simulation_object_update_megalo_high_priority_variables_bit);
    }
}

void simulation_update_megalo_team(e_multiplayer_team_designator team_designator, c_flags<long, unsigned __int64, 64> update_flags)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        long simulation_object_glue_index = get_custom_game_engine_globals()->get_team_data(team_designator)->m_simulation_object_glue_index;
        if (simulation_object_glue_index != NONE)
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> team(team_designator);
                generate_event(_event_error,
                    "networking:simulation:action: failed to get entity index for object_glue 0x%8X (megalo team %s)",
                    simulation_object_glue_index,
                    team.to_string().get_string());
            }
            else
            {
                simulation_entity_update(entity_index, NONE, update_flags);
            }
        }
    }
}

void simulation_force_update_megalo_team(e_multiplayer_team_designator team_designator, c_flags<long, unsigned __int64, 64> update_flags)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        long simulation_object_glue_index = get_custom_game_engine_globals()->get_team_data(team_designator)->m_simulation_object_glue_index;
        if (simulation_object_glue_index != NONE && datum_try_and_get(simulation_object_glue_data, simulation_object_glue_index) != NULL)
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> team(team_designator);
                generate_event(_event_error,
                    "networking:simulation:action: failed to get entity index for object_glue 0x%8X (megalo team %s)",
                    simulation_object_glue_index,
                    team.to_string().get_string());
            }
            else
            {
                simulation_entity_force_update(entity_index, NONE, update_flags);
            }
        }
    }
}

void simulation_update_team_megalo_variable(e_multiplayer_team_designator team_designator, e_variable_type variable_type, long variable_index)
{
    bool high_priority_updated = false;
    bool low_priority_updated = false;
    c_flags<long, unsigned __int64, 64> update_flags;
    get_custom_game_engine_globals()->get_team_data(team_designator)->m_variables.variable_updated(
        variable_type,
        variable_index,
        &get_custom_game_engine_variant()->get_game_engine()->m_team_variables,
        &high_priority_updated,
        &low_priority_updated);
    update_flags.set(_simulation_megalo_team_update_low_priority_variables_bit, low_priority_updated);
    update_flags.set(_simulation_megalo_team_update_high_priority_variables_bit, high_priority_updated);
    if (!update_flags.is_clear())
    {
        simulation_update_megalo_team(team_designator, update_flags);
    }
}

void simulation_update_megalo_team_respawn_data(e_multiplayer_team_designator team_designator)
{
    simulation_update_megalo_team(team_designator, c_flags<long, unsigned __int64, 64>::make_flag(_simulation_megalo_team_update_respawn_data_bit));
}

void simulation_reset_megalo_team(e_multiplayer_team_designator team_designator)
{
    c_flags<long, unsigned __int64, 64> update_flags;
    update_flags.set_range(
        _simulation_megalo_team_update_low_priority_variables_bit,
        _simulation_megalo_team_update_respawn_data_bit,
        true);
    simulation_update_megalo_team(team_designator, update_flags);
}

/* ---------- private code */
