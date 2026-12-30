/* ---------- headers */

#include "graphicslib\render_low_res_transparency.h"

#include <xtl.h>
#include <xnamath.h>

#include "graphicslib\render_globals.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\effect_lightprobe.h"
#include "omaha\effects\particle_definitions.h"
#include "omaha\geometry\geometry_sampling.h"
#include "omaha\rasterizer\rasterizer_dynamic_geometry.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render.h"
#include "omaha\render\screen_postprocess_xenon.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\render_methods\render_method_types.h"

/* ---------- constants */

#define LOW_RES_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define LOW_RES_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define LOW_RES_PIN(x, low, high) LOW_RES_MIN(LOW_RES_MAX((x), (low)), (high))

static long const k_low_res_resolve_shader_index = 95;
static long const k_low_res_smoke_blur_shader_index = 49;

/* ---------- definitions */

/* ---------- prototypes */

bool blend_mode_supported(
    e_alpha_blend_mode alpha_blend_mode,
    unsigned long * out_clear_color,
    e_alpha_blend_mode * out_alpha_blend_mode,
    e_separate_alpha_blend_mode * out_separate_alpha_blend_mode,
    long * out_color_write_enable);

bool blend_modes_compatible(
    e_alpha_blend_mode current_mode,
    e_alpha_blend_mode requested_mode);

/* ---------- globals */

e_alpha_blend_mode c_low_res_transparency::g_current_alpha_blend_mode = static_cast<e_alpha_blend_mode>(-1);
bool c_low_res_transparency::g_enabled = true;
long c_low_res_transparency::g_current_particle_definition_index = -1;
long c_low_res_transparency::g_current_lightprobe_index = -1;
static e_separate_alpha_blend_mode g_smoke_lighting_separate_alpha_blend_mode = _separate_alpha_blend_to_constant;
static e_alpha_blend_mode g_smoke_lighting_alpha_blend_mode = _alpha_blend_pre_multiplied_alpha;
static unsigned long g_smoke_lighting_clear_color = 0xFF808080;
static bool g_use_stencil_on_resolve = true;
static vector4d g_clear_color_zero = { 0.0f, 0.0f, 0.0f, 1.0f };
static bool g_blur_smoke_lighting = true;
bool c_low_res_transparency::g_current_smoke_lighting = false;
bool c_low_res_transparency::g_edram_overdraw_initialized = false;

/* ---------- public code */

bool blend_mode_supported(
    e_alpha_blend_mode alpha_blend_mode,
    unsigned long * out_clear_color,
    e_alpha_blend_mode * out_alpha_blend_mode,
    e_separate_alpha_blend_mode * out_separate_alpha_blend_mode,
    long * out_color_write_enable)
{
    bool supported = false;
    switch (alpha_blend_mode)
    {
    case _alpha_blend_pre_multiplied_alpha:
    case _alpha_blend_multiply_add:
        *out_clear_color = 0xFF000000;
        *out_alpha_blend_mode = _alpha_blend_pre_multiplied_alpha;
        *out_separate_alpha_blend_mode = _separate_alpha_blend_to_constant;
        *out_color_write_enable = 15;
        supported = true;
        break;
    case _alpha_blend_alpha_blend:
        *out_clear_color = 0xFF000000;
        *out_alpha_blend_mode = _alpha_blend_alpha_blend;
        *out_separate_alpha_blend_mode = _separate_alpha_blend_to_constant;
        *out_color_write_enable = 15;
        supported = true;
        break;
    case _alpha_blend_inv_alpha_blend:
        *out_clear_color = 0xFF000000;
        *out_alpha_blend_mode = _alpha_blend_inv_alpha_blend;
        *out_separate_alpha_blend_mode = _separate_alpha_blend_multiply;
        *out_color_write_enable = 15;
        supported = true;
        break;
    case _alpha_blend_additive:
    case _alpha_blend_add_src_times_srcalpha:
        *out_clear_color = 0xFF000000;
        *out_alpha_blend_mode = alpha_blend_mode;
        *out_separate_alpha_blend_mode = _separate_alpha_blend_off;
        *out_color_write_enable = 7;
        supported = true;
        break;
    case _alpha_blend_multiply:
        *out_clear_color = 0xFFFFFFFF;
        *out_alpha_blend_mode = alpha_blend_mode;
        *out_separate_alpha_blend_mode = _separate_alpha_blend_off;
        *out_color_write_enable = 7;
        supported = true;
        break;
    }
    return supported;
}

bool blend_modes_compatible(
    e_alpha_blend_mode current_mode,
    e_alpha_blend_mode requested_mode)
{
    bool compatible = false;
    switch (current_mode)
    {
    case _alpha_blend_additive:
    case _alpha_blend_alpha_blend:
    case _alpha_blend_pre_multiplied_alpha:
    case _alpha_blend_multiply_add:
    case _alpha_blend_add_src_times_srcalpha:
    case _alpha_blend_inv_alpha_blend:
        compatible = (
            requested_mode == _alpha_blend_additive ||
            requested_mode == _alpha_blend_pre_multiplied_alpha ||
            requested_mode == _alpha_blend_add_src_times_srcalpha ||
            requested_mode == _alpha_blend_multiply_add ||
            requested_mode == _alpha_blend_alpha_blend ||
            requested_mode == _alpha_blend_inv_alpha_blend);
        break;
    case _alpha_blend_multiply:
        compatible = (requested_mode == _alpha_blend_multiply);
        break;
    default:
        compatible = false;
        break;
    }
    return compatible;
}

void c_low_res_transparency::pre_render_finalize_pending_incompatible_renders(
    e_alpha_blend_mode alpha_blend_mode,
    bool use_smoke_lighting)
{
    if (g_enabled && g_current_alpha_blend_mode != static_cast<e_alpha_blend_mode>(-1))
    {
        if (g_current_smoke_lighting ||
            use_smoke_lighting ||
            !blend_modes_compatible(g_current_alpha_blend_mode, alpha_blend_mode))
        {
            finalize_render_internal();
        }
    }
}

bool c_low_res_transparency::pre_render_setup(
    e_alpha_blend_mode alpha_blend_mode,
    bool use_hi_z,
    bool use_smoke_lighting,
    long particle_definition_index,
    long lightprobe_index)
{
    bool result = false;
    if (g_enabled)
    {
        unsigned long clear_color;
        e_alpha_blend_mode new_blend_mode;
        e_separate_alpha_blend_mode new_separate_blend_mode;
        long color_write_enable;
        if (blend_mode_supported(
                alpha_blend_mode,
                &clear_color,
                &new_blend_mode,
                &new_separate_blend_mode,
                &color_write_enable))
        {
            e_surface color_surface = _surface_low_res_transparency;
            if (use_smoke_lighting)
            {
                color_surface = _surface_low_res_smoke_lighting;
                clear_color = g_smoke_lighting_clear_color;
                new_blend_mode = g_smoke_lighting_alpha_blend_mode;
                new_separate_blend_mode = g_smoke_lighting_separate_alpha_blend_mode;
            }

            c_surface::set_all(
                _surface_depth_stencil_ms,
                color_surface,
                _surface_disable,
                _surface_disable,
                _surface_disable);
            c_rasterizer_states::restore_render_target_globals_with_exposure(false);
            c_rasterizer_states::set_stencil_mode(_stencil_mode_21);

            if (g_current_alpha_blend_mode == static_cast<e_alpha_blend_mode>(-1))
            {
                unsigned long clear_flags = 32;
                if (use_smoke_lighting || !g_edram_overdraw_initialized || clear_color != 0xFF000000)
                {
                    clear_flags |= 0xF;
                }
                c_rasterizer::clear(clear_flags, clear_color, 0.0f, 0xFF);
            }

            c_rasterizer_states::set_stencil_mode(_stencil_mode_22);
            c_rasterizer_states::set_stencil_mode(_stencil_mode_21);
            c_rasterizer_states::set_alpha_blend_mode(new_blend_mode);
            c_rasterizer_states::set_separate_alpha_blend_mode(new_separate_blend_mode);
            c_rasterizer_states::set_color_write_enable(0, color_write_enable);
            c_rasterizer_states::set_z_buffer_mode(use_hi_z ? _z_buffer_mode_off_hiz_enable : _z_buffer_mode_read);

            g_current_alpha_blend_mode = alpha_blend_mode;
            g_current_smoke_lighting = use_smoke_lighting;
            g_current_particle_definition_index = particle_definition_index;
            g_current_lightprobe_index = lightprobe_index;
            result = true;
        }
    }

    return result;
}

void c_low_res_transparency::finalize_pending_renders(void)
{
    if (g_enabled)
    {
        finalize_render_internal();
    }
}

/* ---------- private code */

void c_low_res_transparency::setup_smoke_lighting_constants(void)
{
    c_view_stack * view = c_view_stack::top();
    render_projection const * projection = view->get_rasterizer_projection();

    vector3d light_vector;
    vector3d light_direction_view_space;
    s_geometry_sample const * lightprobe = effect_lightprobe_get_geometry_sample(g_current_lightprobe_index);
    c_particle_definition const * definition = c_particle_definition::get(g_current_particle_definition_index);
    c_render_method_shader_particle const * shader = definition->get_shader();

    vector3d shadow_color;
    {
        vector3d shadow_dir;
        lightprobe->lightmap_sample.calculate_shadow_direction(&shadow_dir);

        negate_vector3d(&shadow_dir, &light_vector);

        float analytical_light_scale = LOW_RES_PIN(
            dot_product3d(&light_vector, &lightprobe->lightmap_sample.m_analytical_light.direction) * 1.0f + 0.0f,
            0.0f,
            1.0f);
        float primary_light_weight = LOW_RES_PIN(
            dot_product3d(&light_vector, &lightprobe->lightmap_sample.m_dual_vmf.lights[0].direction) * 1.0f + 0.0f,
            0.0f,
            1.0f);
        float vmf_light1_weight = LOW_RES_PIN(
            dot_product3d(&light_vector, &lightprobe->lightmap_sample.m_dual_vmf.lights[1].direction) * 1.0f + 0.0f,
            0.0f,
            1.0f);

        analytical_light_scale = analytical_light_scale * analytical_light_scale;
        primary_light_weight = primary_light_weight * primary_light_weight;
        vmf_light1_weight = vmf_light1_weight * vmf_light1_weight;

        float light_mask = lightprobe->lightmap_sample.m_dual_vmf.lights[0].analytical_mask;

        vector3d sunlit_color;
        scale_vector3d(
            reinterpret_cast<vector3d const *>(&lightprobe->lightmap_sample.m_analytical_light.color),
            analytical_light_scale * light_mask,
            &sunlit_color);
        point_from_line3d(
            reinterpret_cast<real_point3d *>(&sunlit_color),
            reinterpret_cast<vector3d const *>(&lightprobe->lightmap_sample.m_dual_vmf.lights[0].color),
            primary_light_weight,
            reinterpret_cast<real_point3d *>(&sunlit_color));
        point_from_line3d(
            reinterpret_cast<real_point3d *>(&sunlit_color),
            reinterpret_cast<vector3d const *>(&lightprobe->lightmap_sample.m_dual_vmf.lights[1].color),
            vmf_light1_weight,
            reinterpret_cast<real_point3d *>(&sunlit_color));

        scale_vector3d(
            reinterpret_cast<vector3d const *>(&lightprobe->lightmap_sample.m_analytical_light.color),
            (1.0f - analytical_light_scale) * light_mask,
            &shadow_color);
        point_from_line3d(
            reinterpret_cast<real_point3d *>(&shadow_color),
            reinterpret_cast<vector3d const *>(&lightprobe->lightmap_sample.m_dual_vmf.lights[0].color),
            1.0f - primary_light_weight,
            reinterpret_cast<real_point3d *>(&shadow_color));
        point_from_line3d(
            reinterpret_cast<real_point3d *>(&shadow_color),
            reinterpret_cast<vector3d const *>(&lightprobe->lightmap_sample.m_dual_vmf.lights[1].color),
            1.0f - vmf_light1_weight,
            reinterpret_cast<real_point3d *>(&shadow_color));

        scale_vector3d(
            &sunlit_color,
            c_rasterizer_states::g_current_exposure.i * shader->defaults[8],
            &sunlit_color);
        scale_vector3d(
            &shadow_color,
            c_rasterizer_states::g_current_exposure.i * shader->defaults[8],
            &shadow_color);

        vector3d color_difference;
        subtract_vectors3d(&shadow_color, &sunlit_color, &color_difference);
        point_from_line3d(
            reinterpret_cast<real_point3d *>(&sunlit_color),
            &color_difference,
            shader->defaults[6],
            reinterpret_cast<real_point3d *>(&shadow_color));

        rgb_color front_color = *reinterpret_cast<rgb_color const *>(&shader->defaults[0]);
        rgb_color back_color = *reinterpret_cast<rgb_color const *>(&shader->defaults[3]);

        sunlit_color.i = sunlit_color.i * front_color.red;
        sunlit_color.j = sunlit_color.j * front_color.green;
        sunlit_color.k = sunlit_color.k * front_color.blue;

        shadow_color.i = shadow_color.i * back_color.red;
        shadow_color.j = shadow_color.j * back_color.green;
        shadow_color.k = shadow_color.k * back_color.blue;

        XMFLOAT4 pixel_shader_constants[5];
        pixel_shader_constants[0] = XMFLOAT4(shader->defaults[7], 1.0f + shader->defaults[7], 0.0f, 0.0f);
        pixel_shader_constants[1] = XMFLOAT4(0.45f, 0.55f, 0.65f, 0.35f);

        matrix4x3_transform_vector(&projection->world_to_view, &light_vector, &light_direction_view_space);

        pixel_shader_constants[2] = XMFLOAT4(
            light_direction_view_space.i,
            light_direction_view_space.j,
            light_direction_view_space.k,
            0.0f);
        pixel_shader_constants[3] = XMFLOAT4(
            sunlit_color.i - shadow_color.i,
            sunlit_color.j - shadow_color.j,
            sunlit_color.k - shadow_color.k,
            0.0f);
        pixel_shader_constants[4] = XMFLOAT4(
            shadow_color.i,
            shadow_color.j,
            shadow_color.k,
            0.0f);

        c_rasterizer_shaders::set_pixel_shader_constant(
            6,
            5,
            reinterpret_cast<vector4d const *>(pixel_shader_constants));

        vector4d vertex_shader_constants[2];
        vertex_shader_constants[0].i = projection->projection_bounds.x1 - projection->projection_bounds.x0;
        vertex_shader_constants[0].j = projection->projection_bounds.y0 - projection->projection_bounds.y1;
        vertex_shader_constants[0].k = projection->projection_bounds.x0;
        vertex_shader_constants[0].l = projection->projection_bounds.y1;
        *reinterpret_cast<vector3d *>(&vertex_shader_constants[1]) = light_direction_view_space;
        vertex_shader_constants[1].l = 0.0f;

        c_rasterizer_shaders::set_vertex_shader_constant(19, 2, vertex_shader_constants);
    }

    render_method_submit_set_texture(2, shader->palette_texture.index, 0);
    c_rasterizer_samplers::set_sampler_address_mode(2, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(2, _sampler_filter_bilinear);
}

void c_low_res_transparency::finalize_render_internal(void)
{
    if (g_current_alpha_blend_mode != static_cast<e_alpha_blend_mode>(-1))
    {
        e_surface blur_surface = _surface_disable;
        if (g_current_smoke_lighting)
        {
            c_surface::resolve(_surface_low_res_smoke_lighting, 0);
            if (g_blur_smoke_lighting)
            {
                c_screen_postprocess::setup_rasterizer_for_postprocess(true);
                blur_surface = _surface_low_res_smoke_lighting_blur;
                c_screen_postprocess::copy(
                    k_low_res_smoke_blur_shader_index,
                    _surface_low_res_smoke_lighting,
                    blur_surface,
                    _sampler_filter_point,
                    _sampler_address_clamp,
                    1.0f,
                    1.0f,
                    1.0f,
                    1.0f,
                    0);
                c_surface::resolve(blur_surface, 0);
                c_screen_postprocess::gaussian_blur_fixed(
                    blur_surface,
                    blur_surface,
                    1.0f,
                    1.0f,
                    1.0f,
                    1.0f);
                c_surface::resolve(blur_surface, 0);
            }
            g_edram_overdraw_initialized = false;
        }
        else
        {
            c_surface::resolve_and_clear(_surface_low_res_transparency, 0, &g_clear_color_zero);
            g_edram_overdraw_initialized = true;
        }

        c_surface::set_all(
            _surface_depth_stencil,
            _surface_accum_LDR,
            _surface_disable,
            _surface_disable,
            _surface_disable);
        c_rasterizer_states::restore_render_target_globals_with_exposure(true);
        c_rasterizer::flush_hi_z_stencil(false);

        if (g_use_stencil_on_resolve)
        {
            c_rasterizer_states::set_stencil_mode(_stencil_mode_22);
        }
        else
        {
            c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
        }

        c_surface::set_surface_as_texture(
            0,
            g_current_smoke_lighting ? _surface_low_res_smoke_lighting : _surface_low_res_transparency);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_bilinear);

        if (blur_surface != _surface_disable)
        {
            c_surface::set_surface_as_texture(1, blur_surface);
            c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_bilinear);
        }

        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read_hiz_disable);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);

        long shader_index = k_low_res_resolve_shader_index + (g_current_smoke_lighting ? 1 : 0);
        if (c_rasterizer_shaders::set_explicit_shaders(
                shader_index,
                static_cast<e_vertex_type>(7),
                static_cast<e_transfer_vector_vertex_types>(0),
                _entry_point_default))
        {
            vector4d exposure_scale;
            if (g_current_alpha_blend_mode == _alpha_blend_multiply)
            {
                exposure_scale.i = exposure_scale.j = exposure_scale.k = c_surface::get_alpha_multiplier(0);
            }
            else
            {
                exposure_scale.i = exposure_scale.j = exposure_scale.k = 1.0f / c_rasterizer_states::g_current_exposure.j;
            }
            exposure_scale.l = c_surface::get_alpha_multiplier(0);
            c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &exposure_scale);

            vector4d texel_size;
            texel_size.i = static_cast<float>(1.0 / static_cast<double>(c_surface::get_surface_width(_surface_low_res_transparency)));
            texel_size.j = static_cast<float>(1.0 / static_cast<double>(c_surface::get_surface_height(_surface_low_res_transparency)));
            texel_size.k = texel_size.l = 0.0f;
            c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &texel_size);

            c_rasterizer_states::set_alpha_blend_mode(
                g_current_alpha_blend_mode == _alpha_blend_multiply
                    ? _alpha_blend_multiply
                    : _alpha_blend_overdraw_apply);
            c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_off);
            c_rasterizer_states::set_color_write_enable(0, 7);

            if (g_current_smoke_lighting)
            {
                setup_smoke_lighting_constants();
                int tessellation = screenshot_in_progress() ? 16 : 8;
                c_rasterizer_dynamic_geometry::draw_tesselated_fullscreen_quad_GPU(
                    tessellation,
                    tessellation,
                    c_surface::get_surface_width(_surface_low_res_transparency),
                    c_surface::get_surface_height(_surface_low_res_transparency));
                c_render_globals::set_force_smaller_screenshot_tiles(true);
            }
            else
            {
                c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
                    c_surface::get_surface_width(_surface_low_res_transparency),
                    c_surface::get_surface_height(_surface_low_res_transparency));
            }
        }

        c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_off);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
        c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
        render_method_submit_invalidate_cache();

        g_current_alpha_blend_mode = static_cast<e_alpha_blend_mode>(-1);
        g_current_smoke_lighting = false;
        g_current_particle_definition_index = -1;
        g_current_lightprobe_index = -1;
    }
}
