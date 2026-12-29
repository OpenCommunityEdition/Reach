#pragma once
#ifndef __RASTERIZER_STATES_H__
#define __RASTERIZER_STATES_H__

/* ---------- headers */

#include <xtl.h>
#include "omaha\cseries\cseries.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"

/* ---------- constants */

enum e_alpha_blend_mode
{
    _alpha_blend_alpha_blend = 3,
    _alpha_blend_opaque = 0,
    _alpha_blend_additive = 1,
    _alpha_blend_multiply = 2,
    _alpha_blend_double_multiply = 4,
    _alpha_blend_pre_multiplied_alpha = 5,
    _alpha_blend_maximum = 6,
    _alpha_blend_multiply_add = 7,
    _alpha_blend_add_src_times_dstalpha = 8,
    _alpha_blend_add_src_times_srcalpha = 9,
    _alpha_blend_inv_alpha_blend = 10,
    _alpha_blend_motion_blur_static = 11,
    _alpha_blend_motion_blur_inhibit = 12,
    _alpha_blend_apply_shadow_into_shadow_mask = 13,
    _alpha_blend_alpha_blend_constant = 14,
    _alpha_blend_overdraw_apply = 15,
    _alpha_blend_wet_screen_effect = 16,
    _alpha_blend_minimum = 17,
    k_number_of_alpha_blend_modes = 18,
};

enum e_separate_alpha_blend_mode
{
    _separate_alpha_blend_off = 0,
    _separate_alpha_blend_opaque = 1,
    _separate_alpha_blend_additive = 2,
    _separate_alpha_blend_multiply = 3,
    _separate_alpha_blend_to_constant = 4,
    _separate_alpha_blend_constant_alpha = 5,
    k_number_of_separate_alpha_blend_modes = 6,
};

enum e_stencil_mode
{
    _stencil_mode_invalid = 0,
    _stencil_mode_stipple_object = 16,
    _stencil_mode_stipple_object_inverted = 20,
    _stencil_mode_fur_mask = 29,
    _stencil_mode_fur_apply = 30,
    k_stencil_mode_count = 34,
    _stencil_mode_off = 0,
    _stencil_mode_old_stipple = 1,
    _stencil_mode_2 = 2,
    _stencil_mode_3 = 3,
    _stencil_mode_4 = 4,
    _stencil_mode_5 = 5,
    _stencil_mode_6 = 6,
    _stencil_mode_7 = 7,
    _stencil_mode_8 = 8,
    _stencil_mode_9 = 9,
    _stencil_mode_10 = 10,
    _stencil_mode_11 = 11,
    _stencil_mode_12 = 12,
    _stencil_mode_13 = 13,
    _stencil_mode_14 = 14,
    _stencil_mode_15 = 15,
    _stencil_mode_16 = 16,
    _stencil_mode_17 = 17,
    _stencil_mode_18 = 18,
    _stencil_mode_19 = 19,
    _stencil_mode_20 = 20,
    _stencil_mode_21 = 21,
    _stencil_mode_22 = 22,
    _stencil_mode_23 = 23,
    _stencil_mode_24 = 24,
    _stencil_mode_25 = 25,
    _stencil_mode_26 = 26,
    _stencil_mode_27 = 27,
    _stencil_mode_28 = 28,
    _stencil_mode_29 = 29,
    _stencil_mode_30 = 30,
    _stencil_mode_31 = 31,
    _stencil_mode_32 = 32,
    _stencil_mode_33 = 33,
    k_number_of_stencil_modes = 34,
};

enum e_z_buffer_mode
{
    _z_buffer_mode_normal = 0,
    _z_buffer_mode_fur = 10,
    _z_buffer_mode_write = 0,
    _z_buffer_mode_read = 1,
    _z_buffer_mode_off = 2,
    _z_buffer_mode_shadow_generate = 3,
    _z_buffer_mode_shadow_generate_dynamic_lights = 4,
    _z_buffer_mode_shadow_apply = 5,
    _z_buffer_mode_decals = 6,
    _z_buffer_mode_debug_geometry = 7,
    _z_buffer_mode_off_hiz_enable = 8,
    _z_buffer_mode_read_hiz_disable = 9,
    _z_buffer_mode_read_equal = 10,
    k_number_of_z_buffer_modes = 11,
};

enum e_cull_mode
{
    _cull_mode_none = -1,
    _cull_mode_off = 0,
    _cull_mode_cw = 2,
    _cull_mode_ccw = 6,
};

enum e_fill_mode
{
    _fill_mode_point = 1,
    _fill_mode_wireframe = 2,
    _fill_mode_solid = 3,
};

enum e_pass;

enum e_rasterizer_tessellation_mode
{
    _rasterizer_tessellation_mode_none = 0,
    _rasterizer_tessellation_mode_continuous = 1,
    _rasterizer_tessellation_mode_per_edge = 2,
    k_number_of_rasterizer_tessellation_modes = 3,
};

/* ---------- definitions */

struct s_stencil_mode_settings
{
    e_stencil_mode mode;
    unsigned long enable;
    unsigned long func;
    unsigned long fail;
    unsigned long zfail;
    unsigned long pass;
    unsigned char ref;
    unsigned char read_mask;
    unsigned char write_mask;
    unsigned char histencil_ref;
    unsigned long histencil_write_enable;
    unsigned long histencil_func;
    unsigned long histencil_enable;
};

class c_rasterizer_states
{
public:
    static void begin_high_quality_blend(void);
    static bool g_use_white_texture_as_shadow_mask_for_this_frame;

    static void set_stencil_mode(e_stencil_mode mode);
    static void set_stencil_mode_with_value(e_stencil_mode mode, unsigned char value);
    static void set_z_buffer_mode(e_z_buffer_mode mode);

    static e_stencil_mode g_current_stencil_mode;
    static unsigned char g_current_stencil_value;

    static e_alpha_blend_mode get_alpha_blend_mode_by_name(char const * name);
    static void begin_frame(short_rectangle2d viewport_bounds, short_rectangle2d scissor_bounds);
    static void intialize_after_device_creation_or_reset(void);
    static void invalidate_render_state_cache(void);
    static e_alpha_blend_mode get_current_alpha_blend_mode(void);
    static void set_alpha_blend_mode(e_alpha_blend_mode mode);
    static void set_cull_mode_custom_device_no_cache(D3DDevice * device, e_cull_mode mode);
    static void set_alpha_blend_mode_custom_device_no_cache(D3DDevice * device, e_alpha_blend_mode mode);
    static void set_alpha_to_coverage_enabled(bool enabled, long object_key);
    static void set_blend_factor(unsigned long color);
    static void set_separate_alpha_blend_mode(e_separate_alpha_blend_mode mode);
    static void update_decal_depth_bias(float bias);
    static void restore_decal_depth_bias(void);
    static void set_depth_biases(float depth_bias, float slope_scale_depth_bias);
    static void set_viewport_enabled(bool enabled);
    static void set_color_write_enable(long target_index, long enable);
    static void set_cull_mode(e_cull_mode mode);
    static e_cull_mode get_cull_mode(void);
    static void set_fill_mode(e_fill_mode mode);
    static void enable_clip_planes(long enable_mask);
    static void set_clip_plane(long plane_index, plane3d const & plane);
    static void set_scissor_rect(short_rectangle2d const * region);
    static void setup_occlusion_state(void);
    static void setup_targets_single_pass_lighting(void);
    static void setup_targets_albedo(void);
    static void setup_states_for_pass(e_pass pass);
    static void setup_and_clear_initial_targets(bool clear_stencil, unsigned char stencil_value);
    static void restore_render_target_globals_with_exposure(bool apply_exposure);
    static void setup_render_target_globals_with_exposure(float view_exposure, float illum_scale, float hdr_target_stops, bool alpha_blend);
    static void setup_targets_static_lighting(float view_exposure, float illum_scale, float hdr_target_stops, bool clear_target);
    static void setup_targets_shadow_mask(void);
    static void setup_render_targets_post_postprocess(void);
    static void setup_targets_static_lighting_alpha_blend(bool hdr);
    static void setup_targets_simple(void);
    static void setup_targets_shadow_generate(bool clear_targets, long width, long height, e_surface shadow_surface);
    static void setup_targets_shadow_apply(void);
    static void setup_targets_dynamic_light(D3DSurface * color_surface, D3DSurface * depth_surface);
    static void setup_targets_distortion(short_rectangle2d const * pixel_bounds, bool depth_test);
    static void set_npatch_state(float tessellation);
    static void set_tessellation_mode(e_rasterizer_tessellation_mode mode);
    static void set_tessellation_level(float max_level, float min_level);
    static void reset_npatch_state(void);
    static void text_setup(void);
    static void set_viewport(short_rectangle2d const & bounds, float min_z, float max_z);
    static void restore_last_viewport(void);
    static short_rectangle2d const * get_last_viewport(void);
    static void restore_last_scissor_rect(void);
    static void end_high_quality_blend(void);
    static float get_current_exposure(void);
    static float get_alpha_multiplier(void);

    static bool m_use_floating_point_z_buffer;
    static float g_shadow_generate_slope_depth_bias_override;
    static float g_shadow_generate_depth_bias_override;
    static float g_shadow_generate_slope_depth_bias_dynamic_override;
    static float g_shadow_generate_depth_bias_dynamic_override;
    static vector4d g_current_alt_exposure;
    static e_z_buffer_mode g_current_z_buffer_mode;
    static e_separate_alpha_blend_mode g_current_separate_alpha_blend_mode;
    static e_alpha_blend_mode g_current_alpha_blend_mode;
    static vector4d g_current_exposure;
    static bool g_current_z_buffer_floating_point;
    static bool g_clear_shadow_mask_flag_at_the_first_chance;
    static bool g_lock_clip_plane;
};

/* ---------- prototypes */

void reset_shadow_apply_depth_bias(void);

/* ---------- globals */

extern long g_game_clear_color;
extern float g_shadow_generate_slope_depth_bias;
extern float g_shadow_generate_depth_bias;
extern float g_shadow_generate_dynamic_lights_slope_depth_bias;
extern float g_shadow_generate_dynamic_lights_depth_bias;
extern bool g_use_motion_blur_alpha_blend_mode;
extern float g_shadow_apply_depth_bias;
extern float g_shadow_apply_slope_depth_bias;

/* ---------- public code */

#endif // __RASTERIZER_STATES_H__

