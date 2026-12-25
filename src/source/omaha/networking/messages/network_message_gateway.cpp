#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_message_gateway.cpp"

/* ---------- headers */

#include "omaha\networking\messages\network_message_gateway.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\delivery\network_link.h"
#include "omaha\networking\messages\network_message_handler.h"
#include "omaha\networking\messages\network_message_queue.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\transport\transport_address.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * const k_network_message_packet_header = "blam";
char const * const k_network_message_experimental_packet_header = "bexp";

/* ---------- public code */

bool c_network_message_gateway::initialize_gateway(c_network_link * link, c_network_message_type_collection const * message_types)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(37, link);
    assert_tag_debug_untracked_jul_11_2011(38, message_types);

    m_link = link;
    m_link->attach_out_of_band(this);
    m_message_types = message_types;
    m_message_types->check_message_types();
    m_message_handler = NULL;
    m_outgoing_packet_pending = false;
    m_initialized = true;

    return success;
}

void c_network_message_gateway::attach_handler(c_network_message_handler * message_handler)
{
    m_message_handler = message_handler;
}

void c_network_message_gateway::destroy_gateway(void)
{
    if (m_initialized)
    {
        if (m_link != NULL)
        {
            m_link->attach_out_of_band(NULL);
            m_link = NULL;
        }
        m_message_handler = NULL;
        m_message_types = NULL;
        m_initialized = false;
    }
}

bool c_network_message_gateway::receive_out_of_band_packet(transport_address const * incoming_address, unsigned long incoming_time, c_bitstream * packet)
{
    bool parse_success = true;

    assert_tag_debug_untracked_jul_11_2011(92, transport_address_valid(incoming_address));
    assert_tag_debug_untracked_jul_11_2011(93, packet);

    packet->data_is_untrusted(true);
    packet->begin_reading();
    if (read_packet_header(packet))
    {
        packet->data_is_untrusted(false);

        while (packet->read_bool("has_message"))
        {
            unsigned char message_storage[k_network_message_maximum_size];
            {
                e_network_message_type message_type;
                long message_size = 0;

                parse_success = m_message_types->decode_message(packet, &message_type, &message_size, message_storage);
                if (!parse_success)
                {
                    generate_event(
                        _event_verbose,
                        "networking:messages:gateway:anomaly: failed to parse %d/%s %d-byte message from '%s'",
                        message_type,
                        m_message_types->get_message_type_name(message_type),
                        message_size,
                        transport_address_get_string(incoming_address));
                    break;
                }

                generate_event(
                    _event_verbose,
                    "networking:messages:gateway:receive: received %d/%s %d-byte message out-of-band from '%s'",
                    message_type,
                    m_message_types->get_message_type_name(message_type),
                    message_size,
                    transport_address_get_string(incoming_address));

                if (m_message_handler != NULL)
                {
                    m_message_handler->handle_out_of_band_message(incoming_address, incoming_time, message_type, message_size, message_storage);
                }
            }
        }

        if (parse_success)
        {
            packet->finish_reading();
        }
    }
    else
    {
        long byte_index;
        parse_success = false;

        if (event_level_query(_event_verbose))
        {
            long packet_length;
            unsigned char const * packet_data = packet->get_data(&packet_length);
            char packetbuf[256];
            char stringbuf[256];

            csstrnzcpy(packetbuf, "", sizeof(packetbuf));
            for (byte_index = 0; byte_index < (packet_length > 8 ? 8 : packet_length); byte_index++)
            {
                csnzappendf(packetbuf, sizeof(packetbuf), "%02X", packet_data[byte_index]);
            }

            generate_event(
                _event_verbose,
                "networking:messages:gateway:anomaly: foreign packet (%d bytes %s%s) from '%s'",
                packet_length,
                packet_length > 8 ? "beginning " : "",
                packetbuf,
                transport_address_to_string(incoming_address, NULL, stringbuf, sizeof(stringbuf), true, true));
        }
    }

    packet->data_is_untrusted(false);
    return parse_success;
}

bool c_network_message_gateway::send_message_broadcast(e_network_message_type message_type, long message_size, void const * message_data)
{
    bool message_sent = false;
    {
        transport_address broadcast_address;
        transport_get_broadcast_address(&broadcast_address, k_network_port_broadcast);
        message_sent = send_message_directed(&broadcast_address, message_type, message_size, message_data);
    }

    return message_sent;
}

bool c_network_message_gateway::send_message_directed(transport_address const * outgoing_address, e_network_message_type message_type, long message_size, void const * message_data)
{
    bool message_sent = false;
    long message_size_bits = 0;

    assert_tag_debug_untracked_jul_11_2011(202, outgoing_address);
    assert_tag_debug_untracked_jul_11_2011(203, transport_address_valid(outgoing_address));

    if (m_outgoing_packet_pending && !transport_address_equivalent(&m_outgoing_packet_address, outgoing_address, false))
    {
        send_all_pending_messages();
    }

    while (!message_sent)
    {
        bool began_new_packet = false;
        if (!m_outgoing_packet_pending)
        {
            long packet_size = k_network_link_maximum_game_data_size;
            if (c_network_link::adjust_packet_size(true, 0, &packet_size))
            {
                assert_tag_debug_untracked_jul_11_2011(223, !m_outgoing_packet.reading() && !m_outgoing_packet.writing());
                assert_tag_debug_untracked_jul_11_2011(226, packet_size<=sizeof(m_outgoing_packet_storage));

                m_outgoing_packet.set_data(m_outgoing_packet_storage, packet_size);
                m_outgoing_packet.begin_writing(1);

                m_outgoing_packet_address = *outgoing_address;
                m_outgoing_packet_pending = true;
                began_new_packet = true;

                write_packet_header();
            }
            else
            {
                generate_event(
                    _event_error,
                    "networking:messages:gateway:send_message: unable to get packet size to send [tried %d bytes]",
                    packet_size);
                break;
            }
        }

        assert_tag_debug_untracked_jul_11_2011(246, m_outgoing_packet_pending);
        assert_tag_debug_untracked_jul_11_2011(247, m_outgoing_packet.writing());
        assert_tag_debug_untracked_jul_11_2011(248, !m_outgoing_packet.would_overflow(1));

        m_outgoing_packet.push_position();
        m_outgoing_packet.write_bool("has_message", true);

        {
            long bit_position = m_outgoing_packet.get_space_used_in_bits();
            m_message_types->encode_message(&m_outgoing_packet, message_type, message_size, message_data);
            message_size_bits = m_outgoing_packet.get_space_used_in_bits() - bit_position;
        }

        if (m_outgoing_packet.would_overflow(1))
        {
            if (began_new_packet)
            {
                m_outgoing_packet.pop_position(true);
                break;
            }
            else
            {
                m_outgoing_packet.pop_position(true);
                send_all_pending_messages();
            }
        }
        else
        {
            m_outgoing_packet.pop_position(false);
            message_sent = true;
        }
    }

    if (!message_sent)
    {
        generate_event(
            _event_critical,
            "networking:messages:gateway:send_message: message type '%s' size raw-bytes/enc-bits %d/%d doesn't fit in a packet and cannot be sent out-of-band",
            m_message_types->get_message_type_name(message_type),
            message_size,
            message_size_bits);
    }

    return message_sent;
}

void c_network_message_gateway::send_all_pending_messages(void)
{
    assert_tag_debug_untracked_jul_11_2011(304, m_initialized);

    if (m_outgoing_packet_pending)
    {
        bool consistency_ok = true;

        assert_tag_debug_untracked_jul_11_2011(309, m_outgoing_packet.writing());
        assert_tag_debug_untracked_jul_11_2011(312, !m_outgoing_packet.would_overflow(1));

        m_outgoing_packet.write_bool("has_message", false);
        m_outgoing_packet.finish_writing(NULL);

        if (m_outgoing_packet.begin_consistency_check())
        {
            consistency_ok = read_packet_header(&m_outgoing_packet);
            if (!consistency_ok)
            {
                generate_event(
                    _event_critical,
                    "networking:messages:gateway:send_all_pending_messages: an outgoing message header is corrupt!");
            }

            while (m_outgoing_packet.read_bool("has_message"))
            {
                unsigned char message_storage[k_network_message_maximum_size];
                {
                    e_network_message_type message_type;
                    long message_size;

                    consistency_ok = m_message_types->decode_message(&m_outgoing_packet, &message_type, &message_size, message_storage);
                    if (!consistency_ok)
                    {
                        generate_event(
                            _event_critical,
                            "networking:messages:gateway:send_all_pending_messages: an outgoing message payload is corrupt!");
                        break;
                    }
                    else
                    {
                        m_message_types->dispose_message(message_type, message_size, message_storage);
                    }
                }
            }

            m_outgoing_packet.finish_reading();
        }

        if (consistency_ok)
        {
            m_link->send_out_of_band(&m_outgoing_packet, &m_outgoing_packet_address, NULL);
        }

        m_outgoing_packet_pending = false;
    }

    assert_tag_debug_untracked_jul_11_2011(360, !m_outgoing_packet_pending);
    assert_tag_debug_untracked_jul_11_2011(361, !m_outgoing_packet.reading() && !m_outgoing_packet.writing());
}

void c_network_message_gateway::send_pending_messages_to_address(transport_address const * outgoing_address)
{
    assert_tag_debug_untracked_jul_11_2011(370, m_initialized);

    if (m_outgoing_packet_pending && transport_address_equivalent(&m_outgoing_packet_address, outgoing_address, false))
    {
        send_all_pending_messages();
    }
}

/* ---------- private code */

bool c_network_message_gateway::read_packet_header(c_bitstream * packet)
{
    bool header_error = false;

    assert_tag_debug_untracked_jul_11_2011(386, packet);

    packet->push_structure("header", -1, 0);

    char const * packet_header = network_globals.m_use_experimental_packets ? k_network_message_experimental_packet_header : k_network_message_packet_header;
    for (long header_character_index = 0; packet_header[header_character_index] != 0; header_character_index++)
    {
        char header_character = static_cast<char>(packet->read_integer("header_char", 8));
        if (header_character != packet_header[header_character_index])
        {
            header_error = true;
        }
    }

    {
        long header_protocol_version = packet->read_integer("protocol", 32);
        if (header_protocol_version != get_network_protocol_version())
        {
            header_error = true;
        }
    }

    packet->pop_structure("header", -1);

    return !header_error && !packet->error_occurred();
}

void c_network_message_gateway::write_packet_header(void)
{
    assert_tag_debug_untracked_jul_11_2011(423, m_outgoing_packet_pending);

    m_outgoing_packet.push_structure("header", -1, 0);

    char const * packet_header = network_globals.m_use_experimental_packets ? k_network_message_experimental_packet_header : k_network_message_packet_header;
    for (long header_character_index = 0; packet_header[header_character_index] != 0; header_character_index++)
    {
        m_outgoing_packet.write_integer("header_char", packet_header[header_character_index], 8);
    }

    m_outgoing_packet.write_integer("protocol", get_network_protocol_version(), 32);

    m_outgoing_packet.pop_structure("header", -1);
}
