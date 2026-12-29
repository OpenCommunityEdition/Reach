#ifndef __COMMON_GPU_H__
#define __COMMON_GPU_H__
#pragma once

/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>
#include <xboxmath.h>

#include "core/corelib/cseries/cseries_asserts.h"
#include "core/corelib/cseries/cseries_events.h"
#include "core/corelib/cseries/cseries_macros.h"
#include "omaha/cseries/runtime_platform.h"
#include "omaha/cseries/cseries.h"
#include "omaha/math/real_math.h"
#include "omaha/rasterizer/rasterizer_constant_table.h"
#include "omaha/rasterizer/rasterizer_geometry.h"
#include "omaha/rasterizer/rasterizer_resource_definitions.h"
#include "omaha/rasterizer/rasterizer_shaders.h"
#include "omaha/rasterizer/rasterizer_surfaces.h"
#include "omaha/rasterizer/rasterizer_vertex_definitions.h"
#include "omaha/tag_files/string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\gpu_particle\\common_gpu.h"

/* ---------- constants */

enum e_gpu_address_state
{
    _state_gpu_address = 0,
    _state_max,
};

enum e_explicit_shader;
enum e_transfer_vector_vertex_types;

/* ---------- definitions */

class c_rasterizer_vertex_shader
{
public:
    static c_rasterizer_vertex_shader const * get(long index);
};

class c_rasterizer_pixel_shader
{
public:
    static c_rasterizer_pixel_shader const * get(long index);
};

class c_render_method_definition
{
public:
    static c_render_method_definition const * get(long tag_index);
    s_tag_reference const * get_shared_vertex_shader_reference(void) const;
};

class c_rasterizer_compiled_vertex_shader;
extern void * tag_block_get_element_with_size(s_tag_block const * block, long index, long element_size);

struct s_vertex_entry_point
{
    s_tag_block category_dependency;
    long m_compiled_shader_index;
};

struct s_game_globals;
extern s_game_globals * scenario_get_game_globals(void);
extern void * tag_get(unsigned long group_tag, long tag_index);

class c_rasterizer_globals
{
public:
    enum e_explicit_shader
    {
        _shader_contrail_spawn = 43,
        _shader_contrail_update = 44,
        _shader_particle_spawn = 45,
        _shader_particle_update = 46,
    };

    s_tag_reference const * get_explicit_vertex_shader_ref(long shader_index) const;
};

class c_rasterizer_stream_constant
{
public:
    GPU_MEMEXPORT_STREAM_CONSTANT const * get_d3d_stream(void) const;
    void set_d3d_stream(void * address, unsigned long size_in_bytes, GPUSURFACESWAP swap, GPUSURFACENUMBER number, GPUCOLORFORMAT format, GPUENDIAN128 endian);

private:
    GPU_MEMEXPORT_STREAM_CONSTANT m_d3d_stream;
};

struct s_gpu_constant_table_base
{
    static long const x_root_handle;

    struct s_constant
    {
        c_rasterizer_constant_definition m_definition;
        bool m_in_place;
    };

    s_gpu_constant_table_base(s_constant * constants, unsigned long constant_count);
    void own_constants(void) const;
    void disown_constants(void) const;
    void set_struct(s_constant const * constant, void const * data) const;

    template<typename t_struct>
    void set_struct(unsigned long index, t_struct const * value) const;

    template<typename t_struct>
    void set_struct_partial(unsigned long index, unsigned long count, t_struct const * value) const;

    c_rasterizer_constant_table_definition const * m_table;
    s_constant * m_constants;
    unsigned long m_constant_count;
    bool m_any_in_place;
};

template<typename t_constant_list>
struct s_gpu_constant_table : public s_gpu_constant_table_base
{
    s_gpu_constant_table(void);
    void initialize(c_rasterizer_constant_table_definition const * table);

    template<typename t_struct>
    void set_struct(typename t_constant_list::e_index index, t_struct const * value) const;

    template<typename t_struct>
    void set_struct_partial(typename t_constant_list::e_index index, unsigned long count, t_struct const * value) const;

    s_constant m_constants_storage[t_constant_list::k_count];
};

struct s_gpu_empty_constant_list
{
    enum e_index
    {
        k_count = 1,
    };

    static bool const x_in_place[k_count];
    static long const x_names[k_count];
};

template<typename t_constant_list>
struct s_gpu_shader
{
    s_gpu_shader(c_rasterizer_globals::e_explicit_shader shader);
    void initialize(c_rasterizer_constant_table_definition const * table);
    void dispose(void);
    s_gpu_constant_table<t_constant_list> const * get_constant_table(void) const;

    c_rasterizer_globals::e_explicit_shader m_explicit_shader;
    s_tag_reference const * m_shader;
    s_gpu_constant_table<t_constant_list> m_constant_table;
};

template<typename t_constant_list>
struct s_gpu_vertex_shader : public s_gpu_shader<t_constant_list>
{
    s_gpu_vertex_shader(c_rasterizer_globals::e_explicit_shader shader, e_vertex_type vertex_type);
    void initialize(void);
    bool set_shader(void);
    void unset_shader(void);
    s_gpu_constant_table<t_constant_list> const * get_constant_table(void) const;

private:
    c_rasterizer_constant_table_definition const * initialize_constant_table(void);

public:
    e_vertex_type m_vertex_type;
};

template<typename t_constant_list>
struct s_gpu_pixel_shader : public s_gpu_shader<t_constant_list>
{
    s_gpu_pixel_shader(c_rasterizer_globals::e_explicit_shader shader);
    void initialize(void);
    bool set_shader(void);
    void unset_shader(void);
    s_gpu_constant_table<t_constant_list> const * get_constant_table(void) const;

private:
    c_rasterizer_constant_table_definition const * initialize_constant_table(void);
};

template<typename t_vertex_constant_list, typename t_pixel_constant_list>
struct s_gpu_shader_pair
{
    s_gpu_shader_pair(c_rasterizer_globals::e_explicit_shader shader, e_vertex_type vertex_type);
    void initialize(void);
    void dispose(void);
    void set_shader_pair(void);
    void unset_shader_pair(void);

    s_gpu_vertex_shader<t_vertex_constant_list> m_vertex_shader;
    s_gpu_pixel_shader<t_pixel_constant_list> m_pixel_shader;
};

template<typename t_constant_list>
struct s_gpu_global_shader
{
    s_gpu_global_shader(void);
    void initialize(c_rasterizer_constant_table_definition const * table);
    bool is_initialized(void) const;
    void dispose(void);
    s_gpu_constant_table<t_constant_list> const * get_constant_table(void) const;

    s_tag_reference const * m_shader_ref;
    s_gpu_constant_table<t_constant_list> m_constant_table;
};

template<typename t_constant_list>
struct s_gpu_global_vertex_shader : public s_gpu_global_shader<t_constant_list>
{
    s_gpu_global_vertex_shader(e_vertex_type vertex_type);
    void initialize(s_tag_reference const * shader_ref);
    s_gpu_constant_table<t_constant_list> const * get_constant_table(void) const;

private:
    c_rasterizer_constant_table_definition const * initialize_constant_table(void);

public:
    e_vertex_type m_vertex_type;
};

struct s_gpu_buffer_base
{
    enum
    {
        x_alignment_bits = 7,
        x_alignment = 128,
    };

    s_gpu_buffer_base(e_vertex_buffer_declaration declaration, unsigned long width, unsigned long height);
    void create(void);
    void create_in_place(void * bits);
    void write_lock(void);
    void unlock(void);
    bool locked(void) const;
    void * get_bits(void);
    unsigned long get_buffer_size(void) const;
    unsigned long get_buffer_alignment_bits(void) const;

    c_rasterizer_vertex_buffer m_buffer;
    D3DVertexBuffer m_d3d_buffer;
    void * m_bits;
    e_vertex_buffer_declaration m_declaration;
    unsigned long m_width;
    unsigned long m_height;
    bool m_locked;
};

template<e_vertex_buffer_declaration k_declaration, unsigned long k_width, unsigned long k_height>
struct s_gpu_buffer : public s_gpu_buffer_base
{
    s_gpu_buffer(void);
};

struct __declspec(align(16)) s_gpu_storage_interface
{
    s_gpu_storage_interface(e_rasterizer_vertex_attribute const & decl_usage, unsigned long const & decl_usage_index);
    virtual void initialize_layout(unsigned long stride, unsigned long offset) = 0;
    virtual void initialize_data_buffers(void) = 0;
    virtual unsigned int get_size(void) const = 0;
    virtual long get_vertex_format(void) const = 0;
    virtual long get_d3d_type(void) const = 0;
    virtual void fill(unsigned short row, __vector4 const & value) = 0;
    virtual void fill(__vector4 const & value) = 0;

    unsigned char m_reserved_04[0x2C];
    e_rasterizer_vertex_attribute const m_decl_usage;
    unsigned long const m_decl_usage_index;
    s_gpu_buffer_base * m_gpu_buffer;
    c_rasterizer_stream_constant m_stream;
    unsigned long m_stride;
    unsigned long m_offset;
};

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
struct s_gpu_storage : public s_gpu_storage_interface
{
    static unsigned int const x_sizeof_t_type = sizeof(t_type);

    s_gpu_storage(e_rasterizer_vertex_attribute const & decl_usage, unsigned long const & decl_usage_index);
    virtual void initialize_layout(unsigned long stride, unsigned long offset);
    virtual void initialize_data_buffers(void);
    virtual unsigned int get_size(void) const;
    virtual long get_vertex_format(void) const;
    virtual long get_d3d_type(void) const;
    virtual void fill(unsigned short row, __vector4 const & value);
    virtual void fill(__vector4 const & value);

    static t_type pack(__vector4 const & value);
    void set_value(unsigned long x, unsigned long y, t_type const & packed_value);
    void set_value(unsigned long x, unsigned long y, __vector4 const & value);
};

template<e_vertex_buffer_declaration k_declaration, typename t_states>
struct s_gpu_layout
{
    static unsigned long const t_num_states = static_cast<unsigned long>(t_states::_state_max);

    struct s_memexport_entry
    {
        c_rasterizer_stream_constant m_stream;
        vector2d m_stride_offset;
        float m_padding[2];
    };

    struct s_memexport_set
    {
        s_memexport_entry m_entries[t_num_states];
    };

    s_gpu_layout(void);
    void initialize(e_vertex_type vertex_type, s_gpu_buffer_base * overall_storage);
    void initialize_data_buffers(s_gpu_buffer_base * overall_storage);

    template<typename t_constant_list>
    void set_memexport(s_gpu_constant_table<t_constant_list> const * constant_table);

    s_gpu_storage_interface * const (&m_generic_storage)[t_num_states];
    s_gpu_storage_interface * _m_generic_storage[t_num_states];
    __declspec(align(16)) s_memexport_set m_memexport_set;
};

struct s_gpu_address_layout : public s_gpu_layout<_vertex_buffer_declaration_address2d, e_gpu_address_state>
{
    s_gpu_address_layout(void);

    s_gpu_storage<unsigned long, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(25), static_cast<GPUSURFACENUMBER>(2), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_short_vector2d, 2892377, -1> m_address_storage;
};

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
struct s_queued_gpu_buffer
{
    typedef s_gpu_buffer<k_declaration, k_width, 1> s_gpu_state_buffer;
    typedef s_gpu_buffer<_vertex_buffer_declaration_address2d, k_width, 1> s_gpu_address_buffer;

    static long const x_gpu_max;

    s_queued_gpu_buffer(void);
    void initialize_layout(e_vertex_type vertex_type);
    void initialize_data_buffers(void);
    void reset(void);
    void lock_gpu_buffers(void);
    void unlock_gpu_buffers(void);
    bool gpu_buffer_locked(void) const;

    t_layout m_state_layout;
    s_gpu_address_layout m_address_layout;
    s_gpu_state_buffer m_state_buffer;
    s_gpu_address_buffer m_address_buffer;
    long m_gpu_count;
};

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
struct s_queued_gpu_buffer_system
{
    typedef s_queued_gpu_buffer<k_declaration, t_layout, k_width> s_single_buffer;

    enum e_status
    {
        _status_spawning = 0,
        _status_queueing,
        _status_max,
    };

    s_queued_gpu_buffer_system(void);
    void initialize_layout(e_vertex_type vertex_type);
    void initialize_data_buffers(void);
    void swap(void);
    void reset_active(void);
    t_layout * get_active_state_layout(e_status status);
    s_gpu_address_layout * get_active_address_layout(e_status status);
    s_gpu_buffer_base const * get_active_state_buffer(e_status status);
    s_gpu_buffer_base const * get_active_address_buffer(e_status status);
    long get_active_count(e_status status);
    long increment_active_count(e_status status);
    void lock_active_buffer(e_status status);
    void unlock_active_buffer(e_status status);
    bool active_buffer_locked(e_status status);

private:
    s_single_buffer * get_active_buffer(e_status status);
    s_single_buffer const * set_active_buffer(e_status status, s_single_buffer * buffer);

    s_single_buffer m_buffers[2];
    s_single_buffer * m_active_buffer[2];
};

/* ---------- prototypes */

/* ---------- globals */

extern vector4d const & const g_hidden_from_compiler;

/* ---------- public code */

inline s_gpu_constant_table_base::s_gpu_constant_table_base(s_constant * constants, unsigned long constant_count) :
    m_constants(constants),
    m_constant_count(constant_count),
    m_any_in_place(false)
{
}

inline void s_gpu_constant_table_base::own_constants(void) const
{
    if (m_any_in_place)
    {
        for (unsigned long i = 0; i < m_constant_count; ++i)
        {
            if (m_constants[i].m_in_place)
            {
                c_rasterizer_constant_definition const * def = &m_constants[i].m_definition;
                if (m_table->m_shader_type == c_rasterizer_constant_table_definition::_shader_vertex)
                {
                    c_rasterizer::get_device()->GpuOwnVertexShaderConstantF(def->get_register_start(), def->get_register_count());
                }
                else
                {
                    c_rasterizer::get_device()->GpuOwnPixelShaderConstantF(def->get_register_start(), def->get_register_count());
                }
            }
        }
    }
}

inline void s_gpu_constant_table_base::disown_constants(void) const
{
    if (m_any_in_place)
    {
        for (unsigned long i = 0; i < m_constant_count; ++i)
        {
            if (m_constants[i].m_in_place)
            {
                c_rasterizer_constant_definition const * def = &m_constants[i].m_definition;
                if (m_table->m_shader_type == c_rasterizer_constant_table_definition::_shader_vertex)
                {
                    c_rasterizer::get_device()->GpuDisownVertexShaderConstantF(def->get_register_start(), def->get_register_count());
                }
                else
                {
                    c_rasterizer::get_device()->GpuDisownPixelShaderConstantF(def->get_register_start(), def->get_register_count());
                }
            }
        }
    }
}

inline void s_gpu_constant_table_base::set_struct(s_constant const * constant, void const * data) const
{
    if (constant->m_definition.m_register_count != 0)
    {
        if (constant->m_in_place)
        {
            vector4d * constant_address = NULL;
            c_rasterizer_shaders::begin_vertex_shader_constant(constant->m_definition.get_register_start(), constant->m_definition.get_register_count(), &constant_address);
            memcpy(constant_address, data, constant->m_definition.get_register_count() * sizeof(vector4d));
            c_rasterizer_shaders::end_vertex_shader_constant();
        }
        else
        {
            c_rasterizer_shaders::set_vertex_shader_constant(constant->m_definition.get_register_start(), constant->m_definition.get_register_count(), static_cast<vector4d const *>(data));
        }
    }
}

template<typename t_struct>
void s_gpu_constant_table_base::set_struct(unsigned long index, t_struct const * value) const
{
#line 157
    vassert_tag_debug_untracked_jul_11_2011(157, index >= 0 && index <= m_constant_count, "index>= 0 && index<= m_constant_count");
    s_constant const * constant = &m_constants[index];
#line 163
    vassert_tag_debug_untracked_jul_11_2011(163, constant->m_definition.get_register_count() * sizeof(vector4d) <= sizeof(t_struct), "Code/shader mismatch --- make sure you have compatible executables and tags!");
    set_struct(constant, value);
}

template<typename t_struct>
void s_gpu_constant_table_base::set_struct_partial(unsigned long index, unsigned long count, t_struct const * value) const
{
    vassert_tag_debug_untracked_jul_11_2011(173, index >= 0 && index <= m_constant_count, "index>= 0 && index<= m_constant_count");
    s_constant restricted = m_constants[index];
    restricted.m_definition.restrict(static_cast<long>(count));
    set_struct(&restricted, value);
}

template<typename t_constant_list>
s_gpu_constant_table<t_constant_list>::s_gpu_constant_table(void) :
    s_gpu_constant_table_base(m_constants_storage, t_constant_list::k_count)
{
}

template<typename t_constant_list>
void s_gpu_constant_table<t_constant_list>::initialize(c_rasterizer_constant_table_definition const * table)
{
    m_table = table;
    assert_tag_debug_untracked_jul_11_2011(109, true);
    for (unsigned long constant_index = 0; constant_index < t_constant_list::k_count; ++constant_index)
    {
        long found_index = m_table->try_get_constant_by_name(t_constant_list::x_names[constant_index]);
        if (found_index != NONE)
        {
            m_constants_storage[constant_index].m_definition = *m_table->get_constant_definition(found_index);
        }
        else
        {
            generate_event(_event_warning, "effects:gpu: Couldn't retrieve shader constant %s.", string_id_get_string_const(t_constant_list::x_names[constant_index]));
        }
        m_constants_storage[constant_index].m_in_place = t_constant_list::x_in_place[constant_index];
        m_any_in_place = m_any_in_place || m_constants_storage[constant_index].m_in_place;
    }
}

template<typename t_constant_list>
template<typename t_struct>
void s_gpu_constant_table<t_constant_list>::set_struct(typename t_constant_list::e_index index, t_struct const * value) const
{
    s_gpu_constant_table_base::set_struct<t_struct>(static_cast<unsigned long>(index), value);
}

template<typename t_constant_list>
template<typename t_struct>
void s_gpu_constant_table<t_constant_list>::set_struct_partial(typename t_constant_list::e_index index, unsigned long count, t_struct const * value) const
{
    s_gpu_constant_table_base::set_struct_partial<t_struct>(static_cast<unsigned long>(index), count, value);
}

template<typename t_constant_list>
s_gpu_shader<t_constant_list>::s_gpu_shader(c_rasterizer_globals::e_explicit_shader shader) :
    m_explicit_shader(shader)
{
}

template<typename t_constant_list>
void s_gpu_shader<t_constant_list>::initialize(c_rasterizer_constant_table_definition const * table)
{
    m_constant_table.initialize(table);
}

template<typename t_constant_list>
void s_gpu_shader<t_constant_list>::dispose(void)
{
    m_shader = NULL;
}

template<typename t_constant_list>
s_gpu_constant_table<t_constant_list> const * s_gpu_shader<t_constant_list>::get_constant_table(void) const
{
    return &m_constant_table;
}

template<typename t_constant_list>
s_gpu_vertex_shader<t_constant_list>::s_gpu_vertex_shader(c_rasterizer_globals::e_explicit_shader shader, e_vertex_type vertex_type) :
    s_gpu_shader<t_constant_list>(shader),
    m_vertex_type(vertex_type)
{
}

template<typename t_constant_list>
c_rasterizer_constant_table_definition const * s_gpu_vertex_shader<t_constant_list>::initialize_constant_table(void)
{
    return c_rasterizer_shaders::get_shader_constant_table(
        c_rasterizer_vertex_shader::get(this->m_shader->index),
        c_rasterizer::get_runtime_platform(),
        m_vertex_type,
        _entry_point_default,
        0);
}

template<typename t_constant_list>
void s_gpu_vertex_shader<t_constant_list>::initialize(void)
{
    s_game_globals * game_globals = scenario_get_game_globals();
    c_rasterizer_globals const * rasterizer_globals = (*reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_globals) + 0x5C4) != NONE) ? static_cast<c_rasterizer_globals const *>(tag_get('rasg', *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_globals) + 0x5C4))) : NULL;
    this->m_shader = rasterizer_globals->get_explicit_vertex_shader_ref(this->m_explicit_shader);
    s_gpu_shader<t_constant_list>::initialize(initialize_constant_table());
}

template<typename t_constant_list>
bool s_gpu_vertex_shader<t_constant_list>::set_shader(void)
{
    this->m_constant_table.own_constants();
    return c_rasterizer_shaders::set_vertex_shader(
        c_rasterizer_vertex_shader::get(this->m_shader->index),
        m_vertex_type,
        static_cast<e_transfer_vector_vertex_types>(0),
        _entry_point_default);
}

template<typename t_constant_list>
void s_gpu_vertex_shader<t_constant_list>::unset_shader(void)
{
    this->m_constant_table.disown_constants();
}

template<typename t_constant_list>
s_gpu_constant_table<t_constant_list> const * s_gpu_vertex_shader<t_constant_list>::get_constant_table(void) const
{
    return &this->m_constant_table;
}

template<typename t_constant_list>
s_gpu_pixel_shader<t_constant_list>::s_gpu_pixel_shader(c_rasterizer_globals::e_explicit_shader shader) :
    s_gpu_shader<t_constant_list>(shader)
{
}

template<typename t_constant_list>
c_rasterizer_constant_table_definition const * s_gpu_pixel_shader<t_constant_list>::initialize_constant_table(void)
{
    return NULL;
}

template<typename t_constant_list>
void s_gpu_pixel_shader<t_constant_list>::initialize(void)
{
    s_game_globals * game_globals = scenario_get_game_globals();
    long * rasterizer_globals_ref = reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_globals) + 0x5C4);
    c_rasterizer_globals const * rasterizer_globals = (*rasterizer_globals_ref != NONE) ? static_cast<c_rasterizer_globals const *>(tag_get('rasg', *rasterizer_globals_ref)) : NULL;
    this->m_shader = rasterizer_globals->get_explicit_vertex_shader_ref(this->m_explicit_shader);
    s_gpu_shader<t_constant_list>::initialize(initialize_constant_table());
}

template<typename t_constant_list>
bool s_gpu_pixel_shader<t_constant_list>::set_shader(void)
{
    this->m_constant_table.own_constants();
    return c_rasterizer_shaders::set_pixel_shader(
        c_rasterizer_pixel_shader::get(this->m_shader->index),
        _entry_point_default);
}

template<typename t_constant_list>
void s_gpu_pixel_shader<t_constant_list>::unset_shader(void)
{
    this->m_constant_table.disown_constants();
}

template<typename t_vertex_constant_list, typename t_pixel_constant_list>
s_gpu_shader_pair<t_vertex_constant_list, t_pixel_constant_list>::s_gpu_shader_pair(c_rasterizer_globals::e_explicit_shader shader, e_vertex_type vertex_type) :
    m_vertex_shader(shader, vertex_type),
    m_pixel_shader(shader)
{
}

template<typename t_vertex_constant_list, typename t_pixel_constant_list>
void s_gpu_shader_pair<t_vertex_constant_list, t_pixel_constant_list>::initialize(void)
{
    m_vertex_shader.initialize();
    m_pixel_shader.initialize();
}

template<typename t_vertex_constant_list, typename t_pixel_constant_list>
void s_gpu_shader_pair<t_vertex_constant_list, t_pixel_constant_list>::dispose(void)
{
    m_vertex_shader.dispose();
    m_pixel_shader.dispose();
}

template<typename t_vertex_constant_list, typename t_pixel_constant_list>
void s_gpu_shader_pair<t_vertex_constant_list, t_pixel_constant_list>::set_shader_pair(void)
{
    m_vertex_shader.set_shader();
    m_pixel_shader.set_shader();
}

template<typename t_vertex_constant_list, typename t_pixel_constant_list>
void s_gpu_shader_pair<t_vertex_constant_list, t_pixel_constant_list>::unset_shader_pair(void)
{
    m_vertex_shader.unset_shader();
    m_pixel_shader.unset_shader();
}

template<typename t_constant_list>
s_gpu_global_shader<t_constant_list>::s_gpu_global_shader(void) :
    m_shader_ref(NULL)
{
}

template<typename t_constant_list>
void s_gpu_global_shader<t_constant_list>::initialize(c_rasterizer_constant_table_definition const * table)
{
    m_constant_table.initialize(table);
}

template<typename t_constant_list>
bool s_gpu_global_shader<t_constant_list>::is_initialized(void) const
{
    return m_shader_ref != NULL;
}

template<typename t_constant_list>
void s_gpu_global_shader<t_constant_list>::dispose(void)
{
    m_shader_ref = NULL;
}

template<typename t_constant_list>
s_gpu_constant_table<t_constant_list> const * s_gpu_global_shader<t_constant_list>::get_constant_table(void) const
{
    return &m_constant_table;
}

template<typename t_constant_list>
s_gpu_global_vertex_shader<t_constant_list>::s_gpu_global_vertex_shader(e_vertex_type vertex_type) :
    m_vertex_type(vertex_type)
{
}

template<typename t_constant_list>
c_rasterizer_constant_table_definition const * s_gpu_global_vertex_shader<t_constant_list>::initialize_constant_table(void)
{
    c_rasterizer_compiled_vertex_shader const * compiled_shader;
    s_tag_block const * vertex_type_entry;
    s_vertex_entry_point const * vertex_entry_point;
    c_render_method_definition const * method_def;
    {
        s_tag_block const * glvs;
        method_def = c_render_method_definition::get(this->m_shader_ref->index);
        glvs = static_cast<s_tag_block const *>(tag_get('glvs', method_def->get_shared_vertex_shader_reference()->index));
        vertex_type_entry = static_cast<s_tag_block const *>(tag_block_get_element_with_size(glvs, m_vertex_type, 12));
        vertex_entry_point = static_cast<s_vertex_entry_point const *>(tag_block_get_element_with_size(vertex_type_entry, 0, 16));
        long use_compiled_shader_index = NONE;
        if (vertex_entry_point->category_dependency.count != 0)
        {
            long * compiled_shader_index;
            s_tag_block const * category_dependency;
            vassert_tag_debug_untracked_jul_11_2011(461, vertex_entry_point->category_dependency.count == 1, "vertex_entry_point->category_dependency.count==1");
            category_dependency = static_cast<s_tag_block const *>(tag_block_get_element_with_size(&vertex_entry_point->category_dependency, 0, 16));
            long compiled_shader_index_index = 0;
            compiled_shader_index = static_cast<long *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(category_dependency) + 4), compiled_shader_index_index, 4));
            use_compiled_shader_index = *compiled_shader_index;
        }
        else if (vertex_entry_point->m_compiled_shader_index != NONE)
        {
            use_compiled_shader_index = vertex_entry_point->m_compiled_shader_index;
        }
        vassert_tag_debug_untracked_jul_11_2011(473, use_compiled_shader_index != NONE, "use_compiled_shader_index!=NONE");
        compiled_shader = static_cast<c_rasterizer_compiled_vertex_shader const *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(glvs) + 16), use_compiled_shader_index, 88));
        return c_rasterizer_shaders::get_shader_constant_table(compiled_shader, c_rasterizer::get_runtime_platform());
    }
}

template<typename t_constant_list>
void s_gpu_global_vertex_shader<t_constant_list>::initialize(s_tag_reference const * shader_ref)
{
    this->m_shader_ref = shader_ref;
    s_gpu_global_shader<t_constant_list>::initialize(initialize_constant_table());
}

template<typename t_constant_list>
s_gpu_constant_table<t_constant_list> const * s_gpu_global_vertex_shader<t_constant_list>::get_constant_table(void) const
{
    return &this->m_constant_table;
}

inline s_gpu_buffer_base::s_gpu_buffer_base(e_vertex_buffer_declaration declaration, unsigned long width, unsigned long height) :
    m_declaration(declaration),
    m_width(width),
    m_height(height)
{
}

inline void s_gpu_buffer_base::create(void)
{
    bool success = m_buffer.create(m_declaration, static_cast<long>(m_width * m_height));
    m_bits = m_buffer.write_lock();
    m_buffer.unlock();
    if ((reinterpret_cast<unsigned long>(m_bits) & (x_alignment - 1)) != 0)
    {
        generate_event(_event_critical, "effects:gpu: GPU buffer not sufficiently aligned for memexport!");
    }
    assert_tag_debug_untracked_jul_11_2011(525, success);
}

inline void s_gpu_buffer_base::create_in_place(void * bits)
{
    m_bits = bits;
    bool success = m_buffer.create_in_place(m_declaration, static_cast<long>(m_width * m_height), &m_d3d_buffer, m_bits);
    if ((reinterpret_cast<unsigned long>(m_bits) & (x_alignment - 1)) != 0)
    {
        generate_event(_event_critical, "effects:gpu: GPU buffer not sufficiently aligned for memexport!");
    }
    assert_tag_debug_untracked_jul_11_2011(539, success);
}

inline void s_gpu_buffer_base::write_lock(void)
{
    if (!m_locked)
    {
        if (m_buffer.get_d3d_buffer()->IsBusy())
        {
            generate_event(_event_error, "effects:gpu: Locking busy GPU buffer!");
        }
        m_locked = true;
        void * bits = m_buffer.write_lock();
        assert_tag_debug_untracked_jul_11_2011(551, m_bits == bits);
    }
}

inline void s_gpu_buffer_base::unlock(void)
{
    if (m_locked)
    {
        m_locked = false;
        assert_tag_debug_untracked_jul_11_2011(563, m_buffer.unlock());
    }
}

inline bool s_gpu_buffer_base::locked(void) const
{
    return m_locked;
}

inline void * s_gpu_buffer_base::get_bits(void)
{
    if (!m_locked)
    {
        generate_event(_event_critical, "effects:gpu: Writing to GPU buffer without a lock.");
    }
    return m_bits;
}

inline unsigned long s_gpu_buffer_base::get_buffer_size(void) const
{
    return m_width * m_height * rasterizer_vertex_get_stride_from_declaration(m_declaration);
}

inline unsigned long s_gpu_buffer_base::get_buffer_alignment_bits(void) const
{
    return x_alignment_bits;
}

template<e_vertex_buffer_declaration k_declaration, unsigned long k_width, unsigned long k_height>
s_gpu_buffer<k_declaration, k_width, k_height>::s_gpu_buffer(void) :
    s_gpu_buffer_base(k_declaration, k_width, k_height)
{
}

inline s_gpu_storage_interface::s_gpu_storage_interface(e_rasterizer_vertex_attribute const & decl_usage, unsigned long const & decl_usage_index) :
    m_decl_usage(decl_usage),
    m_decl_usage_index(decl_usage_index)
{
}

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::s_gpu_storage(
    e_rasterizer_vertex_attribute const & decl_usage,
    unsigned long const & decl_usage_index) :
    s_gpu_storage_interface(decl_usage, decl_usage_index)
{
}

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
void s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::initialize_layout(
    unsigned long stride,
    unsigned long offset)
{
    m_stride = stride / x_sizeof_t_type;
    vassert_tag_debug_untracked_jul_11_2011(709, m_stride * x_sizeof_t_type == stride, "Invalid stride in gpu storage!");
    m_offset = offset / x_sizeof_t_type;
    vassert_tag_debug_untracked_jul_11_2011(711, m_offset * x_sizeof_t_type == offset, "Invalid offset in gpu storage!");
}

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
void s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::initialize_data_buffers(void)
{
    c_rasterizer_shaders::set_stream(
        &m_stream,
        &m_gpu_buffer->m_buffer,
        m_gpu_buffer->m_width * m_gpu_buffer->m_height * m_stride,
        k_surface_swap,
        k_surface_number,
        k_color_format,
        k_endian);
}

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
unsigned int s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::get_size(void) const
{
    return x_sizeof_t_type;
}

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
long s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::get_vertex_format(void) const
{
    return k_vertex_format;
}

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
long s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::get_d3d_type(void) const
{
    return k_d3d_decl_type;
}

template<typename t_type, GPUSURFACESWAP k_surface_swap, GPUCOLORFORMAT k_color_format, GPUSURFACENUMBER k_surface_number, GPUENDIAN128 k_endian, e_rasterizer_vertex_format k_vertex_format, unsigned long k_d3d_decl_type, long k_pack_format>
void s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::set_value(
    unsigned long x,
    unsigned long y,
    t_type const & packed_value)
{
    long index = static_cast<long>(m_stride * (y * m_gpu_buffer->m_width + x) + m_offset);
    void * bits = m_gpu_buffer->get_bits();
    static_cast<t_type *>(bits)[index] = packed_value;
}

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
void s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::set_value(
    unsigned long x,
    unsigned long y,
    __vector4 const & value)
{
    t_type packed_value = pack(value);
    set_value(x, y, packed_value);
}

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
void s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::fill(
    __vector4 const & value)
{
    t_type packed_value = pack(value);
    {
        long count = static_cast<long>(m_gpu_buffer->m_width * m_gpu_buffer->m_height);
        m_gpu_buffer->write_lock();
        void * bits = m_gpu_buffer->get_bits();
        for (long i = 0; i < count; ++i)
        {
            long index = static_cast<long>(m_stride * i + m_offset);
            static_cast<t_type *>(bits)[index] = packed_value;
        }
        m_gpu_buffer->unlock();
    }
}

template<
    typename t_type,
    GPUSURFACESWAP k_surface_swap,
    GPUCOLORFORMAT k_color_format,
    GPUSURFACENUMBER k_surface_number,
    GPUENDIAN128 k_endian,
    e_rasterizer_vertex_format k_vertex_format,
    unsigned long k_d3d_decl_type,
    long k_pack_format>
void s_gpu_storage<t_type, k_surface_swap, k_color_format, k_surface_number, k_endian, k_vertex_format, k_d3d_decl_type, k_pack_format>::fill(
    unsigned short row,
    __vector4 const & value)
{
    t_type packed_value = pack(value);
    {
        long count = static_cast<long>(m_gpu_buffer->m_width);
        m_gpu_buffer->write_lock();
        void * bits = m_gpu_buffer->get_bits();
        for (long i = 0; i < count; ++i)
        {
            long index = static_cast<long>(m_stride * (row * m_gpu_buffer->m_width + i) + m_offset);
            static_cast<t_type *>(bits)[index] = packed_value;
        }
        m_gpu_buffer->unlock();
    }
}

template<>
inline vector4d s_gpu_storage<vector4d, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(38), static_cast<GPUSURFACENUMBER>(7), static_cast<GPUENDIAN128>(2), _rasterizer_vertex_format_real_vector4d, 1713062, -1>::pack(__vector4 const & value)
{
    return *reinterpret_cast<vector4d const *>(&value);
}

template<>
inline unsigned __int64 s_gpu_storage<unsigned __int64, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(32), static_cast<GPUSURFACENUMBER>(7), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_real16_vector4d, 1712992, 5>::pack(__vector4 const & value)
{
    __vector4 temp = value;
    __vector4 packed = __vpkd3d(temp, temp, VPACK_FLOAT16_4, VPACK_64LO, 2);
    return *reinterpret_cast<unsigned __int64 const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(25), static_cast<GPUSURFACENUMBER>(2), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_short_vector2d, 2892377, -1>::pack(__vector4 const & value)
{
    __vector4 fixed = __vcfpuxws(value, 0);
    __vector4 packed = __vpkuwus(fixed, fixed);
    return *reinterpret_cast<unsigned long const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(31), static_cast<GPUSURFACENUMBER>(7), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_real16_vector2d, 2892639, 3>::pack(__vector4 const & value)
{
    __vector4 temp = value;
    __vector4 packed = __vpkd3d(temp, temp, VPACK_FLOAT16_2, VPACK_64LO, 3);
    return *reinterpret_cast<unsigned long const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, static_cast<GPUSURFACESWAP>(1), static_cast<GPUCOLORFORMAT>(6), static_cast<GPUSURFACENUMBER>(0), static_cast<GPUENDIAN128>(2), _rasterizer_vertex_format_byte_argb_color, 1583238, 0>::pack(__vector4 const & value)
{
    __vector4 scale = { 255.0f, 255.0f, 255.0f, 255.0f };
    __vector4 bias = { 3.0f, 3.0f, 3.0f, 3.0f };
    __vector4 temp = __vmaddfp(value, scale, bias);
    __vector4 packed = __vpkd3d(temp, temp, VPACK_D3DCOLOR, VPACK_32, 3);
    return *reinterpret_cast<unsigned long const *>(&packed);
}

template<>
inline unsigned __int64 s_gpu_storage<unsigned __int64, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(26), static_cast<GPUSURFACENUMBER>(0), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_short_vector4d_normalized, 1712218, -1>::pack(__vector4 const & value)
{
    __vector4 v = __vcfpuxws(value, 16);
    __vector4 packed = __vpkuwus(v, v);
    return *reinterpret_cast<unsigned __int64 const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(25), static_cast<GPUSURFACENUMBER>(0), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_short_vector2d_normalized, 2891865, -1>::pack(__vector4 const & value)
{
    __vector4 v = __vcfpuxws(value, 16);
    __vector4 packed = __vpkuwus(v, v);
    return *reinterpret_cast<unsigned long const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(7), static_cast<GPUSURFACENUMBER>(1), static_cast<GPUENDIAN128>(2), _rasterizer_vertex_format_2_10_10_10_normalized, 2761095, 2>::pack(__vector4 const & value)
{
    static __vector4 const bias = { 3.0f, 3.0f, 3.0f, 3.0f };
    static __vector4 const scale = { 511.0f / 4194304.0f, 511.0f / 4194304.0f, 511.0f / 4194304.0f, 1.0f / 4194304.0f };
    __vector4 temp = __vmaddfp(value, scale, bias);
    temp = __vpkd3d(temp, temp, VPACK_NORMPACKED32, VPACK_32, 3);
    return *reinterpret_cast<unsigned long const *>(&temp);
}

template<e_vertex_buffer_declaration k_declaration, typename t_states>
s_gpu_layout<k_declaration, t_states>::s_gpu_layout(void) :
    m_generic_storage(_m_generic_storage)
{
}

template<e_vertex_buffer_declaration k_declaration, typename t_states>
void s_gpu_layout<k_declaration, t_states>::initialize(e_vertex_type vertex_type, s_gpu_buffer_base * overall_storage)
{
    struct s_padding
    {
        unsigned long m_start_offset;
        unsigned long m_size;
        e_rasterizer_vertex_format m_rasterizer_vertex_format;
        unsigned long m_d3d_decl_type;
        e_rasterizer_vertex_attribute m_decl_usage;
        unsigned long m_decl_usage_index;
    };

    unsigned long max_size = 0;
    unsigned long stride = 0;

    for (unsigned long state = 0; state < t_num_states; ++state)
    {
        s_gpu_storage_interface const * storage = m_generic_storage[state];
        stride += storage->get_size();
        max_size = MAX(max_size, storage->get_size());
    }
    stride = ((stride + max_size - 1) / max_size) * max_size;

    unsigned long offset = 0;
    for (unsigned long state = 0; state < t_num_states; ++state)
    {
        s_gpu_storage_interface * storage = m_generic_storage[state];
        storage->m_gpu_buffer = overall_storage;
        storage->initialize_layout(stride, offset);
        offset += storage->get_size();
        vassert_tag_debug_untracked_jul_11_2011(1155, offset <= stride, "Gpu storage overrun!");
        s_memexport_entry * export_entry = &m_memexport_set.m_entries[state];
        vector2d stride_offset = { static_cast<float>(storage->m_stride), static_cast<float>(storage->m_offset) };
        export_entry->m_stride_offset = stride_offset;
    }

    s_padding padding;
    padding.m_start_offset = offset;
    padding.m_size = stride - offset;
    switch (padding.m_size)
    {
    case 12:
        padding.m_rasterizer_vertex_format = _rasterizer_vertex_format_real_vector3d;
        padding.m_d3d_decl_type = D3DDECLTYPE_FLOAT3;
        break;
    case 8:
        padding.m_rasterizer_vertex_format = _rasterizer_vertex_format_real_vector2d;
        padding.m_d3d_decl_type = D3DDECLTYPE_FLOAT2;
        break;
    case 4:
        padding.m_rasterizer_vertex_format = _rasterizer_vertex_format_real;
        padding.m_d3d_decl_type = D3DDECLTYPE_FLOAT1;
        break;
    case 0:
        padding.m_rasterizer_vertex_format = k_number_of_rasterizer_vertex_formats;
        padding.m_d3d_decl_type = D3DDECLTYPE_UNUSED;
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1197, false, "unreachable");
        break;
    }
    padding.m_decl_usage = _rasterizer_vertex_attribute_position;
    padding.m_decl_usage_index = 15;

    rasterizer_vertex_declaration * vertex_decl = const_cast<rasterizer_vertex_declaration *>(rasterizer_vertex_get_declaration(k_declaration));
    vertex_decl->type = static_cast<unsigned char>(k_declaration);

    for (unsigned long state = 0; state < t_num_states; ++state)
    {
        vassert_tag_debug_untracked_jul_11_2011(1210, static_cast<long>(state) < 12 + 1, "state< 12+1");
        s_gpu_storage_interface const * storage = m_generic_storage[state];
        rasterizer_vertex_register_mapping * register_mapping = rasterizer_vertex_declaration_get_mapping_modifiable(k_declaration, state, get_runtime_platform_type());
        reinterpret_cast<signed char &>(register_mapping->attribute) = static_cast<signed char>(storage->m_decl_usage);
        reinterpret_cast<signed char &>(register_mapping->format) = static_cast<signed char>(storage->get_vertex_format());
        reinterpret_cast<signed char &>(register_mapping->usage) = static_cast<signed char>(g_rasterizer_to_d3d_vertex_usage_mapping[storage->m_decl_usage]);
        register_mapping->usage_index = static_cast<unsigned char>(storage->m_decl_usage_index);
    }

    {
        long post_state = static_cast<long>(t_num_states);
        if (padding.m_size > 0)
        {
            vassert_tag_debug_untracked_jul_11_2011(1223, post_state < 12 + 1, "post_state< 12+1");
            rasterizer_vertex_register_mapping * mapping = rasterizer_vertex_declaration_get_mapping_modifiable(k_declaration, post_state, get_runtime_platform_type());
            reinterpret_cast<signed char &>(mapping->attribute) = static_cast<signed char>(padding.m_decl_usage);
            reinterpret_cast<signed char &>(mapping->format) = static_cast<signed char>(padding.m_rasterizer_vertex_format);
            reinterpret_cast<signed char &>(mapping->usage) = static_cast<signed char>(g_rasterizer_to_d3d_vertex_usage_mapping[padding.m_decl_usage]);
            mapping->usage_index = static_cast<unsigned char>(padding.m_decl_usage_index);
            ++post_state;
        }
        vassert_tag_debug_untracked_jul_11_2011(1232, post_state < 12 + 1, "post_state< 12+1");
        rasterizer_vertex_register_mapping * terminator = rasterizer_vertex_declaration_get_mapping_modifiable(k_declaration, post_state, get_runtime_platform_type());
        reinterpret_cast<signed char &>(terminator->attribute) = static_cast<signed char>(_rasterizer_vertex_attribute_terminator);
    }

    static D3DVERTEXELEMENT9 const x_terminator_element = D3DDECL_END();
    D3DVERTEXELEMENT9 * vertex_elems = c_vertex_declaration_table::base_vertex_decls[vertex_type];
    while (memcmp(vertex_elems, &x_terminator_element, sizeof(D3DVERTEXELEMENT9)) != 0)
    {
        ++vertex_elems;
    }
    long max_remaining_length = 64 - static_cast<long>(vertex_elems - c_vertex_declaration_table::base_vertex_decls[vertex_type]);
    unsigned long stream_id = c_rasterizer_shaders::get_stream_from_declaration(k_declaration);
    bool already_setup = (max_remaining_length < 64 && vertex_elems[-1].Stream >= static_cast<long>(stream_id));
    if (!already_setup)
    {
        for (unsigned long state = 0; state < t_num_states; ++state)
        {
            vassert_tag_debug_untracked_jul_11_2011(1256, static_cast<long>(state) < max_remaining_length, "state< max_remaining_length");
            s_gpu_storage_interface * storage = m_generic_storage[state];
            D3DVERTEXELEMENT9 * vertex_element = &vertex_elems[state];
            vertex_element->Stream = static_cast<WORD>(stream_id);
            vertex_element->Offset = static_cast<WORD>(storage->m_offset * storage->get_size());
            vertex_element->Type = static_cast<DWORD>(storage->get_d3d_type());
            vertex_element->Method = 0;
            vertex_element->Usage = static_cast<BYTE>(g_rasterizer_to_d3d_vertex_usage_mapping[storage->m_decl_usage]);
            vertex_element->UsageIndex = static_cast<BYTE>(storage->m_decl_usage_index);
        }
        {
            long post_state = static_cast<long>(t_num_states);
            if (padding.m_size > 0)
            {
                vassert_tag_debug_untracked_jul_11_2011(1270, post_state < max_remaining_length, "post_state< max_remaining_length");
                D3DVERTEXELEMENT9 * element = &vertex_elems[post_state];
                element->Stream = static_cast<WORD>(stream_id);
                element->Offset = static_cast<WORD>(padding.m_start_offset);
                element->Type = static_cast<DWORD>(padding.m_d3d_decl_type);
                element->Method = 0;
                element->Usage = static_cast<BYTE>(g_rasterizer_to_d3d_vertex_usage_mapping[padding.m_decl_usage]);
                element->UsageIndex = static_cast<BYTE>(padding.m_decl_usage_index);
                ++post_state;
            }
            vassert_tag_debug_untracked_jul_11_2011(1280, post_state < max_remaining_length, "post_state< max_remaining_length");
            D3DVERTEXELEMENT9 * terminator_element = &vertex_elems[post_state];
            *terminator_element = x_terminator_element;
        }
    }
}

template<e_vertex_buffer_declaration k_declaration, typename t_states>
void s_gpu_layout<k_declaration, t_states>::initialize_data_buffers(s_gpu_buffer_base * overall_storage)
{
    (void)overall_storage;
    for (unsigned long state = 0; state < t_num_states; ++state)
    {
        s_memexport_entry * entry;
        {
            s_gpu_storage_interface * storage = m_generic_storage[state];
            storage->initialize_data_buffers();
            entry = &m_memexport_set.m_entries[state];
            entry->m_stream = storage->m_stream;
        }
    }
}

template<e_vertex_buffer_declaration k_declaration, typename t_states>
template<typename t_constant_list>
void s_gpu_layout<k_declaration, t_states>::set_memexport(s_gpu_constant_table<t_constant_list> const * constant_table)
{
    constant_table->set_struct(static_cast<typename t_constant_list::e_index>(0), &m_memexport_set);
}

inline s_gpu_address_layout::s_gpu_address_layout(void) :
    m_address_storage(_rasterizer_vertex_attribute_texcoord, 1)
{
    _m_generic_storage[_state_gpu_address] = &m_address_storage;
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
s_queued_gpu_buffer<k_declaration, t_layout, k_width>::s_queued_gpu_buffer(void)
{
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer<k_declaration, t_layout, k_width>::initialize_layout(e_vertex_type vertex_type)
{
    m_state_layout.initialize(vertex_type, &m_state_buffer);
    m_address_layout.initialize(vertex_type, &m_address_buffer);
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer<k_declaration, t_layout, k_width>::initialize_data_buffers(void)
{
    m_state_buffer.create();
    m_address_buffer.create();
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer<k_declaration, t_layout, k_width>::reset(void)
{
    if (m_gpu_count >= k_width)
    {
        generate_event(_event_error, "effects:gpu: Too many gpu instances spawned in a single frame (%d >= %d); skipped remainder!", m_gpu_count, k_width);
    }
    m_gpu_count = 0;
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer<k_declaration, t_layout, k_width>::lock_gpu_buffers(void)
{
    m_state_buffer.write_lock();
    m_address_buffer.write_lock();
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer<k_declaration, t_layout, k_width>::unlock_gpu_buffers(void)
{
    m_state_buffer.unlock();
    m_address_buffer.unlock();
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
bool s_queued_gpu_buffer<k_declaration, t_layout, k_width>::gpu_buffer_locked(void) const
{
    return m_state_buffer.locked() || m_address_buffer.locked();
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::s_queued_gpu_buffer_system(void)
{
    m_active_buffer[_status_spawning] = &m_buffers[0];
    m_active_buffer[_status_queueing] = &m_buffers[1];
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::initialize_layout(e_vertex_type vertex_type)
{
    for (long buffer_index = 0; buffer_index < 2; ++buffer_index)
    {
        m_buffers[buffer_index].initialize_layout(vertex_type);
    }
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::initialize_data_buffers(void)
{
    for (long buffer_index = 0; buffer_index < 2; ++buffer_index)
    {
        m_buffers[buffer_index].initialize_data_buffers();
    }
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::swap(void)
{
    long index = static_cast<long>(get_active_buffer(_status_queueing) - m_buffers);
    set_active_buffer(_status_spawning, &m_buffers[index]);
    index = index + 1;
    index = index % 2;
    set_active_buffer(_status_queueing, &m_buffers[index]);
    get_active_buffer(_status_queueing)->reset();
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::reset_active(void)
{
    get_active_buffer(_status_spawning)->reset();
    get_active_buffer(_status_queueing)->reset();
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
t_layout * s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::get_active_state_layout(e_status status)
{
    return &get_active_buffer(status)->m_state_layout;
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
s_gpu_address_layout * s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::get_active_address_layout(e_status status)
{
    return &get_active_buffer(status)->m_address_layout;
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
s_gpu_buffer_base const * s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::get_active_state_buffer(e_status status)
{
    return &get_active_buffer(status)->m_state_buffer;
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
s_gpu_buffer_base const * s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::get_active_address_buffer(e_status status)
{
    return &get_active_buffer(status)->m_address_buffer;
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
long s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::get_active_count(e_status status)
{
    return get_active_buffer(status)->m_gpu_count;
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
long s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::increment_active_count(e_status status)
{
    return ++get_active_buffer(status)->m_gpu_count;
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::lock_active_buffer(e_status status)
{
    get_active_buffer(status)->lock_gpu_buffers();
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
void s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::unlock_active_buffer(e_status status)
{
    get_active_buffer(status)->unlock_gpu_buffers();
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
bool s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::active_buffer_locked(e_status status)
{
    return get_active_buffer(status)->gpu_buffer_locked();
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
s_queued_gpu_buffer<k_declaration, t_layout, k_width> * s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::get_active_buffer(e_status status)
{
    return m_active_buffer[status];
}

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
s_queued_gpu_buffer<k_declaration, t_layout, k_width> const * s_queued_gpu_buffer_system<k_declaration, t_layout, k_width>::set_active_buffer(e_status status, s_queued_gpu_buffer<k_declaration, t_layout, k_width> * buffer)
{
    m_active_buffer[status] = buffer;
    return buffer;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __COMMON_GPU_H__

