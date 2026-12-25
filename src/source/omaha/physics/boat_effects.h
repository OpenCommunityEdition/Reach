#pragma once
#ifndef __BOAT_EFFECTS_H__
#define __BOAT_EFFECTS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\effects\particle_emitter_boat_hull_shapes.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_particle_state_channel
{
    _particle_state_channel_boat_hull_water_flux = 0,
    _particle_state_channel_boat_hull_speed,
    k_particle_state_channel_count
};

enum
{
    k_maximum_water_effects_hull_surfaces = 64,
};

/* ---------- definitions */

class c_particle_emitter_definition;
class c_particle_system;

typedef c_enum<e_particle_state_channel, unsigned char, _particle_state_channel_boat_hull_water_flux, k_particle_state_channel_count> t_particle_state_channel;

struct s_water_effects_hull_surface_state
{
    long marker_name;
    float radius;
    real_point3d position;
    vector3d normal;
    vector3d up;
    vector3d velocity;
    float water_flux;
    float submerged_fraction;
};

struct s_water_effects_state
{
    c_static_stack<s_water_effects_hull_surface_state, k_maximum_water_effects_hull_surfaces> hull_surfaces;
};

struct s_particle_spawn_data
{
    s_particle_spawn_data(void);
    void reset(void);
    bool is_valid(void);

    float path_length_fraction;
    long marker_name;
    float interpolant;
    s_water_effects_hull_surface_state const * start_surface;
    s_water_effects_hull_surface_state const * end_surface;
    e_boat_hull_shape_distribution distribution;
};

/* ---------- prototypes */

extern s_water_effects_state * water_effects_get(long object_index);
extern bool emitter_has_boat_effects(c_particle_emitter_definition const * definition);
extern bool boat_effects_particle_spawn_has_begun(c_particle_emitter_definition const * definition, c_particle_system const * particle_system);
extern void water_effects_compute_particle_location_from_path_length_fraction_vertices(long object_index, long marker_name, float * interpolant, s_water_effects_hull_surface_state const ** start_surface, s_water_effects_hull_surface_state const ** end_surface);
extern void water_effects_compute_underwater_path_length_vertices(long object_index, long marker_name, float * total_path_length, float * underwater_path_length);
extern void water_effects_compute_particle_location_from_path_length_fraction_midpoints(long object_index, long marker_name, float * interpolant, s_water_effects_hull_surface_state const ** start_surface, s_water_effects_hull_surface_state const ** end_surface);
extern void water_effects_compute_underwater_path_length_midpoints(long object_index, long marker_name, float * total_path_length, float * underwater_path_length);
extern bool boat_effects_boat_hull_compute_particle_position_and_velocity(long object_index, float angle, real_point3d * position, vector3d * velocity);
extern float boat_effects_get_particle_simulation_value(t_particle_state_channel channel);
extern float boat_effects_boat_hull_compute_particle_water_flux_interpolant(void);
extern float boat_effects_boat_hull_compute_particle_speed(void);
extern void boat_effects_get_particle_simulation_values(float * values);

/* ---------- globals */

extern bool debug_objects_vehicle_effects;

/* ---------- public code */

#endif // __BOAT_EFFECTS_H__

