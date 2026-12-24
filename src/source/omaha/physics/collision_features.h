#pragma once
#ifndef __COLLISION_FEATURES_H__
#define __COLLISION_FEATURES_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"
#include "omaha\physics\collision_bsp_references.h"

/* ---------- constants */

enum e_collision_feature_type
{
    _collision_feature_sphere = 0,
    _collision_feature_cylinder,
    _collision_feature_prism,
    NUMBER_OF_COLLISION_FEATURE_TYPES
};

enum
{
    MAXIMUM_COLLISION_FEATURES_PER_TEST = 256,
    MAXIMUM_POINTS_PER_COLLISION_PRISM = 8,
};

/* ---------- definitions */

struct collision_sphere
{
    long bsp_index;
    unsigned long flags;
    long object_index;
    long bsp_reference_index;
    unsigned char surface_index;
    unsigned char breakable_surface_index;
    short material_index;
    real_point3d center;
    real radius;
};

struct collision_cylinder
{
    long bsp_index;
    unsigned long flags;
    long object_index;
    long bsp_reference_index;
    unsigned char surface_index;
    unsigned char breakable_surface_index;
    short material_index;
    real_point3d base;
    vector3d height;
    real radius;
};

struct collision_prism
{
    long bsp_index;
    unsigned long flags;
    long object_index;
    long bsp_reference_index;
    unsigned char surface_index;
    unsigned char breakable_surface_index;
    short material_index;
    plane3d plane;
    real height;
    short projection_axis;
    bool projection_sign;
    long point_count;
    real_point2d points[MAXIMUM_POINTS_PER_COLLISION_PRISM];
};

struct collision_feature_list
{
    short count[NUMBER_OF_COLLISION_FEATURE_TYPES];
    collision_sphere spheres[MAXIMUM_COLLISION_FEATURES_PER_TEST];
    collision_cylinder cylinders[MAXIMUM_COLLISION_FEATURES_PER_TEST];
    collision_prism prisms[MAXIMUM_COLLISION_FEATURES_PER_TEST];
};

struct collision_plane
{
    long bsp_index;
    unsigned long flags;
    long bsp_reference_index;
    unsigned char surface_index;
    unsigned char breakable_surface_index;
    short material_index;
    real t;
    real_point3d point;
    plane3d plane;
};

struct collision_bsp_test_sphere_result;

/* ---------- prototypes */

extern void collision_features_new(struct collision_feature_list * features);
extern void collision_features_from_point(union real_point3d const * point, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, long surface_index, unsigned char surface_flags, unsigned char breakable_surface_index, short material_index, struct collision_feature_list * features);
extern void collision_features_from_line(union real_point3d const * point, union vector3d const * vector, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, long surface_index, unsigned char surface_flags, unsigned char breakable_surface_index, short material_index, struct collision_feature_list * features);
extern void collision_features_from_polygon(short point_count, union real_point3d const * points, struct plane3d const * plane, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, long surface_index, unsigned char surface_flags, unsigned char breakable_surface_index, short material_index, struct collision_feature_list * features);

extern bool collision_sphere_test_point(struct collision_sphere const * sphere, union real_point3d const * point, float * distance_out, struct plane3d * plane_out);
extern bool collision_cylinder_test_point(struct collision_cylinder const * cylinder, union real_point3d const * point, float * distance_out, struct plane3d * plane_out);
extern bool collision_prism_test_point(struct collision_prism const * prism, union real_point3d const * point, float * distance_out, struct plane3d * plane_out);
extern bool collision_features_test_point(struct collision_feature_list const * features, union real_point3d const * point, struct collision_plane * plane_out);

extern bool collision_sphere_test_vector(struct collision_sphere const * sphere, union real_point3d const * origin, union vector3d const * vector, float * t_out, struct plane3d * plane_out);
extern bool collision_cylinder_test_vector(struct collision_cylinder const * cylinder, union real_point3d const * origin, union vector3d const * vector, float * t_out, struct plane3d * plane_out);
extern bool collision_prism_test_vector(struct collision_prism const * prism, union real_point3d const * origin, union vector3d const * vector, float * t_out, struct plane3d * plane_out);
extern bool collision_features_test_vector(struct collision_feature_list const * features, union real_point3d const * origin, union vector3d const * vector, struct collision_plane * plane_out);

extern void render_debug_collision_sphere(struct collision_sphere const * sphere, union argb_color const * color);
extern void render_debug_collision_cylinder(struct collision_cylinder const * cylinder, union argb_color const * color);
extern void render_debug_collision_prism(struct collision_prism const * prism, union argb_color const * color);
extern void render_debug_collision_features(struct collision_feature_list const * features);

extern void collision_features_from_vertex(class c_collision_bsp_reference bsp_reference, long vertex_index, struct real_matrix4x3 const * matrix, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, struct collision_feature_list * features);
extern void collision_features_from_edge(class c_collision_bsp_reference bsp_reference, long edge_index, struct real_matrix4x3 const * matrix, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, struct collision_feature_list * features);
extern void collision_features_from_surface(class c_collision_bsp_reference bsp_reference, long surface_index, struct real_matrix4x3 const * matrix, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, struct collision_feature_list * features);
extern void collision_bsp_get_features_in_sphere(class c_collision_bsp_reference bsp_reference, struct collision_bsp_test_sphere_result const * result, struct real_matrix4x3 const * matrix, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, long structure_bsp_index, struct collision_feature_list * features);

template<typename t_bsp_types>
extern void collision_features_from_vertex_internal(typename t_bsp_types::t_bsp const * bsp, long vertex_index, struct real_matrix4x3 const * matrix, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, struct collision_feature_list * features);
template<typename t_bsp_types>
extern void collision_features_from_edge_internal(typename t_bsp_types::t_bsp const * bsp, long edge_index, struct real_matrix4x3 const * matrix, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, struct collision_feature_list * features);
template<typename t_bsp_types>
extern void collision_features_from_surface_internal(typename t_bsp_types::t_bsp const * bsp, long surface_index, struct real_matrix4x3 const * matrix, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, struct collision_feature_list * features);
template<typename t_bsp_types>
extern void collision_bsp_get_features_in_sphere_internal(typename t_bsp_types::t_bsp const * bsp, struct collision_bsp_test_sphere_result const * result, struct real_matrix4x3 const * matrix, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, long structure_bsp_index, struct collision_feature_list * features);

extern bool structure_bsp_surface_is_active(long structure_bsp_index, long surface_index);
extern bool structure_bsp_edge_is_active(long structure_bsp_index, long edge_index);
extern bool structure_bsp_vertex_is_active(long structure_bsp_index, long vertex_index);

#endif // __COLLISION_FEATURES_H__
