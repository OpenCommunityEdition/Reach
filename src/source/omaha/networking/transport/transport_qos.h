#pragma once
#ifndef __TRANSPORT_QOS_H__
#define __TRANSPORT_QOS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_transport_qos_result
{
    unsigned char m_pad_00[0x10];
    long m_upstream_bandwidth_bps; // 0x10
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TRANSPORT_QOS_H__
