#ifndef __REPLICATION_SCHEDULER_H__
#define __REPLICATION_SCHEDULER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\ring_buffer.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\network_statistics.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_scheduler.h"

/* ---------- constants */

enum
{
    _replication_scheduler_client_index_event_manager_view = 0,
    _replication_scheduler_client_index_entity_manager_view = 1,
    _replication_scheduler_client_index_control_view = 2,
    k_replication_scheduler_client_count = 3
};

enum
{
    k_replication_scheduler_maximum_outgoing_requests = 2000,
    k_replication_scheduler_maximum_incoming_requests = 256,
    k_replication_scheduler_header_bits = 2,
    k_replication_scheduler_wasted_bits_period_msec = 10000,

    k_replication_event_maximum_request_identifier_index = 2046,
    k_replication_entity_maximum_request_identifier_index = 1024,
    k_replication_control_maximum_request_identifier_index = 16,

    k_replication_incoming_request_storage_size = 24,
    k_replication_incoming_request_maximum_blocks = 8
};

/* ---------- definitions */

class c_bitstream;
class c_simulation_view_telemetry_provider;

struct s_replication_outgoing_request
{
    static long const k_request_identifier_bits = 11;
    static long const k_quantized_priority_bits = 10;
    static long const k_request_type_bits = 6;
    static long const k_client_index_bits = 2;
    static long const k_request_identifier_none = 2047;
    static long const k_request_type_none = 63;

    unsigned long get_request_identifier(void) const
    {
        return m_request_identifier == k_request_identifier_none ? NONE : m_request_identifier;
    }

    unsigned long get_request_type(void) const
    {
        return m_request_type == k_request_type_none ? NONE : m_request_type;
    }

    float get_priority(void) const
    {
        return static_cast<float>(m_quantized_priority) / static_cast<float>(FLAG(k_quantized_priority_bits) - 1);
    }

    unsigned long get_client_index(void) const
    {
        return m_client_index;
    }

    void set_request_identifier(unsigned long request_identifier);
    void set_priority(float priority);
    void set_request_type(unsigned long request_type);
    void set_client_index(unsigned long client_index);

    static void test_safety_of_maximum_request_identifier_index(long maximum_request_identifier_index)
    {
        assert_tag_debug_untracked_jul_11_2011(487, SUFFICIENT_INDEX_BITS(maximum_request_identifier_index, k_request_identifier_bits));
    }

    unsigned long m_request_identifier : k_request_identifier_bits;
    unsigned long m_quantized_priority : k_quantized_priority_bits;
    unsigned long m_request_type : k_request_type_bits;
    unsigned long m_client_index : k_client_index_bits;
};

struct s_sorted_replication_outgoing_request : public s_replication_outgoing_request
{
    static bool compare(s_sorted_replication_outgoing_request * __restrict a, s_sorted_replication_outgoing_request * __restrict b);
    static void swap(s_sorted_replication_outgoing_request * __restrict a, s_sorted_replication_outgoing_request * __restrict b, void * userdata);
};

struct s_replication_allocation_block
{
    short block_size; // 0x0
    short block_type; // 0x2
    void * block_data; // 0x4
};

struct s_replication_incoming_request
{
    long request_type; // 0x0
    long request_identifier; // 0x4
    unsigned char storage[k_replication_incoming_request_storage_size]; // 0x8
    long block_count; // 0x20
    s_replication_allocation_block blocks[k_replication_incoming_request_maximum_blocks]; // 0x24
};

struct s_replication_scheduler_client_write_to_packet_data
{
    long request_identifier; // 0x0
    long request_type; // 0x4
    void const * telemetry_data; // 0x8
    long packet_sequence_number; // 0xC
    c_bitstream * packet; // 0x10
    long must_leave_space_bits; // 0x14
    float last_second_quality; // 0x18
};

struct s_replication_scheduler_quality
{
    float last_second_quality; // 0x0
    float recent_quality; // 0x4
    float average_quality; // 0x8
};

class c_replication_scheduler_client
{
public:
    virtual bool has_data_to_transmit(void) = 0;
    virtual long build_outgoing_requests(void const * telemetry_data, long maximum_request_count, s_replication_outgoing_request * requests) = 0;
    virtual void write_request_description_to_string(s_replication_outgoing_request const * request, void const * telemetry_data, long buffer_length, char * buffer) = 0;
    virtual long terminator_required_bits(void) const = 0;
    virtual void write_to_packet(s_replication_scheduler_client_write_to_packet_data * write_data) = 0;
    virtual void write_terminator_to_packet(long packet_sequence_number, c_bitstream * packet) = 0;
    virtual e_network_read_result read_from_packet(s_received_packet_info const * packet_info, c_bitstream * packet, long maximum_request_count, s_replication_incoming_request * requests, long * request_count) = 0;
    virtual void process_incoming_request(s_replication_incoming_request * request) = 0;
    virtual void notify_packet_acknowledged(long packet_sequence_number, bool a2) = 0;
    virtual void notify_packet_retired(long packet_sequence_number, bool delivered, bool unknown) = 0;

    long m_client_index; // 0x4
};

class c_replication_scheduler_quality_tracker
{
public:
    void initialize(void);
    void dispose(void);
    void add_packet_quality_sample(s_replication_outgoing_request const * requests, long request_count, long first_request_that_did_not_fit);

    s_replication_scheduler_quality const * get_quality(void) const
    {
        return &m_quality;
    }

private:
    static long const k_packet_quality_sample_count = 60;
    static long const k_recent_quality_sampling_interval_seconds = 5;
    static long const k_average_quality_sampling_interval_seconds = 30;

    struct s_packet_quality_sample
    {
        float quality;
        unsigned long timestamp;
    };

    struct s_second_quality_sample
    {
        float quality;
    };

    void update(void);

    s_replication_scheduler_quality m_quality; // 0x0
    long m_first_unprocessed_sample_index; // 0xC
    t_static_ring_buffer<s_packet_quality_sample, k_packet_quality_sample_count> m_packet_samples; // 0x10
    t_static_ring_buffer<s_second_quality_sample, k_average_quality_sampling_interval_seconds> m_second_samples; // 0x1FC
};

class c_replication_scheduler : public c_network_channel_client
{
public:
    void initialize(long view_index, char const * view_description);
    void destroy(void);
    virtual char const * get_client_name(void) const
    {
        return "replication-scheduler";
    }
    virtual bool connection_lost(e_network_channel_closure_reason * reason) const
    {
        return false;
    }
    virtual bool has_data_to_transmit(bool * data_requires_acknowledgement) const;
    virtual long space_required_bits(long packet_size_bits, long packet_remaining_bits);
    virtual bool write_to_packet(long packet_sequence_number, c_bitstream * packet, long reserved_space_bits, long must_leave_space_bits);
    virtual e_network_read_result read_from_packet(s_received_packet_info * packet_info, c_bitstream * packet);
    virtual void notify_packet_acknowledged(long packet_sequence_number, bool a2);
    virtual void notify_packet_retired(long packet_sequence_number, bool delivered, bool unknown);
    void register_client(long client_index, c_replication_scheduler_client * client);
    void deregister_client(long client_index);
    void register_telemetry_provider(c_simulation_view_telemetry_provider * telemetry_provider);
    void deregister_telemetry_provider(void);

    bool initialized(void);
    float const get_average_wasted_bits(void);

    s_replication_scheduler_quality const * get_quality(void)
    {
        return m_quality_tracker.get_quality();
    }

private:
    bool view_is_to_remote_client(void) const;

    bool m_initialized; // 0x4
    long m_view_index; // 0x8
    char m_view_description[32]; // 0xC
    c_network_time_statistics m_wasted_bits_statistics; // 0x30
    c_replication_scheduler_client * m_clients[k_replication_scheduler_client_count]; // 0x110
    long m_client_terminator_bits[k_replication_scheduler_client_count]; // 0x11C
    long m_total_terminator_bits; // 0x128
    c_simulation_view_telemetry_provider * m_telemetry_provider; // 0x12C
    c_replication_scheduler_quality_tracker m_quality_tracker; // 0x130
};

/* ---------- prototypes */

extern long get_channel_index_from_view_index(long view_index);
extern void clear_bandwidth_desires_by_view_index(long view_index);

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __REPLICATION_SCHEDULER_H__
