#pragma once
#ifndef __VISIBILITY_COLLECTION_RENDER_H__
#define __VISIBILITY_COLLECTION_RENDER_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

struct structure_bsp;
struct s_visibility_region;

struct visibility_region_projection
{
    unsigned char projection_header[0x38];
    real_matrix4x3 basis_to_world;
    unsigned char near_padding[0x70 - 0x6C];
    float near_distance;
    unsigned char far_padding[0x88 - 0x74];
    float far_distance;
    unsigned char volume_storage[0x200 - 0x8C];
    long point_count;
    real_point2d points[5];
    unsigned char alignment_tail[0x230 - 0x22C];
};

struct visibility_region_volume
{
    unsigned char volume_header[0x80];
    real_point3d world_vertices[5];
    unsigned char volume_tail[0x170 - 0xBC];
};

struct s_visibility_cluster_debug_view
{
    unsigned char cluster_header[4];
    char bsp_index;
    unsigned char cluster_index;
    short projection_volume_counts[12];
};

struct s_visibility_region_debug_view
{
    short projection_count;
    unsigned char header_reserved[0x10 - 0x02];
    visibility_region_projection projections[6];
    short cluster_count;
    unsigned char cluster_storage[0x1728 - 0xD32];
    short volume_count;
    unsigned char volume_header_reserved[0x1730 - 0x172A];
    visibility_region_volume volumes[1];
};

class c_visibility_collection_render
{
public:
    static void render_structure_cluster_portal(structure_bsp const * bsp, short portal_index, float alpha);
    static void render_region_cluster_portals(long region_cluster_index, float alpha, bool only_visible);
    static void render_visible_portals(void);
    static void render_debug_visibility_region(s_visibility_region const * region);
};

/* ---------- prototypes */

class c_visibility_collection;
extern c_visibility_collection * get_global_camera_collection(void);

/* ---------- globals */

extern bool visibility_debug_region_projections;
extern bool visibility_debug_region_volumes;

/* ---------- public code */

#endif // __VISIBILITY_COLLECTION_RENDER_H__

