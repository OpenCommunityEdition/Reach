#ifndef __SIMULATION_GAME_OBJECTS_H__
#define __SIMULATION_GAME_OBJECTS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_simulation_object_update_flag
{
    _simulation_object_update_position_bit = 0,
    _simulation_object_update_velocity_bit = 2,
    _simulation_object_update_scale_bit = 12,
    _simulation_object_update_maximum_vitality_bit = 13,
    _simulation_object_update_megalo_state_bit = 14,
    _simulation_object_update_megalo_low_priority_variables_bit = 15,
    _simulation_object_update_megalo_high_priority_variables_bit = 16
};

/* ---------- definitions */

/* ---------- prototypes */

extern long simulation_object_get_authoritative_entity(long object_index);
extern long simulation_object_get_predictive_entity(long object_index);
extern long simulation_object_get_authoritative_entity_safe(long object_index);
extern long simulation_object_get_predictive_entity_safe(long object_index);
extern long simulation_object_get_replicated_object_from_entity(long entity_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_OBJECTS_H__

