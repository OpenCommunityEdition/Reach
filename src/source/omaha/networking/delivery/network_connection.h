#pragma once
#ifndef __NETWORK_CONNECTION_H__
#define __NETWORK_CONNECTION_H__

/* ---------- headers */

#include "omaha\networking\delivery\network_channel_client.h"

#include "omaha\memory\sliding_window.h"

/* ---------- constants */

/* ---------- definitions */

class c_network_connection :
    public c_network_channel_client
{
public:
    c_network_connection(void);
    ~c_network_connection(void);
    virtual bool has_data_to_transmit(bool * a1) const;
    virtual long space_required_bits(long a1, long a2);
    virtual bool write_to_packet(long packet_sequence_number, c_bitstream * packet, long reserved_space_bits, long must_leave_space_bits);
    virtual e_network_read_result read_from_packet(s_received_packet_info * packet_info, c_bitstream * packet);
    virtual void notify_packet_acknowledged(long packet_sequence_number, bool a2);
    virtual void notify_packet_retired(long packet_sequence_number, bool delivered, bool unknown);
    virtual char const * get_client_name(void) const;
    virtual bool connection_lost(e_network_channel_closure_reason * reason) const;
    void set_packet_timeout(long timeout);
    char const * get_name(void) const;
    bool allocated(void) const
    {
        return m_allocated;
    }
    void allocate(char const * name);
    void deallocate(void);
    void reset(void);
    long generate_sequence_number(unsigned long timestamp);
    void update_packet_events(void);
    e_network_packet_event get_packet_event(long * out_sequence_number, long * out_round_trip_msec, long * out_size_bytes, bool * out_unknown);
    long get_window_size_bytes(void) const;
    long get_window_size_packets(void) const;
    long get_safe_sequence_range(void) const;
    long get_safe_sequence_range_remaining(void) const;
    void notify_packet_about_to_be_sent(long sequence_number);
    void notify_packet_sent(long sequence_number, long size_bytes);
    void notify_packet_received(s_received_packet_info const * packet_info);
    void get_connection_status(
        long * out_incoming_sequence_number,
        long * out_incoming_trailing_edge,
        long * out_incoming_window_size,
        long * out_outgoing_sequence_number,
        long * out_outgoing_trailing_edge,
        long * out_outgoing_unretired_size,
        long * out_outgoing_window_size,
        long * out_outgoing_window_size_bytes,
        long * out_safe_sequence_range,
        long * out_safe_sequence_range_remaining) const;
    void get_connection_stats(
        long * out_packets_generated,
        long * out_packets_delivered,
        long * out_packets_lost,
        long * out_packets_acknowledged,
        long * out_packets_acknowledged_after_lost) const;

private:
    union
    {
    unsigned char m_pad_04[0x08 - 0x04];
        bool m_allocated;
        struct
        {
            unsigned char m_connection_state;
            bool m_overflow;
        };
    };
    char const * m_name;
    enum e_incoming_packet_state
    {
        _incoming_packet_state_none,
        _incoming_packet_state_received,
        _incoming_packet_state_lost,
        k_incoming_packet_state_count
    };

    struct s_connection_incoming_packet
    {
        c_enum<e_incoming_packet_state, char, 0, k_incoming_packet_state_count> state;
    };

    c_sliding_window m_incoming_window; // 0x0C
    c_sliding_window m_outgoing_window; // 0x28
    unsigned char m_packet_header[0x4C - 0x44];
    s_connection_incoming_packet m_incoming_packets[128]; // 0x4C
    unsigned char m_outgoing_packet_storage[0x8E0 - 0xCC];
    long m_packet_timeout; // 0x8E0
    unsigned char m_packet_statistics[0x8F8 - 0x8E4];

};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_CONNECTION_H__

