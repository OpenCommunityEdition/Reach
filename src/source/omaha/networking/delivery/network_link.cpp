/* ---------- headers */

#include "omaha\networking\delivery\network_link.h"

#include <string.h>
#include <xtl.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\multithreading\threads.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\network_statistics.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_address.h"
#include "omaha\networking\transport\transport_endpoint_winsock.h"
#include "omaha\objects\emblems.h"
#include "omaha\profiler\profiler_tracedump.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\delivery\\network_link.cpp"

/* ---------- constants */

enum
{
    k_network_link_port_channel = 1000,
    k_network_link_port_out_of_band = 1001,
    k_network_link_packet_header_size = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float g_network_drop_fraction_incoming = 0.0f;

/* ---------- public code */

bool c_network_link::initialize_link(void)
{
    bool success = true;

    m_packets_transmitted.initialize(k_network_link_statistics_period);
    m_packets_received.initialize(k_network_link_statistics_period);
    m_bytes_transmitted.initialize(k_network_link_statistics_period);
    m_bytes_received.initialize(k_network_link_statistics_period);

    vassert_tag_debug_untracked_jul_11_2011(49, (transport_get_packet_overhead(_transport_type_none, _with_voice) + k_network_link_maximum_game_data_size) <= k_network_link_maximum_encoded_packet_size, "(transport_get_packet_overhead(_transport_type_udp, _without_voice) + k_network_link_maximum_game_data_size) <= k_network_link_maximum_encoded_packet_size");
    vassert_tag_debug_untracked_jul_11_2011(53, (transport_get_packet_overhead(_transport_type_udp, _with_voice_none) + k_network_link_maximum_game_data_size + k_network_link_maximum_voice_data_size) <= k_network_link_maximum_encoded_packet_size, "(transport_get_packet_overhead(_transport_type_vdp, _with_voice) + k_network_link_maximum_game_data_size + k_network_link_maximum_voice_data_size) <= k_network_link_maximum_encoded_packet_size");

    if (success && transport_available())
    {
        if (create_endpoints())
        {
        }
        else
        {
            generate_event(_event_error, "networking:link: initialize() failed to create packet endpoints!");
        }
    }

    if (success)
    {
        m_initialized = true;
    }
    else
    {
        destroy_link();
    }

    return success;
}

bool c_network_link::create_endpoint(e_transport_type transport_type, long port, bool broadcast, transport_endpoint ** out_endpoint)
{
    transport_endpoint * endpoint = transport_endpoint_create(transport_type, "network_link");
    bool success = true;

    if (endpoint != NULL)
    {
        transport_address address;
        transport_get_listen_address(&address, static_cast<unsigned short>(port));
        success = success && transport_endpoint_bind(endpoint, &address);
        success = success && transport_endpoint_set_blocking(endpoint, false);
        if (broadcast)
        {
            success = success && transport_endpoint_set_option_value(endpoint, _transport_endpoint_option_broadcast, 1);
        }
        if (transport_type == _transport_type_udp)
        {
            success = success && transport_endpoint_enable_multithreaded_receive(endpoint);
        }

        if (success)
        {
            *out_endpoint = endpoint;
        }
        else
        {
            generate_event(_event_error, "networking:link: create_endpoint(%d) - unable to setup endpoint!", transport_type);
            transport_endpoint_delete(endpoint);
        }
    }
    else
    {
        generate_event(_event_error, "networking:link: create_endpoint[%d] - unable to create endpoint!", transport_type);
        success = false;
    }

    return success;
}

void c_network_link::attach_out_of_band(c_network_out_of_band_consumer * consumer)
{
    assert_tag_debug_untracked_jul_11_2011(136, m_initialized);
    m_out_of_band_consumer = consumer;
}

void c_network_link::destroy_link(void)
{
    c_network_channel * channel = NULL;
    while ((channel = network_channel_iterate(channel)) != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(154, channel->allocated()==false);
    }
    destroy_endpoints();
    m_out_of_band_consumer = NULL;
    m_initialized = false;
}

bool c_network_link::create_endpoints(void)
{
    bool success = true;
    success = success && create_endpoint(_transport_type_udp, k_network_link_port_channel, false, &m_endpoints[_network_packet_mode_channel]);
    success = success && create_endpoint(_transport_type_none, k_network_link_port_out_of_band, true, &m_endpoints[_network_packet_mode_out_of_band]);
    if (success)
    {
        m_endpoints_created = true;
    }
    else
    {
        destroy_endpoints();
    }
    return m_endpoints_created;
}

void c_network_link::destroy_endpoints(void)
{
    for (long index = 0; index < k_network_packet_mode_count; ++index)
    {
        if (m_endpoints[index] != NULL)
        {
            transport_endpoint_delete(m_endpoints[index]);
            m_endpoints[index] = NULL;
        }
    }
    m_endpoints_created = false;
}

bool c_network_link::physical_link_available(void)
{
    return transport_available();
}

bool c_network_link::packet_has_voice(long packet_mode)
{
    return packet_mode != _network_packet_mode_out_of_band;
}

char const * c_network_link::get_packet_mode_string(long packet_mode)
{
    char const * result = "<unknown>";
    switch (packet_mode)
    {
        case _network_packet_mode_channel:
            result = "channel";
            break;
        case _network_packet_mode_out_of_band:
            result = "out-of-band";
            break;
    }
    return result;
}

void c_network_link::get_link_status(
    unsigned __int64 * packets_transmitted,
    float * packets_transmitted_per_second,
    float * bytes_transmitted_per_second,
    unsigned __int64 * packets_received,
    float * packets_received_per_second,
    float * bytes_received_per_second,
    float * current_upstream_bits_per_second,
    float * current_downstream_bits_per_second)
{
    assert_tag_debug_untracked_jul_11_2011(260, packets_transmitted);
    assert_tag_debug_untracked_jul_11_2011(261, packets_transmitted_per_second);
    assert_tag_debug_untracked_jul_11_2011(262, bytes_transmitted_per_second);
    assert_tag_debug_untracked_jul_11_2011(263, packets_received);
    assert_tag_debug_untracked_jul_11_2011(264, packets_received_per_second);
    assert_tag_debug_untracked_jul_11_2011(265, bytes_received_per_second);
    assert_tag_debug_untracked_jul_11_2011(266, current_upstream_bits_per_second);
    assert_tag_debug_untracked_jul_11_2011(267, current_downstream_bits_per_second);

    *packets_transmitted = m_packets_transmitted.total_events();
    *packets_transmitted_per_second = m_packets_transmitted.average_events_per_second();
    *bytes_transmitted_per_second = m_packets_transmitted.average_values_per_second();
    *packets_received = m_packets_received.total_events();
    *packets_received_per_second = m_packets_received.average_events_per_second();
    *bytes_received_per_second = m_packets_received.average_values_per_second();
    *current_upstream_bits_per_second = m_bytes_transmitted.average_values_per_second() * 8.0f;
    *current_downstream_bits_per_second = m_bytes_received.average_values_per_second() * 8.0f;
}

unsigned long c_network_link::generate_channel_identifier(void)
{
    unsigned long identifier = m_next_channel_identifier;
    m_next_channel_identifier++;
    if (m_next_channel_identifier == NONE)
    {
        m_next_channel_identifier++;
    }
    return identifier;
}

c_network_channel * c_network_link::get_associated_channel(transport_address const * address)
{
    c_network_channel * channel = NULL;
    while ((channel = network_channel_iterate(channel)) != NULL)
    {
        if (channel->is_remote_address_valid_for_channel(address))
        {
            break;
        }
    }
    return channel;
}

bool c_network_channel::is_remote_address_valid_for_channel(transport_address const * address) const
{
    bool valid = false;
    if (get_state() != _network_channel_state_none && get_state() != _network_channel_state_empty)
    {
        c_transport_address_list_iterator iterator;
        m_remote_address_list.iterator_new(&iterator);
        transport_address candidate;
        while (m_remote_address_list.iterator_next(&iterator, &candidate))
        {
            if (transport_address_equivalent(&candidate, address, false))
            {
                valid = true;
                break;
            }
        }
    }
    return valid;
}

void c_network_link::process_incoming_packets(void)
{
    assert_tag_debug_untracked_jul_11_2011(319, m_initialized);
    current_thread_update_stack_high_water_mark_internal(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 321);

    c_network_channel * channels_seen[16] = { NULL };
    bool tracing = trace_dump_is_trace_enabled();
    bool is_packet_decoded;
    bool got_any_packet;
    transport_address sender_addr;
    long frame_length;
    e_network_packet_mode msg_mode;
    unsigned long packet_time;
    unsigned char packet_buffer[k_network_link_maximum_encoded_packet_size];
    s_link_packet packet;

    do
    {
        is_packet_decoded = false;
        got_any_packet = false;

        for (long index = 0; !got_any_packet && index < k_network_packet_mode_count; ++index)
        {
            if (read_data_immediate(index, &sender_addr, &frame_length, &packet_time, packet_buffer, sizeof(packet_buffer)))
            {
                msg_mode = static_cast<e_network_packet_mode>(index);
                got_any_packet = true;
            }
        }

        if (got_any_packet)
        {
            initialize_packet(&packet);
            packet.packet_mode = msg_mode;
            packet.address = sender_addr;
            packet.reception_time = packet_time;

            is_packet_decoded = decode_packet(frame_length, packet_buffer, &packet);
        }

        if (is_packet_decoded)
        {
            bool should_process = true;
            if (tracing)
            {
                if (packet.packet_mode == _network_packet_mode_out_of_band)
                {
                    should_process = false;
                }
                else if (packet.packet_mode == _network_packet_mode_channel)
                {
                    c_network_channel * channel = get_associated_channel(&packet.address);
                    for (unsigned long i = 0; i < NUMBEROF(channels_seen); ++i)
                    {
                        if (channel == channels_seen[i])
                        {
                            should_process = false;
                            break;
                        }
                        else if (channels_seen[i] == NULL)
                        {
                            channels_seen[i] = channel;
                            break;
                        }
                    }
                }
            }
            if (should_process)
            {
                process_packet_internal(&packet);
            }
        }
    }
    while (got_any_packet);
}

void c_network_link::process_all_channels(void)
{
    c_network_channel * channels[k_network_link_maximum_channels] = { NULL };
    long channel_count = 0;

    c_network_channel * channel = NULL;
    while ((channel = network_channel_iterate(channel)) != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(438, channel_count < NUMBEROF(channels));
        channels[channel_count++] = channel;
    }

    if (channel_count != 0)
    {
        long start_index = m_next_channel_index % channel_count;
        long channel_index = start_index;
        bool start_chan_idle = false;
        do
        {
            assert_tag_debug_untracked_jul_11_2011(452, channels[channel_index] != NULL);
            if (channels[channel_index]->idle() && channel_index == start_index)
            {
                start_chan_idle = true;
            }
            channel_index = (channel_index + 1) % channel_count;
        }
        while (channel_index != start_index);

        if (start_chan_idle == true)
        {
            m_next_channel_index++;
        }
    }
}

bool c_network_link::adjust_packet_size(bool out_of_band, long voice_data_length, long * game_data_length)
{
    bool valid = true;
    assert_tag_debug_untracked_jul_11_2011(481, game_data_length);
    assert_tag_debug_untracked_jul_11_2011(482, voice_data_length>0 || *game_data_length>0);

    if (out_of_band)
    {
        long maximum_payload = transport_get_packet_maximum_payload(_transport_type_none);
        assert_tag_debug_untracked_jul_11_2011(489, voice_data_length==0);
        assert_tag_debug_untracked_jul_11_2011(490, (maximum_payload%8)==0);
        if (*game_data_length > 8)
        {
            *game_data_length -= (*game_data_length % 8);
        }
        if (*game_data_length > maximum_payload)
        {
            *game_data_length = maximum_payload;
        }
    }
    else
    {
        long maximum_payload = transport_get_packet_maximum_payload(_transport_type_udp);
        long maximum_game_payload = maximum_payload - (k_network_link_packet_header_size + voice_data_length);
        maximum_game_payload -= (maximum_game_payload % 8);
        if (maximum_game_payload >= 0)
        {
            if (*game_data_length > 8)
            {
                *game_data_length -= (*game_data_length % 8);
            }
            if (*game_data_length > maximum_game_payload)
            {
                *game_data_length = maximum_game_payload;
            }
        }
        else
        {
            generate_event(
                _event_warning,
                "networking:link: requested in-channel VDP packet (%d bytes voice, %d bytes data) exceeds maximum payload (%d bytes), impossible to send",
                voice_data_length,
                *game_data_length,
                maximum_payload);
            valid = false;
        }
    }

    return valid;
}

void c_network_link::send_broadcast(c_bitstream const * packet, long * out_size_on_wire)
{
    long size_on_wire = 0;
    transport_address address;
    transport_get_broadcast_address(&address, k_network_link_port_out_of_band);
    send_out_of_band(packet, &address, &size_on_wire);
    if (out_size_on_wire != NULL)
    {
        *out_size_on_wire = size_on_wire;
    }
}

void c_network_link::send_out_of_band(c_bitstream const * game_data, transport_address const * address, long * out_size_on_wire)
{
    long size_on_wire = 0;
    bool valid = true;

    assert_tag_debug_untracked_jul_11_2011(576, game_data);
    assert_tag_debug_untracked_jul_11_2011(577, address);

    s_link_packet packet;
    initialize_packet(&packet);
    packet.packet_mode = _network_packet_mode_out_of_band;
    packet.address = *address;

    unsigned char const * message_data = game_data->get_data(&packet.game_data_length);
    if (static_cast<unsigned long>(packet.game_data_length) <= k_network_link_maximum_game_data_size)
    {
        XMemCpy(packet.game_data, message_data, packet.game_data_length);
    }
    else
    {
        generate_event(
            _event_error,
            "networking:link:send_out_of_band: game data too large [%d > %d bytes]",
            packet.game_data_length,
            k_network_link_maximum_game_data_size);
        valid = false;
    }

    if (valid)
    {
        send_packet_internal(&packet);
        size_on_wire = compute_size_on_wire(&packet);
    }

    if (out_size_on_wire != NULL)
    {
        *out_size_on_wire = size_on_wire;
    }
}

void c_network_link::send_channel(c_bitstream const * game_data, long voice_data_length, unsigned char const * voice_data, transport_address const * address, long * out_size_on_wire)
{
    long size_on_wire = 0;
    bool valid = true;
    bool drop_packet = false;

    assert_tag_debug_untracked_jul_11_2011(620, voice_data_length==0 || voice_data!=NULL);

    s_link_packet packet;
    initialize_packet(&packet);
    packet.address = *address;
    packet.packet_mode = _network_packet_mode_channel;
    packet.simulated_receive_drop_flag = drop_packet;

    if (valid && game_data != NULL)
    {
        unsigned char const * data = game_data->get_data(&packet.game_data_length);
        data = game_data->get_data(&packet.game_data_length);
        if (static_cast<unsigned long>(packet.game_data_length) <= k_network_link_maximum_game_data_size)
        {
            XMemCpy(packet.game_data, data, packet.game_data_length);
        }
        else
        {
            generate_event(
                _event_error,
                "networking:link:send_channel: game data too large [%d > %d bytes]",
                packet.game_data_length,
                k_network_link_maximum_game_data_size);
            valid = false;
        }
    }

    if (valid && voice_data_length > 0)
    {
        packet.voice_data_length = voice_data_length;
        assert_tag_debug_untracked_jul_11_2011(654, voice_data);
        if (static_cast<unsigned long>(voice_data_length) <= k_network_link_maximum_voice_data_size)
        {
            XMemCpy(packet.voice_data, voice_data, voice_data_length);
        }
        else
        {
            generate_event(
                _event_error,
                "networking:link:send_channel: voice data too large [%d > %d bytes]",
                voice_data_length,
                k_network_link_maximum_voice_data_size);
            valid = false;
        }
    }

    if (valid)
    {
        send_packet_internal(&packet);
        size_on_wire = compute_size_on_wire(&packet);
    }

    if (out_size_on_wire != NULL)
    {
        *out_size_on_wire = size_on_wire;
    }
}

void c_network_link::initialize_packet(s_link_packet * packet)
{
    assert_tag_debug_untracked_jul_11_2011(685, packet);
    packet->packet_mode = _network_packet_mode_none;
    packet->simulated_receive_drop_flag = false;
    memset(&packet->address, 0, sizeof(packet->address));
    packet->game_data_length = 0;
    packet->voice_data_length = 0;
}

bool c_network_link::read_packet_internal(s_link_packet * packet)
{
    bool suppress_read = false;
    bool read_did_succeed = false;

    assert_tag_debug_untracked_jul_11_2011(709, packet);

    transport_address source_addr;
    unsigned char decode_buffer[k_network_link_maximum_encoded_packet_size];
    long packet_data_length;
    unsigned long reception_time;
    long read_mode;

    if (!read_did_succeed)
    {
        for (long index = 0; index < k_network_packet_mode_count; ++index)
        {
            bool allow_read = !suppress_read;
            if (allow_read && read_data_immediate(index, &source_addr, &packet_data_length, &reception_time, decode_buffer, sizeof(decode_buffer)))
            {
                read_mode = index;
                read_did_succeed = true;
                break;
            }
        }
    }

    if (read_did_succeed)
    {
        packet->packet_mode = static_cast<e_network_packet_mode>(read_mode);
        packet->address = source_addr;
        packet->reception_time = reception_time;
        read_did_succeed = decode_packet(packet_data_length, decode_buffer, packet);
    }

    return read_did_succeed;
}

void c_network_link::send_packet_internal(s_link_packet const * packet)
{
    assert_tag_debug_untracked_jul_11_2011(756, packet);
    assert_tag_debug_untracked_jul_11_2011(757, m_initialized);

    unsigned char data_buffer[k_network_link_maximum_encoded_packet_size];
    long data_length;
    encode_packet(packet, &data_length, data_buffer, sizeof(data_buffer));

    m_packets_transmitted.add_event(packet->game_data_length);
    m_bytes_transmitted.add_event(compute_size_on_wire(packet));

    if (data_length > transport_get_packet_maximum_payload(_transport_type_none))
    {
        generate_event(
            _event_error,
            "networking:link:send_packet_internal: packet exceeds maximum size [%d > %d bytes]",
            data_length,
            transport_get_packet_maximum_payload(_transport_type_none));
    }
    else if (data_length > 0)
    {
        send_data_immediate(packet->packet_mode, &packet->address, data_length, data_buffer);
    }
}

void c_network_link::process_packet_internal(s_link_packet const * packet)
{
    assert_tag_debug_untracked_jul_11_2011(785, packet);

    long size_on_wire = compute_size_on_wire(packet);
    m_packets_received.add_event(packet->game_data_length);
    m_bytes_received.add_event(size_on_wire);

    switch (packet->packet_mode)
    {
        case _network_packet_mode_out_of_band:
        {
            c_bitstream bitstream(const_cast<unsigned char *>(packet->game_data), packet->game_data_length);
            if (m_out_of_band_consumer != NULL)
            {
                m_out_of_band_consumer->receive_out_of_band_packet(&packet->address, packet->reception_time, &bitstream);
            }
            break;
        }
        case _network_packet_mode_channel:
        {
            c_network_channel * channel = get_associated_channel(&packet->address);
            if (channel != NULL && !channel->closed())
            {
                if (packet->game_data_length > 0)
                {
                    c_bitstream bitstream(const_cast<unsigned char *>(packet->game_data), packet->game_data_length);
                    channel->receive_packet(&bitstream, size_on_wire, packet->reception_time, false);
                }
                if (packet->voice_data_length > 0)
                {
                    network_process_voice_data(const_cast<unsigned char *>(packet->voice_data), packet->voice_data_length);
                    channel->update_activity(_network_channel_activity_5);
                }
            }
            break;
        }
        default:
            halt_tag_debug_untracked_jul_11_2011(828, "unreachable");
            break;
    }
}

void network_process_voice_data(unsigned char * voice_data, long voice_data_length)
{
}

void c_network_link::encode_packet(s_link_packet const * packet, long * data_length, unsigned char * data_buffer, long data_buffer_size) const
{
    assert_tag_debug_untracked_jul_11_2011(841, packet);
    assert_tag_debug_untracked_jul_11_2011(842, data_length);
    assert_tag_debug_untracked_jul_11_2011(843, data_buffer);

    if (packet_has_voice(packet->packet_mode))
    {
        assert_tag_debug_untracked_jul_11_2011(848, data_buffer_size>=2+packet->game_data_length+packet->voice_data_length);
        *reinterpret_cast<unsigned short *>(data_buffer) = static_cast<unsigned short>(packet->game_data_length);
        XMemCpy(data_buffer + k_network_link_packet_header_size, packet->game_data, packet->game_data_length);
        XMemCpy(data_buffer + (k_network_link_packet_header_size + packet->game_data_length), packet->voice_data, packet->voice_data_length);
        *data_length = k_network_link_packet_header_size + packet->game_data_length + packet->voice_data_length;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(862, data_buffer_size>=packet->game_data_length);
        XMemCpy(data_buffer, packet->game_data, packet->game_data_length);
        assert_tag_debug_untracked_jul_11_2011(866, packet->voice_data_length==0);
        *data_length = packet->game_data_length;
    }
}

bool c_network_link::decode_packet(long data_length, unsigned char const * data_buffer, s_link_packet * packet) const
{
    bool valid = true;

    assert_tag_debug_untracked_jul_11_2011(882, data_buffer);
    assert_tag_debug_untracked_jul_11_2011(883, packet);

    if (packet_has_voice(packet->packet_mode))
    {
        if (data_length >= k_network_link_packet_header_size)
        {
            packet->game_data_length = *reinterpret_cast<unsigned short const *>(data_buffer);
            packet->voice_data_length = data_length - (k_network_link_packet_header_size + packet->game_data_length);
            if (packet->game_data_length >= 0 &&
                static_cast<unsigned long>(packet->game_data_length) <= k_network_link_maximum_game_data_size &&
                packet->voice_data_length >= 0 &&
                static_cast<unsigned long>(packet->voice_data_length) <= k_network_link_maximum_voice_data_size)
            {
                XMemCpy(packet->game_data, data_buffer + k_network_link_packet_header_size, packet->game_data_length);
                XMemCpy(packet->voice_data, data_buffer + (k_network_link_packet_header_size + packet->game_data_length), packet->voice_data_length);
            }
            else
            {
                generate_event(
                    _event_verbose,
                    "networking:link:receive:decode_packet: VDP packet (game %d voice %d) is invalid (max sizes %d/%d)",
                    packet->game_data_length,
                    packet->voice_data_length,
                    k_network_link_maximum_game_data_size,
                    k_network_link_maximum_voice_data_size);
                valid = false;
            }
        }
        else
        {
            generate_event(
                _event_verbose,
                "networking:link:receive:decode_packet: received a VDP packet that was too small (%d < 2 bytes)",
                data_length);
            valid = false;
        }
    }
    else
    {
        if (static_cast<unsigned long>(data_length) <= k_network_link_maximum_game_data_size)
        {
            packet->game_data_length = data_length;
            XMemCpy(packet->game_data, data_buffer, data_length);
        }
        else
        {
            generate_event(
                _event_verbose,
                "networking:link:receive:decode_packet: received a game-data-only packet that was too big (%d > %d bytes)",
                data_length,
                k_network_link_maximum_game_data_size);
            valid = false;
        }
    }

    return valid;
}

long c_network_link::compute_size_on_wire(s_link_packet const * packet) const
{
    assert_tag_debug_untracked_jul_11_2011(940, packet);
    long game_data_length = packet->game_data_length;
    long transport_type = packet_has_voice(packet->packet_mode) ? _transport_type_udp : _transport_type_none;
    if ((game_data_length % 8) > 0)
    {
        game_data_length += (8 - (game_data_length % 8));
    }
    return transport_get_packet_overhead(transport_type, (packet->voice_data_length > 0) ? _with_voice_none : _with_voice) + game_data_length + packet->voice_data_length;
}

bool c_network_link::read_data_immediate(long packet_mode, transport_address * address, long * out_packet_data_length, unsigned long * out_reception_network_time, unsigned char * packet_buffer, long packet_buffer_size)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(970, packet_mode>=0 && packet_mode<k_network_packet_mode_count);
    assert_tag_debug_untracked_jul_11_2011(971, address);
    assert_tag_debug_untracked_jul_11_2011(972, out_packet_data_length);
    assert_tag_debug_untracked_jul_11_2011(973, out_reception_network_time);
    assert_tag_debug_untracked_jul_11_2011(974, packet_buffer);
    assert_tag_debug_untracked_jul_11_2011(975, packet_buffer_size>0);

    if (m_endpoints[packet_mode] != NULL)
    {
        unsigned long rx_network_time;
        long bytes_received = transport_endpoint_read_from(m_endpoints[packet_mode], packet_buffer, packet_buffer_size, address, &rx_network_time);
        if (bytes_received > 0)
        {
            if (_real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 988, 0.0f, 1.0f) <= g_network_drop_fraction_incoming)
            {
            }
            else
            {
                generate_event(
                    _event_verbose,
                    "networking:link:receive: received %d-byte packet on mode %s from '%s'",
                    bytes_received,
                    get_packet_mode_string(packet_mode),
                    transport_address_get_string(address));
                if (transport_address_valid(address))
                {
                    *out_packet_data_length = bytes_received;
                    *out_reception_network_time = rx_network_time;
                    success = true;
                }
                else
                {
                    generate_event(
                        _event_verbose,
                        "networking:link:receive: read_data_immediate: read %d-byte packet on mode %s from invalid address '%s'",
                        bytes_received,
                        get_packet_mode_string(packet_mode),
                        transport_address_get_string(address));
                }
            }
        }
        else if (bytes_received < 0 && bytes_received != -2)
        {
            generate_event(
                _event_verbose,
                "networking:link:receive: read_data_immediate: transport error #%d reading on packet mode %s",
                bytes_received,
                get_packet_mode_string(packet_mode));
        }
    }

    return success;
}

void c_network_link::send_data_immediate(long packet_mode, transport_address const * address, long packet_data_length, void const * packet_data)
{
    assert_tag_debug_untracked_jul_11_2011(1034, packet_mode>=0 && packet_mode<k_network_packet_mode_count);
    assert_tag_debug_untracked_jul_11_2011(1035, transport_address_valid(address));
    assert_tag_debug_untracked_jul_11_2011(1036, packet_data_length>0);
    assert_tag_debug_untracked_jul_11_2011(1037, packet_data);

    transport_address destination = *address;
    switch (packet_mode)
    {
        case _network_packet_mode_channel:
            destination.port = k_network_link_port_channel;
            break;
        case _network_packet_mode_out_of_band:
            destination.port = k_network_link_port_out_of_band;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1052, "unreachable");
            break;
    }

    generate_event(
        _event_verbose,
        "networking:link:send: sending %d-byte packet on mode %s to '%s'",
        packet_data_length,
        get_packet_mode_string(packet_mode),
        transport_address_get_string(address));

    if (m_endpoints[packet_mode] != NULL)
    {
        bool simulate_drop = false;
        static long x_drop_period = 200;
        static long x_drop_duration = 5;
        static bool x_simulate_drop_enabled = false;
        if (x_simulate_drop_enabled)
        {
            static long x_drop_countdown = x_drop_period;
            x_drop_countdown--;
            if (x_drop_countdown < x_drop_duration)
            {
                simulate_drop = true;
                if (x_drop_countdown <= 0)
                {
                    x_drop_countdown = x_drop_period;
                }
            }
        }

        long bytes_written;
        if (simulate_drop)
        {
            bytes_written = packet_data_length;
        }
        else
        {
            bytes_written = transport_endpoint_write_to(m_endpoints[packet_mode], packet_data, packet_data_length, &destination);
        }

        if (bytes_written == packet_data_length)
        {
        }
        else
        {
            if (bytes_written == -1)
            {
                generate_event(
                    _event_verbose,
                    "networking:link:send: send_data_immediate: destination unreachable writing %d bytes on packet mode %s to '%s'",
                    packet_data_length,
                    get_packet_mode_string(packet_mode),
                    transport_address_get_string(&destination));
                if (packet_mode == _network_packet_mode_channel)
                {
                    c_network_channel * channel = get_associated_channel(address);
                    if (channel != NULL)
                    {
                        channel->notify_destination_unreachable();
                    }
                }
            }
            else if (bytes_written == -2)
            {
                generate_event(
                    _event_warning,
                    "networking:link:send: send_data_immediate: send endpoint would block (buffer full?) writing %d bytes on packet mode %s to '%s'",
                    packet_data_length,
                    get_packet_mode_string(packet_mode),
                    transport_address_get_string(&destination));
            }
            else if (bytes_written < 0)
            {
                generate_event(
                    _event_warning,
                    "networking:link:send: send_data_immediate: unknown transport error #%d writing %d bytes on packet mode %s to '%s'",
                    bytes_written,
                    packet_data_length,
                    get_packet_mode_string(packet_mode),
                    transport_address_get_string(&destination));
            }
            else
            {
                generate_event(
                    _event_warning,
                    "networking:link:send: send_data_immediate: write underflow %d<%d bytes on packet mode %s to '%s'",
                    bytes_written,
                    packet_data_length,
                    get_packet_mode_string(packet_mode),
                    transport_address_get_string(&destination));
            }
        }
    }
    else
    {
        generate_event(
            _event_warning,
            "networking:link:send: send_data_immediate: no endpoint available writing %d bytes on packet mode %s to '%s'",
            packet_data_length,
            get_packet_mode_string(packet_mode),
            transport_address_get_string(&destination));
    }
}
