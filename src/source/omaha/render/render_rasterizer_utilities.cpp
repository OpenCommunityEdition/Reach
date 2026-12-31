/* ---------- headers */

#include "omaha\render\render_rasterizer_utilities.h"

#include <xtl.h>
#include <math.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\views\render_view_stack.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_rasterizer_utilities.cpp"

/* ---------- prototypes */

void render_set_view_projection_into_vertex_constants(real_matrix4x3 const * view, float const (*const projection)[4]);
void render_set_global_debug_booleans_into_constants(void);
void render_set_camera_matrix_into_vertex_constants(render_camera const * camera);
void combine_projection_and_view_matrix(real_matrix4x3 const * view, float const (*const projection)[4], float *const result);

/* ---------- globals */

extern bool render_weather_bounds;

/* ---------- public code */

void render_set_projection_into_global_shader_constants(s_rasterizer_projection * projection, bool shifted)
{
    XMMATRIX world_to_projective = XMMatrixTranspose(shifted ? projection->m_world_to_shifted : projection->m_world_to_projective);
    c_rasterizer_shaders::set_vertex_shader_constant(0, 4, reinterpret_cast<vector4d const *>(&world_to_projective));
    c_rasterizer_shaders::set_vertex_shader_constant(4, 4, reinterpret_cast<vector4d const *>(&projection->m_camera_to_world));
    c_rasterizer_shaders::set_pixel_shader_constant(16, 1, reinterpret_cast<vector4d const *>(projection->get_camera_position()));
}

void render_set_camera_into_vertex_constants(render_camera const * camera, render_projection const * projection)
{
    assert_tag_debug_untracked_jul_11_2011(54, camera && projection);
    render_set_global_debug_booleans_into_constants();
    render_set_view_projection_into_vertex_constants(&projection->world_to_view, projection->projection_matrix);
    render_set_camera_matrix_into_vertex_constants(camera);
}

void render_set_view_projection_into_vertex_constants(real_matrix4x3 const * view, float const (*const projection)[4])
{
    vector4d view_projection[4];
    combine_projection_and_view_matrix(view, projection, reinterpret_cast<float *>(view_projection));
    c_rasterizer_shaders::set_vertex_shader_constant(0, 4, view_projection);
}

void render_set_global_debug_booleans_into_constants(void)
{
}

void render_set_camera_matrix_into_vertex_constants(render_camera const * camera)
{
    vector4d position, backward, up, right;
    set_real_vector4d(&position, camera->position.x, camera->position.y, camera->position.z, 0.0f);
    set_real_vector4d(&backward, -camera->forward.i, -camera->forward.j, -camera->forward.k, 0.0f);
    set_real_vector4d(&up, camera->up.i, camera->up.j, camera->up.k, 0.0f);

    assert_tag_debug_untracked_jul_11_2011(100, valid_real(up.i) && valid_real(up.j) && valid_real(up.k));
    assert_tag_debug_untracked_jul_11_2011(101, valid_real(backward.i) && valid_real(backward.j) && valid_real(backward.k));
    cross_product3d(reinterpret_cast<vector3d *>(&up), reinterpret_cast<vector3d *>(&backward), reinterpret_cast<vector3d *>(&right));
    assert_tag_debug_untracked_jul_11_2011(104, valid_real(right.i) && valid_real(right.j) && valid_real(right.k));
    normalize3d(reinterpret_cast<vector3d *>(&right));
    right.l = 0.0f;

    c_rasterizer_shaders::set_vertex_shader_constant(6, 1, &backward);
    c_rasterizer_shaders::set_vertex_shader_constant(4, 1, &right);
    c_rasterizer_shaders::set_vertex_shader_constant(5, 1, &up);
    c_rasterizer_shaders::set_vertex_shader_constant(7, 1, &position);
    c_rasterizer_shaders::set_pixel_shader_constant(16, 1, &position);
}

void render_setup_tiling_constants(long player_window_index, float near_distance, float far_distance)
{
    render_camera const * camera = c_player_view::get_global_player_view(player_window_index)->get_view_stack_element()->get_render_camera();
    vector4d position, forward, up, left;
    set_real_vector4d(&position, camera->position.x, camera->position.y, camera->position.z, 0.0f);
    set_real_vector4d(&forward, camera->forward.i, camera->forward.j, camera->forward.k, 0.0f);
    set_real_vector4d(&up, camera->up.i, camera->up.j, camera->up.k, 0.0f);

    assert_tag_debug_untracked_jul_11_2011(147, valid_real(up.i) && valid_real(up.j) && valid_real(up.k));
    assert_tag_debug_untracked_jul_11_2011(148, valid_real(forward.i) && valid_real(forward.j) && valid_real(forward.k));
    cross_product3d(reinterpret_cast<vector3d *>(&up), reinterpret_cast<vector3d *>(&forward), reinterpret_cast<vector3d *>(&left));
    assert_tag_debug_untracked_jul_11_2011(150, valid_real(left.i) && valid_real(left.j) && valid_real(left.k));
    normalize3d(reinterpret_cast<vector3d *>(&left));
    left.l = 0.0f;

    float vertical_angle = camera->vertical_field_of_view > 0.759203315f ? camera->vertical_field_of_view : 0.759203315f;
    float aspect_ratio = float(camera->render_pixel_bounds.x1 - camera->render_pixel_bounds.x0) /
        float(camera->render_pixel_bounds.y1 - camera->render_pixel_bounds.y0);
    float screen_half_height = tan(vertical_angle / 2.0f) * far_distance;
    float half_tile_width = screen_half_height * aspect_ratio;

    vector3d size;
    size.i = far_distance - near_distance;
    size.j = 2.0f * half_tile_width;
    size.k = 2.0f * screen_half_height;
    vector3d offset;
    offset.i = near_distance;
    offset.j = -half_tile_width;
    offset.k = -screen_half_height;

    vector4d origin;
    origin.i = position.i + forward.i * offset.i + left.i * offset.j + up.i * offset.k;
    origin.j = position.j + forward.j * offset.i + left.j * offset.j + up.j * offset.k;
    origin.k = position.k + forward.k * offset.i + left.k * offset.j + up.k * offset.k;

    vector4d tile_to_world[3];
    tile_to_world[0].i = forward.i * size.i;
    tile_to_world[0].j = left.i * size.j;
    tile_to_world[0].k = up.i * size.k;
    tile_to_world[0].l = origin.i;
    tile_to_world[1].i = forward.j * size.i;
    tile_to_world[1].j = left.j * size.j;
    tile_to_world[1].k = up.j * size.k;
    tile_to_world[1].l = origin.j;
    tile_to_world[2].i = forward.k * size.i;
    tile_to_world[2].j = left.k * size.j;
    tile_to_world[2].k = up.k * size.k;
    tile_to_world[2].l = origin.k;

    vector4d world_to_tile[3];
    world_to_tile[0].i = forward.i / size.i;
    world_to_tile[0].j = forward.j / size.i;
    world_to_tile[0].k = forward.k / size.i;
    world_to_tile[0].l = -(origin.i * forward.i + origin.j * forward.j + origin.k * forward.k) / size.i;
    world_to_tile[1].i = left.i / size.j;
    world_to_tile[1].j = left.j / size.j;
    world_to_tile[1].k = left.k / size.j;
    world_to_tile[1].l = -(origin.i * left.i + origin.j * left.j + origin.k * left.k) / size.j;
    world_to_tile[2].i = up.i / size.k;
    world_to_tile[2].j = up.j / size.k;
    world_to_tile[2].k = up.k / size.k;
    world_to_tile[2].l = -(origin.i * up.i + origin.j * up.j + origin.k * up.k) / size.k;

    c_rasterizer_shaders::set_vertex_shader_constant(26, 3, world_to_tile);
    c_rasterizer_shaders::set_vertex_shader_constant(23, 3, tile_to_world);

    if (render_weather_bounds)
    {
        real_rectangle3d bounds;
        bounds.x0 = -size.i / 2.0f;
        bounds.x1 = size.i / 2.0f;
        bounds.y0 = -size.j / 2.0f;
        bounds.y1 = size.j / 2.0f;
        bounds.z0 = -size.k / 2.0f;
        bounds.z1 = size.k / 2.0f;

        real_matrix4x3 matrix;
        matrix.scale = 1.0f;
        matrix.forward = *reinterpret_cast<vector3d *>(&forward);
        matrix.left = *reinterpret_cast<vector3d *>(&left);
        matrix.up = *reinterpret_cast<vector3d *>(&up);
        real_point3d center;
        center.x = position.i + forward.i * (offset.i + size.i / 2.0f) + left.i * (offset.j + size.j / 2.0f) + up.i * (offset.k + size.k / 2.0f);
        center.y = position.j + forward.j * (offset.i + size.i / 2.0f) + left.j * (offset.j + size.j / 2.0f) + up.j * (offset.k + size.k / 2.0f);
        center.z = position.k + forward.k * (offset.i + size.i / 2.0f) + left.k * (offset.j + size.j / 2.0f) + up.k * (offset.k + size.k / 2.0f);
        matrix.position = center;
        render_debug_box_outline_oriented(false, &bounds, &matrix, global_real_argb_red);
    }
}

void combine_projection_and_view_matrix(real_matrix4x3 const * view, float const (*const projection)[4], float *const result)
{
    long element_index;
    float const * view_values = &view->n[0][0];
    float const * projection_matrix = &projection[0][0];
    float scale = 1.0f;
    long k = 0;
    for (long i = 0; i < 4; ++i)
    {
        for (element_index = 0; element_index < 4; ++element_index)
        {
            assert_tag_debug_untracked_jul_11_2011(228, k>=0 && k<16);
            result[k] = scale * (projection_matrix[i] * view_values[element_index * 3] + projection_matrix[i + 4] * view_values[element_index * 3 + 1] + projection_matrix[i + 8] * view_values[element_index * 3 + 2]);
            ++k;
        }
        assert_tag_debug_untracked_jul_11_2011(233, (k - 1)>=0 && (k - 1)<16);
        result[k - 1] = result[k - 1] + (scale) * (projection_matrix[i + 12]);
    }
}
