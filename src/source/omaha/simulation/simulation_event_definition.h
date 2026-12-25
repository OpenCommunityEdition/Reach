#pragma once
#ifndef __SIMULATION_EVENT_DEFINITION_H__
#define __SIMULATION_EVENT_DEFINITION_H__

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_events.h"

/* ---------- constants */

enum
{
    k_simulation_event_maximum_entity_references = 2,
};

/* ---------- definitions */

class c_bitstream;
class c_replication_outgoing_event;
struct s_simulation_view_telemetry_data;

class c_simulation_event_definition
{
public:
    virtual e_simulation_event_type event_type(void) = 0;
    virtual char const * event_type_name(void) = 0;
    virtual long payload_size(void) = 0;
    virtual long number_of_entity_references(void) = 0;
    virtual bool reference_delays_entity_deletion(void) = 0;
    virtual bool event_can_be_transmitted(c_replication_outgoing_event const *, s_simulation_view_telemetry_data const *) = 0;
    virtual long minimum_required_bits(c_replication_outgoing_event const *, s_simulation_view_telemetry_data const *) = 0;
    virtual float calculate_relevance(c_replication_outgoing_event const *, s_simulation_view_telemetry_data const *, float) = 0;
    virtual void write_description_to_string(c_replication_outgoing_event const *, s_simulation_view_telemetry_data const *, float, long, char *) = 0;
    virtual unsigned long gather_requirements_data(c_replication_outgoing_event const *, s_simulation_view_telemetry_data const *) = 0;
    virtual void event_payload_encode(long payload_size, void const * payload, c_bitstream * bitstream, bool unused, bool unused2) = 0;
    virtual bool event_payload_decode(long payload_size, void * payload, c_bitstream * bitstream, bool unused) = 0;
    virtual void prepare_event_data_for_gameworld(long payload_size, void * payload) = 0;
    virtual bool apply_game_event(long reference_count, long const * simulation_object_glue_indices, long payload_size, void const * payload) = 0;

    long get_replication_family_index(long reference_count, long const * simulation_object_glue_indices, long payload_size, void const * payload);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_EVENT_DEFINITION_H__
