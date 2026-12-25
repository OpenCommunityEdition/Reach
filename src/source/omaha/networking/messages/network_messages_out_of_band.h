#pragma once
#ifndef __NETWORK_MESSAGES_OUT_OF_BAND_H__
#define __NETWORK_MESSAGES_OUT_OF_BAND_H__

/* ---------- headers */

#include "omaha\networking\logic\network_life_cycle.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
class c_network_message_type_collection;

struct s_network_message_ping
{
    unsigned short id;
    unsigned long timestamp;
    bool request_qos;
};

struct s_network_message_pong
{
    unsigned short id;
    unsigned long timestamp;
    long m_unknown_08;
};

struct s_network_message_broadcast_search
{
    unsigned short protocol_version;
    unsigned char m_pad_02[6];
    unsigned __int64 nonce;
};

struct s_network_message_broadcast_reply
{
    unsigned short protocol_version;
    unsigned char m_pad_02[6];
    unsigned __int64 nonce;
    s_network_session_status_data status;
};

class c_network_message_ping
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_pong
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_broadcast_search
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_broadcast_reply
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

/* ---------- prototypes */

extern void network_message_types_register_out_of_band(c_network_message_type_collection * message_collection);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MESSAGES_OUT_OF_BAND_H__
