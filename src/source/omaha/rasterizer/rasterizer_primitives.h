#pragma once
#ifndef __RASTERIZER_PRIMITIVES_H__
#define __RASTERIZER_PRIMITIVES_H__

/* ---------- headers */

#include <xtl.h>
#include <xgraphics.h>

/* ---------- constants */

enum e_platform;

enum e_primitive_type
{
    _primitive_type_point_list = 0,
    _primitive_type_line_list = 1,
    _primitive_type_line_strip = 2,
    _primitive_type_triangle_list = 3,
    _primitive_type_triangle_fan = 4,
    _primitive_type_triangle_strip = 5,
    _primitive_type_quad_list = 6,
    _primitive_type_rect_list = 7,
    k_primitive_type_count = 8,
};

enum e_tessellation_primitive_type
{
    k_tessellation_primitive_type_7 = 7,
};

/* ---------- definitions */

class c_rasterizer_texture_ref;

class c_rasterizer_index_buffer
{
public:
    bool create(e_primitive_type primitive_type, long index_count, bool is_32bit);
    void setup(unsigned char primitive_type, long index_count, bool is_32bit);
    void release(void);
    unsigned short const * read_lock(bool manually_flush);
    unsigned short * write_lock(void);
    bool unlock(void);
    e_primitive_type get_primitive_type(void) const;
    unsigned long get_index_count(void) const;
    D3DIndexBuffer * get_d3d_buffer(void) const;
    long get_tessellated_primitive_type(void) const;
    long calc_primitive_number(long index_count) const;

    static void delete_proc(void * element);

private:
    friend class c_rasterizer_index_buffer_factory_interface;

    unsigned char m_primitive_type;
    unsigned char m_index_size;
    long m_index_count;
    D3DIndexBuffer * m_d3d_buffer;
};

struct s_rasterizer_render_globals
{
    long k_render_resolution_x;
    long k_render_resolution_y;
    unsigned char m_data_08[0x10 - 0x08];
    long m_unknown_10;
};

union short_rectangle2d;
union vector4d;
struct s_model_skinning_matrix;

class c_rasterizer
{
public:
    static bool begin_frame(void);
    static void begin(short_rectangle2d window_bounds, short_rectangle2d render_bounds);
    static void end(void);
    static void clear(unsigned long flags, unsigned long color, float z, unsigned char stencil);
    static void clearf(unsigned long flags, vector4d const * color, float z, unsigned long stencil);
    enum e_presentation_interval
    {
        _presentation_interval_default = 0,
        _presentation_interval_one,
        _presentation_interval_two,
        _presentation_interval_three,
        _presentation_interval_four,
        _presentation_interval_immediate,
        k_number_of_presentation_intervals,
    };

    static bool rasterizer_thread_owns_device(void);
    static void rasterizer_device_release_thread(void);
    static void prepare_for_fatal_guide_ui(void);
    static void window_reset(void);
    static float get_vblank_rate(void);
    static s_rasterizer_render_globals render_globals;
    static s_model_skinning_matrix const * last_skinning_matrix_pointer_of_this_frame;
    static long last_skinning_matrix_count_of_this_frame;

    static void prepare_for_tag_reload(void);
    static D3DDevice * get_device(void);
    static bool get_is_widescreen(void);
    static bool end_albedo(short_rectangle2d const * bounds, bool clear_stencil, bool & out_result);
    static e_platform get_runtime_platform(void);
    static bool end_frame(void);
    static void wait_for_gpu_idle(void);
    static void block_on_last_fence(void);
    static unsigned long get_managed_pool_type(void);
    static unsigned long get_managed_usage(void);
    static bool get_is_high_definition(void);
    static void get_fullscreen_render_pixel_bounds(union short_rectangle2d * bounds);
    static void get_fullscreen_render_title_safe_pixel_bounds(union short_rectangle2d * bounds);
    static void rasterizer_set_vblank_callback(void (* callback)(void const *));
    static long get_last_enqueued_swap_index(void);
    static long get_enqueued_swap_count(void);
    static void draw_primitive(e_primitive_type type, long start_vertex, long primitive_count);
    static void draw_primitive_up(e_primitive_type type, unsigned long primitive_count, void const * vertex_data, unsigned long vertex_stride);
    static void draw_vertices(e_primitive_type type, long start_vertex, long vertex_count);
    static void primitive_reset_enable(bool enable);
    static void draw_indexed_primitive(c_rasterizer_index_buffer const * indices, long base_vertex_index, long num_vertices, long min_index, long index_count);
    static void draw_indexed_tessellated_primitive(c_rasterizer_index_buffer const * indices, e_tessellation_primitive_type tessellation_primitive_type, long base_vertex_index, long min_index, long index_count);
    static unsigned long rasterizer_insert_fence(void);
    static unsigned long insert_fence(void);
    static void block_on_fence(unsigned long fence);
    static void rasterizer_block_on_fence(unsigned long fence);
    static bool rasterizer_is_fence_pending(unsigned long fence);
    static bool is_fence_pending(unsigned long fence);

    static void * texture_lock(c_rasterizer_texture_ref texture, long level, long * pitch);
    static void texture_unlock(c_rasterizer_texture_ref texture);
    static unsigned long bitmap_format_to_hardware_format_xenon_unchecked(short format, bool tiled, bool color_srgb, bool alpha_srgb);
    static short bitmap_guess_raw_format_from_xenon_d3d_format(unsigned long format);
    static long get_bitmap_size(long bitmap_group_index, long bitmap_index, long * format);
    static unsigned long bitmap_format_to_hardware_format_pc_unchecked(short format, bool tiled, bool color_srgb, bool alpha_srgb);
    static unsigned long bitmap_format_to_hardware_format(short format, bool tiled, bool color_srgb, bool alpha_srgb);

    static bool reinitialize_device(long presentation_interval);
    static void flush_hi_z_stencil(bool wait_for_flush);
    static void clear(unsigned long flags, unsigned long color, float z, unsigned char stencil, short_rectangle2d const * bounds);
    static long get_present_immediate_threshold(void);
    static bool empty_frame(void);
    static bool end_frame_pregame(void);
    static void set_DAC_LUT_curve(void);
    static void rasterizer_device_acquire_thread(void);
    static void rasterizer_wait_for_idle(void);
    static unsigned long get_managed_mesh_type(void);
    static void rebuild_hi_z(void);
    static void get_display_pixel_bounds(short_rectangle2d * bounds);
    static void cleanup_d3d_states(bool is_tag_reload);

    static long g_triliner_threshold;
    static long g_present_immediate_threshold;

private:
    friend class c_surface_tiling;
    static bool initialize_device(bool a1, bool a2);
    static void release_device(void);
    static Direct3D * g_direct3d;
    static D3DDevice * g_device;
    static bool swapped_at_least_once;
};

/* ---------- prototypes */

D3DPRIMITIVETYPE rasterizer_get_platform_primitive_type(e_primitive_type primitive_type);

/* ---------- globals */

extern D3DPRIMITIVETYPE g_primitive_types[k_primitive_type_count];
extern D3DTESSPRIMITIVETYPE g_tessellation_primitive_types[9];

/* ---------- public code */

#endif // __RASTERIZER_PRIMITIVES_H__
