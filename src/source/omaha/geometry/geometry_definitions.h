#pragma once
#ifndef __GEOMETRY_DEFINITIONS_H__
#define __GEOMETRY_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_mesh_flags
{
    _mesh_flag_unindexed_bit = 4,
    _mesh_flag_has_fur_bit = 6,
};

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

struct s_compression_optimized_info
{
    unsigned long compression_flags;
    vector4d position_scale;
    vector4d position_offset;
    vector4d texcoord_transform;
};

struct geometry_material
{
    s_tag_reference render_method;
    unsigned char unknown_10[0x1C];
};

struct s_part
{
    short render_method_index;
    short transparent_sorting_index;
    long index_start;
    long index_count;
    short subpart_start;
    short subpart_count;
    char part_type;
    char specialized_render;
    unsigned short flags;
    unsigned short budget_vertex_count;
    short tessellation;
};

struct s_subpart
{
    long index_start;
    long index_count;
    unsigned short part_index;
    unsigned short budget_vertex_count;
    long analytical_light_index;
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
            short index_buffer_index;
            short index_buffer_tessellation;
            unsigned short flags;
            unsigned char rigid_node_index;
            unsigned char vertex_type;
            unsigned char prt_vertex_type;
            unsigned char lighting_policy;
            unsigned char index_buffer_type;
            unsigned char pad_33;
        };
    unsigned char unknown_00[0x34];
    };
    s_tag_block instance_buckets;
    unsigned char unknown_40[0x5C - 0x40];
};

struct s_per_mesh_node_map
{
    s_tag_block node_map;
};

struct s_render_geometry
{
    unsigned long runtime_flags;
    s_tag_block meshes;
    s_tag_block compression_infos;
    s_tag_block part_sorting_positions;
    s_tag_block user_data;
    s_tag_block per_mesh_temporary;
    unsigned char pad_40[0x0C];
    s_tag_block per_mesh_node_map;
    s_tag_block per_mesh_subpart_visibility;
    s_tag_block per_mesh_prt_data;
    s_tag_block per_instance_lightmap_texcoords;
    s_tag_block per_instance_lightmap_texcoords_vertex_buffer;
    s_tag_block water_bounding_boxes;
    unsigned char api_resource[8];
};

/* ---------- prototypes */

class c_rasterizer_index_buffer;
extern c_rasterizer_vertex_buffer * render_geometry_get_vertex_buffer(s_render_geometry const * geometry, long index);
extern c_rasterizer_index_buffer * render_geometry_get_index_buffer(s_render_geometry const * geometry, long index);
enum e_runtime_platform_type;
extern unsigned long const k_render_geometry_xsync_version;
extern bool render_geometry_process_for_sync(s_render_geometry * geometry, e_runtime_platform_type platform, unsigned long group_tag);
extern void render_geometry_teardown(s_render_geometry * geometry);
extern bool render_geometry_fixup(s_render_geometry * geometry);
extern void render_geometry_commit(long tag_index, s_render_geometry * geometry);

extern c_rasterizer_vertex_buffer const * mesh_get_vertex_buffer(
    s_render_geometry const * render_geometry,
    s_mesh const * mesh,
    e_vertex_buffer_usage usage);

/* ---------- globals */

/* ---------- public code */

#endif // __GEOMETRY_DEFINITIONS_H__

