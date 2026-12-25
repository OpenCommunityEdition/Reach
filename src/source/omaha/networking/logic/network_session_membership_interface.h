#pragma once
#ifndef __NETWORK_SESSION_MEMBERSHIP_INTERFACE_H__
#define __NETWORK_SESSION_MEMBERSHIP_INTERFACE_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_network_session;
struct s_network_session_peer;
struct s_network_session_player;

/* ---------- prototypes */

extern bool network_squad_session_get_membership(
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players);
extern bool network_posse_session_get_membership(
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players);
extern bool network_group_session_get_membership(
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players);
extern bool network_interactive_session_get_membership(
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players);
extern bool network_session_get_membership(
    c_network_session const * session,
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_MEMBERSHIP_INTERFACE_H__
