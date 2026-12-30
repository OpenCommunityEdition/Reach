#pragma once
#ifndef __NETWORK_CHANNEL_MANAGER_H__
#define __NETWORK_CHANNEL_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_network_channel_manager_owner
{
    _network_channel_manager_owner_none = -1,
    _network_channel_manager_owner_simulation = 4,
    k_network_channel_manager_owner_count = 5
};

enum
{
    k_network_maximum_managed_channels = 32
};

enum e_network_channel_owner_state
{
    _network_channel_owner_state_0 = 0,
    _network_channel_owner_state_1 = 1,
    _network_channel_owner_state_2 = 2,
    k_network_channel_owner_state_count
};

/* ---------- definitions */

enum e_network_message_type;
enum e_network_quality_context;
enum e_network_packet_event;

class c_network_channel;
struct s_network_message_connect_request;
struct s_bandwidth_host_measurement;
struct s_bandwidth_client_measurement;

struct s_network_managed_channel_status
{
    char const * state_description;
    bool controlled; // 0x04
    unsigned char m_pad_05[0x08 - 0x05];
    long received_bandwidth_bps; // 0x08
    float packets_received_per_second; // 0x0C
    long transmitted_bandwidth_bps; // 0x10
    float packets_transmitted_per_second; // 0x14
    unsigned char m_pad_18[0x20 - 0x18];
    float average_rtt_ms;
    float fast_rtt_variance_ms; // 0x24
    float slow_rtt_variance_ms; // 0x28
    unsigned char m_pad_2C[0x30 - 0x2C];
    long congest_at_rtt_ms; // 0x30
    long current_timeout_ms; // 0x34
    long current_bandwidth_bps; // 0x38
    float current_packet_rate; // 0x3C
    bool requires_more_bandwidth; // 0x40
    bool is_simulation; // 0x41
    bool is_load_bearing; // 0x42
    unsigned char m_pad_43[0x44 - 0x43];
    long allocated_bandwidth_bps; // 0x44
    unsigned char m_pad_48[0x4C - 0x48];
    long maximum_bandwidth_bps; // 0x4C
    float packet_loss_rate; // 0x50
    float packet_loss_rate_variance; // 0x54
    long congest_at_packet_loss_rate; // 0x58
    long probe_increment; // 0x5C
    long overprobe; // 0x60
    long probe_limit; // 0x64
    long reprobe_limit; // 0x68
    long probes_succeeded; // 0x6C
    long probes_failed; // 0x70
    long packet_data_game_ratio; // 0x74
    long packet_data_fill_ratio; // 0x78
    long packet_data_voice_ratio; // 0x7C
    bool turbo; // 0x80
    bool banned; // 0x81
    unsigned char m_pad_82[0x84 - 0x82];
};

struct s_network_channel_manager_global_status
{
    s_static_string<32> m_probe_state; // 0x00
    s_static_string<32> m_expansion_state; // 0x20
    long m_estimated_upstream_bps; // 0x40
    float m_estimated_upstream_reliability; // 0x44
    float m_estimated_upstream_variance; // 0x48
    long m_maximum_throughput_bps; // 0x4C
    long m_upstream_congestion_bps; // 0x50
    float m_transmission_rate; // 0x54
    long m_transmission_bps; // 0x58
    long m_distributed_bps; // 0x5C
    long m_bursty_bps; // 0x60
    long m_upload_bps; // 0x64
    long m_average_latency_ms; // 0x68
    long m_average_latency_variance_ms; // 0x6C
    float m_average_packet_loss_pct; // 0x70
    long m_sort_order; // 0x74
};

class c_network_channel_owner
{
public:
    virtual bool desire_channel_heartbeat(long channel_index) const = 0;
    virtual e_network_channel_owner_state channel_get_state(long channel_index) const = 0;
    virtual bool attempt_channel_reconnection(long channel_index, bool allow_reconnection) const = 0;
    virtual void notify_channel_connection(long channel_index, unsigned long connection_identifier, bool connected) = 0;
    virtual void notify_channel_died(long channel_index) = 0;
    virtual long get_player_count(void) const { return 0; }
    virtual bool channel_connects_to_tracked_peer(long channel_index) const { return false; }
};

struct s_channel_manager_configuration;
class c_network_link;
class c_network_message_type_collection;
class c_network_message_gateway;
class c_network_message_handler;

class c_network_channel_manager
{
public:
    bool initialize(
        c_network_link * link,
        c_network_message_type_collection * message_types,
        c_network_message_gateway * message_gateway,
        c_network_message_handler * message_handler,
        s_channel_manager_configuration const * configuration);
    void destroy(void);
    void update(void);
    void update_channel_connection_states(void);
    void force_immediate_stream_rebalancing(void);
    void channel_log_message_queue_state(long channel_index, bool a2);
    long find_channel_index_by_channel(c_network_channel const * channel) const;
    void log_channel_status_structure(long channel_index, s_network_managed_channel_status const * status);
    long channel_acquire(e_network_channel_manager_owner owner, s_transport_secure_address const * address);
    void channel_release(e_network_channel_manager_owner owner, long channel_index);
    bool channel_ever_connected(e_network_channel_manager_owner owner, long channel_index) const;
    bool channel_dead(e_network_channel_manager_owner owner, long channel_index) const;
    bool channel_connected(e_network_channel_manager_owner owner, long channel_index) const;
    void channel_initiate_connection(e_network_channel_manager_owner owner, long channel_index);
    bool channel_secure_connection_established(e_network_channel_manager_owner owner, long channel_index) const;
    void clear_security_flags(void);
    void register_owner(e_network_channel_manager_owner owner, c_network_channel_owner * channel_owner);
    void deregister_owner(e_network_channel_manager_owner owner, c_network_channel_owner const * channel_owner);
    void update_owner(e_network_channel_manager_owner owner, long channel_index);
    long channel_find_by_machine_identifier(e_network_channel_manager_owner owner, s_transport_unique_identifier const * identifier) const;
    long channel_find_by_network_channel(e_network_channel_manager_owner owner, c_network_channel const * channel) const;
    bool channel_currently_alive(e_network_channel_manager_owner owner, long channel_index) const;
    bool channel_send_message(e_network_channel_manager_owner owner, long channel_index, bool a3, bool a4, e_network_message_type message_type, long data_length, void const * data);
    c_network_channel * channel_get_network_channel(e_network_channel_manager_owner owner, long channel_index);
    void channel_get_bandwidth_events(e_network_channel_manager_owner owner, long channel_index, long bandwidth_event_type_count, long * bandwidth_event_counters) const;
    bool get_channel_status(long channel_index, s_network_managed_channel_status * status);
    bool get_global_status(s_network_channel_manager_global_status * status);
    void handle_connect_request(transport_address const * address, s_network_message_connect_request const * message);
    void set_online_network_environment(bool online);
    void set_estimated_bandwidth(long upstream_bps, float reliability, float congestion_variance, bool a4);
    void record_host_badness_at_end_of_bandwidth_tracking(void);
    void record_client_badness_at_end_of_bandwidth_tracking(void);
    void reset_bandwidth(void);
    void reset_congestion_bandwidth(void);
    void prioritize_upload_bandwidth(bool prioritize);
    bool get_host_bandwidth_results(s_bandwidth_host_measurement * measurement, e_network_quality_context * context) const;
    bool get_client_bandwidth_results(s_bandwidth_client_measurement * measurement, e_network_quality_context * context) const;

    bool channel_backlogged(e_network_channel_manager_owner owner, long channel_index, e_network_message_type message_type, bool a4) const;
    static long get_packet_minimum_game_data_bytes(void);
    long get_latency_to_simulation_authority(void) const;
    void channel_set_waiting_on_backlog(e_network_channel_manager_owner owner, long channel_index, e_network_message_type message_type, bool a4);
    void handle_packet_event(c_network_channel const * channel, e_network_packet_event event_type, long sequence_number, long round_trip_msec, long size_bytes, bool unknown);
    bool channel_should_send_packet(c_network_channel const * channel, bool has_urgent_data, bool has_delayed_data, bool has_data, bool * out_send_sequenced, bool * out_send_voice, long * out_game_data_size, long * out_voice_data_size, long maximum_voice_data_size, void * voice_data);
    void output_channel_state(c_network_channel const * channel);
    void notify_channel_packet_sent(c_network_channel const * channel, long sequence_number, long size_bytes, bool has_data, long unsequenced_bytes, long filler_bits, long total_bits);
    void notify_channel_packet_received(c_network_channel const * channel, long size_on_wire);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_CHANNEL_MANAGER_H__
