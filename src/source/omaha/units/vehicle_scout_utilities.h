#pragma once
#ifndef __VEHICLE_SCOUT_UTILITIES_H__
#define __VEHICLE_SCOUT_UTILITIES_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct physics_variable_speed;
struct s_havok_vehicle_physics_instance;
struct s_havok_vehicle_physics_definition;

/* ---------- prototypes */

extern void scout_update_physics(
    long vehicle_index,
    physics_variable_speed const * speed_definition,
    physics_variable_speed const * slide_definition,
    s_havok_vehicle_physics_instance const * instance,
    vector3d const * forward,
    vector3d const * up,
    vector3d const * throttle,
    float hover,
    float steering,
    float antigrav_fraction,
    float drag_coeficient,
    float constant_deceleration,
    float torque_scale,
    bool is_hover_craft,
    bool is_ghost,
    vector3d * magic_force,
    vector3d * magic_torque);

extern void scout_build_anti_gravity_points(
    long vehicle_index,
    s_havok_vehicle_physics_definition const * physics,
    float antigrav_fraction,
    s_havok_vehicle_physics_instance * instance);

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLE_SCOUT_UTILITIES_H__

