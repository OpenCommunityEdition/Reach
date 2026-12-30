#pragma once
#ifndef __NETWORK_CHANNEL_H__
#define __NETWORK_CHANNEL_H__

/* ---------- headers */

#include "omaha\networking\messages\network_message_gateway.h"
#include "omaha\networking\transport\transport_address.h"
#include "omaha\networking\network_statistics.h"

/* ---------- constants */

enum e_network_channel_state
{
    _network_channel_state_none = 0,
    _network_channel_state_empty = 1,
    _network_channel_state_closed = 2,
    _network_channel_state_connecting = 3,
    _network_channel_state_established = 4,
    _network_channel_state_connected = 5,
    k_network_channel_state_count
};

enum e_network_channel_closure_reason
{
    _network_channel_closure_reason_none = 0,
    _network_channel_closure_reason_link_destroyed = 1,
    _network_channel_closure_reason_link_refused_listen = 2,
    _network_channel_closure_reason_channel_deleted = 3,
    _network_channel_closure_reason_connect_timeout = 4,
    _network_channel_closure_reason_5 = 5,
    _network_channel_closure_reason_6 = 6,
    _network_channel_closure_reason_establish_timeout = 7,
    _network_channel_closure_reason_address_change = 8,
    _network_channel_closure_reason_destination_unreachable = 9,
    _network_channel_closure_reason_10 = 10,
    _network_channel_closure_reason_connection_overflow = 11,
    _network_channel_closure_reason_message_overflow = 12,
    _network_channel_closure_reason_security_lost = 13,
    _network_channel_closure_reason_channel_manager_released = 14,
    _network_channel_closure_reason_channel_manager_refused = 15,
    _network_channel_closure_reason_channel_manager_timeout = 16,
    _network_channel_closure_reason_channel_manager_reset = 17,
    _network_channel_closure_reason_channel_manager_reset_security = 18,
    _network_channel_closure_reason_test = 19,
    k_network_channel_closure_reason_count
};

enum e_network_channel_message_queue
{
    _network_channel_message_queue_reliable = 0,
    _network_channel_message_queue_low_priority = 1,
    k_network_channel_message_queue_count
};

enum e_network_read_result
{
    _network_read_result_ok = 0,
    _network_read_result_premature_end = 1,
    _network_read_result_discarded = 2,
    _network_read_result_error = 2,
    _network_read_result_corrupt = 3,
};

enum e_network_channel_client_flags
{
    _network_channel_client_base_client_bit = 0,
    _network_channel_client_simulation_client_bit = 1,
    _network_channel_client_wants_acknowledgement_events_bit = 2,
    _network_channel_client_wants_retired_events_bit = 3,
    _network_channel_client_can_lose_connection_bit = 4,
    _network_channel_client_data_may_be_delayed_safely_bit = 5,
    k_network_channel_client_flags_count = 6
};

enum e_network_channel_activity
{
    _network_channel_activity_0 = 0,
    _network_channel_activity_1 = 1,
    _network_channel_activity_2 = 2,
    _network_channel_activity_3 = 3,
    _network_channel_activity_4 = 4,
    _network_channel_activity_5 = 5,
    k_network_channel_activity_count
};

enum e_network_channel_flags
{
    _network_channel_flag_0_bit = 0,
    _network_channel_flag_1_bit = 1,
    _network_channel_flag_2_bit = 2,
    _network_channel_flag_simulation_bit = 3,
    k_network_channel_flags_count = 4
};

enum e_network_packet_event
{
    _network_packet_event_none = 0,
    _network_packet_event_1 = 1,
    _network_packet_event_2 = 2,
    _network_packet_event_3 = 3,
    _network_packet_event_4 = 4,
    _network_packet_event_5 = 5,
    _network_packet_event_6 = 6,
    _network_packet_event_7 = 7,
    _network_packet_event_8 = 8,
    k_network_packet_event_count
};

enum
{
    k_network_channel_maximum_base_clients = 4,
    k_network_channel_maximum_simulation_clients = 4,
    k_network_channel_maximum_clients = k_network_channel_maximum_base_clients + k_network_channel_maximum_simulation_clients,
    k_network_channel_short_name_size = 32,
    k_network_channel_name_size = 256,
    k_network_channel_filler_size_maximum_bytes = 1536,
    k_network_channel_filler_size_maximum_bits = k_network_channel_filler_size_maximum_bytes * 8,
    k_network_channel_maximum_packets_per_idle = 4,
};

/* ---------- definitions */

class c_bitstream;
class c_network_message_queue;
class c_network_connection;
class c_network_link;
class c_network_channel_manager;
class c_network_message_gateway;
class c_network_message_handler;
class c_network_message_type_collection;

struct s_channel_configuration
{
    long connect_packet_interval_msec; // 0x00
    long connect_packet_max_count; // 0x04
    long connect_timeout_msec; // 0x08
    long establish_timeout_msec; // 0x0C
    long statistics_period_msec; // 0x10
    float simulation_reserved_space_fraction; // 0x14
    float low_priority_queue_bandwidth_fraction; // 0x18
};

struct s_received_packet_info
{
    long sequence_number;
    unsigned long timestamp;
    bool out_of_order;
    unsigned char m_pad_09[3];
};

class c_network_channel_client
{
public:
    virtual char const * get_client_name(void) const = 0;
    virtual bool connection_lost(e_network_channel_closure_reason * reason) const = 0;
    virtual bool has_data_to_transmit(bool * a1) const = 0;
    virtual long space_required_bits(long a1, long a2) = 0;
    virtual bool write_to_packet(long packet_sequence_number, c_bitstream * packet, long reserved_space_bits, long must_leave_space_bits) = 0;
    virtual e_network_read_result read_from_packet(s_received_packet_info * packet_info, c_bitstream * packet) = 0;
    virtual void notify_packet_acknowledged(long packet_sequence_number, bool a2) = 0;
    virtual void notify_packet_retired(long packet_sequence_number, bool delivered, bool unknown) = 0;
};

struct s_network_channel_client_info
{
    unsigned long flags; // 0x0
    c_network_channel_client * client; // 0x4
};

class c_network_channel_simulation_interface
{
public:
    void initialize(bool simulation_is_authority, bool using_distributed_replication_model, void * simulation_context, void (* closure_callback)(void *), long client_count, unsigned long const * client_flags, c_network_channel_client ** clients);
    void dispose(void);
    void set_established(bool established);
    bool established(void) const;
    bool data_expected(void) const;
    bool using_distributed_replication_model(void) const;
    bool is_authority(void) const;
    void notify_closed(void) const;
    long get_clients(s_network_channel_client_info const ** clients);

private:
    bool m_initialized; // 0x0
    void * m_simulation_context; // 0x4
    void (* m_simulation_closure_callback)(void *); // 0x8
    long m_simulation_client_count; // 0xC
    s_network_channel_client_info m_simulation_clients[4]; // 0x10
    bool m_simulation_is_authority; // 0x30
    bool m_using_distributed_replication_model; // 0x31
    bool m_established; // 0x32
}; // 0x34

class c_network_channel_simulation_gatekeeper : public c_network_channel_client
{
public:
    void set_read_simulation_data_expected(bool expected);
    void set_write_simulation_data_available(bool available);
    virtual char const * get_client_name(void) const;
    virtual bool connection_lost(e_network_channel_closure_reason * reason) const;
    virtual bool has_data_to_transmit(bool * a1) const;
    virtual long space_required_bits(long a1, long a2);
    virtual bool write_to_packet(long packet_sequence_number, c_bitstream * packet, long reserved_space_bits, long must_leave_space_bits);
    virtual e_network_read_result read_from_packet(s_received_packet_info * packet_info, c_bitstream * packet);
    virtual void notify_packet_acknowledged(long packet_sequence_number, bool a2);
    virtual void notify_packet_retired(long packet_sequence_number, bool delivered, bool unknown);

private:
    bool m_write_simulation_data_available; // 0x04
    bool m_read_simulation_data_expected; // 0x05
    unsigned char m_gatekeeper_pad[2];
};

class c_network_channel
{
public:
    struct s_client_iterator
    {
        unsigned long required_client_flags; // 0x00
        long client_designator; // 0x04
        long client_index; // 0x08
        unsigned long current_client_flags; // 0x0C
        c_network_channel_client * current_client; // 0x10
    };

    static bool valid_channel_flags(unsigned long flags);
    void allocate(unsigned long flags, char const * name, c_network_link * link, c_network_channel_manager * channel_manager, c_network_message_gateway * gateway, c_network_message_handler * message_handler, c_network_message_type_collection const * message_types, s_channel_configuration const * configuration);
    void deallocate(void);
    e_network_channel_state get_state(void) const;
    bool allocated(void) const;
    bool connected(void) const
    {
        return get_state() == _network_channel_state_connected;
    }
    bool closed(void) const;
    bool established(void) const;
    bool idle(void);
    unsigned long get_identifier(void) const
    {
        return m_identifier;
    }
    void attach_simulation(c_network_channel_simulation_interface * simulation_interface);
    void detach_simulation(c_network_channel_simulation_interface * simulation_interface);
    unsigned long get_remote_identifier(void) const;
    char const * get_name(void) const;
    static char const * get_state_string(e_network_channel_state state);
    void get_channel_stats(long * out_packets_sent, long * out_packets_received) const;
    c_network_connection const * network_connection_get(void) const;
    bool get_remote_address_list(c_transport_address_list * address_list) const;
    c_network_message_queue const * network_message_queue_get(e_network_channel_message_queue queue_type) const;
    long get_message_space_available(e_network_channel_message_queue queue_type) const;
    long get_message_space_maximum_size_bytes(e_network_channel_message_queue queue_type) const;
    void open(c_transport_address_list const * address_list, bool a2, long identifier);
    void close(e_network_channel_closure_reason reason);
    void establish(unsigned long remote_identifier);
    void send_message(e_network_channel_message_queue queue_type, e_network_message_type message_type, long data_length, void const * data);
    bool receive_packet(c_bitstream * packet, long size_on_wire, unsigned long reception_time, bool out_of_order);
    void notify_destination_unreachable(void);
    void update_activity(e_network_channel_activity activity);
    bool is_remote_address_valid_for_channel(transport_address const * address) const;

    void generate_outgoing_message_summary(void) const;
    void reset_message_queues(void);
    void set_message_queue_fragment_send_count(long send_count);
    bool message_queues_have_delayed_fragments(void);
    void reset_activity_times(void);
    unsigned long last_activity_time(e_network_channel_activity activity_type) const;
    long get_connection_window_size_bytes(void) const;
    long get_connection_window_size_packets(void) const;
    long get_connection_safe_sequence_range(void) const;
    long get_connection_safe_sequence_range_remaining(void) const;
    void set_message_send_logging_enabled(e_network_channel_message_queue queue_type, bool enabled);
    char const * get_short_name(void) const;
    void set_remote_host_name(char const * remote_host_name);
    void set_remote_address_list(c_transport_address_list * remote_address_list);
    static char const * get_closure_reason_string(e_network_channel_closure_reason reason);

private:
    void send_packet(c_bitstream * packet, bool sequenced, bool filler_allowed, long voice_data_size, void const * voice_data, long * out_packet_size, long * out_voice_data_size, long * out_total_bits);
    void update_packet_delivery(void);
    void rebuild_channel_description(void);
    void check_to_send_connect_packet(void);
    void send_connection_established(bool initial);
    void check_establishment_timeout(void);
    void complete_establishment(void);
    void register_base_client(unsigned long flags, c_network_channel_client * client);
    static void iterator_begin(s_client_iterator * iterator, unsigned long required_client_flags);
    bool iterator_next(s_client_iterator * iterator) const;
    void set_state_internal(e_network_channel_state state);

private:
    union
    {
    unsigned char m_pad_0000[0x18];
        struct
        {
            c_network_link * m_link; // 0x00
            c_network_channel_manager * m_channel_manager; // 0x04
            c_network_message_gateway * m_message_gateway; // 0x08
            c_network_message_handler * m_message_handler; // 0x0C
            s_channel_configuration const * m_configuration; // 0x10
            c_network_message_type_collection const * m_message_types; // 0x14
        };
    };
    unsigned char m_connection_storage[0x910 - 0x18]; // c_network_connection, 0x18
    unsigned char m_message_queues_storage[2 * 0x518]; // s_static_array<c_network_message_queue, 2>, 0x910
    union
    {
    unsigned char m_pad_1340[0x1374 - 0x1340];
        struct
        {
            unsigned char m_simulation_gatekeeper_storage[0x08]; // 0x1340
            long m_client_count; // 0x1348
            s_network_channel_client_info m_clients[k_network_channel_maximum_base_clients]; // 0x134C
            c_network_channel_simulation_interface * m_simulation_interface; // 0x136C
            unsigned long m_channel_flags; // 0x1370
        };
    };
    unsigned long m_identifier; // 0x1374
    union
    {
    unsigned char m_pad_1378[0x137C - 0x1378];
        unsigned long m_remote_identifier; // 0x1378
    };
    e_network_channel_state m_state; // 0x137C
    union
    {
    unsigned char m_pad_1380[0x1630 - 0x1380];
        struct
        {
            e_network_channel_closure_reason m_closure_reason; // 0x1380
            char m_channel_short_name[k_network_channel_short_name_size]; // 0x1384
            char m_channel_description[k_network_channel_name_size]; // 0x13A4
            unsigned long m_message_log_timestamp; // 0x14A4
            unsigned char m_message_send_counts_storage[k_network_message_type_count * 4]; // 0x14A8
            unsigned char m_message_send_bytes_storage[k_network_message_type_count * 4]; // 0x156C
        };
    };
    c_transport_address_list m_remote_address_list;
    bool m_send_connect_packets; // 0x1754
    unsigned char m_channel_pad_1755[3];
    unsigned long m_connect_start_timestamp; // 0x1758
    unsigned long m_last_connect_packet_timestamp; // 0x175C
    long m_connect_packet_count; // 0x1760
    unsigned long m_established_timestamp; // 0x1764
    unsigned long m_connected_timestamp; // 0x1768
    unsigned long m_activity_times[k_network_channel_activity_count]; // 0x176C
    bool m_destination_unreachable; // 0x1784
    unsigned char m_channel_pad_1785[3];
    unsigned long m_channel_opened_timestamp; // 0x1788
    unsigned long m_channel_pad_178C; // 0x178C
    c_network_time_statistics m_packets_sent_stats; // 0x1790
    c_network_time_statistics m_sequenced_packets_sent_stats; // 0x1870
    c_network_time_statistics m_packets_delivered_stats; // 0x1950
    c_network_time_statistics m_packets_lost_stats; // 0x1A30
    c_network_time_statistics m_voice_packets_sent_stats; // 0x1B10
    c_network_time_statistics m_sequenced_packets_received_stats; // 0x1BF0
    c_network_time_statistics m_packets_received_stats; // 0x1CD0
};

/* ---------- prototypes */

extern e_network_channel_message_queue operator++(e_network_channel_message_queue & queue_type, int);
extern c_network_channel * network_channel_iterate(c_network_channel const * channel);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_CHANNEL_H__
