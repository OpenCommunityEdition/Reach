#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_voice.cpp"

/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_voice.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

#define write_pinned_stream_count(packet, structure, field, maximum, size_in_bits) \
    do { \
        long stream_count = (structure).field; \
        if (stream_count < 0 || stream_count > (maximum)) \
        { \
            generate_event(_event_error, "networking:session_parameters:voice_repeater: " #field " > %d, @%d", (maximum), stream_count); \
        } \
        (packet)->write_integer(#field, PIN(stream_count, 0, (maximum)), (size_in_bits)); \
    } while (0)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_network_session_parameter_voice::c_network_session_parameter_voice(void)
{
    clear_internal();
}

void c_network_session_parameter_voice::notify_clear(void)
{
    clear_internal();
}

void voice_repeater_encode_update_function(
    c_bitstream * packet,
    void const * payload,
    long payload_bytes)
{
    s_voice_repeater_configuration_update_payload const * update = static_cast<s_voice_repeater_configuration_update_payload const *>(payload);

    assert_tag_debug_untracked_jul_11_2011(130, payload_bytes==sizeof(s_voice_repeater_configuration_update_payload));
    packet->write_index<k_network_maximum_machines_per_session>("client_peer_index", update->client_peer_index);
    packet->write_index<k_network_maximum_machines_per_session>("voice_repeater_peer_index_to_use", update->host_outputs.voice_repeater_peer_index_to_use);
    packet->write_integer("voice_repeater_streams_to_send", update->host_outputs.voice_repeater_streams_to_send, k_voice_repeater_streams_to_send_bits);
}

bool voice_repeater_decode_update_function(
    c_bitstream * packet,
    void * payload,
    long payload_bytes)
{
    bool success = true;
    s_voice_repeater_configuration_update_payload * update = static_cast<s_voice_repeater_configuration_update_payload *>(payload);

    assert_tag_debug_untracked_jul_11_2011(153, payload_bytes==sizeof(s_voice_repeater_configuration_update_payload));
    update->client_peer_index = packet->read_index<k_network_maximum_machines_per_session>("client_peer_index");
    update->host_outputs.voice_repeater_peer_index_to_use = packet->read_index<k_network_maximum_machines_per_session>("voice_repeater_peer_index_to_use");
    update->host_outputs.voice_repeater_streams_to_send = packet->read_integer("voice_repeater_streams_to_send", k_voice_repeater_streams_to_send_bits);
    success = success && !packet->error_occurred();

    return success;
}

void voice_repeater_encode_change_request_function(
    c_bitstream * packet,
    void const * payload,
    long payload_bytes)
{
    s_voice_repeater_configuration_change_request_payload const * request = static_cast<s_voice_repeater_configuration_change_request_payload const *>(payload);

    assert_tag_debug_untracked_jul_11_2011(201, payload_bytes==sizeof(s_voice_repeater_configuration_change_request_payload));
    packet->write_index<k_network_maximum_machines_per_session>("peer_index", request->peer_index);
    write_pinned_stream_count(packet, request->peer_outputs, surplus_outgoing_voice_streams, k_maximum_surplus_outgoing_voice_streams, k_surplus_outgoing_voice_streams_bits);
    write_pinned_stream_count(packet, request->peer_outputs, deficit_in_outgoing_voice_streams, k_maximum_outgoing_voice_stream_deficit, k_outgoing_voice_stream_deficit_bits);
    write_pinned_stream_count(packet, request->peer_outputs, outgoing_voice_streams_blocked_by_connectivity, k_maximum_outgoing_voice_stream_deficit, k_outgoing_voice_stream_deficit_bits);
}

bool voice_repeater_decode_change_request_function(
    c_bitstream * packet,
    void * payload,
    long payload_bytes)
{
    bool success = true;
    s_voice_repeater_configuration_change_request_payload * request = static_cast<s_voice_repeater_configuration_change_request_payload *>(payload);

    assert_tag_debug_untracked_jul_11_2011(220, payload_bytes==sizeof(s_voice_repeater_configuration_change_request_payload));
    request->peer_index = packet->read_index<k_network_maximum_machines_per_session>("peer_index");
    request->peer_outputs.surplus_outgoing_voice_streams = packet->read_integer("surplus_outgoing_voice_streams", k_surplus_outgoing_voice_streams_bits);
    request->peer_outputs.deficit_in_outgoing_voice_streams = packet->read_integer("deficit_in_outgoing_voice_streams", k_outgoing_voice_stream_deficit_bits);
    request->peer_outputs.outgoing_voice_streams_blocked_by_connectivity = packet->read_integer("outgoing_voice_streams_blocked_by_connectivity", k_outgoing_voice_stream_deficit_bits);
    success = success && !packet->error_occurred();

    return success;
}

void s_voice_repeater_configuration::clear(void)
{
    memset(this, 0, sizeof(*this));
    for (long peer_index = 0; peer_index < k_network_maximum_machines_per_session; peer_index++)
    {
        peers[peer_index].host_outputs.clear();
    }
}

/* ---------- private code */

void c_network_session_parameter_voice::get_update_payload(long peer_index, void * payload_out) const
{
    s_voice_repeater_configuration_update_payload * update = static_cast<s_voice_repeater_configuration_update_payload *>(payload_out);
    update->client_peer_index = peer_index;
    update->host_outputs = m_parameter_data.peers[peer_index].host_outputs;
}

long c_network_session_parameter_voice::get_update_payload_size(void) const
{
    return sizeof(s_voice_repeater_configuration_update_payload);
}

bool c_network_session_parameter_voice::handle_update_payload(void const * payload)
{
    s_voice_repeater_configuration_update_payload const * update = static_cast<s_voice_repeater_configuration_update_payload const *>(payload);
    m_parameter_data.peers[update->client_peer_index].host_outputs = update->host_outputs;
    return true;
}

void c_network_session_parameter_voice::get_change_request_payload(long peer_index, long payload_size, void * payload_out) const
{
    s_voice_repeater_configuration_change_request_payload * request = static_cast<s_voice_repeater_configuration_change_request_payload *>(payload_out);
    request->peer_index = peer_index;
    request->peer_outputs = m_request_data.peers[peer_index].peer_outputs;
}

long c_network_session_parameter_voice::get_change_request_payload_size(void) const
{
    return sizeof(s_voice_repeater_configuration_change_request_payload);
}

bool c_network_session_parameter_voice::handle_change_request_payload(void const * payload)
{
    s_voice_repeater_configuration_change_request_payload const * request = static_cast<s_voice_repeater_configuration_change_request_payload const *>(payload);
    m_parameter_data.peers[request->peer_index].peer_outputs = request->peer_outputs;
    return true;
}

void c_network_session_parameter_voice::validate_buffer(long size, void const * buffer, void * old_buffer, void * new_buffer)
{
}

void c_network_session_parameter_voice::clear_internal(void)
{
    m_parameter_data.clear();
    m_request_data.clear();
}
