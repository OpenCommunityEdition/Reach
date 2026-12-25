/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\messages\network_messages_test.h"

#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\sound\game_sound.h"
#include "omaha\simulation\simulation_queue.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_test.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_network_message_test::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_test const * message = static_cast<s_network_message_test const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(33, message_storage_size==sizeof(struct s_network_message_test));

    packet->push_structure("test", -1, 0);
    packet->write_bool("in-sequence", message->m_unknown_00);
    packet->write_integer("id", static_cast<unsigned long>(message->m_unknown_04), 16);
    packet->pop_structure("test", -1);
}

bool c_network_message_test::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_test * message = static_cast<s_network_message_test *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(51, message_storage_size==sizeof(struct s_network_message_test));

    packet->push_structure("test", -1, 0);
    message->m_unknown_00 = packet->read_bool("in-sequence");
    message->m_unknown_04 = static_cast<long>(packet->read_integer("id", 16));
    packet->pop_structure("test", -1);

    bool success = !packet->error_occurred();
    return success;
}

void c_network_message_test_force_host_machine_name::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_test_force_host_machine_name const * message = static_cast<s_network_message_test_force_host_machine_name const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(72, message_storage_size==sizeof(struct s_network_message_test_force_host_machine_name));

    packet->write_flags("sessions_to_force", message->m_flags);
    packet->write_string("machine_name", message->m_machine_name, s_static_string<64>::max_length());
}

bool c_network_message_test_force_host_machine_name::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_test_force_host_machine_name * message = static_cast<s_network_message_test_force_host_machine_name *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(89, message_storage_size==sizeof(struct s_network_message_test_force_host_machine_name));

    packet->read_flags("sessions_to_force", &message->m_flags);
    packet->read_string("machine_name", message->m_machine_name.get_buffer(), s_static_string<64>::max_length());

    bool success = !packet->error_occurred();
    return success;
}

void network_message_types_register_test(c_network_message_type_collection * message_collection)
{
    assert_tag_debug_untracked_jul_11_2011(105, message_collection);

    message_collection->register_message_type(
        _network_message_type_test,
        "test",
        0,
        sizeof(struct s_network_message_test),
        sizeof(struct s_network_message_test),
        c_network_message_test::encode,
        c_network_message_test::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_test_force_host_machine_name,
        "test_force_host_machine_name",
        0,
        sizeof(struct s_network_message_test_force_host_machine_name),
        sizeof(struct s_network_message_test_force_host_machine_name),
        c_network_message_test_force_host_machine_name::encode,
        c_network_message_test_force_host_machine_name::decode,
        NULL,
        NULL);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
