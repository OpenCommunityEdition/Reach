#pragma once
#ifndef __SIMULATION_EVENT_HANDLER_H__
#define __SIMULATION_EVENT_HANDLER_H__

/* ---------- headers */

#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\replication\replication_entity.h"
#include "omaha\simulation\game_interface\simulation_game_events.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
class c_replication_event_manager;
class c_replication_outgoing_event;
class c_simulation_entity_database;
class c_simulation_event_definition;
class c_simulation_type_collection;
class c_simulation_world;
struct s_event_payload_encode_parameters;
struct s_replication_allocation_block;

class c_simulation_event_handler
{
public:
    void initialize(c_simulation_world * world, c_replication_event_manager * event_manager, c_simulation_type_collection * type_collection, c_simulation_entity_database * entity_database);
    static void reset(void);
    void destroy(void);
    char const * get_event_type_name(e_simulation_event_type event_type) const;
    c_simulation_event_definition * get_event_definition(e_simulation_event_type event_type) const;
    e_network_read_result read_incoming_event(long event_type, long const * entity_reference_indices, long maximum_block_count, long * block_count, s_replication_allocation_block * blocks, c_bitstream * packet);
    void process_incoming_event(long event_type, long const * entity_reference_indices, long block_count, s_replication_allocation_block * blocks);
    void write_outgoing_event(long event_type, long payload_size, void const * payload, c_bitstream * packet, s_event_payload_encode_parameters const * encode_parameters);
    bool calculate_requirements(c_replication_outgoing_event const * event, void const * telemetry, float * out_priority, float * out_relevance);
    void write_description_to_string(c_replication_outgoing_event const * event, void const * telemetry, long buffer_size, char * buffer);
    e_replication_entity_encoding_type get_event_entity_reference_encoding_type(long event_type, long reference_index) const;
    void notify_outgoing_event_retired(c_replication_outgoing_event const * event);
    void send_event(e_simulation_event_type event_type, long entity_reference_count, long const * entity_reference_indices, unsigned long send_machine_mask, long event_payload_size, void const * event_payload, long cancel_timer_milliseconds) const;

private:
    bool m_initialized; // 0x00
    c_simulation_world * m_world; // 0x04
    c_replication_event_manager * m_event_manager; // 0x08
    c_simulation_type_collection * m_type_collection; // 0x0C
    c_simulation_entity_database * m_entity_database; // 0x10
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_EVENT_HANDLER_H__
