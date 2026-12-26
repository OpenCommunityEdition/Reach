#ifndef __SIMULATION_GAME_OBJECTS_H__
#define __SIMULATION_GAME_OBJECTS_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_simulation_object_update_flag
{
    _simulation_object_update_position_bit = 0,
    _simulation_object_update_velocity_bit = 2,
    _simulation_object_update_multiplayer_properties_bit = 9,
    _simulation_object_update_parent_state_bit = 10,
    _simulation_object_update_scale_bit = 12,
    _simulation_object_update_maximum_vitality_bit = 13,
    _simulation_object_update_megalo_state_bit = 14,
    _simulation_object_update_megalo_low_priority_variables_bit = 15,
    _simulation_object_update_megalo_high_priority_variables_bit = 16
};

enum e_simulation_object_interpolation_flags
{
    _simulation_object_interpolation_position_valid_bit = 0,
    k_simulation_object_interpolation_flag_count = 8
};

/* ---------- definitions */

struct s_simulation_object_interpolation_data
{
    long position_update_time; // 0x0
    real_point3d position; // 0x4
    vector3d forward; // 0x10
    vector3d up; // 0x1C
    long velocity_update_time; // 0x28
    vector3d linear_velocity; // 0x2C
    vector3d angular_velocity; // 0x38
    unsigned char pad_44[0x60 - 0x44];
    c_flags_no_init<e_simulation_object_interpolation_flags, unsigned char, k_simulation_object_interpolation_flag_count> flags; // 0x60
};

struct s_simulation_object_refresh_event_data
{
    unsigned long pad;
};

/* ---------- prototypes */

extern long simulation_object_get_authoritative_entity(long object_index);
extern long simulation_object_get_predictive_entity(long object_index);
extern long simulation_object_get_authoritative_entity_safe(long object_index);
extern long simulation_object_get_predictive_entity_safe(long object_index);
extern long simulation_object_get_replicated_object_from_entity(long entity_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_OBJECTS_H__

