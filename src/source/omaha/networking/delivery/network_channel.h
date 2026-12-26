#pragma once
#ifndef __NETWORK_CHANNEL_H__
#define __NETWORK_CHANNEL_H__

/* ---------- headers */

#include "omaha\networking\messages\network_message_gateway.h"
#include "omaha\networking\transport\transport_address.h"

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
    _network_channel_closure_reason_5 = 5,
    _network_channel_closure_reason_6 = 6,
    _network_channel_closure_reason_10 = 10,
    _network_channel_closure_reason_message_overflow = 12,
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
    _network_channel_activity_5 = 5,
    k_network_channel_activity_count
};

/* ---------- definitions */

class c_bitstream;
class c_network_message_queue;
class c_network_connection;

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

class c_network_channel
{
public:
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

    static char const * get_closure_reason_string(e_network_channel_closure_reason reason);

private:
    unsigned char m_pad_0000[0x18];
    unsigned char m_connection_storage[0x910 - 0x18]; // c_network_connection, 0x18
    unsigned char m_message_queues_storage[2 * 0x518]; // s_static_array<c_network_message_queue, 2>, 0x910
    unsigned char m_pad_1340[0x1374 - 0x1340];
    unsigned long m_identifier; // 0x1374
    unsigned char m_pad_1378[0x137C - 0x1378];
    e_network_channel_state m_state; // 0x137C
    unsigned char m_pad_1380[0x1630 - 0x1380];
    c_transport_address_list m_remote_address_list;
};

/* ---------- prototypes */

extern e_network_channel_message_queue operator++(e_network_channel_message_queue & queue_type, int);
extern c_network_channel * network_channel_iterate(c_network_channel const * channel);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_CHANNEL_H__
