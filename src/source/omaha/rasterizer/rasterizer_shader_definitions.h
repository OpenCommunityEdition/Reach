#pragma once
#ifndef __RASTERIZER_SHADER_DEFINITIONS_H__
#define __RASTERIZER_SHADER_DEFINITIONS_H__

/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_rasterizer_compiled_vertex_shader
{
public:
    unsigned char m_data[0x54];
    long m_runtime_shader;
};

class c_rasterizer_compiled_pixel_shader
{
public:
    unsigned char m_data[0x54];
    long m_runtime_shader;
};

class c_rasterizer_vertex_shader
{
public:
    static c_rasterizer_vertex_shader const * get(long tag_index)
    {
        return static_cast<c_rasterizer_vertex_shader const *>(tag_get('vtsh', tag_index));
    }

    unsigned long m_entry_point_flags;
    s_tag_block m_entry_points;
    long m_version;
    s_tag_block m_compiled_shaders;
};

class c_rasterizer_pixel_shader
{
public:
    static c_rasterizer_pixel_shader const * get(long tag_index)
    {
        return static_cast<c_rasterizer_pixel_shader const *>(tag_get('pixl', tag_index));
    }

    unsigned long m_entry_point_flags;
    s_tag_block m_entry_points;
    long m_version;
    s_tag_block m_compiled_shaders;
};

struct s_category_option_dependency
{
    long compiled_shader_index;
};

struct s_global_shader_category_dependency
{
    long definition_category_index;
    s_tag_block option_dependency;
};

struct s_global_shader_entry_point_dependency
{
    s_tag_block category_dependency;
    long default_compiled_shader_index;
};

struct s_global_vertex_shader_vertex_type
{
    s_tag_block entry_point_dependency;
};

struct s_global_render_method_vertex_shader
{
    s_tag_block vertex_types;
    long version;
    s_tag_block compiled_shaders;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_SHADER_DEFINITIONS_H__

