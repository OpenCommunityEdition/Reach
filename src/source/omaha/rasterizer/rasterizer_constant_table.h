#ifndef __RASTERIZER_CONSTANT_TABLE_H__
#define __RASTERIZER_CONSTANT_TABLE_H__
#pragma once

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\rasterizer\rasterizer_shaders.h"

/* ---------- constants */

/* ---------- definitions */

struct ID3DXConstantTable;

class c_rasterizer_constant_definition
{
public:
    enum e_register_set
    {
        _register_set_bool = 0,
        _register_set_int,
        _register_set_float,
        _register_set_sampler,
        k_register_set_max,
    };

    long m_name;
    unsigned short m_register_start;
    unsigned char m_register_count;
    unsigned char m_register_set;

    e_register_set get_register_set(void) const;
    unsigned long get_register_start(void) const;
    unsigned long get_register_count(void) const;
    void restrict(long register_count);
    void set_vertex_shader_constants(void const * data) const;
    void set_pixel_shader_constants(void const * data) const;
    void own_vertex_shader_constants(void) const;
    void own_pixel_shader_constants(void) const;
    void disown_vertex_shader_constants(void) const;
    void disown_pixel_shader_constants(void) const;
    void set_vertex_shader_constants_direct(void const * data) const;
    void set_pixel_shader_constants_direct(void const * data) const;
};

class c_rasterizer_constant_table_definition
{
public:
    enum e_shader_type
    {
        _shader_vertex = 0,
        _shader_pixel,
        _shader_compute,
        k_max_shader_type,
    };

    s_tag_block m_constants;
    unsigned char m_shader_type;

    c_rasterizer_constant_definition const * get_constant_definition(long index) const;
    c_rasterizer_constant_definition * get_constant_definition_modifiable(long index) const;
    long get_constant_by_name(long name) const;
    long try_get_constant_by_name(long name) const;
    long try_get_constant_by_name_and_register_set(long name, long register_set) const;
    void generate(ID3DXConstantTable * constant_table, e_shader_type shader_type);
    void clear(void);
    void own_constants(c_rasterizer_constant_definition const * constant) const;
    void disown_constants(c_rasterizer_constant_definition const * constant) const;
    void set_constants(c_rasterizer_constant_definition const * constant, void const * data) const;
    void set_constants_direct(c_rasterizer_constant_definition const * constant, void const * data) const;
};

/* ---------- prototypes */

/* ---------- globals */

extern struct s_tag_struct_definition global_rasterizer_constant_table_struct;

/* ---------- public code */


#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_constant_table.h"

inline unsigned long c_rasterizer_constant_definition::get_register_start(void) const
{
    return m_register_start;
}

inline unsigned long c_rasterizer_constant_definition::get_register_count(void) const
{
    return m_register_count;
}

inline void c_rasterizer_constant_definition::restrict(long register_count)
{
    vassert_tag_debug_untracked_jul_11_2011(43, get_register_count() >= static_cast<unsigned long>(register_count), "Tried to restrict shader constant to a range larger than initial range!");
    m_register_count = static_cast<unsigned char>(register_count);
}

inline void c_rasterizer_constant_definition::own_vertex_shader_constants(void) const
{
    c_rasterizer_shaders::own_vertex_shader_constants(get_register_start(), get_register_count());
}

inline void c_rasterizer_constant_definition::own_pixel_shader_constants(void) const
{
    c_rasterizer_shaders::own_pixel_shader_constants(get_register_start(), get_register_count());
}

inline void c_rasterizer_constant_definition::disown_vertex_shader_constants(void) const
{
    c_rasterizer_shaders::disown_vertex_shader_constants(get_register_start(), get_register_count());
}

inline void c_rasterizer_constant_definition::disown_pixel_shader_constants(void) const
{
    c_rasterizer_shaders::disown_pixel_shader_constants(get_register_start(), get_register_count());
}

inline void c_rasterizer_constant_definition::set_vertex_shader_constants(void const * data) const
{
    c_rasterizer_shaders::set_vertex_shader_constant(get_register_start(), get_register_count(), static_cast<vector4d const *>(data));
}

inline void c_rasterizer_constant_definition::set_pixel_shader_constants(void const * data) const
{
    c_rasterizer_shaders::set_pixel_shader_constant(get_register_start(), get_register_count(), static_cast<vector4d const *>(data));
}

inline void c_rasterizer_constant_definition::set_vertex_shader_constants_direct(void const * data) const
{
    vector4d * destination;
    c_rasterizer_shaders::begin_vertex_shader_constant(get_register_start(), (get_register_count() + 3) & ~3, &destination);
    memcpy(destination, data, get_register_count() * sizeof(vector4d));
    c_rasterizer_shaders::end_vertex_shader_constant();
}

inline void c_rasterizer_constant_definition::set_pixel_shader_constants_direct(void const * data) const
{
    vector4d * destination;
    c_rasterizer_shaders::begin_pixel_shader_constant(get_register_start(), (get_register_count() + 3) & ~3, &destination);
    memcpy(destination, data, get_register_count() * sizeof(vector4d));
    c_rasterizer_shaders::end_pixel_shader_constant();
}

inline c_rasterizer_constant_definition const * c_rasterizer_constant_table_definition::get_constant_definition(long index) const
{
    return static_cast<c_rasterizer_constant_definition const *>(tag_block_get_element_with_size(&m_constants, index, sizeof(c_rasterizer_constant_definition)));
}

inline void c_rasterizer_constant_table_definition::own_constants(c_rasterizer_constant_definition const * constant) const
{
    if (m_shader_type == _shader_vertex)
    {
        constant->own_vertex_shader_constants();
    }
    else
    {
        constant->own_pixel_shader_constants();
    }
}

inline void c_rasterizer_constant_table_definition::disown_constants(c_rasterizer_constant_definition const * constant) const
{
    if (m_shader_type == _shader_vertex)
    {
        constant->disown_vertex_shader_constants();
    }
    else
    {
        constant->disown_pixel_shader_constants();
    }
}

inline void c_rasterizer_constant_table_definition::set_constants(c_rasterizer_constant_definition const * constant, void const * data) const
{
    if (m_shader_type == _shader_vertex)
    {
        constant->set_vertex_shader_constants(data);
    }
    else
    {
        constant->set_pixel_shader_constants(data);
    }
}

inline void c_rasterizer_constant_table_definition::set_constants_direct(c_rasterizer_constant_definition const * constant, void const * data) const
{
    if (m_shader_type == _shader_vertex)
    {
        constant->set_vertex_shader_constants_direct(data);
    }
    else
    {
        constant->set_pixel_shader_constants_direct(data);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __RASTERIZER_CONSTANT_TABLE_H__
