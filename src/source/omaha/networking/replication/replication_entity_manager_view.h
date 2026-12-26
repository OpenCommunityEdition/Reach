#ifndef __REPLICATION_ENTITY_MANAGER_VIEW_H__
#define __REPLICATION_ENTITY_MANAGER_VIEW_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\replication\replication_entity.h"
#include "omaha\networking\replication\replication_scheduler.h"

/* ---------- constants */

enum e_replication_entity_view_state
{
    _replication_entity_view_state_none = 0,
    _replication_entity_view_state_ready = 1,
    _replication_entity_view_state_replicating = 2,
    _replication_entity_view_state_active = 3,
    _replication_entity_view_state_deleting = 4,
    _replication_entity_view_state_failed = 5,
    k_replication_entity_view_state_count = 6
};

enum e_replication_entity_view_data_entity_flags
{
    _replication_entity_view_data_entity_creation_sent_flag = 0,
    k_replication_entity_view_data_entity_flags_count = 1
};

/* ---------- definitions */

class c_replication_entity_manager;
class c_replication_entity_packet_record;

struct s_replication_entity_view_data
{
    void clear(void);

    c_flags_no_init<e_replication_entity_view_data_entity_flags, unsigned short, k_replication_entity_view_data_entity_flags_count, s_default_enum_string_resolver> flags; // 0x0
    c_enum_no_init<e_replication_entity_view_state, unsigned short, 0, k_replication_entity_view_state_count, s_default_enum_string_resolver> state; // 0x2
    long entity_index; // 0x4
    c_flags_no_init<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask; // 0x8
    unsigned long update_timestamp; // 0x10
}; // 0x18

struct s_replication_entity_manager_view_statistics
{
    long creations_sent; // 0x0
    long creations_pending; // 0x4
    long updates_sent; // 0x8
    long updates_pending; // 0xC
    long deletions_sent; // 0x10
    long deletions_pending; // 0x14
}; // 0x18

class c_replication_entity_manager_view :
    public c_replication_scheduler_client
{
public:
    void initialize(long view_index, c_replication_entity_manager * entity_manager);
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
    bool entity_is_active(long entity_index) const;
    bool entity_is_marked_for_deletion(long entity_index) const;
    long pending_creations_iterate(long entity_index) const;
    e_replication_entity_view_state get_entity_view_state(long entity_index) const;
    void start_replication(void);
    void stop_replication(void);
    bool is_replicating(void) const;

    bool has_fatal_error(void) const
    {
        return m_fatal_error;
    }

    void get_statistics(s_replication_entity_manager_view_statistics * statistics) const
    {
        *statistics = m_statistics;
    }

    void reset(void);
    void create_entity(long entity_index);
    void set_entity_dirty(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask);
    void mark_entity_for_deletion(long entity_index);
    void delete_entity_immediate(long entity_index);
    void validate(void) const;

private:
    bool m_initialized; // 0x8
    bool m_replicating; // 0x9
    bool m_fatal_error; // 0xA
    long m_view_index; // 0xC
    unsigned long m_view_mask; // 0x10
    unsigned long m_replication_start_time; // 0x14
    c_replication_entity_manager * m_entity_manager; // 0x18
    c_replication_entity_packet_record * m_packet_list; // 0x1C
    c_replication_entity_packet_record * m_outgoing_packet; // 0x20
    long m_current_absolute_index_position; // 0x24
    s_replication_entity_view_data m_entity_data[k_replication_entity_table_length]; // 0x28
    unsigned __int64 m_valid_entity_mask[k_replication_entity_table_length / 64]; // 0x6028
    s_replication_entity_manager_view_statistics m_statistics; // 0x60A8
}; // 0x60C0

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __REPLICATION_ENTITY_MANAGER_VIEW_H__
