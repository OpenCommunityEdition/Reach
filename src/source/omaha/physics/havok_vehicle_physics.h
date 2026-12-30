#pragma once
#ifndef __HAVOK_VEHICLE_PHYSICS_H__
#define __HAVOK_VEHICLE_PHYSICS_H__

/* ---------- headers */

#include "omaha\game\materials.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_havok_vehicle_physics_definition;

struct s_anti_gravity_vehicle_physics_point_datum
{
    union
    {
    unsigned char pad0[0x5C];
        struct
        {
            unsigned char pad00[0x40];
            bool is_in_contact; // 0x40
        };
    };
    float antigrav_fraction;
    float antigrav_error;
    float antigrav_height_fraction;
};

struct s_friction_vehicle_physics_point_datum
{
    union
    {
    unsigned char pad0[0xD8];
        struct
        {
            unsigned char pad00[0xD4];
            c_global_material_type material_type; // 0xD4
        };
    };
    bool on_ground;
    unsigned char padD9[3];
};

struct s_havok_vehicle_physics_instance
{
    unsigned char m_pad_000[0x04];                       // 0x000
    s_havok_vehicle_physics_definition const * physics;  // 0x004
    real_matrix4x3 world_matrix;                         // 0x008
    matrix3x3 inertia_tensor;                            // 0x03C
    real_point3d center_of_mass;                         // 0x060
    float inverse_mass;                                  // 0x06C
    union
    {
    unsigned char m_pad_070[0x80 - 0x70];                // 0x070
        float wheel_total_frictional_torque;
    };
    union
    {
    real_matrix4x3 transform;                            // 0x080
        float steering;
    };
    unsigned char m_pad_0B4[0xC4 - 0xB4];
    s_anti_gravity_vehicle_physics_point_datum anti_gravity_points[16]; // 0xC4
    s_friction_vehicle_physics_point_datum friction_points[16]; // 0x744
};

/* ---------- prototypes */

extern void havok_vehicle_physics_update(long vehicle_index, s_havok_vehicle_physics_instance * instance, float stop_fraction, bool allow_hover, vector3d const * linear_velocity_override, vector3d const * angular_velocity_override, real_point3d const * center_of_mass_override);
extern void havok_vehicle_physics_post_update(long vehicle_index, s_havok_vehicle_physics_instance * instance);

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_VEHICLE_PHYSICS_H__

