#pragma once
#ifndef __HAVOK_VEHICLE_PHYSICS_DEFINITIONS_H__
#define __HAVOK_VEHICLE_PHYSICS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\game\materials.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    _havok_vehicle_physics_definition_has_suspension_bit = 0,
    k_havok_vehicle_physics_definition_flags_count,
};

/* ---------- definitions */

struct s_anti_gravity_point_definition
{
    long marker_name;                               // 0x00
    unsigned long flags;                            // 0x04
    long damping;                                   // 0x08
    float antigrav_strength;                        // 0x0C
    float antigrav_height;                          // 0x10
    float antigrav_compression_damping;             // 0x14
    float antigrav_extension_damping;               // 0x18
    float antigrav_normal_k1;                       // 0x1C
    float antigrav_normal_k0;                       // 0x20
    float radius;                                   // 0x24
    long collision_global_material_name;            // 0x28
    c_global_material_type runtime_global_material_type; // 0x2C
    short runtime_damage_source_region_index;       // 0x2E
    long damage_source_region_name;                 // 0x30
    union
    {
        struct
        {
    float default_state_error;                      // 0x34
    float minor_damage_error;                       // 0x38
    float medium_damage_error;                      // 0x3C
    float major_damage_error;                       // 0x40
    float destroyed_state_error;                    // 0x44
        };
        float damage_error[5];
    };
};

struct s_friction_point_definition
{
    long marker_name;                               // 0x00
    unsigned long flags;                            // 0x04
    float fraction_of_total_mass;                   // 0x08
    float radius;                                   // 0x0C
    float damaged_radius;                           // 0x10
    float moving_friction_velocity_difference;      // 0x14
    float emergency_brake_moving_friction;          // 0x18
    float emergency_brake_friction;                 // 0x1C
    float emergency_brake_moving_friction_velocity_difference; // 0x20
    long collision_global_material_name;            // 0x24
    c_global_material_type runtime_global_material_type; // 0x28
    short model_state_destroyed;                    // 0x2A
    long region_name;                               // 0x2C
    long runtime_region_index;                      // 0x30
};

struct s_havok_vehicle_physics_definition
{
    unsigned long flags;                            // 0x00
    float ground_friction;                          // 0x04
    float ground_depth;                             // 0x08
    float ground_damp_factor;                       // 0x0C
    float ground_moving_friction;                   // 0x10
    float ground_maximum_slope_0;                   // 0x14
    float ground_maximum_slope_1;                   // 0x18
    float maximum_normal_force_contribution;        // 0x1C
    float anti_gravity_bank_lift;                   // 0x20
    float steering_bank_reaction_scale;             // 0x24
    float gravity_scale;                            // 0x28
    unsigned short maximum_update_period_ticks;     // 0x2C
    unsigned short maximum_remote_update_period_ticks; // 0x2E
    long iteration_count;                           // 0x30
    long suspension_count;                          // 0x34
    s_tag_block anti_gravity_points;                // 0x38
    s_tag_block friction_points;                    // 0x44
    float boat_physics;                             // 0x50
};

/* ---------- prototypes */

extern void havok_vehicle_physics_postprocess(long vehicle_index);
extern void havok_vehicle_shape_phantom_postprocess(long vehicle_index);
extern void model_postprocess_vehicle_anti_gravity_points(s_havok_vehicle_physics_definition * physics, long model_index);
extern bool havok_vehicle_physics_has_suspension(s_havok_vehicle_physics_definition const * physics);
extern void havok_vehicle_physics_definition_fixup(s_havok_vehicle_physics_definition * physics);
extern void havok_vehicle_physics_definition_teardown(s_havok_vehicle_physics_definition * physics);

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_VEHICLE_PHYSICS_DEFINITIONS_H__

