#pragma once
#ifndef __PARTICLE_H__
#define __PARTICLE_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_particle
{
public:
    enum
    {
        k_random_seed_count_per_particle = 8,
    };

    short identifier;
    unsigned short m_flags : 13;
    unsigned short m_collision_countdown : 3;
    long m_next_particle;
    long m_parent_emitter_index;
    unsigned long m_gpu_address;
    float m_age;
    float m_inverse_lifespan;
    float m_emission_time;
    unsigned short m_random_seed[k_random_seed_count_per_particle];
    real_point3d m_position;
    vector3d m_velocity;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_H__
