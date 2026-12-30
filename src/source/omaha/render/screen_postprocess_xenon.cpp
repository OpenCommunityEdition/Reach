/* ---------- headers */

#include "omaha\render\screen_postprocess_xenon.h"

#include <math.h>
#include <string.h>
#include <xtl.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "graphicslib\render_globals.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\screen_effect.h"
#include "omaha\game\game_globals.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\main\console.h"
#include "omaha\main\main_render.h"
#include "omaha\main\main_screenshot.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_hue_saturation.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\render\camera_fx_settings.h"
#include "omaha\render\depth_of_field.h"
#include "omaha\render\render_blurs.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_lightmap_shadows.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static float const k_4x4_downsample_source_variance = 2.5f;

static vector4d const k_fixed_gaussian_taps[5] =
{
    { 0.5f, -4.1f, 0.01953125f, 0.0f },
    { 0.5f, -2.3f, 0.234375f,   0.0f },
    { 0.5f, -0.5f, 0.4921875f,  0.0f },
    { 0.5f,  1.3f, 0.234375f,   0.0f },
    { 0.5f,  3.1f, 0.01953125f, 0.0f },
};

/* ---------- definitions */

extern bool chud_contain_turbulence;
extern void random_seed_debug(unsigned long * seed, char const * type, char const * purpose, char const * file, unsigned long line);

/* ---------- prototypes */

void set_surface_as_texture_default_black(long sampler_index, e_surface surface);
void set_surface_as_texture_with_default(long sampler_index, e_surface surface, c_rasterizer_texture_ref default_texture);
void calculate_gaussian_kernel(float * kernel, long kernel_size, float center, float sigma);
void calculate_taps_from_kernel(float * kernel, vector4d * taps, long tap_count, bool horizontal, float secondary_offset);
e_surface get_splitscreen_res_surface(e_surface surface, e_splitscreen_res splitscreen_res);

/* ---------- globals */

c_screen_postprocess::s_settings c_screen_postprocess::x_settings_internal =
{
    {
        1, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 1,
        0, 0, 0, 1,
        0, 0, 0, 1,
        0, 0, 0, 1,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        63, 128, 0, 0,
        1, 1, 0, 0,
        63, 128, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
    }
};

c_screen_postprocess::s_settings c_screen_postprocess::x_editable_settings = c_screen_postprocess::x_settings_internal;
c_screen_postprocess::s_settings const *const c_screen_postprocess::x_settings = &c_screen_postprocess::x_settings_internal;

/* ---------- private helpers */

#define POSTPROCESS_SETTINGS (reinterpret_cast<s_screen_postprocess_settings const *>(c_screen_postprocess::x_settings))
#define FX_VALUES_LAYOUT(fx) (reinterpret_cast<s_camera_fx_values_layout *>(&(fx)))

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\screen_postprocess_xenon.cpp"

void render_debug_video_mode(void)
{
    D3DDISPLAYMODE display_mode;
    c_rasterizer::get_device()->GetDisplayMode(0, &display_mode);
    output_message(
        "%d x %d [%d Hz] Mode: 0x%x",
        display_mode.Width,
        display_mode.Height,
        display_mode.RefreshRate,
        display_mode.Format);
}

c_rasterizer_texture_ref::c_rasterizer_texture_ref(long datum_index)
{
    m_datum_index = datum_index;
}

c_player_view * c_player_view::get_current(void)
{
    return x_current_player_view;
}

void c_surface::resolve(c_rasterizer_texture_ref texture, long index)
{
    c_surface::resolve(texture, index, NULL, 0, 0);
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_global_definitions.h"

c_rasterizer_texture_ref const c_rasterizer_globals::get_default_texture_rasterizer_texture_ref(long index) const
{
    s_tag_reference const * bitmap_ref = get_default_texture_ref(index);
    vassert_tag_debug_untracked_jul_11_2011(411, bitmap_ref->index != NONE, "undefined default bitmap in rasterizer_globals");
    bool success;
    c_rasterizer_texture_ref result;
    success = bitmap_group_get_bitmap_hardware_format(bitmap_ref->index, 0, &result);
    vassert_tag_debug_untracked_jul_11_2011(417, success, "default bitmap does not have a hardware texture!");
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

void c_screen_postprocess::restore_surface_to_EDRAM(
    e_surface surface,
    long explicit_shader_index)
{
    if (c_rasterizer_shaders::set_explicit_shaders(
        explicit_shader_index,
        static_cast<e_vertex_type>(7),
        static_cast<e_transfer_vector_vertex_types>(0),
        _entry_point_default))
    {
        c_surface::set_possibly_stale_surface_as_texture(0, surface);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);
        c_surface::set_resolve_surface(0, surface);

        vector4d pixel_size;
        pixel_size.i = static_cast<float>(1.0 / c_surface::get_surface_width(surface));
        pixel_size.j = static_cast<float>(1.0 / c_surface::get_surface_height(surface));
        pixel_size.k = pixel_size.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &pixel_size);

        vector4d scale;
        scale.i = 1.0f;
        scale.j = 1.0f;
        scale.k = 1.0f;
        scale.l = 1.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);

        c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
            c_surface::get_surface_width(surface),
            c_surface::get_surface_height(surface));

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
    }
}

void c_screen_postprocess::blit(
    long explicit_shader_index,
    e_surface source_surface,
    e_surface destination_surface,
    e_sampler_filter_mode filter_mode,
    e_sampler_address_mode address_mode,
    float scale_r,
    float scale_g,
    float scale_b,
    float scale_a,
    real_rectangle2d const * source_texture_rect,
    real_rectangle2d const * dest_texture_rect)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "blit");

    assert_tag_debug_untracked_jul_11_2011(161, source_texture_rect);
    assert_tag_debug_untracked_jul_11_2011(162, dest_texture_rect);

    c_surface::set_surface_as_texture(0, source_surface);
    c_rasterizer_samplers::set_sampler_address_mode(0, address_mode);
    c_rasterizer_samplers::set_sampler_filter_mode(0, filter_mode);
    c_surface::set(0, destination_surface);

    if (c_rasterizer_shaders::set_explicit_shaders(
        explicit_shader_index,
        static_cast<e_vertex_type>(7),
        static_cast<e_transfer_vector_vertex_types>(0),
        _entry_point_default))
    {
        vector4d pixel_size;
        pixel_size.i = static_cast<float>(1.0 / c_surface::get_surface_width(source_surface));
        pixel_size.j = static_cast<float>(1.0 / c_surface::get_surface_height(source_surface));
        pixel_size.k = pixel_size.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &pixel_size);

        vector4d scale;
        scale.i = scale_r;
        scale.j = scale_g;
        scale.k = scale_b;
        scale.l = scale_a;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);

        c_rasterizer_dynamic_geometry::draw_screen_quad_with_texture_transform(
            c_surface::get_surface_width(destination_surface),
            c_surface::get_surface_height(destination_surface),
            dest_texture_rect,
            source_texture_rect);

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
    }

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::paint(
    long explicit_shader_index,
    e_surface destination_surface,
    long color,
    real_rectangle2d const * bounds)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "paint");

    c_surface::set(0, destination_surface);
    c_surface::set(1, _surface_disable);

    if (c_rasterizer_shaders::set_explicit_shaders(
        explicit_shader_index,
        static_cast<e_vertex_type>(7),
        static_cast<e_transfer_vector_vertex_types>(0),
        _entry_point_default))
    {
        vector4d color_vector;
        color_vector.l = (static_cast<float>((color >> 24) & 0xFF) / 255.0f) / 32.0f;
        color_vector.i = (static_cast<float>((color >> 16) & 0xFF) / 255.0f) / 32.0f;
        color_vector.j = (static_cast<float>((color >> 8) & 0xFF) / 255.0f) / 32.0f;
        color_vector.k = (static_cast<float>(color & 0xFF) / 255.0f) / 32.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &color_vector);

        if (bounds != NULL)
        {
            c_rasterizer_dynamic_geometry::draw_screen_quad_with_texture_transform(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface),
                bounds,
                bounds);
        }
        else
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface));
        }

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
    }

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::paint_depth_only(
    long explicit_shader_index,
    e_surface destination_surface,
    real_rectangle2d const * bounds)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "paint_depth_only");

    if (c_rasterizer_shaders::set_explicit_shaders(
        explicit_shader_index,
        static_cast<e_vertex_type>(7),
        static_cast<e_transfer_vector_vertex_types>(0),
        _entry_point_default))
    {
        c_rasterizer_shaders::set_pixel_shader(NULL, _entry_point_default);

        if (bounds != NULL)
        {
            c_rasterizer_dynamic_geometry::draw_screen_quad_with_texture_transform(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface),
                bounds,
                bounds);
        }
        else
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface));
        }

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
    }

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::copy_explicit(
    long explicit_shader_index,
    c_rasterizer_texture_ref source_texture,
    D3DSurface * destination_surface,
    e_sampler_filter_mode filter_mode,
    e_sampler_address_mode address_mode,
    float scale_r,
    float scale_g,
    float scale_b,
    float scale_a,
    real_rectangle2d const * bounds)
{
    char event_name[200];
    if (render_debug_pix_events)
    {
        csnzprintf(
            event_name,
            sizeof(event_name),
            "copy: %d (%s)",
            explicit_shader_index,
            c_rasterizer_globals::get_explicit_shader_name(explicit_shader_index));
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], event_name);
    }

    c_rasterizer_samplers::set_sampler_texture(0, source_texture);
    c_rasterizer_samplers::set_sampler_address_mode(0, address_mode);
    c_rasterizer_samplers::set_sampler_filter_mode(0, filter_mode);
    c_surface::set(0, destination_surface, false);
    c_surface::set(1, _surface_disable);

    if (c_rasterizer_shaders::set_explicit_shaders(
        explicit_shader_index,
        static_cast<e_vertex_type>(7),
        static_cast<e_transfer_vector_vertex_types>(0),
        _entry_point_default))
    {
        D3DSURFACE_DESC desc;
        vector4d scale;
        long height;
        long source_width;
        vector4d pixel_size;

        source_texture.get_width_height(0, &source_width, &height);

        pixel_size.i = 1.0f / static_cast<float>(source_width);
        pixel_size.j = 1.0f / static_cast<float>(height);
        pixel_size.k = pixel_size.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &pixel_size);

        scale.i = scale_r;
        scale.j = scale_g;
        scale.k = scale_b;
        scale.l = scale_a;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);

        destination_surface->GetDesc(&desc);
        if (bounds != NULL)
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad_with_texture_xform(
                desc.Width,
                desc.Height,
                bounds);
        }
        else
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
                desc.Width,
                desc.Height);
        }

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
    }

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::copy(
    long explicit_shader_index,
    e_surface source_surface,
    e_surface destination_surface,
    e_sampler_filter_mode filter_mode,
    e_sampler_address_mode address_mode,
    float scale_r,
    float scale_g,
    float scale_b,
    float scale_a,
    real_rectangle2d const * bounds)
{
    char event_name[200];
    if (render_debug_pix_events)
    {
        csnzprintf(
            event_name,
            sizeof(event_name),
            "copy: %d (%s)",
            explicit_shader_index,
            c_rasterizer_globals::get_explicit_shader_name(explicit_shader_index));
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], event_name);
    }

    c_surface::set_surface_as_texture(0, source_surface);
    c_rasterizer_samplers::set_sampler_address_mode(0, address_mode);
    c_rasterizer_samplers::set_sampler_filter_mode(0, filter_mode);
    c_surface::set(0, destination_surface);
    c_surface::set(1, _surface_disable);

    if (c_rasterizer_shaders::set_explicit_shaders(
        explicit_shader_index,
        static_cast<e_vertex_type>(7),
        static_cast<e_transfer_vector_vertex_types>(0),
        _entry_point_default))
    {
        vector4d pixel_size;
        pixel_size.i = 1.0f / static_cast<float>(c_surface::get_surface_width(source_surface));
        pixel_size.j = 1.0f / static_cast<float>(c_surface::get_surface_height(source_surface));
        pixel_size.k = pixel_size.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &pixel_size);

        vector4d scale;
        scale.i = scale_r;
        scale.j = scale_g;
        scale.k = scale_b;
        scale.l = scale_a;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);

        if (bounds != NULL)
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad_with_texture_xform(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface),
                bounds);
        }
        else
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface));
        }

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
    }

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::copy_entry_point(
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
    real_rectangle2d const * bounds)
{
    char event_name[200];
    if (render_debug_pix_events)
    {
        csnzprintf(
            event_name,
            sizeof(event_name),
            "copy: %d (%s)",
            explicit_shader_index,
            c_rasterizer_globals::get_explicit_shader_name(explicit_shader_index));
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], event_name);
    }

    c_surface::set_surface_as_texture(0, source_surface);
    c_rasterizer_samplers::set_sampler_address_mode(0, address_mode);
    c_rasterizer_samplers::set_sampler_filter_mode(0, filter_mode);
    c_surface::set(0, destination_surface);
    c_surface::set(1, _surface_disable);

    if (c_rasterizer_shaders::set_explicit_shaders(
        explicit_shader_index,
        static_cast<e_vertex_type>(7),
        static_cast<e_transfer_vector_vertex_types>(0),
        static_cast<e_entry_point>(entry_point)))
    {
        vector4d pixel_size;
        pixel_size.i = static_cast<float>(1.0 / c_surface::get_surface_width(source_surface));
        pixel_size.j = static_cast<float>(1.0 / c_surface::get_surface_height(source_surface));
        pixel_size.k = pixel_size.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &pixel_size);

        vector4d scale;
        scale.i = scale_r;
        scale.j = scale_g;
        scale.k = scale_b;
        scale.l = scale_a;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);

        if (bounds != NULL)
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad_with_texture_xform(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface),
                bounds);
        }
        else
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface));
        }

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
    }

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::apply_binary_op_ex(
    long explicit_shader_index,
    e_surface source_surface_a,
    e_surface source_surface_b,
    e_surface destination_surface,
    e_sampler_filter_mode filter_mode,
    e_sampler_address_mode address_mode,
    float scale_r,
    float scale_g,
    float scale_b,
    float scale_a,
    real_rectangle2d const * bounds)
{
    char event_name[200];
    if (render_debug_pix_events)
    {
        csnzprintf(
            event_name,
            sizeof(event_name),
            "binary op: %d (%s)",
            explicit_shader_index,
            c_rasterizer_globals::get_explicit_shader_name(explicit_shader_index));
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], event_name);
    }

    set_surface_as_texture_default_black(0, source_surface_a);
    c_rasterizer_samplers::set_sampler_address_mode(0, address_mode);
    c_rasterizer_samplers::set_sampler_filter_mode(0, filter_mode);

    set_surface_as_texture_default_black(1, source_surface_b);
    c_rasterizer_samplers::set_sampler_address_mode(1, address_mode);
    c_rasterizer_samplers::set_sampler_filter_mode(1, filter_mode);

    c_surface::set(0, destination_surface);

    if (c_rasterizer_shaders::set_explicit_shaders(
        explicit_shader_index,
        static_cast<e_vertex_type>(7),
        static_cast<e_transfer_vector_vertex_types>(0),
        _entry_point_default))
    {
        vector4d pixel_size;
        pixel_size.i = static_cast<float>(1.0 / c_surface::get_surface_width(source_surface_a));
        pixel_size.j = static_cast<float>(1.0 / c_surface::get_surface_height(source_surface_a));
        pixel_size.k = pixel_size.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &pixel_size);

        vector4d scale;
        scale.i = scale_r;
        scale.j = scale_g;
        scale.k = scale_b;
        scale.l = scale_a;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);

        if (bounds != NULL)
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad_with_texture_xform(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface),
                bounds);
        }
        else
        {
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
                c_surface::get_surface_width(destination_surface),
                c_surface::get_surface_height(destination_surface));
        }

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
        c_rasterizer_samplers::set_sampler_texture(1, c_rasterizer_texture_ref(NONE));
    }

    RASTERIZER_PIX_END_EVENT();
}

void set_surface_as_texture_default_black(long sampler_index, e_surface surface)
{
    if (surface != _surface_disable)
    {
        c_surface::set_surface_as_texture(sampler_index, surface);
    }
    else
    {
        c_rasterizer_globals * rasterizer_globals =
            (scenario_get_game_globals()->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index))
            : NULL;
        c_rasterizer_samplers::set_sampler_texture(
            sampler_index,
            rasterizer_globals->get_default_texture_rasterizer_texture_ref(5));
    }
}

void c_screen_postprocess::apply_trinary_op(
    long explicit_shader_index,
    e_surface source_surface_a,
    e_surface source_surface_b,
    e_surface source_surface_c,
    long default_texture_index,
    e_surface destination_surface,
    float scale_r,
    float scale_g,
    float scale_b,
    float scale_a)
{
    c_rasterizer_globals * rasterizer_globals =
        (scenario_get_game_globals()->rasterizer_globals.index != NONE)
        ? static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index))
        : NULL;
    bool valid;
    c_rasterizer_texture_ref default_texture =
        rasterizer_globals->get_default_texture_rasterizer_texture_ref(default_texture_index);

    set_surface_as_texture_with_default(0, source_surface_a, default_texture);
    c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);

    set_surface_as_texture_with_default(1, source_surface_b, default_texture);
    c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_point);

    set_surface_as_texture_with_default(2, source_surface_c, default_texture);
    c_rasterizer_samplers::set_sampler_address_mode(2, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(2, _sampler_filter_point);

    c_surface::set(0, destination_surface);

    valid = false;
    if (explicit_shader_index >= 0)
    {
        valid = c_rasterizer_shaders::set_explicit_shaders(
            explicit_shader_index,
            static_cast<e_vertex_type>(7),
            static_cast<e_transfer_vector_vertex_types>(0),
            _entry_point_default);
    }

    if (valid)
    {
        vector4d pixel_size;
        pixel_size.i = static_cast<float>(1.0 / c_surface::get_surface_width(source_surface_a));
        pixel_size.j = static_cast<float>(1.0 / c_surface::get_surface_height(source_surface_a));
        pixel_size.k = pixel_size.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &pixel_size);

        vector4d scale;
        scale.i = scale_r;
        scale.j = scale_g;
        scale.k = scale_b;
        scale.l = scale_a;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);

        c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
            c_surface::get_surface_width(destination_surface),
            c_surface::get_surface_height(destination_surface));

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
        c_rasterizer_samplers::set_sampler_texture(1, c_rasterizer_texture_ref(NONE));
    }
}

void set_surface_as_texture_with_default(
    long sampler_index,
    e_surface surface,
    c_rasterizer_texture_ref default_texture)
{
    if (surface == _surface_disable)
    {
        c_rasterizer_samplers::set_sampler_texture(sampler_index, default_texture);
    }
    else
    {
        c_surface::set_surface_as_texture(sampler_index, surface);
    }
}

void calculate_gaussian_kernel(
    float * kernel,
    long kernel_size,
    float center,
    float sigma)
{
    long index;
    if (sigma < k_real_epsilon)
    {
        memset(kernel, 0, sizeof(float) * kernel_size);
        index = static_cast<long>(center);
        index = ((index > 0 ? index : 0) < (kernel_size - 1))
            ? (index > 0 ? index : 0)
            : (kernel_size - 1);
        kernel[index] = 1.0f;
        return;
    }

    float exp_scale;
    float total;
    float amplitude;
    amplitude = static_cast<float>(1.0 / (sigma * sqrt(6.283185307179586)));
    exp_scale = 1.0f / (2.0f * (sigma * sigma));
    total = 0.0f;

    for (long i = 0; i < kernel_size; i++)
    {
        float offset = static_cast<float>(i) - center;
        float val = amplitude * exp(-(offset * offset) * exp_scale);
        kernel[i] = val;
        total += val;
    }

    float scale_factor = 1.0f / total;
    for (long j = 0; j < kernel_size; j++)
    {
        kernel[j] *= scale_factor;
    }
}

void calculate_taps_from_kernel(
    float * kernel,
    vector4d * taps,
    long tap_count,
    bool horizontal,
    float secondary_offset)
{
    for (long i = 0; i < tap_count; i++)
    {
        long index = 2 * i;
        float total_weight = kernel[index] + kernel[index + 1];
        float offset = (total_weight > 0.0f)
            ? ((static_cast<float>(index) - 4.0f) - (kernel[index] / total_weight))
            : 0.5f;

        taps[i].i = horizontal ? offset : secondary_offset;
        taps[i].j = horizontal ? secondary_offset : offset;
        taps[i].k = total_weight;
        taps[i].l = 0.0f;
    }
}

void c_screen_postprocess::gaussian_blur_explicit(
    c_rasterizer_texture_ref source_texture,
    D3DSurface * destination_surface,
    float horizontal_sigma,
    float vertical_sigma)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "gaussian_blur");

    float horizontal_variance = horizontal_sigma * horizontal_sigma;
    float vertical_variance = vertical_sigma * vertical_sigma;
    float kernel[10];
    vector4d kernel_taps[5];

    if (horizontal_variance > 1.0f)
    {
        calculate_gaussian_kernel(kernel, 10, 4.5f, sqrt(horizontal_variance - 0.25f));
    }
    else
    {
        calculate_gaussian_kernel(kernel + 1, 9, 4.0f, horizontal_sigma);
        kernel[0] = 0.0f;
    }

    calculate_taps_from_kernel(kernel, kernel_taps, 5, true, (vertical_variance > 1.0f) ? 0.5f : 0.0f);
    c_rasterizer_shaders::set_pixel_shader_constant(3, 5, kernel_taps);
    copy_explicit(
        34,
        source_texture,
        destination_surface,
        _sampler_filter_bilinear,
        _sampler_address_clamp,
        1.0f,
        1.0f,
        1.0f,
        1.0f,
        NULL);
    c_surface::resolve(source_texture, 0);

    if (vertical_variance != horizontal_variance)
    {
        if (vertical_variance > 1.0f)
        {
            calculate_gaussian_kernel(kernel, 10, 4.5f, sqrt(vertical_variance - 0.25f));
        }
        else
        {
            calculate_gaussian_kernel(kernel + 1, 9, 4.0f, vertical_sigma);
            kernel[0] = 0.0f;
        }
    }

    calculate_taps_from_kernel(kernel, kernel_taps, 5, false, (horizontal_variance > 1.0f) ? 0.5f : 0.0f);
    c_rasterizer_shaders::set_pixel_shader_constant(3, 5, kernel_taps);
    copy_explicit(
        34,
        source_texture,
        destination_surface,
        _sampler_filter_bilinear,
        _sampler_address_clamp,
        1.0f,
        1.0f,
        1.0f,
        1.0f,
        NULL);

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::gaussian_blur(
    e_surface source_surface,
    e_surface scratch_surface,
    float horizontal_sigma,
    float vertical_sigma)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "gaussian_blur");

    float horizontal_variance = horizontal_sigma * horizontal_sigma;
    float vertical_variance = vertical_sigma * vertical_sigma;
    float kernel[10];
    vector4d kernel_taps[5];

    if (horizontal_variance > 1.0f)
    {
        calculate_gaussian_kernel(kernel, 10, 4.5f, sqrt(horizontal_variance - 0.25f));
    }
    else
    {
        calculate_gaussian_kernel(kernel + 1, 9, 4.0f, horizontal_sigma);
        kernel[0] = 0.0f;
    }

    calculate_taps_from_kernel(kernel, kernel_taps, 5, true, (vertical_variance > 1.0f) ? 0.5f : 0.0f);
    c_rasterizer_shaders::set_pixel_shader_constant(3, 5, kernel_taps);
    copy(
        34,
        source_surface,
        scratch_surface,
        _sampler_filter_bilinear,
        _sampler_address_clamp,
        1.0f,
        1.0f,
        1.0f,
        1.0f,
        NULL);
    c_surface::resolve(scratch_surface, 0);

    if (vertical_variance != horizontal_variance)
    {
        if (vertical_variance > 1.0f)
        {
            calculate_gaussian_kernel(kernel, 10, 4.5f, sqrt(vertical_variance - 0.25f));
        }
        else
        {
            calculate_gaussian_kernel(kernel + 1, 9, 4.0f, vertical_sigma);
            kernel[0] = 0.0f;
        }
    }

    calculate_taps_from_kernel(kernel, kernel_taps, 5, false, (horizontal_variance > 1.0f) ? 0.5f : 0.0f);
    c_rasterizer_shaders::set_pixel_shader_constant(3, 5, kernel_taps);
    copy(
        34,
        scratch_surface,
        source_surface,
        _sampler_filter_bilinear,
        _sampler_address_clamp,
        1.0f,
        1.0f,
        1.0f,
        1.0f,
        NULL);

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::gaussian_blur_arbitrary(
    e_surface source_surface,
    e_surface scratch_surface,
    float horizontal_sigma,
    float vertical_sigma)
{
    float current_x = 0.0f;
    float accum_y = 0.0f;
    float target_x = horizontal_sigma * horizontal_sigma;
    float target_y = vertical_sigma * vertical_sigma;

    while ((current_x + k_4x4_downsample_source_variance) < target_x &&
        (accum_y + k_4x4_downsample_source_variance) < target_y)
    {
        gaussian_blur_fixed(source_surface, scratch_surface, 1.0f, 1.0f, 1.0f, 1.0f);
        c_surface::resolve(source_surface, 0);
        current_x += k_4x4_downsample_source_variance;
        accum_y += k_4x4_downsample_source_variance;
    }

    while (current_x < target_x || accum_y < target_y)
    {
        float step_h = ((target_x - current_x) < k_4x4_downsample_source_variance)
            ? (target_x - current_x)
            : k_4x4_downsample_source_variance;
        float step_v = ((target_y - accum_y) < k_4x4_downsample_source_variance)
            ? (target_y - accum_y)
            : k_4x4_downsample_source_variance;

        gaussian_blur(source_surface, scratch_surface, sqrt(step_h), sqrt(step_v));
        c_surface::resolve(source_surface, 0);
        current_x += step_h;
        accum_y += step_v;
    }
}

void c_screen_postprocess::gaussian_blur_fixed(
    e_surface source_surface,
    e_surface scratch_surface,
    float scale_r,
    float scale_g,
    float scale_b,
    float scale_a)
{
    copy(
        11,
        source_surface,
        scratch_surface,
        _sampler_filter_bilinear,
        _sampler_address_clamp,
        1.0f,
        1.0f,
        1.0f,
        1.0f,
        NULL);
    c_surface::resolve(scratch_surface, 0);
    c_rasterizer_shaders::set_pixel_shader_constant(3, 5, k_fixed_gaussian_taps);
    copy(
        34,
        scratch_surface,
        source_surface,
        _sampler_filter_bilinear,
        _sampler_address_clamp,
        scale_r,
        scale_g,
        scale_b,
        scale_a,
        NULL);
}

void c_screen_postprocess::blur_surface_explicit(
    float horizontal_sigma,
    float vertical_sigma,
    c_rasterizer_texture_ref source_texture,
    D3DSurface * intermediate_surface,
    c_rasterizer_texture_ref intermediate_texture,
    D3DSurface * destination_surface,
    c_rasterizer_texture_ref destination_texture)
{
    copy_explicit(
        39,
        source_texture,
        intermediate_surface,
        _sampler_filter_bilinear,
        _sampler_address_clamp,
        1.0f,
        1.0f,
        1.0f,
        1.0f,
        NULL);
    c_surface::resolve(intermediate_texture, 0);
    gaussian_blur_explicit(intermediate_texture, destination_surface, horizontal_sigma, vertical_sigma);
    c_surface::resolve(destination_texture, 0);
}

e_surface c_screen_postprocess::blur_display(
    float horizontal_sigma,
    float vertical_sigma,
    e_surface destination_surface)
{
    e_surface current_surface = c_surface::get(0);
    if (current_surface == _surface_display)
    {
        e_surface source_surface = static_cast<e_surface>(33);
        c_player_view * player_view = c_player_view::get_current();
        if (player_view != NULL &&
            reinterpret_cast<c_player_view::s_postprocess_view_access *>(player_view)->m_override_surface != _surface_disable)
        {
            source_surface = static_cast<e_surface>(
                reinterpret_cast<c_player_view::s_postprocess_view_access *>(player_view)->m_override_surface);
        }

        c_surface::resolve(source_surface, 0);
        copy(
            39,
            source_surface,
            destination_surface,
            _sampler_filter_bilinear,
            _sampler_address_clamp,
            1.0f,
            1.0f,
            1.0f,
            1.0f,
            NULL);
        c_surface::resolve(destination_surface, 0);
        gaussian_blur(destination_surface, destination_surface, horizontal_sigma, vertical_sigma);
        c_surface::resolve(destination_surface, 0);
    }
    else
    {
        static bool warned = false;
        if (!warned)
        {
            dwarn("You're calling blur_display when no display has been rendered");
        }
    }

    return destination_surface;
}

void spike_blur(
    e_surface source_surface,
    e_surface destination_surface,
    float angle_degrees,
    float scale_r,
    float scale_g,
    float scale_b,
    float scale_a)
{
    (void)source_surface;
    (void)destination_surface;

    angle_degrees += 270.0f;
    angle_degrees += 180.0f;
    long side = ((static_cast<long>(((angle_degrees * 2.0f) / 180.0) + 0.5) & 3) + 4) & 3;

    float dx = 0.0f;
    float dy = 0.0f;
    float attenuation = 0.0f;

    if ((side & 1) == 0)
    {
        float radians = (angle_degrees * 3.1415927f) / 180.0f;
        float sign = static_cast<float>((side == 0) ? 1 : -1);
        dx = (sign * scale_a) * tan(radians);
        dy = sign * scale_a;
        attenuation = static_cast<float>(scale_a * fabs(1.0 / cos(radians)));
    }
    else
    {
        angle_degrees += 90.0f;
        float radians = (angle_degrees * 3.1415927f) / 180.0f;
        float sign = static_cast<float>((side == 1) ? 1 : -1);
        dx = sign * scale_a;
        dy = (-sign * scale_a) * tan(radians);
        attenuation = static_cast<float>(scale_a * fabs(1.0 / cos(radians)));
    }

    scale_r = pow(scale_r, attenuation);
    scale_g = pow(scale_g, attenuation);
    scale_b = pow(scale_b, attenuation);
}

bool c_screen_postprocess::postprocess_final_composite(
    long explicit_shader_index,
    e_surface destination_surface,
    e_surface bloom_surface,
    float bloom_fade,
    bool use_tone_curve,
    bool apply_antialias,
    bool apply_depth_of_field,
    float z_near,
    float z_far,
    float bright_noise,
    float dark_noise,
    short_rectangle2d const * scissor_rect,
    vector4d * screen_transform,
    s_observer_depth_of_field const * observer_dof)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "final_composite");

    long entry_point = _entry_point_default;
    c_surface::set(0, destination_surface);

    s_screen_blur_state * blur = screenshot_allow_antialias_blur()
        ? reinterpret_cast<s_screen_blur_state *>(reinterpret_cast<unsigned char *>(c_player_view::get_current()) + 0x3A8)
        : NULL;
    bool restore_antialias_frame = false;

    if (blur != NULL && (blur->m_this_frame.antialias_save_frame || blur->m_this_frame.antialias_blur))
    {
        if (blur->m_this_frame.antialias_save_frame)
        {
            entry_point = blur->m_this_frame.antialias_offset ? 5 : 1;
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1103, blur->m_this_frame.antialias_blur, "blur->m_this_frame.antialias_save_frame");
            assert_tag_debug_untracked_jul_11_2011(1104, !blur->m_this_frame.antialias_offset);
            entry_point = 11;
        }

        restore_antialias_frame = true;
        c_surface::set(0, _surface_display);
        c_surface::set(1, static_cast<e_surface>(39));
        c_surface::set_possibly_stale_surface_as_texture(6, static_cast<e_surface>(39));
        c_rasterizer_samplers::set_sampler_address_mode(6, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(6, _sampler_filter_point);

        vector4d antialias_rect;
        if (blur->m_this_frame.antialias_save_frame)
        {
            antialias_rect.i = 0.5f;
            antialias_rect.j = 0.5f;
        }
        else
        {
            antialias_rect.i = 0.0f;
            antialias_rect.j = 1.0f;
        }
        antialias_rect.k = 0.0f;
        antialias_rect.l = 1.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &antialias_rect);
    }

    if (c_rasterizer_shaders::set_explicit_shaders(
        explicit_shader_index,
        static_cast<e_vertex_type>(7),
        static_cast<e_transfer_vector_vertex_types>(0),
        static_cast<e_entry_point>(entry_point)))
    {
        c_rasterizer_globals * render_globals =
            (scenario_get_game_globals()->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index))
            : NULL;

        c_rasterizer_shaders::set_vertex_shader_constant(151, 1, screen_transform);

        vector4d film_grain;
        long frame_id;
        vector4d noise_xform;
        c_rasterizer_texture_ref default_grain_texture =
            render_globals->get_default_texture_rasterizer_texture_ref(15);
        c_rasterizer_samplers::set_sampler_texture(7, default_grain_texture);
        c_rasterizer_samplers::set_sampler_address_mode(7, _sampler_address_wrap);
        c_rasterizer_samplers::set_sampler_filter_mode(7, _sampler_filter_point);

        long texture_h = 0;
        long bitmap_width;
        default_grain_texture.get_width_height(0, &bitmap_width, &texture_h);

        noise_xform.i = static_cast<float>(c_surface::get_surface_width(_surface_accum_LDR)) / static_cast<float>(bitmap_width);
        noise_xform.j = static_cast<float>(c_surface::get_surface_height(_surface_accum_LDR)) / static_cast<float>(texture_h);
        noise_xform.k = _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1167);
        noise_xform.l = _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1168);

        frame_id = c_render_globals::get_frame_index();
        noise_xform.k = (static_cast<float>(frame_id & 2) * 0.5f + noise_xform.k) * 0.5f;
        noise_xform.l = (static_cast<float>((frame_id + 1) & 2) * 0.5f + noise_xform.l) * 0.5f;
        c_rasterizer_shaders::set_vertex_shader_constant(150, 1, &noise_xform);

        film_grain.i = 2.0f * bright_noise;
        film_grain.j = dark_noise;
        film_grain.k = 1.0f - bright_noise;
        film_grain.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(136, 1, &film_grain);

        c_rasterizer_states::set_scissor_rect(scissor_rect);

        if ((POSTPROCESS_SETTINGS->m_accum & 1) != 0)
        {
            c_surface::set_surface_as_texture(0, c_surface::get_surface_accum_LDR(false));
        }
        else
        {
            c_rasterizer_samplers::set_sampler_texture(0, render_globals->get_default_texture_rasterizer_texture_ref(5));
        }
        c_rasterizer_samplers::set_sampler_texture(1, render_globals->get_default_texture_rasterizer_texture_ref(5));

        if (POSTPROCESS_SETTINGS->m_accum_filter == 0)
        {
            c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);
            c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_point);
        }
        else
        {
            c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_bilinear);
            c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_bilinear);
        }

        set_surface_as_texture_default_black(2, bloom_surface);
        c_rasterizer_samplers::set_sampler_address_mode(2, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(2, _sampler_filter_bilinear);

        vector4d pixel_size;
        pixel_size.i = static_cast<float>(1.0 / c_surface::get_surface_width(static_cast<e_surface>(43)));
        pixel_size.j = static_cast<float>(1.0 / c_surface::get_surface_height(static_cast<e_surface>(43)));
        pixel_size.k = pixel_size.l = 0.0f;

        long const hud_sampler = 5;
        if (chud_contain_turbulence)
        {
            c_surface::set_surface_as_texture(hud_sampler, static_cast<e_surface>(66));
            c_rasterizer_shaders::set_pixel_shader_constant(4, 1, &g_player_window_constants);
        }

        float depth_of_field_blur;
        vector4d depth_constants;
        vector4d depth_constants2;
        if (apply_depth_of_field)
        {
            if (s_depth_of_field::get()->get_current_depth_of_field_parameters(
                observer_dof,
                &depth_constants.k,
                &depth_constants.l,
                &depth_constants2.i,
                &depth_of_field_blur))
            {
                c_surface::set_surface_as_texture(3, _surface_depth_stencil);
                c_rasterizer_samplers::set_sampler_address_mode(3, _sampler_address_clamp);
                c_rasterizer_samplers::set_sampler_filter_mode(3, _sampler_filter_point);

                c_surface::set_surface_as_texture(4, static_cast<e_surface>(56));
                c_rasterizer_samplers::set_sampler_address_mode(4, _sampler_address_clamp);
                c_rasterizer_samplers::set_sampler_filter_mode(4, _sampler_filter_bilinear);

                if (c_surface::get_surface_format(_surface_depth_stencil) == 0x1A220197)
                {
                    depth_constants.i = 1.0f / z_far;
                    depth_constants.j = (z_far - z_near) / (z_far * z_near);
                }
                else
                {
                    depth_constants.i = 1.0f / z_near;
                    depth_constants.j = -(z_far - z_near) / (z_far * z_near);
                }
                c_rasterizer_shaders::set_pixel_shader_constant(5, 1, &depth_constants);

                depth_constants2.j = sqrt(
                    ((depth_of_field_blur / sqrt(k_4x4_downsample_source_variance)) < 1.0f)
                    ? (depth_of_field_blur / sqrt(k_4x4_downsample_source_variance))
                    : 1.0f);
                depth_constants2.k = depth_constants2.l = 0.0f;
                c_rasterizer_shaders::set_pixel_shader_constant(6, 1, &depth_constants2);

                pixel_size.k = static_cast<float>(1.0 / c_surface::get_surface_width(_surface_accum_LDR));
                pixel_size.l = static_cast<float>(1.0 / c_surface::get_surface_height(_surface_accum_LDR));
            }
        }

        c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &pixel_size);

        vector4d tone_curve_constants;
        if (use_tone_curve)
        {
            float inv_white_point = 1.0f / POSTPROCESS_SETTINGS->m_tone_curve_white_point;
            tone_curve_constants.i = 1.0f / inv_white_point;
            tone_curve_constants.j = 1.0f * inv_white_point;
            tone_curve_constants.k = 0.0f * inv_white_point * inv_white_point;
            tone_curve_constants.l = 0.0f * inv_white_point * inv_white_point * inv_white_point;
        }
        else
        {
            float inv_white_point = 1.0f / POSTPROCESS_SETTINGS->m_tone_curve_white_point;
            tone_curve_constants.i = 65535.0f;
            tone_curve_constants.j = 1.0f * inv_white_point;
            tone_curve_constants.k = 0.0f;
            tone_curve_constants.l = 0.0f;
        }
        c_rasterizer_shaders::set_pixel_shader_constant(3, 1, &tone_curve_constants);

        c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
            c_surface::get_surface_width(destination_surface),
            c_surface::get_surface_height(destination_surface));

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
        c_rasterizer_samplers::set_sampler_texture(1, c_rasterizer_texture_ref(NONE));
        c_rasterizer_samplers::set_sampler_texture(2, c_rasterizer_texture_ref(NONE));
        c_rasterizer_samplers::set_sampler_texture(3, c_rasterizer_texture_ref(NONE));
        c_rasterizer_samplers::set_sampler_texture(4, c_rasterizer_texture_ref(NONE));

        c_rasterizer_shaders::set_pixel_shader(NULL, _entry_point_default);
        c_rasterizer_shaders::set_vertex_shader(NULL, static_cast<e_vertex_type>(0), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default);
        c_rasterizer_states::set_scissor_rect(NULL);
    }

    if (restore_antialias_frame && blur->m_this_frame.antialias_blur)
    {
        c_surface::resolve(static_cast<e_surface>(39), 1);
    }

    RASTERIZER_PIX_END_EVENT();
    return true;
}

float _real_random(unsigned long * seed, char const * purpose, char const * file, unsigned long line)
{
    random_seed_debug(seed, "real_random", purpose, file, line);
    *seed = (*seed * 1664525) + 1013904223;
    return 1.5259022e-05f * static_cast<float>(*seed >> 16);
}

e_surface c_screen_postprocess::downsample_generate(
    e_surface source_surface,
    c_camera_fx_values & fx_values,
    e_surface half_res_surface,
    e_surface quarter_res_surface)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "downsample_generate");

    e_surface result_surface = _surface_disable;

    do
    {
        if (POSTPROCESS_SETTINGS->m_allow_debug_display && POSTPROCESS_SETTINGS->m_downsample == 1)
        {
            result_surface = source_surface;
            break;
        }
        else
        {
            copy(
                49,
                source_surface,
                half_res_surface,
                _sampler_filter_point,
                _sampler_address_clamp,
                1.0f,
                1.0f,
                1.0f,
                1.0f,
                NULL);
            c_surface::resolve(half_res_surface, 0);

            if (POSTPROCESS_SETTINGS->m_allow_debug_display && POSTPROCESS_SETTINGS->m_downsample == 2)
            {
                result_surface = half_res_surface;
                break;
            }
            else
            {
                copy(
                    49,
                    half_res_surface,
                    quarter_res_surface,
                    _sampler_filter_point,
                    _sampler_address_clamp,
                    1.0f,
                    1.0f,
                    1.0f,
                    1.0f,
                    NULL);
                c_surface::resolve(quarter_res_surface, 0);

                if (POSTPROCESS_SETTINGS->m_allow_debug_display && POSTPROCESS_SETTINGS->m_downsample > 2)
                {
                    result_surface = quarter_res_surface;
                    break;
                }
                else
                {
                    FX_VALUES_LAYOUT(fx_values)->m_previous_exposure_target = FX_VALUES_LAYOUT(fx_values)->m_current_exposure_target;
                    FX_VALUES_LAYOUT(fx_values)->m_current_exposure_target = c_exposure::m_next_render_target;
                    c_exposure::m_next_render_target++;
                    if (c_exposure::m_next_render_target >= 8)
                    {
                        c_exposure::m_next_render_target = 0;
                    }

                    c_rasterizer_globals * rasterizer_globals =
                        (scenario_get_game_globals()->rasterizer_globals.index != NONE)
                        ? static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index))
                        : NULL;
                    c_rasterizer_texture_ref default_texture =
                        rasterizer_globals->get_default_texture_rasterizer_texture_ref(7);
                    c_rasterizer_samplers::set_sampler_texture(1, default_texture);
                    c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
                    c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_bilinear);

                    copy(
                        35,
                        quarter_res_surface,
                        static_cast<e_surface>(FX_VALUES_LAYOUT(fx_values)->m_current_exposure_target + 47),
                        _sampler_filter_bilinear,
                        _sampler_address_clamp,
                        FX_VALUES_LAYOUT(fx_values)->m_exposure_scale,
                        1.0f,
                        1.0f,
                        1.0f,
                        NULL);
                    c_surface::resolve(static_cast<e_surface>(FX_VALUES_LAYOUT(fx_values)->m_current_exposure_target + 47), 0);
                }
            }
        }
    } while (false);

    RASTERIZER_PIX_END_EVENT();
    return result_surface;
}

void c_screen_postprocess::setup_rasterizer_for_postprocess(bool clear_targets)
{
    c_rasterizer_samplers::clear_sampler_textures(0xFFFF);
    if (clear_targets)
    {
        c_surface::set_all(
            _surface_disable,
            _surface_disable,
            _surface_disable,
            _surface_disable,
            _surface_disable);
    }
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer_states::set_scissor_rect(NULL);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
    c_rasterizer_states::set_color_write_enable(0, 15);
    c_rasterizer_states::set_alpha_to_coverage_enabled(false, 0);
    c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
}

e_surface c_screen_postprocess::postprocess_bloom_buffer(
    e_surface source_surface,
    c_camera_fx_values & fx_values,
    e_splitscreen_res splitscreen_res)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "postprocess_bloom_buffer");

    e_surface output_surface = _surface_disable;

    e_surface half_res = get_splitscreen_res_surface(static_cast<e_surface>(44), splitscreen_res);
    e_surface surface_b = get_splitscreen_res_surface(static_cast<e_surface>(45), splitscreen_res);
    float bloom_intensity;

    output_surface = downsample_generate(source_surface, fx_values, half_res, surface_b);
    do
    {
        if (POSTPROCESS_SETTINGS->m_allow_debug_display && output_surface != _surface_disable)
        {
            output_surface = output_surface;
            break;
        }
        else
        {
            bloom_intensity = POSTPROCESS_SETTINGS->m_bloom ? FX_VALUES_LAYOUT(fx_values)->m_bloom_intensity : 0.0f;

            gaussian_blur_fixed(
                surface_b,
                surface_b,
                FX_VALUES_LAYOUT(fx_values)->m_bloom_self_illum_r * bloom_intensity,
                FX_VALUES_LAYOUT(fx_values)->m_bloom_self_illum_g * bloom_intensity,
                FX_VALUES_LAYOUT(fx_values)->m_bloom_self_illum_b * bloom_intensity,
                1.0f);
            c_surface::resolve(surface_b, 0);

            if (POSTPROCESS_SETTINGS->m_allow_debug_display && POSTPROCESS_SETTINGS->m_bloom == 5)
            {
                output_surface = surface_b;
                break;
            }
            else
            {
                long bloom_shader = 66;
                apply_binary_op_ex(
                    bloom_shader,
                    half_res,
                    surface_b,
                    half_res,
                    _sampler_filter_bilinear,
                    _sampler_address_clamp,
                    FX_VALUES_LAYOUT(fx_values)->m_bloom_inherit_r * bloom_intensity,
                    FX_VALUES_LAYOUT(fx_values)->m_bloom_inherit_g * bloom_intensity,
                    FX_VALUES_LAYOUT(fx_values)->m_bloom_inherit_b * bloom_intensity,
                    1.0f,
                    NULL);
                c_surface::resolve(half_res, 0);

                if (POSTPROCESS_SETTINGS->m_allow_debug_display && POSTPROCESS_SETTINGS->m_bloom == 6)
                {
                    output_surface = half_res;
                    break;
                }
                else
                {
                    gaussian_blur_fixed(half_res, half_res, 1.0f, 1.0f, 1.0f, 1.0f);
                    c_surface::resolve(half_res, 0);

                    if (POSTPROCESS_SETTINGS->m_allow_debug_display && POSTPROCESS_SETTINGS->m_bloom == 2)
                    {
                        output_surface = half_res;
                        break;
                    }
                    else
                    {
                        apply_binary_op_ex(
                            10,
                            source_surface,
                            half_res,
                            source_surface,
                            _sampler_filter_bilinear,
                            _sampler_address_clamp,
                            FX_VALUES_LAYOUT(fx_values)->m_bloom_tint_r * bloom_intensity,
                            FX_VALUES_LAYOUT(fx_values)->m_bloom_tint_g * bloom_intensity,
                            FX_VALUES_LAYOUT(fx_values)->m_bloom_tint_b * bloom_intensity,
                            1.0f,
                            NULL);
                        c_surface::resolve(source_surface, 0);

                        gaussian_blur_fixed(source_surface, source_surface, 1.0f, 1.0f, 1.0f, 1.0f);
                        c_surface::resolve(source_surface, 0);

                        if (POSTPROCESS_SETTINGS->m_allow_debug_display && POSTPROCESS_SETTINGS->m_bloom > 1 && POSTPROCESS_SETTINGS->m_bloom != 7)
                        {
                            output_surface = source_surface;
                        }
                    }
                }
            }
        }
    } while (false);

    RASTERIZER_PIX_END_EVENT();
    return output_surface;
}

e_surface get_splitscreen_res_surface(e_surface surface, e_splitscreen_res splitscreen_res)
{
    (void)splitscreen_res;
    return surface;
}

void c_screen_postprocess::resolve_depth_buffer(short_rectangle2d const * bounds)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "resolve_depth_buffer");

    bool should_resolve =
        s_depth_of_field::get_enabled() ||
        c_render_globals::get_depth_fade_active() ||
        c_lightmap_shadows_view::g_debug_shadow_screenspace ||
        render_debug_depth_render != 0;

    if (should_resolve)
    {
        if (bounds != NULL)
        {
            c_surface::resolve(_surface_depth_stencil, 4, bounds, bounds->x0, bounds->y0);
        }
        else
        {
            c_surface::resolve(_surface_depth_stencil, 4, bounds, 0, 0);
        }
    }

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::resolve_frame_buffers(short_rectangle2d const * bounds)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "resolve_frame_buffers");

    if (bounds != NULL)
    {
        if (bounds != NULL)
        {
            c_surface::resolve(c_surface::get_surface_accum_LDR(false), 0, bounds, bounds->x0, bounds->y0);
        }
        else
        {
            c_surface::resolve(c_surface::get_surface_accum_LDR(false), 0, bounds, 0, 0);
        }
    }
    else
    {
        c_surface::resolve(c_surface::get_surface_accum_LDR(false), 0);
    }

    c_rasterizer_states::restore_last_viewport();
    c_rasterizer_states::restore_last_scissor_rect();

    RASTERIZER_PIX_END_EVENT();
}

void c_screen_postprocess::postprocess_player_view(
    c_camera_fx_values & fx_values,
    render_camera const * camera,
    s_screen_effect_settings & screen_effects,
    e_splitscreen_res splitscreen_res,
    s_observer_depth_of_field const * observer_dof,
    e_output_user_index output_user_index,
    e_surface destination_surface)
{
    (void)output_user_index;
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "postprocess_player_view");

    setup_rasterizer_for_postprocess(true);
    c_rasterizer_states::end_high_quality_blend();

    c_hue_saturation_control::x_in_gamestate->set_hue_saturaton_and_color_filters(
        screen_effects.hue_right - screen_effects.hue_left,
        screen_effects.saturation - screen_effects.desaturation,
        screen_effects.contrast_enhance,
        &screen_effects.color_filter,
        &screen_effects.color_floor);

    float gamma = (1.0f + screen_effects.gamma_enhance) - screen_effects.gamma_reduce;
    gamma = ((((gamma > 0.01f) ? gamma : 0.01f) < 10.0f) ? ((gamma > 0.01f) ? gamma : 0.01f) : 10.0f);

    vector4d gamma_constants;
    gamma_constants.i = gamma_constants.j = gamma;
    gamma_constants.k = gamma * 0.5f;
    gamma_constants.l = gamma - 1.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(132, 1, &gamma_constants);

    bool dof_enabled = s_depth_of_field::get_enabled() || (observer_dof != NULL && (observer_dof->flags & 1) != 0);
    e_surface bloom_source_surface = get_splitscreen_res_surface(static_cast<e_surface>(43), splitscreen_res);

    real_rectangle2d full_rect;
    full_rect.x0 = 0.0f;
    full_rect.x1 = 1.0f;
    full_rect.y0 = 0.0f;
    full_rect.y1 = 1.0f;

    c_surface::set_depth_stencil(_surface_disable);
    e_surface display_surface = _surface_disable;

    if (!POSTPROCESS_SETTINGS->m_postprocess)
    {
        display_surface = c_surface::get_surface_accum_LDR(false);
    }
    else if (POSTPROCESS_SETTINGS->m_display_alpha != 0)
    {
        e_surface ldr_surface = c_surface::get_surface_accum_LDR(false);
        display_surface = _surface_albedo;
        c_surface::set(0, ldr_surface);

        vector4d alpha_mask;
        alpha_mask.i = alpha_mask.j = alpha_mask.k = 0.0f;
        alpha_mask.l = 1.0f / c_surface::get_alpha_multiplier(0);
        c_rasterizer_shaders::set_pixel_shader_constant(3, 1, &alpha_mask);
        c_rasterizer_shaders::set_pixel_shader_constant(4, 1, &alpha_mask);
        c_rasterizer_shaders::set_pixel_shader_constant(5, 1, &alpha_mask);
        c_rasterizer_shaders::set_pixel_shader_constant(6, 1, &alpha_mask);

        copy(
            50,
            ldr_surface,
            display_surface,
            _sampler_filter_point,
            _sampler_address_clamp,
            1.0f,
            1.0f,
            1.0f,
            1.0f,
            NULL);
        c_surface::resolve(display_surface, 0);
    }
    else
    {
        {
            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "generate_bloom_buffer");

            vector4d luminance_weights;
            set_real_vector4d(&luminance_weights, 0.299f, 0.587f, 0.114f, 0.0f);
            c_rasterizer_shaders::set_pixel_shader_constant(3, 1, &luminance_weights);

            if ((POSTPROCESS_SETTINGS->m_bloom_source & 1) != 0)
            {
                c_surface::set_all(
                    _surface_disable,
                    static_cast<e_surface>(37),
                    _surface_disable,
                    _surface_disable,
                    _surface_disable);
                c_surface::resolve(static_cast<e_surface>(37), 0);
                copy(
                    159,
                    static_cast<e_surface>(37),
                    bloom_source_surface,
                    _sampler_filter_bilinear,
                    _sampler_address_clamp,
                    FX_VALUES_LAYOUT(fx_values)->m_bloom_highlight,
                    FX_VALUES_LAYOUT(fx_values)->m_bloom_fade,
                    1.0f,
                    1.0f,
                    NULL);
            }
            else
            {
                c_surface::set(0, bloom_source_surface);
                c_rasterizer::clear(15, 0, 0.0f, 0);
            }
            c_surface::resolve(bloom_source_surface, 0);

            RASTERIZER_PIX_END_EVENT();
        }

        if (dof_enabled)
        {
            float exposure_scale = pow(2.0f, c_camera_fx_values::g_HDR_target_stops);
            copy(
                2,
                c_surface::get_surface_accum_LDR(false),
                static_cast<e_surface>(56),
                _sampler_filter_bilinear,
                _sampler_address_clamp,
                exposure_scale,
                exposure_scale,
                exposure_scale,
                1.0f,
                &full_rect);
            c_surface::resolve(static_cast<e_surface>(56), 0);
        }

        c_rasterizer_states::end_high_quality_blend();
        display_surface = postprocess_bloom_buffer(bloom_source_surface, fx_values, splitscreen_res);
    }

    if (display_surface != _surface_disable)
    {
        real_rectangle2d source_rect = full_rect;
        if (display_surface != c_surface::get_surface_accum_LDR(false))
        {
            source_rect.x0 = source_rect.y0 = 0.0f;
            source_rect.x1 = source_rect.y1 = 1.0f;
        }
        blit(
            (POSTPROCESS_SETTINGS->m_debug_mode != 0) ? 54 : 7,
            display_surface,
            destination_surface,
            _sampler_filter_point,
            _sampler_address_clamp,
            POSTPROCESS_SETTINGS->m_postprocess_exposure,
            POSTPROCESS_SETTINGS->m_postprocess_exposure,
            POSTPROCESS_SETTINGS->m_postprocess_exposure,
            1.0f,
            &source_rect,
            &full_rect);
    }
    else
    {
        float sigma;
        if (dof_enabled)
        {
            sigma = s_depth_of_field::get()->get_depth_of_field_blur_sigma(observer_dof) / 4.0f;
            gaussian_blur(static_cast<e_surface>(56), static_cast<e_surface>(56), sigma, sigma);
            c_surface::resolve(static_cast<e_surface>(56), 0);
        }

        long composite_shader = dof_enabled ? 33 : 18;
        if (chud_contain_turbulence)
        {
            composite_shader = 74;
        }

        vector4d transform;
        set_real_vector4d(&transform, 1.0f, 1.0f, 0.0f, 0.0f);

        postprocess_final_composite(
            composite_shader,
            destination_surface,
            bloom_source_surface,
            1.0f / ((FX_VALUES_LAYOUT(fx_values)->m_bloom_fade > 0.01f) ? 0.01f : FX_VALUES_LAYOUT(fx_values)->m_bloom_fade),
            POSTPROCESS_SETTINGS->m_tone_curve,
            false,
            dof_enabled,
            camera->z_near,
            camera->z_far,
            screen_effects.bright_noise,
            screen_effects.dark_noise,
            &camera->window_pixel_bounds,
            &transform,
            observer_dof);
    }

    RASTERIZER_PIX_END_EVENT();
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
