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
    unsigned char m_data_14[176 - 20];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_SHAPES_H__

