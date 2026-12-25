#pragma once
#ifndef __COLLISIONS_H__
#define __COLLISIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\physics\collision_constants.h"

/* ---------- constants */

/* ---------- definitions */

struct collision_result
{
    collision_result(void);

    long type;                          // 0x00
    float t;                            // 0x04
    real_point3d point;                 // 0x08
    unsigned char m_pad_14[0x2C - 0x14];
    plane3d plane;                      // 0x2C
    long fog_plane_index;               // 0x3C
    long instanced_geometry_instance_index; // 0x40
    long object_index;                  // 0x44
    unsigned char m_pad_48[0x68 - 0x48];
};

/* ---------- prototypes */

extern bool collision_test_vector(s_collision_test_flags flags, real_point3d const * point, vector3d const * vector, long first_ignore_object_index, long second_ignore_object_index, collision_result * collision);

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISIONS_H__

