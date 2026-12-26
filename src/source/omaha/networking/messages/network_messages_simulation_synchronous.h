#pragma once
#ifndef __NETWORK_MESSAGES_SIMULATION_SYNCHRONOUS_H__
#define __NETWORK_MESSAGES_SIMULATION_SYNCHRONOUS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\player_control.h"
#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\messages\network_messages_simulation.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\simulation\simulation_view.h"

/* ---------- constants */

enum e_network_synchronous_playback_control
{
    k_network_synchronous_playback_control_count = 2
};

enum e_network_message_synchronous_join_catchup_source
{
    _network_message_synchronous_join_catchup_source_from_client = 0,
    _network_message_synchronous_join_catchup_source_from_host = 1,
    k_network_message_synchronous_join_catchup_source_count = 2
};

enum e_network_message_synchronous_join_catchup_type
{
    _network_message_synchronous_join_catchup_type_reset = 0,
    _network_message_synchronous_join_catchup_type_request_simulation_update_history_range = 1,
    _network_message_synchronous_join_catchup_type_request_simulation_updates = 2,
    _network_message_synchronous_join_catchup_type_notify_expected_simulation_updates = 3,
    _network_message_synchronous_join_catchup_type_response_simulation_update_history_range = 4,
    _network_message_synchronous_join_catchup_type_simulation_update = 5,
    k_network_message_synchronous_join_catchup_type_count = 6
};

/* ---------- definitions */

class c_bitstream;
class c_network_message_type_collection;

class c_network_message_synchronous_update
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
    static bool compare(long message_storage_size, void * message1_storage, void * message2_storage);
    static void dispose(long message_storage_size, void * message_storage);
};

class c_network_message_synchronous_playback_control
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_synchronous_actions
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
    static bool compare(long message_storage_size, void * message1_storage, void * message2_storage);
    static void dispose(long message_storage_size, void * message_storage);
};

class c_network_message_synchronous_acknowledge
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_synchronous_join_catchup
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
    static bool compare(long message_storage_size, void * message1_storage, void * message2_storage);
    static void dispose(long message_storage_size, void * message_storage);
};

struct s_network_message_synchronous_update
{
    simulation_update update; // 0x0
    s_simulation_update_metadata metadata; // 0x7D48
};

struct s_network_message_synchronous_playback_control
{
    e_network_synchronous_playback_control type;
    long identifier;
    long update_number;
};

struct s_network_message_synchronous_actions
{
    long action_number;
    long current_update_number;
    unsigned long valid_user_mask;
    s_static_array<s_player_action, 4> actions;
};

struct s_network_message_synchronous_acknowledge
{
    long current_update_number;
};

struct s_network_message_synchronous_join_catchup
{
    c_enum<e_network_message_synchronous_join_catchup_source, unsigned char, 0, k_network_message_synchronous_join_catchup_source_count, s_default_enum_string_resolver> m_source;
    c_enum<e_network_message_synchronous_join_catchup_type, unsigned char, 0, k_network_message_synchronous_join_catchup_type_count, s_default_enum_string_resolver> m_type;
    unsigned char m_pad_02[0x04 - 0x02];
    s_simulation_update_range simulation_update_range;
    long simulation_update_number;
    long m_encoded_size;
    void * m_buffer;
};

/* ---------- prototypes */

extern void network_message_types_register_simulation_synchronous(c_network_message_type_collection * message_collection);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MESSAGES_SIMULATION_SYNCHRONOUS_H__
