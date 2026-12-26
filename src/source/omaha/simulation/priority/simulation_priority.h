#pragma once
#ifndef __SIMULATION_PRIORITY_H__
#define __SIMULATION_PRIORITY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_replication_outgoing_event;
class c_simulation_event_definition;
struct s_entity_evaluate_update_inputs;
struct s_simulation_entity;
struct s_simulation_view_telemetry_data;

/* ---------- prototypes */

extern void simulation_priority_pass_begin(long machine_index);
extern void simulation_priority_pass_end(long machine_index);
extern float simulation_calculate_event_priority(c_simulation_event_definition * event_definition, c_replication_outgoing_event const * event, s_simulation_view_telemetry_data const * telemetry_data, float * out_relevance);
extern float simulation_get_event_zero_relevance_distance(c_simulation_event_definition * event_definition);
extern float simulation_calculate_entity_creation_priority(s_simulation_entity const * entity, s_simulation_view_telemetry_data const * telemetry_data, float * out_relevance);
extern float simulation_calculate_entity_update_priority(s_simulation_entity const * entity, s_entity_evaluate_update_inputs const * inputs, float * out_relevance, long * out_update_period);
extern float simulation_priority_record_and_pin_relevance(float relevance);
extern void simulation_priority_pass_begin(long machine_index);
extern void simulation_priority_pass_end(long machine_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_PRIORITY_H__

