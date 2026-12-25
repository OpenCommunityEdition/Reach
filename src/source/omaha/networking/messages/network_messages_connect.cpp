/* ---------- headers */

#include "omaha\networking\messages\network_messages_connect.h"

#include "core\corelib\cseries\cseries_asserts.h"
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
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_connect.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * k_connect_refuse_reason_strings[k_network_connect_refuse_reason_count] =
{
    "no-reason-given",
    "invalid-flags",
    "old-identifier",
    "unknown-stranger",
    "security-failed",
    "too-many-channels",
    "session-failed-to-add",
    "invalid-topology",
};

/* ---------- public code */

void c_network_message_connect_request::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_connect_request const * message = static_cast<s_network_message_connect_request const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(49, message_storage_size==sizeof(struct s_network_message_connect_request));
    packet->push_structure("connect-request", -1, 0);
    packet->write_integer("identifier", message->identifier, 32);
    packet->write_integer("flags", message->flags, 4);
    packet->pop_structure("connect-request", -1);
}

bool c_network_message_connect_request::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_connect_request * message = static_cast<s_network_message_connect_request *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(67, message_storage_size==sizeof(struct s_network_message_connect_request));
    packet->push_structure("connect-request", -1, 0);
    message->identifier = packet->read_integer("identifier", 32);
    message->flags = packet->read_integer("flags", 4);
    packet->pop_structure("connect-request", -1);
    bool success = !packet->error_occurred();
    return success;
}

void c_network_message_connect_refuse::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_connect_refuse const * message = static_cast<s_network_message_connect_refuse const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(88, message_storage_size==sizeof(struct s_network_message_connect_refuse));
    packet->push_structure("connect-refuse", -1, 0);
    packet->write_integer("remote-identifier", message->identifier, 32);
    packet->write_integer("reason", message->reason, 3);
    packet->pop_structure("connect-refuse", -1);
}

bool c_network_message_connect_refuse::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_connect_refuse * message = static_cast<s_network_message_connect_refuse *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(106, message_storage_size==sizeof(struct s_network_message_connect_refuse));
    packet->push_structure("connect-refuse", -1, 0);
    message->identifier = packet->read_integer("remote-identifier", 32);
    message->reason = static_cast<long>(packet->read_integer("reason", 3));
    packet->pop_structure("connect-refuse", -1);
    bool success = !packet->error_occurred();
    return success;
}

void c_network_message_connect_establish::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_connect_establish const * message = static_cast<s_network_message_connect_establish const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(126, message_storage_size==sizeof(struct s_network_message_connect_establish));
    packet->push_structure("connect-establish", -1, 0);
    packet->write_integer("remote-identifier", message->identifier, 32);
    packet->write_integer("identifier", message->remote_identifier, 32);
    packet->pop_structure("connect-establish", -1);
}

bool c_network_message_connect_establish::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_connect_establish * message = static_cast<s_network_message_connect_establish *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(143, message_storage_size==sizeof(struct s_network_message_connect_establish));
    packet->push_structure("connect-establish", -1, 0);
    message->identifier = packet->read_integer("remote-identifier", 32);
    message->remote_identifier = packet->read_integer("identifier", 32);
    packet->pop_structure("connect-establish", -1);
    bool success = !packet->error_occurred();
    return success;
}

void c_network_message_connect_closed::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_connect_closed const * message = static_cast<s_network_message_connect_closed const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(163, message_storage_size==sizeof(struct s_network_message_connect_closed));
    packet->push_structure("connect-closed", -1, 0);
    packet->write_integer("remote-identifier", message->identifier, 32);
    packet->write_integer("identifier", message->m_unknown_04, 32);
    packet->write_integer("closure-reason", message->reason, 5);
    packet->pop_structure("connect-closed", -1);
}

bool c_network_message_connect_closed::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_connect_closed * message = static_cast<s_network_message_connect_closed *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(182, message_storage_size==sizeof(struct s_network_message_connect_closed));
    packet->push_structure("connect-closed", -1, 0);
    message->identifier = packet->read_integer("remote-identifier", 32);
    message->m_unknown_04 = packet->read_integer("identifier", 32);
    message->reason = static_cast<e_network_channel_closure_reason>(packet->read_integer("closure-reason", 5));
    packet->pop_structure("connect-closed", -1);
    bool success = !packet->error_occurred();
    success = success && message->reason >= 0 && message->reason < 20;
    return success;
}

void network_message_types_register_connect(c_network_message_type_collection * message_collection)
{
    assert_tag_debug_untracked_jul_11_2011(201, message_collection);

    message_collection->register_message_type(
        _network_message_type_connect_request,
        "connect-request",
        0,
        sizeof(struct s_network_message_connect_request),
        sizeof(struct s_network_message_connect_request),
        c_network_message_connect_request::encode,
        c_network_message_connect_request::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_connect_refuse,
        "connect-refuse",
        0,
        sizeof(struct s_network_message_connect_refuse),
        sizeof(struct s_network_message_connect_refuse),
        c_network_message_connect_refuse::encode,
        c_network_message_connect_refuse::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_connect_establish,
        "connect-establish",
        0,
        sizeof(struct s_network_message_connect_establish),
        sizeof(struct s_network_message_connect_establish),
        c_network_message_connect_establish::encode,
        c_network_message_connect_establish::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_connect_closed,
        "connect-closed",
        0,
        sizeof(struct s_network_message_connect_closed),
        sizeof(struct s_network_message_connect_closed),
        c_network_message_connect_closed::encode,
        c_network_message_connect_closed::decode,
        NULL,
        NULL);
}

char const * network_message_connect_refuse_get_reason_string(long reason)
{
    char const * result = "<unknown>";
    if (reason >= 0 && reason < k_network_connect_refuse_reason_count)
    {
        result = k_connect_refuse_reason_strings[reason];
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
