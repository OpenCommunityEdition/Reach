#pragma once
#ifndef __PARTICLE_LOCATION_H__
#define __PARTICLE_LOCATION_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_particle_location
{
public:
    float get_lod_amount() const;
    float get_random_seed() const;
    static c_particle_location * get(long datum_index);
    long get_parent_system_index(void) const;

private:
    short m_identifier; // 0x00
    unsigned char m_random_seed; // 0x02
    long m_flags; // 0x04
    long m_emitter_list_head; // 0x08
    long m_emitter_list_tail; // 0x0C
    long m_next_sibling_index; // 0x10
    long m_parent_system_index; // 0x14
    real_matrix4x3 m_matrix; // 0x18
    float m_lod_amount; // 0x4C
    real_point3d m_bounding_sphere_center; // 0x50
    float m_bounding_sphere_radius; // 0x5C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_LOCATION_H__

