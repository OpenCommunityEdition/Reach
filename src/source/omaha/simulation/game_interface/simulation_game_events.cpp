/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_events.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\replication\replication_entity.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\objects.h"
#include "omaha\simulation\game_interface\simulation_game_objects.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_event_handler.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_queue_events.h"
#include "omaha\simulation\simulation_type_collection.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\game_interface\\simulation_game_events.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void simulation_event_generate_for_authority(e_simulation_event_type event_type, long object_reference_count, long const * object_reference_indices, long event_payload_size, void * event_payload)
{
    if (game_is_authoritative())
    {
        simulation_event_generate_for_simulation_queue(event_type, object_reference_count, object_reference_indices, event_payload_size, event_payload);
    }
    else
    {
        simulation_event_generate_for_remote_peers(event_type, object_reference_count, object_reference_indices, NONE, event_payload_size, event_payload);
    }
}

void simulation_event_generate_for_clients(e_simulation_event_type event_type, long object_reference_count, long const * object_reference_indices, long exclude_player_index, long event_payload_size, void const * event_payload)
{
    assert_tag_debug_untracked_jul_11_2011(76, game_is_authoritative());
    simulation_event_generate_for_remote_peers(event_type, object_reference_count, object_reference_indices, exclude_player_index, event_payload_size, event_payload);
}

void simulation_event_generate_for_client(e_simulation_event_type event_type, long object_reference_count, long const * object_reference_indices, long exclusive_player_index, long event_payload_size, void const * event_payload)
{
    c_simulation_world * world = simulation_get_world();
    if (world->is_distributed())
    {
        c_simulation_event_handler const * event_handler = world->get_event_handler();
        generate_event(_event_verbose, "networking:simulation:event: generating exclusive event %d/%s", event_type, event_handler->get_event_type_name(event_type));
        if (world->is_authority())
        {
            if (exclusive_player_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:event: not sending exclusive event %d/%s for player_index NONE", event_type, event_handler->get_event_type_name(event_type));
            }
            else
            {
                player_datum const * player = DATUM_GET(player_data, player_datum, exclusive_player_index);
                long machine_index_by_identifier = NONE;
                if (player->machine_index != NONE)
                {
                    s_machine_identifier const * player_machine_identifier = players_get_machine_identifier(player->machine_index);
                    machine_index_by_identifier = world->get_machine_index_by_identifier(player_machine_identifier);
                }
                if (machine_index_by_identifier == NONE)
                {
                    generate_event(_event_warning, "networking:simulation:event: not sending exclusive event %d/%s as player machine_index not found in simulation (machine %d/%d)", event_type, event_handler->get_event_type_name(event_type), player->machine_index, machine_index_by_identifier);
                }
                else
                {
                    event_handler_send_event(FLAG(machine_index_by_identifier), event_type, object_reference_count, object_reference_indices, event_payload_size, event_payload);
                }
            }
        }
    }
}

void simulation_event_generate_for_client_player_list(e_simulation_event_type event_type, long object_reference_count, long const * object_reference_indices, long const * exclusive_player_indices, long exclusive_player_count, long event_payload_size, void const * event_payload)
{
    c_simulation_world * world = simulation_get_world();
    if (world->is_distributed())
    {
        c_simulation_event_handler const * event_handler = world->get_event_handler();
        c_flags_no_init<long, unsigned long, 16, s_default_enum_string_resolver> exclusive_player_mask;
        exclusive_player_mask.clear();
        if (exclusive_player_indices == NULL || exclusive_player_count < 1 || exclusive_player_count > k_network_maximum_players_per_session)
        {
            generate_event(_event_warning, "networking:simulation:event: not sending exclusive list event %d/%s for invalid player list [count %d]", event_type, event_handler->get_event_type_name(event_type), exclusive_player_count);
            return;
        }
        for (long exclusive_player_list_index = 0; exclusive_player_list_index < exclusive_player_count; exclusive_player_list_index++)
        {
            long player_index = exclusive_player_indices[exclusive_player_list_index];
            if (player_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:event: exclusive player list has bad player index %d/%s", event_type, event_handler->get_event_type_name(event_type));
            }
            else
            {
                exclusive_player_mask.set(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), true);
            }
        }
        simulation_event_generate_for_client_player_mask(event_type, object_reference_count, object_reference_indices, exclusive_player_mask, event_payload_size, event_payload);
    }
}

void simulation_event_generate_for_client_player_mask(e_simulation_event_type event_type, long object_reference_count, long const * object_reference_indices, c_flags_no_init<long, unsigned long, 16, s_default_enum_string_resolver> exclusive_player_mask, long event_payload_size, void const * event_payload)
{
    c_simulation_world * world = simulation_get_world();
    if (world->is_distributed())
    {
        c_simulation_event_handler const * event_handler = world->get_event_handler();
        generate_event(_event_verbose, "networking:simulation:event: generating exclusive list event %d/%s", event_type, event_handler->get_event_type_name(event_type));
        if (world->is_authority())
        {
            unsigned long send_machine_mask = 0;
            for (long player_absolute_index = 0; player_absolute_index < k_network_maximum_players_per_session; player_absolute_index++)
            {
                if (exclusive_player_mask.test(player_absolute_index))
                {
                    player_datum const * player = static_cast<player_datum const *>(datum_try_and_get_absolute(player_data, player_absolute_index));
                    if (player == NULL)
                    {
                        generate_event(_event_warning, "networking:simulation:event: Failed to get a player for index %d for event %d/%s", player_absolute_index, event_type, event_handler->get_event_type_name(event_type));
                    }
                    else if (player->machine_index != NONE)
                    {
                        s_machine_identifier const * player_machine_identifier = players_get_machine_identifier(player->machine_index);
                        long machine_index_by_identifier = world->get_machine_index_by_identifier(player_machine_identifier);
                        if (machine_index_by_identifier != NONE)
                        {
                            SET_FLAG(send_machine_mask, machine_index_by_identifier, true);
                        }
                    }
                }
            }
            if (send_machine_mask == 0)
            {
                generate_event(_event_warning, "networking:simulation:event: exclusive player list for event %d/%s generated an invalid send machine mask", event_type, event_handler->get_event_type_name(event_type));
            }
            else
            {
                event_handler_send_event(send_machine_mask, event_type, object_reference_count, object_reference_indices, event_payload_size, event_payload);
            }
        }
    }
}

void simulation_event_generate_for_simulation_queue(e_simulation_event_type event_type, long object_reference_count, long const * object_reference_indices, long event_payload_size, void * event_payload)
{
    c_simulation_world * world = simulation_get_world();
    assert_tag_debug_untracked_jul_11_2011(298, !game_is_predicted());
    if (world->is_distributed())
    {
        c_simulation_event_handler const * event_handler = world->get_event_handler();
        long reference_entity_indices[2];
        simulation_event_build_entity_reference_indices(object_reference_count, object_reference_indices, reference_entity_indices, NUMBEROF(reference_entity_indices), event_type, event_handler);
        generate_event(_event_verbose, "networking:simulation:event: generating event %d/%s", event_type, event_handler->get_event_type_name(event_type));
        simulation_queue_event_insert(event_type, object_reference_count, object_reference_count > 0 ? reference_entity_indices : NULL, event_payload_size, event_payload);
    }
}

void simulation_event_generate_for_remote_peers(e_simulation_event_type event_type, long object_reference_count, long const * object_reference_indices, long exclude_player_index, long event_payload_size, void const * event_payload)
{
    c_simulation_world * world = simulation_get_world();
    if (world->is_distributed())
    {
        c_simulation_event_handler const * event_handler = world->get_event_handler();
        unsigned long send_machine_mask = 0xFFFFFFFF;
        generate_event(_event_verbose, "networking:simulation:event: generating event %d/%s", event_type, event_handler->get_event_type_name(event_type));
        if (world->is_authority() && exclude_player_index != NONE)
        {
            player_datum const * player = DATUM_GET(player_data, player_datum, exclude_player_index);
            if (player->machine_index != NONE)
            {
                s_machine_identifier const * player_machine_identifier = players_get_machine_identifier(player->machine_index);
                long machine_index_by_identifier = world->get_machine_index_by_identifier(player_machine_identifier);
                if (machine_index_by_identifier != NONE)
                {
                    SET_FLAG(send_machine_mask, machine_index_by_identifier, false);
                }
            }
        }
        event_handler_send_event(send_machine_mask, event_type, object_reference_count, object_reference_indices, event_payload_size, event_payload);
    }
}

void simulation_event_build_entity_reference_indices(long object_reference_count, long const * object_reference_indices, long * reference_entity_indices_out, long reference_entity_indices_count, e_simulation_event_type event_type, c_simulation_event_handler const * event_handler)
{
    c_simulation_world const * world = simulation_get_world();
    assert_tag_debug_untracked_jul_11_2011(393, object_reference_count<=reference_entity_indices_count);
    for (long reference_index = 0; reference_index < object_reference_count; reference_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(397, object_reference_indices);
        if (world->is_authority())
        {
            reference_entity_indices_out[reference_index] = simulation_object_get_authoritative_entity(object_reference_indices[reference_index]);
        }
        else
        {
            reference_entity_indices_out[reference_index] = simulation_object_get_predictive_entity(object_reference_indices[reference_index]);
        }
        if (object_reference_indices[reference_index] != NONE && reference_entity_indices_out[reference_index] != NONE)
        {
            e_replication_entity_encoding_type encoding_type = event_handler->get_event_entity_reference_encoding_type(event_type, reference_index);
            bool can_be_encoded = replication_entity_index_can_be_encoded(encoding_type, reference_entity_indices_out[reference_index]);
            if (!can_be_encoded)
            {
                static volatile long x_event_category_index = -1;
                s_event_properties properties = { _event_error, 0, x_event_category_index };
                if (event_query(&properties))
                {
                    long event_id = event_process(
                        &properties,
                        "simulation_event: Provided object isn't of a type that can be encoded using the encoding type specified in the definition of simulation event %s",
                        event_handler->get_event_type_name(event_type));
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &x_event_category_index);
                    }
                }
            }
        }
        if (object_reference_indices[reference_index] != NONE && reference_entity_indices_out[reference_index] == NONE)
        {
            bool object_is_being_deleted = TEST_BIT(DATUM_GET(object_header_data, object_header_datum, object_reference_indices[reference_index])->flags, _object_header_being_deleted_bit) != 0;
            if (!object_is_being_deleted)
            {
                generate_event(_event_error, "networking:simulation:event: generating exclusive event %d/%s on object [0x%08X] without a simulation entity", event_type, event_handler->get_event_type_name(event_type), object_reference_indices[reference_index]);
            }
        }
    }
}

void event_handler_send_event(unsigned long send_machine_mask, e_simulation_event_type event_type, long object_reference_count, long const * object_reference_indices, long event_payload_size, void const * event_payload)
{
    c_simulation_world * world = simulation_get_world();
    c_simulation_event_handler const * event_handler = world->get_event_handler();
    long cancel_timer_milliseconds = get_network_configuration().simulation.events[event_type].max_interval_ms;
    long reference_entity_indices[2];
    simulation_event_build_entity_reference_indices(object_reference_count, object_reference_indices, reference_entity_indices, NUMBEROF(reference_entity_indices), event_type, event_handler);
    event_handler->send_event(event_type, object_reference_count, object_reference_count > 0 ? reference_entity_indices : NULL, send_machine_mask, event_payload_size, event_payload, cancel_timer_milliseconds);
}

char const * simulation_event_get_name(e_simulation_event_type event_type)
{
    char const * result = "unknown";
    c_simulation_type_collection const * type_collection = simulation_get_type_collection();
    result = type_collection->get_event_type_name(event_type);
    return result;
}

long simulation_try_and_get_player_index_from_absolute_player_index(long absolute_player_index, e_simulation_event_type event_type)
{
    long player_index = player_try_and_get_player_index_from_absolute_player_index(absolute_player_index);
    if (player_index == NONE)
    {
        generate_event(_event_warning, "networking:simulation: %s not associated with a player.", simulation_event_get_name(event_type));
    }
    return player_index;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
