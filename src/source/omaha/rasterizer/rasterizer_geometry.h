#ifndef __RASTERIZER_GEOMETRY_H__
#define __RASTERIZER_GEOMETRY_H__
#pragma once

/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>

#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_shaders.h"

/* ---------- constants */

enum e_vertex_buffer_declaration
{
#ifndef __VERTEX_BUFFER_DECLARATION_NONE_DEFINED__
#define __VERTEX_BUFFER_DECLARATION_NONE_DEFINED__
    _vertex_buffer_declaration_none = 0,
#endif
    _vertex_buffer_declaration_world = 1,
    _vertex_buffer_declaration_rigid = 2,
    _vertex_buffer_declaration_skinned = 3,
    _vertex_buffer_declaration_lightmap_uv = 4,
    _vertex_buffer_declaration_lightmap_color = 5,
    _vertex_buffer_declaration_lightmap_per_vertex_lightprobe = 6,
    _vertex_buffer_declaration_pca = 7,
    _vertex_buffer_declaration_ldprt = 8,
    _vertex_buffer_declaration_prt_ambient_only = 9,
    _vertex_buffer_declaration_prt_linear = 10,
    _vertex_buffer_declaration_prt_quadratic = 11,
    _vertex_buffer_declaration_screen = 12,
    _vertex_buffer_declaration_debug = 13,
    _vertex_buffer_declaration_vert_color = 14,
    _vertex_buffer_declaration_transparent = 15,
    _vertex_buffer_declaration_particle_storage = 16,
    _vertex_buffer_declaration_address2d = 17,
    _vertex_buffer_declaration_contrail_storage = 18,
    _vertex_buffer_declaration_light_volume_storage = 19,
    _vertex_buffer_declaration_decorator_instance = 20,
    _vertex_buffer_declaration_index_buffer_triangle_list = 21,
    _vertex_buffer_declaration_index_buffer_triangle_strip = 22,
    _vertex_buffer_declaration_index_buffer_quad_list = 23,
    _vertex_buffer_declaration_decorator_vertex = 24,
    _vertex_buffer_declaration_particle_model_vertex = 25,
    _vertex_buffer_declaration_index_buffer_water = 26,
    _vertex_buffer_declaration_water = 27,
    _vertex_buffer_declaration_ripple_particle = 28,
    _vertex_buffer_declaration_beam_storage = 29,
    _vertex_buffer_declaration_unknown_30 = 30,
    _vertex_buffer_declaration_unknown_31 = 31,
    _vertex_buffer_declaration_unknown_32 = 32,
    _vertex_buffer_declaration_unknown_33 = 33,
    _vertex_buffer_declaration_unknown_34 = 34,
    _vertex_buffer_declaration_unknown_35 = 35,
    _vertex_buffer_declaration_unknown_36 = 36,
    _vertex_buffer_declaration_unknown_37 = 37,
#ifndef __VERTEX_BUFFER_DECLARATION_COUNT_DEFINED__
#define __VERTEX_BUFFER_DECLARATION_COUNT_DEFINED__
    k_number_of_vertex_buffer_declarations = 38,
#endif
};

/* ---------- definitions */

class c_rasterizer_vertex_buffer
{
public:
    void set(e_vertex_buffer_declaration declaration_type, long vertex_count, long stride);
    void set_d3d_buffer(D3DVertexBuffer * d3d_buffer);
    unsigned char get_vertex_stride(void) const;
    unsigned long get_vertex_count(void) const;
    D3DVertexBuffer * get_d3d_buffer(void) const;
    e_vertex_buffer_declaration get_declaration(void) const;

    bool create(e_vertex_buffer_declaration declaration_type, long vertex_count);
    bool create_in_place(e_vertex_buffer_declaration declaration_type, long vertex_count, D3DVertexBuffer * hardware_vertex_buffer, void * vertex_data);
    void release(void);
    void const * read_lock(bool manually_flush);
    void * write_lock(void);
    bool unlock(void);

    static void delete_proc(void * element);
    static e_vertex_buffer_usage get_usage_from_declaration(e_vertex_buffer_declaration declaration);

private:
    friend class c_rasterizer_vertex_buffer_factory_interface;

    unsigned char m_declaration_type;
    unsigned char m_stride;
    long m_vertex_count;
    D3DVertexBuffer * m_d3d_buffer;
};

class c_rasterizer_vertex_buffer_factory_interface
{
public:
    static bool create(c_rasterizer_vertex_buffer * buffer, e_vertex_buffer_declaration declaration_type, long vertex_count, void const * vertex_data, long owner_tag_index);
    static void const * read_lock(c_rasterizer_vertex_buffer * buffer, bool manually_flush);
    static void * write_lock(c_rasterizer_vertex_buffer * buffer);
    static bool unlock(c_rasterizer_vertex_buffer * buffer);
    static void release(c_rasterizer_vertex_buffer * buffer);
};

class c_rasterizer_index_buffer_factory_interface
{
public:
    static bool create(c_rasterizer_index_buffer * buffer, e_primitive_type primitive_type, long index_count, bool is_32bit);
    static unsigned short const * read_lock(c_rasterizer_index_buffer * buffer, bool manually_flush);
    static unsigned short * write_lock(c_rasterizer_index_buffer * buffer);
    static bool unlock(c_rasterizer_index_buffer * buffer);
    static void release(c_rasterizer_index_buffer * buffer);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_GEOMETRY_H__
