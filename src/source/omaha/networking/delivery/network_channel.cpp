/* ---------- headers */

#include "omaha\networking\delivery\network_channel.h"

#include <string.h>
#include <xtl.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\delivery\network_connection.h"
#include "omaha\networking\delivery\network_link.h"
#include "omaha\networking\messages\network_message_gateway.h"
#include "omaha\networking\messages\network_message_handler.h"
#include "omaha\networking\messages\network_message_queue.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\messages\network_messages_connect.h"
#include "omaha\networking\messages\network_messages_test.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_statistics.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\transport\transport_address.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\delivery\\network_channel.cpp"

#ifndef VALID_BITS
#define VALID_BITS(flags, count) ((((flags) & ~MASK(count)) == 0) || ((count) >= 32))
#endif

/* ---------- constants */

enum
{
    k_network_channel_client_flags_extended_count = 7,
    _network_channel_client_low_priority_queue_bit = 6,
    k_network_channel_filler_size_bits_encoding_bits = 14,
};

/* ---------- definitions */

/* ---------- prototypes */

extern unsigned long system_milliseconds(void);
extern long simulation_profiler_channel_glue_get_machine_index(c_network_channel const * channel);
extern void simulation_profiler_recorder_set_current_machine_index(long machine_index);

/* ---------- globals */

static unsigned char g_receive_message_buffer[k_network_message_maximum_size];

/* ---------- helper macros */

#define CHANNEL_CONNECTION (*reinterpret_cast<c_network_connection *>(m_connection_storage))
#define CHANNEL_CONNECTION_CONST (*reinterpret_cast<c_network_connection const *>(m_connection_storage))
#define CHANNEL_MESSAGE_QUEUES (*reinterpret_cast<s_static_array<c_network_message_queue, k_network_channel_message_queue_count> *>(m_message_queues_storage))
#define CHANNEL_MESSAGE_QUEUES_CONST (*reinterpret_cast<s_static_array<c_network_message_queue, k_network_channel_message_queue_count> const *>(m_message_queues_storage))
#define CHANNEL_GATEKEEPER (*reinterpret_cast<c_network_channel_simulation_gatekeeper *>(m_simulation_gatekeeper_storage))
#define CHANNEL_MESSAGE_SEND_COUNTS (*reinterpret_cast<s_static_array<long, k_network_message_type_count> *>(m_message_send_counts_storage))
#define CHANNEL_MESSAGE_SEND_BYTES (*reinterpret_cast<s_static_array<long, k_network_message_type_count> *>(m_message_send_bytes_storage))

/* ---------- public code */

bool c_network_channel::valid_channel_flags(unsigned long flags)
{
    bool valid = VALID_BITS(flags, k_network_channel_flags_count);
    valid = valid && !(TEST_BIT(flags, _network_channel_flag_0_bit) && TEST_BIT(flags, _network_channel_flag_1_bit));
    return valid;
}

void c_network_channel::allocate(
    unsigned long flags,
    char const * name,
    c_network_link * link,
    c_network_channel_manager * channel_manager,
    c_network_message_gateway * gateway,
    c_network_message_handler * message_handler,
    c_network_message_type_collection const * message_types,
    s_channel_configuration const * configuration)
{
    assert_tag_debug_untracked_jul_11_2011(74, valid_channel_flags(flags));
    assert_tag_debug_untracked_jul_11_2011(75, link);
    assert_tag_debug_untracked_jul_11_2011(76, channel_manager);
    assert_tag_debug_untracked_jul_11_2011(77, gateway);
    assert_tag_debug_untracked_jul_11_2011(78, message_handler);
    assert_tag_debug_untracked_jul_11_2011(79, configuration);
    vassert_tag_debug_untracked_jul_11_2011(80, m_state==_network_channel_state_none, "m_channel_state==_network_channel_state_none");

    set_state_internal(_network_channel_state_empty);
    m_closure_reason = _network_channel_closure_reason_none;
    m_channel_flags = flags;
    m_identifier = NONE;
    m_remote_identifier = NONE;

    m_channel_manager = channel_manager;
    m_link = link;
    m_message_gateway = gateway;
    m_message_handler = message_handler;
    m_configuration = configuration;
    m_message_types = message_types;

    m_client_count = 0;
    memset(m_clients, 0, sizeof(m_clients));
    m_simulation_interface = NULL;

    csstrnzcpy(m_channel_description, name == NULL ? "unknown" : name, sizeof(m_channel_description));
    m_message_log_timestamp = network_time_get();
    CHANNEL_MESSAGE_SEND_COUNTS.set_all(0);
    CHANNEL_MESSAGE_SEND_BYTES.set_all(0);
    reset_activity_times();

    CHANNEL_CONNECTION.allocate(get_name());
    unsigned long connection_flags =
        FLAG(_network_channel_client_base_client_bit) |
        FLAG(_network_channel_client_can_lose_connection_bit) |
        FLAG(_network_channel_client_data_may_be_delayed_safely_bit);
    register_base_client(connection_flags, &CHANNEL_CONNECTION);

    for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable;
         queue_type < k_network_channel_message_queue_count;
         queue_type++)
    {
        CHANNEL_MESSAGE_QUEUES[queue_type].allocate(get_name(), message_types);
        unsigned long client_flags =
            FLAG(_network_channel_client_base_client_bit) |
            FLAG(_network_channel_client_wants_retired_events_bit) |
            FLAG(_network_channel_client_can_lose_connection_bit);
        switch (queue_type)
        {
        case _network_channel_message_queue_low_priority:
            {
                client_flags |= FLAG(_network_channel_client_low_priority_queue_bit);
                CHANNEL_MESSAGE_QUEUES[queue_type].configure(6);
                long minimum_low_priority_bits = CHANNEL_MESSAGE_QUEUES[queue_type].space_required_bits(0, 0);
                long minimum_packet_size_bits = 8 * c_network_channel_manager::get_packet_minimum_game_data_bytes();
                long allocated_bits = static_cast<long>(static_cast<float>(minimum_packet_size_bits) * m_configuration->low_priority_queue_bandwidth_fraction);
                if (allocated_bits < minimum_low_priority_bits)
                {
                    generate_event(
                        _event_critical,
                        "networking:channel: Packets are too small or fragments are too large for the low priority queue to function within the specified bandwidth fraction. (%d min, %d allocated)",
                        minimum_low_priority_bits,
                        allocated_bits);
                }
            }
            break;
        }
        register_base_client(client_flags, &CHANNEL_MESSAGE_QUEUES[queue_type]);
    }

    if (TEST_BIT(m_channel_flags, _network_channel_flag_simulation_bit))
    {
        unsigned long gatekeeper_flags = FLAG(_network_channel_client_base_client_bit);
        register_base_client(gatekeeper_flags, &CHANNEL_GATEKEEPER);
    }
}

unsigned long network_time_get(void)
{
    unsigned long result;
    if (network_time_globals.clock_paused)
    {
        result = network_time_globals.time;
    }
    else
    {
        result = network_time_get_exact();
    }
    return result;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void c_network_channel::open(c_transport_address_list const * address_list, bool send_connect_packets, long identifier)
{
    assert_tag_debug_untracked_jul_11_2011(183, allocated());
    assert_tag_debug_untracked_jul_11_2011(184, closed());
    assert_tag_debug_untracked_jul_11_2011(185, m_simulation_interface==NULL);

    m_remote_address_list.clear();
    c_transport_address_list_iterator iterator;
    transport_address remote_address;
    address_list->iterator_new(&iterator);
    while (address_list->iterator_next(&iterator, &remote_address))
    {
        assert_tag_debug_untracked_jul_11_2011(198, transport_address_valid(&remote_address));
        m_remote_address_list.add(&remote_address);
    }

    set_state_internal(_network_channel_state_connecting);
    m_send_connect_packets = send_connect_packets;
    rebuild_channel_description();

    if (identifier == NONE)
    {
        identifier = m_link->generate_channel_identifier();
    }
    m_identifier = identifier;
    m_remote_identifier = NONE;

    if (m_send_connect_packets)
    {
        m_connect_start_timestamp = network_time_get();
        m_last_connect_packet_timestamp = network_time_get();
        m_connect_packet_count = 0;
        check_to_send_connect_packet();
    }

    reset_activity_times();
    CHANNEL_CONNECTION.reset();
    for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable;
         queue_type < k_network_channel_message_queue_count;
         queue_type++)
    {
        CHANNEL_MESSAGE_QUEUES[queue_type].reset();
    }
    CHANNEL_MESSAGE_QUEUES[_network_channel_message_queue_reliable].reserve_first_fragment();

    m_channel_opened_timestamp = network_time_get();
    m_packets_sent_stats.initialize(m_configuration->statistics_period_msec);
    m_sequenced_packets_sent_stats.initialize(m_configuration->statistics_period_msec);
    m_packets_delivered_stats.initialize(m_configuration->statistics_period_msec);
    m_packets_lost_stats.initialize(m_configuration->statistics_period_msec);
    m_voice_packets_sent_stats.initialize(m_configuration->statistics_period_msec);
    m_sequenced_packets_received_stats.initialize(m_configuration->statistics_period_msec);
    m_packets_received_stats.initialize(m_configuration->statistics_period_msec);
}

void c_network_channel::establish(unsigned long remote_identifier)
{
    bool send_established = false;
    assert_tag_debug_untracked_jul_11_2011(283, allocated());
    assert_tag_debug_untracked_jul_11_2011(284, !closed());

    if (m_state == _network_channel_state_connecting)
    {
        generate_event(
            _event_message,
            "networking:channel:establish: local channel %d (%s) received initial establishment from '%s'/%d",
            m_identifier,
            get_state_string(m_state),
            m_remote_address_list.get_description(),
            m_remote_identifier);
        set_state_internal(_network_channel_state_established);
        m_established_timestamp = network_time_get();
        send_established = true;
        CHANNEL_MESSAGE_QUEUES[_network_channel_message_queue_low_priority].reset_for_channel_connection();
        CHANNEL_MESSAGE_QUEUES[_network_channel_message_queue_low_priority].force_establishment();
        vassert_tag_debug_untracked_jul_11_2011(307, m_remote_identifier==NONE, "m_remote_channel_identifier==NONE");
        m_remote_identifier = remote_identifier;
        reset_activity_times();
    }
    else
    {
        vassert_tag_debug_untracked_jul_11_2011(320, m_state==_network_channel_state_established || m_state==_network_channel_state_connected, "m_channel_state==_network_channel_state_established || m_channel_state==_network_channel_state_connected");
        vassert_tag_debug_untracked_jul_11_2011(321, m_remote_identifier==remote_identifier, "m_remote_channel_identifier==remote_channel_identifier");
        generate_event(
            _event_message,
            "networking:channel:establish: local channel %d (%s) received repeat establishment from '%s'/%d",
            m_identifier,
            get_state_string(m_state),
            m_remote_address_list.get_description(),
            m_remote_identifier);
    }

    send_connection_established(send_established);
}

bool c_network_channel::idle(void)
{
    long max_packets = k_network_channel_maximum_packets_per_idle;
    long sent_packet_count = 0;
    bool is_done = false;

    assert_tag_debug_untracked_jul_11_2011(344, allocated());
    simulation_profiler_recorder_set_current_machine_index(simulation_profiler_channel_glue_get_machine_index(this));

    if (m_state == _network_channel_state_connecting && m_send_connect_packets)
    {
        check_to_send_connect_packet();
    }
    if (m_state == _network_channel_state_established)
    {
        check_establishment_timeout();
    }
    if (connected() && network_globals.m_channel_idle_timeout_seconds != 0)
    {
        if (network_time_since(m_connected_timestamp) >= 1000 * network_globals.m_channel_idle_timeout_seconds)
        {
            close(_network_channel_closure_reason_test);
        }
    }
    if (connected() && network_globals.m_spam_reliable_queue_percentage != 0)
    {
        s_network_message_test message;
        message.m_unknown_04 = 0;
        message.m_unknown_00 = true;
        while (network_message_queue_get(_network_channel_message_queue_reliable)->get_space_available_fragments() >
               PIN(100 - network_globals.m_spam_reliable_queue_percentage, 5, 100))
        {
            send_message(_network_channel_message_queue_reliable, _network_message_type_test, sizeof(message), &message);
        }
    }

    if (established())
    {
        s_client_iterator iterator;
        iterator_begin(&iterator, FLAG(_network_channel_client_can_lose_connection_bit));
        while (iterator_next(&iterator))
        {
            prefetch_memory(iterator.current_client, 0);
            prefetch_memory(iterator.current_client, 128);
        }
        iterator_begin(&iterator, FLAG(_network_channel_client_can_lose_connection_bit));
        while (iterator_next(&iterator))
        {
            e_network_channel_closure_reason closure_reason = _network_channel_closure_reason_none;
            if (iterator.current_client->connection_lost(&closure_reason))
            {
                close(closure_reason);
                break;
            }
        }
    }

    while (!is_done && established())
    {
        bool urgent_data = false;
        bool has_delayed_data = false;
        bool any_data = false;
        unsigned long required_client_flags;
        {
        if (m_simulation_interface != NULL && m_simulation_interface->data_expected())
        {
            required_client_flags = 0;
        }
        else
        {
            required_client_flags = FLAG(_network_channel_client_base_client_bit);
        }
        s_client_iterator iterator;
        iterator_begin(&iterator, required_client_flags);
        while (iterator_next(&iterator))
        {
            bool client_has_data = false;
            if (iterator.current_client->has_data_to_transmit(&client_has_data))
            {
                if (TEST_BIT(iterator.current_client_flags, _network_channel_client_data_may_be_delayed_safely_bit))
                {
                    has_delayed_data = true;
                }
                else
                {
                    urgent_data = true;
                }
                if (client_has_data)
                {
                    any_data = true;
                }
            }
        }
        }

        bool packet_sequenced;
        long game_data_size;
        long voice_data_size;
        bool got_voice;
        unsigned char voice_data[k_network_link_maximum_voice_data_size];
        bool should_send_packet = m_channel_manager->channel_should_send_packet(
                this,
                urgent_data,
                has_delayed_data,
                any_data,
                &packet_sequenced,
                &got_voice,
                &game_data_size,
                &voice_data_size,
                sizeof(voice_data),
                voice_data);
        if (should_send_packet)
        {
            unsigned char game_data[k_network_link_maximum_game_data_size];
            c_bitstream packet(game_data, sizeof(game_data));
            sent_packet_count++;
            if (sent_packet_count >= k_network_channel_maximum_packets_per_idle)
            {
                is_done = true;
            }
            assert_tag_debug_untracked_jul_11_2011(494, game_data_size>0 && game_data_size<=k_network_link_maximum_game_data_size);
            assert_tag_debug_untracked_jul_11_2011(495, voice_data_size>=0 && voice_data_size<=k_network_link_maximum_voice_data_size);
            packet.set_data(game_data, game_data_size);
            long packet_size_out;
            long packet_voice_bytes;
            long total_bits;
            send_packet(
                &packet,
                packet_sequenced,
                got_voice,
                voice_data_size,
                voice_data_size > 0 ? voice_data : NULL,
                &packet_voice_bytes,
                &total_bits,
                &packet_size_out);
            update_activity(_network_channel_activity_0);
            if (packet_sequenced)
            {
                update_activity(_network_channel_activity_1);
            }
            if (voice_data_size > 0)
            {
                update_activity(_network_channel_activity_2);
            }
            if (packet_voice_bytes > 0)
            {
                m_packets_sent_stats.add_event(packet_voice_bytes);
                if (packet_sequenced)
                {
                    m_sequenced_packets_sent_stats.add_event(total_bits);
                }
                if (voice_data_size > 0)
                {
                    m_voice_packets_sent_stats.add_event(packet_size_out);
                }
            }
        }
        else
        {
            is_done = true;
        }
    }

    if (established())
    {
        update_packet_delivery();
    }

    if (m_destination_unreachable)
    {
        if (!closed())
        {
            generate_event(_event_status, "networking:channel: '%s' destination unreachable", get_name());
            close(_network_channel_closure_reason_destination_unreachable);
        }
        m_destination_unreachable = false;
    }

    simulation_profiler_recorder_set_current_machine_index(NONE);
    return sent_packet_count > 0;
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

void simulation_profiler_recorder_set_current_machine_index(long machine_index)
{
}

void c_network_channel::close(e_network_channel_closure_reason closure_reason)
{
    vassert_tag_debug_untracked_jul_11_2011(562, closure_reason>_network_channel_closure_reason_none && closure_reason<k_network_channel_closure_reason_count, "closure_reason>_network_channel_reason_none && closure_reason<k_network_channel_reason_count");
    assert_tag_debug_untracked_jul_11_2011(563, allocated());
    assert_tag_debug_untracked_jul_11_2011(564, !closed());

    generate_event(
        _event_message,
        "networking:channel: '%s' closing for reason %d/%s (local %d) to '%s'/%d: time %.3fs totals: tx[seq] %I64d/%I64db[%I64d/%I64db] rx[seq] %I64d/%I64db[%I64d/%I64db] del/lost %I64d/%I64db vox %I64d/%I64db recent[%.0fs] tx[seq] %.1f/%.1fkb[%.1f/%.1fkb] rx[seq] %.1f/%.1fkb[%.1f/%.1fkb])",
        get_name(),
        closure_reason,
        get_closure_reason_string(closure_reason),
        m_identifier,
        m_remote_address_list.get_description(),
        m_remote_identifier,
        static_cast<float>(network_time_since(m_channel_opened_timestamp)) / 1000.0f,
        m_packets_sent_stats.total_events(),
        m_packets_sent_stats.total_values(),
        m_sequenced_packets_sent_stats.total_events(),
        m_sequenced_packets_sent_stats.total_values(),
        m_sequenced_packets_received_stats.total_events(),
        m_sequenced_packets_received_stats.total_values(),
        m_packets_received_stats.total_events(),
        m_packets_received_stats.total_values(),
        m_packets_delivered_stats.total_events(),
        m_packets_lost_stats.total_events(),
        m_voice_packets_sent_stats.total_events(),
        m_voice_packets_sent_stats.total_values(),
        static_cast<float>(m_configuration->statistics_period_msec) / 1000.0f,
        m_packets_sent_stats.average_events_per_second(),
        m_packets_sent_stats.average_values_per_second() * 8.0f / 1024.0f,
        m_sequenced_packets_sent_stats.average_events_per_second(),
        m_sequenced_packets_sent_stats.average_values_per_second() * 8.0f / 1024.0f,
        m_sequenced_packets_received_stats.average_events_per_second(),
        m_sequenced_packets_received_stats.average_values_per_second() * 8.0f / 1024.0f,
        m_packets_received_stats.average_events_per_second(),
        m_packets_received_stats.average_values_per_second() * 8.0f / 1024.0f);

    m_channel_manager->output_channel_state(this);

    for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable;
         queue_type < k_network_channel_message_queue_count;
         queue_type++)
    {
        if (CHANNEL_MESSAGE_QUEUES[queue_type].has_outgoing_messages())
        {
            generate_event(_event_message, "networking:channel: '%s' queue %d closing with outgoing messages, summary follows", get_name(), queue_type);
            CHANNEL_MESSAGE_QUEUES[queue_type].generate_outgoing_message_summary();
        }
    }

    if (connected())
    {
        switch (closure_reason)
        {
        case _network_channel_closure_reason_6:
            break;
        default:
            {
                s_network_message_connect_closed message;
                message.m_unknown_04 = get_identifier();
                message.identifier = get_remote_identifier();
                message.reason = closure_reason;
                transport_address address;
                if (m_remote_address_list.get_first(&address))
                {
                    m_message_gateway->send_message_directed(&address, _network_message_type_connect_closed, sizeof(message), &message);
                }
                else
                {
                    generate_event(_event_warning, "networking:channel: can't send channel closure message, no addresses available");
                }
            }
            break;
        }
    }

    if (m_simulation_interface != NULL)
    {
        m_simulation_interface->notify_closed();
    }
    assert_tag_debug_untracked_jul_11_2011(665, m_simulation_interface==NULL);

    set_state_internal(_network_channel_state_closed);
    m_closure_reason = closure_reason;
    m_identifier = NONE;
    m_remote_identifier = NONE;
}

void c_network_channel::deallocate(void)
{
    if (!closed())
    {
        close(_network_channel_closure_reason_channel_deleted);
    }
    assert_tag_debug_untracked_jul_11_2011(686, m_simulation_interface==NULL);

    for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable;
         queue_type < k_network_channel_message_queue_count;
         queue_type++)
    {
        if (CHANNEL_MESSAGE_QUEUES[queue_type].allocated())
        {
            CHANNEL_MESSAGE_QUEUES[queue_type].deallocate();
        }
    }

    if (CHANNEL_CONNECTION.allocated())
    {
        CHANNEL_CONNECTION.deallocate();
    }

    set_state_internal(_network_channel_state_none);
}

void c_network_channel::attach_simulation(c_network_channel_simulation_interface * simulation_interface)
{
    assert_tag_debug_untracked_jul_11_2011(715, simulation_interface);
    assert_tag_debug_untracked_jul_11_2011(716, m_simulation_interface==NULL);
    assert_tag_debug_untracked_jul_11_2011(717, !closed());
    m_simulation_interface = simulation_interface;
}

void c_network_channel::detach_simulation(c_network_channel_simulation_interface * simulation_interface)
{
    assert_tag_debug_untracked_jul_11_2011(728, simulation_interface);
    assert_tag_debug_untracked_jul_11_2011(729, m_simulation_interface==simulation_interface);
    assert_tag_debug_untracked_jul_11_2011(730, !closed());
    m_simulation_interface = NULL;
}

bool c_network_channel::receive_packet(c_bitstream * packet, long size_on_wire, unsigned long reception_time, bool out_of_order)
{
    e_network_read_result read_result = _network_read_result_ok;
    c_network_channel_client * problem_client = NULL;
    bool packet_received = false;
    s_received_packet_info packet_info;
    memset(&packet_info, 0, sizeof(packet_info));
    packet_info.timestamp = reception_time;
    packet_info.sequence_number = NONE;

    simulation_profiler_recorder_set_current_machine_index(simulation_profiler_channel_glue_get_machine_index(this));
    assert_tag_debug_untracked_jul_11_2011(755, packet);
    assert_tag_debug_untracked_jul_11_2011(756, !closed());

    if (!out_of_order)
    {
        packet->begin_reading();
    }

    unsigned long client_required_flags;
    if (m_simulation_interface != NULL && m_simulation_interface->data_expected())
    {
        client_required_flags = 0;
        CHANNEL_GATEKEEPER.set_read_simulation_data_expected(true);
    }
    else
    {
        client_required_flags = FLAG(_network_channel_client_base_client_bit);
        CHANNEL_GATEKEEPER.set_read_simulation_data_expected(false);
    }

    packet->push_structure("channel", NONE, 0);
    {
    s_client_iterator iterator;
    iterator_begin(&iterator, client_required_flags);
    while (iterator_next(&iterator))
    {
        read_result = iterator.current_client->read_from_packet(&packet_info, packet);
        if (read_result != _network_read_result_ok)
        {
            problem_client = iterator.current_client;
            break;
        }
    }
    }

    if (read_result == _network_read_result_ok)
    {
        bool filler_exists = packet->read_bool("filler-exists");
        if (filler_exists)
        {
            long filler_size_bits = packet->read_integer("filler-size-bits", k_network_channel_filler_size_bits_encoding_bits);
            if (filler_size_bits > 0 && filler_size_bits <= k_network_channel_filler_size_maximum_bits)
            {
                unsigned char filler_buffer[k_network_channel_filler_size_maximum_bytes];
                packet->read_raw_data("filler", filler_buffer, filler_size_bits);
                if (!packet->error_occurred())
                {
                }
                else
                {
                    generate_event(_event_warning, "networking:channel: '%s' error reading trailing filler (%d bits)", get_name(), filler_size_bits);
                    read_result = _network_read_result_corrupt;
                }
            }
            else
            {
                generate_event(_event_warning, "networking:channel: '%s' filler size %d out of range (0, %d]", get_name(), filler_size_bits, k_network_channel_filler_size_maximum_bits);
                read_result = _network_read_result_corrupt;
            }
        }
    }

    if (read_result == _network_read_result_ok)
    {
        packet->pop_structure("channel", NONE);
    }
    if (packet->error_occurred())
    {
        read_result = _network_read_result_corrupt;
    }

    switch (read_result)
    {
    case _network_read_result_corrupt:
        if (out_of_order)
        {
            generate_event(_event_critical, "networking:channel: '%s' %s consistency-check failed to decode an outgoing packet!", get_name(), problem_client != NULL ? problem_client->get_client_name() : "bitstream");
        }
        else
        {
            generate_event(_event_warning, "networking:channel: '%s' %s failed to parse an incoming channel packet", get_name(), problem_client != NULL ? problem_client->get_client_name() : "bitstream");
        }
        break;
    case _network_read_result_discarded:
        assert_tag_debug_untracked_jul_11_2011(866, problem_client!=NULL);
        if (out_of_order)
        {
            generate_event(_event_critical, "networking:channel: '%s' %s consistency-check told us to discard an outgoing packet!", get_name(), problem_client->get_client_name());
        }
        else
        {
            generate_event(_event_warning, "networking:channel: '%s' %s discarding an incoming channel packet", get_name(), problem_client->get_client_name());
        }
        break;
    case _network_read_result_premature_end:
        if (out_of_order)
        {
            generate_event(_event_critical, "networking:channel:receive_packet: '%s' consistency check prematurely aborted checking a packet!", get_name());
        }
        if (problem_client == &CHANNEL_GATEKEEPER)
        {
            generate_event(
                _event_verbose,
                "networking:channel: '%s' gatekeeper (%s) prematurely stopped reading an incoming channel packet",
                get_name(),
                m_simulation_interface == NULL ? "non-sim" : (m_simulation_interface->data_expected() ? "sim-data" : (m_simulation_interface->established() ? "sim-nodata-est" : "sim-nodata-unest")));
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(913, problem_client!=NULL);
            generate_event(_event_warning, "networking:channel: '%s' %s prematurely stopped reading an incoming channel packet", get_name(), problem_client->get_client_name());
        }
        packet->discard_remaining_data();
    case _network_read_result_ok:
        packet->finish_reading();
        packet_received = true;
        if (!out_of_order)
        {
            update_activity(_network_channel_activity_3);
            update_packet_delivery();
            CHANNEL_CONNECTION.notify_packet_received(&packet_info);
            e_network_message_type message_type;
            long message_size;
            for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable;
                 queue_type < k_network_channel_message_queue_count;
                 queue_type++)
            {
                while (CHANNEL_MESSAGE_QUEUES[queue_type].retrieve_message(
                    &message_type,
                    &message_size,
                    k_network_message_maximum_size,
                    g_receive_message_buffer))
                {
                    if (!established() && message_type != _network_message_type_connect_establish)
                    {
                        generate_event(_event_message, "networking:channel: message type %d dropped because the channel was not established", message_type);
                    }
                    else
                    {
                        if (m_state == _network_channel_state_established && message_type != _network_message_type_connect_establish)
                        {
                            complete_establishment();
                        }
                        m_message_handler->handle_channel_message(this, reception_time, message_type, message_size, g_receive_message_buffer);
                    }
                }
            }
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(987, "unreachable");
        break;
    }

    if (!closed())
    {
        if (!out_of_order)
        {
            m_sequenced_packets_received_stats.add_event(size_on_wire);
            if (packet_info.sequence_number != NONE)
            {
                long data_length;
                packet->get_data(&data_length);
                m_packets_received_stats.add_event(data_length);
            }
        }
        if (!out_of_order)
        {
            m_channel_manager->notify_channel_packet_received(this, size_on_wire);
        }
    }

    simulation_profiler_recorder_set_current_machine_index(NONE);
    return packet_received;
}

void c_network_channel_simulation_gatekeeper::set_read_simulation_data_expected(bool expected)
{
    m_read_simulation_data_expected = expected;
}

void c_network_channel::send_packet(
    c_bitstream * packet,
    bool sequenced,
    bool filler_allowed,
    long voice_data_size,
    void const * voice_data,
    long * out_packet_size,
    long * out_voice_data_size,
    long * out_total_bits)
{
    long outgoing_sequence_number = NONE;
    bool should_send = true;
    bool has_payload = false;
    long packet_size_bytes = 0;
    long sent_size = 0;
    long voice_size_bytes = 0;
    long packet_data_bits = 0;
    long used_bits = 0;
    long trailing_filler_bits = 0;

    assert_tag_debug_untracked_jul_11_2011(1040, packet);
    assert_tag_debug_untracked_jul_11_2011(1041, established());

    if (sequenced)
    {
        outgoing_sequence_number = CHANNEL_CONNECTION.generate_sequence_number(network_time_get());
        should_send = (outgoing_sequence_number != NONE);
    }

    if (should_send)
    {
        long total_required_bits = 0;
        packet->begin_writing(8);
        packet->push_structure("channel", NONE, 0);
        long initial_space_bits = packet->get_space_left_in_bits();
        unsigned long required_flags;
        if (m_simulation_interface != NULL && m_simulation_interface->data_expected())
        {
            required_flags = 0;
            CHANNEL_GATEKEEPER.set_write_simulation_data_available(true);
        }
        else
        {
            required_flags = FLAG(_network_channel_client_base_client_bit);
            CHANNEL_GATEKEEPER.set_write_simulation_data_available(false);
        }

        s_client_iterator iterator;
        iterator_begin(&iterator, required_flags);
        long space_required_bits_per_client[k_network_channel_maximum_clients];
        memset(space_required_bits_per_client, 0, sizeof(space_required_bits_per_client));
        while (iterator_next(&iterator))
        {
            long client_required = iterator.current_client->space_required_bits(initial_space_bits, initial_space_bits - total_required_bits);
            assert_tag_debug_untracked_jul_11_2011(1089, iterator.client_index>=0 && iterator.client_index<k_network_channel_maximum_clients);
            assert_tag_debug_untracked_jul_11_2011(1090, space_required_bits_per_client[iterator.client_index]==0);
            space_required_bits_per_client[iterator.client_index] = client_required;
            total_required_bits += client_required;
        }
        total_required_bits += 1;
        if (total_required_bits > initial_space_bits)
        {
            generate_event(_event_error, "networking:channel: [%s] send_packet: packet is too small [%d bits] to contain minimum client size [%d bits]!", initial_space_bits, total_required_bits);
            should_send = false;
        }

        if (should_send)
        {
            iterator_begin(&iterator, required_flags);
            while (iterator_next(&iterator))
            {
                long space_remaining_bits = packet->get_space_left_in_bits();
                assert_tag_debug_untracked_jul_11_2011(1120, iterator.client_index>=0 && iterator.client_index<k_network_channel_maximum_clients);
                long client_space_required_bits = space_required_bits_per_client[iterator.client_index];
                assert_tag_debug_untracked_jul_11_2011(1124, space_remaining_bits >= client_space_required_bits);
                total_required_bits -= client_space_required_bits;
                vassert_tag_debug_untracked_jul_11_2011(1128, total_required_bits>=0, "must_leave_space_bits_total>=0");
                long must_leave_space_bits = total_required_bits;
                if (m_simulation_interface != NULL && m_simulation_interface->data_expected())
                {
                    if (!TEST_BIT(iterator.client_designator, 31))
                    {
                        long sim_reserved = static_cast<long>(static_cast<float>(initial_space_bits) * m_configuration->simulation_reserved_space_fraction);
                        must_leave_space_bits = MAX(must_leave_space_bits, sim_reserved);
                        if (TEST_BIT(iterator.current_client_flags, _network_channel_client_low_priority_queue_bit))
                        {
                            float low_priority_fraction = m_configuration->low_priority_queue_bandwidth_fraction;
                            long reserved_bits = static_cast<long>(
                                (static_cast<float>(client_space_required_bits) > (static_cast<float>(initial_space_bits) * low_priority_fraction))
                                    ? static_cast<float>(client_space_required_bits)
                                    : (static_cast<float>(initial_space_bits) * low_priority_fraction));
                            must_leave_space_bits = MAX(space_remaining_bits - reserved_bits, total_required_bits);
                        }
                    }
                }
                must_leave_space_bits = (must_leave_space_bits > (space_remaining_bits - client_space_required_bits))
                    ? (space_remaining_bits - client_space_required_bits)
                    : must_leave_space_bits;
                if (iterator.current_client->write_to_packet(outgoing_sequence_number, packet, client_space_required_bits, must_leave_space_bits))
                {
                    has_payload = true;
                }
                if (packet->get_space_left_in_bits() < must_leave_space_bits)
                {
                    long written_bits = space_remaining_bits - packet->get_space_left_in_bits();
                    generate_event(
                        _event_critical,
                        "networking:channel:send_packet: client '%s' overflowed by writing %d bits (min-request %d, left %d < %d)",
                        iterator.current_client->get_client_name(),
                        written_bits,
                        client_space_required_bits,
                        packet->get_space_left_in_bits(),
                        total_required_bits);
                    should_send = false;
                    break;
                }
            }
        }

        if (should_send)
        {
            packet_data_bits = packet->get_space_used_in_bits();
            used_bits = packet_data_bits + 1;
            assert_tag_debug_untracked_jul_11_2011(1205, packet->get_space_left_in_bits()>=1);
            long filler_size_bits;
            if (filler_allowed && packet->get_space_left_in_bits() > 15)
            {
                filler_size_bits = packet->get_space_left_in_bits() - 15;
                long filler_size_bytes = (filler_size_bits + 8 - 1) / 8;
                trailing_filler_bits = packet->get_space_left_in_bits() - 1;
                assert_tag_debug_untracked_jul_11_2011(1217, filler_size_bits>0);
                assert_tag_debug_untracked_jul_11_2011(1218, filler_size_bytes>0 && filler_size_bytes<=k_network_channel_filler_size_maximum_bytes);
                packet->write_bool("filler-exists", true);
                packet->write_integer("filler-size-bits", filler_size_bits, k_network_channel_filler_size_bits_encoding_bits);
                unsigned char filler_buffer[k_network_channel_filler_size_maximum_bytes];
                memset(filler_buffer, 0, filler_size_bytes);
                packet->write_raw_data("filler", filler_buffer, filler_size_bits);
                assert_tag_debug_untracked_jul_11_2011(1226, packet->get_space_left_in_bits()==0);
            }
            else
            {
                packet->write_bool("filler-exists", false);
            }
            assert_tag_debug_untracked_jul_11_2011(1233, !packet->overflowed());
        }
    }

    if (should_send)
    {
        packet->pop_structure("channel", NONE);
        packet->finish_writing(NULL);
        if (packet->begin_consistency_check())
        {
            receive_packet(packet, 0, 0, true);
        }
        if (outgoing_sequence_number != NONE)
        {
            CHANNEL_CONNECTION.notify_packet_about_to_be_sent(outgoing_sequence_number);
        }
        assert_tag_debug_untracked_jul_11_2011(1255, established());
        transport_address remote_address;
        if (m_remote_address_list.get_first(&remote_address))
        {
            m_link->send_channel(packet, voice_data_size, static_cast<unsigned char const *>(voice_data), &remote_address, &packet_size_bytes);
        }
        else
        {
            halt_tag_debug_untracked_jul_11_2011(1266, "no remote addresses available?");
        }
        if (packet_size_bytes > 0)
        {
            packet->get_data(&sent_size);
            voice_size_bytes = voice_data_size;
        }
        if (network_globals.m_dump_bitstream_structures &&
            (g_network_status_filter_name[0] == '\0' || csstristr(get_name(), g_network_status_filter_name) != NULL))
        {
            packet->dump_structure();
        }
        if (outgoing_sequence_number != NONE)
        {
            CHANNEL_CONNECTION.notify_packet_sent(outgoing_sequence_number, packet_size_bytes);
        }
        m_channel_manager->notify_channel_packet_sent(this, outgoing_sequence_number, packet_size_bytes, has_payload, used_bits, trailing_filler_bits, voice_data_size * 8);
    }

    if (out_packet_size != NULL)
    {
        *out_packet_size = packet_size_bytes;
    }
    if (out_voice_data_size != NULL)
    {
        *out_voice_data_size = sent_size;
    }
    if (out_total_bits != NULL)
    {
        *out_total_bits = voice_size_bytes;
    }
}

void c_network_channel_simulation_gatekeeper::set_write_simulation_data_available(bool available)
{
    m_write_simulation_data_available = available;
}

void c_network_channel::generate_outgoing_message_summary(void) const
{
    for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable;
         queue_type < k_network_channel_message_queue_count;
         queue_type++)
    {
        generate_event(_event_message, "networking:messages:channel: generating summary for queue %d", queue_type);
        CHANNEL_MESSAGE_QUEUES_CONST[queue_type].generate_outgoing_message_summary();
    }
}

void c_network_channel::reset_message_queues(void)
{
    generate_event(_event_message, "networking:messages:channel: force resetting all message queues");
    for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable;
         queue_type < k_network_channel_message_queue_count;
         queue_type++)
    {
        CHANNEL_MESSAGE_QUEUES[queue_type].reset();
    }
}

void c_network_channel::send_message(
    e_network_channel_message_queue queue_type,
    e_network_message_type message_type,
    long data_length,
    void const * data)
{
    simulation_profiler_recorder_set_current_machine_index(simulation_profiler_channel_glue_get_machine_index(this));
    if (queue_type == _network_channel_message_queue_reliable &&
        m_simulation_interface != NULL &&
        m_simulation_interface->data_expected() &&
        m_simulation_interface->using_distributed_replication_model() &&
        m_simulation_interface->is_authority())
    {
        float const interval_seconds = 60.0f;
        CHANNEL_MESSAGE_SEND_COUNTS[message_type]++;
        CHANNEL_MESSAGE_SEND_BYTES[message_type] += data_length;
        if (static_cast<float>(network_time_since(m_message_log_timestamp)) >= interval_seconds * 1000.0f)
        {
            for (long i = 0; i < k_network_message_type_count; i++)
            {
                if (CHANNEL_MESSAGE_SEND_COUNTS[i] > 0)
                {
                    generate_event(
                        _event_message,
                        "networking:channel: Sent %d messages (totaling %d bytes) of type %s (%d)via primary queue w/ simulation data expected (over the last %f seconds).",
                        CHANNEL_MESSAGE_SEND_COUNTS[i],
                        CHANNEL_MESSAGE_SEND_BYTES[i],
                        m_message_types->get_message_type_name(static_cast<e_network_message_type>(i)),
                        i,
                        interval_seconds);
                }
            }
            CHANNEL_MESSAGE_SEND_COUNTS.set_all(0);
            CHANNEL_MESSAGE_SEND_BYTES.set_all(0);
            m_message_log_timestamp = network_time_get();
        }
    }
    CHANNEL_MESSAGE_QUEUES[queue_type].send_message(message_type, data_length, data, 0);
}

void c_network_channel::set_message_queue_fragment_send_count(long send_count)
{
    for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable;
         queue_type < k_network_channel_message_queue_count;
         queue_type++)
    {
        CHANNEL_MESSAGE_QUEUES[queue_type].set_fragment_send_count(send_count);
    }
}

bool c_network_channel::message_queues_have_delayed_fragments(void)
{
    bool has_delayed = false;
    for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable;
         queue_type < k_network_channel_message_queue_count;
         queue_type++)
    {
        s_network_message_queue_status status;
        CHANNEL_MESSAGE_QUEUES[queue_type].get_connection_status(&status);
        if (status.outgoing_fragments_in_flight > 0)
        {
            has_delayed = true;
        }
    }
    return has_delayed;
}

void c_network_channel::notify_destination_unreachable(void)
{
    if (!closed())
    {
        m_destination_unreachable = true;
    }
}

void c_network_channel::reset_activity_times(void)
{
    for (long i = 0; i < k_network_channel_activity_count; i++)
    {
        update_activity(static_cast<e_network_channel_activity>(i));
    }
}

void c_network_channel::update_activity(e_network_channel_activity activity_type)
{
    assert_tag_debug_untracked_jul_11_2011(1469, activity_type>=0 && activity_type<k_network_channel_activity_count);
    m_activity_times[activity_type] = network_time_get();
}

unsigned long c_network_channel::last_activity_time(e_network_channel_activity activity_type) const
{
    unsigned long result = 0;
    assert_tag_debug_untracked_jul_11_2011(1482, activity_type>=0 && activity_type<k_network_channel_activity_count);
    if (!closed())
    {
        result = m_activity_times[activity_type];
    }
    return result;
}

void c_network_channel::get_channel_stats(long * packets_sent, long * packets_received) const
{
    assert_tag_debug_untracked_jul_11_2011(1495, packets_sent);
    assert_tag_debug_untracked_jul_11_2011(1496, packets_received);
    *packets_sent = 0;
    *packets_received = 0;
    if (!closed())
    {
        *packets_sent = static_cast<long>(m_packets_sent_stats.total_events());
        *packets_received = static_cast<long>(m_sequenced_packets_received_stats.total_events());
    }
}

void c_network_channel::update_packet_delivery(void)
{
    assert_tag_debug_untracked_jul_11_2011(1518, !closed());
    CHANNEL_CONNECTION.update_packet_events();
    long sequence_number;
    long round_trip_msec;
    bool unknown;
    while (true)
    {
        long size_bytes;
        e_network_packet_event event_type = CHANNEL_CONNECTION.get_packet_event(&sequence_number, &size_bytes, &round_trip_msec, &unknown);
        if (event_type == _network_packet_event_none)
        {
            break;
        }
        assert_tag_debug_untracked_jul_11_2011(1541, sequence_number!=NONE);
        assert_tag_debug_untracked_jul_11_2011(1542, round_trip_msec>=0 || round_trip_msec == NONE);
        if (event_type == _network_packet_event_6 || true || event_type == _network_packet_event_1 || event_type == _network_packet_event_2)
        {
            update_activity(_network_channel_activity_4);
            if (m_state == _network_channel_state_established)
            {
                complete_establishment();
            }
        }
        m_channel_manager->handle_packet_event(this, event_type, sequence_number, size_bytes, round_trip_msec, unknown);

        if (event_type == _network_packet_event_6 || event_type == _network_packet_event_8)
        {
            bool acknowledged_after_lost = (event_type == _network_packet_event_8);
            s_client_iterator iterator;
            iterator_begin(&iterator, FLAG(_network_channel_client_wants_acknowledgement_events_bit));
            while (iterator_next(&iterator))
            {
                iterator.current_client->notify_packet_acknowledged(sequence_number, acknowledged_after_lost);
            }
        }
        if (event_type == _network_packet_event_1 ||
            event_type == _network_packet_event_2 ||
            event_type == _network_packet_event_3 ||
            event_type == _network_packet_event_4 ||
            event_type == _network_packet_event_5)
        {
            bool lost = (event_type == _network_packet_event_5);
            bool delivered = !lost;
            bool event_flag = (event_type == _network_packet_event_2 || event_type == _network_packet_event_4);
            generate_event(_event_verbose, "networking:channel: notification packet %d event %d", sequence_number, event_type);
            s_client_iterator iterator;
            iterator_begin(&iterator, FLAG(_network_channel_client_wants_retired_events_bit));
            while (iterator_next(&iterator))
            {
                iterator.current_client->notify_packet_retired(sequence_number, delivered, event_flag);
            }
            if (delivered)
            {
                m_packets_delivered_stats.add_event(1);
            }
            else
            {
                m_packets_lost_stats.add_event(1);
            }
        }
    }
}

long c_network_channel::get_connection_window_size_bytes(void) const
{
    long result = 0;
    if (connected())
    {
        result = CHANNEL_CONNECTION_CONST.get_window_size_bytes();
    }
    return result;
}

long c_network_channel::get_connection_window_size_packets(void) const
{
    long result = 0;
    if (connected())
    {
        result = CHANNEL_CONNECTION_CONST.get_window_size_packets();
    }
    return result;
}

long c_network_channel::get_connection_safe_sequence_range(void) const
{
    long result = 0;
    if (connected())
    {
        result = CHANNEL_CONNECTION_CONST.get_safe_sequence_range();
    }
    return result;
}

long c_network_channel::get_connection_safe_sequence_range_remaining(void) const
{
    long result = 0;
    if (connected())
    {
        result = CHANNEL_CONNECTION_CONST.get_safe_sequence_range_remaining();
    }
    return result;
}

long c_network_channel::get_message_space_available(e_network_channel_message_queue queue_type) const
{
    long result = 0;
    if (connected())
    {
        result = CHANNEL_MESSAGE_QUEUES_CONST[queue_type].get_space_available_bytes();
    }
    return result;
}

long c_network_channel::get_message_space_maximum_size_bytes(e_network_channel_message_queue queue_type) const
{
    return CHANNEL_MESSAGE_QUEUES_CONST[queue_type].get_message_space_maximum_size_bytes();
}

void c_network_channel::set_message_send_logging_enabled(e_network_channel_message_queue queue_type, bool enabled)
{
    CHANNEL_MESSAGE_QUEUES[queue_type].set_send_logging_enabled(enabled);
}

char const * c_network_channel::get_state_string(e_network_channel_state state)
{
    char const * result = "<unknown>";
    switch (state)
    {
    case _network_channel_state_none:
        result = "none";
        break;
    case _network_channel_state_empty:
        result = "empty";
        break;
    case _network_channel_state_closed:
        result = "closed";
        break;
    case _network_channel_state_connecting:
        result = "connecting";
        break;
    case _network_channel_state_established:
        result = "established";
        break;
    case _network_channel_state_connected:
        result = "connected";
        break;
    }
    return result;
}

char const * c_network_channel::get_closure_reason_string(e_network_channel_closure_reason reason)
{
    char const * result = "<unknown>";
    switch (reason)
    {
    case _network_channel_closure_reason_none:
        result = "no-reason-given";
        break;
    case _network_channel_closure_reason_link_destroyed:
        result = "link-destroyed";
        break;
    case _network_channel_closure_reason_link_refused_listen:
        result = "link-refused-listen";
        break;
    case _network_channel_closure_reason_channel_deleted:
        result = "channel-deleted";
        break;
    case _network_channel_closure_reason_connect_timeout:
        result = "connect-timeout";
        break;
    case _network_channel_closure_reason_5:
        result = "connect-refused";
        break;
    case _network_channel_closure_reason_6:
        result = "connect-reinitiate";
        break;
    case _network_channel_closure_reason_establish_timeout:
        result = "establish-timeout";
        break;
    case _network_channel_closure_reason_address_change:
        result = "address-change";
        break;
    case _network_channel_closure_reason_destination_unreachable:
        result = "destination-unreachable";
        break;
    case _network_channel_closure_reason_10:
        result = "remote-closure";
        break;
    case _network_channel_closure_reason_connection_overflow:
        result = "connection-overflow";
        break;
    case _network_channel_closure_reason_message_overflow:
        result = "message-overflow";
        break;
    case _network_channel_closure_reason_security_lost:
        result = "security-lost";
        break;
    case _network_channel_closure_reason_channel_manager_released:
        result = "channel-manager-released";
        break;
    case _network_channel_closure_reason_channel_manager_refused:
        result = "channel-manager-refused";
        break;
    case _network_channel_closure_reason_channel_manager_timeout:
        result = "channel-manager-timeout";
        break;
    case _network_channel_closure_reason_channel_manager_reset:
        result = "channel-manager-reset";
        break;
    case _network_channel_closure_reason_channel_manager_reset_security:
        result = "channel-manager-reset-security";
        break;
    case _network_channel_closure_reason_test:
        result = "test";
        break;
    }
    return result;
}

char const * c_network_channel::get_name(void) const
{
    return m_channel_description;
}

char const * c_network_channel::get_short_name(void) const
{
    return m_channel_short_name;
}

void c_network_channel::set_remote_host_name(char const * remote_host_name)
{
    assert_tag_debug_untracked_jul_11_2011(1848, remote_host_name);
    if (strcmp(remote_host_name, m_channel_short_name) != 0)
    {
        generate_event(_event_verbose, "networking:channel: remote machine name changed from '%s' to '%s'", m_channel_short_name, remote_host_name);
        csstrnzcpy(m_channel_short_name, remote_host_name, sizeof(m_channel_short_name));
        rebuild_channel_description();
    }
}

void c_network_channel::rebuild_channel_description(void)
{
    unsigned long short_name_length = strlen(m_channel_short_name);
    strncpy(m_channel_description, m_channel_short_name, short_name_length);
    m_channel_description[short_name_length] = '-';
    short_name_length++;

    c_transport_address_list_iterator remote_address_list_iterator;
    transport_address remote_address;
    s_transport_secure_identifier secure_identifier;
    s_transport_secure_address secure_address;
    m_remote_address_list.iterator_new(&remote_address_list_iterator);
    while (m_remote_address_list.iterator_next(&remote_address_list_iterator, &remote_address))
    {
        if (transport_secure_identifier_retrieve(&remote_address, _transport_platform_unknown, &secure_identifier, &secure_address))
        {
            transport_secure_address_to_string(&secure_address, m_channel_description + short_name_length, sizeof(m_channel_description) - short_name_length, false, false);
            char const * identifier_string = transport_secure_identifier_get_string(&secure_identifier);
            csnzappendf(m_channel_description, sizeof(m_channel_description), "-%s", identifier_string);
        }
        else
        {
            if (transport_address_valid(&remote_address))
            {
                transport_address_to_string(&remote_address, NULL, m_channel_description + short_name_length, static_cast<short>(sizeof(m_channel_description) - short_name_length), false, false);
            }
            else
            {
                strncpy(m_channel_description + short_name_length, "invalid", sizeof(m_channel_description) - short_name_length);
            }
            csnzappendf(m_channel_description, sizeof(m_channel_description), "-insecure");
        }
    }
    assert_tag_debug_untracked_jul_11_2011(1904, strlen(m_channel_description) < k_network_channel_name_size);
}

void c_network_channel::check_to_send_connect_packet(void)
{
    vassert_tag_debug_untracked_jul_11_2011(1916, m_state==_network_channel_state_connecting && m_send_connect_packets, "m_channel_state==_network_channel_state_connecting && m_send_connect_packets");
    if (network_time_since(m_connect_start_timestamp) >= m_configuration->connect_timeout_msec)
    {
        close(_network_channel_closure_reason_connect_timeout);
    }
    else if (network_time_since(m_last_connect_packet_timestamp) >= 0 && m_connect_packet_count < m_configuration->connect_packet_max_count)
    {
        generate_event(_event_verbose, "networking:channel: '%s' sending connect request", get_name());
        s_network_message_connect_request message;
        message.flags = m_channel_flags;
        message.identifier = m_identifier;
        {
            transport_address address;
            if (m_remote_address_list.get_first(&address))
            {
                m_message_gateway->send_message_directed(&address, _network_message_type_connect_request, sizeof(message), &message);
            }
            else
            {
                halt_tag_debug_untracked_jul_11_2011(1943, "no remote addresses available?");
            }
        }
        m_last_connect_packet_timestamp = network_time_get() + m_configuration->connect_packet_interval_msec;
    }
}

void c_network_channel::send_connection_established(bool initial)
{
    vassert_tag_debug_untracked_jul_11_2011(1960, m_state==_network_channel_state_established || m_state==_network_channel_state_connected, "m_channel_state==_network_channel_state_established || m_channel_state==_network_channel_state_connected");
    s_network_message_connect_establish message;
    message.remote_identifier = m_identifier;
    message.identifier = m_remote_identifier;
    if (initial)
    {
        generate_event(
            _event_message,
            "networking:channel:establish: local channel %d (%s) sending reliable establishment to '%s'/%d",
            m_identifier,
            get_state_string(m_state),
            m_remote_address_list.get_description(),
            m_remote_identifier);
        CHANNEL_MESSAGE_QUEUES[_network_channel_message_queue_reliable].send_message_in_first_fragment(
            _network_message_type_connect_establish,
            sizeof(message),
            &message,
            0);
    }
}

void c_network_channel::check_establishment_timeout(void)
{
    long elapsed_msec = network_time_since(m_established_timestamp);
    vassert_tag_debug_untracked_jul_11_2011(1993, m_state==_network_channel_state_established, "m_channel_state==_network_channel_state_established");
    if (elapsed_msec > m_configuration->establish_timeout_msec)
    {
        generate_event(
            _event_message,
            "networking:channel:establish: local channel %d (%s) establishment timeout %d>%dms for '%s'/%d",
            m_identifier,
            get_state_string(m_state),
            elapsed_msec,
            m_configuration->establish_timeout_msec,
            m_remote_address_list.get_description(),
            m_remote_identifier);
        close(_network_channel_closure_reason_establish_timeout);
    }
}

void c_network_channel::complete_establishment(void)
{
    vassert_tag_debug_untracked_jul_11_2011(2015, m_state==_network_channel_state_established, "m_channel_state==_network_channel_state_established");
    generate_event(
        _event_message,
        "networking:channel:establish: local channel %d (%s) establishment complete after %dms for '%s'/%d",
        m_identifier,
        get_state_string(m_state),
        network_time_since(m_established_timestamp),
        m_remote_address_list.get_description(),
        m_remote_identifier);
    set_state_internal(_network_channel_state_connected);
    m_connected_timestamp = network_time_get();
}

void c_network_channel::register_base_client(unsigned long flags, c_network_channel_client * client)
{
    assert_tag_debug_untracked_jul_11_2011(2035, allocated());
    assert_tag_debug_untracked_jul_11_2011(2036, VALID_INDEX(m_client_count, k_network_channel_maximum_base_clients));
    assert_tag_debug_untracked_jul_11_2011(2037, m_simulation_interface==NULL);
    s_network_channel_client_info * client_info = &m_clients[m_client_count];
    client_info->flags = flags;
    client_info->client = client;
    vassert_tag_debug_untracked_jul_11_2011(2045, VALID_BITS(client_info->flags, 7), "VALID_BITS(client_info->flags, k_network_channel_client_flags_count)");
    assert_tag_debug_untracked_jul_11_2011(2046, TEST_BIT(client_info->flags, _network_channel_client_base_client_bit));
    assert_tag_debug_untracked_jul_11_2011(2047, !TEST_BIT(client_info->flags, _network_channel_client_simulation_client_bit));
    m_client_count++;
}

void c_network_channel::iterator_begin(s_client_iterator * iterator, unsigned long required_client_flags)
{
    assert_tag_debug_untracked_jul_11_2011(2060, iterator);
    iterator->required_client_flags = required_client_flags;
    iterator->client_designator = NONE;
    iterator->client_index = NONE;
    iterator->current_client_flags = 0;
    iterator->current_client = NULL;
}

bool c_network_channel::iterator_next(s_client_iterator * iterator) const
{
    s_network_channel_client_info const * current_client = NULL;
    long client_designator = iterator->client_designator;
    long client_index = iterator->client_index;

    for (;;)
    {
        current_client = NULL;
        bool advanced = false;

        if (client_designator == NONE)
        {
            client_designator = 0;
            client_index = 0;
            advanced = true;
        }
        if (current_client == NULL && !TEST_BIT(client_designator, 31))
        {
            long base_index = client_designator & 0x7FFFFFFF;
            if (!advanced)
            {
                base_index++;
                advanced = true;
                client_designator = base_index & 0x7FFFFFFF;
                client_index = base_index;
            }
            if (base_index >= 0 && base_index < m_client_count)
            {
                current_client = &m_clients[base_index];
            }
            else
            {
                client_designator = 0x80000000;
                client_index = m_client_count;
                advanced = true;
            }
        }
        if (current_client == NULL && TEST_BIT(client_designator, 31))
        {
            s_network_channel_client_info const * simulation_clients = NULL;
            long simulation_client_count = 0;
            long sim_index = client_designator & 0x7FFFFFFF;
            if (!advanced)
            {
                sim_index++;
                advanced = true;
                client_designator = (sim_index & 0x7FFFFFFF) | 0x80000000;
                client_index = sim_index + m_client_count;
            }
            if (m_simulation_interface != NULL)
            {
                simulation_client_count = m_simulation_interface->get_clients(&simulation_clients);
            }
            if (sim_index >= 0 && sim_index < simulation_client_count)
            {
                current_client = &simulation_clients[sim_index];
            }
            else
            {
                client_designator = NONE;
                client_index = NONE;
                advanced = true;
            }
        }

        assert_tag_debug_untracked_jul_11_2011(2161, advanced);
        assert_tag_debug_untracked_jul_11_2011(2162, current_client!=NULL || (client_designator==NONE && client_index==NONE));
        if (client_designator == NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(2167, client_index==NONE);
            assert_tag_debug_untracked_jul_11_2011(2168, current_client==NULL);
            break;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(2174, current_client!=NULL);
            assert_tag_debug_untracked_jul_11_2011(2175, client_index>=0 && client_index<k_network_channel_maximum_clients);
            if ((current_client->flags & iterator->required_client_flags) == iterator->required_client_flags)
            {
                break;
            }
        }
    }

    iterator->client_designator = client_designator;
    iterator->client_index = client_index;
    if (iterator->client_designator == NONE)
    {
        iterator->current_client = NULL;
        iterator->current_client_flags = 0;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(2199, current_client!=NULL);
        assert_tag_debug_untracked_jul_11_2011(2200, current_client->client!=NULL);
        assert_tag_debug_untracked_jul_11_2011(2201, (current_client->flags&iterator->required_client_flags)==iterator->required_client_flags);
        iterator->current_client = current_client->client;
        iterator->current_client_flags = current_client->flags;
    }
    return iterator->client_designator != NONE;
}

void c_network_channel::set_remote_address_list(c_transport_address_list * remote_address_list)
{
    assert_tag_debug_untracked_jul_11_2011(2213, remote_address_list);
    assert_tag_debug_untracked_jul_11_2011(2214, remote_address_list->count() > 0);
    bool changed = false;
    if (m_remote_address_list.count() != remote_address_list->count())
    {
        changed = true;
    }
    else
    {
        transport_address address1;
        c_transport_address_list_iterator address_list_iterator;
        m_remote_address_list.iterator_new(&address_list_iterator);
        while (m_remote_address_list.iterator_next(&address_list_iterator, &address1))
        {
            bool found = false;
            transport_address address2;
            c_transport_address_list_iterator list_iter2;
            remote_address_list->iterator_new(&list_iter2);
            while (remote_address_list->iterator_next(&list_iter2, &address2))
            {
                if (transport_address_equivalent(&address1, &address2, true))
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                changed = true;
                break;
            }
        }
    }

    if (changed)
    {
        generate_event(
            _event_message,
            "networking:channel: local channel %d address list changed %s -> %s",
            m_identifier,
            m_remote_address_list.get_description(),
            remote_address_list->get_description());
        m_remote_address_list = *remote_address_list;
        {
            transport_address test_address;
            c_transport_address_list_iterator remote_address_list_iterator;
            m_remote_address_list.iterator_new(&remote_address_list_iterator);
            while (m_remote_address_list.iterator_next(&remote_address_list_iterator, &test_address))
            {
                assert_tag_debug_untracked_jul_11_2011(2269, transport_address_valid(&test_address));
            }
        }
    }
}

void c_network_channel::set_state_internal(e_network_channel_state state)
{
    if (state != m_state)
    {
        generate_event(
            _event_message,
            "networking:channel: %d (ra: '%s') state change '%s'->'%s'",
            m_identifier,
            m_remote_address_list.get_description(),
            get_state_string(m_state),
            get_state_string(state));
        m_state = state;
    }
}

void c_network_channel_simulation_interface::initialize(
    bool simulation_is_authority,
    bool using_distributed_replication_model,
    void * simulation_context,
    void (* closure_callback)(void *),
    long client_count,
    unsigned long const * client_flags,
    c_network_channel_client ** clients)
{
    assert_tag_debug_untracked_jul_11_2011(2306, !m_initialized);
    m_initialized = true;
    m_using_distributed_replication_model = simulation_is_authority;
    m_simulation_is_authority = using_distributed_replication_model;
    assert_tag_debug_untracked_jul_11_2011(2311, simulation_context);
    assert_tag_debug_untracked_jul_11_2011(2312, closure_callback);
    m_simulation_context = simulation_context;
    m_simulation_closure_callback = closure_callback;
    assert_tag_debug_untracked_jul_11_2011(2316, client_count>=0 && client_count<=k_network_channel_maximum_simulation_clients);
    m_simulation_client_count = client_count;
    if (m_simulation_client_count > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(2322, client_flags);
        assert_tag_debug_untracked_jul_11_2011(2323, clients);
        for (long i = 0; i < client_count; i++)
        {
            s_network_channel_client_info * client_info = &m_simulation_clients[i];
            client_info->flags = client_flags[i];
            client_info->client = clients[i];
            vassert_tag_debug_untracked_jul_11_2011(2333, VALID_BITS(client_info->flags, 7), "VALID_BITS(client_info->flags, k_network_channel_client_flags_count)");
            assert_tag_debug_untracked_jul_11_2011(2334, !TEST_BIT(client_info->flags, _network_channel_client_base_client_bit));
            assert_tag_debug_untracked_jul_11_2011(2335, TEST_BIT(client_info->flags, _network_channel_client_simulation_client_bit));
            assert_tag_debug_untracked_jul_11_2011(2336, client_info->client!=NULL);
        }
    }
    m_established = false;
}

void c_network_channel_simulation_interface::dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(2349, m_initialized);
    m_initialized = false;
}

void c_network_channel_simulation_interface::set_established(bool established)
{
    assert_tag_debug_untracked_jul_11_2011(2359, m_initialized);
    m_established = established;
}

bool c_network_channel_simulation_interface::established(void) const
{
    assert_tag_debug_untracked_jul_11_2011(2369, m_initialized);
    return m_established;
}

bool c_network_channel_simulation_interface::data_expected(void) const
{
    assert_tag_debug_untracked_jul_11_2011(2379, m_initialized);
    return m_established;
}

bool c_network_channel_simulation_interface::using_distributed_replication_model(void) const
{
    assert_tag_debug_untracked_jul_11_2011(2389, m_initialized);
    return m_simulation_is_authority;
}

bool c_network_channel_simulation_interface::is_authority(void) const
{
    assert_tag_debug_untracked_jul_11_2011(2398, m_initialized);
    return m_using_distributed_replication_model;
}

void c_network_channel_simulation_interface::notify_closed(void) const
{
    assert_tag_debug_untracked_jul_11_2011(2407, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(2408, m_simulation_context!=NULL);
    assert_tag_debug_untracked_jul_11_2011(2409, m_simulation_closure_callback!=NULL);
    m_simulation_closure_callback(m_simulation_context);
}

long c_network_channel_simulation_interface::get_clients(s_network_channel_client_info const ** clients)
{
    assert_tag_debug_untracked_jul_11_2011(2420, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(2421, clients);
    *clients = m_simulation_clients;
    return m_simulation_client_count;
}

char const * c_network_channel_simulation_gatekeeper::get_client_name(void) const
{
    char const * result = NULL;
    result = "simulation-gatekeeper";
    return result;
}

bool c_network_channel_simulation_gatekeeper::connection_lost(e_network_channel_closure_reason * reason) const
{
    return false;
}

bool c_network_channel_simulation_gatekeeper::has_data_to_transmit(bool * a1) const
{
    return false;
}

long c_network_channel_simulation_gatekeeper::space_required_bits(long a1, long a2)
{
    return 1;
}

bool c_network_channel_simulation_gatekeeper::write_to_packet(long packet_sequence_number, c_bitstream * packet, long reserved_space_bits, long must_leave_space_bits)
{
    assert_tag_debug_untracked_jul_11_2011(2474, reserved_space_bits>=1);
    assert_tag_debug_untracked_jul_11_2011(2475, packet);
    assert_tag_debug_untracked_jul_11_2011(2476, packet->get_space_left_in_bits()>=1);
    packet->write_bool("simulation-data", m_write_simulation_data_available);
    assert_tag_debug_untracked_jul_11_2011(2480, !packet->overflowed());
    return false;
}

e_network_read_result c_network_channel_simulation_gatekeeper::read_from_packet(s_received_packet_info * packet_info, c_bitstream * packet)
{
    e_network_read_result result = _network_read_result_ok;
    assert_tag_debug_untracked_jul_11_2011(2495, packet);
    {
        bool simulation_data_exists = packet->read_bool("simulation-data");
        if (simulation_data_exists != m_read_simulation_data_expected)
        {
            generate_event(
                _event_verbose,
                "networking:channel: gatekeeper prematurely stopped reading (%s)",
                simulation_data_exists ? "can't handle simulation data" : "no simulation data exists");
            result = _network_read_result_premature_end;
        }
    }
    return result;
}

void c_network_channel_simulation_gatekeeper::notify_packet_acknowledged(long packet_sequence_number, bool a2)
{
    halt_tag_debug_untracked_jul_11_2011(2517, "unreachable");
}

void c_network_channel_simulation_gatekeeper::notify_packet_retired(long packet_sequence_number, bool delivered, bool unknown)
{
    halt_tag_debug_untracked_jul_11_2011(2526, "unreachable");
}
