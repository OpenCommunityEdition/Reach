#ifndef __RASTERIZER_CONSTANT_TABLE_H__
#define __RASTERIZER_CONSTANT_TABLE_H__
#pragma once

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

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
};

/* ---------- prototypes */

/* ---------- globals */

extern struct s_tag_struct_definition global_rasterizer_constant_table_struct;

/* ---------- public code */

#endif // __RASTERIZER_CONSTANT_TABLE_H__
