#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\weather\\render_wet.cpp"

/* ---------- headers */

#include "omaha\weather\render_wet.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_core.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\weather\weather_control.h"
#include "omaha\render\render_cameras.h"
#include "graphicslib\render_time.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

enum
{
    k_wetness_pixel_shader_constant_register = 68,
    k_wetness_ripple_pixel_shader_constant_register = 67,
    k_wetness_enabled_shader_constant_bool_register = 121,
    k_wetness_ripple_sampler_index = 18,
    k_vertex_wetness_control_sampler_index = 2,
    k_vertex_wetness_control_shader_constant_register = 246,
    k_maximum_player_window_count = 4,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern float g_rain_wetness_coefficient;
extern bool g_transparent_rendering_in_progress;

static float g_object_wetness_scale = 1.0f;
static float g_object_rain_scale = 1.0f;
static vector4d g_wetness_shader_constants;

/* ---------- public code */

void c_wet_renderer::initialize(void)
{
}

void c_wet_renderer::dispose(void)
{
}

void c_wet_renderer::initialize_for_new_map(void)
{
}

void c_wet_renderer::set_performance_throttles(void)
{
}

void c_wet_renderer::dispose_from_old_map(void)
{
}

void c_wet_renderer::game_update(void)
{
}

bool c_wet_renderer::is_wetness_enabled(void)
{
    return g_rain_wetness_coefficient > k_real_epsilon;
}

bool c_wet_renderer::submit_wetness_constants_and_textures(void)
{
    bool wetness_submitted = false;
    if (is_wetness_enabled())
    {
        g_wetness_shader_constants.i = g_rain_wetness_coefficient * g_object_wetness_scale;
        g_wetness_shader_constants.j = g_render_time.four_hour_time;
        g_wetness_shader_constants.k = 0.0f;
        s_rain_parameters const & rain_parameters = c_player_view::g_current_view_rain_parameters;
        float rain_intensity = render_rain_enabled ? rain_parameters.weight * g_object_rain_scale : 0.0f;
        g_wetness_shader_constants.l = rain_intensity;
        c_rasterizer_shaders::set_pixel_shader_constant(k_wetness_pixel_shader_constant_register, 1, &g_wetness_shader_constants);

        s_weather_globals const * weather_globals = s_weather_globals::get();
        if (weather_globals != NULL)
        {
            long const sampler_index = k_wetness_ripple_sampler_index;
            long ripple_texture_index;
            {
                s_rain_ripple_setting const & ripple_settings = *reinterpret_cast<s_rain_ripple_setting const *>(&weather_globals->m_ripple_texture);
                ripple_texture_index = ripple_settings.rain_ripple_texture.index;
                if (NONE != ripple_texture_index && ripple_settings.group_period_time > 0.0f)
                {
                    render_method_submit_set_texture(sampler_index, ripple_texture_index, 0);
                    c_rasterizer_samplers::set_sampler_address_mode(sampler_index, _sampler_address_wrap);
                    c_rasterizer_samplers::set_sampler_filter_mode(sampler_index, _sampler_filter_trilinear);

                    float ripple_amplitude;
                    vector4d ripple_constants;
                    {
                        float ripple_scale = 1.0f;
                        ripple_amplitude = ((ripple_scale * rain_parameters.splash_scale) * (1.0f + 3.0f * ripple_settings.reflection_intensify)) * real_pin_0_1(rain_intensity * 5.0f);
                    }

                    ripple_constants.i = 2.0f * ripple_amplitude;
                    ripple_constants.j = -1.0f * ripple_amplitude;
                    ripple_constants.k = ripple_amplitude;
                    ripple_constants.l = 1.0f / ripple_settings.group_period_time;
                    c_rasterizer_shaders::set_pixel_shader_constant(k_wetness_ripple_pixel_shader_constant_register, 1, &ripple_constants);
                }
            }
        }
        wetness_submitted = true;
    }
    return wetness_submitted;
}

void c_wet_renderer::setup_wetness_constants_special_objects(long player_window_index, e_wet_renderer_special_object_type object_type)
{
    assert_tag_debug_untracked_jul_11_2011(208, VALID_INDEX(object_type, k_wet_renderer_special_object_type_count));

    vector4d constants;
    constants.i = constants.j = constants.k = constants.l = 1.0f;
    if (VALID_INDEX(player_window_index, k_maximum_player_window_count) && is_wetness_enabled())
    {
        s_rain_parameters const & rain_parameters = c_player_view::g_current_view_rain_parameters;
        constants.i = (&rain_parameters.wetness_reflectivity)[object_type] * g_rain_wetness_coefficient + (1.0f - g_rain_wetness_coefficient);
        constants.j = constants.i;
    }
    constants.j *= 1.3f * c_rasterizer_states::g_current_exposure.i;
    c_rasterizer_shaders::set_pixel_shader_constant(k_wetness_pixel_shader_constant_register, 1, &constants);
}

void c_wet_renderer::setup_wetness_rendering(long player_window_index)
{
    bool wetness_submitted = false;
    int enabled = is_wetness_enabled();
    if (!(VALID_INDEX(player_window_index, k_maximum_player_window_count) ? 1 : 0))
    {
        enabled = 0;
    }
    c_rasterizer_shaders::set_pixel_shader_constant_bool(k_wetness_enabled_shader_constant_bool_register, 1, &enabled);
    if (!g_managed_dll)
    {
        c_rasterizer_shaders::set_vertex_shader_constant_bool(k_wetness_enabled_shader_constant_bool_register, 1, &enabled);
    }
    if (enabled)
    {
        wetness_submitted = submit_wetness_constants_and_textures();
    }
    if (!wetness_submitted)
    {
        enabled = 0;
        c_rasterizer_shaders::set_pixel_shader_constant_bool(k_wetness_enabled_shader_constant_bool_register, 1, &enabled);
        if (!g_managed_dll)
        {
            c_rasterizer_shaders::set_vertex_shader_constant_bool(k_wetness_enabled_shader_constant_bool_register, 1, &enabled);
        }
    }
}

void c_wet_renderer::disable_wetness_rendering(void)
{
    int enabled = 0;
    c_rasterizer_shaders::set_pixel_shader_constant_bool(k_wetness_enabled_shader_constant_bool_register, 1, &enabled);
    if (!g_managed_dll)
    {
        c_rasterizer_shaders::set_vertex_shader_constant_bool(k_wetness_enabled_shader_constant_bool_register, 1, &enabled);
    }
}

void c_wet_renderer::update_wetness_for_one_object(float wetness_scale, float rain_scale)
{
    g_object_wetness_scale = wetness_scale;
    g_object_rain_scale = rain_scale;
}

void c_wet_renderer::restore_wetness_for_one_object(void)
{
    g_object_wetness_scale = 1.0f;
    g_object_rain_scale = 1.0f;
}

void c_wet_renderer::disable_vertex_wetness_control_by_texture(void)
{
    vector4d constants;
    constants.i = 0.0f;
    constants.j = 0.0f;
    constants.k = 0.0f;
    constants.l = -1.0f;
    c_rasterizer_shaders::set_vertex_shader_constant(k_vertex_wetness_control_shader_constant_register, 1, &constants);
}

void c_wet_renderer::set_vertex_wetness_control_by_texture(s_tag_reference const * texture_reference, long mip_or_scale)
{
    bool enabled = false;
    if (!g_transparent_rendering_in_progress)
    {
        long bitmap_index = texture_reference->index;
        if (bitmap_index != NONE)
        {
            c_rasterizer_texture_ref texture_ref;
            if (bitmap_group_get_bitmap_hardware_format(bitmap_index, 0, &texture_ref))
            {
                c_rasterizer_samplers::set_vertex_sampler_texture(k_vertex_wetness_control_sampler_index, texture_ref);
                c_rasterizer_samplers::set_vertex_sampler_address_mode(k_vertex_wetness_control_sampler_index, _sampler_address_clamp);
                c_rasterizer_samplers::set_vertex_sampler_filter_mode(k_vertex_wetness_control_sampler_index, _sampler_filter_point);

                long width;
                long height;
                texture_ref.get_width_height(0, &width, &height);

                vector4d constants;
                constants.i = static_cast<float>(width);
                constants.j = static_cast<float>(mip_or_scale);
                constants.k = 0.0f;
                constants.l = 1.0f;
                c_rasterizer_shaders::set_vertex_shader_constant(k_vertex_wetness_control_shader_constant_register, 1, &constants);
                enabled = true;
            }
        }
    }
    if (!enabled)
    {
        disable_vertex_wetness_control_by_texture();
    }
}

void c_wet_renderer::render_full_screen_wet_effect(void)
{
}

/* ---------- private code */
