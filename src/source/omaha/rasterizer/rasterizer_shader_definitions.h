#pragma once
#ifndef __RASTERIZER_SHADER_DEFINITIONS_H__
#define __RASTERIZER_SHADER_DEFINITIONS_H__

/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>
#include <d3dx9.h>
#include "omaha\cseries\runtime_platform.h"
#include "omaha\rasterizer\rasterizer_constant_table.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\xenon\rasterizer_xenon_main.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_tag_interop_vtable_defaults
{
public:
    static bool write_interop_to_cache_file(long tag_index, s_tag_interop const * source_interop, s_tag_interop * dest_interop, s_cache_file_builder_stream_context const * context)
    {
        return s_tag_vtable_default_entry<bool>::call();
    }

    static void get_unused_cache_file_space(long tag_index, s_tag_interop const * interop, c_cache_file_space_marker * space_marker)
    {
        s_tag_vtable_default_entry<void>::call();
    }
};

DECLARE_TAG_VTABLE_PROC(write_interop_to_cache_file, c_tag_interop_vtable_defaults, bool, (long tag_index, s_tag_interop const * source_interop, s_tag_interop * dest_interop, s_cache_file_builder_stream_context const * context), (tag_index, source_interop, dest_interop, context))
DECLARE_TAG_VTABLE_PROC(get_unused_cache_file_space, c_tag_interop_vtable_defaults, void, (long tag_index, s_tag_interop const * interop, c_cache_file_space_marker * space_marker), (tag_index, interop, space_marker))

inline bool c_tag_interop_vtable_interface::has_write_interop_to_cache_file_proc(void) const
{
    return false;
}

inline bool c_tag_interop_vtable_interface::write_interop_to_cache_file_thunk(long, s_tag_interop const *, s_tag_interop *, s_cache_file_builder_stream_context const *) const
{
    return s_tag_vtable_default_entry<bool>::call();
}

inline bool c_tag_interop_vtable_interface::has_get_unused_cache_file_space_proc(void) const
{
    return false;
}

inline void c_tag_interop_vtable_interface::get_unused_cache_file_space_thunk(long, s_tag_interop const *, c_cache_file_space_marker *) const
{
    s_tag_vtable_default_entry<void>::call();
}

template<typename t_vtable>
class c_tag_interop_vtable :
    public c_tag_interop_vtable_interface
{
public:
    virtual bool has_write_interop_to_cache_file_proc(void) const
    {
        return s_tag_vtable_has_write_interop_to_cache_file<t_vtable>::k_value;
    }

    virtual bool write_interop_to_cache_file_thunk(long tag_index, s_tag_interop const * source_interop, s_tag_interop * dest_interop, s_cache_file_builder_stream_context const * context) const
    {
        return s_tag_vtable_has_write_interop_to_cache_file<t_vtable>::call(tag_index, source_interop, dest_interop, context);
    }

    virtual bool has_get_unused_cache_file_space_proc(void) const
    {
        return s_tag_vtable_has_get_unused_cache_file_space<t_vtable>::k_value;
    }

    virtual void get_unused_cache_file_space_thunk(long tag_index, s_tag_interop const * interop, c_cache_file_space_marker * space_marker) const
    {
        return s_tag_vtable_has_get_unused_cache_file_space<t_vtable>::call(tag_index, interop, space_marker);
    }
};

enum
{
    VERTEX_SHADER_TAG = 'vtsh',
    PIXEL_SHADER_TAG = 'pixl',
    GLOBAL_CACHE_FILE_PIXEL_SHADERS_TAG = 'gpix',
    HLSL_INCLUDE_TAG = 'hlsl',
    GLOBAL_VERTEX_SHADER_TAG = 'glvs',
    GLOBAL_PIXEL_SHADER_TAG = 'glps',
};

struct s_tag_d3d_vertex_shader
{
    D3DVertexShader * shader;
};

struct s_tag_d3d_pixel_shader
{
    D3DPixelShader * shader;
};

struct s_render_shader_descriptor
{
    s_tag_data header;
    s_tag_data physical_data;
};

class BungieD3DXInclude :
    public ID3DXInclude
{
public:
    virtual HRESULT __stdcall Open(D3DXINCLUDE_TYPE IncludeType, LPCSTR pFileName, LPCVOID pParentData, LPCVOID * ppData, UINT * pBytes);
    virtual HRESULT __stdcall Close(LPCVOID pData);
};

class c_rasterizer_compiled_shader
{
public:
    enum e_shader_flags
    {
        _shader_flag_requires_constant_table_bit = 0,
        k_shader_flags_count,
    };

    unsigned long m_flags;
    s_tag_data m_compiled_shaders[2];
    c_rasterizer_constant_table_definition m_constant_tables[2];
    unsigned long m_gprs;
    long m_cache_file_reference;

    void generate_constant_table(e_platform platform, c_rasterizer_constant_table_definition::e_shader_type shader_type);
    unsigned long const * get_compiled_shader(e_platform platform) const;
    void set_compiled_shader(e_platform platform, unsigned long * bytecode, unsigned long size, unsigned long gprs, c_rasterizer_constant_table_definition::e_shader_type shader_type);
    void delete_all_data(void);
    void delete_constant_tables(void);
    c_rasterizer_constant_table_definition * get_constant_table_modifiable(e_platform platform);
    void optimize_for_platform(e_platform platform);
    unsigned long const get_gprs(void) const;
    bool shader_exists(e_platform platform) const;
};

struct s_compiled_shader_reference
{
    unsigned char start_index;
    unsigned char count;
};

struct s_rasterizer_vertex_shader_entry_point
{
    s_tag_block vertex_types;

    s_compiled_shader_reference const * get_shader_reference(e_vertex_type vertex_type) const;
};

class c_rasterizer_compiled_vertex_shader
{
public:
    union
    {
        c_rasterizer_compiled_shader m_shader;
    unsigned char m_data[0x54];
    };
    union
    {
        D3DVertexShader * m_d3d_shader;
    long m_runtime_shader;
    };

    static bool postprocess(long tag_index, void * data, bool for_editor);
    static void on_delete(void * data);
    D3DVertexShader * get_d3d_shader(void) const;
    void fixup_shader_for_cache_file(void);
    void teardown_shader_for_cache_file(void);
};

class c_rasterizer_compiled_pixel_shader
{
public:
    union
    {
        c_rasterizer_compiled_shader m_shader;
    unsigned char m_data[0x54];
    };
    union
    {
        D3DPixelShader * m_d3d_shader;
    long m_runtime_shader;
    };

    static bool postprocess(long tag_index, void * data, bool for_editor);
    static void on_delete(void * data);
    D3DPixelShader * get_d3d_shader(void) const;
    void fixup_shader_for_cache_file(void);
    void teardown_shader_for_cache_file(void);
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

    static c_rasterizer_vertex_shader * get_modifiable(long tag_index);
    static void fixup_for_cache_file(long tag_index);
    static void teardown_for_cache_file(long tag_index);

    c_rasterizer_compiled_vertex_shader const * get_compiled_shader(e_vertex_type vertex_type, e_entry_point entry_point, long pass_index) const;
    s_rasterizer_vertex_shader_entry_point const * get_entry_point(long entry_point_index) const;
    c_rasterizer_compiled_vertex_shader const * get_compiled_shader(long compiled_shader_index) const;
    D3DVertexShader * get_d3d_shader(e_vertex_type vertex_type, e_entry_point entry_point, long pass_index) const;
    long get_shader_pass_count(e_entry_point entry_point, e_vertex_type vertex_type) const;
    void clear_memory(void);
    void postprocess(e_entry_point entry_point, long pass_index, e_vertex_type vertex_type);
    void set_compiled_shader(e_vertex_type vertex_type, e_entry_point entry_point, e_platform platform, unsigned long * bytecode, unsigned long size, long pass_index, unsigned long gprs);
    void optimize_for_cache_file(e_platform platform);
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

    static c_rasterizer_pixel_shader * get_modifiable(long tag_index);
    static void fixup_for_cache_file(long tag_index);
    static void teardown_for_cache_file(long tag_index);

    c_rasterizer_compiled_pixel_shader const * get_compiled_shader(e_entry_point entry_point, long pass_index) const;
    s_compiled_shader_reference const * get_entry_point(long entry_point_index) const;
    c_rasterizer_compiled_pixel_shader const * get_compiled_shader(long compiled_shader_index) const;
    D3DPixelShader * get_d3d_shader(e_entry_point entry_point, long pass_index) const;
    void clear_memory(void);
    void postprocess(e_entry_point entry_point, long pass_index);
    void set_compiled_shader(e_entry_point entry_point, e_platform platform, unsigned long * bytecode, unsigned long size, long pass_index, unsigned long gprs, bool requires_constant_table);
    void optimize_for_cache_file(e_platform platform);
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

    void optimize_for_cache_file(e_platform platform);
};

class c_rasterizer_hlsl_include_file
{
public:
    s_tag_data m_include_data;

    static c_rasterizer_hlsl_include_file const * get(long tag_index);
};

class c_global_cache_file_pixel_shaders
{
public:
    long m_shader_count;
    long m_cached_shader_count;
    long m_total_memory_size;
    long m_cached_memory_size;
    s_tag_block m_compiled_shaders;

    static void fixup_for_cache_file(long tag_index);
    static void teardown_for_cache_file(long tag_index);
    static c_global_cache_file_pixel_shaders * get_modifiable(long tag_index);
    c_rasterizer_compiled_pixel_shader * get_compiled_shader(long index) const;
    long compiled_shader_count(void);
};

struct s_global_render_method_pixel_shader
{
    s_tag_block entry_points;
    unsigned long version;
    s_tag_block compiled_shaders;

    void optimize_for_cache_file(e_platform platform);
};

class c_cache_file_global_tag_registry;

class c_rasterizer_vertex_shader_tag_vtable
{
public:
    static void optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag);
};

class c_rasterizer_pixel_shader_tag_vtable
{
public:
    static void optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag);
};

class c_global_render_method_vertex_shader_tag_vtable
{
public:
    static void optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag);
};

class c_global_render_method_pixel_shader_tag_vtable
{
public:
    static void optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag);
};

/* ---------- prototypes */

extern void fixup_vertex_shader_for_cache_file(c_rasterizer_compiled_vertex_shader * compiled_vertex_shader);
extern void fixup_pixel_shader_for_cache_file(c_rasterizer_compiled_pixel_shader * compiled_pixel_shader);
extern void teardown_vertex_shader_for_cache_file(c_rasterizer_compiled_vertex_shader * compiled_vertex_shader);
extern void teardown_pixel_shader_for_cache_file(c_rasterizer_compiled_pixel_shader * compiled_pixel_shader);
extern void global_render_method_vertex_shader_fixup_for_cache_file(long tag_index);
extern void global_render_method_pixel_shader_fixup_for_cache_file(long tag_index);
extern void global_render_method_vertex_shader_teardown_for_cache_file(long tag_index);
extern void global_render_method_pixel_shader_teardown_for_cache_file(long tag_index);



/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_SHADER_DEFINITIONS_H__

