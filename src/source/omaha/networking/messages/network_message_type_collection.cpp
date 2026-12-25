#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_message_type_collection.cpp"

/* ---------- headers */

#include "omaha\networking\messages\network_message_type_collection.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include <stdarg.h>
#include <string.h>

/* ---------- constants */

enum
{
    k_network_message_type_bits = 6,
    k_network_message_size_bits = 17
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_temporary_message_buffers * c_network_message_type_collection::m_temporary_message_buffer = NULL;

/* ---------- public code */

void c_network_message_type_collection::clear_message_types(void)
{
    memset(m_message_types, 0, sizeof(m_message_types));
}

void c_network_message_type_collection::register_message_type(
    e_network_message_type message_type,
    char const * message_type_name,
    long message_type_flags,
    long message_size,
    long message_size_maximum,
    encode_message_function encode_function,
    decode_message_function decode_function,
    compare_message_function compare_function,
    dispose_message_function dispose_function)
{
    assert_tag_debug_untracked_jul_11_2011(40, message_type>=0 && message_type<k_network_message_type_count);
    assert_tag_debug_untracked_jul_11_2011(41, message_type_name);

    if (!TEST_BIT(message_type_flags, _network_message_type_message_without_body_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(45, message_size>0 && message_size<=k_network_message_maximum_size);
        assert_tag_debug_untracked_jul_11_2011(46, message_size_maximum>0 && message_size_maximum<=k_network_message_maximum_size);
        assert_tag_debug_untracked_jul_11_2011(48, encode_function);
        assert_tag_debug_untracked_jul_11_2011(49, decode_function);
    }

    if (TEST_BIT(message_type_flags, _network_message_type_variable_length_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(54, message_size_maximum>message_size);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(58, message_size_maximum==message_size);
    }

    s_message_type * type = &m_message_types[message_type];
    assert_tag_debug_untracked_jul_11_2011(62, !type->initialized);

    type->name = message_type_name;
    type->flags = message_type_flags;
    type->message_size = message_size;
    type->message_size_maximum = message_size_maximum;
    type->encode_function = encode_function;
    type->decode_function = decode_function;
    type->compare_function = compare_function;
    type->dispose_function = dispose_function;
    type->initialized = true;
}

void c_network_message_type_collection::check_message_types(void) const
{
    for (long message_type_index = 0; message_type_index < k_network_message_type_count; message_type_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(86, m_message_types[message_type_index].initialized);
    }
}

char const * c_network_message_type_collection::get_message_type_name(e_network_message_type message_type) const
{
    char const * name = "unknown";
    if (message_type >= 0 && message_type < k_network_message_type_count && m_message_types[message_type].initialized)
    {
        name = m_message_types[message_type].name;
    }
    return name;
}

void c_network_message_type_collection::encode_message(
    c_bitstream * packet,
    e_network_message_type message_type,
    long message_storage_size,
    void const * message_storage) const
{
    s_message_type const * type_definition = &m_message_types[message_type];

    assert_tag_debug_untracked_jul_11_2011(118, packet);
    assert_tag_debug_untracked_jul_11_2011(119, message_type>=0 && message_type<k_network_message_type_count);
    assert_tag_debug_untracked_jul_11_2011(120, type_definition->initialized);
    assert_tag_debug_untracked_jul_11_2011(122, message_storage_size>=type_definition->message_size);
    assert_tag_debug_untracked_jul_11_2011(123, message_storage_size<=type_definition->message_size_maximum);

    encode_message_header(packet, message_type, message_storage_size);

    if (!TEST_BIT(type_definition->flags, _network_message_type_message_without_body_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(131, type_definition->encode_function);
        type_definition->encode_function(packet, message_storage_size, message_storage);
    }
}

bool c_network_message_type_collection::decode_message(
    c_bitstream * packet,
    e_network_message_type * message_type,
    long * message_storage_size,
    void * message_storage) const
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(146, packet);
    assert_tag_debug_untracked_jul_11_2011(147, message_type);
    assert_tag_debug_untracked_jul_11_2011(148, message_storage_size);
    assert_tag_debug_untracked_jul_11_2011(149, message_storage);

    if (decode_message_header(packet, message_type, message_storage_size))
    {
        s_message_type const * type_definition = &m_message_types[*message_type];
        success = true;

        if (!TEST_BIT(type_definition->flags, _network_message_type_message_without_body_bit))
        {
            assert_tag_debug_untracked_jul_11_2011(160, *message_type>=0 && *message_type<k_network_message_type_count);
            assert_tag_debug_untracked_jul_11_2011(161, type_definition->initialized);
            assert_tag_debug_untracked_jul_11_2011(162, *message_storage_size>=0 && *message_storage_size<=k_network_message_maximum_size);
            assert_tag_debug_untracked_jul_11_2011(163, *message_storage_size>=type_definition->message_size);
            assert_tag_debug_untracked_jul_11_2011(164, *message_storage_size<=type_definition->message_size_maximum);

            memset(message_storage, 0, *message_storage_size);

            assert_tag_debug_untracked_jul_11_2011(172, type_definition->decode_function);
            success = type_definition->decode_function(packet, *message_storage_size, message_storage);
        }
    }

    return success;
}

void c_network_message_type_collection::dispose_message(
    e_network_message_type message_type,
    long message_storage_size,
    void * message_storage) const
{
    s_message_type const * type_definition = &m_message_types[message_type];

    assert_tag_debug_untracked_jul_11_2011(188, message_type>=0 && message_type<k_network_message_type_count);

    if (!TEST_BIT(type_definition->flags, _network_message_type_message_without_body_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(191, message_storage_size);
        assert_tag_debug_untracked_jul_11_2011(192, message_storage);
    }

    if (type_definition->dispose_function)
    {
        type_definition->dispose_function(message_storage_size, message_storage);
    }
}

bool c_network_message_type_collection::compare_messages(
    e_network_message_type message_type,
    long message_storage_size,
    void const * message_a,
    void const * message_b,
    bool log_differences) const
{
    s_message_type const * type_definition = &m_message_types[message_type];
    bool result = true;

    assert_tag_debug_untracked_jul_11_2011(214, message_type>=0 && message_type<k_network_message_type_count);
    assert_tag_debug_untracked_jul_11_2011(215, type_definition->initialized);
    assert_tag_debug_untracked_jul_11_2011(216, message_storage_size>=0 && message_storage_size<=k_network_message_maximum_size);
    assert_tag_debug_untracked_jul_11_2011(217, message_storage_size>=type_definition->message_size);
    assert_tag_debug_untracked_jul_11_2011(218, message_storage_size<=type_definition->message_size_maximum);

    if (m_temporary_message_buffer == NULL)
    {
        m_temporary_message_buffer = static_cast<s_temporary_message_buffers *>(debug_malloc(
            sizeof(s_temporary_message_buffers),
            _debug_memory_none,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            222,
            -1,
            NULL,
            NULL,
            NULL));
    }

    if (m_temporary_message_buffer != NULL)
    {
        unsigned char * buffer_a = m_temporary_message_buffer->buffer_a;
        unsigned char * buffer_b = m_temporary_message_buffer->buffer_b;

        memcpy(m_temporary_message_buffer->buffer_a, message_a, message_storage_size);
        memcpy(m_temporary_message_buffer->buffer_b, message_b, message_storage_size);

        if (type_definition->compare_function != NULL)
        {
            result = result && type_definition->compare_function(message_storage_size, buffer_a, buffer_b);
        }

        result = result && (memcmp(buffer_a, buffer_b, message_storage_size) == 0);

        if (!result && (assert_is_debugger_present() || log_differences))
        {
            for (long index = 0; index < message_storage_size; index++)
            {
                if (buffer_a[index] != buffer_b[index])
                {
                    if (assert_is_debugger_present())
                    {
                        __debugbreak();
                    }
                    vassert_tag_debug_untracked_jul_11_2011(264, !log_differences, c_assert_string("network message compare mismatch at byte index %d!", index));
                }
            }
        }
    }

    return result;
}

c_assert_string::c_assert_string(char const * format, ...)
{
    va_list arglist;
    va_start(arglist, format);
    cvsnzprintf(m_string, k_maximum_size, format, arglist);
    va_end(arglist);
}

c_assert_string::operator char const *(void) const
{
    return m_string;
}

void c_network_message_type_collection::encode_message_header(
    c_bitstream * packet,
    e_network_message_type message_type,
    long message_storage_size) const
{
    s_message_type const * type_definition = &m_message_types[message_type];

    assert_tag_debug_untracked_jul_11_2011(284, packet);
    assert_tag_debug_untracked_jul_11_2011(285, message_type>=0 && message_type<k_network_message_type_count);

    packet->write_integer("type", message_type, k_network_message_type_bits);
    packet->write_integer("size", message_storage_size, k_network_message_size_bits);
    packet->write_identifier(type_definition->name);
}

bool c_network_message_type_collection::decode_message_header(
    c_bitstream * packet,
    e_network_message_type * message_type,
    long * message_storage_size) const
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(304, packet);
    assert_tag_debug_untracked_jul_11_2011(305, message_type);
    assert_tag_debug_untracked_jul_11_2011(306, message_storage_size);

    *message_type = static_cast<e_network_message_type>(packet->read_integer("type", k_network_message_type_bits));
    *message_storage_size = packet->read_integer("size", k_network_message_size_bits);

    if (!packet->error_occurred()
        && *message_type >= 0
        && *message_type < k_network_message_type_count)
    {
        s_message_type const * type_definition = &m_message_types[*message_type];

        if (type_definition->initialized
            && *message_storage_size >= type_definition->message_size
            && *message_storage_size <= type_definition->message_size_maximum)
        {
            packet->read_identifier(type_definition->name);
            success = !packet->error_occurred();
        }
    }

    return success;
}

/* ---------- private code */
