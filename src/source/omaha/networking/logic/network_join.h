#pragma once
#ifndef __NETWORK_JOIN_H__
#define __NETWORK_JOIN_H__

/* ---------- headers */

#include "omaha\main\main_game.h"

/* ---------- constants */

enum e_network_session_class;

enum e_network_join_squad_join_source
{
    _network_join_squad_join_source_none = 0,
    k_network_join_squad_join_source_count
};

enum e_life_cycle_join_result
{
    _life_cycle_join_result_none = 0,
    _life_cycle_join_result_in_progress = 1,
    _life_cycle_join_result_generic_error = 2,
    k_life_cycle_join_result_count = 21
};

enum e_networking_join_destination_squad
{
    _join_destination_target = 0,
    _join_destination_posse = 1,
    _join_destination_group = 2,
    k_join_destination_count = 3,
    k_join_destination_bits = 2
};

/* ---------- definitions */

struct s_transport_secure_identifier;
struct s_transport_secure_key;
struct s_transport_secure_address;
struct s_group_session_join_request_payload;

/* ---------- prototypes */

extern bool network_join_is_any_join_in_progress(void);

extern e_network_join_queue_mode network_join_get_join_queue_mode(void);
extern bool network_join_is_join_to_squad_in_progress(void);
extern bool network_join_to_remote_squad(
    e_network_join_squad_join_source join_source,
    bool join_squad,
    bool join_from_recruiting,
    bool join_to_public_slots,
    e_network_session_class session_class,
    s_transport_secure_identifier const * session_id,
    s_transport_secure_key const * session_key,
    s_transport_secure_address const * host_address);
extern bool network_join_is_any_join_in_progress_or_join_queue_active(void);
extern bool network_join_is_leaving_or_will_leave_posse(void);
extern bool network_join_is_leaving_or_will_leave_group(void);
extern void network_join_leave_posse_session_and_swap_if_necessary(e_networking_join_destination_squad destination_squad);
extern void network_join_leave_group_session_and_swap_if_necessary(e_networking_join_destination_squad group_to_leave);
extern long network_join_number_of_joins_in_queue(void);
extern e_life_cycle_join_result network_join_get_squad_join_result(e_network_join_squad_join_source join_source);
extern void network_join_clear_squad_join_result(e_network_join_squad_join_source join_source);
extern e_life_cycle_join_result network_join_get_join_result(void);
extern void network_join_clear_join_result(void);
extern void network_join_local_squad_to_local_posse(void);
extern void network_join_local_posse_to_local_group(void);
extern void network_join_posse_to_remote_posse(s_transport_secure_identifier const * session_id, s_transport_secure_key const * session_key, s_transport_secure_address const * host_address);
extern void network_join_group_to_remote_group(
    s_transport_secure_identifier const * session_id,
    s_transport_secure_key const * session_key,
    s_transport_secure_address const * host_address,
    s_group_session_join_request_payload const * join_payload);
extern void network_join_update(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_JOIN_H__
