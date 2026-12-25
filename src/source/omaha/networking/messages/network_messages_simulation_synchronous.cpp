#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_simulation_synchronous.cpp"

/* ---------- headers */

#include "omaha\networking\messages\network_messages_simulation_synchronous.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\aim_assist.h"
#include "omaha\game\game.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_network_synchronous_playback_control_bits = 1,
    k_network_synchronous_playback_control_identifier_bits = 5
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_network_message_synchronous_update::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_synchronous_update const * message = static_cast<s_network_message_synchronous_update const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(47, message_storage_size==sizeof(struct s_network_message_synchronous_update));

    packet->push_structure("synchronous-update", NONE, 0);
    simulation_update_encode(packet, reinterpret_cast<simulation_update const *>(message->simulation_update_data), true);
    packet->pop_structure("synchronous-update", NONE);

    packet->push_structure("synchronous-metadata", NONE, 0);
    packet->write_integer("metadata-flags", reinterpret_cast<s_simulation_update_metadata const *>(message->metadata_data)->flags.get_unsafe(), k_simulation_update_metadata_flags_count);
    if (reinterpret_cast<s_simulation_update_metadata const *>(message->metadata_data)->flags.test(_simulation_update_from_saved_film_bit))
    {
        packet->write_integer("saved-film-position", reinterpret_cast<s_simulation_update_metadata const *>(message->metadata_data)->saved_film_position, 32);
        packet->write_integer("saved-film-tick", reinterpret_cast<s_simulation_update_metadata const *>(message->metadata_data)->saved_film_tick, 32);
    }
    packet->pop_structure("synchronous-metadata", NONE);
}

bool c_network_message_synchronous_update::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_synchronous_update * message = static_cast<s_network_message_synchronous_update *>(message_storage);
    bool message_success = false;
    bool simulation_decoded = false;

    if (!game_in_progress() && !main_game_reset_in_progress())
    {
        generate_event(_event_warning, "networking:messaging:sync-update: game not in progress, can't decode update");
    }
    else if (game_is_playback() && game_is_multiplayer() && game_get_active_structure_bsp_mask() == 0)
    {
        generate_event(_event_warning, "networking:messaging:sync-update: game is mp playback, and we don't have a bsp loaded, can't decode update");
    }
    else
    {
        message_success = true;

        assert_tag_debug_untracked_jul_11_2011(86, message_storage_size==sizeof(struct s_network_message_synchronous_update));

        packet->push_structure("synchronous-update", NONE, 0);
        simulation_decoded = simulation_update_decode(packet, reinterpret_cast<simulation_update *>(message->simulation_update_data), true);
        packet->pop_structure("synchronous-update", NONE);

        packet->push_structure("synchronous-metadata", NONE, 0);
        unsigned short metadata_flags = static_cast<unsigned short>(packet->read_integer("metadata-flags", k_simulation_update_metadata_flags_count));
        reinterpret_cast<s_simulation_update_metadata *>(message->metadata_data)->flags.set_unsafe(metadata_flags);
        if (reinterpret_cast<s_simulation_update_metadata *>(message->metadata_data)->flags.test(_simulation_update_from_saved_film_bit))
        {
            reinterpret_cast<s_simulation_update_metadata *>(message->metadata_data)->saved_film_position = packet->read_integer("saved-film-position", 32);
            reinterpret_cast<s_simulation_update_metadata *>(message->metadata_data)->saved_film_tick = packet->read_integer("saved-film-tick", 32);
        }
        packet->pop_structure("synchronous-metadata", NONE);

        message_success = message_success && !packet->error_occurred();
        message_success = message_success && simulation_decoded;
        if (simulation_decoded && !message_success)
        {
            simulation_destroy_update(reinterpret_cast<simulation_update *>(message->simulation_update_data));
        }
    }

    return message_success;
}

bool c_network_message_synchronous_update::compare(long message_storage_size, void * message1_storage, void * message2_storage)
{
    s_network_message_synchronous_update * message1 = static_cast<s_network_message_synchronous_update *>(message1_storage);
    s_network_message_synchronous_update * message2 = static_cast<s_network_message_synchronous_update *>(message2_storage);
    bool updates_equal = simulation_update_compare(
        reinterpret_cast<simulation_update *>(message1->simulation_update_data),
        reinterpret_cast<simulation_update *>(message2->simulation_update_data));

    assert_tag_debug_untracked_jul_11_2011(130, message_storage_size==sizeof(struct s_network_message_synchronous_update));

    memset(&reinterpret_cast<simulation_update *>(message1->simulation_update_data)->bookkeeping_simulation_queue, 0, sizeof(c_simulation_queue));
    memset(&reinterpret_cast<simulation_update *>(message2->simulation_update_data)->bookkeeping_simulation_queue, 0, sizeof(c_simulation_queue));
    memset(&reinterpret_cast<simulation_update *>(message1->simulation_update_data)->game_simulation_queue, 0, sizeof(c_simulation_queue_array));
    memset(&reinterpret_cast<simulation_update *>(message2->simulation_update_data)->game_simulation_queue, 0, sizeof(c_simulation_queue_array));
    memset(reinterpret_cast<simulation_update *>(message1->simulation_update_data)->m_data_1CD0, 0, sizeof(reinterpret_cast<simulation_update *>(message1->simulation_update_data)->m_data_1CD0));
    memset(reinterpret_cast<simulation_update *>(message2->simulation_update_data)->m_data_1CD0, 0, sizeof(reinterpret_cast<simulation_update *>(message2->simulation_update_data)->m_data_1CD0));

    return updates_equal;
}

void c_network_message_synchronous_update::dispose(long message_storage_size, void * message_storage)
{
    s_network_message_synchronous_update * message = static_cast<s_network_message_synchronous_update *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(150, message_storage_size==sizeof(struct s_network_message_synchronous_update));

    simulation_destroy_update(reinterpret_cast<simulation_update *>(message->simulation_update_data));
}

void c_network_message_synchronous_playback_control::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_synchronous_playback_control const * message = static_cast<s_network_message_synchronous_playback_control const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(165, message_storage_size==sizeof(struct s_network_message_synchronous_playback_control));
    assert_tag_debug_untracked_jul_11_2011(166, message->type>=0 && message->type<k_network_synchronous_playback_control_count);

    packet->push_structure("synchronous-playback-control", NONE, 0);
    packet->write_integer("type", message->type, k_network_synchronous_playback_control_bits);
    packet->write_integer("identifier", message->identifier + 1, k_network_synchronous_playback_control_identifier_bits);
    packet->write_bool("update-number-exists", message->update_number != NONE);
    if (message->update_number != NONE)
    {
        packet->write_integer("update-number", message->update_number, 32);
    }
    packet->pop_structure("synchronous-playback-control", NONE);
}

bool c_network_message_synchronous_playback_control::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_synchronous_playback_control * message = static_cast<s_network_message_synchronous_playback_control *>(message_storage);
    bool message_success = true;

    assert_tag_debug_untracked_jul_11_2011(190, message_storage_size==sizeof(struct s_network_message_synchronous_playback_control));

    packet->push_structure("synchronous-playback-control", NONE, 0);
    message->type = static_cast<e_network_synchronous_playback_control>(packet->read_integer("type", k_network_synchronous_playback_control_bits));
    message->identifier = packet->read_integer("identifier", k_network_synchronous_playback_control_identifier_bits) - 1;
    if (packet->read_bool("update-number-exists"))
    {
        message->update_number = packet->read_integer("update-number", 32);
    }
    else
    {
        message->update_number = NONE;
    }
    packet->pop_structure("synchronous-playback-control", NONE);

    message_success = message_success && !packet->error_occurred();
    message_success = message_success && message->type >= 0 && message->type < k_network_synchronous_playback_control_count;

    return message_success;
}

void c_network_message_synchronous_actions::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_synchronous_actions const * message = static_cast<s_network_message_synchronous_actions const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(223, message_storage_size==sizeof(struct s_network_message_synchronous_actions));

    packet->push_structure("synchronous-actions", NONE, 0);
    packet->write_integer("action-number", message->m_unknown_00, 32);
    packet->write_integer("current-update-number", message->m_unknown_04 + 1, 32);
    packet->write_integer("user-flags", message->m_unknown_08, k_number_of_input_users);

    for (e_input_user_index user_index = first_input_user(); user_index != k_input_user_none; user_index = next_input_user(user_index))
    {
        if (TEST_BIT(message->m_unknown_08, user_index))
        {
            player_action_encode(packet, &message->actions[user_index]);
        }
    }

    packet->pop_structure("synchronous-actions", NONE);
}

bool c_network_message_synchronous_actions::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_synchronous_actions * message = static_cast<s_network_message_synchronous_actions *>(message_storage);
    bool message_success = true;

    assert_tag_debug_untracked_jul_11_2011(254, message_storage_size==sizeof(struct s_network_message_synchronous_actions));

    packet->push_structure("synchronous-actions", NONE, 0);
    message->m_unknown_00 = packet->read_integer("action-number", 32);
    message->m_unknown_04 = packet->read_integer("current-update-number", 32) - 1;
    message->m_unknown_08 = packet->read_integer("user-flags", k_number_of_input_users);

    for (e_input_user_index user_index = first_input_user(); user_index != k_input_user_none; user_index = next_input_user(user_index))
    {
        if (TEST_BIT(message->m_unknown_08, user_index))
        {
            message_success = message_success && player_action_decode(packet, &message->actions[user_index]);

            s_aim_assist_targeting_result * targeting = reinterpret_cast<c_opaque_data<s_aim_assist_targeting_result, 40, 4> *>(message->actions[user_index].m_targeting_data)->get();
            if (!aim_assist_targeting_valid(targeting))
            {
                aim_assist_targeting_clear(targeting);
            }
        }
    }

    packet->pop_structure("synchronous-actions", NONE);

    message_success = message_success && !packet->error_occurred();
    message_success = message_success && message->m_unknown_00 >= 0;
    message_success = message_success && message->m_unknown_04 >= NONE;

    return message_success;
}

bool c_network_message_synchronous_actions::compare(long message_storage_size, void * message1_storage, void * message2_storage)
{
    s_network_message_synchronous_actions const * message1 = static_cast<s_network_message_synchronous_actions const *>(message1_storage);
    s_network_message_synchronous_actions * message2 = static_cast<s_network_message_synchronous_actions *>(message2_storage);
    bool messages_equal = true;

    assert_tag_debug_untracked_jul_11_2011(305, message_storage_size==sizeof(struct s_network_message_synchronous_actions));

    if (message1->m_unknown_08 == message2->m_unknown_08)
    {
        for (e_input_user_index user_index = first_input_user(); user_index != k_input_user_none; user_index = next_input_user(user_index))
        {
            if (TEST_BIT(message1->m_unknown_08, user_index))
            {
                messages_equal = messages_equal && player_action_compare(&message1->actions[user_index], &message2->actions[user_index]);
            }
        }
    }
    else
    {
        messages_equal = false;
    }

    return messages_equal;
}

void c_network_message_synchronous_actions::dispose(long message_storage_size, void * message_storage)
{
}

void c_network_message_synchronous_acknowledge::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_synchronous_acknowledge const * message = static_cast<s_network_message_synchronous_acknowledge const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(344, message_storage_size==sizeof(struct s_network_message_synchronous_acknowledge));

    packet->push_structure("synchronous-acknowledge", NONE, 0);
    packet->write_integer("current-update-number", message->m_unknown_00 + 1, 32);
    packet->pop_structure("synchronous-acknowledge", NONE);
}

bool c_network_message_synchronous_acknowledge::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_synchronous_acknowledge * message = static_cast<s_network_message_synchronous_acknowledge *>(message_storage);
    bool message_success = true;

    assert_tag_debug_untracked_jul_11_2011(362, message_storage_size==sizeof(struct s_network_message_synchronous_acknowledge));

    packet->push_structure("synchronous-acknowledge", NONE, 0);
    message->m_unknown_00 = packet->read_integer("current-update-number", 32) - 1;
    packet->pop_structure("synchronous-acknowledge", NONE);

    message_success = message_success && !packet->error_occurred();
    message_success = message_success && message->m_unknown_00 >= NONE;

    return message_success;
}

void c_network_message_synchronous_join_catchup::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_synchronous_join_catchup const * message = static_cast<s_network_message_synchronous_join_catchup const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(382, message_storage_size==sizeof(struct s_network_message_synchronous_join_catchup));

    packet->push_structure("synchronous-join-catchup", NONE, 0);
    packet->write_enum("source", message->m_source);
    packet->write_enum("type", message->m_type);

    bool has_range =
        message->m_type == _network_message_synchronous_join_catchup_type_request_simulation_updates ||
        message->m_type == _network_message_synchronous_join_catchup_type_notify_expected_simulation_updates ||
        message->m_type == _network_message_synchronous_join_catchup_type_request_simulation_update_history_range ||
        message->m_type == _network_message_synchronous_join_catchup_type_response_simulation_update_history_range ||
        message->m_type == _network_message_synchronous_join_catchup_type_simulation_update;
    if (has_range)
    {
        packet->write_integer("lower-bound", message->m_update_range.lower_bound, 32);
        packet->write_integer("upper-bound", message->m_update_range.upper_bound, 32);
    }

    if (message->m_type == _network_message_synchronous_join_catchup_type_simulation_update)
    {
        packet->write_integer("update-number", message->m_update_number, 32);
        packet->write_integer("encoded-size", message->m_encoded_size, 32);
        packet->write_raw_data("encoded-data", message->m_buffer, message->m_encoded_size * 8);
    }

    packet->pop_structure("synchronous-join-catchup", NONE);
}

bool c_network_message_synchronous_join_catchup::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_synchronous_join_catchup * message = static_cast<s_network_message_synchronous_join_catchup *>(message_storage);
    bool message_success = true;

    assert_tag_debug_untracked_jul_11_2011(424, message_storage_size==sizeof(s_network_message_synchronous_join_catchup));

    packet->push_structure("synchronous-join-catchup", NONE, 0);
    packet->read_enum("source", &message->m_source);
    packet->read_enum("type", &message->m_type);

    bool message_has_range =
        message->m_type == _network_message_synchronous_join_catchup_type_request_simulation_updates ||
        message->m_type == _network_message_synchronous_join_catchup_type_notify_expected_simulation_updates ||
        message->m_type == _network_message_synchronous_join_catchup_type_request_simulation_update_history_range ||
        message->m_type == _network_message_synchronous_join_catchup_type_response_simulation_update_history_range ||
        message->m_type == _network_message_synchronous_join_catchup_type_simulation_update;
    if (message_has_range)
    {
        message->m_update_range.lower_bound = packet->read_integer("lower-bound", 32);
        message->m_update_range.upper_bound = packet->read_integer("upper-bound", 32);
        message_success = message_success && message->m_update_range.valid();
    }

    if (message->m_type == _network_message_synchronous_join_catchup_type_simulation_update)
    {
        message->m_update_number = packet->read_integer("update-number", 32);
        message->m_encoded_size = packet->read_integer("encoded-size", 32);
        if (message->m_encoded_size > 0)
        {
            message->m_buffer = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 458, 13, message->m_encoded_size);
            if (message->m_buffer == NULL)
            {
                generate_event(_event_critical, "networking:messages: failed to allocate %d bytes for catchup message", message->m_buffer);
                message_success = false;
            }
            else
            {
                packet->read_raw_data("encoded-data", message->m_buffer, message->m_encoded_size * 8);
            }
        }
    }

    packet->pop_structure("synchronous-join-catchup", NONE);

    message_success = message_success && !packet->error_occurred();

    return message_success;
}

bool c_network_message_synchronous_join_catchup::compare(long message_storage_size, void * message1_storage, void * message2_storage)
{
    bool success = true;
    s_network_message_synchronous_join_catchup * message1 = static_cast<s_network_message_synchronous_join_catchup *>(message1_storage);
    s_network_message_synchronous_join_catchup * message2 = static_cast<s_network_message_synchronous_join_catchup *>(message2_storage);

    assert_tag_debug_untracked_jul_11_2011(489, message_storage_size==sizeof(s_network_message_synchronous_join_catchup));

    if (message1->m_type != message2->m_type)
    {
        success = false;
    }
    else
    {
        if (message1->m_type == _network_message_synchronous_join_catchup_type_simulation_update)
        {
            if (message1->m_encoded_size != message2->m_encoded_size)
            {
                success = false;
            }
            else if (memcmp(message1->m_buffer, message2->m_buffer, message1->m_encoded_size) != 0)
            {
                success = false;
            }

            message1->m_buffer = NULL;
            message2->m_buffer = NULL;
        }

        success = success && memcmp(message1, message2, sizeof(s_network_message_synchronous_join_catchup)) == 0;
    }

    return success;
}

void c_network_message_synchronous_join_catchup::dispose(long message_storage_size, void * message_storage)
{
    s_network_message_synchronous_join_catchup * message = static_cast<s_network_message_synchronous_join_catchup *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(529, message_storage_size==sizeof(s_network_message_synchronous_join_catchup));

    if (message->m_type == _network_message_synchronous_join_catchup_type_simulation_update)
    {
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 535, 13, message->m_buffer);
    }
}

void network_message_types_register_simulation_synchronous(c_network_message_type_collection * message_collection)
{
    assert_tag_debug_untracked_jul_11_2011(546, message_collection);

    message_collection->register_message_type(
        _network_message_type_synchronous_update,
        "synchronous-update",
        0,
        sizeof(s_network_message_synchronous_update),
        sizeof(s_network_message_synchronous_update),
        c_network_message_synchronous_update::encode,
        c_network_message_synchronous_update::decode,
        c_network_message_synchronous_update::compare,
        c_network_message_synchronous_update::dispose);

    message_collection->register_message_type(
        _network_message_type_synchronous_playback_control,
        "synchronous-playback-control",
        0,
        sizeof(s_network_message_synchronous_playback_control),
        sizeof(s_network_message_synchronous_playback_control),
        c_network_message_synchronous_playback_control::encode,
        c_network_message_synchronous_playback_control::decode,
        NULL,
        NULL);

    message_collection->register_message_type(
        _network_message_type_synchronous_actions,
        "synchronous-actions",
        0,
        sizeof(s_network_message_synchronous_actions),
        sizeof(s_network_message_synchronous_actions),
        c_network_message_synchronous_actions::encode,
        c_network_message_synchronous_actions::decode,
        c_network_message_synchronous_actions::compare,
        c_network_message_synchronous_actions::dispose);

    message_collection->register_message_type(
        _network_message_type_synchronous_acknowledge,
        "synchronous-acknowledge",
        0,
        sizeof(s_network_message_synchronous_acknowledge),
        sizeof(s_network_message_synchronous_acknowledge),
        c_network_message_synchronous_acknowledge::encode,
        c_network_message_synchronous_acknowledge::decode,
        NULL,
        NULL);

    message_collection->register_message_type(
        _network_message_type_synchronous_join_catchup,
        "synchronous-join-catchup",
        0,
        sizeof(s_network_message_synchronous_join_catchup),
        sizeof(s_network_message_synchronous_join_catchup),
        c_network_message_synchronous_join_catchup::encode,
        c_network_message_synchronous_join_catchup::decode,
        c_network_message_synchronous_join_catchup::compare,
        c_network_message_synchronous_join_catchup::dispose);
}

/* ---------- private code */
