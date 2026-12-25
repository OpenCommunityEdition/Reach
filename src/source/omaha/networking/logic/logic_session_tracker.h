#pragma once
#ifndef __LOGIC_SESSION_TRACKER_H__
#define __LOGIC_SESSION_TRACKER_H__

/* ---------- headers */

#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\transport\transport_qos.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

/* ---------- definitions */

struct s_network_session_tracker_session_data
{
    char name[16]; // 0x0
    s_transport_session_description description; // 0x10
    s_transport_qos_result qos_result; // 0x4C
    unsigned char m_pad_6C[4];
    s_network_session_status_data status_data; // 0x70
    long search_query_index; // 0x12E0
    float initial_session_score; // 0x12E4
    float desirability; // 0x12E8
    unsigned char m_pad_12EC[4];
}; // 0x12F0

/* ---------- prototypes */

extern bool network_session_tracker_initialize(void);
extern void network_session_tracker_dispose(void);
extern void network_session_tracker_update(void);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_SESSION_TRACKER_H__

