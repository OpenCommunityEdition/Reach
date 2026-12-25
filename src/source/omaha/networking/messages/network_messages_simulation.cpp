/* ---------- headers */

#include "omaha\networking\messages\network_messages_simulation.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_simulation.cpp"

/* ---------- constants */

enum
{
    k_simulation_view_establishment_mode_bits = 3,
    k_simulation_signature_size_bits = 7,
    k_simulation_queue_element_type_bits = 4
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_network_message_view_establishment::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_view_establishment const * message = static_cast<s_network_message_view_establishment const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(35, message_storage_size==sizeof(struct s_network_message_view_establishment));
    assert_tag_debug_untracked_jul_11_2011(36, message->establishment_mode>=0 && message->establishment_mode<k_simulation_view_establishment_mode_count);
    assert_tag_debug_untracked_jul_11_2011(37, message->establishment_identifier==NONE || message->establishment_identifier>=0);

    packet->push_structure("view-establishment", NONE, 0);
    packet->write_integer("establishment-mode", message->establishment_mode, k_simulation_view_establishment_mode_bits);
    packet->write_bool("establishment-identifier-exists", message->establishment_identifier != NONE);
    if (message->establishment_identifier != NONE)
    {
        packet->write_integer("establishment-identifier", static_cast<unsigned long>(message->establishment_identifier), 32);
    }
    packet->write_bool("signature-exists", message->signature_exists);
    if (message->signature_exists)
    {
        assert_tag_debug_untracked_jul_11_2011(50, message->signature_size_bytes>=0 && message->signature_size_bytes<=sizeof(message->signature_data));

        packet->write_integer("signature-size", static_cast<unsigned long>(message->signature_size_bytes), k_simulation_signature_size_bits);
        if (message->signature_size_bytes > 0)
        {
            packet->write_raw_data("signature-data", message->signature_data, message->signature_size_bytes * 8);
        }
    }
    packet->write_bool("game_options_checksum_exists", message->game_options_checksum_exists);
    if (message->game_options_checksum_exists)
    {
        packet->write_integer("game_options_checksum", message->game_options_checksum, 32);
    }
    packet->pop_structure("view-establishment", NONE);
}

bool c_network_message_view_establishment::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_view_establishment * message = static_cast<s_network_message_view_establishment *>(message_storage);
    bool message_success = true;

    assert_tag_debug_untracked_jul_11_2011(78, message_storage_size==sizeof(struct s_network_message_view_establishment));

    packet->push_structure("view-establishment", NONE, 0);
    message->establishment_mode = static_cast<e_simulation_view_establishment_mode>(packet->read_integer("establishment-mode", k_simulation_view_establishment_mode_bits));
    if (packet->read_bool("establishment-identifier-exists"))
    {
        message->establishment_identifier = static_cast<long>(packet->read_integer("establishment-identifier", 32));
    }
    else
    {
        message->establishment_identifier = NONE;
    }
    message->signature_exists = packet->read_bool("signature-exists");
    if (message->signature_exists)
    {
        message->signature_size_bytes = static_cast<long>(packet->read_integer("signature-size", k_simulation_signature_size_bits));
        if (message->signature_size_bytes > 0 && static_cast<unsigned long>(message->signature_size_bytes) <= sizeof(message->signature_data))
        {
            packet->read_raw_data("signature-data", message->signature_data, message->signature_size_bytes * 8);
        }
    }
    message->game_options_checksum_exists = packet->read_bool("game_options_checksum_exists");
    if (message->game_options_checksum_exists)
    {
        message->game_options_checksum = packet->read_integer("game_options_checksum", 32);
    }
    packet->pop_structure("view-establishment", NONE);

    message_success = message_success && !packet->error_occurred();
    message_success = message_success && (message->establishment_mode >= 0 && message->establishment_mode < k_simulation_view_establishment_mode_count);
    message_success = message_success && (message->establishment_identifier == NONE || message->establishment_identifier >= 0);
    message_success = message_success && (!message->signature_exists || (message->signature_size_bytes >= 0 && static_cast<unsigned long>(message->signature_size_bytes) <= sizeof(message->signature_data)));
    return message_success;
}

void c_network_message_player_acknowledge::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_player_acknowledge const * message = static_cast<s_network_message_player_acknowledge const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(128, message_storage_size==sizeof(struct s_network_message_player_acknowledge));
    assert_tag_debug_untracked_jul_11_2011(129, (message->player_in_game_mask & ~message->player_valid_mask).is_clear());

    packet->push_structure("player-acknowledge", NONE, 0);
    packet->write_flags("player-valid-mask", message->player_valid_mask);
    packet->write_flags("player-in-game-mask", message->player_in_game_mask);

    long player_index;
    for (player_index = 0; player_index < k_maximum_players; player_index++)
    {
        if (message->player_valid_mask.test(player_index))
        {
            packet->write_raw_data("player-identifier", &message->player_identifiers[player_index], sizeof(message->player_identifiers[player_index]) * 8);
        }
    }
    packet->pop_structure("player-acknowledge", NONE);
}

bool c_network_message_player_acknowledge::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_player_acknowledge * message = static_cast<s_network_message_player_acknowledge *>(message_storage);
    bool message_success = true;

    assert_tag_debug_untracked_jul_11_2011(162, message_storage_size==sizeof(struct s_network_message_player_acknowledge));

    packet->push_structure("player-acknowledge", NONE, 0);
    packet->read_flags("player-valid-mask", &message->player_valid_mask);
    packet->read_flags("player-in-game-mask", &message->player_in_game_mask);

    long player_index;
    for (player_index = 0; player_index < k_maximum_players; player_index++)
    {
        if (message->player_valid_mask.test(player_index))
        {
            packet->read_raw_data("player-identifier", &message->player_identifiers[player_index], sizeof(message->player_identifiers[player_index]) * 8);
        }
    }
    packet->pop_structure("player-acknowledge", NONE);

    message_success = message_success && !packet->error_occurred();
    message_success = message_success && (message->player_in_game_mask & ~message->player_valid_mask).is_clear();
    return message_success;
}

void c_network_message_update_queue_element::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_update_queue_element const * message = static_cast<s_network_message_update_queue_element const *>(message_storage);
    void const * element_data = offset_pointer(message_storage, sizeof(s_network_message_update_queue_element));

    packet->push_structure("simulation-queue-element", NONE, 0);
    packet->write_integer("element-type", message->element_type, k_simulation_queue_element_type_bits);
    packet->write_raw_data("payload", element_data, (message_storage_size - sizeof(s_network_message_update_queue_element)) * 8);
    packet->pop_structure("simulation-queue-element", NONE);
}

bool c_network_message_update_queue_element::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_update_queue_element * message = static_cast<s_network_message_update_queue_element *>(message_storage);
    void * element_data = offset_pointer(message_storage, sizeof(s_network_message_update_queue_element));
    bool message_success = true;

    assert_tag_debug_untracked_jul_11_2011(223, message_storage_size>=sizeof(struct s_network_message_update_queue_element));

    packet->push_structure("simulation-queue-element", NONE, 0);
    message->element_type = static_cast<long>(packet->read_integer("element-type", k_simulation_queue_element_type_bits));
    packet->read_raw_data("payload", element_data, (message_storage_size - sizeof(s_network_message_update_queue_element)) * 8);
    packet->pop_structure("simulation-queue-element", NONE);

    message_success = message_success && !packet->error_occurred();
    message_success = message_success && (message->element_type >= 0 && message->element_type < k_simulation_queue_element_type_count);
    return message_success;
}

void network_message_types_register_simulation(c_network_message_type_collection * message_collection)
{
    assert_tag_debug_untracked_jul_11_2011(249, message_collection);

    message_collection->register_message_type(
        _network_message_type_view_establishment,
        "view-establishment",
        0,
        sizeof(struct s_network_message_view_establishment),
        sizeof(struct s_network_message_view_establishment),
        c_network_message_view_establishment::encode,
        c_network_message_view_establishment::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_player_acknowledge,
        "player-acknowledge",
        0,
        sizeof(struct s_network_message_player_acknowledge),
        sizeof(struct s_network_message_player_acknowledge),
        c_network_message_player_acknowledge::encode,
        c_network_message_player_acknowledge::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_update_queue_element,
        "update-queue-element",
        1,
        sizeof(struct s_network_message_update_queue_element),
        k_simulation_queue_size_max,
        c_network_message_update_queue_element::encode,
        c_network_message_update_queue_element::decode,
        NULL,
        NULL);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
