#pragma once
#ifndef __RASTERIZER_VERTEX_DEFINITIONS_H__
#define __RASTERIZER_VERTEX_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\cseries\runtime_platform.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_rasterizer_vertex_attribute
{
    _rasterizer_vertex_attribute_position = 0,
    _rasterizer_vertex_attribute_node_indices = 1,
    _rasterizer_vertex_attribute_node_weights = 2,
    _rasterizer_vertex_attribute_texcoord = 3,
    _rasterizer_vertex_attribute_normal = 4,
    _rasterizer_vertex_attribute_binormal = 5,
    _rasterizer_vertex_attribute_tangent = 6,
    _rasterizer_vertex_attribute_secondary_texcoord = 7,
    _rasterizer_vertex_attribute_color = 8,
    _rasterizer_vertex_attribute_vert_color = 9,
    _rasterizer_vertex_attribute_billboard_offset = 10,
    _rasterizer_vertex_attribute_billboard_axis = 11,
    _rasterizer_vertex_attribute_pca_cluster_id = 12,
    _rasterizer_vertex_attribute_pca_weights = 13,
    NUMBER_OF_RASTERIZER_VERTEX_ATTRIBUTES = 14,
    _rasterizer_vertex_attribute_skip_bytes = -2,
    _rasterizer_vertex_attribute_terminator = -1,
};

enum e_rasterizer_vertex_format
{
    _rasterizer_vertex_format_real = 0,
    _rasterizer_vertex_format_real_vector2d = 1,
    _rasterizer_vertex_format_real_vector3d = 2,
    _rasterizer_vertex_format_real_vector4d = 3,
    _rasterizer_vertex_format_byte_vector4d = 4,
    _rasterizer_vertex_format_byte_vector4d_normalized = 5,
    _rasterizer_vertex_format_byte_argb_color = 6,
    _rasterizer_vertex_format_short_vector2d = 7,
    _rasterizer_vertex_format_short_vector4d = 8,
    _rasterizer_vertex_format_short_vector2d_normalized = 9,
    _rasterizer_vertex_format_short_vector4d_normalized = 10,
    _rasterizer_vertex_format_word_vector2d_normalized = 11,
    _rasterizer_vertex_format_word_vector4d_normalized = 12,
    _rasterizer_vertex_format_10_11_11 = 13,
    _rasterizer_vertex_format_10_11_11_normalized = 14,
    _rasterizer_vertex_format_real16_vector2d = 15,
    _rasterizer_vertex_format_real16_vector4d = 16,
    _rasterizer_vertex_format_2_10_10_10_normalized = 17,
    _rasterizer_vertex_format_11_11_10 = 18,
    _rasterizer_vertex_format_10_10_10_2 = 19,
    k_number_of_rasterizer_vertex_formats = 20,
};

enum
{
    k_maximum_vertex_register_mappings = 12,
#ifndef __VERTEX_BUFFER_DECLARATION_COUNT_DEFINED__
#define __VERTEX_BUFFER_DECLARATION_COUNT_DEFINED__
    k_number_of_vertex_buffer_declarations = 38,
#endif
#ifndef __VERTEX_BUFFER_DECLARATION_NONE_DEFINED__
#define __VERTEX_BUFFER_DECLARATION_NONE_DEFINED__
    _vertex_buffer_declaration_none = 0,
#endif
};

/* ---------- definitions */

struct rasterizer_vertex_register_mapping
{
    unsigned char attribute;
    unsigned char format;
    unsigned char usage;
    unsigned char usage_index;
};

struct rasterizer_vertex_declaration
{
    unsigned char type;
    rasterizer_vertex_register_mapping xenon_mappings[13];
    rasterizer_vertex_register_mapping pc_mappings[13];
};

extern rasterizer_vertex_declaration const * rasterizer_vertex_get_declaration(long vertex_declaration_index);

struct rasterizer_vertex_transparent
{
    real_point3d position;
    vector2d texcoord;
    unsigned long color;
};

struct rasterizer_vertex_screen
{
    real_point2d position;
    union
    {
        struct
        {
            vector2d texcoord;
            unsigned long color;
        };
    unsigned char reserved_08[0x14 - 0x08];
    };
};

struct s_raw_vertex
{
    real_point3d position;          // 0x00
    real_point2d texcoord;          // 0x0C
    vector3d normal;                // 0x14
    vector3d binormal;              // 0x20
    vector3d tangent;               // 0x2C
    real_point2d lightmap_texcoord; // 0x38
    unsigned char node_indices[4];  // 0x40
    float node_weights[4];          // 0x44
    real_point3d vert_color;        // 0x54
};

/* ---------- prototypes */

extern unsigned char rasterizer_vertex_get_stride_from_declaration_platform(long declaration_type, e_runtime_platform_type platform);
extern unsigned char rasterizer_vertex_get_stride_from_declaration(long declaration_type);

extern void rasterizer_vertex_write_skip_bytes(rasterizer_vertex_register_mapping const * register_mapping, void ** data);
extern void rasterizer_vertex_write_real_point3d(rasterizer_vertex_register_mapping const * register_mapping, real_point3d const * point, float w, void ** data);
extern void rasterizer_vertex_read_real_point3d(rasterizer_vertex_register_mapping const * register_mapping, real_point3d * point, void ** data);
extern void rasterizer_vertex_write_real_point2d(rasterizer_vertex_register_mapping const * register_mapping, real_point2d const * point, void ** data);
extern void rasterizer_vertex_write_real_vector3d(rasterizer_vertex_register_mapping const * register_mapping, vector3d const * vector, void ** data);
extern void rasterizer_vertex_write_color(rasterizer_vertex_register_mapping const * register_mapping, unsigned long color, void ** data);
extern void rasterizer_vertex_write_node_indices(rasterizer_vertex_register_mapping const * register_mapping, unsigned char const * node_indices, void ** data);
extern void rasterizer_vertex_write_node_weights(rasterizer_vertex_register_mapping const * register_mapping, float const * node_weights, void ** data);
extern void rasterizer_vertex_write(long declaration_index, s_raw_vertex const * vertex, void ** data);
extern unsigned long rasterizer_vertex_register_get_size_platform(rasterizer_vertex_register_mapping const * register_mapping, e_runtime_platform_type runtime_platform);
extern unsigned char rasterizer_vertex_get_stride_from_format_platform(long vertex_format, e_runtime_platform_type runtime_platform);
extern unsigned long rasterizer_vertex_register_get_size(rasterizer_vertex_register_mapping const * register_mapping);
extern unsigned char rasterizer_vertex_get_stride_from_format(long vertex_format);
extern rasterizer_vertex_declaration * rasterizer_vertex_get_declaration_modifiable(long vertex_declaration_index);
extern rasterizer_vertex_register_mapping const * rasterizer_vertex_declaration_get_mapping(long vertex_declaration_index, long register_mapping_index, e_runtime_platform_type runtime_platform);
extern rasterizer_vertex_register_mapping * rasterizer_vertex_declaration_get_mapping_modifiable(long vertex_declaration_index, long register_mapping_index, e_runtime_platform_type runtime_platform);
extern void rasterizer_vertex_byte_swap(long declaration_index, void * vertex, long vertex_size);

/* ---------- globals */

extern long const g_rasterizer_to_d3d_vertex_usage_mapping[NUMBER_OF_RASTERIZER_VERTEX_ATTRIBUTES];

/* ---------- public code */

#endif // __RASTERIZER_VERTEX_DEFINITIONS_H__
