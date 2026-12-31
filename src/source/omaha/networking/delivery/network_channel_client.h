#pragma once
#ifndef __NETWORK_CHANNEL_CLIENT_H__
#define __NETWORK_CHANNEL_CLIENT_H__

class c_bitstream;
struct s_received_packet_info;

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

enum e_network_read_result
{
    _network_read_result_ok = 0,
    _network_read_result_premature_end = 1,
    _network_read_result_discarded = 2,
    _network_read_result_error = 2,
    _network_read_result_corrupt = 3,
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

#endif // __NETWORK_CHANNEL_CLIENT_H__
