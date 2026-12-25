#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_quality.cpp"

/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_quality.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_network_session_parameter_live_quality::c_network_session_parameter_live_quality(void)
{
    clear_internal();
}

void c_network_session_parameter_live_quality::notify_clear(void)
{
    clear_internal();
}

void c_network_session_parameter_live_quality::get_change_request_payload(
    long peer_index,
    long leader_peer_index,
    void * payload_out) const
{
    s_network_quality_change_request_payload * request = static_cast<s_network_quality_change_request_payload *>(payload_out);
    request->peer_index = peer_index;
    request->quality = m_request_data.peers[peer_index];
}

long c_network_session_parameter_live_quality::get_change_request_payload_size(void) const
{
    return sizeof(s_network_quality_change_request_payload);
}

bool c_network_session_parameter_live_quality::handle_change_request_payload(void const * payload)
{
    s_network_quality_change_request_payload const * request = static_cast<s_network_quality_change_request_payload const *>(payload);
    m_parameter_data.peers[request->peer_index] = request->quality;
    return true;
}

void c_network_session_parameter_live_quality::validate_buffer(
    long size,
    void const * buffer,
    void * old_buffer,
    void * new_buffer)
{
}

void c_network_session_parameter_live_quality::clear_internal(void)
{
    m_parameter_data.clear();
    m_request_data.clear();
}

void network_quality_encode_update_function(
    c_bitstream * packet,
    void const * payload,
    long payload_bytes)
{
    s_network_quality_live_for_all_peers const * quality = static_cast<s_network_quality_live_for_all_peers const *>(payload);
    assert_tag_debug_untracked_jul_11_2011(91, payload_bytes==sizeof(s_network_quality_live_for_all_peers));
    for (long peer_index = 0; peer_index < 16; peer_index++)
    {
        quality->peers[peer_index].encode(packet);
    }
}

bool network_quality_decode_update_function(
    c_bitstream * packet,
    void * payload,
    long payload_bytes)
{
    bool success = true;
    s_network_quality_live_for_all_peers * live_quality = static_cast<s_network_quality_live_for_all_peers *>(payload);
    assert_tag_debug_untracked_jul_11_2011(109, payload_bytes==sizeof(s_network_quality_live_for_all_peers));
    for (long peer_index = 0; peer_index < 16; peer_index++)
    {
        live_quality->peers[peer_index].decode(packet);
    }
    success = success && !packet->error_occurred();
    return success;
}

bool network_quality_compare_update_function(
    void * old_update_message,
    void * new_update_message,
    long update_message_size)
{
    bool success = true;
    s_network_quality_live_for_all_peers * old_quality = static_cast<s_network_quality_live_for_all_peers *>(old_update_message);
    s_network_quality_live_for_all_peers * new_quality = static_cast<s_network_quality_live_for_all_peers *>(new_update_message);
    assert_tag_debug_untracked_jul_11_2011(130, update_message_size==sizeof(s_network_quality_live_for_all_peers));
    for (long peer_index = 0; peer_index < 16; peer_index++)
    {
        success = success && old_quality->peers[peer_index].compare_and_sanitize(&new_quality->peers[peer_index]);
    }
    return success;
}

void network_quality_encode_change_request_function(
    c_bitstream * packet,
    void const * payload,
    long payload_bytes)
{
    s_network_quality_change_request_payload const * request = static_cast<s_network_quality_change_request_payload const *>(payload);
    assert_tag_debug_untracked_jul_11_2011(150, payload_bytes==sizeof(s_network_quality_change_request_payload));
    packet->write_index<16>("peer_index", request->peer_index);
    request->quality.encode(packet);
}

bool network_quality_decode_change_request_function(
    c_bitstream * packet,
    void * payload,
    long payload_bytes)
{
    bool success = true;
    s_network_quality_change_request_payload * request = static_cast<s_network_quality_change_request_payload *>(payload);
    assert_tag_debug_untracked_jul_11_2011(166, payload_bytes==sizeof(s_network_quality_change_request_payload));
    request->peer_index = packet->read_index<16>("peer_index");
    request->quality.decode(packet);
    success = success && !packet->error_occurred();
    return success;
}

bool network_quality_compare_change_request_function(
    void * old_update_message,
    void * new_update_message,
    long update_message_size)
{
    bool success = true;
    s_network_quality_change_request_payload * old_quality = static_cast<s_network_quality_change_request_payload *>(old_update_message);
    s_network_quality_change_request_payload * new_quality = static_cast<s_network_quality_change_request_payload *>(new_update_message);
    assert_tag_debug_untracked_jul_11_2011(185, update_message_size==sizeof(s_network_quality_change_request_payload));
    success = success && old_quality->quality.compare_and_sanitize(&new_quality->quality);
    return success;
}

void session_parameter_network_quality_request_change(
    c_network_session_parameter_live_quality * parameter,
    s_network_quality_live const * quality,
    long peer_index)
{
    if (parameter->get_allowed())
    {
        s_network_quality_live_for_all_peers const * current_quality = parameter->get();
        s_network_quality_live_for_all_peers requested_quality;
        requested_quality = *current_quality;
        requested_quality.peers[peer_index] = *quality;
        requested_quality.peers[peer_index].sanitize_for_encode();
        parameter->request_change(&requested_quality);
    }
    else
    {
        generate_event(
            _event_warning,
            "networking:session_parameters: cannot request change to network quality because get_allowed is false.");
    }
}

void s_network_quality_live_for_all_peers::clear(void)
{
    memset(this, 0, sizeof(*this));
}

void scoreboard_quality_encode_function(
    c_bitstream * packet,
    void const * payload,
    long payload_bytes)
{
    s_network_session_parameter_scoreboard_quality const * quality = static_cast<s_network_session_parameter_scoreboard_quality const *>(payload);
    assert_tag_debug_untracked_jul_11_2011(229, payload_bytes==sizeof(s_network_session_parameter_scoreboard_quality));
    for (long peer_index = 0; peer_index < quality->peer_quality.get_count(); peer_index++)
    {
        packet->write_quantized_real("quality", quality->peer_quality[peer_index], 0.0f, 1.0f, 5, false, true);
    }
}

bool scoreboard_quality_decode_function(
    c_bitstream * packet,
    void * payload,
    long payload_bytes)
{
    s_network_session_parameter_scoreboard_quality * quality = static_cast<s_network_session_parameter_scoreboard_quality *>(payload);
    assert_tag_debug_untracked_jul_11_2011(245, payload_bytes==sizeof(s_network_session_parameter_scoreboard_quality));
    for (long peer_index = 0; peer_index < quality->peer_quality.get_count(); peer_index++)
    {
        quality->peer_quality[peer_index] = packet->read_quantized_real("quality", 0.0f, 1.0f, 5, false, true);
    }
    return true;
}

bool scoreboard_quality_compare_function(
    void * old_update_message,
    void * new_update_message,
    long update_message_size)
{
    bool success = true;
    s_network_session_parameter_scoreboard_quality * old_quality = static_cast<s_network_session_parameter_scoreboard_quality *>(old_update_message);
    s_network_session_parameter_scoreboard_quality * new_quality = static_cast<s_network_session_parameter_scoreboard_quality *>(new_update_message);
    assert_tag_debug_untracked_jul_11_2011(266, update_message_size==sizeof(s_network_session_parameter_scoreboard_quality));
    for (long peer_index = 0; peer_index < old_quality->peer_quality.get_count(); peer_index++)
    {
        success = success && c_bitstream::compare_quantized_reals(old_quality->peer_quality[peer_index], new_quality->peer_quality[peer_index], 0.0f, 1.0f, 5, false, true, false);
        if (success)
        {
            old_quality->peer_quality[peer_index] = new_quality->peer_quality[peer_index];
        }
    }
    return success;
}

void s_network_session_parameter_scoreboard_quality::initialize(void)
{
    peer_quality.set_all(1.0f);
}

/* ---------- private code */
