#ifndef __PARTICLE_SYSTEM_H__
#define __PARTICLE_SYSTEM_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_particle_system
{
public:
    long get_object_index(void) const;
    unsigned short internal_random(void) const;
    float real_internal_random_range(float lower_bound, float upper_bound) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_SYSTEM_H__

