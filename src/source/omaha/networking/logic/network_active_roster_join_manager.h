#pragma once
#ifndef __NETWORK_ACTIVE_ROSTER_JOIN_MANAGER_H__
#define __NETWORK_ACTIVE_ROSTER_JOIN_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

enum e_network_active_roster_outgoing_join_update_type;

/* ---------- definitions */

class c_bitstream;
struct s_network_active_roster_incoming_join_session_data;
struct s_network_active_roster_outgoing_join_request;
struct s_network_active_roster_outgoing_join_session_data;

struct s_network_active_roster_outgoing_join_request
{
    s_network_active_roster_outgoing_join_request(void);

    unsigned __int64 m_data[4];
};

struct s_network_active_roster_outgoing_join_session_data
{
    s_network_active_roster_outgoing_join_session_data(void);

    unsigned __int64 m_data[596];
};

struct s_network_active_roster_incoming_join_session_data
{
    s_network_active_roster_incoming_join_session_data(void);

    unsigned char state;
    unsigned char m_pad_01[3];
    long m_unknown_04;
    unsigned char failure_type;
    unsigned char m_pad_09[3];
}; // 0x0C

/* ---------- prototypes */

extern void network_active_roster_incoming_join_data_encode(c_bitstream * packet, s_network_active_roster_incoming_join_session_data const * join_data);
extern bool network_active_roster_incoming_join_data_decode(c_bitstream * packet, s_network_active_roster_incoming_join_session_data * join_data);
extern void network_active_roster_outgoing_join_request_encode(c_bitstream * packet, s_network_active_roster_outgoing_join_request const * join_request);
extern bool network_active_roster_outgoing_join_request_decode(c_bitstream * packet, s_network_active_roster_outgoing_join_request * join_request);
extern void network_active_roster_outgoing_join_data_encode(c_bitstream * packet, s_network_active_roster_outgoing_join_session_data const * join_data);
extern bool network_active_roster_outgoing_join_data_decode(c_bitstream * packet, s_network_active_roster_outgoing_join_session_data * join_data);
extern void network_active_roster_join_manager_notify_outgoing_join(void);

extern bool network_active_roster_outgoing_join_in_progress(s_network_active_roster_outgoing_join_session_data * session_data_out, e_network_active_roster_outgoing_join_update_type * update_type_out);
extern void network_active_roster_outgoing_join_request_cancel(void);
extern bool network_active_roster_incoming_join_in_progress(s_network_active_roster_incoming_join_session_data * session_data_out);
extern bool network_active_roster_join_manager_initialize(void);
extern void network_active_roster_join_manager_dispose(void);
extern void network_active_roster_join_manager_update(void);

extern char const * network_active_roster_join_manager_get_incoming_status_string(void);
extern char const * network_active_roster_join_manager_get_outgoing_status_string(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_ACTIVE_ROSTER_JOIN_MANAGER_H__
