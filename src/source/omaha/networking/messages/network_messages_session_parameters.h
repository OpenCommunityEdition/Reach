#pragma once
#ifndef __NETWORK_MESSAGES_SESSION_PARAMETERS_H__
#define __NETWORK_MESSAGES_SESSION_PARAMETERS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum e_network_message_security_type
{
    _network_message_security_challenge = 0,
    _network_message_security_type_0 = _network_message_security_challenge,
    _network_message_security_response = 1,
    _network_message_security_type_1 = _network_message_security_response,
    k_network_message_security_type_count = 2
};

/* ---------- definitions */

class c_bitstream;
class c_network_message_type_collection;
enum e_network_session_parameter_type;

struct s_network_message_parameters_update
{
    s_transport_secure_identifier session_id;
    bool initial_update;
    unsigned char m_pad_09[7];
    c_flags<e_network_session_parameter_type, unsigned __int64, 53> cleared_parameters;
    c_flags<e_network_session_parameter_type, unsigned __int64, 53> updated_parameters;
    unsigned char payload[6144];
};

struct s_network_message_parameters_request
{
    s_transport_secure_identifier session_id;
    bool initial_update_received;
    unsigned char m_pad_09[7];
    unsigned __int64 change_request_parameters;
    unsigned char payload[6144];
};

struct s_network_message_security
{
    s_transport_secure_identifier session_id;
    union
    {
        unsigned char m_data_08[56 - 8];
        struct
        {
            c_enum<e_network_message_security_type, unsigned char, 0, k_network_message_security_type_count, s_default_enum_string_resolver> type;
            unsigned char m_pad_09[3];
            long challenging_peer_index;
            long challenged_peer_index;
            unsigned char salt[16];
            unsigned char hash[20];
        };
    };
};

class c_network_message_parameters_update
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
    static bool compare(long message_storage_size, void * message_storage_a, void * message_storage_b);
    static void dispose(long message_storage_size, void * message_storage);
};

class c_network_message_parameters_request
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
    static bool compare(long message_storage_size, void * message_storage_a, void * message_storage_b);
    static void dispose(long message_storage_size, void * message_storage);
};

/* ---------- prototypes */

extern void network_session_parameters_encode_update_message(c_bitstream * packet, s_network_message_parameters_update const * message);
extern bool network_session_parameters_decode_update_message(c_bitstream * packet, s_network_message_parameters_update * message);
extern bool network_session_parameters_compare_update_messages(s_network_message_parameters_update * message_a, s_network_message_parameters_update * message_b);
extern void network_session_parameters_encode_change_request_message(c_bitstream * packet, s_network_message_parameters_request const * message);
extern bool network_session_parameters_decode_change_request_message(c_bitstream * packet, s_network_message_parameters_request * message);
extern bool network_session_parameters_compare_change_request_messages(s_network_message_parameters_request * message_a, s_network_message_parameters_request * message_b);

extern void network_message_types_register_session_parameters(c_network_message_type_collection * message_collection);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MESSAGES_SESSION_PARAMETERS_H__
