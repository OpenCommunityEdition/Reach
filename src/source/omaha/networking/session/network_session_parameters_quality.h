#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_QUALITY_H__
#define __NETWORK_SESSION_PARAMETERS_QUALITY_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\session\network_session_parameters_base.h"
#include "omaha\networking\session\network_session_parameters_generic.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

struct s_network_quality_live_for_all_peers
{
    void clear(void);

    s_static_array<s_network_quality_live, 16> peers;
};

struct s_network_quality_change_request_payload
{
    long peer_index;
    s_network_quality_live quality;
};

struct s_network_session_parameter_scoreboard_quality
{
    void initialize(void);

    s_static_array<float, 16> peer_quality;
};

class c_network_session_parameter_live_quality :
    public c_generic_network_session_parameter<s_network_quality_live_for_all_peers>
{
public:
    c_network_session_parameter_live_quality(void);
    virtual void notify_clear(void);

private:
    virtual void get_change_request_payload(long peer_index, long leader_peer_index, void * payload_out) const;
    virtual long get_change_request_payload_size(void) const;
    virtual bool handle_change_request_payload(void const * payload);
    virtual void validate_buffer(long size, void const * buffer, void * old_buffer, void * new_buffer);
    void clear_internal(void);
};

/* ---------- prototypes */

extern void network_quality_encode_update_function(c_bitstream * packet, void const * payload, long payload_bytes);
extern bool network_quality_decode_update_function(c_bitstream * packet, void * payload, long payload_bytes);
extern bool network_quality_compare_update_function(void * old_update_message, void * new_update_message, long update_message_size);
extern void network_quality_encode_change_request_function(c_bitstream * packet, void const * payload, long payload_bytes);
extern bool network_quality_decode_change_request_function(c_bitstream * packet, void * payload, long payload_bytes);
extern bool network_quality_compare_change_request_function(void * old_update_message, void * new_update_message, long update_message_size);
extern void session_parameter_network_quality_request_change(c_network_session_parameter_live_quality * parameter, s_network_quality_live const * quality, long peer_index);
extern void scoreboard_quality_encode_function(c_bitstream * packet, void const * payload, long payload_bytes);
extern bool scoreboard_quality_decode_function(c_bitstream * packet, void * payload, long payload_bytes);
extern bool scoreboard_quality_compare_function(void * old_update_message, void * new_update_message, long update_message_size);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_QUALITY_H__
