#ifndef __HAVOK_UTILITIES_H__
#define __HAVOK_UTILITIES_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_havok_group
{
    _havok_group_item = 6,
    _havok_group_creatures = 10,
    _havok_group_water_ray = 15,
    _havok_group_sandbox_placement = 1,
    _havok_group_environment_only = 2,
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
extern float havok_compute_runtime_mass_from_definition_mass(float definition_mass);
extern bool havok_ray_cast(s_havok_ray_test * ray_test, e_havok_group group, long ignore_havok_component_index, long ignore_rigid_body_index, bool find_closest);
extern void matrix4x3_from_hkTransform(real_matrix4x3 * matrix, class hkTransform const * transform);
extern void hkTransform_from_matrix4x3(class hkTransform * transform, real_matrix4x3 const * matrix);
extern void real_vector3d_from_hkVector4(vector3d * vector, class hkVector4 const * hk_vector);
extern bool calculate_sphere_fixed_position(float radius, float maximum_distance, e_havok_group group, long maximum_iterations, long ignore_object_index, real_point3d const * position, real_point3d const * previous_position, long ignore_rigid_body_index, real_point3d * fixed_position, bool ignore_phantoms);
extern bool simple_fix_havok_object_position(long object_index, long reference_object_index, float distance, e_havok_group group);

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_UTILITIES_H__

