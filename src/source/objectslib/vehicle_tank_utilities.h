#pragma once
#ifndef __VEHICLE_TANK_UTILITIES_H__
#define __VEHICLE_TANK_UTILITIES_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_tank_tread_side
{
    _tank_tread_left = 0,
    _tank_tread_right = 1,
    k_tank_tread_count
};

/* ---------- definitions */

struct s_vehicle_human_tank_definition;
struct s_vehicle_engine;
struct s_vehicle_engine_definition;
struct s_havok_vehicle_physics_instance;

/* ---------- prototypes */

extern vector3d const * tank_calculate_throttle(long vehicle_index, vector3d * throttle);
extern void tank_update_differential(s_vehicle_human_tank_definition const * definition, float steering, bool reverse, float * differential);
extern void tank_update_friction_velocity_and_treads(s_vehicle_human_tank_definition const * definition, float differential, s_vehicle_engine const * engine, float * left_tread, float * right_tread, s_havok_vehicle_physics_instance * instance);
extern float tank_compute_value_engine_rpm(s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition);
extern float tank_compute_value_tread_grind(s_vehicle_engine const * engine, s_vehicle_human_tank_definition const * definition, float differential);
extern float tank_compute_value_tread_velocity(s_vehicle_human_tank_definition const * definition, s_vehicle_engine const * engine, float differential, e_tank_tread_side side);

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLE_TANK_UTILITIES_H__

