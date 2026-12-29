#pragma once
#ifndef __BEAM_GPU_H__
#define __BEAM_GPU_H__

/* ---------- headers */

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "graphicslib\render_time.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\beam_definitions.h"
#include "omaha\effects\beam_states.h"
#include "omaha\effects\beams.h"
#include "omaha\effects\effect_globals.h"
#include "omaha\gpu_particle\common_gpu.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_geometry.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\gpu_particle\\beam_gpu.cpp"

/* ---------- constants */

/* ---------- definitions */

class c_beam_gpu
{
public:
    enum
    {
        k_max_allowed = 160,
        k_profiles_per_row = 16,
        k_row_count = 160,
        k_max_rows_per_instance = 8,
        k_max_profiles_per_instance = 128,
    };

    typedef c_beam_gpu s_gamestate_proxy;

    struct s_pc_proxy
    {
        struct s_overall_storage
        {
            static unsigned long const x_state_size = 0x30;
            static unsigned long const x_alignment_bits = 7;
            static unsigned long get_buffer_size(void);
            static unsigned long get_buffer_alignment_bits(void);
        };
        struct s_row
        {
            static unsigned long const x_size = 0x0C;
            char m_dummy[x_size];
        };
        static unsigned long const x_size = 0x10;
        char m_dummy[x_size];
    };

    struct s_row
    {
        static unsigned long const k_max_allowed = k_row_count;
        static long create(unsigned char priority, long next_index);
        static s_row * get(long datum_index);
        static s_row * try_get(long datum_index);
        static void destroy(long row_index, bool recursive);
        static void __tls_set_x_data_array_manager(void * new_address);

        short identifier;
        unsigned short m_row;
        long m_prev;
        long m_next;

        static __declspec(thread) s_data_array * x_data_array;
        static t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &s_row::__tls_set_x_data_array_manager> x_data_array_manager;
        static e_effect_holdback_type const x_holdback_type;
    };

    enum e_state
    {
        _state_pos = 0,
        _state_misc_4x16un,
        _state_misc_4x16f,
        _state_col,
        _state_max,
    };

    struct s_layout : public s_gpu_layout<_vertex_buffer_declaration_beam_storage, e_state>
    {
        s_layout(void);

        s_gpu_storage<vector4d, 0, 38, 7, 2, 3, D3DDECLTYPE_FLOAT4, -1> m_pos_storage;
        s_gpu_storage<unsigned __int64, 0, 26, 0, 1, 10, D3DDECLTYPE_USHORT4N, -1> m_misc_storage_4x16un;
        s_gpu_storage<unsigned __int64, 0, 32, 7, 1, 16, D3DDECLTYPE_FLOAT16_4, 5> m_misc_storage_4x16f;
        s_gpu_storage<unsigned long, 1, 6, 0, 2, 6, D3DDECLTYPE_D3DCOLOR, 0> m_col_storage;
    };

    struct s_update_vertex_shader_constant_list
    {
        enum e_index
        {
            _memexport_set = 0,
            _strip,
            _overall_state,
            _functions,
            _colors,
            _properties,
            _hidden_from_compiler,
            k_count,
        };
        static bool const x_in_place[k_count];
        static long const x_names[k_count];
    };

    struct s_render_vertex_shader_constant_list
    {
        enum e_index
        {
            _strip = 0,
            _overall_state,
            k_count,
        };
        static bool const x_in_place[k_count];
        static long const x_names[k_count];
    };

    static void shell_initialize(void);
    static void initialize_for_game(void);
    static void initialize_for_map(void);
    static void dispose_from_map(void);
    static void dispose_from_game(void);
    static void reset(void);
    static long create(unsigned char priority, long beam_index);
    static void destroy(long datum_index);
    static c_beam_gpu * get(long datum_index);
    static void frame_advance_all(float delta_time);
    void render(c_beam_states const * beam_states) const;
    char const * get_name(void) const;
    char const * get_profile_name(void) const;

private:
    static void initialize_layout(void);
    static void initialize_data_buffers(void);
    static void initialize_gamestate_data_buffers(void);
    static void initialize_shaders(void);
    static void dispose_shaders(void);
    static void __tls_set_x_data_array_manager(void * new_address);
    static void __tls_set_x_gamestate_storage_manager(void * new_address);

    void frame_advance(float delta_time, c_beam_states * beam_states);

    template<typename t_constant_list>
    void set_shader_functions(s_gpu_constant_table<t_constant_list> const * constant_table) const;

    template<typename t_constant_list>
    void set_shader_state(s_gpu_constant_table<t_constant_list> const * constant_table, c_beam_states const * beam_states, long profile_count) const;

    template<typename t_constant_list>
    void set_shader_strip(s_gpu_constant_table<t_constant_list> const * constant_table) const;

    short identifier;
    long m_beam_index;
    long m_row_head;
    unsigned short m_flags;

    static e_effect_holdback_type const x_holdback_type;
    static unsigned long x_overall_profile_count;
    static bool x_debug_synchronous;
    static __declspec(thread) s_data_array * x_data_array;
    static __declspec(thread) void * x_gamestate_storage;
    static t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_beam_gpu::__tls_set_x_data_array_manager> x_data_array_manager;
    static t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_beam_gpu::s_row::__tls_set_x_data_array_manager> s_row_unused_placeholder;
    static t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_beam_gpu::__tls_set_x_gamestate_storage_manager> x_gamestate_storage_manager;
    static s_gpu_buffer<_vertex_buffer_declaration_beam_storage, 16, 160> x_overall_storage;
    static s_layout x_layout;
    static s_gpu_shader_pair<s_update_vertex_shader_constant_list, s_gpu_empty_constant_list> x_update_shader_pair;
    static s_gpu_global_vertex_shader<s_render_vertex_shader_constant_list> x_render_vertex_shader;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline unsigned long c_beam_gpu::s_pc_proxy::s_overall_storage::get_buffer_alignment_bits(void)
{
    return x_alignment_bits;
}

inline unsigned long c_beam_gpu::s_pc_proxy::s_overall_storage::get_buffer_size(void)
{
    return 16 * 160 * x_state_size;
}

inline c_beam_gpu * c_beam_gpu::get(long datum_index)
{
    return DATUM_GET(x_data_array, c_beam_gpu, datum_index);
}

inline c_beam_gpu::s_row * c_beam_gpu::s_row::get(long datum_index)
{
    return DATUM_GET(x_data_array, s_row, datum_index);
}

inline c_beam_gpu::s_row * c_beam_gpu::s_row::try_get(long datum_index)
{
    return static_cast<s_row *>(datum_try_and_get(x_data_array, datum_index));
}

inline void c_beam_gpu::__tls_set_x_data_array_manager(void * new_address)
{
    data_set_new_base_address(&x_data_array, static_cast<s_data_array *>(new_address));
}

inline void c_beam_gpu::s_row::__tls_set_x_data_array_manager(void * new_address)
{
    data_set_new_base_address(&x_data_array, static_cast<s_data_array *>(new_address));
}

inline void c_beam_gpu::__tls_set_x_gamestate_storage_manager(void * new_address)
{
    if (new_address != x_gamestate_storage && new_address != NULL)
    {
        x_gamestate_storage = new_address;
        initialize_gamestate_data_buffers();
    }
}

inline c_beam_gpu::s_layout::s_layout(void)
    : m_pos_storage(_rasterizer_vertex_attribute_position, 0)
    , m_misc_storage_4x16un(_rasterizer_vertex_attribute_texcoord, 0)
    , m_misc_storage_4x16f(_rasterizer_vertex_attribute_texcoord, 1)
    , m_col_storage(_rasterizer_vertex_attribute_color, 0)
{
    _m_generic_storage[_state_pos] = &m_pos_storage;
    _m_generic_storage[_state_misc_4x16un] = &m_misc_storage_4x16un;
    _m_generic_storage[_state_misc_4x16f] = &m_misc_storage_4x16f;
    _m_generic_storage[_state_col] = &m_col_storage;
}

template<typename t_constant_list>
void c_beam_gpu::set_shader_functions(s_gpu_constant_table<t_constant_list> const * constant_table) const
{
    c_beam const * beam = c_beam::get(m_beam_index);
    if (beam == NULL)
    {
        generate_event(_event_critical, "effects:gpu: Got NULL c_beam in c_beam_gpu::set_shader_functions");
    }
    c_beam_definition const * beam_definition = beam->get_definition();
    if (beam_definition == NULL)
    {
        generate_event(_event_critical, "effects:gpu: Got NULL c_beam_definition in c_beam_gpu::set_shader_functions");
    }
    constant_table->set_struct_partial(t_constant_list::_functions, beam_definition->get_gpu_function_count(), beam_definition->get_gpu_function_data());
    constant_table->set_struct_partial(t_constant_list::_colors, beam_definition->get_gpu_color_count(), beam_definition->get_gpu_color_data());
    constant_table->set_struct_partial(t_constant_list::_properties, beam_definition->get_gpu_property_count(), beam_definition->get_gpu_property_data());
}

template<typename t_constant_list>
void c_beam_gpu::set_shader_state(s_gpu_constant_table<t_constant_list> const * constant_table, c_beam_states const * beam_states, long profile_count) const
{
    c_beam const * beam = c_beam::get(m_beam_index);
    if (beam == NULL)
    {
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_beam in c_beam_gpu::set_shader_state");
        }
    }
    c_beam_definition const * beam_definition = beam->get_definition();
    if (beam_definition == NULL)
    {
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_beam_definition in c_beam_gpu::set_shader_state");
        }
    }
    c_beam_location const * beam_location = beam->get_parent_location();
    if (beam_location == NULL)
    {
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_beam_location in c_beam_gpu::set_shader_state");
        }
    }

    struct __declspec(align(16)) s_gpu_single_state
    {
        float m_value;
    };

    struct s_fade
    {
        float m_origin_fade;
        float m_origin_cutoff;
        float m_edge_fade;
        float m_edge_cutoff;
    };




    struct s_padding
    {
        unsigned __int64 m_value[1];
    };

    struct __declspec(align(16)) s_overall_state
    {
        float m_profile_type;
        float m_ngon_sides;
        float m_appearance_flags;
        float m_offset;
        float m_num_profiles;
        float m_percentile_step;
        float m_capped_length;
        float m_cap_percentage;
        __declspec(align(16)) vector2d m_uv_tiling_rate;
        __declspec(align(16)) vector2d m_uv_scroll_rate;
        __declspec(align(16)) float m_game_time;
        __declspec(align(16)) real_point3d m_origin;
        __declspec(align(16)) vector3d m_direction;
        __declspec(align(16)) s_fade m_fade;
        float m_angle_fade_range;
        float m_angle_fade_cutoff;
        s_padding m_padding;
        __declspec(align(16)) s_gpu_single_state m_inputs[c_beam_states::k_total_count];
    };

    s_overall_state all_state =
    {
        static_cast<float>(beam_definition->get_profile_type()),
        static_cast<float>(beam_definition->get_ngon_sides()),
        static_cast<float>(beam_definition->get_appearance_flags()),
        beam->get_offset(),
        static_cast<float>(profile_count),
        1.0f / (beam->get_capped_length() * beam->get_profile_density()),
        beam->get_capped_length(),
        beam->get_capped_length() / beam->get_uncapped_length(),
        *beam_definition->get_uv_tiling_rate(),
        *beam_definition->get_uv_scroll_rate(),
        g_render_time.minute_time,
        *beam_location->get_origin(),
        *beam_location->get_direction(),
        {
            1.0f / beam_definition->get_origin_fade_range(),
            beam_definition->get_origin_fade_cutoff(),
            1.0f / ((k_pi / 180.0f) * beam_definition->get_edge_fade_range()),
            (k_pi / 180.0f) * beam_definition->get_edge_fade_cutoff(),
        },
        (k_pi / 180.0f) * beam_definition->get_angle_fade_range(),
        (k_pi / 180.0f) * beam_definition->get_angle_fade_cutoff(),
        { },
        { { 0.0f } },
    };

    for (long state_index = 0; state_index < c_beam_states::k_total_count; ++state_index)
    {
        if (((1 << state_index) & beam_definition->get_used_states()) != 0)
        {
            all_state.m_inputs[state_index].m_value = beam_states->get_state_value(state_index);
        }
    }
    constant_table->set_struct(t_constant_list::_overall_state, &all_state);
}

template<typename t_constant_list>
void c_beam_gpu::set_shader_strip(s_gpu_constant_table<t_constant_list> const * constant_table) const
{
    struct s_strip
    {
        enum
        {
            k_max_rows_per_strip = 8,
        };
        struct __declspec(align(16)) s_aligned_float
        {
            float m_value;
        };
        s_aligned_float m_row[k_max_rows_per_strip];
    };

    s_strip strip = { { { 0.0f } } };
    long total_row_count = 0;
    {
        long row_datum_index;
        {
            s_row const * row = NULL;
            row_datum_index = m_row_head;
            while ((row = s_row::try_get(row_datum_index)) != NULL && total_row_count < s_strip::k_max_rows_per_strip)
            {
                total_row_count++;
                row_datum_index = row->m_next;
            }
        }
    }
    assert_tag_debug_untracked_jul_11_2011(510, total_row_count<= s_strip::k_max_rows_per_strip);
    {
        long row_datum_index2;
        {
            s_row const * row2;
            {
                long row_index = 0;
                row2 = NULL;
                row_datum_index2 = m_row_head;
                while ((row2 = s_row::try_get(row_datum_index2)) != NULL)
                {
                    strip.m_row[total_row_count - row_index - 1].m_value = static_cast<float>(row2->m_row);
                    row_index++;
                    row_datum_index2 = row2->m_next;
                }
            }
        }
    }
    constant_table->set_struct(t_constant_list::_strip, &strip);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __BEAM_GPU_H__

