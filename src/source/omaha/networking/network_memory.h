#pragma once
#ifndef __NETWORK_MEMORY_H__
#define __NETWORK_MEMORY_H__

/* ---------- headers */

/* ---------- constants */

enum e_network_memory_block
{
    _network_memory_block_replication_event_payload = 5,
    _network_memory_block_replication_control_motion = 8,
    _network_memory_block_replication_control_prediction = 9,
    _network_memory_block_forward_simulation_queue_element = 10,
    _network_memory_block_forward_simulation_object_glue = 11,
    _network_memory_block_forward_object_glue_element = 11,
    _network_memory_block_simulation_entity_creation = 14,
    _network_memory_block_simulation_entity_state = 15,
    _network_memory_block_simulation_event = 16,
    _network_memory_block_simulation_queue_element = 17,
};

/* ---------- definitions */

class c_network_link;
class c_network_message_type_collection;
class c_network_message_gateway;
class c_network_message_handler;
class c_network_channel_manager;
class c_network_session;
class c_network_session_manager;
class c_network_session_parameter_type_collection;

/* ---------- prototypes */

extern void * network_heap_allocate_block(char const * file, long line, long heap_index, long size);
extern void network_heap_free_block(char const * file, long line, long a3, void * block);
extern void network_heap_verify_block(char const * file, long line, long heap_index, void const * block);
extern char * network_heap_describe(char * buffer, long size);

extern bool network_memory_base_initialize(
    c_network_link ** link,
    c_network_message_type_collection ** message_types,
    c_network_message_gateway ** message_gateway,
    c_network_message_handler ** message_handler,
    c_network_channel_manager ** channel_manager,
    c_network_session ** sessions,
    c_network_session_manager ** session_manager,
    c_network_session_parameter_type_collection ** session_parameter_types);
extern void network_memory_base_dispose(void);
extern void network_memory_shared_dispose(void);
extern void network_heap_get_status(long * allocation_count, long * allocated_bytes, long * used_bytes, long * used_percentage, float * allocations_per_second, float * bytes_per_second);
extern void network_memory_verify(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MEMORY_H__
