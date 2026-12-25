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
    unsigned char m_pad_04[0x08 - 0x04];
    char const * m_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_CONNECTION_H__

