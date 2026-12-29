#pragma once
#ifndef __CONTRAIL_GPU_H__
#define __CONTRAIL_GPU_H__

/* ---------- headers */

#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\effects\effect_globals.h"
#include "omaha\gpu_particle\common_gpu.h"
#include "omaha\math\color_math.h"
#include "omaha\rasterizer\rasterizer_profile.h"

/* ---------- constants */

/* ---------- definitions */

struct s_data_array;
class c_render_method
{
};

class c_render_method_shader_contrail : public c_render_method
{
};

struct s_render_time
{
    unsigned char m_data[0x30];
    unsigned long m_game_time;

    float get_game_time_seconds_repeat_arbitrary(long repeat_count)
    {
        return static_cast<float>(m_game_time % static_cast<unsigned long>(repeat_count)) * (1.0f / 65536.0f);
    }
};

class c_contrail_definition
{
public:
    enum e_profile_type
    {
        _profile_ribbon = 0,
        _profile_cross,
        _profile_ngon,
    };

    struct s_gpu_data
    {
        long m_property_count;
        float const (*m_properties)[4];
        long m_reserved_08;
        long m_function_count;
        float const (*m_functions)[16];
        long m_reserved_14;
        long m_color_count;
        float const (*m_colors)[4];
        long m_reserved_20;

        float const (*get_functions(void) const)[16] { return m_functions; }
        float const (*get_colors(void) const)[4] { return m_colors; }
        float const (*get_properties(void) const)[4] { return m_properties; }
        long get_function_count(void) const { return m_function_count; }
        long get_color_count(void) const { return m_color_count; }
        long get_property_count(void) const { return m_property_count; }
    };

    bool get_double_sided(void) const { return (m_appearance_flags & 2) != 0; }
    bool get_fogged(void) const { return (m_appearance_flags & 0x80) != 0; }
    c_render_method_shader_contrail const * get_shader(void) const { return reinterpret_cast<c_render_method_shader_contrail const *>(&m_shader); }
    unsigned char get_profile_type(void) const { return m_profile_type; }
    unsigned char get_ngon_sides(void) const { return m_ngon_sides; }
    float const (*get_gpu_function_data(void) const)[16] { return m_gpu_data.get_functions(); }
    float const (*get_gpu_color_data(void) const)[4] { return m_gpu_data.get_colors(); }
    float const (*get_gpu_property_data(void) const)[4] { return m_gpu_data.get_properties(); }
    long get_gpu_function_count(void) const { return m_gpu_data.get_function_count(); }
    long get_gpu_color_count(void) const { return m_gpu_data.get_color_count(); }
    long get_gpu_property_count(void) const { return m_gpu_data.get_property_count(); }
    unsigned long get_used_states(void) const { return m_used_states; }
    unsigned long get_appearance_flags(void) const { return m_appearance_flags; }
    vector2d const * get_uv_tiling_rate(void) const { return &m_uv_tiling_rate; }
    vector2d const * get_uv_scroll_rate(void) const { return &m_uv_scroll_rate; }
    float const get_origin_fade_range(void) const { return m_origin_fade_range; }
    float const get_origin_fade_cutoff(void) const { return m_origin_fade_cutoff; }
    float const get_edge_fade_range(void) const { return m_edge_fade_range; }
    float const get_edge_fade_cutoff(void) const { return m_edge_fade_cutoff; }

    long m_name;
    float m_origin_fade_range;
    float m_origin_fade_cutoff;
    float m_edge_fade_range;
    float m_edge_fade_cutoff;
    unsigned char m_section_14[0x130 - 0x14];
    unsigned short m_appearance_flags;
    unsigned char m_profile_type;
    unsigned char m_ngon_sides;
    unsigned char m_shader[0x198 - 0x134];
    vector2d m_uv_tiling_rate;
    vector2d m_uv_scroll_rate;
    unsigned char m_section_1a8[0x26C - 0x1A8];
    unsigned long m_used_states;
    s_gpu_data m_gpu_data;
};

class c_contrail_system_definition
{
public:
    static c_contrail_system_definition const * get(long tag_index)
    {
        return static_cast<c_contrail_system_definition const *>(tag_get('cntl', tag_index));
    }

    c_contrail_definition const * get_contrail_definition(long index) const
    {
        return static_cast<c_contrail_definition const *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(this), index, 0x294));
    }
};

class c_contrail_system
{
public:
    char const * get_name(void) const;
    long get_definition_tag_index(void) const { return static_cast<long>(m_definition_index); }
    c_contrail_system_definition const * get_definition(void) const { return c_contrail_system_definition::get(m_definition_index); }
    static c_contrail_system * get(long datum_index);

    static __declspec(thread) s_data_array * x_data_array;

private:
    unsigned char m_header[0x10];
    c_tag_index m_definition_index;
};

class c_contrail_location
{
public:
    c_contrail_system const * get_parent_system(void) const { return c_contrail_system::get(m_parent_system_index); }
    real_point3d const * get_origin(void) const { return &m_origin; }
    static c_contrail_location * get(long datum_index);

    static __declspec(thread) s_data_array * x_data_array;

private:
    unsigned char m_header[0x08];
    long m_parent_system_index;
    unsigned char m_body[0x54 - 0x0C];
    real_point3d m_origin;
};

class c_contrail
{
public:
    char const * get_name(void) const { return get_parent_location()->get_parent_system()->get_name(); }
    c_contrail_location const * get_parent_location(void) const { return c_contrail_location::get(m_parent_location_index); }
    c_contrail_definition const * get_definition(void) const;
    real_point2d const * get_uv_offset(void) const { return &m_uv_offset; }
    static c_contrail * get(long datum_index);

    static __declspec(thread) s_data_array * x_data_array;

private:
    unsigned char m_header[0x10];
    long m_definition_block_index;
    long m_parent_location_index;
    unsigned char m_body[0x44 - 0x18];
    real_point2d m_uv_offset;
};

class c_contrail_profile
{
public:
    float get_age(void) const { return m_age; }
    float get_lifespan(void) const { return m_lifespan; }
    unsigned short const * get_random_seed_ref(void) const { return m_random_seed; }
    real_point3d const * get_position(void) const { return &m_position; }
    vector3d const * get_velocity(void) const { return &m_velocity; }
    float get_cumulative_length(void) const { return m_cumulative_length; }
    argb_color const & get_initial_color(void) const { return m_initial_color; }
    float get_initial_alpha(void) const { return m_initial_alpha; }

private:
    unsigned char m_header[0x0C];
    float m_age;
    float m_lifespan;
    unsigned short m_random_seed[4];
    real_point3d m_position;
    vector3d m_velocity;
    float m_cumulative_length;
    argb_color m_initial_color;
    float m_initial_alpha;
};

class c_contrail_states
{
public:
    enum e_input
    {
        k_total_count = 16,
        k_independent_of_profile_states = 0xFEC0,
    };

    c_contrail_states(void) :
        m_contrail_system(NULL),
        m_contrail_location(NULL),
        m_contrail(NULL),
        m_contrail_profile(NULL),
        m_valid_states(0x8000),
        m_used_states(x_force_used_states)
    {
        m_state_values[15] = 0.0f;
    }

    float get_state_value(long index) const
    {
        if (!((m_valid_states & (1 << index)) != 0) && !assert_handle("Tried to query a contrail state which has not been calculated.", "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\effects\\contrail_states.h", 107))
        {
            if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
        }
        return m_state_values[index];
    }

    void set_contrail_system(c_contrail_system const * system);
    void set_contrail_location(c_contrail_location const * location);
    void set_contrail(c_contrail const * contrail);

    static unsigned long x_force_used_states;

private:
    c_contrail_system const * m_contrail_system;
    c_contrail_location const * m_contrail_location;
    c_contrail const * m_contrail;
    c_contrail_profile const * m_contrail_profile;
    float m_state_values[k_total_count];
    unsigned long m_valid_states;
    unsigned long m_used_states;
};

class c_profile_render_section_scope
{
public:
    c_profile_render_section_scope(char const * name, e_rasterizer_profile_elements element);
    ~c_profile_render_section_scope(void);
};

template<typename t_owner>
class c_render_section_scope
{
public:
    c_render_section_scope(t_owner const * owner);
    ~c_render_section_scope(void);
};

class c_contrail_gpu
{
public:
    enum
    {
        k_max_allowed = 160,
        k_row_count = 160,
        k_profiles_per_row = 16,
        k_max_rows_per_instance = 8,
        k_max_profiles_per_instance = 128,
        k_max_spawn = 256,
    };

    enum e_flags
    {
        _last_profile_was_temporary_bit = 0,
        k_max_flags,
    };

    enum e_state
    {
        _state_pos = 0,
        _state_vel,
        _state_rnd,
        _state_misc_4x16f,
        _state_misc_4x16un,
        _state_misc_2x16f,
        _state_col,
        _state_col2,
        _state_max,
    };

    struct s_pc_proxy
    {
        struct s_overall_storage
        {
            static unsigned long const x_state_size = 0x40;
            static unsigned long const x_alignment_bits = 7;
            static unsigned long get_buffer_size(void);
            static unsigned long get_buffer_alignment_bits(void);
        };
    };

    struct s_row
    {
        static unsigned long const k_max_allowed = k_row_count;
        static char const * get_name(void);
        long get_last_allocated(void) const;
        long get_used_start(void) const;
        long get_used_count(void) const;
        static s_row * get(long datum_index);
        static s_row * try_get(long datum_index);
        static long create(unsigned char priority, long next_index);
        static void destroy(long row_index, bool recursive);
        static void __tls_set_x_data_array_manager(void * new_address);

        short identifier;
        long m_prev;
        long m_next;
        unsigned short m_row;
        unsigned char m_used_count;
        float m_lifespan;

        static __declspec(thread) s_data_array * x_data_array;
        static t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_contrail_gpu::s_row::__tls_set_x_data_array_manager> x_data_array_manager;
        static e_effect_holdback_type const x_holdback_type;
    };

    struct s_spawn_vertex_shader_constant_list
    {
        enum e_index
        {
            _index_memexport = 0,
            k_count,
        };

        static bool const x_in_place[k_count];
        static long const x_names[k_count];
    };

    struct s_update_vertex_shader_constant_list
    {
        enum e_index
        {
            _index_memexport = 0,
            _index_state,
            _index_functions,
            _index_colors,
            _index_properties,
            k_count,
        };

        static bool const x_in_place[k_count];
        static long const x_names[k_count];
    };

    struct s_render_vertex_shader_constant_list
    {
        enum e_index
        {
            _index_state = 0,
            _index_strip,
            k_count,
        };

        static bool const x_in_place[k_count];
        static long const x_names[k_count];
    };

    struct s_layout : public s_gpu_layout<_vertex_buffer_declaration_contrail_storage, e_state>
    {
        s_layout(void);

        s_gpu_storage<vector4d, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(38), static_cast<GPUSURFACENUMBER>(7), static_cast<GPUENDIAN128>(2), _rasterizer_vertex_format_real_vector4d, 1713062, -1> m_pos_storage;
        s_gpu_storage<unsigned __int64, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(32), static_cast<GPUSURFACENUMBER>(7), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_real16_vector4d, 1712992, 5> m_vel_storage;
        s_gpu_storage<unsigned __int64, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(26), static_cast<GPUSURFACENUMBER>(0), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_short_vector4d_normalized, 1712218, -1> m_rnd_storage;
        s_gpu_storage<unsigned __int64, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(32), static_cast<GPUSURFACENUMBER>(7), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_real16_vector4d, 1712992, 5> m_misc_storage_4x16f;
        s_gpu_storage<unsigned __int64, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(26), static_cast<GPUSURFACENUMBER>(0), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_short_vector4d_normalized, 1712218, -1> m_misc_storage_4x16un;
        s_gpu_storage<unsigned long, static_cast<GPUSURFACESWAP>(0), static_cast<GPUCOLORFORMAT>(31), static_cast<GPUSURFACENUMBER>(7), static_cast<GPUENDIAN128>(1), _rasterizer_vertex_format_real16_vector2d, 2892639, 3> m_misc_storage_2x16f;
        s_gpu_storage<unsigned long, static_cast<GPUSURFACESWAP>(1), static_cast<GPUCOLORFORMAT>(6), static_cast<GPUSURFACENUMBER>(0), static_cast<GPUENDIAN128>(2), _rasterizer_vertex_format_byte_argb_color, 1583238, 0> m_col_storage;
        s_gpu_storage<unsigned long, static_cast<GPUSURFACESWAP>(1), static_cast<GPUCOLORFORMAT>(6), static_cast<GPUSURFACENUMBER>(0), static_cast<GPUENDIAN128>(2), _rasterizer_vertex_format_byte_argb_color, 1583238, 0> m_col2_storage;
    };

    typedef s_queued_gpu_buffer_system<_vertex_buffer_declaration_contrail_storage, s_layout, 256> s_queued_buffer_system;

    static void shell_initialize(void);
    static void initialize_for_game(void);
    static void initialize_for_map(void);
    static void dispose_from_map(void);
    static void dispose_from_game(void);
    static void reset(void);
    static long create(unsigned char priority, long contrail_index);
    static void destroy(long datum_index);
    static c_contrail_gpu * get(long datum_index);
    char const * get_name(void) const;
    char const * get_profile_name(void) const;
    void queue_profile(unsigned char priority, c_contrail_profile const * profile, bool temporary);
    static void lock_queue_buffer(void);
    static void unlock_queue_buffer(void);
    static void spawn_all(void);
    static void frame_advance_all(float delta_time);
    void render(c_contrail_states const * contrail_states) const;

private:
    static void initialize_layout(void);
    static void initialize_data_buffers(void);
    static void initialize_gamestate_data_buffers(void);
    static void initialize_shaders(void);
    static void dispose_shaders(void);
    unsigned long allocate_profile(unsigned char priority, c_contrail_profile const * profile);
    bool get_prev_profile_temporary(void) const;
    void set_prev_profile_temporary(bool value);
    void frame_advance(float delta_time, c_contrail_states * contrail_states);

    template<typename t_constant_list>
    void set_shader_functions(s_gpu_constant_table<t_constant_list> const * constant_table) const;

    template<typename t_constant_list>
    void set_shader_state(s_gpu_constant_table<t_constant_list> const * constant_table, c_contrail_states const * contrail_states) const;

    template<typename t_constant_list>
    void set_shader_strip(s_gpu_constant_table<t_constant_list> const * constant_table) const;

    static void __tls_set_x_data_array_manager(void * new_address);
    static void __tls_set_x_gamestate_storage_manager(void * new_address);

    short identifier;
    long m_contrail_index;
    long m_row_head;
    unsigned short m_profile_count;
    unsigned short m_flags;

    static e_effect_holdback_type const x_holdback_type;
    static e_effect_holdback_type const x_queue_holdback_type;
    static unsigned long x_overall_profile_count;
    static unsigned long x_spawning_profile_count;
    static bool x_queued_buffer_locked;
    static bool x_debug_synchronous;
    static __declspec(thread) s_data_array * x_data_array;
    static t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_contrail_gpu::__tls_set_x_data_array_manager> x_data_array_manager;
    static __declspec(thread) void * x_gamestate_storage;
    static t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_contrail_gpu::__tls_set_x_gamestate_storage_manager> x_gamestate_storage_manager;
    static s_gpu_buffer<_vertex_buffer_declaration_contrail_storage, 16, 160> x_overall_storage;
    static s_queued_buffer_system x_queued_buffer_system;
    static s_layout x_layout;
    static s_gpu_shader_pair<s_spawn_vertex_shader_constant_list, s_gpu_empty_constant_list> x_spawn_shader_pair;
    static s_gpu_shader_pair<s_update_vertex_shader_constant_list, s_gpu_empty_constant_list> x_update_shader_pair;
    static s_gpu_global_vertex_shader<s_render_vertex_shader_constant_list> x_render_vertex_shader;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTRAIL_GPU_H__

