#pragma once
#ifndef __NETWORK_MESSAGES_SIMULATION_DISTRIBUTED_H__
#define __NETWORK_MESSAGES_SIMULATION_DISTRIBUTED_H__

/* ---------- headers */

#include "omaha\game\game_results.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
class c_network_message_type_collection;

struct s_network_message_distributed_game_results
{
    long establishment_identifier; // 0x0
    long update_number; // 0x4
    s_game_results_incremental_update incremental_update; // 0x8
};

class c_network_message_distributed_game_results
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
    static bool compare(long message_storage_size, void * message_storage_a, void * message_storage_b);
    static void dispose(long message_storage_size, void * message_storage);
};

class c_network_message_client_wiped_game_engine_state
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

/* ---------- prototypes */

extern void network_message_types_register_simulation_distributed(c_network_message_type_collection * message_collection);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MESSAGES_SIMULATION_DISTRIBUTED_H__
