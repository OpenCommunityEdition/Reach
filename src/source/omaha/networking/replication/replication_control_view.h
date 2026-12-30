#ifndef __REPLICATION_CONTROL_VIEW_H__
#define __REPLICATION_CONTROL_VIEW_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\memory\platform\platform_memory.h"
#include "omaha\game\player_control.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\replication\replication_scheduler.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_control_view.h"

/* ---------- constants */

enum
{
    k_network_maximum_control_streams = 16
};

enum control_view_data_block_type
{
    _control_view_data_block_type_control = 0,
    _control_view_data_block_type_motion = 1,
    _control_view_data_block_type_prediction = 2,
    k_control_view_data_block_type_count
};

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
    void prefetch_motion_memory(long control_index);
    void send_motion(long control_index, s_player_motion const * motion);
    bool retrieve_motion(long control_index, s_player_motion * motion);
    void send_prediction(long control_index, s_player_prediction const * prediction);
    bool retrieve_prediction(long control_index, s_player_prediction * prediction);

private:
    c_simulation_view_telemetry_provider * m_telemetry_provider; // 0x8
    bool m_initialized; // 0xC
    c_flags_no_init<unsigned __int64, unsigned __int64, k_network_maximum_control_streams> m_motion_available_send; // 0x10
    c_flags_no_init<unsigned __int64, unsigned __int64, k_network_maximum_control_streams> m_prediction_available_send; // 0x18
    c_flags_no_init<unsigned __int64, unsigned __int64, k_network_maximum_control_streams> m_motion_available_receive; // 0x20
    c_flags_no_init<unsigned __int64, unsigned __int64, k_network_maximum_control_streams> m_prediction_available_receive; // 0x28
    c_flags_no_init<unsigned __int64, unsigned __int64, k_network_maximum_control_streams> m_prediction_read; // 0x30
    unsigned long m_last_motion_transmit_time[k_network_maximum_control_streams]; // 0x38
    s_player_motion m_motion[k_network_maximum_control_streams]; // 0x78
    s_player_prediction m_prediction[k_network_maximum_control_streams]; // 0x4F8
}; // 0xC38

/* ---------- prototypes */

char const * control_view_get_data_block_type_name(enum control_view_data_block_type block_type);

/* ---------- globals */

/* ---------- public code */

inline void c_replication_control_view::prefetch_motion_memory(long control_index)
{
    assert_tag_debug_untracked_jul_11_2011(84, VALID_INDEX(control_index, k_network_maximum_control_streams));
    prefetch(&m_motion[control_index]);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __REPLICATION_CONTROL_VIEW_H__
