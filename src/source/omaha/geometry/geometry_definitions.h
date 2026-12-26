#pragma once
#ifndef __GEOMETRY_DEFINITIONS_H__
#define __GEOMETRY_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct geometry_block_info
{
    long block_offset;
    long block_size;
    long section_data_size;
    long resource_data_size;
    s_tag_block resources;
    long runtime_owner_tag_index;
    short owner_tag_section_offset;
    bool runtime_section_valid;
    unsigned char pad;
    long runtime_cache_block_index;
};

struct s_instance_bucket
{
    short mesh_index;
    short definition_index;
    s_tag_block instances;
};

struct s_compression_info
{
    unsigned long compression_flags;
    real_rectangle3d position_bounds;
    real_rectangle2d texcoord_bounds;
    unsigned char unknown_2C[0x34 - 0x2C];
};

struct s_mesh
{
    union
    {
        struct
        {
            s_tag_block parts;
            s_tag_block subparts;
            unsigned short vertex_buffer_indices[k_number_of_vertex_buffer_usages];
        };
    unsigned char unknown_00[0x34];
    };
    s_tag_block instance_buckets;
    unsigned char unknown_40[0x5C - 0x40];
};

struct s_render_geometry
{
    unsigned long runtime_flags;
    s_tag_block meshes;
    s_tag_block compression_infos;
};

/* ---------- prototypes */

extern c_rasterizer_vertex_buffer const * mesh_get_vertex_buffer(
    s_render_geometry const * render_geometry,
    s_mesh const * mesh,
    e_vertex_buffer_usage usage);

/* ---------- globals */

/* ---------- public code */

#endif // __GEOMETRY_DEFINITIONS_H__

