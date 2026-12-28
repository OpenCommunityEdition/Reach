#pragma once
#ifndef __NETWORK_ACTIVE_ROSTER_JOIN_MANAGER_H__
#define __NETWORK_ACTIVE_ROSTER_JOIN_MANAGER_H__

/* ---------- headers */

#include "omaha\cseries\cseries_strings.h"

/* ---------- constants */

enum e_network_active_roster_outgoing_join_update_type;

enum e_network_active_roster_incoming_join_state
{
    _network_active_roster_incoming_join_state_0 = 0,
    _network_active_roster_incoming_join_state_1 = 1,
    _network_active_roster_incoming_join_state_2 = 2,
    _network_active_roster_incoming_join_state_3 = 3,
    k_network_active_roster_incoming_join_state_count = 4
};

enum e_network_active_roster_incoming_join_failure_type
{
    _network_active_roster_incoming_join_failure_type_0 = 0,
    _network_active_roster_incoming_join_failure_type_1 = 1,
    _network_active_roster_incoming_join_failure_type_2 = 2,
    _network_active_roster_incoming_join_failure_type_3 = 3,
    _network_active_roster_incoming_join_failure_type_4 = 4,
    k_network_active_roster_incoming_join_failure_type_count = 5
};

enum e_network_active_roster_outgoing_join_state
{
    _network_active_roster_outgoing_join_state_0 = 0,
    _network_active_roster_outgoing_join_state_1 = 1,
    _network_active_roster_outgoing_join_state_2 = 2,
    _network_active_roster_outgoing_join_state_3 = 3,
    _network_active_roster_outgoing_join_state_4 = 4,
    _network_active_roster_outgoing_join_state_5 = 5,
    _network_active_roster_outgoing_join_state_6 = 6,
    k_network_active_roster_outgoing_join_state_count = 7
};

enum e_network_active_roster_outgoing_join_failure_type
{
    _network_active_roster_outgoing_join_failure_type_0 = 0,
    _network_active_roster_outgoing_join_failure_type_1 = 1,
    _network_active_roster_outgoing_join_failure_type_2 = 2,
    _network_active_roster_outgoing_join_failure_type_3 = 3,
    _network_active_roster_outgoing_join_failure_type_4 = 4,
    _network_active_roster_outgoing_join_failure_type_5 = 5,
    _network_active_roster_outgoing_join_failure_type_6 = 6,
    _network_active_roster_outgoing_join_failure_type_7 = 7,
    k_network_active_roster_outgoing_join_failure_type_count = 8
};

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
extern bool network_active_roster_outgoing_join_request_set(unsigned __int64 const * xuid, c_static_string<16> * gamertag);
extern bool network_active_roster_incoming_join_in_progress(s_network_active_roster_incoming_join_session_data * session_data_out);
extern bool network_active_roster_join_manager_initialize(void);
extern void network_active_roster_join_manager_dispose(void);
extern void network_active_roster_join_manager_update(void);

extern char const * network_active_roster_join_manager_get_incoming_status_string(void);
extern char const * network_active_roster_join_manager_get_outgoing_status_string(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_ACTIVE_ROSTER_JOIN_MANAGER_H__
