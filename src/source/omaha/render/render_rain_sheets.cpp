/* ---------- headers */

#include "omaha\render\render_rain_sheets.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "graphicslib\render_globals.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\rasterizer\rasterizer_hue_saturation.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render_blurs.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_structure.h"
#include "omaha\render\views\render_player_view.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structure_design_definitions.h"

/* ---------- constants */

static long const k_rain_sheet_grid_rows = 9;
static long const k_rain_sheet_grid_columns = 16;
static long const k_rain_sheet_quad_count = k_rain_sheet_grid_rows * k_rain_sheet_grid_columns;
static long const k_rain_sheet_vertex_count = k_rain_sheet_quad_count * 4;
static long const k_rain_sheet_shader_index = 127;

/* ---------- globals */

static bool g_render_debug_rain_fog = true;
static float g_rain_sheet_alpha_scale = 1.0f;
static float g_rain_sheet_height_scale = -1.0f;
static float g_rain_sheet_v_scale = -1.0f;
static float g_rain_sheet_u_scale = 1.0f;
static bool g_render_rain_sheet_pass_stencil_back = true;
static bool g_render_rain_sheet_pass_stencil_front = true;
static bool g_render_rain_sheet_pass_quads = true;

/* ---------- inline math definitions */

inline vector2d * scale_vector2d(vector2d const * v, float c, vector2d * result)
{
    result->i = c * v->i;
    result->j = c * v->j;
    return result;
}

inline float magnitude2d(vector2d const * v)
{
    return square_root(magnitude_squared2d(v));
}

inline float normalize2d(vector2d * v)
{
    float length = magnitude2d(v);
    if (fabs(length - 0.0f) >= k_real_epsilon)
    {
        scale_vector2d(v, 1.0f / length, v);
    }
    else
    {
        length = 0.0f;
    }
    return length;
}

/* ---------- public code */

void render_debug_rain_fog(bool enabled)
{
    g_render_debug_rain_fog = enabled;
}

vector4d * XMMATRIX_to_real_vector4d(XMVECTOR source, vector4d * destination)
{
    destination->i = source.x;
    destination->j = source.y;
    destination->k = source.z;
    destination->l = source.w;
    return destination;
}

void c_rain_sheets::frame_advance_all(float elapsed_time)
{
    c_render_globals::set_depth_fade_active(true);
}

c_rain_sheets::c_rain_sheets(void)
{
    m_scroll_offset = 0.0f;
    m_sideway_offset = 0.0f;
    m_wrap_count = 0;
}

void c_rain_sheets::set_rasterizer_state(long rain_sheet_texture_tag_index)
{
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_double_multiply);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
    c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
    c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_wrap);
    c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_trilinear);

    c_rasterizer_texture_ref texture_ref;
    vector4d fade_params;
    assert_decomp(
        NONE!=rain_sheet_texture_tag_index,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_rain_sheets.cpp",
        125);
    bitmap_group_get_bitmap_hardware_format(rain_sheet_texture_tag_index, 0, &texture_ref);
    c_rasterizer_samplers::set_sampler_texture(0, texture_ref);

    c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_point);
    c_surface::set_surface_as_texture(1, _surface_depth_stencil);
    c_surface::set_surface_as_texture(2, _surface_rain_occlusion);
    c_rasterizer_samplers::set_sampler_address_mode(2, _sampler_address_clamp);

    {
        vector4d occlusion_scale;
        occlusion_scale.i = (g_rain_sheet_u_scale * 1.0f) / occlusion_settings.occlusion_height;
        occlusion_scale.j = (g_rain_sheet_v_scale * 1.0f) / occlusion_settings.occlusion_height;
        occlusion_scale.k = 0.0f;
        occlusion_scale.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(59, 1, &occlusion_scale);

        fade_params.i = g_rain_sheet_height_scale * occlusion_settings.occlusion_fade_end;
        fade_params.j = g_rain_sheet_alpha_scale * 160.0f;
        fade_params.k = fade_params.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(60, 1, &fade_params);
    }
}

void c_rain_sheets::handle_sideway_movement(
    real_point3d const * camera_position,
    vector3d const * wind_direction,
    s_rain_parameters const * parameters,
    vector4d * out_sideway_offset)
{
    float phase;
    vector3d side_vector;
    int is_wind_negative;
    vector3d camera_delta;

    vector_from_points3d(reinterpret_cast<real_point3d const *>(c_blur::g_current_blur), camera_position, &camera_delta);

    set_real_vector3d(&side_vector, wind_direction->j, -wind_direction->i, 0.0f);
    normalize2d(reinterpret_cast<vector2d *>(&side_vector));

    if (wind_direction->i >= 0.0f)
    {
        is_wind_negative = 0;
    }
    else
    {
        is_wind_negative = 1;
    }
    c_rasterizer_shaders::set_vertex_shader_constant_bool(1, 1, &is_wind_negative);
    c_rasterizer_shaders::set_pixel_shader_constant_bool(1, 1, &is_wind_negative);

    if (is_wind_negative != m_last_wind_negative)
    {
        if (wind_direction->j >= 0.0f)
        {
            if (m_last_wind_negative == 0)
            {
                m_wrap_count++;
            }
            else
            {
                m_wrap_count--;
            }
        }
        else
        {
            if (m_last_wind_negative == 0)
            {
                m_wrap_count--;
            }
            else
            {
                m_wrap_count++;
            }
        }
    }

    phase = static_cast<float>(m_wrap_count) * k_pi;
    m_last_wind_negative = is_wind_negative;

    if (wind_direction->i >= 0.0f)
    {
        if (m_wrap_count % 2 == 1)
        {
            m_wrap_count++;
        }
    }
    else
    {
        if (m_wrap_count % 2 == 0)
        {
            m_wrap_count--;
        }
    }

    float dot_result = dot_product3d(&camera_delta, &side_vector);
    m_sideway_offset -= dot_result;

    set_real_vector4d(
        out_sideway_offset,
        m_sideway_offset + phase * reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_spacing,
        (m_sideway_offset + phase * reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_spacing) - 0.5f,
        (m_sideway_offset + phase * reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_spacing) - 0.25f,
        (m_sideway_offset + phase * reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_spacing) - 0.75f);
}

void update_vertex_buffer(s_rain_sheet_vertex * vertices, float depth)
{
    for (int row = 0; row < k_rain_sheet_grid_rows; ++row)
    {
        for (int col = 0; col < k_rain_sheet_grid_columns; ++col)
        {
            set_real_vector4d(
                &vertices[(col + row * k_rain_sheet_grid_columns) * 4 + 0].position,
                -1.0f + (1.0f / 8.0f) * static_cast<float>(col),
                -1.0f + (2.0f / 9.0f) * static_cast<float>(row + 1),
                depth,
                1.0f);
            set_real_vector4d(
                &vertices[(col + row * k_rain_sheet_grid_columns) * 4 + 1].position,
                -1.0f + (1.0f / 8.0f) * static_cast<float>(col),
                -1.0f + (2.0f / 9.0f) * static_cast<float>(row),
                depth,
                1.0f);
            set_real_vector4d(
                &vertices[(col + row * k_rain_sheet_grid_columns) * 4 + 2].position,
                -1.0f + (1.0f / 8.0f) * static_cast<float>(col + 1),
                -1.0f + (2.0f / 9.0f) * static_cast<float>(row),
                depth,
                1.0f);
            set_real_vector4d(
                &vertices[(col + row * k_rain_sheet_grid_columns) * 4 + 3].position,
                -1.0f + (1.0f / 8.0f) * static_cast<float>(col + 1),
                -1.0f + (2.0f / 9.0f) * static_cast<float>(row + 1),
                depth,
                1.0f);
        }
    }
}

void c_rain_sheets::render_rain_sheets(
    real_point3d const * camera_position,
    vector3d const * wind_direction,
    vector3d const * camera_up,
    short_rectangle2d const * viewport_bounds,
    short_rectangle2d const * screen_bounds,
    real_matrix4x3 const * world_to_view,
    float elapsed_time,
    float const (*const projection_matrix)[4])
{
    if (!g_render_debug_rain_fog)
    {
        return;
    }

    s_rain_parameters const * parameters = &c_player_view::g_current_view_rain_parameters;
    float layer_multiplier;

    if (reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->texture_tag_index != NONE)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_patchy_fog], "rain_sheets");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_patchy_fog);

        set_rasterizer_state(reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->texture_tag_index);

        XMMATRIX camera_view;
        XMMATRIX projection_mat;
        preprocess_data(world_to_view, projection_matrix, &camera_view, &projection_mat);

        XMMATRIX world_view_proj = safe_xmmatrix_multiply(camera_view, projection_mat);
        XMVECTOR matrix_det;
        XMMATRIX inverse_proj = XMMatrixInverse(&matrix_det, projection_mat);
        XMMATRIX inv_view_projection = XMMatrixInverse(&matrix_det, world_view_proj);

        m_scroll_offset -= reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_scroll_speed
            * reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->scroll_multiplier;

        vector4d scroll_params;
        set_real_vector4d(
            &scroll_params,
            m_scroll_offset,
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_width,
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_spacing,
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_width
                / reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_spacing);
        c_rasterizer_shaders::set_pixel_shader_constant(52, 1, &scroll_params);
        c_rasterizer_shaders::set_vertex_shader_constant(25, 1, &scroll_params);

        vector4d opacity_params;
        set_real_vector4d(
            &opacity_params,
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_opacity
                * reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->weight,
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_tiling,
            0.0f,
            0.0f);
        c_rasterizer_shaders::set_pixel_shader_constant(53, 1, &opacity_params);

        vector4d rain_tiling_params;
        set_real_vector4d(
            &rain_tiling_params,
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_tiling * (1.0f + 0.0f * scroll_params.l),
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_tiling * (1.0f + 1.0f * scroll_params.l),
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_tiling * (1.0f + 2.0f * scroll_params.l),
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_tiling * (1.0f + 3.0f * scroll_params.l));
        c_rasterizer_shaders::set_pixel_shader_constant(54, 1, &rain_tiling_params);
        c_rasterizer_shaders::set_vertex_shader_constant(30, 1, &rain_tiling_params);

        layer_multiplier = reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->layer_scale;
        vector4d rain_vertical_offsets;
        set_real_vector4d(
            &rain_vertical_offsets,
            -camera_position->z - m_scroll_offset,
            (-camera_position->z - m_scroll_offset * (1.0f + 1.0f * layer_multiplier)) + 0.5f,
            (-camera_position->z - m_scroll_offset * (1.0f + 2.0f * layer_multiplier)) + 0.25f,
            (-camera_position->z - m_scroll_offset * (1.0f + 3.0f * layer_multiplier)) + 0.75f);

        vector4d sideway_offset;
        handle_sideway_movement(camera_position, wind_direction, parameters, &sideway_offset);

        {
            vector4d layer_offset_0;
            set_real_vector4d(&layer_offset_0, sideway_offset.i, rain_vertical_offsets.i, 0.0f, 0.0f);
            c_rasterizer_shaders::set_pixel_shader_constant(55, 1, &layer_offset_0);
            c_rasterizer_shaders::set_vertex_shader_constant(26, 1, &layer_offset_0);

            vector4d layer_offset_1;
            set_real_vector4d(&layer_offset_1, sideway_offset.j, rain_vertical_offsets.j, 0.0f, 0.0f);
            c_rasterizer_shaders::set_pixel_shader_constant(56, 1, &layer_offset_1);
            c_rasterizer_shaders::set_vertex_shader_constant(27, 1, &layer_offset_1);

            vector4d layer_params_2;
            set_real_vector4d(&layer_params_2, sideway_offset.k, rain_vertical_offsets.k, 0.0f, 0.0f);
            c_rasterizer_shaders::set_pixel_shader_constant(57, 1, &layer_params_2);
            c_rasterizer_shaders::set_vertex_shader_constant(28, 1, &layer_params_2);

            vector4d layer_params_3;
            set_real_vector4d(&layer_params_3, sideway_offset.l, rain_vertical_offsets.l, 0.0f, 0.0f);
            c_rasterizer_shaders::set_pixel_shader_constant(58, 1, &layer_params_3);
            c_rasterizer_shaders::set_vertex_shader_constant(29, 1, &layer_params_3);
        }

        vector4d temp_vector;
        XMVECTOR inv_projection_depth = XMVectorSet(inverse_proj.m[2][2], inverse_proj.m[2][3], inverse_proj.m[3][2], inverse_proj.m[3][3]);
        c_rasterizer_shaders::set_pixel_shader_constant(32, 1, XMVECTOR_to_real_vector4d(inv_projection_depth, &temp_vector));

        float inv_wind_k = (fabs(reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->wind_velocity.k) > k_real_epsilon)
            ? (1.0f / reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->wind_velocity.k)
            : 1.0f;
        XMVECTOR wind_data = XMVectorSet(
            -reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->wind_velocity.i * inv_wind_k,
            -reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->wind_velocity.j * inv_wind_k,
            reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->wind_tilt,
            0.0f);
        c_rasterizer_shaders::set_pixel_shader_constant(34, 1, XMVECTOR_to_real_vector4d(wind_data, &temp_vector));
        c_rasterizer_shaders::set_vertex_shader_constant(24, 1, XMVECTOR_to_real_vector4d(wind_data, &temp_vector));

        vector4d camera_position_vec;
        camera_position_vec.i = camera_position->x;
        camera_position_vec.j = camera_position->y;
        camera_position_vec.k = camera_position->z;
        camera_position_vec.l = 1.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(35, 1, &camera_position_vec);

        vector4d viewport_params;
        viewport_params.i = (static_cast<float>(viewport_bounds->x1 + viewport_bounds->x0) + 1.0f) * 0.5f / static_cast<float>(screen_bounds->x1);
        viewport_params.j = (static_cast<float>(viewport_bounds->y1 + viewport_bounds->y0) + 1.0f) * 0.5f / static_cast<float>(screen_bounds->y1);
        viewport_params.k = (static_cast<float>(viewport_bounds->x1 - viewport_bounds->x0) * 0.5f) / static_cast<float>(screen_bounds->x1);
        viewport_params.l = (static_cast<float>(viewport_bounds->y1 - viewport_bounds->y0) * -0.5f) / static_cast<float>(screen_bounds->y1);
        c_rasterizer_shaders::set_pixel_shader_constant(36, 1, &viewport_params);

        c_rasterizer::clear(32, 0, 1.0f, 0);

        if (g_render_rain_sheet_pass_stencil_back)
        {
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
            c_rasterizer_states::set_stencil_mode(_stencil_mode_23);
            c_rasterizer_shaders::set_explicit_shaders(
                k_rain_sheet_shader_index,
                static_cast<e_vertex_type>(1),
                static_cast<e_transfer_vector_vertex_types>(0),
                static_cast<e_entry_point>(1));
            c_rasterizer_states::set_cull_mode(_cull_mode_ccw);
            render_vertical_rain_sheets();
        }

        if (g_render_rain_sheet_pass_stencil_front)
        {
            c_rasterizer_states::set_stencil_mode(_stencil_mode_24);
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
            c_rasterizer_shaders::set_explicit_shaders(
                k_rain_sheet_shader_index,
                static_cast<e_vertex_type>(1),
                static_cast<e_transfer_vector_vertex_types>(0),
                static_cast<e_entry_point>(12));
            c_rasterizer_states::set_cull_mode(_cull_mode_cw);
            render_vertical_rain_sheets();
        }

        if (g_render_rain_sheet_pass_quads)
        {
            c_rasterizer::flush_hi_z_stencil(true);
            c_rasterizer_states::set_stencil_mode(_stencil_mode_25);
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
            c_rasterizer_shaders::set_explicit_shaders(
                k_rain_sheet_shader_index,
                static_cast<e_vertex_type>(17),
                static_cast<e_transfer_vector_vertex_types>(0),
                static_cast<e_entry_point>(0));

            float sheet_distance = -reinterpret_cast<s_rain_sheet_parameters const *>(parameters)->sheet_spacing;
            XMVECTOR projected_position = XMVector4Transform(XMVectorSet(0.0f, 0.0f, sheet_distance, 1.0f), projection_mat);
            float projected_z = projected_position.z / projected_position.w;

            {
                vector4d inverse_view_proj_rows[4];
                XMVECTOR_to_real_vector4d(inv_view_projection.r[0], &inverse_view_proj_rows[0]);
                XMVECTOR_to_real_vector4d(inv_view_projection.r[1], &inverse_view_proj_rows[1]);
                XMVECTOR_to_real_vector4d(inv_view_projection.r[2], &inverse_view_proj_rows[2]);
                XMVECTOR_to_real_vector4d(inv_view_projection.r[3], &inverse_view_proj_rows[3]);
                c_rasterizer_shaders::set_vertex_shader_constant(20, 4, inverse_view_proj_rows);
            }

            s_rain_sheet_vertex vertices[k_rain_sheet_vertex_count];
            update_vertex_buffer(vertices, projected_z);
            c_rasterizer::draw_primitive_up(_primitive_type_quad_list, k_rain_sheet_quad_count, vertices, sizeof(s_rain_sheet_vertex));
        }

        c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_patchy_fog);
        RASTERIZER_PIX_END_EVENT();
    }
}

void preprocess_data(
    real_matrix4x3 const * world_to_view,
    float const (*const projection_matrix)[4],
    XMMATRIX * out_view_matrix,
    XMMATRIX * out_projection_matrix)
{
    out_view_matrix->m[0][0] = world_to_view->forward.i;
    out_view_matrix->m[0][1] = world_to_view->forward.j;
    out_view_matrix->m[0][2] = world_to_view->forward.k;
    out_view_matrix->m[0][3] = 0.0f;
    out_view_matrix->m[1][0] = world_to_view->left.i;
    out_view_matrix->m[1][1] = world_to_view->left.j;
    out_view_matrix->m[1][2] = world_to_view->left.k;
    out_view_matrix->m[1][3] = 0.0f;
    out_view_matrix->m[2][0] = world_to_view->up.i;
    out_view_matrix->m[2][1] = world_to_view->up.j;
    out_view_matrix->m[2][2] = world_to_view->up.k;
    out_view_matrix->m[2][3] = 0.0f;
    out_view_matrix->m[3][0] = world_to_view->position.x;
    out_view_matrix->m[3][1] = world_to_view->position.y;
    out_view_matrix->m[3][2] = world_to_view->position.z;
    out_view_matrix->m[3][3] = 1.0f;
    memcpy(out_projection_matrix, projection_matrix, sizeof(XMMATRIX));
}

void c_rain_sheets::render_vertical_rain_sheets(void)
{
    long design_index;
    s_structure_design const * design;
    for (design_index = global_structure_design_first_active_index_get();
         design_index != NONE;
         design_index = global_structure_design_next_active_index_get(design_index))
    {
        design = global_structure_design_get(global_scenario_get(), design_index);
        s_render_geometry const * render_geometry = &design->render_geometry;
        for (long sheet_index = 0; sheet_index < design->rain_sheets.count; ++sheet_index)
        {
            s_rain_sheet_instance const * sheet = static_cast<s_rain_sheet_instance const *>(
                tag_block_get_element_with_size(&design->rain_sheets, sheet_index, sizeof(s_rain_sheet_instance)));
            if ((sheet->flags & 0x0040) == 0)
            {
                continue;
            }
            s_mesh const * mesh = static_cast<s_mesh const *>(
                tag_block_get_element_with_size(&render_geometry->meshes, sheet->mesh_index, sizeof(s_mesh)));
            for (long part_index = 0; part_index < mesh->parts.count; ++part_index)
            {
                s_part const * part = static_cast<s_part const *>(
                    tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_part)));
                c_structure_renderer::render_vertical_rain_sheet_mesh_part(
                    render_geometry, mesh, part, design_index, sheet_index);
            }
        }
    }
}
