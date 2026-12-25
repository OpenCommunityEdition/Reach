#ifndef __REPLICATION_CONTROL_VIEW_H__
#define __REPLICATION_CONTROL_VIEW_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\replication\replication_scheduler.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_motion;
struct s_player_prediction;

class c_simulation_view_telemetry_provider;

class c_replication_control_view :
    public c_replication_scheduler_client
{
public:
    void initialize(c_simulation_view_telemetry_provider * telemetry_provider);
    void destroy(void);
    virtual bool has_data_to_transmit(void);
    virtual long build_outgoing_requests(void const * telemetry_data, long maximum_request_count, s_replication_outgoing_request * requests);
    virtual void write_request_description_to_string(s_replication_outgoing_request const * request, void const * telemetry_data, long buffer_length, char * buffer);
    virtual long terminator_required_bits(void) const;
    virtual void write_to_packet(s_replication_scheduler_client_write_to_packet_data * write_data);
    virtual void write_terminator_to_packet(long packet_sequence_number, c_bitstream * packet);
    virtual e_network_read_result read_from_packet(s_received_packet_info const * packet_info, c_bitstream * packet, long maximum_request_count, s_replication_incoming_request * requests, long * request_count);
    virtual void process_incoming_request(s_replication_incoming_request * request);
    virtual void notify_packet_acknowledged(long packet_sequence_number, bool a2);
    virtual void notify_packet_retired(long packet_sequence_number, bool delivered, bool unknown);
    void send_motion(long index, s_player_motion const * motion);
    bool retrieve_motion(long index, s_player_motion * motion);
    void send_prediction(long index, s_player_prediction const * prediction);
    bool retrieve_prediction(long index, s_player_prediction * prediction);

private:
    bool m_initialized; // 0x8
    c_simulation_view_telemetry_provider * m_telemetry_provider; // 0xC
    unsigned char m_pad_010[0xC38 - 0x010]; // outgoing and incoming motion and prediction streams
}; // 0xC38

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __REPLICATION_CONTROL_VIEW_H__
