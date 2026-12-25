#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_VOICE_H__
#define __NETWORK_SESSION_PARAMETERS_VOICE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\players.h"
#include "omaha\networking\session\network_session_parameters_generic.h"

/* ---------- constants */

enum
{
    k_maximum_surplus_outgoing_voice_streams = 500,
    k_maximum_outgoing_voice_stream_deficit = 64,
    k_surplus_outgoing_voice_streams_bits = 9,
    k_outgoing_voice_stream_deficit_bits = 7,
    k_voice_repeater_streams_to_send_bits = 7
};

/* ---------- definitions */

class c_bitstream;

struct s_peer_voice_repeater_configuration_host_outputs
{
    void clear(void);

    long voice_repeater_peer_index_to_use;
    long voice_repeater_streams_to_send;
};

struct s_peer_voice_repeater_configuration_peer_outputs
{
    long deficit_in_outgoing_voice_streams;
    long outgoing_voice_streams_blocked_by_connectivity;
    long surplus_outgoing_voice_streams;
};

struct s_peer_voice_repeater_configuration
{
    s_peer_voice_repeater_configuration_host_outputs host_outputs;
    s_peer_voice_repeater_configuration_peer_outputs peer_outputs;
};

struct s_voice_repeater_configuration
{
    void clear(void);

    s_static_array<s_peer_voice_repeater_configuration, k_network_maximum_machines_per_session> peers;
};

struct s_voice_repeater_configuration_update_payload
{
    long client_peer_index;
    s_peer_voice_repeater_configuration_host_outputs host_outputs;
};

struct s_voice_repeater_configuration_change_request_payload
{
    long peer_index;
    s_peer_voice_repeater_configuration_peer_outputs peer_outputs;
};

class c_network_session_parameter_voice :
    public c_generic_network_session_parameter<s_voice_repeater_configuration>
{
public:
    c_network_session_parameter_voice(void);

    virtual void notify_clear(void);

private:
    virtual void get_update_payload(long peer_index, void * payload_out) const;
    virtual long get_update_payload_size(void) const;
    virtual bool handle_update_payload(void const * payload);
    virtual void get_change_request_payload(long peer_index, long payload_size, void * payload_out) const;
    virtual long get_change_request_payload_size(void) const;
    virtual bool handle_change_request_payload(void const * payload);
    virtual void validate_buffer(long size, void const * buffer, void * old_buffer, void * new_buffer);
    void clear_internal(void);
};

/* ---------- prototypes */

extern void voice_repeater_encode_update_function(c_bitstream * packet, void const * payload, long payload_bytes);
extern bool voice_repeater_decode_update_function(c_bitstream * packet, void * payload, long payload_bytes);
extern void voice_repeater_encode_change_request_function(c_bitstream * packet, void const * payload, long payload_bytes);
extern bool voice_repeater_decode_change_request_function(c_bitstream * packet, void * payload, long payload_bytes);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_VOICE_H__
