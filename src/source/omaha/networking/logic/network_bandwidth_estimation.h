#pragma once
#ifndef __NETWORK_BANDWIDTH_ESTIMATION_H__
#define __NETWORK_BANDWIDTH_ESTIMATION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern float network_bandwidth_estimate_upstream_bps(float * out_reliability);
extern float network_bandwidth_estimate_upstream_congestion_variance(void);
extern float network_bandwidth_estimate_latency_ms(void);
extern float network_bandwidth_estimate_latency_variance_ms(void);
extern float network_bandwidth_estimate_packet_loss_pct(void);
extern long network_days_since(unsigned __int64 timestamp);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BANDWIDTH_ESTIMATION_H__
