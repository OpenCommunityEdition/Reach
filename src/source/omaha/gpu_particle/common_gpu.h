#ifndef __COMMON_GPU_H__
#define __COMMON_GPU_H__
#pragma once

/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>
#include <xboxmath.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\runtime_platform.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_constant_table.h"
#include "omaha\rasterizer\rasterizer_geometry.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\rasterizer\rasterizer_shader_definitions.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_stream_constant.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_vertex_definitions.h"
#include "omaha\render_methods\render_method_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\gpu_particle\\common_gpu.h"

/* ---------- constants */

enum e_gpu_address_state
{
    _state_gpu_address = 0,
    _state_max,
};

/* ---------- definitions */

struct s_gpu_constant_table_base
{
    static long const x_root_handle;

    struct s_constant
    {
        c_rasterizer_constant_definition m_definition;
        bool m_in_place;
    };

    s_gpu_constant_table_base(s_constant * constants, unsigned long constant_count)
        : m_constants(constants)
        , m_constant_count(constant_count)
        , m_any_in_place(false)
    {
    }

    void own_constants(void) const
    {
        if (m_any_in_place && g_own_shader_constants)
        {
            for (unsigned long index = 0; index < m_constant_count; ++index)
            {
                if (m_constants[index].m_in_place)
                {
                    m_table->own_constants(&m_constants[index].m_definition);
                }
            }
        }
    }

    void disown_constants(void) const
    {
        if (m_any_in_place && g_own_shader_constants)
        {
            for (unsigned long index = 0; index < m_constant_count; ++index)
            {
                if (m_constants[index].m_in_place)
                {
                    m_table->disown_constants(&m_constants[index].m_definition);
                }
            }
        }
    }

    void set_struct(s_constant const * constant, void const * data) const
    {
        if (constant->m_definition.get_register_count() != 0)
        {
            if (constant->m_in_place && g_own_shader_constants)
            {
                m_table->set_constants_direct(&constant->m_definition, data);
            }
            else
            {
                m_table->set_constants(&constant->m_definition, data);
            }
        }
    }

    template<typename t_struct>
    void set_struct(unsigned long index, t_struct const * data) const
    {
        assert_tag_debug_untracked_jul_11_2011(157, index>= 0 && index<= m_constant_count);
        s_constant const * constant = &m_constants[index];
        vassert_tag_debug_untracked_jul_11_2011(163, constant->m_definition.get_register_count() * sizeof(vector4d) <= sizeof(t_struct), "Code/shader mismatch --- make sure you have compatible executables and tags!");
        set_struct(constant, data);
    }

    template<typename t_element>
    void set_struct_partial(unsigned long index, unsigned long count, t_element const * data) const
    {
        assert_tag_debug_untracked_jul_11_2011(173, index>= 0 && index<= m_constant_count);
        s_constant constant = m_constants[index];
        constant.m_definition.restrict(static_cast<long>(count * (sizeof(t_element) / sizeof(vector4d))));
        set_struct(&constant, data);
    }

    c_rasterizer_constant_table_definition const * m_table;
    s_constant * m_constants;
    unsigned long m_constant_count;
    bool m_any_in_place;
};

struct s_gpu_empty_constant_list
{
    enum e_index
    {
        k_count = 0,
    };

    static bool const x_in_place[1];
    static long const x_names[1];
};

template<typename t_constant_list>
struct s_gpu_constant_table : public s_gpu_constant_table_base
{
    s_gpu_constant_table(void)
        : s_gpu_constant_table_base(m_constant_array, sizeof(m_constant_array) / sizeof(m_constant_array[0]))
    {
    }

    void initialize(c_rasterizer_constant_table_definition const * table)
    {
        m_table = table;
        assert_tag_debug_untracked_jul_11_2011(216, sizeof(t_constant_list::x_names) / sizeof(t_constant_list::x_names[0]) == sizeof(t_constant_list::x_in_place) / sizeof(t_constant_list::x_in_place[0]));
        for (unsigned long index = 0; index < t_constant_list::k_count; ++index)
        {
            long constant_index = m_table->try_get_constant_by_name(t_constant_list::x_names[index]);
            if (constant_index != NONE)
            {
                m_constant_array[index].m_definition = *m_table->get_constant_definition(constant_index);
            }
            else
            {
                generate_event(_event_warning, "effects:gpu: Couldn't retrieve shader constant %s.", string_id_get_string_const(t_constant_list::x_names[index]));
            }
            m_constant_array[index].m_in_place = t_constant_list::x_in_place[index];
            m_any_in_place = m_any_in_place || m_constant_array[index].m_in_place;
        }
    }

    template<typename t_struct>
    void set_struct(typename t_constant_list::e_index index, t_struct const * data) const
    {
        s_gpu_constant_table_base::set_struct<t_struct>(static_cast<unsigned long>(index), data);
    }

    template<typename t_element>
    void set_struct_partial(typename t_constant_list::e_index index, unsigned long count, t_element const * data) const
    {
        s_gpu_constant_table_base::set_struct_partial<t_element>(static_cast<unsigned long>(index), count, data);
    }

    s_constant m_constant_array[(t_constant_list::k_count > 0) ? t_constant_list::k_count : 1];
};

template<typename t_constant_list>
struct s_gpu_shader
{
    s_gpu_shader(c_rasterizer_globals::e_explicit_shader shader)
        : m_shader_enum(shader)
    {
    }

    void initialize(c_rasterizer_constant_table_definition const * table)
    {
        m_constant_table.initialize(table);
    }

    void dispose(void)
    {
        m_shader_ref = NULL;
    }

    s_gpu_constant_table<t_constant_list> const * get_constant_table(void) const
    {
        return &m_constant_table;
    }

    c_rasterizer_globals::e_explicit_shader m_shader_enum;
    s_tag_reference const * m_shader_ref;
    s_gpu_constant_table<t_constant_list> m_constant_table;
};

template<typename t_constant_list>
struct s_gpu_vertex_shader : public s_gpu_shader<t_constant_list>
{
    s_gpu_vertex_shader(c_rasterizer_globals::e_explicit_shader shader, e_vertex_type vertex_type)
        : s_gpu_shader<t_constant_list>(shader)
        , m_vertex_type(vertex_type)
    {
    }

    void initialize(void)
    {
        s_game_globals * game_globals = scenario_get_game_globals();
        c_rasterizer_globals const * rasterizer_globals = (game_globals->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals const *>(tag_get('rasg', game_globals->rasterizer_globals.index))
            : NULL;
        m_shader_ref = rasterizer_globals->get_explicit_vertex_shader_ref(m_shader_enum);
        s_gpu_shader<t_constant_list>::initialize(initialize_constant_table());
    }

    bool set_shader(void)
    {
        m_constant_table.own_constants();
        return c_rasterizer_shaders::set_vertex_shader(c_rasterizer_vertex_shader::get(m_shader_ref->index), m_vertex_type, _transfer_vertex_none, _entry_point_default);
    }

    void unset_shader(void)
    {
        m_constant_table.disown_constants();
    }

    s_gpu_constant_table<t_constant_list> const * get_constant_table(void) const
    {
        return &m_constant_table;
    }

private:
    c_rasterizer_constant_table_definition const * initialize_constant_table(void)
    {
        return c_rasterizer_shaders::get_shader_constant_table(
            c_rasterizer_vertex_shader::get(m_shader_ref->index),
            c_rasterizer::get_runtime_platform(),
            m_vertex_type,
            _entry_point_default,
            0);
    }

public:
    e_vertex_type m_vertex_type;
};

template<typename t_constant_list>
struct s_gpu_pixel_shader : public s_gpu_shader<t_constant_list>
{
    s_gpu_pixel_shader(c_rasterizer_globals::e_explicit_shader shader)
        : s_gpu_shader<t_constant_list>(shader)
    {
    }

    void initialize(void)
    {
        s_game_globals * game_globals = scenario_get_game_globals();
        c_rasterizer_globals const * rasterizer_globals = (game_globals->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals const *>(tag_get('rasg', game_globals->rasterizer_globals.index))
            : NULL;
        m_shader_ref = rasterizer_globals->get_explicit_pixel_shader_ref(m_shader_enum);
        s_gpu_shader<t_constant_list>::initialize(initialize_constant_table());
    }

    bool set_shader(void)
    {
        m_constant_table.own_constants();
        return c_rasterizer_shaders::set_pixel_shader(c_rasterizer_pixel_shader::get(m_shader_ref->index), _entry_point_default);
    }

    void unset_shader(void)
    {
        m_constant_table.disown_constants();
    }

private:
    c_rasterizer_constant_table_definition const * initialize_constant_table(void)
    {
        return c_rasterizer_shaders::get_shader_constant_table(
            c_rasterizer_pixel_shader::get(m_shader_ref->index),
            c_rasterizer::get_runtime_platform(),
            _entry_point_default,
            0);
    }
};

template<typename t_vertex_constant_list, typename t_pixel_constant_list>
struct s_gpu_shader_pair
{
    s_gpu_shader_pair(c_rasterizer_globals::e_explicit_shader shader, e_vertex_type vertex_type)
        : m_vertex_shader(shader, vertex_type)
        , m_pixel_shader(shader)
    {
    }

    void initialize(void)
    {
        m_vertex_shader.initialize();
        m_pixel_shader.initialize();
    }

    void dispose(void)
    {
        m_vertex_shader.dispose();
        m_pixel_shader.dispose();
    }

    void set_shader_pair(void)
    {
        m_vertex_shader.set_shader();
        m_pixel_shader.set_shader();
    }

    void unset_shader_pair(void)
    {
        m_vertex_shader.unset_shader();
        m_pixel_shader.unset_shader();
    }

    s_gpu_vertex_shader<t_vertex_constant_list> m_vertex_shader;
    s_gpu_pixel_shader<t_pixel_constant_list> m_pixel_shader;
};

template<typename t_constant_list>
struct s_gpu_global_shader
{
    s_gpu_global_shader(void)
        : m_shader_ref(NULL)
    {
    }

    void initialize(c_rasterizer_constant_table_definition const * table)
    {
        m_constant_table.initialize(table);
    }

    bool is_initialized(void) const
    {
        return m_shader_ref != NULL;
    }

    void dispose(void)
    {
        m_shader_ref = NULL;
    }

    s_gpu_constant_table<t_constant_list> const * get_constant_table(void) const
    {
        return &m_constant_table;
    }

    s_tag_reference const * m_shader_ref;
    s_gpu_constant_table<t_constant_list> m_constant_table;
};

template<typename t_constant_list>
struct s_gpu_global_vertex_shader : public s_gpu_global_shader<t_constant_list>
{
    s_gpu_global_vertex_shader(e_vertex_type vertex_type)
        : m_vertex_type(vertex_type)
    {
    }

    void initialize(s_tag_reference const * shader_ref)
    {
        m_shader_ref = shader_ref;
        s_gpu_global_shader<t_constant_list>::initialize(initialize_constant_table());
    }

    s_gpu_constant_table<t_constant_list> const * get_constant_table(void) const
    {
        return &m_constant_table;
    }

private:
    c_rasterizer_constant_table_definition const * initialize_constant_table(void)
    {
        c_rasterizer_compiled_vertex_shader const * compiled_shader;
        s_global_vertex_shader_vertex_type const * vertex_type_entry;
        s_global_shader_entry_point_dependency const * vertex_entry_point;
        c_render_method_definition const * method_def;
        {
            s_global_render_method_vertex_shader const * shared_vs;
            method_def = c_render_method_definition::get(m_shader_ref->index);
            shared_vs = static_cast<s_global_render_method_vertex_shader const *>(tag_get('glvs', method_def->get_shared_vertex_shader_reference()->index));
            vertex_type_entry = static_cast<s_global_vertex_shader_vertex_type const *>(tag_block_get_element_with_size(&shared_vs->vertex_types, m_vertex_type, sizeof(s_global_vertex_shader_vertex_type)));
            vertex_entry_point = static_cast<s_global_shader_entry_point_dependency const *>(tag_block_get_element_with_size(&vertex_type_entry->entry_point_dependency, 0, sizeof(s_global_shader_entry_point_dependency)));
            long use_compiled_shader_index = NONE;
            if (vertex_entry_point->category_dependency.count != 0)
            {
                s_category_option_dependency const * option_dep;
                s_global_shader_category_dependency const * category_dep;
                assert_tag_debug_untracked_jul_11_2011(461, vertex_entry_point->category_dependency.count==1);
                category_dep = static_cast<s_global_shader_category_dependency const *>(tag_block_get_element_with_size(&vertex_entry_point->category_dependency, 0, sizeof(s_global_shader_category_dependency)));
                long option_index = 0;
                option_dep = static_cast<s_category_option_dependency const *>(tag_block_get_element_with_size(&category_dep->option_dependency, option_index, sizeof(s_category_option_dependency)));
                use_compiled_shader_index = option_dep->compiled_shader_index;
            }
            else
            {
                if (vertex_entry_point->default_compiled_shader_index != NONE)
                {
                    use_compiled_shader_index = vertex_entry_point->default_compiled_shader_index;
                }
            }
            assert_tag_debug_untracked_jul_11_2011(473, use_compiled_shader_index!=NONE);
            compiled_shader = static_cast<c_rasterizer_compiled_vertex_shader const *>(tag_block_get_element_with_size(&shared_vs->compiled_shaders, use_compiled_shader_index, sizeof(c_rasterizer_compiled_vertex_shader)));
            return c_rasterizer_shaders::get_shader_constant_table(compiled_shader, c_rasterizer::get_runtime_platform());
        }
    }

public:
    e_vertex_type m_vertex_type;
};

struct s_gpu_buffer_base
{
    s_gpu_buffer_base(e_vertex_buffer_declaration declaration, unsigned long width, unsigned long height)
        : m_declaration(declaration)
        , m_width(width)
        , m_height(height)
    {
    }

    enum
    {
        x_alignment_bits = 7,
        x_alignment = 128,
    };

    void create(void)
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

    void create_in_place(void * bits)
    {
        m_bits = bits;
        bool success = m_buffer.create_in_place(m_declaration, m_width * m_height, &m_d3d_buffer, m_bits);
        if ((reinterpret_cast<unsigned long>(m_bits) & 0x7F) != 0)
        {
            generate_event(_event_critical, "effects:gpu: GPU buffer not sufficiently aligned for memexport!");
        }
        assert_tag_debug_untracked_jul_11_2011(539, success);
    }

    void write_lock(void)
    {
        if (!m_locked)
        {
            if (m_buffer.get_d3d_buffer()->IsBusy())
            {
                generate_event(_event_error, "effects:gpu: Stalling render thread on gpu buffer write.");
            }
            m_locked = true;
            assert_tag_debug_untracked_jul_11_2011(551, m_bits== m_buffer.write_lock());
        }
    }

    void unlock(void)
    {
        if (m_locked)
        {
            m_locked = false;
            assert_tag_debug_untracked_jul_11_2011(563, m_buffer.unlock());
        }
    }

    bool locked(void) const
    {
        return m_locked;
    }

    void * get_bits(void)
    {
        if (!m_locked)
        {
            generate_event(_event_critical, "effects:gpu: Writing to GPU buffer without a lock.");
        }
        return m_bits;
    }

    unsigned long get_buffer_size(void) const
    {
        return m_width * m_height * rasterizer_vertex_get_stride_from_declaration(m_declaration);
    }

    unsigned long get_buffer_alignment_bits(void) const
    {
        return x_alignment_bits;
    }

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
    s_gpu_buffer(void)
        : s_gpu_buffer_base(k_declaration, k_width, k_height)
    {
    }
};

struct s_gpu_storage_interface
{
    s_gpu_storage_interface(e_rasterizer_vertex_attribute const & decl_usage, unsigned long const & decl_usage_index)
        : m_decl_usage(decl_usage)
        , m_decl_usage_index(decl_usage_index)
    {
    }

    virtual void initialize_layout(unsigned long stride, unsigned long offset) = 0;
    virtual void initialize_data_buffers(void) = 0;
    virtual unsigned int get_size(void) const = 0;
    virtual long get_vertex_format(void) const = 0;
    virtual long get_d3d_type(void) const = 0;
    virtual void fill(unsigned short row, __vector4 const & value) = 0;
    virtual void fill(__vector4 const & value) = 0;

    unsigned char m_reserved_04[0x2C];
    e_rasterizer_vertex_attribute m_decl_usage;
    unsigned long m_decl_usage_index;
    s_gpu_buffer_base * m_gpu_buffer;
    c_rasterizer_stream_constant m_stream_constant;
    unsigned long m_stride;
    unsigned long m_offset;
    unsigned char m_reserved_54[0x0C];
};

template<typename t_type, long k_swap, long k_color_format, long k_surface_number, long k_endian, long k_vertex_format, long k_d3d_type, long k_pack_format>
struct s_gpu_storage : public s_gpu_storage_interface
{
    static unsigned int const x_sizeof_t_type = sizeof(t_type);

    s_gpu_storage(e_rasterizer_vertex_attribute const & decl_usage, unsigned long const & decl_usage_index)
        : s_gpu_storage_interface(decl_usage, decl_usage_index)
    {
    }

    virtual void initialize_layout(unsigned long stride, unsigned long offset)
    {
        m_stride = stride / sizeof(t_type);
        vassert_tag_debug_untracked_jul_11_2011(709, m_stride * sizeof(t_type) == stride, "Invalid stride in gpu storage!");
        m_offset = offset / sizeof(t_type);
        vassert_tag_debug_untracked_jul_11_2011(711, m_offset * sizeof(t_type) == offset, "Invalid offset in gpu storage!");
    }

    virtual void initialize_data_buffers(void)
    {
        c_rasterizer_shaders::set_stream(
            &m_stream_constant,
            &m_gpu_buffer->m_buffer,
            m_gpu_buffer->m_width * m_gpu_buffer->m_height * m_stride,
            static_cast<GPUSURFACESWAP>(k_swap),
            static_cast<GPUSURFACENUMBER>(k_surface_number),
            static_cast<GPUCOLORFORMAT>(k_color_format),
            static_cast<GPUENDIAN128>(k_endian));
    }

    virtual unsigned int get_size(void) const
    {
        return sizeof(t_type);
    }

    virtual long get_vertex_format(void) const
    {
        return k_vertex_format;
    }

    virtual long get_d3d_type(void) const
    {
        return k_d3d_type;
    }

    static t_type pack(__vector4 const & value);

    void set_value(unsigned long x, unsigned long y, t_type const & packed_value)
    {
        long index = static_cast<long>(m_stride * (y * m_gpu_buffer->m_width + x) + m_offset);
        void * bits = m_gpu_buffer->get_bits();
        static_cast<t_type *>(bits)[index] = packed_value;
    }

    void set_value(unsigned long x, unsigned long y, __vector4 const & value)
    {
        t_type packed_value = pack(value);
        set_value(x, y, packed_value);
    }

    virtual void fill(__vector4 const & value)
    {
        t_type packed = pack(value);
        {
            long count = static_cast<long>(m_gpu_buffer->m_width * m_gpu_buffer->m_height);
            m_gpu_buffer->write_lock();
            {
                t_type * bits = static_cast<t_type *>(m_gpu_buffer->get_bits());
                for (long i = 0; i < count; ++i)
                {
                    long index = static_cast<long>(m_stride * i + m_offset);
                    bits[index] = packed;
                }
            }
            m_gpu_buffer->unlock();
        }
    }

    virtual void fill(unsigned short row, __vector4 const & value)
    {
        t_type packed = pack(value);
        {
            long width = static_cast<long>(m_gpu_buffer->m_width);
            m_gpu_buffer->write_lock();
            {
                t_type * bits = static_cast<t_type *>(m_gpu_buffer->get_bits());
                for (long x = 0; x < width; ++x)
                {
                    long index = static_cast<long>(m_stride * (row * m_gpu_buffer->m_width + x) + m_offset);
                    bits[index] = packed;
                }
            }
            m_gpu_buffer->unlock();
        }
    }
};

template<>
inline vector4d s_gpu_storage<vector4d, 0, 38, 7, 2, 3, D3DDECLTYPE_FLOAT4, -1>::pack(__vector4 const & value)
{
    return *reinterpret_cast<vector4d const *>(&value);
}

template<>
inline unsigned __int64 s_gpu_storage<unsigned __int64, 0, 32, 7, 1, 16, D3DDECLTYPE_FLOAT16_4, 5>::pack(__vector4 const & value)
{
    __vector4 packed = value;
    packed = __vpkd3d(packed, packed, VPACK_FLOAT16_4, VPACK_64LO, 2);
    return *reinterpret_cast<unsigned __int64 const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, 0, 25, 2, 1, _rasterizer_vertex_format_short_vector2d, 2892377, -1>::pack(__vector4 const & value)
{
    __vector4 fixed = __vcfpuxws(value, 0);
    __vector4 packed = __vpkuwus(fixed, fixed);
    return *reinterpret_cast<unsigned long const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, 0, 31, 7, 1, _rasterizer_vertex_format_real16_vector2d, 2892639, 3>::pack(__vector4 const & value)
{
    __vector4 temp = value;
    __vector4 packed = __vpkd3d(temp, temp, VPACK_FLOAT16_2, VPACK_64LO, 3);
    return *reinterpret_cast<unsigned long const *>(&packed);
}

template<>
inline unsigned __int64 s_gpu_storage<unsigned __int64, 0, 26, 0, 1, 10, D3DDECLTYPE_USHORT4N, -1>::pack(__vector4 const & value)
{
    __vector4 fixed = __vcfpuxws(value, 16);
    __vector4 packed = __vpkuwus(fixed, fixed);
    return *reinterpret_cast<unsigned __int64 const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, 0, 25, 0, 1, _rasterizer_vertex_format_short_vector2d_normalized, 2891865, -1>::pack(__vector4 const & value)
{
    __vector4 v = __vcfpuxws(value, 16);
    __vector4 packed = __vpkuwus(v, v);
    return *reinterpret_cast<unsigned long const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, 1, 6, 0, 2, 6, D3DDECLTYPE_D3DCOLOR, 0>::pack(__vector4 const & value)
{
    static __vector4 const k_scale = { 255.0f / 4194304.0f, 255.0f / 4194304.0f, 255.0f / 4194304.0f, 255.0f / 4194304.0f };
    static __vector4 const k_offset = { 3.0f, 3.0f, 3.0f, 3.0f };
    __vector4 packed = __vmaddfp(value, k_scale, k_offset);
    packed = __vpkd3d(packed, packed, VPACK_D3DCOLOR, VPACK_32, 3);
    return *reinterpret_cast<unsigned long const *>(&packed);
}

template<>
inline unsigned long s_gpu_storage<unsigned long, 0, 7, 1, 2, _rasterizer_vertex_format_2_10_10_10_normalized, 2761095, 2>::pack(__vector4 const & value)
{
    static __vector4 const bias = { 3.0f, 3.0f, 3.0f, 3.0f };
    static __vector4 const scale = { 511.0f / 4194304.0f, 511.0f / 4194304.0f, 511.0f / 4194304.0f, 1.0f / 4194304.0f };
    __vector4 temp = __vmaddfp(value, scale, bias);
    temp = __vpkd3d(temp, temp, VPACK_NORMPACKED32, VPACK_32, 3);
    return *reinterpret_cast<unsigned long const *>(&temp);
}

template<long k_declaration, typename t_states>
struct s_gpu_layout
{
    enum
    {
        t_num_states = static_cast<unsigned long>(t_states::_state_max),
    };

    struct __declspec(align(16)) s_memexport_entry
    {
        c_rasterizer_stream_constant m_stream_constant;
        float m_stride;
        float m_offset;
        float m_unused[2];
    };

    struct __declspec(align(16)) s_memexport_set
    {
        s_memexport_entry m_entries[t_num_states];
    };

    s_gpu_layout(void)
        : m_generic_storage(_m_generic_storage)
    {
    }

    void initialize(e_vertex_type vertex_type, s_gpu_buffer_base * overall_storage)
    {
        struct s_padding
        {
            unsigned long m_start_offset;
            unsigned long m_size;
            long m_rasterizer_vertex_format;
            long m_d3d_decl_type;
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
            *reinterpret_cast<vector2d *>(&export_entry->m_stride) = stride_offset;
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
        unsigned long stream_id = c_rasterizer_shaders::get_stream_from_declaration(static_cast<e_vertex_buffer_declaration>(k_declaration));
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

    void initialize_data_buffers(s_gpu_buffer_base * overall_storage)
    {
        for (unsigned long state = 0; state < t_num_states; ++state)
        {
            s_memexport_entry * entry;
            {
                s_gpu_storage_interface * storage = m_generic_storage[state];
                storage->initialize_data_buffers();
                entry = &m_memexport_set.m_entries[state];
                entry->m_stream_constant = storage->m_stream_constant;
            }
        }
    }

    template<typename t_constant_list>
    void set_memexport(s_gpu_constant_table<t_constant_list> const * constant_table)
    {
        constant_table->set_struct(static_cast<typename t_constant_list::e_index>(0), &m_memexport_set);
    }

    s_gpu_storage_interface * const (&m_generic_storage)[t_num_states];
    s_gpu_storage_interface * _m_generic_storage[t_num_states];
    s_memexport_set m_memexport_set;
};

struct s_gpu_address_layout : public s_gpu_layout<_vertex_buffer_declaration_address2d, e_gpu_address_state>
{
    s_gpu_address_layout(void)
        : m_address_storage(_rasterizer_vertex_attribute_texcoord, 1)
    {
        _m_generic_storage[_state_gpu_address] = &m_address_storage;
    }

    s_gpu_storage<unsigned long, 0, 25, 2, 1, _rasterizer_vertex_format_short_vector2d, 2892377, -1> m_address_storage;
};

template<e_vertex_buffer_declaration k_declaration, typename t_layout, long k_width>
struct s_queued_gpu_buffer
{
    typedef s_gpu_buffer<k_declaration, k_width, 1> s_gpu_state_buffer;
    typedef s_gpu_buffer<_vertex_buffer_declaration_address2d, k_width, 1> s_gpu_address_buffer;

    static long const x_gpu_max;

    s_queued_gpu_buffer(void)
    {
    }

    void initialize_layout(e_vertex_type vertex_type)
    {
        m_state_layout.initialize(vertex_type, &m_state_buffer);
        m_address_layout.initialize(vertex_type, &m_address_buffer);
    }

    void initialize_data_buffers(void)
    {
        m_state_buffer.create();
        m_address_buffer.create();
    }

    void reset(void)
    {
        if (m_gpu_count >= k_width)
        {
            generate_event(_event_error, "effects:gpu: Too many gpu instances spawned in a single frame (%d >= %d); skipped remainder!", m_gpu_count, k_width);
        }
        m_gpu_count = 0;
    }

    void lock_gpu_buffers(void)
    {
        m_state_buffer.write_lock();
        m_address_buffer.write_lock();
    }

    void unlock_gpu_buffers(void)
    {
        m_state_buffer.unlock();
        m_address_buffer.unlock();
    }

    bool gpu_buffer_locked(void) const
    {
        return m_state_buffer.locked() || m_address_buffer.locked();
    }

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

    s_queued_gpu_buffer_system(void)
    {
        m_active_buffer[_status_spawning] = &m_buffers[0];
        m_active_buffer[_status_queueing] = &m_buffers[1];
    }

    void initialize_layout(e_vertex_type vertex_type)
    {
        for (long buffer_index = 0; buffer_index < 2; ++buffer_index)
        {
            m_buffers[buffer_index].initialize_layout(vertex_type);
        }
    }

    void initialize_data_buffers(void)
    {
        for (long buffer_index = 0; buffer_index < 2; ++buffer_index)
        {
            m_buffers[buffer_index].initialize_data_buffers();
        }
    }

    void swap(void)
    {
        long index = static_cast<long>(get_active_buffer(_status_queueing) - m_buffers);
        set_active_buffer(_status_spawning, &m_buffers[index]);
        index = index + 1;
        index = index % 2;
        set_active_buffer(_status_queueing, &m_buffers[index]);
        get_active_buffer(_status_queueing)->reset();
    }

    void reset_active(void)
    {
        get_active_buffer(_status_spawning)->reset();
        get_active_buffer(_status_queueing)->reset();
    }

    t_layout * get_active_state_layout(e_status status)
    {
        return &get_active_buffer(status)->m_state_layout;
    }

    s_gpu_address_layout * get_active_address_layout(e_status status)
    {
        return &get_active_buffer(status)->m_address_layout;
    }

    s_gpu_buffer_base const * get_active_state_buffer(e_status status)
    {
        return &get_active_buffer(status)->m_state_buffer;
    }

    s_gpu_buffer_base const * get_active_address_buffer(e_status status)
    {
        return &get_active_buffer(status)->m_address_buffer;
    }

    long get_active_count(e_status status)
    {
        return get_active_buffer(status)->m_gpu_count;
    }

    long increment_active_count(e_status status)
    {
        return ++get_active_buffer(status)->m_gpu_count;
    }

    void lock_active_buffer(e_status status)
    {
        get_active_buffer(status)->lock_gpu_buffers();
    }

    void unlock_active_buffer(e_status status)
    {
        get_active_buffer(status)->unlock_gpu_buffers();
    }

    bool active_buffer_locked(e_status status)
    {
        return get_active_buffer(status)->gpu_buffer_locked();
    }

private:
    s_single_buffer * get_active_buffer(e_status status)
    {
        return m_active_buffer[status];
    }

    s_single_buffer const * set_active_buffer(e_status status, s_single_buffer * buffer)
    {
        m_active_buffer[status] = buffer;
        return buffer;
    }

    s_single_buffer m_buffers[2];
    s_single_buffer * m_active_buffer[2];
};

/* ---------- prototypes */

/* ---------- globals */

extern vector4d const & g_hidden_from_compiler;

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __COMMON_GPU_H__
