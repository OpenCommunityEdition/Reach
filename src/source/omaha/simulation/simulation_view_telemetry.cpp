#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_view_telemetry.cpp"

/* ---------- headers */

#include "omaha\simulation\simulation_view_telemetry.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\simulation\game_interface\simulation_game_interface.h"
#include "omaha\simulation\priority\simulation_priority.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_players.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_simulation_view_telemetry_provider::packet_send_begin(void)
{
    simulation_priority_pass_begin(get_machine_index());
}

void c_simulation_view_telemetry_provider::packet_send_end(void)
{
    simulation_priority_pass_end(get_machine_index());
}

void const * c_simulation_view_telemetry_provider::get_telemetry_for_for_view(void)
{
    assert_tag_debug_untracked_jul_11_2011(47, m_view);
    s_machine_identifier machine_identifier;
    m_view->get_machine_identifier(&machine_identifier);
    c_simulation_world * world = m_view->get_world();
    assert_tag_debug_untracked_jul_11_2011(51, world);

    m_telemetry_data.telemetry_provider = this;
    m_telemetry_data.number_of_players = 0;

    if (m_view->is_client_view())
    {
        m_telemetry_data.joining = !m_view->active();
        m_telemetry_data.player_acknowledged_mask = m_view->get_acknowledged_player_mask().get_unsafe();

        if (game_in_progress())
        {
            for (e_input_user_index user_index = first_input_user(); user_index != k_input_user_none; user_index = next_input_user(user_index))
            {
                c_simulation_player const * simulation_player = world->find_player_by_machine(&machine_identifier, user_index);
                if (simulation_player != NULL)
                {
                    long player_index = simulation_player->get_player_index();
                    player_datum const * player = static_cast<player_datum const *>(datum_get(player_data, player_index));
                    long unit_index = NONE;
                    unit_index = player->unit_index;

                    if (unit_index == NONE)
                    {
                        if (player->has_desired_respawn_transform)
                        {
                            assert_tag_debug_untracked_jul_11_2011(86, m_telemetry_data.number_of_players<k_number_of_input_users);
                            m_telemetry_data.players[m_telemetry_data.number_of_players].controlled_entity_index = NONE;
                            m_telemetry_data.players[m_telemetry_data.number_of_players].position = player->desired_respawn_position;
                            m_telemetry_data.players[m_telemetry_data.number_of_players].desired_aiming_vector = player->desired_respawn_facing;
                            m_telemetry_data.players[m_telemetry_data.number_of_players].desired_zoom_level = NONE;
                            m_telemetry_data.players[m_telemetry_data.number_of_players].absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
                            m_telemetry_data.number_of_players++;
                        }
                        else
                        {
                            if (player->dead_unit_index != NONE && object_try_and_get_and_verify_type(player->dead_unit_index, _object_type_mask_unit) != NULL)
                            {
                                unit_index = player->dead_unit_index;
                            }

                            if (player->respawn_target_player_index != NONE)
                            {
                                player_datum const * target_player = static_cast<player_datum const *>(datum_try_and_get(player_data, player->respawn_target_player_index));
                                if (target_player != NULL)
                                {
                                    if (target_player->unit_index != NONE)
                                    {
                                        unit_index = target_player->unit_index;
                                    }
                                    else if (target_player->dead_unit_index != NONE && object_try_and_get_and_verify_type(target_player->dead_unit_index, _object_type_mask_unit) != NULL)
                                    {
                                        unit_index = target_player->dead_unit_index;
                                    }
                                }
                            }
                        }
                    }

                    if (unit_index != NONE)
                    {
                        object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
                        long unit_entity_index = NONE;
                        if (unit->object.simulation_object_glue_index != NONE)
                        {
                            unit_entity_index = simulation_object_glue_get_simulation_entity_index(unit->object.simulation_object_glue_index);
                        }

                        assert_tag_debug_untracked_jul_11_2011(134, m_telemetry_data.number_of_players<k_number_of_input_users);
                        m_telemetry_data.players[m_telemetry_data.number_of_players].controlled_entity_index = unit_entity_index;
                        object_get_origin(unit_index, &m_telemetry_data.players[m_telemetry_data.number_of_players].position);
                        m_telemetry_data.players[m_telemetry_data.number_of_players].desired_aiming_vector = unit->unit.desired_aiming_vector;
                        m_telemetry_data.players[m_telemetry_data.number_of_players].desired_zoom_level = unit->unit.desired_zoom_level;
                        m_telemetry_data.players[m_telemetry_data.number_of_players].absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
                        m_telemetry_data.number_of_players++;
                    }
                }
            }
        }
    }
    else
    {
        m_telemetry_data.joining = false;
        m_telemetry_data.player_acknowledged_mask = NONE;
    }

    return &m_telemetry_data;
}

void c_simulation_view_telemetry_provider::calculate_control_relevance(long control_index, void const * telemetry_data, float * relevance, long * transmission_period)
{
    assert_tag_debug_untracked_jul_11_2011(165, m_view);
    assert_tag_debug_untracked_jul_11_2011(166, m_view->is_distributed());
    assert_tag_debug_untracked_jul_11_2011(167, relevance);
    assert_tag_debug_untracked_jul_11_2011(168, transmission_period);

    *relevance = 0.0f;
    *transmission_period = 0;

    c_simulation_world const * world = m_view->get_world();
    long unit_index = world->control_stream_get_unit_index(control_index);
    if (unit_index != NONE)
    {
        simulation_game_calculate_control_relevance(unit_index, static_cast<s_simulation_view_telemetry_data const *>(telemetry_data), relevance, transmission_period);
    }
}

bool c_simulation_view_telemetry_provider::entity_is_active(long entity_index) const
{
    c_simulation_distributed_view * distributed_view = m_view->get_distributed_view();
    return distributed_view->m_entity_view.entity_is_active(entity_index);
}

bool c_simulation_view_telemetry_provider::entity_is_marked_for_deletion(long entity_index) const
{
    c_simulation_distributed_view * distributed_view = m_view->get_distributed_view();
    return distributed_view->m_entity_view.entity_is_marked_for_deletion(entity_index);
}

bool c_simulation_view_telemetry_provider::telemetry_of_client(void) const
{
    return m_view->is_client_view();
}

long c_simulation_view_telemetry_provider::get_machine_index(void) const
{
    return m_view->get_machine_index();
}

/* ---------- private code */
