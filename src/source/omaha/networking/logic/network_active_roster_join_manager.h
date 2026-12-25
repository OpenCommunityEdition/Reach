#pragma once
#ifndef __NETWORK_ACTIVE_ROSTER_JOIN_MANAGER_H__
#define __NETWORK_ACTIVE_ROSTER_JOIN_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_network_active_roster_incoming_join_session_data
{
    s_network_active_roster_incoming_join_session_data(void);

    unsigned char state;
    unsigned char m_pad_01[7];
    unsigned char failure_type;
    unsigned char m_pad_09[3];
}; // 0x0C

/* ---------- prototypes */

extern bool network_active_roster_incoming_join_in_progress(s_network_active_roster_incoming_join_session_data * session_data_out);
extern bool network_active_roster_join_manager_initialize(void);
extern void network_active_roster_join_manager_dispose(void);
extern void network_active_roster_join_manager_update(void);

extern char const * network_active_roster_join_manager_get_incoming_status_string(void);
extern char const * network_active_roster_join_manager_get_outgoing_status_string(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_ACTIVE_ROSTER_JOIN_MANAGER_H__

