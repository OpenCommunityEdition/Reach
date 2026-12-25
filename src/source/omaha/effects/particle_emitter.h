#pragma once
#ifndef __PARTICLE_EMITTER_H__
#define __PARTICLE_EMITTER_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    _emission_shape_boat_hull = 12,
};

/* ---------- definitions */

class c_particle_emitter_definition
{
public:
    long get_emission_shape(void) const;

    unsigned char pad0[0x1C];
    s_tag_reference m_custom_shape;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_EMITTER_H__

