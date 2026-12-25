/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\messages\network_messages_out_of_band.h"
#include "omaha\networking\network_utilities.h"

#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\sound\game_sound.h"
#include "omaha\simulation\simulation_queue.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_out_of_band.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_network_message_ping::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_ping const * message = static_cast<s_network_message_ping const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(34, message_storage_size==sizeof(struct s_network_message_ping));

    packet->push_structure("ping", -1, 0);
    packet->write_integer("id", message->id, 16);
    packet->write_integer("timestamp", message->timestamp, 32);
    packet->write_bool("request_qos", message->request_qos);
    packet->pop_structure("ping", -1);
}

bool c_network_message_ping::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_ping * message = static_cast<s_network_message_ping *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(53, message_storage_size==sizeof(struct s_network_message_ping));

    packet->push_structure("ping", -1, 0);
    message->id = static_cast<unsigned short>(packet->read_integer("id", 16));
    message->timestamp = packet->read_integer("timestamp", 32);
    message->request_qos = packet->read_bool("request_qos");
    packet->pop_structure("ping", -1);

    bool success = !packet->error_occurred();
    return success;
}

void c_network_message_pong::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_pong const * message = static_cast<s_network_message_pong const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(74, message_storage_size==sizeof(struct s_network_message_pong));

    packet->push_structure("pong", -1, 0);
    packet->write_integer("id", message->id, 16);
    packet->write_integer("timestamp", message->timestamp, 32);
    packet->write_integer("qos_response", message->m_unknown_08, 2);
    packet->pop_structure("pong", -1);
}

bool c_network_message_pong::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_pong * message = static_cast<s_network_message_pong *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(93, message_storage_size==sizeof(struct s_network_message_pong));

    packet->push_structure("pong", -1, 0);
    message->id = static_cast<unsigned short>(packet->read_integer("id", 16));
    message->timestamp = packet->read_integer("timestamp", 32);
    message->m_unknown_08 = static_cast<long>(packet->read_integer("qos_response", 2));
    packet->pop_structure("pong", -1);

    bool success = !packet->error_occurred();
    success = success && message->m_unknown_08 >= 0 && message->m_unknown_08 < 3;
    return success;
}

void c_network_message_broadcast_search::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_broadcast_search const * message = static_cast<s_network_message_broadcast_search const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(115, message_storage_size==sizeof(struct s_network_message_broadcast_search));
    assert_tag_debug_untracked_jul_11_2011(116, message->protocol_version==get_network_protocol_version());

    packet->push_structure("broadcast-search", -1, 0);
    packet->write_integer("protocol", message->protocol_version, 16);
    packet->write_raw_data("nonce", &message->nonce, 64);
    packet->pop_structure("broadcast-search", -1);
}

bool c_network_message_broadcast_search::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_broadcast_search * message = static_cast<s_network_message_broadcast_search *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(134, message_storage_size==sizeof(struct s_network_message_broadcast_search));

    packet->push_structure("broadcast-search", -1, 0);
    message->protocol_version = static_cast<unsigned short>(packet->read_integer("protocol", 16));
    packet->read_raw_data("nonce", &message->nonce, 64);
    packet->pop_structure("broadcast-search", -1);

    bool success = !packet->error_occurred();
    return success;
}

void c_network_message_broadcast_reply::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_broadcast_reply const * message = static_cast<s_network_message_broadcast_reply const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(154, message_storage_size==sizeof(struct s_network_message_broadcast_reply));
    assert_tag_debug_untracked_jul_11_2011(155, message->protocol_version==get_network_protocol_version());

    packet->push_structure("broadcast-reply", -1, 0);
    packet->write_integer("protocol", message->protocol_version, 16);
    packet->write_raw_data("search-nonce", &message->nonce, 64);
    squad_status_encode(packet, &message->status);
    packet->pop_structure("broadcast-reply", -1);
}

bool c_network_message_broadcast_reply::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_broadcast_reply * message = static_cast<s_network_message_broadcast_reply *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(176, message_storage_size==sizeof(struct s_network_message_broadcast_reply));

    packet->push_structure("broadcast-reply", -1, 0);
    message->protocol_version = static_cast<unsigned short>(packet->read_integer("protocol", 16));
    packet->read_raw_data("search-nonce", &message->nonce, 64);
    success = success && squad_status_decode(packet, &message->status);
    packet->pop_structure("broadcast-reply", -1);

    success = success && !packet->error_occurred();
    return success;
}

void network_message_types_register_out_of_band(c_network_message_type_collection * message_collection)
{
    assert_tag_debug_untracked_jul_11_2011(196, message_collection);

    message_collection->register_message_type(
        _network_message_type_ping,
        "ping",
        0,
        sizeof(struct s_network_message_ping),
        sizeof(struct s_network_message_ping),
        c_network_message_ping::encode,
        c_network_message_ping::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_pong,
        "pong",
        0,
        sizeof(struct s_network_message_pong),
        sizeof(struct s_network_message_pong),
        c_network_message_pong::encode,
        c_network_message_pong::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_broadcast_search,
        "broadcast-search",
        0,
        sizeof(struct s_network_message_broadcast_search),
        sizeof(struct s_network_message_broadcast_search),
        c_network_message_broadcast_search::encode,
        c_network_message_broadcast_search::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_broadcast_reply,
        "broadcast-reply",
        0,
        sizeof(struct s_network_message_broadcast_reply),
        sizeof(struct s_network_message_broadcast_reply),
        c_network_message_broadcast_reply::encode,
        c_network_message_broadcast_reply::decode,
        NULL,
        NULL);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
