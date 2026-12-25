/* ---------- headers */

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\objects.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_entity_encoding.h"
#include "omaha\simulation\simulation_event_definition.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_queue_events.h"
#include "omaha\simulation\simulation_type_collection.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_queue_events.cpp"

#undef assert
#define assert(expression) assert_tag_debug_untracked_jul_11_2011(__LINE__, expression)

#ifndef _simulation_queue_element_type_event
#define _simulation_queue_element_type_event _simulation_queue_element_type_1
#endif

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void simulation_queue_event_insert(
    e_simulation_event_type event_type,
    long reference_count,
    long const * entity_reference_indices,
    long payload_size,
    void * payload)
{
    c_simulation_type_collection * type_collection = simulation_get_type_collection();
    c_simulation_event_definition * event_definition = type_collection->get_event_definition(event_type);
    long event_buffer_encoded_size_bytes = 0;
    bool success = false;
    long event_replication_family_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(64, VALID_INDEX(event_type, k_simulation_event_type_count));
    assert_tag_debug_untracked_jul_11_2011(65, game_is_distributed());
    assert_tag_debug_untracked_jul_11_2011(66, !game_is_playback());

    event_definition->prepare_event_data_for_gameworld(payload_size, payload);

    long simulation_object_glue_indices[k_simulation_event_maximum_entity_references];
    convert_entity_references_to_object_glue_references(
        entity_reference_indices,
        reference_count,
        simulation_object_glue_indices,
        NUMBEROF(simulation_object_glue_indices));

    unsigned char event_buffer[1024];
    success = encode_event_to_buffer(
        event_buffer,
        sizeof(event_buffer),
        &event_buffer_encoded_size_bytes,
        event_type,
        reference_count,
        simulation_object_glue_indices,
        payload,
        payload_size);

    event_replication_family_index = event_definition->get_replication_family_index(
        reference_count,
        simulation_object_glue_indices,
        payload_size,
        payload);

    if (!success)
    {
        generate_event(
            _event_error,
            "networking:simulation:queue: failed to encode event for simulation queue type %d payload size %d",
            event_type,
            payload_size);
    }
    else
    {
        c_simulation_world * world = simulation_get_world();
        c_simulation_queue_element * element = NULL;
        world->simulation_queue_allocate(_simulation_queue_element_type_event, event_buffer_encoded_size_bytes, &element);

        if (element == NULL)
        {
            if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
            {
                generate_event(
                    _event_warning,
                    "networking:simulation:queue: failed to allocate element for event %d/%d",
                    event_type,
                    event_buffer_encoded_size_bytes);
            }
            else
            {
                generate_event(
                    _event_critical,
                    "networking:simulation:queue: failed to allocate element for event %d/%d",
                    event_type,
                    event_buffer_encoded_size_bytes);
            }
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(123, event_replication_family_index==NONE || IN_RANGE_INCLUSIVE(event_replication_family_index, 0, BYTE_MAX));
            element->m_user_sort_key0 = static_cast<unsigned char>(event_replication_family_index);
            memcpy(element->m_data, event_buffer, event_buffer_encoded_size_bytes);
            world->simulation_queue_enqueue(element);
        }
    }
}

void simulation_queue_event_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(145, element);
    assert_tag_debug_untracked_jul_11_2011(146, element->m_type == _simulation_queue_element_type_event);

    bool success = false;
    s_simulation_queue_decoded_event_data decoded_event_data;
    if (sizeof(decoded_event_data) >= 64 || (sizeof(decoded_event_data) % sizeof(unsigned long)) != 0)
    {
        memset_big_crossplatform_internal(&decoded_event_data, 0, sizeof(decoded_event_data));
    }
    else if (!(pointer_is_aligned(&decoded_event_data, 2) && (sizeof(decoded_event_data) % sizeof(unsigned long)) == 0))
    {
        memset_big_crossplatform_internal(&decoded_event_data, 0, sizeof(decoded_event_data));
    }
    else
    {
        unsigned long byte_val;
        unsigned long fill_word;
        unsigned long word_count = sizeof(decoded_event_data) / sizeof(unsigned long);
        byte_val = 0;
        fill_word = 0;
        for (unsigned long word_index = 0; word_index < sizeof(decoded_event_data) / sizeof(unsigned long); word_index++)
        {
            reinterpret_cast<unsigned long *>(&decoded_event_data)[word_index] = 0;
        }
    }

    success = decode_event_from_buffer(
        static_cast<unsigned char *>(element->m_data),
        element->m_data_size,
        &decoded_event_data);

    if (!success)
    {
        generate_event(
            _event_error,
            "networking:simulation:queue: failed to decode event for simulation queue");
    }
    else
    {
        c_simulation_type_collection * type_collection = simulation_get_type_collection();
        c_simulation_event_definition * event_definition = type_collection->get_event_definition(decoded_event_data.event_type);

        event_definition->apply_game_event(
            decoded_event_data.reference_count,
            (decoded_event_data.reference_count > 0) ? decoded_event_data.simulation_object_glue_indices : NULL,
            decoded_event_data.payload_size,
            (decoded_event_data.payload_size > 0) ? decoded_event_data.payload : NULL);
    }
}

long simulation_queue_event_get_replication_family_index(
    e_simulation_event_type event_type,
    long reference_count,
    long const * entity_reference_indices,
    long payload_size,
    void const * payload)
{
    long replication_family_index = NONE;
    long const maximum_event_payload_size = 1024;
    if (payload_size <= maximum_event_payload_size && network_configuration_event_type_is_in_replication_family(event_type))
    {
        c_simulation_type_collection * type_collection = simulation_get_type_collection();
        c_simulation_event_definition * event_definition = type_collection->get_event_definition(event_type);
        unsigned char event_payload_copy[maximum_event_payload_size];
        memcpy(event_payload_copy, payload, payload_size);
        event_definition->prepare_event_data_for_gameworld(payload_size, event_payload_copy);

        long simulation_object_glue_indices[k_simulation_event_maximum_entity_references];
        convert_entity_references_to_object_glue_references(
            entity_reference_indices,
            reference_count,
            simulation_object_glue_indices,
            NUMBEROF(simulation_object_glue_indices));

        replication_family_index = event_definition->get_replication_family_index(
            reference_count,
            simulation_object_glue_indices,
            payload_size,
            payload);
    }

    return replication_family_index;
}

void convert_entity_references_to_object_glue_references(
    long const * entity_reference_indices,
    long reference_count,
    long * simulation_object_glue_indices,
    long simulation_object_glue_indices_count)
{
    assert_tag_debug_untracked_jul_11_2011(222, reference_count <= simulation_object_glue_indices_count);

    if (reference_count > 0)
    {
        for (long reference_index = 0; reference_index < reference_count; reference_index++)
        {
            simulation_object_glue_indices[reference_index] =
                simulation_entity_get_simulation_object_glue_index(entity_reference_indices[reference_index]);

            if (simulation_object_glue_indices[reference_index] != NONE)
            {
                assert_tag_debug_untracked_jul_11_2011(
                    233,
                    simulation_object_glue_index_valid(simulation_object_glue_indices[reference_index]));
            }

            if (entity_reference_indices[reference_index] != NONE &&
                simulation_object_glue_indices[reference_index] == NONE)
            {
                generate_event(
                    _event_warning,
                    "networking:simulation:event: failed to convert entity index 0x%8X to object_glue index for simulation queue (event)",
                    entity_reference_indices[reference_index]);
            }
        }
    }
}

bool encode_event_to_buffer(
    unsigned char * buffer,
    long buffer_size,
    long * encoded_size_bytes_out,
    e_simulation_event_type event_type,
    long reference_count,
    long const * simulation_object_glue_indices,
    void const * event_payload,
    long payload_size)
{
    bool success = false;
    c_bitstream event_bitstream(buffer, buffer_size);

    assert_tag_debug_untracked_jul_11_2011(261, VALID_INDEX(event_type, k_simulation_event_type_count));

    event_bitstream.begin_writing(1);
    event_bitstream.write_integer("event-type", event_type, k_simulation_event_type_bits);
    event_bitstream.write_integer("reference-count", static_cast<unsigned long>(reference_count), 2);

    for (long reference_index = 0; reference_index < reference_count; reference_index++)
    {
        long simulation_object_glue_index = simulation_object_glue_indices[reference_index];
        event_bitstream.write_bool("object_glue-index-exists", simulation_object_glue_index != NONE);

        if (simulation_object_glue_index != NONE)
        {
            simulation_object_glue_index_encode(&event_bitstream, simulation_object_glue_index);
        }
    }

    {
        c_simulation_type_collection * type_collection = simulation_get_type_collection();
        c_simulation_event_definition * event_definition = type_collection->get_event_definition(event_type);

        event_definition->event_payload_encode(payload_size, event_payload, &event_bitstream, false, false);
    }

    event_bitstream.finish_writing(NULL);
    *encoded_size_bytes_out = event_bitstream.get_space_used_in_bytes();

    success = !event_bitstream.error_occurred();
    return success;
}

bool decode_event_from_buffer(
    unsigned char * buffer,
    long buffer_size,
    s_simulation_queue_decoded_event_data * decoded_event_data)
{
    bool success = false;
    c_bitstream event_bitstream(buffer, buffer_size);

    event_bitstream.begin_reading();

    decoded_event_data->event_type = static_cast<e_simulation_event_type>(
        event_bitstream.read_integer("event-type", k_simulation_event_type_bits));
    decoded_event_data->reference_count = static_cast<long>(
        event_bitstream.read_integer("reference-count", 2));

    if (!VALID_INDEX(decoded_event_data->event_type, k_simulation_event_type_count))
    {
        generate_event(
            _event_error,
            "networking:simulation:queue:events: failed to decode event (bad event type %d)",
            decoded_event_data->event_type);
    }
    else if (decoded_event_data->reference_count > NUMBEROF(decoded_event_data->simulation_object_glue_indices))
    {
        generate_event(
            _event_error,
            "networking:simulation:queue:events: crazy reference count during decode %d",
            decoded_event_data->reference_count);
    }
    else
    {
        long reference_index;
        for (reference_index = 0; reference_index < decoded_event_data->reference_count; reference_index++)
        {
            if (event_bitstream.read_bool("object_glue-index-exists"))
            {
                simulation_object_glue_index_decode(
                    &event_bitstream,
                    &decoded_event_data->simulation_object_glue_indices[reference_index]);
            }
            else
            {
                decoded_event_data->simulation_object_glue_indices[reference_index] = NONE;
            }
        }

        c_simulation_type_collection * type_collection = simulation_get_type_collection();
        c_simulation_event_definition * event_definition = type_collection->get_event_definition(decoded_event_data->event_type);

        decoded_event_data->payload_size = event_definition->payload_size();

        if (decoded_event_data->payload_size > NUMBEROF(decoded_event_data->payload))
        {
            generate_event(
                _event_error,
                "networking:simulation:queue:events: invalid event payload size %d",
                decoded_event_data->payload_size);
        }
        else
        {
            if (decoded_event_data->payload_size > 0 &&
                !event_definition->event_payload_decode(
                    decoded_event_data->payload_size,
                    decoded_event_data->payload,
                    &event_bitstream,
                    false))
            {
                generate_event(
                    _event_warning,
                    "networking:simulation:queue:events: failed to decode event payload type %d",
                    decoded_event_data->event_type);
            }

            success = !event_bitstream.error_occurred();
            event_bitstream.finish_reading();
        }
    }

    return success;
}

/* ---------- private code */
