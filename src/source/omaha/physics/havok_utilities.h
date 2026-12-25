#ifndef __HAVOK_UTILITIES_H__
#define __HAVOK_UTILITIES_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_havok_group
{
    _havok_group_water_ray = 15,
};

/* ---------- definitions */

struct s_havok_ray_test
{
    s_havok_ray_test(void);

    real_point3d point;
    vector3d vector;
    unsigned char m_pad_18[0x1C - 0x18];
    float t;
    unsigned char m_pad_20[0x34 - 0x20];
};

class c_runtime_node_to_havok_component_rigid_body_index_mapping
{
public:
    c_runtime_node_to_havok_component_rigid_body_index_mapping(long object_index);
    long get_rigid_body_index(long node_index) const;

private:
    long m_node_count;                  // 0x00
    char m_node_to_rigid_body_mapping[256]; // 0x04
    char m_object_space_node_to_rigid_body_mapping; // 0x104
};

/* ---------- prototypes */

extern void hkVector4_from_real_point3d(class hkVector4 * vector, union real_point3d const * point);
extern bool havok_ray_cast(s_havok_ray_test * ray_test, e_havok_group group, long ignore_havok_component_index, long ignore_rigid_body_index, bool find_closest);
/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_UTILITIES_H__

