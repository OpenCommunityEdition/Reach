#pragma once
#ifndef __JETWASH_H__
#define __JETWASH_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_particle_emitter;
class c_particle_system;
class c_particle_emitter_definition;
class c_particle_system_definition;

/* ---------- prototypes */

extern bool jetwash_emitter_should_pulse(
    c_particle_emitter const * emitter,
    c_particle_system const * system,
    c_particle_emitter_definition const * emitter_def,
    c_particle_system_definition const * system_def);

extern bool jetwash_prepare_for_particle_spawn(
    c_particle_emitter const * emitter,
    c_particle_system const * system,
    c_particle_emitter_definition const * emitter_def);

extern void jetwash_get_particle_simulation_values(float * values);

extern bool jetwash_compute_particle_position_and_velocity(
    long object_index,
    float angle,
    real_point3d * position,
    vector3d * velocity);

/* ---------- globals */

/* ---------- public code */

#endif // __JETWASH_H__
