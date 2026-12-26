#pragma once
#ifndef __VEHICLE_SCOUT_UTILITIES_H__
#define __VEHICLE_SCOUT_UTILITIES_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_engine_function_definition;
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

extern void scout_update_engine_functions(
    long vehicle_index,
    s_engine_function_definition const * engine_function_definition,
    s_engine_function_definition const * contrail_function_definition,
    float gear_cycle_rate_max,
    float gear_cycle_rate_min,
    vector3d const * throttle,
    vector3d const * transform_forward,
    vector3d const * forward,
    float hover,
    float * engine_function_velocity,
    float * engine_function_position,
    float * boost_function_velocity,
    float * gear_position);

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLE_SCOUT_UTILITIES_H__

