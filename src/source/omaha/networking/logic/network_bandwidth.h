#pragma once
#ifndef __NETWORK_BANDWIDTH_H__
#define __NETWORK_BANDWIDTH_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\transport\transport.h"

/* ---------- constants */

enum e_network_quality_context
{
    _network_quality_context_none = -1,
    _network_quality_context_buddies = 0,
    _network_quality_context_matchmaking = 1,
    k_network_quality_context_count = 2
};

enum e_badness_type
{
    _badness_type_host = 0,
    _badness_type_client = 1,
    _badness_type_connectivity = 2,
    _badness_type_speculative_host_migration = 3,
    _badness_type_bridging = 4,
    _badness_type_cheating = 5,
    _badness_type_idle_controller = 6,
    _badness_type_host_throttling_downstream = 7,
    k_badness_type_count = 8
};

enum e_bandwidth_measurement_type
{
    _bandwidth_measurement_type_none = -1,
    _bandwidth_measurement_type_constrained = 0,
    _bandwidth_measurement_type_unconstrained = 1,
    k_bandwidth_measurement_type_count = 2
};

/* ---------- definitions */

class c_bitstream;
class c_network_channel_manager;
struct s_transport_qos_result;

template<long k_maximum_count>
class c_static_string;

struct s_network_quality_context_string_resolver
{
    static void to_string(e_network_quality_context value, c_static_string<64> * out_string);
};

struct s_badness_type_string_resolver
{
    static void to_string(e_badness_type value, c_static_string<64> * out_string);
};

struct s_network_quality_estimated
{
    void sanitize_for_encode(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool compare_and_sanitize(s_network_quality_estimated * other) const;

    long m_estimated_upstream_bps;                 // 0x00
    float m_estimated_upstream_bps_reliability;    // 0x04
    float m_estimated_upstream_congestion_variance;// 0x08
    long m_estimated_latency_ms;                   // 0x0C
    long m_estimated_latency_variance_ms;          // 0x10
    float m_estimated_packet_loss_pct;             // 0x14
    float m_connectivity_badness_pct;              // 0x18
    float m_host_badness_pct;                      // 0x1C
    float m_client_badness_pct;                    // 0x20
}; // 0x24 (36 B)

struct s_network_quality_live
{
    void sanitize_for_encode(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool compare_and_sanitize(s_network_quality_live * other) const;

    long m_current_upstream_congestion_bps;       // 0x00
    float m_current_average_latency_ms;           // 0x04
    float m_current_average_latency_variance_ms;  // 0x08
    float m_current_average_packet_loss_pct;      // 0x0C
}; // 0x10 (16 B)

struct s_network_quality
{
    void sanitize_for_encode(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool compare_and_sanitize(s_network_quality * other) const;

    s_network_quality_live m_live;           // 0x00
    s_network_quality_estimated m_estimated; // 0x10
}; // 0x34 (52 B)

struct s_measurement_metadata
{
    bool valid(void);

    __int64 m_timestamp; // 0x00
    long m_duration_sec; // 0x08
    long m_unknown_0C;   // 0x0C
}; // 0x10 (16 B)

struct s_latency_measurement
{
    bool valid(void);

    long m_unknown_00;
    long m_unknown_04;
    long m_latency_variance_ms;
}; // 0x0C (12 B)

struct s_packet_loss_measurement
{
    bool valid(void);

    float m_unknown_00; // 0x00
    float m_unknown_04; // 0x04
}; // 0x08 (8 B)

struct s_bandwidth_host_measurement
{
    bool valid(void);

    s_measurement_metadata m_metadata;     // 0x00
    long m_unknown_10;                     // 0x10
    long m_unknown_14;                     // 0x14
    long m_highest_bps;                    // 0x18
    long m_congested_bps;                  // 0x1C
    long m_channel_max_count;              // 0x20
    long m_latency_last_stable_average;    // 0x24
    s_latency_measurement m_latency;       // 0x28
    s_packet_loss_measurement m_packet_loss;// 0x34
    long m_host_badness;                   // 0x3C
    unsigned char m_pad_40[0x08];          // 0x40
}; // 0x48 (72 B)

struct s_bandwidth_client_measurement
{
    bool valid(void);

    s_measurement_metadata m_metadata;       // 0x00
    s_latency_measurement m_latency_0;       // 0x10
    s_packet_loss_measurement m_packet_loss_0;// 0x1C
    s_latency_measurement m_latency_1;       // 0x24
    s_packet_loss_measurement m_packet_loss_1;// 0x30
    unsigned char m_pad_38[0x08];            // 0x38
}; // 0x40 (64 B)

struct s_bandwidth_local_measurement
{
    __int64 m_timestamp;                 // 0x00
    long m_upstream_bandwidth_bps;       // 0x08
    e_online_nat_type m_nat_type;        // 0x0C
    long m_wireless;                     // 0x10
    unsigned char m_pad_14[0x0C];        // 0x14
}; // 0x20 (32 B)

struct s_network_quality_context_statistics
{
    s_static_array<c_static_stack<s_bandwidth_host_measurement, 16>, 2> m_host_measurements; // 0x000
    c_static_stack<s_bandwidth_client_measurement, 8> m_client_measurements;                 // 0x910
    c_big_flags<128> m_client_badness_history;                                               // 0xB18
    c_big_flags<128> m_host_badness_history;                                                 // 0xB28
    c_big_flags<128> m_speculative_migration_badness_history;                                // 0xB38
    c_big_flags<256> m_bridging_badness_history;                                             // 0xB48
    c_big_flags<128> m_idle_controller_badness_history;                                      // 0xB68
    c_big_flags<64> m_host_throttling_downstream_badness_history;                            // 0xB78
    c_big_flags<64> m_reserved_badness_history;                                              // 0xB80
}; // 0xB88 (2952 B)

struct s_network_quality_statistics
{
    s_static_array<s_network_quality_context_statistics, 2> m_context_statistics; // 0x0000
    c_static_stack<s_bandwidth_local_measurement, 32> m_local_measurements;       // 0x1710
    bool m_qos_connection_change_detected;                                        // 0x1B18
    unsigned char m_pad_1B19[0x07];                                               // 0x1B19
    __int64 m_qos_connection_change_timestamp;                                    // 0x1B20
    c_big_flags<128> m_connectivity_badness_history;                              // 0x1B28
    c_big_flags<128> m_cheating_badness_history;                                  // 0x1B38
    c_big_flags<128> m_reserved_badness_history;                                  // 0x1B48
    unsigned char m_pad_1B58[0x08];                                               // 0x1B58
}; // 0x1B60 (7008 B)

struct s_bandwidth_configuration
{
    unsigned char m_pad_00[0x20];                  // 0x000
    long m_minimum_tracking_duration_msec;         // 0x020
    long m_recent_measurement_days;                // 0x024
    unsigned char m_pad_28[0x3E4 - 0x28];          // 0x028
    long m_qos_change_min_delta_bps;               // 0x3E4
    float m_qos_change_old_std_dev_factor;         // 0x3E8
    float m_qos_change_new_std_dev_factor;         // 0x3EC
}; // 0x3F0

/* ---------- prototypes */

extern bool network_bandwidth_initialize(c_network_channel_manager * channel_manager, s_bandwidth_configuration const * configuration);
extern void network_bandwidth_dispose(void);
extern void network_bandwidth_update(void);
extern void network_bandwidth_set_quality_statistics_from_LSP(s_network_quality_statistics const * statistics, bool force);
extern bool network_bandwidth_has_quality_statistics_from_LSP(void);
extern s_network_quality_statistics const * network_bandwidth_get_quality_statistics(void);
extern s_network_quality const * network_bandwidth_get_quality(void);
extern void network_bandwidth_set_online_network_environment(bool online);
extern bool network_bandwidth_get_online_network_environment(void);
extern void network_bandwidth_notify_live_service_qos_measurement(s_transport_qos_result const * qos_result);
extern void network_bandwidth_notify_local_machine_selected_as_matchmaking_game_host(void);
extern void network_bandwidth_record_badness(e_badness_type badness_type, bool bad, long num_bits, e_network_quality_context quality_context, char const * reason);
extern void network_bandwidth_record_speculative_host_migration_count(long count);
extern void network_bandwidth_quality_statistics_dump(void);
extern void network_bandwidth_quality_statistics_clear(void);
extern void network_bandwidth_quality_set_connection_badness_history(bool bad, short num_bits);
extern void network_bandwidth_quality_set_squad_client_badness_history(bool bad, short num_bits);
extern void network_bandwidth_quality_set_squad_bridging_badness_history(bool bad, short num_bits);
extern void network_bandwidth_quality_set_squad_host_badness_history(bool bad, short num_bits);
extern void network_bandwidth_quality_set_squad_speculative_migration_badness_history(bool bad, short num_bits);
extern void network_bandwidth_quality_set_group_client_badness_history(bool bad, short num_bits);
extern void network_bandwidth_quality_set_group_host_badness_history(bool bad, short num_bits);
extern void network_bandwidth_quality_set_group_speculative_migration_badness_history(bool bad, short num_bits);
extern void network_bandwidth_quality_set_group_bridging_badness_history(bool bad, short num_bits);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BANDWIDTH_H__
