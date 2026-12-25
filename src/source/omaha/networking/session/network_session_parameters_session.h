#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_SESSION_H__
#define __NETWORK_SESSION_PARAMETERS_SESSION_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameters_generic.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_networking_join_remote_state
{
    _join_remote_state_none = 0,
    k_join_remote_state_count = 7,
    k_join_remote_state_bits = 3
};

enum e_networking_join_type
{
    _join_type_squad = 0,
    k_join_type_count = 3,
    k_join_type_bits = 2
};

enum e_network_session_class;
/* ---------- definitions */

class c_bitstream;

struct s_network_session_parameter_session_size
{
    long maximum_peer_count;
    long maximum_player_count;
};

class c_network_session_parameter_session_size :
    public c_generic_network_session_parameter_data<s_network_session_parameter_session_size>
{
public:
    long get_max_peer_count(void) const;
    long get_max_player_count(void) const;
    bool set_max_peer_count(long max_peer_count);
    bool set_max_player_count(long player_count);
    bool request_set_max_player_count(long player_count);

private:
    virtual bool handle_change_request_payload(void const * payload);
};

struct s_network_session_remote_session_join_data
{
    e_networking_join_remote_state join_state;
    e_networking_join_type join_from;
    e_networking_join_type join_to;
    e_networking_join_destination_squad join_target;
    unsigned __int64 join_nonce;
    e_transport_platform platform;
    s_transport_secure_identifier session_id;
    s_transport_secure_key session_key;
    s_transport_secure_address host_secure_address;
    c_enum<e_network_session_class, unsigned char, 0, 4> session_class;
    c_enum<e_life_cycle_join_result, char, 0, k_life_cycle_join_result_count> join_result;
    bool join_to_public_slots;
};

/* ---------- prototypes */

extern void remote_join_data_encode_function(c_bitstream * packet, void const * update_message, long update_message_size);
extern bool remote_join_data_decode_function(c_bitstream * packet, void * update_message, long update_message_size);
extern void session_size_encode_function(c_bitstream * packet, void const * update_message, long update_message_size);
extern bool session_size_decode_function(c_bitstream * packet, void * update_message, long update_message_size);
extern void life_cycle_encode_function(c_bitstream * packet, void const * update_message, long update_message_size);
extern bool life_cycle_decode_function(c_bitstream * packet, void * update_message, long update_message_size);
extern void network_active_roster_outgoing_join_request_encode_function(c_bitstream * packet, void const * update_message, long update_message_size);
extern bool network_active_roster_outgoing_join_request_decode_function(c_bitstream * packet, void * update_message, long update_message_size);
extern void network_active_roster_outgoing_join_data_encode_function(c_bitstream * packet, void const * update_message, long update_message_size);
extern bool network_active_roster_outgoing_join_data_decode_function(c_bitstream * packet, void * update_message, long update_message_size);
extern void network_active_roster_incoming_join_data_encode_function(c_bitstream * packet, void const * update_message, long update_message_size);
extern bool network_active_roster_incoming_join_data_decode_function(c_bitstream * packet, void * update_message, long update_message_size);
extern void speculative_migration_encode_function(c_bitstream * packet, void const * update_message, long update_message_size);
extern bool speculative_migration_decode_function(c_bitstream * packet, void * update_message, long update_message_size);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_SESSION_H__
