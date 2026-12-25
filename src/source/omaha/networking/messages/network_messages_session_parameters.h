#pragma once
#ifndef __NETWORK_MESSAGES_SESSION_PARAMETERS_H__
#define __NETWORK_MESSAGES_SESSION_PARAMETERS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\transport\transport_security.h"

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

struct s_network_message_parameters_update
{
    s_transport_secure_identifier session_id;
    unsigned char m_data_08[6176 - 8];
};

struct s_network_message_parameters_request
{
    s_transport_secure_identifier session_id;
    unsigned char m_data_08[6168 - 8];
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

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MESSAGES_SESSION_PARAMETERS_H__
