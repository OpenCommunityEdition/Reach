/* ---------- headers */

#include "omaha\rasterizer\rasterizer_stipple.h"

#include <xtl.h>
#include <xgraphics.h>
#include <pix.h>

#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_dynamic_geometry.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\rasterizer\rasterizer_surface_tiling.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_disable_default_stipple_stencil;

/* ---------- public code */

void rasterizer_stipple_initialize(void)
{
    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "rasterizer_stipple_initialize");
    }

    if (c_rasterizer_shaders::set_explicit_shaders(89, _vertex_type_screen, _transfer_vertex_none, _entry_point_default))
    {
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
        c_rasterizer_states::set_scissor_rect(NULL);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::end_high_quality_blend();
        c_surface::set_all(_surface_disable, _surface_stipple, _surface_disable, _surface_disable, _surface_disable);
        c_rasterizer_states::set_color_write_enable(0, 1);

        c_rasterizer_globals * rasterizer_globals =
            (scenario_get_game_globals()->rasterizer_globals.index != NONE)
                ? static_cast<c_rasterizer_globals *>(tag_get('rasg', scenario_get_game_globals()->rasterizer_globals.index))
                : NULL;
        c_rasterizer_texture_ref texture_ref = rasterizer_globals->get_default_texture_rasterizer_texture_ref(9);
        c_rasterizer_samplers::set_sampler_texture(0, texture_ref);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_wrap);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);

        long x_size = c_surface::get_surface_width(_surface_stipple);
        long y_size = c_surface::get_surface_height(_surface_stipple);

        vector4d uv_scale;
        uv_scale.i = XGNextMultiple(x_size, 40) * 0.125f;
        uv_scale.j = y_size * 0.125f;
        uv_scale.k = uv_scale.l = 0.0f;

        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &uv_scale);
        c_rasterizer_dynamic_geometry::draw_fullscreen_quad_msaa(x_size, y_size);
        c_rasterizer_states::set_color_write_enable(0, 15);
        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
    }

    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

void rasterizer_stipple_restore(void)
{
    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "rasterizer_stipple_restore");
    }

    if (c_rasterizer_shaders::set_explicit_shaders(143, _vertex_type_screen, _transfer_vertex_none, _entry_point_default))
    {
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
        c_rasterizer_states::set_scissor_rect(NULL);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::end_high_quality_blend();
        c_surface::set_all(_surface_disable, _surface_stipple_resolve, _surface_disable, _surface_disable, _surface_disable);
        c_surface_tiling::refresh_tiling_render_targets();
        c_rasterizer_states::set_color_write_enable(0, 1);
        c_surface::set_possibly_stale_surface_as_texture(0, _surface_stipple_resolve);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);
        c_surface::set_resolve_surface(0, _surface_stipple_resolve);
        c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
            c_surface::get_surface_width(_surface_stipple_resolve),
            c_surface::get_surface_height(_surface_stipple_resolve));
        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
        c_rasterizer_states::set_color_write_enable(0, 15);
    }

    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

bool rasterizer_stipple_set_fade_byte(long alpha, long stencil_ref, bool invert)
{
    bool result = true;
    if (!g_disable_default_stipple_stencil)
    {
        unsigned char value = static_cast<unsigned char>((alpha * 3 + 253) / 254);
        unsigned long stencil_value = (stencil_ref & ~7) | (value & 7);
        if (invert)
        {
            result = (alpha < 255);
        }
        else
        {
            result = (alpha > 0);
        }

        c_rasterizer_states::set_stencil_mode_with_value(
            invert ? _stencil_mode_stipple_object_inverted : _stencil_mode_stipple_object,
            static_cast<unsigned char>(stencil_value));
    }

    return result;
}

void rasterizer_stipple_deactivate_fade(void)
{
    if (g_disable_default_stipple_stencil)
    {
        return;
    }

    c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
}

/* ---------- private code */
