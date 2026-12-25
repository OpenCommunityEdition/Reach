#pragma once
#ifndef __NETWORK_MESSAGES_TEST_H__
#define __NETWORK_MESSAGES_TEST_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_life_cycle.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
class c_network_message_type_collection;

struct s_network_message_test
{
    bool m_unknown_00;
    long m_unknown_04;
};

struct s_network_message_test_force_host_machine_name
{
    c_flags<e_life_cycle_session_type, unsigned char, k_life_cycle_session_type_count, s_default_enum_string_resolver> m_flags;
    s_static_string<64> m_machine_name;
};

class c_network_message_test
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_test_force_host_machine_name
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

/* ---------- prototypes */

extern void network_message_types_register_test(c_network_message_type_collection * message_collection);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MESSAGES_TEST_H__
