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

enum
{
    _point_physics_unused_bit = 0,
    _point_physics_structure_collisions_bit,
    _point_physics_water_collisions_bit,
    _point_physics_simple_wind_bit,
    _point_physics_damped_wind_bit,
    _point_physics_no_gravity_bit,
    NUMBER_OF_POINT_PHYSICS_DEFINITION_FLAGS,
};

enum
{
    _point_physics_in_air_bit = 0,
    _point_physics_in_water_bit,
    _point_physics_collided_with_structure_bit,
    _point_physics_collided_with_water_bit,
    NUMBER_OF_POINT_PHYSICS_RESULT_FLAGS,
};

enum
{
    _point_physics_ignore_position_bit = 0,
    _point_physics_ignore_position_under_water_bit,
    _point_physics_force_no_collisions_bit,
    NUMBER_OF_POINT_PHYSICS_FLAGS,
};

/* ---------- definitions */

struct s_location;
class c_global_material_type;

struct point_physics_definition
{
    unsigned long flags;
    float runtime_mass_over_radius_cubed;
    float runtime_water_buoyancy_scale;
    float runtime_air_buoyancy_scale;
    long unused[4];
    float density;
    float air_friction;
    float water_friction;
    float contact_friction;
    float elasticity;
    unsigned char unused_34[0xC];
};

/* ---------- prototypes */

extern void point_physics_initialize(void);
extern void point_physics_dispose(void);
extern void point_physics_initialize_for_new_map(void);
extern void point_physics_dispose_from_old_map(void);
extern bool point_physics_postprocess(long tag_index, point_physics_definition * definition, bool for_editor);
extern float point_physics_definition_get_mass(point_physics_definition const * physics, float radius);
extern unsigned long point_physics_update(long flags, point_physics_definition const * definition, s_location * location, short force_weather_palette_index, real_point3d * position, vector3d * translational_velocity, vector3d const * translational_force, vector3d * collision_normal, c_global_material_type * collision_global_material_type, float radius, float dt);
extern point_physics_definition * point_physics_definition_interpolate(point_physics_definition const * physics1, point_physics_definition const * physics2, float t, point_physics_definition * result);
extern void render_debug_point_physics(point_physics_definition const * definition, real_point3d const * position, float radius);

/* ---------- globals */

extern bool debug_point_physics;

/* ---------- public code */

#endif // __POINT_PHYSICS_H__
