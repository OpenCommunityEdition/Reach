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
enum e_bandwidth_event;

class c_network_channel;
struct s_network_message_connect_request;
struct s_bandwidth_host_measurement;
struct s_bandwidth_client_measurement;
struct s_transport_qos_result;

struct s_network_managed_channel_status
{
    char const * state_description;
    bool controlled; // 0x04
    unsigned char m_pad_05[0x08 - 0x05];
    long received_bandwidth_bps; // 0x08
    float packets_received_per_second; // 0x0C
    long transmitted_bandwidth_bps; // 0x10
    float packets_transmitted_per_second; // 0x14
    union
    {
    unsigned char m_pad_18[0x20 - 0x18];
        struct
        {
            long field_18; // 0x18
            float field_1C; // 0x1C
        };
    };
    float average_rtt_ms;
    float fast_rtt_variance_ms; // 0x24
    float slow_rtt_variance_ms; // 0x28
    union
    {
    unsigned char m_pad_2C[0x30 - 0x2C];
        float field_2C; // 0x2C
    };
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
    long channel_find_by_network_address(e_network_channel_manager_owner owner, s_transport_secure_address const * address);
    long channel_find_by_network_channel(e_network_channel_manager_owner owner, c_network_channel const * channel) const;
    c_network_channel * channel_iterate(c_network_channel const * channel);
    void channel_reset(e_network_channel_manager_owner owner, long channel_index);
    void channel_reset_security(e_network_channel_manager_owner owner, long channel_index);
    void quality_statistics_notify_established_connectivity(long channel_index, bool success);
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
    bool is_bandwidth_stable(void) const;
    char const * get_managed_channel_name(long channel_index) const;
    bool log_channel_status(long channel_index);
    void channel_set_properties_from_peer(e_network_channel_manager_owner owner, long channel_index, bool a3, long a4, bool a5);
    char const * get_owner_type_string(e_network_channel_manager_owner owner);
    void get_upstream_status(long * a1, long * a2, long * a3, long * a4, long * a5, long * a6) const;
    bool are_all_channels_empty(void) const;
    void channel_get_secure_address(e_network_channel_manager_owner owner, long channel_index, s_transport_secure_address * secure_address) const;
    void channel_set_remote_host_name(e_network_channel_manager_owner owner, long channel_index, char const * name);
    void destroy_channels(void);
    void verify_no_channels_are_allocated(void);
    long owner_channel_iterate(e_network_channel_manager_owner owner, long channel_index) const;
    bool channel_get_last_receive_activity(e_network_channel_manager_owner owner, long channel_index, unsigned long * activity_time) const;
    void recreate_channels(void);
    bool channel_get_qos_result(e_network_channel_manager_owner owner, long channel_index, bool * out_has_result, s_transport_qos_result * out_result) const;
    c_network_channel const * channel_get_network_channel_const(e_network_channel_manager_owner owner, long channel_index) const;
private:
    static long const k_network_maximum_managed_channels = 32;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\network_statistics.h"
#include "omaha\networking\transport\transport_qos.h"

struct s_channel_rtt_information
{
    float average_rtt; // 0x00
    float rtt_deviation; // 0x04
    float rtt_field_08; // 0x08
    void * rtt_field_0C; // 0x0C
    void * rtt_field_10; // 0x10
};

struct s_channel_statistics
{
    c_network_time_statistics * stats_0; // 0x00
    c_network_time_statistics * stats_2; // 0x04
    c_network_time_statistics * stats_3; // 0x08
    c_network_window_statistics * stats_4; // 0x0C
    c_network_window_statistics * stats_5; // 0x10
};

enum e_managed_channel_state
{
    _managed_channel_state_none = 0,
    _managed_channel_state_dead = 1,
    _managed_channel_state_connecting = 2,
    _managed_channel_state_securing = 3,
    _managed_channel_state_secured = 4,
    _managed_channel_state_waiting_to_open = 5,
    _managed_channel_state_opening = 6,
    _managed_channel_state_connected = 7,
    _managed_channel_state_reopening = 8,
    _managed_channel_state_waiting_to_reopen = 9,
    k_managed_channel_state_count = 10
};

enum e_managed_channel_flags
{
    _managed_channel_flag_0 = 0,
    _managed_channel_owners_connected_bit = 1,
    _managed_channel_reconnect_bit = 2,
    _managed_channel_flag_3 = 3,
    _managed_channel_flag_4 = 4,
    _managed_channel_flag_5 = 5,
    k_managed_channel_flags_count = 6
};

enum e_secure_connection_owner_flags
{
    _secure_connection_owner_valid_bit = 0,
    k_secure_connection_owner_flags_count = 1
};

enum e_secure_connection_owner_state
{
    _secure_connection_owner_state_none = 0,
    _secure_connection_owner_state_securing = 1,
    _secure_connection_owner_state_secured = 2,
    _secure_connection_owner_state_lost = 4
};

class c_secure_connection_owner
{
public:
    c_secure_connection_owner(void);
    void update(s_transport_secure_address const * secure_address);
    void set_valid_and_secured(transport_address const * address, s_transport_secure_identifier const * secure_identifier);
    void set_valid_and_securing(transport_address const * address, s_transport_secure_identifier const * secure_identifier);
    void promote_from_securing_to_secured(void);
    void clear(void);
    bool is_valid(void) const;
    bool is_secured(void) const;
    bool is_securing(void) const;
    bool is_secured_lost(void) const;
    void get_address(transport_address * address_out) const;
    void get_secure_identifier(s_transport_secure_identifier * secure_identifier_out) const;
    char const * get_address_string(void) const;

private:
    c_flags<e_secure_connection_owner_flags, unsigned char, k_secure_connection_owner_flags_count> m_flags; // 0x00
    e_secure_connection_owner_state m_state; // 0x04
    transport_address m_address; // 0x08
    s_transport_secure_identifier m_secure_identifier; // 0x1C
}; // 0x24

class c_secure_connection_owner_manager
{
public:
    c_secure_connection_owner_manager(void);
    void initialize(c_network_message_gateway * gateway);
    void update(s_transport_secure_address const * secure_address);
    void remove_all_owners(void);
    void remove_owner(char const * reason, e_network_channel_manager_owner owner);
    void set_owner_by_address(e_network_channel_manager_owner owner, transport_address const * address, s_transport_secure_identifier const * secure_identifier);
    void add_owner(char const * reason, e_network_channel_manager_owner owner, transport_address const * address, s_transport_secure_identifier const * secure_identifier);
    bool any_owner_exists(void) const;
    bool any_owner_secured(void) const;
    bool any_secured_owner_using_address(transport_address const * address) const;
    bool any_owner_securing(void) const;
    bool owner_exists(e_network_channel_manager_owner owner) const;
    c_secure_connection_owner const * get_owner(e_network_channel_manager_owner owner) const;
    void get_secured_address_list(c_transport_address_list * address_list) const;

private:
    void clear(void);

    c_network_message_gateway * m_message_gateway; // 0x00
    s_static_array<c_secure_connection_owner, k_network_channel_manager_owner_count> m_secure_connection_owners; // 0x04
}; // 0xB8

struct s_channel_manager_owner
{
    c_network_channel_owner * owner; // 0x00
    long managed_session_index; // 0x04
}; // 0x08

struct s_channel_manager_configuration
{
    long secure_attempt_count;
    long secure_attempt_delays[8];
    long connect_attempt_count;
    long connect_attempt_delays[8];
    long background_retry_count;
    long background_retry_delays[8];
    long retry_count;
    long retry_delays[8];
    long death_recovery_time_msec;
    long heartbeat_interval_msec; // 0x94 (148)
    long activity_timeout_msec;
    long alive_timeout_0; // 0x9C (156)
    long alive_timeout_1; // 0xA0 (160)
    long minimum_active_time_msec;
    long receive_timeout_msec;
    long synchronous_minimum_active_time_msec;
    long synchronous_receive_timeout_msec;
    long maximum_connection_attempts; // 0xB4 (180)
    unsigned char pad_B8[0x124 - 0xB8];
    long statistics_period_msec;
    long statistics_window_size;
    unsigned char pad_12C[0x1A0 - 0x12C];
    float rtt_update_factor;
    unsigned char pad_1A4[0x1D8 - 0x1A4];
    long initial_packet_timeout_msec; // 0x1D8 (472)
};

struct s_managed_channel
{
    c_network_channel channel; // 0x0000
    e_managed_channel_state state; // 0x1DB0 (7600)
    unsigned long state_timestamp; // 0x1DB4 (7604)
    c_flags<e_managed_channel_flags, unsigned char, k_managed_channel_flags_count> flags; // 0x1DB8 (7608)
    c_flags<e_network_channel_manager_owner, unsigned char, k_network_channel_manager_owner_count> owner_flags; // 0x1DB9 (7609)
    short attempt_index; // 0x1DBA (7610)
    unsigned long owner_connection_identifier; // 0x1DBC (7612)
    s_transport_secure_address secure_address; // 7616 (0x1DC0)
    c_secure_connection_owner_manager secure_connection_owner_manager; // 7652
    unsigned long connected_timestamp; // 7836 (0x1E9C)
    unsigned long undesired_connection_timer_0; // 7840 (0x1EA0)
    unsigned long undesired_connection_timer_1; // 7844 (0x1EA4)
    long last_packet_slot_timestamp; // 7848 (0x1EA8)
    long bandwidth_event_counters[5]; // 7852 (0x1EAC)
    s_static_array<c_flags<long, unsigned __int64, 49>, k_network_channel_message_queue_count> message_queue_flags; // 7872
    unsigned long last_packet_received_timestamp; // 7888 (0x1ED0)
    float rtt_average; // 7892 (0x1ED4)
    float rtt_deviation; // 7896 (0x1ED8)
    float rtt_field_1EDC; // 7900 (0x1EDC)
    float rtt_field_1EE0; // 7904 (0x1EE0)
    float rtt_field_1EE4; // 7908 (0x1EE4)
    float rtt_field_1EE8; // 7912 (0x1EE8)
    long current_timeout_ms; // 7916 (0x1EEC)
    long qos_attempt_index; // 7920 (0x1EF0)
    s_transport_qos_result qos_result; // 7924 (0x1EF4)
    unsigned char pad_1F14[7960 - 7956];
    c_network_time_statistics stats_0; // 7960 (0x1F18)
    c_network_window_statistics stats_1; // 8184 (0x1FF8)
    c_network_time_statistics stats_2; // 8456 (0x2108)
    c_network_time_statistics stats_3; // 8680 (0x21E8)
    c_network_window_statistics stats_4; // 8904 (0x22C8)
    c_network_window_statistics stats_5; // 9176 (0x23D8)
}; // 9448 (0x24E8)

struct s_connectivity_badness_cache_entry
{
    s_transport_secure_address address;
    long successes;
    long failures;
};

class c_network_channel_manager_internal
{
public:
    c_network_channel_manager_internal(void);
    s_managed_channel * get_managed_channel(e_network_channel_manager_owner owner_type, long channel_index);
    s_managed_channel const * get_managed_channel(e_network_channel_manager_owner owner_type, long channel_index) const;
    s_managed_channel * find_managed_channel_by_channel(c_network_channel const * channel) const;
    long find_channel_index_by_managed_channel(s_managed_channel const * managed_channel) const;
    void update_voice_repeater_use(void);
    bool channel_desires_heartbeat(long channel_index) const;
    char const * get_managed_channel_name(long channel_index) const;
    long allocate_channel(e_network_channel_manager_owner owner_type, s_transport_secure_address const * address);
    void release_channel(long channel_index);
    bool update_channel_existence(long channel_index);
    void update_channel_secure_state(long channel_index);
    void update_channel_connection_state(long channel_index);
    void update_channel_connection_initiation(long channel_index);
    void update_channel_timeout(long channel_index);
    void update_channel_qos(long channel_index);
    void change_managed_channel_state(long channel_index, e_managed_channel_state new_state);
    bool update_undesired_connection_timers(long channel_index, e_network_channel_closure_reason reason);
    void clear_undesired_connection_timers(long channel_index);
    void clear_channel(long channel_index);
    void discard_secure_connection(long channel_index, bool a2, e_network_channel_closure_reason reason);
    void update_channel_with_secure_connection_owners(long channel_index);
    bool build_secure_connection(e_network_channel_manager_owner owner_type, bool a2, s_transport_secure_address const * secure_address, transport_address * secure_connection_address_out, s_transport_secure_identifier * secure_identifier_out) const;
    bool channel_state_allows_secure_connections(long channel_index) const;
    float get_managed_channel_rtt_deviation_sanitized(long channel_index) const;
    bool channel_connects_to_peer_in_my_squad(long channel_index) const;
    bool check_stream_channel_connections(void);
    void set_online_network_environment_flag(bool online) { m_online_network_environment = online; }
    s_managed_channel * get_managed_channel_unchecked(long channel_index) { return &m_managed_channels[channel_index]; }
    s_managed_channel const * get_managed_channel_unchecked(long channel_index) const { return &m_managed_channels[channel_index]; }
    friend class c_network_channel_manager;
    friend bool network_channel_manager_get_channel_is_connected(long channel_index);
    friend long network_channel_manager_get_last_packet_slot_timestamp(long channel_index);
    friend void network_channel_manager_set_last_packet_received_timestamp_to_present(long channel_index);
    friend void network_channel_manager_get_connection_safe_sequence_range_properties(long channel_index, long * out_range, long * out_remaining);
    friend void network_channel_manager_get_managed_channel_rtt(long channel_index, s_channel_rtt_information * out_rtt);
    friend void network_channel_manager_get_managed_channel_statistics(long channel_index, s_channel_statistics * out_stats);
    friend void network_channel_manager_set_last_packet_slot_timestamp(long channel_index, long timestamp);
    friend void network_channel_manager_set_channel_message_queue_send_count(long channel_index, long count);
    friend bool network_channel_manager_channel_message_queue_has_delayed_fragments(long channel_index);
    friend void network_channel_manager_record_event(long channel_index, e_bandwidth_event event_type);
    friend void net_disconnect_and_reconnect_all_channels(void);

private:
    c_network_channel_manager * m_parent; // 0x00
    static long const k_network_maximum_managed_channels = 32;
    c_network_link * m_link; // 0x04
    c_network_message_gateway * m_message_gateway; // 0x08
    c_network_message_handler * m_message_handler; // 0x0C
    c_network_message_type_collection const * m_message_types; // 0x10
    s_channel_manager_configuration const * m_configuration; // 0x14
    s_static_array<s_channel_manager_owner, k_network_channel_manager_owner_count> m_owners; // 0x18
    s_static_array<s_managed_channel, k_network_maximum_managed_channels> m_managed_channels; // 0x40
    bool m_online_network_environment; // 0x49D40
    unsigned char pad_49D41[0x49D48 - 0x49D41];
    c_network_time_statistics m_time_statistics; // 0x49D48
    c_static_stack<s_connectivity_badness_cache_entry, 32> m_connectivity_badness_cache; // 0x49E28
};

#endif // __NETWORK_CHANNEL_MANAGER_H__
