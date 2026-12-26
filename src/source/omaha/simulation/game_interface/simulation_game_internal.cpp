#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\game_interface\\simulation_game_internal.cpp"

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_internal.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\replication\replication_event.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\objects.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\game_interface\simulation_game_objects.h"
#include "omaha\simulation\priority\simulation_priority.h"
#include "omaha\simulation\simulation_damage_tracker.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_event_definition.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view_telemetry.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include <math.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float simulation_calculate_entity_relevance(long entity_count, long const * entity_indices, float zero_relevance_distance, s_simulation_view_telemetry_data const * telemetry_data, bool * out_player_in_set)
{
    float relevance;
    float minimum_distance_squared = k_real_max;
    bool player_in_set = false;
    bool player_zoomed_on_object = false;
    bool object_in_view_cone = false;
    bool object_in_aiming_cone = false;
    float zoom_relevance_bonus = 0.0f;
    long players_aiming_at_object_count = 0;
    long enemy_aiming_count = 0;
    float damage_taken_relevance = 0.0f;
    float damage_inflicted_relevance = 0.0f;
    assert_tag_debug_untracked_jul_11_2011(61, telemetry_data);
    assert_tag_debug_untracked_jul_11_2011(62, telemetry_data->number_of_players<=NUMBEROF(telemetry_data->players));
    for (long entity_num = 0; entity_num < entity_count; entity_num++)
    {
        for (long telemetry_player_index = 0; telemetry_player_index < telemetry_data->number_of_players; telemetry_player_index++)
        {
            long absolute_player_index = telemetry_data->players[telemetry_player_index].absolute_player_index;
            if (telemetry_data->players[telemetry_player_index].controlled_entity_index == entity_indices[entity_num])
            {
                player_in_set = true;
                break;
            }
            else
            {
                long object_index = simulation_object_get_replicated_object_from_entity(entity_indices[entity_num]);
                e_simulation_entity_type entity_type = simulation_entity_get_type(entity_indices[entity_num]);
                if (object_index != NONE)
                {
                    long control_player_index = NONE;
                    if (simulation_query_control(object_index, 0, &control_player_index) && telemetry_data->players[telemetry_player_index].absolute_player_index == DATUM_INDEX_TO_ABSOLUTE_INDEX(control_player_index))
                    {
                        player_in_set = true;
                        break;
                    }
                    float object_radius;
                    real_point3d object_position;
                    object_get_bounding_sphere(object_index, &object_position, &object_radius);
                    vector3d direction_to_object;
                    vector_from_points3d(&telemetry_data->players[telemetry_player_index].position, &object_position, &direction_to_object);
                    float distance_squared = magnitude_squared3d(&direction_to_object);
                    if (get_network_configuration().simulation.entities[entity_type].update_configuration.extra_44 != 0.0f)
                    {
                        object_radius *= get_network_configuration().simulation.entities[entity_type].update_configuration.extra_44;
                    }
                    float relative_distance_squared = distance_squared / real_max(object_radius * object_radius, 0.01f);
                    minimum_distance_squared = real_min(minimum_distance_squared, relative_distance_squared);
                    float direction_dot_product = 0.0f;
                    float aiming_tolerance = 1.0f;
                    if (dot_product3d(&direction_to_object, &telemetry_data->players[telemetry_player_index].desired_aiming_vector) > k_real_epsilon * 2.0f)
                    {
                        float direction_length = sqrtf(distance_squared);
                        assert_tag_debug_untracked_jul_11_2011(139, direction_length>=k_real_epsilon);
                        direction_dot_product = dot_product3d(&direction_to_object, &telemetry_data->players[telemetry_player_index].desired_aiming_vector) / direction_length;
                        if (telemetry_data->players[telemetry_player_index].desired_zoom_level != NONE)
                        {
                            switch (telemetry_data->players[telemetry_player_index].desired_zoom_level)
                            {
                            case 0:
                                aiming_tolerance = get_network_configuration().simulation.sub_0654.m_f32_0654;
                                zoom_relevance_bonus = get_network_configuration().simulation.sub_0654.m_f32_065C;
                                break;
                            case 1:
                                aiming_tolerance = get_network_configuration().simulation.sub_0654.m_f32_0658;
                                zoom_relevance_bonus = get_network_configuration().simulation.sub_0654.m_f32_0660;
                                break;
                            default:
                                generate_event(_event_error, "networking:simulation:internal: zoom level unknown? %d", telemetry_data->players[telemetry_player_index].desired_zoom_level);
                                break;
                            }
                            if (direction_dot_product >= aiming_tolerance)
                            {
                                player_zoomed_on_object = true;
                            }
                        }
                        if (direction_dot_product >= get_network_configuration().simulation.sub_068C.m_f32_068C)
                        {
                            object_in_view_cone = true;
                        }
                        if (direction_dot_product >= get_network_configuration().simulation.sub_068C.m_f32_0694)
                        {
                            object_in_aiming_cone = true;
                        }
                    }
                    {
                        player_datum const * player = static_cast<player_datum const *>(player_try_and_get_absolute(absolute_player_index));
                        if (player != NULL && player->aim_assist_object_index == object_index)
                        {
                            players_aiming_at_object_count++;
                        }
                    }
                    {
                        player_datum const * player = static_cast<player_datum const *>(player_try_and_get_absolute(absolute_player_index));
                        if (player != NULL && player->unit_index != NONE && TEST_BIT(_object_type_mask_unit, object_get_type(object_index)))
                        {
                            unit_datum const * unit = static_cast<unit_datum const *>(object_get_and_verify_type(object_index, _object_type_mask_unit));
                            if (unit->unit.player_index != NONE)
                            {
                                player_datum const * unit_player = DATUM_GET(player_data, player_datum, unit->unit.player_index);
                                bool is_enemy = game_engine_team_is_enemy(player->team.get_multiplayer_team(), unit_player->team.get_multiplayer_team());
                                if (is_enemy)
                                {
                                    bool targets_unit = unit_player->aim_assist_object_index == player->unit_index;
                                    bool targets_vehicle = unit_player->aim_assist_object_index == object_get_ultimate_parent(player->unit_index);
                                    if (targets_unit || targets_vehicle)
                                    {
                                        enemy_aiming_count++;
                                    }
                                }
                                if (is_enemy)
                                {
                                    s_sim_sub_0674 const * damage_configuration = &get_network_configuration().simulation.sub_0674;
                                    long ticks_since_damage_received = simulation_get_ticks_since_player_damaged_player(DATUM_INDEX_TO_ABSOLUTE_INDEX(unit->unit.player_index), absolute_player_index);
                                    long ticks_since_damage_dealt = simulation_get_ticks_since_player_damaged_player(absolute_player_index, DATUM_INDEX_TO_ABSOLUTE_INDEX(unit->unit.player_index));
                                    if (ticks_since_damage_received != NONE)
                                    {
                                        float seconds = game_ticks_to_seconds(static_cast<float>(ticks_since_damage_received));
                                        if (seconds < damage_configuration->m_f32_0688)
                                        {
                                            damage_taken_relevance += real_map_linear_intervals(0.0f, damage_configuration->m_f32_0688, damage_configuration->m_f32_0680, damage_configuration->m_f32_0684, seconds);
                                        }
                                    }
                                    if (ticks_since_damage_dealt != NONE)
                                    {
                                        float seconds = game_ticks_to_seconds(static_cast<float>(ticks_since_damage_dealt));
                                        if (seconds < damage_configuration->m_f32_067C)
                                        {
                                            damage_inflicted_relevance += real_map_linear_intervals(0.0f, damage_configuration->m_f32_067C, damage_configuration->m_f32_0674, damage_configuration->m_f32_0678, seconds);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (player_in_set)
        {
            break;
        }
    }
    if (player_in_set)
    {
        relevance = 1.0f;
    }
    else
    {
        if (zero_relevance_distance > 0.0f)
        {
            float distance = square_root(minimum_distance_squared);
            relevance = real_map_linear_intervals(0.0f, zero_relevance_distance, 1.0f, 0.0f, distance);
        }
        else
        {
            relevance = 0.0f;
        }
        relevance += get_network_configuration().simulation.sub_064C.m_f32_064C * players_aiming_at_object_count;
        relevance += get_network_configuration().simulation.sub_064C.m_f32_0650 * enemy_aiming_count;
        relevance += damage_taken_relevance;
        relevance += damage_inflicted_relevance;
        if (player_zoomed_on_object)
        {
            relevance += zoom_relevance_bonus;
        }
        if (object_in_view_cone)
        {
            relevance += get_network_configuration().simulation.sub_068C.m_f32_0690;
        }
        if (object_in_aiming_cone)
        {
            relevance += get_network_configuration().simulation.sub_068C.m_f32_0698;
        }
    }
    if (out_player_in_set != NULL)
    {
        *out_player_in_set = player_in_set;
    }
    relevance = simulation_priority_record_and_pin_relevance(relevance);
    return relevance;
}

float simulation_calculate_event_relevance(c_simulation_event_definition * event_definition, c_replication_outgoing_event const * event, float zero_relevance_distance, s_simulation_view_telemetry_data const * telemetry_data, bool * out_in_range)
{
    assert_tag_debug_untracked_jul_11_2011(365, event_definition);
    assert_tag_debug_untracked_jul_11_2011(366, event);
    long reference_count = event_definition->number_of_entity_references();
    long reference_indices[k_simulation_event_maximum_entity_references];
    assert_tag_debug_untracked_jul_11_2011(369, reference_count>0 && reference_count<=NUMBEROF(reference_indices));
    for (long reference_index = 0; reference_index < reference_count; reference_index++)
    {
        reference_indices[reference_index] = event->get_entity_reference(reference_index);
    }
    return simulation_calculate_entity_relevance(reference_count, reference_indices, zero_relevance_distance, telemetry_data, out_in_range);
}

float simulation_calculate_position_relevance(real_point3d const * position, float zero_relevance_distance, s_simulation_view_telemetry_data const * telemetry_data)
{
    float relevance = 0.0f;
    s_sim_sub_06B0 const * configuration = &get_network_configuration().simulation.sub_06B0;
    assert_tag_debug_untracked_jul_11_2011(391, telemetry_data->number_of_players<=NUMBEROF(telemetry_data->players));
    for (long telemetry_player_index = 0; telemetry_player_index < telemetry_data->number_of_players; telemetry_player_index++)
    {
        vector3d direction;
        vector_from_points3d(&telemetry_data->players[telemetry_player_index].position, position, &direction);
        float distance = normalize3d(&direction);
        if (distance < configuration->m_f32_06B0)
        {
            relevance = 1.0f;
            break;
        }
        else
        {
            float direction_dot_product = dot_product3d(&direction, &telemetry_data->players[telemetry_player_index].desired_aiming_vector);
            if (direction_dot_product > configuration->m_f32_06B4)
            {
                relevance = 1.0f;
                break;
            }
            else if ((direction_dot_product >= configuration->m_f32_06B8 && distance < zero_relevance_distance) || distance < configuration->m_f32_06BC)
            {
                relevance = MAX(relevance, (zero_relevance_distance - distance) / zero_relevance_distance);
            }
        }
    }
    relevance = simulation_priority_record_and_pin_relevance(relevance);
    return relevance;
}

long simulation_get_player_index_from_unit_object_glue_index(long unit_object_glue_index)
{
    long player_index = NONE;
    if (unit_object_glue_index != NONE)
    {
        long unit_index = simulation_object_glue_get_object_index(unit_object_glue_index);
        if (unit_index != NONE)
        {
            e_object_type object_type = object_get_type(unit_index);
            if (TEST_BIT(_object_type_mask_unit, object_type))
            {
                player_index = unit_get_current_or_last_weak_player_index(unit_index);
                if (player_index == NONE)
                {
                    long weapon_control_unit_index = unit_get_ultimate_weapon_control_unit_index(unit_index);
                    player_index = unit_get_current_or_last_weak_player_index(weapon_control_unit_index);
                }
                if (player_index == NONE)
                {
                    long motion_control_unit_index = unit_get_ultimate_motion_control_unit_index(unit_index);
                    player_index = unit_get_current_or_last_weak_player_index(motion_control_unit_index);
                }
            }
            else
            {
                generate_event(_event_warning, "networking:simulation:game_interface: unit_object_glue_index is not a unit.");
            }
        }
        else
        {
            generate_event(_event_warning, "networking:simulation:game_interface: failed to get a valid unit index from a unit_object_glue_index.");
        }
    }
    return datum_try_and_get(player_data, player_index) != NULL ? player_index : NONE;
}

/* ---------- private code */
