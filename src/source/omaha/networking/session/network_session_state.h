#pragma once
#ifndef __NETWORK_SESSION_STATE_H__
#define __NETWORK_SESSION_STATE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_host.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_network_session_state
{
    _network_session_state_none = 0,
    _network_session_state_peer_creating = 1,
    _network_session_state_peer_joining = 2,
    _network_session_state_peer_join_abort = 3,
    _network_session_state_peer_established = 4,
    _network_session_state_peer_leaving = 5,
    _network_session_state_host_established = 6,
    _network_session_state_host_disband = 7,
    _network_session_state_host_handoff = 8,
    _network_session_state_host_reestablish = 9,
    _network_session_state_election = 10,
    k_network_session_state_count
};

enum e_network_session_find_host_flags
{
    _network_session_find_host_0 = 0,
    _network_session_find_host_leaving_bit = 1,
    k_network_session_find_host_flag_count = 2
};

enum e_network_session_find_host_log_level
{
    _network_session_find_host_log_none = 0,
    _network_session_find_host_log_summary = 1,
    _network_session_find_host_log_normal = 2,
    k_network_session_find_host_log_level_count
};

enum e_peer_reestablish_state
{
    _peer_reestablish_state_none = 0,
};

enum e_network_join_refuse_reason
{
    _network_join_refuse_reason_none = 0,
    _network_join_refuse_reason_4 = 4,
    _network_join_refuse_reason_7 = 7,
    _network_join_refuse_reason_8 = 8,
    _network_join_refuse_reason_9 = 9,
    _network_join_refuse_reason_10 = 10,
    _network_join_refuse_reason_11 = 11,
    _network_join_refuse_reason_17 = 17,
    _network_join_refuse_reason_18 = 18,
    _network_join_refuse_reason_20 = 20,
    _network_join_refuse_reason_21 = 21,
    _network_join_refuse_reason_25 = 25,
    _network_join_refuse_reason_26 = 26,
    _network_join_refuse_reason_27 = 27,
    _network_join_refuse_reason_30 = 30,
    _network_join_refuse_reason_31 = 31,
    _network_join_refuse_reason_32 = 32,
    _network_join_refuse_reason_35 = 35,
    k_network_join_refuse_reason_count = 36
};

enum e_network_election_refuse_reason
{
    _network_election_refuse_reason_none = 0,
    _network_election_refuse_reason_1 = 1,
    _network_election_refuse_reason_2 = 2,
    _network_election_refuse_reason_3 = 3,
    _network_election_refuse_reason_4 = 4,
    _network_election_refuse_reason_5 = 5,
    _network_election_refuse_reason_6 = 6,
    _network_election_refuse_reason_8 = 8,
    _network_election_refuse_reason_9 = 9,
    _network_election_refuse_reason_10 = 10,
    k_network_election_refuse_reason_count
};

/* ---------- definitions */

struct s_network_session_find_host_results
{
    s_network_session_find_host_results(void);
    void clear(void);
    long get_best_host_peer_index(void);
    c_static_stack<s_network_session_find_host_per_peer_result, 16> per_peer_results;
    long active_factor_count;
    long m_field_108;
};

struct s_network_election_decision
{
    s_transport_secure_address host_address;
    long current_peer_count;
    s_transport_secure_address current_peers[16];
    unsigned long disconnected_peers;
    unsigned long peer_masks[16];
};

extern void dump_election_decision(s_network_election_decision const * decision, unsigned long mask_a, unsigned long mask_b);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline s_network_session_find_host_results::s_network_session_find_host_results(void)
{
    clear();
}

inline void s_network_session_find_host_results::clear(void)
{
    memset(this, 0, sizeof(*this));
}

#endif // __NETWORK_SESSION_STATE_H__
