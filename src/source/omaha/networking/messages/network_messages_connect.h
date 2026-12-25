#pragma once
#ifndef __NETWORK_MESSAGES_CONNECT_H__
#define __NETWORK_MESSAGES_CONNECT_H__

/* ---------- headers */

#include "omaha\networking\delivery\network_channel.h"

/* ---------- constants */

enum e_network_connect_refuse_reason
{
    _network_connect_refuse_reason_none = 0,
    _network_connect_refuse_reason_invalid_channel_flags,
    _network_connect_refuse_reason_old_identifier,
    _network_connect_refuse_reason_unknown_stranger,
    _network_connect_refuse_reason_security_failed,
    _network_connect_refuse_reason_too_many_channels,
    _network_connect_refuse_reason_session_failed_to_add,
    _network_connect_refuse_reason_invalid_topology,
    k_network_connect_refuse_reason_count
};

/* ---------- definitions */

class c_bitstream;
class c_network_message_type_collection;

struct s_network_message_connect_request
{
    unsigned long identifier;
    unsigned long flags;
};

struct s_network_message_connect_refuse
{
    unsigned long identifier;
    long reason;
};

struct s_network_message_connect_establish
{
    unsigned long identifier;
    unsigned long remote_identifier;
};

struct s_network_message_connect_closed
{
    unsigned long identifier;
    unsigned long m_unknown_04;
    e_network_channel_closure_reason reason;
};

class c_network_message_connect_request
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_connect_refuse
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_connect_establish
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_connect_closed
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

/* ---------- prototypes */

extern void network_message_types_register_connect(c_network_message_type_collection * message_collection);
extern char const * network_message_connect_refuse_get_reason_string(long reason);

/* ---------- globals */

extern char const * k_connect_refuse_reason_strings[k_network_connect_refuse_reason_count];

/* ---------- public code */

#endif // __NETWORK_MESSAGES_CONNECT_H__
