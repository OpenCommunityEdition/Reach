#pragma once
#ifndef __NETWORK_BANDWIDTH_ESTIMATION_H__
#define __NETWORK_BANDWIDTH_ESTIMATION_H__

/* ---------- headers */

#include "omaha\networking\logic\network_bandwidth.h"

/* ---------- constants */

enum e_sample_peer_type
{
    _sample_peer_type_host = 0,
    _sample_peer_type_client = 1,
    _sample_peer_type_local = 2,
    k_sample_peer_type_count = 3
};

enum e_sample_client_data_type
{
    _sample_client_data_type_none = -1,
    _sample_client_data_type_loaded = 0,
    _sample_client_data_type_unloaded = 1,
    k_sample_client_data_type_count = 2
};

enum e_sample_type
{
    _sample_type_0 = 0,
    _sample_type_upstream_bandwidth = 1,
    _sample_type_latency = 2,
    _sample_type_latency_variance = 3,
    _sample_type_packet_loss = 4,
    _sample_type_congested_bandwidth = 5,
    _sample_type_congestion_variance = 6,
    _sample_type_peak_bandwidth = 7,
    k_sample_type_count = 8
};

enum
{
    k_maximum_weighted_sample_count = 32
};

/* ---------- definitions */

struct s_weighted_sample
{
    float value;  // 0x0
    float weight; // 0x4
}; // 0x8

/* ---------- prototypes */

extern float network_bandwidth_estimate_upstream_bps(float * out_reliability);
extern float network_bandwidth_estimate_upstream_congestion_variance(void);
extern float network_bandwidth_estimate_latency_ms(void);
extern float network_bandwidth_estimate_latency_variance_ms(void);
extern float network_bandwidth_estimate_packet_loss_pct(void);
extern long network_days_since(unsigned __int64 timestamp);
extern long network_weeks_since(unsigned __int64 timestamp);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BANDWIDTH_ESTIMATION_H__
