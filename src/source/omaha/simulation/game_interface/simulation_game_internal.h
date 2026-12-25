#pragma once
#ifndef __SIMULATION_GAME_INTERNAL_H__
#define __SIMULATION_GAME_INTERNAL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_replication_outgoing_event;
class c_simulation_event_definition;
struct s_simulation_view_telemetry_data;

/* ---------- prototypes */

extern float simulation_calculate_event_relevance(c_simulation_event_definition * event_definition, c_replication_outgoing_event const * event, float zero_relevance_distance, s_simulation_view_telemetry_data const * telemetry_data, bool * out_in_range);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_INTERNAL_H__

