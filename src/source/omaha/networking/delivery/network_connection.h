#pragma once
#ifndef __NETWORK_CONNECTION_H__
#define __NETWORK_CONNECTION_H__

/* ---------- headers */

#include "omaha\networking\delivery\network_channel.h"

/* ---------- constants */

/* ---------- definitions */

class c_network_connection :
    public c_network_channel_client
{
public:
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
    };
    char const * m_name;
    unsigned char m_connection_tail[0x8F8 - 0x0C];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_CONNECTION_H__

