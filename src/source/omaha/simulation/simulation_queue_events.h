#pragma once
#ifndef __SIMULATION_QUEUE_EVENTS_H__
#define __SIMULATION_QUEUE_EVENTS_H__

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_events.h"

/* ---------- constants */

enum
{
    k_simulation_event_type_bits = 6,
};

/* ---------- definitions */

class c_simulation_queue_element;

struct s_simulation_queue_decoded_event_data
{
    e_simulation_event_type event_type;
    long reference_count;
    long simulation_object_glue_indices[2];
    unsigned char payload[1024];
    long payload_size;
};

/* ---------- prototypes */

extern void simulation_queue_event_insert(
    e_simulation_event_type event_type,
    long reference_count,
    long const * entity_reference_indices,
    long payload_size,
    void * payload);
extern void simulation_queue_event_apply(c_simulation_queue_element const * element);
extern long simulation_queue_event_get_replication_family_index(
    e_simulation_event_type event_type,
    long reference_count,
    long const * entity_reference_indices,
    long payload_size,
    void const * payload);
extern void convert_entity_references_to_object_glue_references(
    long const * entity_reference_indices,
    long reference_count,
    long * simulation_object_glue_indices,
    long simulation_object_glue_indices_count);
extern bool encode_event_to_buffer(
    unsigned char * buffer,
    long buffer_size,
    long * encoded_size_bytes_out,
    e_simulation_event_type event_type,
    long reference_count,
    long const * simulation_object_glue_indices,
    void const * event_payload,
    long payload_size);
extern bool decode_event_from_buffer(
    unsigned char * buffer,
    long buffer_size,
    s_simulation_queue_decoded_event_data * decoded_event_data);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_QUEUE_EVENTS_H__
