#pragma once
#ifndef __SIMULATION_GAME_INTERNAL_H__
#define __SIMULATION_GAME_INTERNAL_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_replication_outgoing_event;
class c_simulation_event_definition;
struct s_simulation_view_telemetry_data;

/* ---------- prototypes */

extern float simulation_calculate_entity_relevance(long entity_count, long const * entity_indices, float zero_relevance_distance, s_simulation_view_telemetry_data const * telemetry_data, bool * out_player_in_set);
extern float simulation_calculate_event_relevance(c_simulation_event_definition * event_definition, c_replication_outgoing_event const * event, float zero_relevance_distance, s_simulation_view_telemetry_data const * telemetry_data, bool * out_in_range);
extern float simulation_calculate_position_relevance(real_point3d const * position, float zero_relevance_distance, s_simulation_view_telemetry_data const * telemetry_data);
extern long simulation_get_player_index_from_unit_object_glue_index(long unit_object_glue_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_INTERNAL_H__

