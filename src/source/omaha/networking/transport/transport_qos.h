#pragma once
#ifndef __TRANSPORT_QOS_H__
#define __TRANSPORT_QOS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_transport_qos_result
{
    unsigned char m_pad_00[0x0C];
    long ping_msec_median; // 0x0C
    long m_upstream_bandwidth_bps; // 0x10
    long m_downstream_bandwidth_bps; // 0x14
    long m_data_block_size; // 0x18
    void * m_data_block; // 0x1C
}; // 0x20

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TRANSPORT_QOS_H__
