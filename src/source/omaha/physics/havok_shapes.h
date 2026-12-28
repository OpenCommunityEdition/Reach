#ifndef __HAVOK_SHAPES_H__
#define __HAVOK_SHAPES_H__
#pragma once

/* ---------- headers */

#include "omaha\physics\havok.h"

/* ---------- constants */

/* ---------- definitions */

class c_collision_surface_shape : public hkpConvexShape
{
public:
    unsigned char get_collision_surface_flags(void) const;
    long get_surface_index(void) const;

    unsigned char m_data_14[176 - 20];
    bool is_structure_bsp_surface(void) const;
    bool is_dead(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_SHAPES_H__

