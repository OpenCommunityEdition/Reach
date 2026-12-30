#pragma once
#ifndef __RENDER_MODEL_DEFINITIONS_H__
#define __RENDER_MODEL_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\geometry\geometry_definitions.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    RENDER_MODEL_DEFINITION_TAG = 'mode',
    IMPOSTER_MODEL_DEFINITION_TAG = 'impo',
    k_render_model_section_invalid = 255,
    k_render_model_instance_bitfield_bit_count = 128,
    k_render_model_instance_bitfield_dword_count = k_render_model_instance_bitfield_bit_count / 32,
    MAXIMUM_NODES_PER_MODEL = 255,
    MAXIMUM_REGIONS_PER_MODEL = 16,
};

enum e_render_model_flags
{
    _render_model_has_node_maps_bit = 2,
};

enum e_render_geometry_user_data_type
{
    _user_data_prt_info = 0,
};

/* ---------- definitions */

struct s_render_geometry_user_data_prt_info
{
    enum
    {
        _compressed_bit = 1,
    };

    long size_in_bytes(void)
    {
        return calculate_size_in_bytes(
            m_num_coefficients,
            m_num_lights,
            m_num_vertices,
            m_order);
    }

    static long calculate_size_in_bytes(long num_coefficients, long num_lights, long num_vertices, long order)
    {
        return header_size() + ((num_lights * (order + 1)) * num_coefficients * num_vertices) * sizeof(float);
    }

    static long header_size(void)
    {
        return sizeof(s_render_geometry_user_data_prt_info);
    }

    long m_num_coefficients;            // 0x00
    long m_num_lights;                  // 0x04
    long m_num_vertices;                // 0x08
    long m_order;                       // 0x0C
    long m_flags;                       // 0x10
};

struct s_render_geometry_user_data
{
    unsigned char user_data_type;       // 0x00
    unsigned char pad01[3];             // 0x01
    s_tag_data data;                    // 0x04 (address at 0x10)
};

struct s_render_geometry_part
{
    short material_index;               // 0x00
    unsigned char pad2[22];
};

struct s_render_geometry_subpart
{
    unsigned char pad0[8];
    unsigned short part_index;          // 0x08
    unsigned char padA[6];
};

struct s_render_geometry_mesh
{
    s_tag_block parts;                  // 0x00
    s_tag_block subparts;               // 0x0C (12)
    unsigned char pad18[68];
};

struct render_model_permutation
{
    long name;                          // 0x00
    short mesh_index;                   // 0x04
    unsigned short mesh_count;          // 0x06
    unsigned long instance_flags[4];    // 0x08
};

struct render_model_region
{
    long name;                          // 0x00
    s_tag_block permutations;           // 0x04
};

struct render_model_node
{
    long name;                          // 0x00
    short parent_node_index;            // 0x04
    short first_child_node_index;       // 0x06
    short next_sibling_node_index;      // 0x08
    unsigned char padA[2];              // 0x0A
    real_point3d default_translation;   // 0x0C
    real32_quaternion default_rotation; // 0x18
    union
    {
    unsigned char pad28[0x38];          // 0x28
        real_matrix4x3 default_inverse_matrix;
    };
};

struct render_model_marker
{
    char region_index;                  // 0x00
    char permutation_index;             // 0x01
    unsigned char node_index;           // 0x02
    unsigned char flags;                // 0x03
    real_point3d translation;           // 0x04
    real32_quaternion rotation;         // 0x10
    float scale;                        // 0x20
    vector3d direction;                 // 0x24
};

struct render_model_marker_group
{
    long name;                          // 0x00
    s_tag_block markers;                // 0x04
};

struct render_model_definition
{
    union
    {
    unsigned char pad0[12];
        struct
        {
            long name;
            unsigned short flags;
            short version;
            long runtime_import_info_checksum;
        };
    };
    s_tag_block regions;                // 0x0C (12)
    unsigned char pad18[4];
    long instance_starting_mesh_index;  // 0x1C (28)
    s_tag_block instance_placements;    // 0x20 (32)
    unsigned char pad2C[4];
    s_tag_block nodes;                  // 0x30 (48)
    s_tag_block marker_groups;          // 0x3C (60)
    s_tag_block materials;              // 0x48 (72)
    union
    {
        struct
        {
    unsigned char pad54[20];
    s_tag_block meshes;                 // 0x68 (104)
        };
        s_tag_block errors;             // 0x54 (84)
        struct
        {
            unsigned char unknown_54[0x10];
            s_render_geometry render_geometry; // 0x64
        };
    };
    union
    {
    unsigned char unknown_100[0x24C - 0x100];
        struct
        {
            unsigned char unknown_100_to_10C[0x10C - 0x100];
            s_tag_block sky_sun_data;
            unsigned char unknown_118_to_1D8[0x1D8 - 0x118];
            vector4d vmf_constants[4];
            vector3d sun_direction;
            real_linear_rgb_color sun_color;
        };
        struct
        {
            unsigned char unknown_100_to_224[0x224 - 0x100];
            rgb_color sun_color_rgb;
        };
    };
    s_tag_block default_node_orientations;
};

struct s_imposter_model_definition
{
    long name;
    short quality;
    unsigned char pad_06[2];
    float brightness_adjustment;
    s_tag_block node_maps;
    s_tag_block regions;
    s_render_geometry render_geometry;
};

/* ---------- prototypes */

extern void render_model_definition_get_node_orientation(render_model_definition const * render_model, short node_index, real_orientation * orientation);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_MODEL_DEFINITIONS_H__
