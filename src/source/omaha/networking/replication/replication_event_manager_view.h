#ifndef __REPLICATION_EVENT_MANAGER_VIEW_H__
#define __REPLICATION_EVENT_MANAGER_VIEW_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\replication\replication_scheduler.h"

/* ---------- constants */

/* ---------- definitions */

class c_replication_event_manager;

struct s_replication_event_manager_view_statistics
{
    long events_sent; // 0x0
    long events_pending; // 0x4
    long events_in_transit; // 0x8
}; // 0xC

class c_replication_event_manager_view :
    public c_replication_scheduler_client
{
public:
    class c_packet_record;

    void initialize(long view_index, c_replication_event_manager * event_manager);
    void reset(void);
    void destroy(void);
    void start_replication(void);
    void stop_replication(void);
    void validate(void) const;

    bool has_fatal_error(void) const
    {
        return m_fatal_error;
    }

    void get_statistics(s_replication_event_manager_view_statistics * statistics) const
    {
        *statistics = m_statistics;
    }

private:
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

    bool m_initialized; // 0x8
    bool m_fatal_error; // 0x9
    long m_view_index; // 0xC
    c_packet_record * m_packet_list; // 0x10
    long m_packet_list_length; // 0x14
    c_replication_event_manager * m_event_manager; // 0x18
    s_replication_event_manager_view_statistics m_statistics; // 0x1C
}; // 0x28

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __REPLICATION_EVENT_MANAGER_VIEW_H__

