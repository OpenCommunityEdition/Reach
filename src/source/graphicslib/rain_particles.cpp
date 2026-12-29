/* ---------- headers */

#include "graphicslib\rain_particles.h"

#include <xtl.h>
#include <d3d9.h>
#include <d3d9gpu.h>
#include <xgraphics.h>
#include <xnamath.h>
#include <math.h>

#include "omaha\bitmaps\bitmap_xenon_cache_builder.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\cheap_particle_system.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_hue_saturation.h"
#include "omaha\rasterizer\rasterizer_performance_throttles.h"
#include "omaha\weather\weather_control.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_projection.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\views\render_player_view.h"
#include "omaha\render\views\render_view.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\render_methods\render_method_submit.h"

/* ---------- constants */

static float const k_rain_particle_forward_bias = 0.45f;
static float const k_rain_particle_epsilon = 0.0001f;
static s_quiet_nan_vector4d const k_rain_particle_nan_vector_data =
{
    0x7FC00000UL,
    0x7FC00000UL,
    0x7FC00000UL,
    0x7FC00000UL,
};
static vector4d const * g_rain_particle_default_constant = reinterpret_cast<vector4d const *>(&k_rain_particle_nan_vector_data);

enum
{
    k_rain_drop_particle_count = 16384,
    k_rain_splash_particle_count = 512,
    k_rain_drop_update_shader = 122,
    k_rain_drop_init_shader = 123,
    k_rain_drop_render_shader = 120,
    k_rain_splash_init_shader = 124,
    k_rain_splash_update_shader = 125,
    k_rain_splash_render_shader = 126,
    k_rain_splash_ripple_shader = 153,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_render_rain_particles = true;
bool g_render_splash_particles = true;
bool g_render_splash_ripples = true;

static bool g_rain_particles_initialized = false;

/* ---------- public code */

void * setup_splash_buffer_memexport(void)
{
    void * exported_resource = NULL;
    D3DTexture * export_texture = NULL;
    c_render_surface * render_surface = c_render_surfaces_interface::get_render_surface(_surface_rain_splash_buffer);
    export_texture = render_surface->get_d3d_texture();
    if (export_texture != NULL && export_texture->Format.BaseAddress != 0)
    {
        c_rasterizer::get_device()->BeginExport(0, export_texture, D3DBEGINEXPORT_PIXELSHADER);
        GPU_MEMEXPORT_STREAM_CONSTANT stream_constant;
        XGTEXTURE_DESC texture_desc;
        XGGetTextureDesc(export_texture, 0, &texture_desc);
        void const * mipmap_buffer = bitmap_xenon_get_mipmap_buffer(export_texture, 0, 0);
        GPU_SET_MEMEXPORT_STREAM_CONSTANT(
            &stream_constant,
            const_cast<void *>(mipmap_buffer),
            (texture_desc.WidthInBlocks * texture_desc.BytesPerBlock * 8) / texture_desc.BitsPerPixel,
            static_cast<GPUSURFACESWAP>(1),
            GPUSURFACENUMBER_FLOAT,
            GPUCOLORFORMAT_32_32_32_32_FLOAT,
            GPUENDIAN128_8IN32);
        c_rasterizer::get_device()->SetPixelShaderConstantF(105, reinterpret_cast<float const *>(&stream_constant), 1);
    }
    exported_resource = export_texture;
    return exported_resource;
}

void end_splash_buffer_memexport(void * resource)
{
    D3DTexture * texture = static_cast<D3DTexture *>(resource);
    if (texture != NULL)
    {
        c_rasterizer::get_device()->EndExport(0, texture, 0);
    }
}

void setup_particle_registers(s_rain_parameters * parameters, s_rain_occlusion_parameter * occlusion, float dt)
{
    s_rain_parameters::s_particle * rain_cfg = reinterpret_cast<s_rain_parameters::s_particle *>(reinterpret_cast<unsigned char *>(parameters) + 0x24);
    c_view_stack * top_view = c_view_stack::top();

    real_point3d cam_position = top_view->get_render_camera()->position;
    vector3d cam_dir = top_view->get_render_camera()->forward;
    vector4d center_pos;
    point_from_line3d(&cam_position, &cam_dir, rain_cfg->box_size * k_rain_particle_forward_bias, reinterpret_cast<real_point3d *>(&center_pos));
    center_pos.l = rain_cfg->box_size;
    c_rasterizer_shaders::set_pixel_shader_constant(101, 1, &center_pos);
    c_rasterizer_shaders::set_vertex_shader_constant(101, 1, &center_pos);

    vector4d drop_offset;
    drop_offset.i = (-center_pos.i / rain_cfg->box_size) + reinterpret_cast<float const *>(parameters)[40];
    drop_offset.j = (-center_pos.j / rain_cfg->box_size) + reinterpret_cast<float const *>(parameters)[41];
    drop_offset.k = (-center_pos.k / rain_cfg->box_size) + reinterpret_cast<float const *>(parameters)[42];
    drop_offset.i -= static_cast<float>(floor(drop_offset.i));
    drop_offset.j -= static_cast<float>(floor(drop_offset.j));
    drop_offset.k -= static_cast<float>(floor(drop_offset.k));
    drop_offset.l = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(102, 1, &drop_offset);
    c_rasterizer_shaders::set_vertex_shader_constant(102, 1, &drop_offset);

    float shift_x = 0.0f;
    float cur_y_bias = 0.0f;
    float scale_u = 1.0f;
    float height_scale = -1.0f;
    vector4d occ_matrix;
    occ_matrix.i = (scale_u * 1.0f) / occlusion->occlusion_height;
    occ_matrix.j = (height_scale * 1.0f) / occlusion->occlusion_height;
    occ_matrix.k = ((scale_u * -occlusion->occlusion_bias) / occlusion->occlusion_height) + 0.5f + shift_x;
    occ_matrix.l = ((height_scale * -occlusion->occlusion_scale) / occlusion->occlusion_height) + 0.5f + cur_y_bias;
    c_rasterizer_shaders::set_pixel_shader_constant(103, 1, &occ_matrix);
    c_rasterizer_shaders::set_vertex_shader_constant(103, 1, &occ_matrix);

    float sign_pos = -1.0f;
    float fade_neg = 1.0f;
    vector4d height_fade;
    height_fade.i = sign_pos * occlusion->occlusion_fade_end;
    height_fade.j = fade_neg * occlusion->occlusion_fade_start;
    height_fade.k = height_fade.l = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(104, 1, &height_fade);
    c_rasterizer_shaders::set_vertex_shader_constant(104, 1, &height_fade);

    render_camera const * cur_rast_cam = top_view->get_rasterizer_camera();
    float rain_near_plane = cur_rast_cam->z_near;
    float cam_far = cur_rast_cam->z_far;
    vector4d depth_const;
    depth_const.i = 1.0f / rain_near_plane;
    depth_const.j = -(cam_far - rain_near_plane) / (cam_far * rain_near_plane);
    depth_const.k = 0.0f;
    depth_const.l = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(106, 1, &depth_const);

    vector4d drop_size_vec;
    drop_size_vec.i = rain_cfg->drop_size;
    drop_size_vec.j = rain_cfg->drop_size * -0.5f;
    drop_size_vec.k = rain_cfg->drop_stretch;
    drop_size_vec.l = rain_cfg->drop_aspect_ratio;
    c_rasterizer_shaders::set_vertex_shader_constant(105, 1, &drop_size_vec);

    vector4d drop_atten;
    drop_atten.i = 1.0f / (rain_cfg->drop_fade_range > k_rain_particle_epsilon ? rain_cfg->drop_fade_range : k_rain_particle_epsilon);
    drop_atten.j = -1.0f;
    drop_atten.k = 0.0f;
    drop_atten.l = 0.0f;
    c_rasterizer_shaders::set_vertex_shader_constant(128, 1, &drop_atten);

    vector4d splash_const;
    splash_const.i = rain_cfg->splash_size;
    splash_const.j = rain_cfg->splash_size * -0.5f;
    splash_const.k = 1.0f / (rain_cfg->splash_fade_range > k_rain_particle_epsilon ? rain_cfg->splash_fade_range : k_rain_particle_epsilon);
    splash_const.l = -1.0f;
    c_rasterizer_shaders::set_vertex_shader_constant(106, 1, &splash_const);

    vector4d wind_force;
    wind_force.i = rain_cfg->wind_i;
    wind_force.j = rain_cfg->wind_j;
    wind_force.k = rain_cfg->wind_k;
    wind_force.l = rain_cfg->wind_w;
    c_rasterizer_shaders::set_vertex_shader_constant(118, 1, &wind_force);
    c_rasterizer_shaders::set_pixel_shader_constant(118, 1, &wind_force);

    c_rasterizer_shaders::set_vertex_shader_constant(107, 1, g_rain_particle_default_constant);

    vector4d cur_splash_update_params;
    cur_splash_update_params.i = 0.5f * rain_cfg->splash_intensity;
    cur_splash_update_params.j = rain_cfg->splash_density;
    cur_splash_update_params.k = dt * rain_cfg->splash_speed;
    cur_splash_update_params.l = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(107, 1, &cur_splash_update_params);

    s_rasterizer_projection const * rast_proj = reinterpret_cast<s_rasterizer_projection const *>(reinterpret_cast<unsigned char const *>(c_player_view::get_current()) + 0x480);
    c_rasterizer_shaders::set_pixel_shader_constant(120, 4, reinterpret_cast<vector4d const *>(&rast_proj->m_world_to_projective));
    c_rasterizer_shaders::set_vertex_shader_constant(108, 4, reinterpret_cast<vector4d const *>(&rast_proj->m_world_to_projective));
    c_rasterizer_shaders::set_pixel_shader_constant(112, 4, reinterpret_cast<vector4d const *>(&rast_proj->m_camera_to_world));

    c_player_view * p_view = c_player_view::get_current();
    vector3d cur_drop_motion = *reinterpret_cast<vector3d const *>(&rain_cfg->motion_x);
    XMMATRIX shift_matrix = XMMatrixTranslation(cur_drop_motion.i, cur_drop_motion.j, cur_drop_motion.k);
    XMMATRIX reproj_matrix = safe_xmmatrix_multiply(
        *reinterpret_cast<XMMATRIX const *>(reinterpret_cast<unsigned char const *>(p_view) + 0x480),
        *reinterpret_cast<XMMATRIX const *>(reinterpret_cast<unsigned char const *>(p_view) + 0x810));
    XMMATRIX result_matrix = safe_xmmatrix_multiply(reproj_matrix, shift_matrix);
    c_rasterizer_shaders::set_vertex_shader_constant(124, 4, reinterpret_cast<vector4d const *>(&result_matrix));

    c_rasterizer_shaders::set_pixel_shader_constant_bool(7, 1, reinterpret_cast<int const *>(reinterpret_cast<unsigned char const *>(parameters) + 0x24));

    vector4d color_params[2];
    if (*reinterpret_cast<int const *>(reinterpret_cast<unsigned char const *>(parameters) + 0x24) != 0)
    {
        float node = c_rasterizer_states::get_current_exposure();
        float dest = node * rain_cfg->drop_color_a;
        color_params[0].i = rain_cfg->drop_color_r * dest;
        color_params[0].j = rain_cfg->drop_color_g * dest;
        color_params[0].k = rain_cfg->drop_color_b * dest;
        color_params[0].l = rain_cfg->drop_color_a * c_rasterizer_states::get_alpha_multiplier();
    }
    else
    {
        color_params[0].i = rain_cfg->drop_color_r;
        color_params[0].j = rain_cfg->drop_color_g;
        color_params[0].k = rain_cfg->drop_color_b;
        color_params[0].l = rain_cfg->drop_color_a;
    }
    color_params[1].i = rain_cfg->splash_color_r;
    color_params[1].j = rain_cfg->splash_color_g;
    color_params[1].k = rain_cfg->splash_color_b;
    color_params[1].l = rain_cfg->splash_color_a;
    c_rasterizer_shaders::set_pixel_shader_constant(116, 2, color_params);
}

void initialize_splash_particles(void)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "initialize_splash_particles");
    c_surface::set_all(_surface_disable, _surface_rain_splash_buffer, _surface_disable, _surface_disable, _surface_disable);
    c_rasterizer_states::end_high_quality_blend();
    c_rasterizer_states::set_alpha_blend_mode(static_cast<e_alpha_blend_mode>(0));
    c_rasterizer_states::set_z_buffer_mode(static_cast<e_z_buffer_mode>(2));
    c_rasterizer_states::set_color_write_enable(0, 15);
    if (c_rasterizer_shaders::set_explicit_shaders(k_rain_splash_init_shader, static_cast<e_vertex_type>(16), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
    {
        void * export_resource = setup_splash_buffer_memexport();
        c_rasterizer::draw_vertices(static_cast<e_primitive_type>(6), 0, 4);
        end_splash_buffer_memexport(export_resource);
    }
    RASTERIZER_PIX_END_EVENT();
}

void update_splash_particles(float dt)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "update_splash_particles");
    c_surface::set_all(_surface_disable, _surface_rain_splash_buffer, _surface_disable, _surface_disable, _surface_disable);
    c_rasterizer_states::end_high_quality_blend();
    c_rasterizer_states::set_alpha_blend_mode(static_cast<e_alpha_blend_mode>(0));
    c_rasterizer_states::set_z_buffer_mode(static_cast<e_z_buffer_mode>(2));
    c_rasterizer_states::set_color_write_enable(0, 15);
    if (c_rasterizer_shaders::set_explicit_shaders(k_rain_splash_update_shader, static_cast<e_vertex_type>(16), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
    {
        c_surface::set_possibly_stale_surface_as_texture(0, _surface_rain_splash_buffer);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        void * export_resource = setup_splash_buffer_memexport();
        c_rasterizer::draw_vertices(static_cast<e_primitive_type>(6), 0, 4);
        end_splash_buffer_memexport(export_resource);
    }
    RASTERIZER_PIX_END_EVENT();
}

void render_splash_particles(s_rain_parameters::s_particle * particle)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "render_splash_particles");
    if (g_render_splash_particles && particle->splash_bitmap_tag_index != NONE)
    {
        c_surface::set_all(_surface_depth_stencil, _surface_accum_LDR, _surface_disable, _surface_disable, _surface_disable);
        c_rasterizer_states::restore_last_viewport();
        c_rasterizer_states::restore_last_scissor_rect();
        c_rasterizer_states::begin_high_quality_blend();
        c_rasterizer_states::set_alpha_blend_mode(static_cast<e_alpha_blend_mode>(4));
        c_rasterizer_states::set_z_buffer_mode(static_cast<e_z_buffer_mode>(1));
        c_rasterizer_states::set_color_write_enable(0, 7);
        if (c_rasterizer_shaders::set_explicit_shaders(k_rain_splash_render_shader, static_cast<e_vertex_type>(16), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
        {
            render_method_submit_set_texture(0, particle->splash_bitmap_tag_index, 0);
            c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_trilinear);
            c_surface::set_possibly_stale_surface_as_texture(20, _surface_rain_splash_buffer);
            c_rasterizer_samplers::set_sampler_address_mode(20, _sampler_address_clamp);
            long particle_count = k_rain_splash_particle_count;
            c_rasterizer::draw_vertices(static_cast<e_primitive_type>(6), 0, particle_count * 4);
        }
        render_method_submit_valid(false);
    }
    RASTERIZER_PIX_END_EVENT();
}

void initialize_drop_particles(void)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "initialize_drop_particles");
    c_surface::set_all(_surface_disable, _surface_rain_drop_buffer, _surface_disable, _surface_disable, _surface_disable);
    c_rasterizer_states::end_high_quality_blend();
    c_rasterizer_states::set_alpha_blend_mode(static_cast<e_alpha_blend_mode>(0));
    c_rasterizer_states::set_z_buffer_mode(static_cast<e_z_buffer_mode>(2));
    c_rasterizer_states::set_color_write_enable(0, 15);
    s_weather_globals const * weather_globals = s_weather_globals::get();
    if (weather_globals != NULL)
    {
        if (c_rasterizer_shaders::set_explicit_shaders(k_rain_drop_init_shader, static_cast<e_vertex_type>(16), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
        {
            render_method_submit_set_texture(0, weather_globals->get_global_texture_ref(s_weather_globals::_texture_drop)->index, 0);
            c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
            c_rasterizer::draw_vertices(static_cast<e_primitive_type>(6), 0, 4);
        }
    }
    c_surface::resolve(_surface_rain_drop_buffer, 0);
    RASTERIZER_PIX_END_EVENT();
}

void update_drop_particles(float dt, bool drop_enabled)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "update_drop_particles");
    c_surface::set_all(_surface_disable, _surface_rain_drop_buffer, _surface_disable, _surface_disable, _surface_disable);
    c_rasterizer_states::end_high_quality_blend();
    c_rasterizer_states::set_alpha_blend_mode(static_cast<e_alpha_blend_mode>(0));
    c_rasterizer_states::set_z_buffer_mode(static_cast<e_z_buffer_mode>(2));
    c_rasterizer_states::set_color_write_enable(0, 15);
    e_entry_point entry_point = drop_enabled ? _entry_point_albedo : _entry_point_default;
    if (c_rasterizer_shaders::set_explicit_shaders(k_rain_drop_update_shader, static_cast<e_vertex_type>(16), static_cast<e_transfer_vector_vertex_types>(0), entry_point))
    {
        c_surface::set_possibly_stale_surface_as_texture(0, _surface_rain_drop_buffer);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_surface::set_surface_as_texture(1, _surface_rain_occlusion);
        c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
        c_surface::set_possibly_stale_surface_as_texture(2, _surface_weather_occlusion);
        c_rasterizer_samplers::set_sampler_address_mode(2, _sampler_address_clamp);
        c_surface::set_surface_as_texture(11, _surface_depth_stencil);
        c_rasterizer_samplers::set_sampler_address_mode(11, _sampler_address_clamp);
        void * export_resource = setup_splash_buffer_memexport();
        c_rasterizer::draw_vertices(static_cast<e_primitive_type>(6), 0, 4);
        end_splash_buffer_memexport(export_resource);
    }
    c_surface::resolve(_surface_rain_drop_buffer, 0);
    RASTERIZER_PIX_END_EVENT();
}

void render_drop_particles(s_rain_parameters::s_particle * particle)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "render_drop_particles");
    if (g_render_rain_particles && particle->drop_bitmap_tag_index != NONE)
    {
        c_surface::set_all(_surface_depth_stencil, _surface_accum_LDR, _surface_disable, _surface_disable, _surface_disable);
        c_rasterizer_states::restore_last_viewport();
        c_rasterizer_states::restore_last_scissor_rect();
        c_rasterizer_states::begin_high_quality_blend();
        c_rasterizer_states::set_alpha_blend_mode(particle->active != 0 ? static_cast<e_alpha_blend_mode>(5) : static_cast<e_alpha_blend_mode>(4));
        c_rasterizer_states::set_z_buffer_mode(static_cast<e_z_buffer_mode>(1));
        c_rasterizer_states::set_color_write_enable(0, 7);
        if (c_rasterizer_shaders::set_explicit_shaders(k_rain_drop_render_shader, static_cast<e_vertex_type>(16), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
        {
            render_method_submit_set_texture(0, particle->drop_bitmap_tag_index, 0);
            c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_trilinear);
            c_surface::set_possibly_stale_surface_as_texture(20, _surface_rain_drop_buffer);
            c_rasterizer_samplers::set_sampler_address_mode(20, _sampler_address_clamp);
            c_surface::set_surface_as_texture(21, _surface_rain_occlusion);
            c_rasterizer_samplers::set_sampler_address_mode(21, _sampler_address_clamp);
            long particle_count = k_rain_drop_particle_count;
            c_rasterizer::draw_vertices(static_cast<e_primitive_type>(6), 0, particle_count * 4);
        }
        render_method_submit_valid(false);
    }
    RASTERIZER_PIX_END_EVENT();
}

void update_rain_particles(s_rain_parameters * parameters, s_rain_occlusion_parameter * occlusion, float dt)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "update_rain_particles");
    s_performance_throttles * throttles = c_performance_throttles::get_current_performance_throttles();
    if (parameters->weight > 0.0f && (throttles->flags & (1 << _performance_throttle_flag_8)) == 0)
    {
        parameters->normalize();
        setup_particle_registers(parameters, occlusion, dt);
        c_rasterizer_states::set_cull_mode(static_cast<e_cull_mode>(0));
        if (!g_rain_particles_initialized)
        {
            initialize_splash_particles();
            initialize_drop_particles();
            g_rain_particles_initialized = true;
        }
        update_drop_particles(dt, reinterpret_cast<s_rain_parameters::s_particle *>(reinterpret_cast<unsigned char *>(parameters) + 0x24)->drop_enabled);
        update_splash_particles(dt);
    }
    RASTERIZER_PIX_END_EVENT();
}

void render_splash_ripples(s_rain_parameters * parameters, s_rain_occlusion_parameter * occlusion, float dt)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "render_splash_ripples");
    s_performance_throttles * throttles = c_performance_throttles::get_current_performance_throttles();
    if (parameters->weight > 0.0f && (throttles->flags & (1 << _performance_throttle_flag_8)) == 0 && g_render_splash_ripples)
    {
        setup_particle_registers(parameters, occlusion, dt);
        c_rasterizer_states::set_cull_mode(static_cast<e_cull_mode>(0));
        c_surface::set_all(_surface_depth_stencil, _surface_shadow_mask, _surface_disable, _surface_disable, _surface_disable);
        c_rasterizer_states::restore_last_viewport();
        c_rasterizer_states::restore_last_scissor_rect();
        c_rasterizer_states::end_high_quality_blend();
        e_alpha_blend_mode tail = static_cast<e_alpha_blend_mode>(3);
        c_rasterizer_states::set_alpha_blend_mode(tail);
        c_rasterizer_states::set_z_buffer_mode(static_cast<e_z_buffer_mode>(1));
        c_rasterizer_states::set_color_write_enable(0, 6);
        if (c_rasterizer_shaders::set_explicit_shaders(k_rain_splash_ripple_shader, static_cast<e_vertex_type>(16), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
        {
            s_weather_globals const * level = s_weather_globals::get();
            s_tag_reference const * axis = &level->m_ripple_texture;
            render_method_submit_set_texture(0, axis->index, 0);
            c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_trilinear);
            c_surface::set_surface_as_texture(1, _surface_depth_stencil);
            c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_point);
            c_surface::set_surface_as_texture(2, _surface_normal);
            c_rasterizer_samplers::set_sampler_address_mode(2, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(2, _sampler_filter_point);
            XMMATRIX texture_to_world = reinterpret_cast<s_rasterizer_projection const *>(reinterpret_cast<unsigned char const *>(c_player_view::get_current()) + 0x480)->get_texture_to_world();
            c_rasterizer_shaders::set_pixel_shader_constant(100, 4, reinterpret_cast<vector4d const *>(&texture_to_world));
            c_surface::set_possibly_stale_surface_as_texture(20, _surface_rain_splash_buffer);
            c_rasterizer_samplers::set_sampler_address_mode(20, _sampler_address_clamp);
            long client = k_rain_splash_particle_count;
            c_rasterizer::draw_vertices(static_cast<e_primitive_type>(6), 0, client * 4);
        }
        render_method_submit_valid(false);
    }
    RASTERIZER_PIX_END_EVENT();
}

void render_rain_particles(s_rain_parameters * parameters, s_rain_occlusion_parameter * occlusion, float dt)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "render_rain_particles");
    s_performance_throttles * throttles = c_performance_throttles::get_current_performance_throttles();
    if ((throttles->flags & (1 << _performance_throttle_flag_8)) == 0 && parameters->weight > 0.0f)
    {
        setup_particle_registers(parameters, occlusion, dt);
        c_rasterizer_states::set_cull_mode(static_cast<e_cull_mode>(0));
        render_drop_particles(reinterpret_cast<s_rain_parameters::s_particle *>(reinterpret_cast<unsigned char *>(parameters) + 0x24));
        render_splash_particles(reinterpret_cast<s_rain_parameters::s_particle *>(reinterpret_cast<unsigned char *>(parameters) + 0x24));
    }
    RASTERIZER_PIX_END_EVENT();
}
