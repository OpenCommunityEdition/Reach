/* ---------- headers */

#include "omaha\networking\messages\network_messages_session_parameters.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_session_parameters.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_network_message_parameters_update::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_parameters_update const * message = static_cast<s_network_message_parameters_update const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(40, message_storage_size == sizeof(s_network_message_parameters_update));
    network_session_parameters_encode_update_message(packet, message);
}

bool c_network_message_parameters_update::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    bool message_success = true;
    s_network_message_parameters_update * message = static_cast<s_network_message_parameters_update *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(56, message_storage_size == sizeof(s_network_message_parameters_update));
    message_success = network_session_parameters_decode_update_message(packet, message);

    return message_success;
}

bool c_network_message_parameters_update::compare(long message_storage_size, void * message_storage_a, void * message_storage_b)
{
    bool result = true;

    assert_tag_debug_untracked_jul_11_2011(70, message_storage_size == sizeof(s_network_message_parameters_update));
    result = network_session_parameters_compare_update_messages(
        static_cast<s_network_message_parameters_update *>(message_storage_a),
        static_cast<s_network_message_parameters_update *>(message_storage_b));

    return result;
}

void c_network_message_parameters_update::dispose(long message_storage_size, void * message_storage)
{
}

void c_network_message_parameters_request::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_parameters_request const * message = static_cast<s_network_message_parameters_request const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(94, message_storage_size == sizeof(s_network_message_parameters_request));
    network_session_parameters_encode_change_request_message(packet, message);
}

bool c_network_message_parameters_request::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    bool message_success = true;
    s_network_message_parameters_request * message = static_cast<s_network_message_parameters_request *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(110, message_storage_size == sizeof(s_network_message_parameters_request));
    message_success = network_session_parameters_decode_change_request_message(packet, message);

    return message_success;
}

bool c_network_message_parameters_request::compare(long message_storage_size, void * message_storage_a, void * message_storage_b)
{
    bool result = true;

    assert_tag_debug_untracked_jul_11_2011(124, message_storage_size == sizeof(s_network_message_parameters_request));
    result = network_session_parameters_compare_change_request_messages(
        static_cast<s_network_message_parameters_request *>(message_storage_a),
        static_cast<s_network_message_parameters_request *>(message_storage_b));

    return result;
}

void c_network_message_parameters_request::dispose(long message_storage_size, void * message_storage)
{
}

void network_message_types_register_session_parameters(c_network_message_type_collection * message_collection)
{
    assert_tag_debug_untracked_jul_11_2011(145, message_collection);

    message_collection->register_message_type(
        _network_message_type_parameters_update,
        "parameters-update",
        0,
        sizeof(s_network_message_parameters_update),
        sizeof(s_network_message_parameters_update),
        c_network_message_parameters_update::encode,
        c_network_message_parameters_update::decode,
        c_network_message_parameters_update::compare,
        c_network_message_parameters_update::dispose);

    message_collection->register_message_type(
        _network_message_type_parameters_request,
        "parameters-request",
        0,
        sizeof(s_network_message_parameters_request),
        sizeof(s_network_message_parameters_request),
        c_network_message_parameters_request::encode,
        c_network_message_parameters_request::decode,
        c_network_message_parameters_request::compare,
        c_network_message_parameters_request::dispose);
}

/* ---------- private code */
