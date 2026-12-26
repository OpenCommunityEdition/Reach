#pragma once
#ifndef __SIMULATION_EVENT_DEFINITION_H__
#define __SIMULATION_EVENT_DEFINITION_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\networking\replication\replication_entity.h"
#include "omaha\simulation\game_interface\simulation_game_events.h"
#include "omaha\simulation\game_interface\simulation_game_internal.h"

/* ---------- constants */

enum
{
    k_simulation_event_maximum_entity_references = 2,
};

/* ---------- definitions */

class c_bitstream;
class c_replication_outgoing_event;
struct s_event_payload_encode_parameters;
struct s_simulation_view_telemetry_data;

class c_simulation_event_definition
{
public:
    struct simulation_event_definition_return_value
    {
        unsigned long number_of_entity_references : 6;
        unsigned long reference_delays_entity_deletion : 1;
        unsigned long event_can_be_transmitted : 1;
    };

    virtual e_simulation_event_type event_type(void) = 0; // 0x00
    virtual char const * event_type_name(void) = 0; // 0x04
    virtual long payload_size(void) = 0; // 0x08
    virtual long number_of_entity_references(void) = 0; // 0x0C
    virtual bool reference_delays_entity_deletion(void) = 0; // 0x10
    virtual bool event_can_be_transmitted(c_replication_outgoing_event const * event, s_simulation_view_telemetry_data const * telemetry_data) = 0; // 0x14

    virtual float calculate_relevance(c_replication_outgoing_event const * event, s_simulation_view_telemetry_data const * telemetry_data, float zero_relevance_distance) // 0x18
    {
        return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, NULL);
    }

    virtual void write_description_to_string(c_replication_outgoing_event const * event, s_simulation_view_telemetry_data const * telemetry_data, float zero_relevance_distance, long buffer_size, char * buffer) = 0; // 0x1C
    virtual simulation_event_definition_return_value gather_requirements_data(c_replication_outgoing_event const * event, s_simulation_view_telemetry_data const * telemetry_data) = 0; // 0x20
    virtual e_replication_entity_encoding_type entity_reference_encoding_type(long reference_index) = 0; // 0x24
    virtual void event_payload_encode(long payload_size, void const * payload, c_bitstream * bitstream, bool encode_for_network, s_event_payload_encode_parameters const * encode_parameters) = 0; // 0x28
    virtual bool event_payload_decode(long payload_size, void * payload, c_bitstream * bitstream, bool decode_from_network) = 0; // 0x2C

    virtual void prepare_event_data_for_gameworld(long payload_size, void * payload) // 0x30
    {
    }

    virtual void apply_game_event(long reference_count, long const * simulation_object_glue_indices, long payload_size, void const * payload) = 0; // 0x34

    virtual long get_player_index(long reference_count, long const * simulation_object_glue_indices, long payload_size, void const * payload) // 0x38
    {
        return NONE;
    }

    long get_replication_family_index(long reference_count, long const * simulation_object_glue_indices, long payload_size, void const * payload);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_EVENT_DEFINITION_H__
