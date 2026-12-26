#pragma once
#ifndef __HAVOK_VEHICLE_PHYSICS_H__
#define __HAVOK_VEHICLE_PHYSICS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_havok_vehicle_physics_definition;

struct s_havok_vehicle_physics_instance
{
    unsigned char m_pad_000[0x04];                       // 0x000
    s_havok_vehicle_physics_definition const * physics;  // 0x004
    real_matrix4x3 world_matrix;                         // 0x008
    matrix3x3 inertia_tensor;                            // 0x03C
    real_point3d center_of_mass;                         // 0x060
    float inverse_mass;                                  // 0x06C
    unsigned char m_pad_070[0x80 - 0x70];                // 0x070
    real_matrix4x3 transform;                            // 0x080
};

/* ---------- prototypes */

extern void havok_vehicle_physics_update(long vehicle_index, s_havok_vehicle_physics_instance * instance, float stop_fraction, bool allow_hover, vector3d const * linear_velocity_override, vector3d const * angular_velocity_override, real_point3d const * center_of_mass_override);
extern void havok_vehicle_physics_post_update(long vehicle_index, s_havok_vehicle_physics_instance * instance);

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_VEHICLE_PHYSICS_H__

