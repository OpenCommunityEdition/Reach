#pragma once
#ifndef __NETWORK_BANDWIDTH_DESIRES_H__
#define __NETWORK_BANDWIDTH_DESIRES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_channel_bandwidth_desires
{
    void add(s_channel_bandwidth_desires const * desires);
    void scale(float scale_factor);
    float get_approximate_quality(long bits) const;
    long get_bits_required_to_reach_quality(float quality) const;
};

/* ---------- prototypes */

extern void network_bandwidth_desires_set(long channel_index, s_channel_bandwidth_desires const * desires);
extern s_channel_bandwidth_desires const * network_bandwidth_desires_get(long channel_index);
extern void network_bandwidth_desires_clear(long channel_index);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BANDWIDTH_DESIRES_H__

