#ifndef __VISIBILITY_H__
#define __VISIBILITY_H__
#pragma once

/* ---------- headers */

#include <xtl.h>
#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"
#include "omaha\math\xboxmath_collision.h"

/* ---------- constants */

/* ---------- definitions */

struct visibility_volume
{
    XMVECTOR vector_planes[6];            // 0x00
    short projection_index;               // 0x60
    short region_cluster_index;           // 0x62
    long plane_index;                     // 0x64
    short plane_bsp_index;                // 0x68
    short parent_volume_index;            // 0x6A
    real_rectangle2d frustum_bounds;      // 0x6C
    float portal_nearest_z;               // 0x7C
    real_point3d world_vertices[5];       // 0x80
    real_rectangle3d world_bounds;        // 0xBC
    real_plane3d world_planes[6];         // 0xD4
    real_vector3d world_edge_vectors[4];  // 0x134
    unsigned char pad164[0x0C];           // 0x164
};

struct visibility_projection
{
    bool parallel_projection_flag;        // 0x00
    unsigned char pad01[3];               // 0x01
    real_matrix4x3 world_to_basis;        // 0x04
    real_matrix4x3 basis_to_world;        // 0x38
    bool near_bounded_flag;               // 0x6C
    unsigned char pad6D[3];               // 0x6D
    float near_distance;                  // 0x70
    real_plane3d near_plane;              // 0x74
    bool far_bounded_flag;                // 0x84
    bool far_bounded_spherical_flag;      // 0x85
    unsigned char pad86[2];               // 0x86
    float far_distance;                   // 0x88
    bool volume_bounded_flag;             // 0x8C
    unsigned char pad8D[3];               // 0x8D
    visibility_volume volume;             // 0x90
};

struct visibility_volume_intersection
{
    real_rectangle3d intersection_bounds;        // 0x00
    real_rectangle3d lit_bounds;                 // 0x18
    real_point2d project_points_convex_hull[12]; // 0x30
    short projected_points_convex_hull_count;    // 0x90
    long light_volume_index;                     // 0x94
    long light_projection_index;                 // 0x98
};

#ifndef __VISIBILITY_COLLECTION_H__
struct visibility_cluster
{
    unsigned char cluster_reference[2];   // 0x00
    short cluster_index;                  // 0x02
    unsigned char pad04[2];               // 0x04
    short volume_counts[6];               // 0x06
    short first_volume_indices[6];        // 0x12
};

struct s_visibility_region
{
    short projection_count;               // 0x00
    unsigned char pad02[0xD2E];           // 0x02
    short cluster_count;                  // 0xD30
    visibility_cluster clusters[1];       // 0xD32
};

#endif

/* ---------- prototypes */

extern visibility_cluster const * visibility_region_get_cluster(s_visibility_region const * region, long region_cluster_index);
extern visibility_volume const * visibility_region_get_cluster_volume(s_visibility_region const * region, visibility_cluster const * cluster, long projection_index, long cluster_volume_index);
extern long visibility_volume_test_box(visibility_volume const * volume, real_rectangle3d const * bounds, bool test_frustum_against_cube);

inline void FastIntersectSpherePlane(FXMVECTOR center, FXMVECTOR radius, FXMVECTOR plane, XMVECTOR & outside, XMVECTOR & inside)
{
    XMVECTOR dist = XMVector4Dot(center, plane);
    outside = XMVectorGreater(dist, radius);
    inside = XMVectorLess(dist, -radius);
}

inline long visibility_volume_test_sphere(visibility_volume const * volume, real_point3d const * point, float radius)
{
    XMVECTOR center = XMVectorSet(point->x, point->y, point->z, 1.0f);
    XMVECTOR radius_vec = XMVectorReplicate(radius);
    XMVECTOR outside;
    XMVECTOR inside;
    FastIntersectSpherePlane(center, radius_vec, volume->vector_planes[0], outside, inside);
    return XMVector4EqualInt(outside, XMVectorSplatOne()) ? 0 : 1;
}

/* ---------- globals */

/* ---------- public code */

#endif // __VISIBILITY_H__

