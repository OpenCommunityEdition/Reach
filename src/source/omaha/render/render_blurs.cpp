/* ---------- headers */

#include <math.h>
#include <string.h>
#include <xtl.h>
#include <xnamath.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\main\main_screenshot.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_hue_saturation.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shader_definitions.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render.h"
#include "omaha\render\render_blurs.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"

/* ---------- constants */

static char const k_render_blurs_file_path[] =
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_blurs.cpp";

static long const k_explicit_shader_displacement = 37;
static long const k_explicit_shader_displacement_and_motion_blur = 81;

/* ---------- globals */

bool c_blur::g_antialias_enabled = true;
bool c_blur::g_motion_blur_enabled = true;
float c_blur::g_motion_blur_fps_threshold = 14.0f;
float c_blur::g_antialias_fps_threshold = 19.0f;
static vector4d g_blur_shader_constants = { 0.003f, 0.003f, 1.0f, -1.0f };
static float g_antialias_angle_factor = 3.0f;
static float g_antialias_blend_scale = 0.3f;
static float g_camera_forward_scale = 0.2f;
long g_object_to_use_special_alpha_on = NONE;
long g_physics_object_to_use_special_alpha_on = NONE;
float g_motion_blur_max = 0.08f;
float g_motion_blur_scale = 0.35f;
float g_motion_blur_center_falloff_x = 7.0f;
float g_motion_blur_center_falloff_y = 7.0f;
float g_motion_blur_expected_dt = 1.0f / 30.0f;
long g_motion_blur_max_viewport_count = 1;
static double g_motion_blur_fov_dot_threshold = 0.5;
static double g_motion_blur_distance_threshold = 5.0;
static float g_antialias_jitter_y = 0.5f;
static float g_antialias_jitter_x = -0.5f;
static float g_texcoord_half_pixel_offset = 0.50000762939453125f;
static float g_texcoord_scale_factor = 1.0f;

bool c_blur::g_antialias_compare = false;
c_blur * c_blur::g_current_blur = NULL;
static bool g_disable_motion_blur_object_alpha = false;
static vector4d g_object_velocity_constant = { 0.0f, 0.0f, 0.0f, 0.0f };
static bool g_motion_blur_globals_initialized = false;

/* ---------- public code */

void c_blur::clear_last_frame_state(void)
{
    memset(&m_last_frame_state, 0, sizeof(m_last_frame_state));
}

void c_blur::shift_projection_matrix_for_antialiasing(render_projection * projection)
{
    assert_decomp(g_current_blur != NULL, k_render_blurs_file_path, 93);

    XMMATRIX projection_matrix;
    memcpy(&projection_matrix, projection->projection_matrix, sizeof(XMMATRIX));
    XMMATRIX shifted_matrix = safe_xmmatrix_multiply(
        projection_matrix,
        c_player_view::get_current()->m_rasterizer_projection.m_projective_to_shifted);
    memcpy(projection->projection_matrix, &shifted_matrix, sizeof(XMMATRIX));
}

void c_blur::end_view(render_projection * projection, render_camera const * camera)
{
    g_current_blur = NULL;
}

void c_blur::setup_for_camera(render_camera const * camera, long viewport_count, bool disable_antialias, bool disable_motion_blur)
{
    g_current_blur = this;

    short_rectangle2d const * extent = &camera->window_pixel_bounds;
    float w = static_cast<float>(extent->x1 - extent->x0);
    float h = static_cast<float>(extent->y1 - extent->y0);
    float inv_view_height;
    float inv_view_width;
    inv_view_width = 1.0f / w;
    inv_view_height = 1.0f / h;
    (void)inv_view_width;
    (void)inv_view_height;

    m_last_frame_state = m_current_frame_state;

    m_current_frame_state.vertical_field_of_view = camera->vertical_field_of_view;
    float dfov = fabs(m_current_frame_state.vertical_field_of_view - m_last_frame_state.vertical_field_of_view);

    m_current_frame_state.position = camera->position;
    double_vector3d_from_real_vector3d(&m_current_frame_state.forward, &camera->forward);
    double_vector3d_from_real_vector3d(&m_current_frame_state.up, &camera->up);
    normalize3d(&m_current_frame_state.forward);
    normalize3d(&m_current_frame_state.up);

    float distance = distance3d(&m_current_frame_state.position, &m_last_frame_state.position);
    float max_val = static_cast<float>(dot_product3d(&m_current_frame_state.forward, &m_last_frame_state.forward));
    float stream = static_cast<float>(dot_product3d(&m_current_frame_state.up, &m_last_frame_state.up));

    double theta = static_cast<double>(g_antialias_angle_factor * camera->vertical_field_of_view) / h;
    double selection = cos(theta);
    m_antialias_blend_factor = real_min(max_val, stream);
    m_antialias_blend_factor = static_cast<float>((m_antialias_blend_factor - selection) / (1.0 - selection));
    m_antialias_blend_factor = real_pin_0_1(m_antialias_blend_factor + g_antialias_blend_scale);

    m_current_frame_state.antialias_enabled =
        g_antialias_enabled &&
        screenshot_allow_antialias_blur() &&
        !disable_antialias &&
        viewport_count <= 1;

    m_current_frame_state.antialias_active =
        m_current_frame_state.antialias_enabled &&
        m_last_frame_state.antialias_enabled &&
        m_antialias_blend_factor > 0.0f &&
        dfov < 0.0005f;

    m_current_frame_state.motion_blur_active =
        g_motion_blur_enabled &&
        !disable_motion_blur &&
        viewport_count <= g_motion_blur_max_viewport_count &&
        max_val >= g_motion_blur_fov_dot_threshold &&
        stream >= g_motion_blur_fov_dot_threshold &&
        distance < g_motion_blur_distance_threshold;

    m_current_frame_state.antialias_active;
    m_current_frame_state.motion_blur_active &=
        !(max_val >= 1.0f && stream >= 1.0f && distance < k_real_epsilon);

    m_current_frame_state.antialias_blend_frame =
        m_current_frame_state.antialias_active &&
        !m_last_frame_state.antialias_blend_frame;

    if (g_antialias_compare)
    {
        render_debug_string(g_antialias_enabled ? "ANTIALIASING ON" : "ANTIALIASING OFF");
    }

    if (m_current_frame_state.antialias_active)
    {
        float group = 1.0f;
        float state = m_current_frame_state.antialias_blend_frame ? group : 0.0f;
        vector_from_points3d(&m_last_frame_state.position, &m_current_frame_state.position, &m_camera_delta);
        scale_vector3d(&camera->forward, sqrt(1.0f - g_camera_forward_scale), &m_camera_forward_scaled);
        m_jitter_x = state * g_antialias_jitter_x;
        m_jitter_y = state * g_antialias_jitter_y;
    }
    else
    {
        m_jitter_x = 0.0f;
        m_jitter_y = 0.0f;
    }
}

void c_blur::setup_general_view_constants(void)
{
    setup_object_constants(global_zero_vector3d, NONE, false, false);
}

void c_blur::setup_object_constants(vector3d const * velocity, long object_index, bool is_special_object, bool is_first_person_weapon)
{
    if (g_current_blur == NULL)
    {
        c_rasterizer_shaders::set_pixel_shader_constant(72, 1, &g_blur_shader_constants);
        c_rasterizer_shaders::set_pixel_shader_constant(73, 1, global_zero_vector4d);
        c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_opaque);
        return;
    }

    if (is_first_person_weapon)
    {
        *reinterpret_cast<vector3d *>(&g_object_velocity_constant) = *velocity;
        g_object_velocity_constant.l = c_screenspace_antialias_scale_hack::apply_first_person_weapon_speed_adjust(magnitude3d(velocity));
        g_blur_shader_constants.k = 1.0f;
        g_blur_shader_constants.l = -1.0f;
    }
    else
    {
        bool step = !g_current_blur->m_current_frame_state.antialias_active || g_disable_motion_blur_object_alpha;
        bool buffer = is_special_object && !step;
        vector3d node;
        if (is_special_object)
        {
            g_screenspace_antialias_scale_hack.update_speed_special_object(
                c_player_view::get_current()->m_output_user_index,
                object_index,
                &node);
        }
        if (buffer)
        {
            *reinterpret_cast<vector3d *>(&g_object_velocity_constant) = node;
            g_object_velocity_constant.l = c_screenspace_antialias_scale_hack::apply_special_object_speed_adjust(magnitude3d(&node));
            g_blur_shader_constants.k = 1.0f;
            g_blur_shader_constants.l = -1.0f;
        }
        else
        {
            float bits = g_render_time.game_time_seconds;
            g_object_velocity_constant.i = velocity->i * bits;
            g_object_velocity_constant.j = velocity->j * bits;
            g_object_velocity_constant.k = velocity->k * bits;

            vector3d context;
            vector_from_points3d(
                reinterpret_cast<real_point3d const *>(&g_object_velocity_constant),
                reinterpret_cast<real_point3d const *>(&g_current_blur->m_camera_delta),
                &context);
            float stack = dot_product3d(&g_current_blur->m_camera_forward_scaled, &context);
            vector3d header;
            point_from_line3d(
                reinterpret_cast<real_point3d const *>(&context),
                &g_current_blur->m_camera_forward_scaled,
                -stack,
                reinterpret_cast<real_point3d *>(&header));
            g_object_velocity_constant.l = magnitude3d(&header);
            g_blur_shader_constants.k = is_special_object ? 0.0f : 1.0f;
            g_blur_shader_constants.l = -g_current_blur->m_antialias_blend_factor;
        }
    }
    c_rasterizer_shaders::set_pixel_shader_constant(72, 1, &g_blur_shader_constants);
    c_rasterizer_shaders::set_pixel_shader_constant(73, 1, &g_object_velocity_constant);
    c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_opaque);
}

float c_screenspace_antialias_scale_hack::apply_first_person_weapon_speed_adjust(float speed)
{
    return real_max_with_0(speed * first_person_speed_mapping_scale + first_person_speed_mapping_offset);
}

float c_screenspace_antialias_scale_hack::apply_special_object_speed_adjust(float speed)
{
    return real_max_with_0(speed * special_object_speed_mapping_scale + special_object_speed_mapping_offset);
}

void c_blur::setup_decorator_constants(void)
{
    assert_decomp(g_current_blur != NULL, k_render_blurs_file_path, 344);

    vector4d velocity_constant = *global_zero_vector4d;
    vector3d combined_delta;
    vector_from_points3d(
        reinterpret_cast<real_point3d const *>(&velocity_constant),
        reinterpret_cast<real_point3d const *>(&g_current_blur->m_camera_delta),
        &combined_delta);
    float projection_length = dot_product3d(&g_current_blur->m_camera_forward_scaled, &combined_delta);
    vector3d info;
    point_from_line3d(
        reinterpret_cast<real_point3d const *>(&combined_delta),
        &g_current_blur->m_camera_forward_scaled,
        -projection_length,
        reinterpret_cast<real_point3d *>(&info));
    velocity_constant.l = magnitude3d(&info);

    c_rasterizer_shaders::set_vertex_shader_constant(251, 1, &velocity_constant);
    g_blur_shader_constants.k = 1.0f;
    g_blur_shader_constants.l = -g_current_blur->m_antialias_blend_factor;
    c_rasterizer_shaders::set_vertex_shader_constant(250, 1, &g_blur_shader_constants);
    c_rasterizer_shaders::set_vertex_shader_constant(252, 1, reinterpret_cast<vector4d const *>(&g_current_blur->m_camera_delta));
}

void c_blur::setup_imposter_constants(void)
{
    assert_decomp(g_current_blur != NULL, k_render_blurs_file_path, 380);

    vector4d velocity_constant = *global_zero_vector4d;
    vector3d end;
    vector_from_points3d(
        reinterpret_cast<real_point3d const *>(&velocity_constant),
        reinterpret_cast<real_point3d const *>(&g_current_blur->m_camera_delta),
        &end);
    float projection_length = dot_product3d(&g_current_blur->m_camera_forward_scaled, &end);
    vector3d entry;
    point_from_line3d(
        reinterpret_cast<real_point3d const *>(&end),
        &g_current_blur->m_camera_forward_scaled,
        -projection_length,
        reinterpret_cast<real_point3d *>(&entry));
    velocity_constant.l = magnitude3d(&entry);

    c_rasterizer_shaders::set_pixel_shader_constant(73, 1, &velocity_constant);
    g_blur_shader_constants.k = 1.0f;
    g_blur_shader_constants.l = -g_current_blur->m_antialias_blend_factor;
    c_rasterizer_shaders::set_pixel_shader_constant(72, 1, &g_blur_shader_constants);
}

unsigned char c_blur::get_default_alpha_clear_value(void)
{
    assert_decomp(g_current_blur != NULL, k_render_blurs_file_path, 529);

    long clear_value = static_cast<long>(255.0f - (255.0f * g_current_blur->m_antialias_blend_factor));
    return static_cast<unsigned char>(
        (clear_value > 0 ? clear_value : 0) < 255 ? (clear_value > 0 ? clear_value : 0) : 255);
}

void update_motion_blur_globals(c_rasterizer_globals * globals)
{
    g_motion_blur_expected_dt = globals->m_expected_dt;
    g_motion_blur_center_falloff_x = globals->m_center_falloff_x;
    g_motion_blur_center_falloff_y = globals->m_center_falloff_y;
    g_motion_blur_max = globals->m_max_blur;
    g_motion_blur_scale = globals->m_blur_scale;
}

void set_motion_blur_parameters(e_output_user_index output_user_index, vector4d * viewport_bounds)
{
    unsigned int num_samples[4] = { 0, 0, 1, 0 };
    float viewport_avg;
    c_rasterizer_globals * rasterizer_globals;
    vector4d second_pass_params;

    if (!g_motion_blur_globals_initialized)
    {
        rasterizer_globals = (scenario_get_game_globals()->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index))
            : NULL;
        update_motion_blur_globals(rasterizer_globals);
        g_motion_blur_globals_initialized = true;
    }

    num_samples[0] = 6;

    vector4d step_vector;
    step_vector.i = static_cast<float>(num_samples[0]);
    step_vector.j = 1.0f;
    step_vector.k = 1.0f / step_vector.i;
    step_vector.l = g_motion_blur_center_falloff_x;

    viewport_avg = (viewport_bounds->i + viewport_bounds->j) * 0.5f;
    vector4d blur_constants = step_vector;
    blur_constants.l = (g_motion_blur_center_falloff_x / viewport_avg) / viewport_avg;

    c_rasterizer_shaders::set_pixel_shader_constant(172, 1, &step_vector);
    c_rasterizer_shaders::set_pixel_shader_constant(159, 1, &blur_constants);

    vector4d scaled_params;
    scaled_params.i = g_motion_blur_max;
    scaled_params.j = g_motion_blur_max;
    scaled_params.k = g_motion_blur_scale;
    scaled_params.l = -g_motion_blur_scale;
    scaled_params.k = scaled_params.k * step_vector.j;
    scaled_params.l = scaled_params.l * step_vector.j;

    real_point2d crosshair_position;
    chud_get_crosshair_virtual_position(output_user_index, &crosshair_position);

    vector4d primary_tap_params;
    primary_tap_params.i = (2.0f * crosshair_position.x) - 1.0f;
    primary_tap_params.j = 1.0f - (2.0f * crosshair_position.y);
    primary_tap_params.k = crosshair_position.x * viewport_bounds->i;
    primary_tap_params.l = crosshair_position.y * viewport_bounds->j;
    c_rasterizer_shaders::set_pixel_shader_constant(174, 1, &primary_tap_params);

    vector4d radial_params;
    radial_params.i = sqrt(g_motion_blur_center_falloff_x) / viewport_bounds->i;
    radial_params.j = sqrt(g_motion_blur_center_falloff_y) / viewport_bounds->j;
    radial_params.k = (-primary_tap_params.k) * radial_params.i;
    radial_params.l = (-primary_tap_params.l) * radial_params.j;
    c_rasterizer_shaders::set_pixel_shader_constant(209, 1, &radial_params);
    c_rasterizer_shaders::set_vertex_shader_constant(251, 1, &radial_params);

    c_rasterizer_shaders::set_pixel_shader_constant_int(2, 1, reinterpret_cast<int const *>(num_samples));
    c_rasterizer_shaders::set_pixel_shader_constant(173, 1, &scaled_params);

    float blur_step = scaled_params.k;
    float blur_max = scaled_params.i;
    vector4d double_tap_params;
    double_tap_params.i = blur_step;
    double_tap_params.j = blur_max / blur_step;
    double_tap_params.k = (1.0f / 6.0f) * blur_step;
    double_tap_params.l = (1.0f / 3.0f) * blur_step;

    blur_step = scaled_params.k * 2.0f;
    blur_max = (scaled_params.i * 1872.0f) * 0.25f;
    second_pass_params = double_tap_params;
    second_pass_params.i = blur_step;
    second_pass_params.j = blur_max / blur_step;
    second_pass_params.k = -0.5f * blur_step;
    second_pass_params.l = (1.0f / 6.0f) * blur_step;

    c_rasterizer_shaders::set_pixel_shader_constant(206, 1, &double_tap_params);
    c_rasterizer_shaders::set_pixel_shader_constant(158, 1, &second_pass_params);

    int is_distortion_visible = c_render_globals::get_distortion_visible();
    c_rasterizer_shaders::set_pixel_shader_constant_bool(2, 1, &is_distortion_visible);
}

void c_blur::draw_full_window_displacement_and_motion_blur(
    e_output_user_index output_user_index,
    short_rectangle2d const * bounds,
    vector3d const * camera_forward)
{
    if (c_surface::surface_valid(_surface_distortion) || m_current_frame_state.motion_blur_active)
    {
        c_surface::set(0, _surface_window_31);

        if (!c_surface::surface_valid(_surface_distortion))
        {
            assert_decomp(!c_render_globals::get_distortion_visible(), k_render_blurs_file_path, 685);
            c_surface::set_possibly_stale_surface_as_texture(0, _surface_distortion);
        }
        else
        {
            c_surface::set_surface_as_texture(0, _surface_distortion);
        }

        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_bilinear);

        c_surface::set_surface_as_texture(1, _surface_window_32);
        c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_point);

        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);

        s_game_globals * cached = scenario_get_game_globals();
        c_rasterizer_globals * top = (cached->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, cached->rasterizer_globals.index))
            : NULL;

        long item = m_current_frame_state.motion_blur_active
            ? k_explicit_shader_displacement_and_motion_blur
            : k_explicit_shader_displacement;

        s_tag_reference const * root = top->get_explicit_vertex_shader_ref(item);
        s_tag_reference const * mode = top->get_explicit_pixel_shader_ref(item);

        c_rasterizer_shaders::set_vertex_shader(
            c_rasterizer_vertex_shader::get(root->index),
            _vertex_type_screen,
            _transfer_vertex_none,
            _entry_point_default);
        c_rasterizer_shaders::set_pixel_shader(
            c_rasterizer_pixel_shader::get(mode->index),
            _entry_point_default);

        short_rectangle2d target;
        target.y0 = 0;
        target.x0 = 0;
        target.y1 = static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y);
        target.x1 = static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x);
        c_rasterizer_states::set_viewport(target, 0.0f, 1.0f);

        vector4d local;
        local.i = static_cast<float>(bounds->x1 - bounds->x0);
        local.j = static_cast<float>(bounds->y1 - bounds->y0);
        local.k = 1.0f / local.i;
        local.l = 1.0f / local.j;
        c_rasterizer_shaders::set_pixel_shader_constant(207, 1, &local);
        c_rasterizer_shaders::set_vertex_shader_constant(250, 1, &local);

        float world = 1.0f;
        float pass = 1.0f;
        screenshot_get_scales(&world, &pass);

        vector4d pair;
        pair.i = local.k;
        pair.j = local.l;
        pair.k = world;
        pair.l = pass;
        c_rasterizer_shaders::set_pixel_shader_constant(203, 1, &pair);

        vector4d current;
        current.i = ((world * g_texcoord_scale_factor) * 1.0f) * local.i;
        current.j = ((pass * g_texcoord_scale_factor) * 1.0f) * local.j;
        current.k = current.i * (-g_texcoord_half_pixel_offset);
        current.l = current.j * (-g_texcoord_half_pixel_offset);
        c_rasterizer_shaders::set_pixel_shader_constant(205, 1, &current);

        if (m_current_frame_state.motion_blur_active)
        {
            c_surface::set_surface_as_texture(3, _surface_depth_stencil);
            c_rasterizer_samplers::set_sampler_address_mode(3, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(3, _sampler_filter_point);
            set_motion_blur_parameters(output_user_index, &local);
        }

        vector4d sector;
        sector.i = 0.0f;
        sector.j = 0.0f;
        sector.k = 1.0f;
        sector.l = 1.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(204, 1, &sector);

        if (m_current_frame_state.motion_blur_active)
        {
            c_player_view * kind = c_player_view::get_current();
            XMMATRIX primary = safe_xmmatrix_multiply(
                kind->m_previous_world_to_projective,
                kind->m_rasterizer_projection.get_projective_to_pixel());
            XMMATRIX outer = safe_xmmatrix_multiply(
                kind->m_rasterizer_projection.m_pixel_to_world,
                primary);
            c_rasterizer_shaders::set_pixel_shader_constant(
                188,
                4,
                reinterpret_cast<vector4d const *>(&outer));
        }

        draw_tesselated_quad();

        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
        c_rasterizer_states::restore_last_viewport();
        c_rasterizer_states::restore_last_scissor_rect();
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    }
}
