/* ---------- headers */

#include "omaha\networking\session\network_session_parameter_type_collection.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameter_type_collection.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_network_session_parameter_type_collection::clear_session_parameter_types(void)
{
    memset(m_session_parameter_types, 0, sizeof(m_session_parameter_types));
}

void c_network_session_parameter_type_collection::check_session_parameter_types(void) const
{
    for (long parameter_index = 0; parameter_index < NUMBEROF(m_session_parameter_types); parameter_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(26, m_session_parameter_types[parameter_index].initialized);
    }
}

void c_network_session_parameter_type_collection::register_session_parameter_type(
    e_network_session_parameter_type session_parameter_type,
    char const * session_parameter_name,
    void (*update_encode)(c_bitstream *, void const *, long),
    bool (*update_decode)(c_bitstream *, void *, long),
    bool (*update_compare)(void *, void *, long),
    long update_size,
    void (*change_request_encode)(c_bitstream *, void const *, long),
    bool (*change_request_decode)(c_bitstream *, void *, long),
    bool (*change_request_compare)(void *, void *, long),
    long change_request_size)
{
    assert_tag_debug_untracked_jul_11_2011(44, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(47, session_parameter_name);
    assert_tag_debug_untracked_jul_11_2011(48, update_encode);
    assert_tag_debug_untracked_jul_11_2011(49, update_decode);
    assert_tag_debug_untracked_jul_11_2011(50, update_size > 0);
    assert_tag_debug_untracked_jul_11_2011(51, update_size <= k_network_session_parameters_update_payload_size);
    assert_tag_debug_untracked_jul_11_2011(52, change_request_encode);
    assert_tag_debug_untracked_jul_11_2011(53, change_request_decode);
    assert_tag_debug_untracked_jul_11_2011(54, change_request_size > 0);
    assert_tag_debug_untracked_jul_11_2011(55, change_request_size <= k_network_session_parameters_request_payload_size);

    assert_tag_debug_untracked_jul_11_2011(57, !parameter->initialized);

    parameter->name = session_parameter_name;
    parameter->update_encode = update_encode;
    parameter->update_decode = update_decode;
    parameter->update_compare = update_compare;
    parameter->update_size = update_size;
    parameter->change_request_encode = change_request_encode;
    parameter->change_request_decode = change_request_decode;
    parameter->change_request_compare = change_request_compare;
    parameter->change_request_size = change_request_size;
    parameter->initialized = true;
}

void c_network_session_parameter_type_collection::encode_update(
    e_network_session_parameter_type session_parameter_type,
    c_bitstream * bitstream,
    void const * update_message,
    long update_size)
{
    assert_tag_debug_untracked_jul_11_2011(79, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type const * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(82, parameter->initialized);
    assert_tag_debug_untracked_jul_11_2011(83, parameter->update_encode);

    parameter->update_encode(bitstream, update_message, update_size);
}

bool c_network_session_parameter_type_collection::decode_update(
    e_network_session_parameter_type session_parameter_type,
    c_bitstream * bitstream,
    void * update_message,
    long update_size)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(97, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type const * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(100, parameter->initialized);
    assert_tag_debug_untracked_jul_11_2011(101, parameter->update_decode);

    result = parameter->update_decode(bitstream, update_message, update_size);

    return result;
}

bool c_network_session_parameter_type_collection::compare_update(
    e_network_session_parameter_type session_parameter_type,
    void * update_a,
    void * update_b,
    long update_size)
{
    bool result = true;

    assert_tag_debug_untracked_jul_11_2011(115, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type const * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(118, parameter->initialized);

    if (parameter->update_compare)
    {
        result = parameter->update_compare(update_a, update_b, update_size);
    }

    return result;
}

void c_network_session_parameter_type_collection::encode_change_request(
    e_network_session_parameter_type session_parameter_type,
    c_bitstream * bitstream,
    void const * change_request_message,
    long change_request_size)
{
    assert_tag_debug_untracked_jul_11_2011(134, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type const * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(137, parameter->initialized);
    assert_tag_debug_untracked_jul_11_2011(138, parameter->change_request_encode);

    parameter->change_request_encode(bitstream, change_request_message, change_request_size);
}

bool c_network_session_parameter_type_collection::decode_change_request(
    e_network_session_parameter_type session_parameter_type,
    c_bitstream * bitstream,
    void * change_request_message,
    long change_request_size)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(152, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type const * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(155, parameter->initialized);
    assert_tag_debug_untracked_jul_11_2011(156, parameter->change_request_decode);

    result = parameter->change_request_decode(bitstream, change_request_message, change_request_size);

    return result;
}

bool c_network_session_parameter_type_collection::compare_change_request(
    e_network_session_parameter_type session_parameter_type,
    void * change_request_a,
    void * change_request_b,
    long change_request_size)
{
    bool result = true;

    assert_tag_debug_untracked_jul_11_2011(170, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type const * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(173, parameter->initialized);

    if (parameter->change_request_compare)
    {
        result = parameter->change_request_compare(change_request_a, change_request_b, change_request_size);
    }

    return result;
}

long c_network_session_parameter_type_collection::get_update_size(e_network_session_parameter_type session_parameter_type)
{
    long result = 0;

    assert_tag_debug_untracked_jul_11_2011(187, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type const * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(190, parameter->initialized);

    result = parameter->update_size;

    return result;
}

long c_network_session_parameter_type_collection::get_change_request_size(e_network_session_parameter_type session_parameter_type)
{
    long result = 0;

    assert_tag_debug_untracked_jul_11_2011(201, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type const * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(204, parameter->initialized);

    result = parameter->change_request_size;

    return result;
}

char const * c_network_session_parameter_type_collection::get_name(e_network_session_parameter_type session_parameter_type)
{
    char const * result = "unknown";

    assert_tag_debug_untracked_jul_11_2011(215, VALID_INDEX(session_parameter_type, NUMBEROF(m_session_parameter_types)));
    s_parameter_type const * parameter = &m_session_parameter_types[session_parameter_type];

    assert_tag_debug_untracked_jul_11_2011(218, parameter->initialized);

    result = parameter->name;

    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
