#pragma once
#ifndef __BOAT_ENGINE_DEFINITIONS_H__
#define __BOAT_ENGINE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_boat_engine_definition
{
    enum e_boat_flags
    {
        _boat_flag_0 = 0,
        k_boat_flag_count = 1,
    };

    c_flags_no_init<e_boat_flags, unsigned char, k_boat_flag_count> flags; // 0x00
    unsigned char pad_01[3];                                                // 0x01
    long propeller_marker_name;                                             // 0x04
    float out_of_water_thrust_scale;                                        // 0x08
    float out_of_water_torque_scale;                                        // 0x0C
    float propeller_radius;                                                 // 0x10
    float propeller_torque_scale;                                           // 0x14
    float reverse_linear_acceleration;                                      // 0x18
    float linear_acceleration;                                              // 0x1C
    float angular_acceleration;                                             // 0x20
    float stabilization_angular_acceleration;                               // 0x24
    float stabilization_desired_inclination;                                // 0x28
    float drag_input_range_velocity;                                        // 0x2C
    c_function_definition normal_drag;                                      // 0x30
    c_function_definition boost_drag;                                       // 0x44
    c_function_definition out_of_water_drag;                                // 0x58
};

/* ---------- prototypes */

extern void boat_engine_update(long vehicle_index, float turn, float inverse_mass, float throttle, matrix3x3 const * inertia_tensor, real_point3d const * center_of_mass, real_matrix4x3 const * world_matrix, s_boat_engine_definition const * definition, float * state);

/* ---------- globals */

/* ---------- public code */

#endif // __BOAT_ENGINE_DEFINITIONS_H__

