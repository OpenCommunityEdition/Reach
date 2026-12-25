#pragma once
#ifndef __POINT_PHYSICS_H__
#define __POINT_PHYSICS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    POINT_PHYSICS_DEFINITION_TAG = 'pphy',
};

/* ---------- definitions */

struct s_location;
struct point_physics_definition;
class c_global_material_type;

/* ---------- prototypes */

extern unsigned long point_physics_update(long flags, point_physics_definition const * definition, s_location * location, short force_weather_palette_index, real_point3d * position, vector3d * translational_velocity, vector3d const * translational_force, vector3d * collision_normal, c_global_material_type * collision_global_material_type, float radius, float dt);

/* ---------- globals */

/* ---------- public code */

#endif // __POINT_PHYSICS_H__
