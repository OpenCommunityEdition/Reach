#pragma once
#ifndef __TRANSPORT_QOS_H__
#define __TRANSPORT_QOS_H__

/* ---------- headers */

#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_transport_qos_type
{
    _transport_qos_type_none = 0,
    _transport_qos_type_normal = 1,
    _transport_qos_type_broadcast = 2,
    k_transport_qos_type_count,
};

/* ---------- definitions */

struct s_transport_secure_identifier;

struct s_transport_qos_target
{
    s_transport_secure_identifier id; // 0x00
    s_transport_secure_key key; // 0x08
    s_transport_secure_address address; // 0x18
}; // 0x3C

struct s_transport_qos_result
{
    long probes_sent; // 0x00
    long probes_received; // 0x04
    long ping_msec_minimum; // 0x08
    long ping_msec_median; // 0x0C
    long m_upstream_bandwidth_bps; // 0x10
    long m_downstream_bandwidth_bps; // 0x14
    long m_data_block_size; // 0x18
    void * m_data_block; // 0x1C
}; // 0x20

/* ---------- prototypes */

extern long transport_qos_service_new(void);
extern long transport_qos_target_new(e_transport_qos_type type, long target_count, s_transport_qos_target const * targets, long qos_flags);
extern void transport_qos_delete(long qos_index);
extern bool transport_qos_is_complete(long qos_index);
extern bool transport_qos_get_result(long qos_index, long target_index, s_transport_qos_result * result_out);
extern void transport_qos_listener_set_reply_block(s_transport_secure_identifier const * session_id, bool enabled, long block_size, void const * block_data);
extern void transport_qos_listener_set_bandwidth_limit(s_transport_secure_identifier const * session_id, bool enabled, long bandwidth_limit_bps);

/* ---------- globals */

/* ---------- public code */

#endif // __TRANSPORT_QOS_H__
