#pragma once
#ifndef __SCREEN_POSTPROCESS_XENON_H__
#define __SCREEN_POSTPROCESS_XENON_H__

/* ---------- headers */

#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"

/* ---------- constants */

/* ---------- definitions */

union real_rectangle2d;
struct D3DSurface;
struct s_observer_depth_of_field;
class c_camera_fx_values;
union short_rectangle2d;
union vector4d;
enum e_splitscreen_res;
class c_rasterizer_texture_ref;

class c_screen_postprocess
{
public:
    struct s_settings
    {
        unsigned char m_data[0x38];
    };

    static void accept_edited_settings(void);
    static s_settings x_editable_settings;
    static s_settings const *const x_settings;
    static void restore_surface_to_EDRAM(e_surface surface, long explicit_shader_index);
    static void apply_binary_op_ex(
        long explicit_shader_index,
        e_surface source_surface_0,
        e_surface source_surface_1,
        e_surface destination_surface,
        e_sampler_filter_mode filter_mode,
        e_sampler_address_mode address_mode,
        float scale_r,
        float scale_g,
        float scale_b,
        float scale_a,
        real_rectangle2d const * bounds);
    static void gaussian_blur_arbitrary(e_surface source_surface, e_surface destination_surface, float horizontal_blur_size, float vertical_blur_size);
    static bool postprocess_final_composite(
        long explicit_shader_index,
        e_surface destination_surface,
        e_surface bloom_surface,
        float exposure_scale,
        bool tone_curve,
        bool gamma_correct,
        bool depth_of_field,
        float z_near,
        float z_far,
        float dof_near,
        float dof_far,
        short_rectangle2d const * bounds,
        vector4d * tile_transform,
        s_observer_depth_of_field const * dof_settings);
    static e_surface postprocess_bloom_buffer(e_surface source_surface, c_camera_fx_values & camera_fx_values, e_splitscreen_res splitscreen_res);
    static void setup_rasterizer_for_postprocess(bool use_z_buffer);
    static void copy(
        long explicit_shader_index,
        e_surface source_surface,
        e_surface destination_surface,
        e_sampler_filter_mode filter_mode,
        e_sampler_address_mode address_mode,
        float scale_r,
        float scale_g,
        float scale_b,
        float scale_a,
        real_rectangle2d const * bounds);
    static void paint(long explicit_shader, e_surface target, long color, real_rectangle2d const * bounds);
    static void blit(
        long explicit_shader_index,
        e_surface source_surface,
        e_surface destination_surface,
        e_sampler_filter_mode filter_mode,
        e_sampler_address_mode address_mode,
        float scale_r,
        float scale_g,
        float scale_b,
        float scale_a,
        real_rectangle2d const * source_bounds,
        real_rectangle2d const * destination_bounds);
    static void blur_surface_explicit(
        float horizontal_blur_size,
        float vertical_blur_size,
        c_rasterizer_texture_ref source_texture,
        D3DSurface * temp_surface_0,
        c_rasterizer_texture_ref temp_texture_0,
        D3DSurface * temp_surface_1,
        c_rasterizer_texture_ref temp_texture_1);
    static void paint_depth_only(long explicit_shader_index, e_surface destination_surface, real_rectangle2d const * bounds);
    static void copy_explicit(
        long explicit_shader_index,
        class c_rasterizer_texture_ref source_texture,
        struct D3DSurface * destination_surface,
        e_sampler_filter_mode filter_mode,
        e_sampler_address_mode address_mode,
        float scale_r,
        float scale_g,
        float scale_b,
        float scale_a,
        real_rectangle2d const * bounds);
    static void copy_entry_point(
        long explicit_shader_index,
        long entry_point,
        e_surface source_surface,
        e_surface destination_surface,
        e_sampler_filter_mode filter_mode,
        e_sampler_address_mode address_mode,
        float scale_r,
        float scale_g,
        float scale_b,
        float scale_a,
        real_rectangle2d const * bounds);
    static void apply_trinary_op(
        long explicit_shader_index,
        e_surface source_surface_a,
        e_surface source_surface_b,
        e_surface source_surface_c,
        long default_texture_index,
        e_surface destination_surface,
        float scale_r,
        float scale_g,
        float scale_b,
        float scale_a);
    static void gaussian_blur_explicit(class c_rasterizer_texture_ref source_texture, struct D3DSurface * destination_surface, float horizontal_sigma, float vertical_sigma);
    static void gaussian_blur(e_surface source_surface, e_surface scratch_surface, float horizontal_sigma, float vertical_sigma);
    static void gaussian_blur_fixed(e_surface source_surface, e_surface scratch_surface, float scale_r, float scale_g, float scale_b, float scale_a);
    static e_surface blur_display(float horizontal_sigma, float vertical_sigma, e_surface destination_surface);
    static e_surface downsample_generate(e_surface source_surface, class c_camera_fx_values & fx_values, e_surface half_res_surface, e_surface quarter_res_surface);
    static void resolve_depth_buffer(union short_rectangle2d const * bounds);
    static void resolve_frame_buffers(union short_rectangle2d const * bounds);
    static void postprocess_player_view(
        class c_camera_fx_values & fx_values,
        struct render_camera const * camera,
        struct s_screen_effect_settings & screen_effects,
        enum e_splitscreen_res splitscreen_res,
        struct s_observer_depth_of_field const * observer_dof,
        enum e_output_user_index output_user_index,
        e_surface destination_surface);

private:
    static s_settings x_settings_internal;
};

struct s_screen_postprocess_settings
{
    bool m_postprocess;
    unsigned char m_pad_01[3];
    long m_display_alpha;
    long m_accum;
    long m_bloom_source;
    long m_accum_filter;
    long m_bloom;
    long m_bling;
    bool m_persist;
    unsigned char m_pad_1d[3];
    long m_downsample;
    float m_postprocess_exposure;
    bool m_allow_debug_display;
    bool m_tone_curve;
    unsigned char m_pad_2a[2];
    float m_tone_curve_white_point;
    bool m_auto_exposure_lock;
    unsigned char m_pad_31[3];
    long m_debug_mode;
};

/* ---------- prototypes */

extern e_surface get_splitscreen_res_surface(e_surface surface, e_splitscreen_res splitscreen_res);

/* ---------- globals */

/* ---------- public code */

#endif // __SCREEN_POSTPROCESS_XENON_H__

