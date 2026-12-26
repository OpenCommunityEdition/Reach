/* ---------- headers */

#include "omaha\interface\cui\cui_render_view.h"

#include <xtl.h>
#include <d3dx9math.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\interface\user_interface.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\matrix_math.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_render_view.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void get_overlay_camera_definition(e_window_index window_index, s_cui_overlay_camera_definition * definition);
void build_ui_to_world_matrix(float half_width, float half_height, real_matrix4x3 * matrix);
void build_2d_camera_matrix(s_cui_overlay_camera_definition const * camera_definition, real_matrix4x3 * matrix);
void build_3d_camera(s_cui_overlay_camera_definition const * camera_definition, float half_width, float half_height, s_cui_render_camera * camera);
void get_camera_rotation_matrices(s_cui_overlay_camera_definition const * camera_definition, real_matrix4x3 * rotation_matrix, real_matrix4x3 * inverse_rotation_matrix);
real_point3d get_camera_position(s_cui_overlay_camera_definition const * camera_definition, real_matrix4x3 const * rotation_matrix, float half_width, float half_height);
real_point3d get_camera_pivot_corner_point(e_cui_camera_pivot_corner pivot_corner, float half_width, float half_height);
void build_3d_camera_matrix(s_cui_render_camera const * camera, real_matrix4x3 * matrix);
void build_perspective_projection_matrix(s_cui_overlay_camera_definition const * camera_definition, float width, float height, float * matrix);
void build_orthographic_projection_matrix(s_cui_overlay_camera_definition const * camera_definition, float width, float height, float * matrix);

/* ---------- globals */

/* ---------- public code */

s_cui_render_camera::s_cui_render_camera(void)
{
    matrix4x3_identity(&rotation);
    set_real_point3d(&position, 0.0f, 0.0f, 0.0f);
}

c_cui_render_view::c_cui_render_view(e_camera camera, e_projection projection) :
    m_camera(),
    m_active_model_view_matrix(NULL),
    m_active_projection_matrix(NULL)
{
    matrix4x3_identity(&m_2d_model_view_matrix);
    matrix4x3_identity(&m_3d_model_view_matrix);
    D3DXMatrixIdentity(reinterpret_cast<D3DXMATRIX *>(m_perspective_projection_matrix));
    D3DXMatrixIdentity(reinterpret_cast<D3DXMATRIX *>(m_orthographic_projection_matrix));

    m_active_model_view_matrix = (camera == _camera_2d) ? &m_2d_model_view_matrix : &m_3d_model_view_matrix;
    m_active_projection_matrix = (projection == _projection_perspective) ? m_perspective_projection_matrix : m_orthographic_projection_matrix;
}

void c_cui_render_view::initialize(s_cui_overlay_camera_definition const * camera_definition, float width, float height)
{
    assert_tag_debug_untracked_jul_11_2011(68, camera_definition);

    float half_width = width / 2.0f;
    float half_height = height / 2.0f;

    real_matrix4x3 ui_to_world_matrix;
    build_ui_to_world_matrix(half_width, half_height, &ui_to_world_matrix);
    build_3d_camera(camera_definition, half_width, half_height, &m_camera);

    real_matrix4x3 camera_matrix;
    build_2d_camera_matrix(camera_definition, &camera_matrix);
    matrix4x3_multiply(&camera_matrix, &ui_to_world_matrix, &m_2d_model_view_matrix);

    build_3d_camera_matrix(&m_camera, &camera_matrix);
    matrix4x3_multiply(&camera_matrix, &ui_to_world_matrix, &m_3d_model_view_matrix);

    build_perspective_projection_matrix(camera_definition, width, height, m_perspective_projection_matrix);
    build_orthographic_projection_matrix(camera_definition, width, height, m_orthographic_projection_matrix);
}

c_cui_render_views::c_cui_render_views(e_window_index window_index, e_surface surface) :
    m_window_view(c_cui_render_view::_camera_3d, c_cui_render_view::_projection_perspective),
    m_surface_view(c_cui_render_view::_camera_2d, c_cui_render_view::_projection_perspective)
{
    get_overlay_camera_definition(window_index, &m_camera_definition);

    short_rectangle2d window_bounds;
    interface_get_current_window_settings(&window_bounds, NULL, NULL, NULL);
    m_window_view.initialize(
        &m_camera_definition,
        static_cast<float>(window_bounds.x1 - window_bounds.x0),
        static_cast<float>(window_bounds.y1 - window_bounds.y0));

    c_render_surface * render_surface = c_render_surfaces_interface::get_render_surface(surface);
    s_surface_description const & surface_description = render_surface->get_surface_description();
    m_surface_view.initialize(
        &m_camera_definition,
        static_cast<float>(surface_description.m_surface_width),
        static_cast<float>(surface_description.m_surface_height));
}

/* ---------- private code */

void get_overlay_camera_definition(e_window_index window_index, s_cui_overlay_camera_definition * definition)
{
    s_user_interface_tag_globals const * ui_globals = user_interface_tag_globals_try_and_get();
    long resolution_name = cui_get_window_resolution_name(window_index);
    s_cui_overlay_camera_definition const * camera = NULL;

    if (ui_globals != NULL)
    {
        camera = cui_definitions_find_overlay_camera(&ui_globals->cui_overlay_cameras, resolution_name);
    }

    if (camera != NULL)
    {
        *definition = *camera;
    }
    else
    {
        float z_near = 1152.0f;
        float z_far = 18432.0f;

        definition->resolution_name = resolution_name;
        definition->pivot_corner = _cui_camera_pivot_corner_top_left;
        definition->z_near = z_near;
        definition->z_far = z_far;
        definition->roll_degrees = 0.0f;
        definition->pitch_degrees = 0.0f;
    }
}

void build_ui_to_world_matrix(float half_width, float half_height, real_matrix4x3 * matrix)
{
    real_point3d position;
    position.x = -half_width;
    position.y = -half_height;
    position.z = 0.0f;
    matrix4x3_translation(matrix, &position);

    real_matrix4x3 invert_y;
    matrix4x3_identity(&invert_y);
    invert_y.left.j = -1.0f;
    matrix4x3_multiply(&invert_y, matrix, matrix);
}

void build_2d_camera_matrix(s_cui_overlay_camera_definition const * camera_definition, real_matrix4x3 * matrix)
{
    real_point3d translation;
    translation.x = 0.0f;
    translation.y = 0.0f;
    translation.z = camera_definition->z_near;
    matrix4x3_translation(matrix, &translation);
}

void build_3d_camera(s_cui_overlay_camera_definition const * camera_definition, float half_width, float half_height, s_cui_render_camera * camera)
{
    real_matrix4x3 rotation_matrix;
    get_camera_rotation_matrices(camera_definition, &rotation_matrix, &camera->rotation);
    camera->position = get_camera_position(camera_definition, &rotation_matrix, half_width, half_height);
}

void get_camera_rotation_matrices(s_cui_overlay_camera_definition const * camera_definition, real_matrix4x3 * rotation_matrix, real_matrix4x3 * inverse_rotation_matrix)
{
    float roll = camera_definition->roll_degrees * k_degrees_to_radians;
    float pitch = camera_definition->pitch_degrees * k_degrees_to_radians;

    matrix4x3_rotation_from_axis_and_angle(rotation_matrix, global_forward3d, sine(roll), cosine(roll));

    real_matrix4x3 pitch_rotation;
    matrix4x3_rotation_from_axis_and_angle(&pitch_rotation, global_left3d, sine(pitch), cosine(pitch));

    matrix4x3_multiply(&pitch_rotation, rotation_matrix, rotation_matrix);
    matrix4x3_inverse(rotation_matrix, inverse_rotation_matrix);
}

real_point3d get_camera_position(s_cui_overlay_camera_definition const * camera_definition, real_matrix4x3 const * rotation_matrix, float half_width, float half_height)
{
    real_point3d pivot_point = get_camera_pivot_corner_point(camera_definition->pivot_corner, half_width, half_height);

    real_point3d camera_position;
    camera_position.x = 0.0f;
    camera_position.y = 0.0f;
    camera_position.z = -camera_definition->z_near;

    camera_position.x -= pivot_point.x;
    camera_position.y -= pivot_point.y;
    camera_position.z -= pivot_point.z;

    matrix4x3_transform_point(rotation_matrix, &camera_position, &camera_position);

    camera_position.x += pivot_point.x;
    camera_position.y += pivot_point.y;
    camera_position.z += pivot_point.z;

    return camera_position;
}

real_point3d get_camera_pivot_corner_point(e_cui_camera_pivot_corner pivot_corner, float half_width, float half_height)
{
    real_point3d result;

    switch (pivot_corner)
    {
    case _cui_camera_pivot_corner_top_left:
        set_real_point3d(&result, -half_width, half_height, 0.0f);
        break;
    case _cui_camera_pivot_corner_top_right:
        set_real_point3d(&result, half_width, half_height, 0.0f);
        break;
    case _cui_camera_pivot_corner_bottom_right:
        set_real_point3d(&result, half_width, -half_height, 0.0f);
        break;
    default:
        ; // Fall through to the bottom-left corner.
    case _cui_camera_pivot_corner_bottom_left:
        set_real_point3d(&result, -half_width, -half_height, 0.0f);
        break;
    }

    return result;
}

void build_3d_camera_matrix(s_cui_render_camera const * camera, real_matrix4x3 * matrix)
{
    real_point3d position;
    position.x = -camera->position.x;
    position.y = -camera->position.y;
    position.z = -camera->position.z;

    real_matrix4x3 translation_matrix;
    matrix4x3_translation(&translation_matrix, &position);
    matrix4x3_multiply(&camera->rotation, &translation_matrix, matrix);
}

void build_perspective_projection_matrix(s_cui_overlay_camera_definition const * camera_definition, float width, float height, float * matrix)
{
    float half_pixel_x = -0.5f;
    float offset_y = 0.5f;

    D3DXMATRIX offset;
    D3DXMATRIX perspective;
    D3DXMATRIX result_matrix;

    D3DXMatrixTranslation(&offset, half_pixel_x, offset_y, 0.0f);
    D3DXMatrixPerspectiveLH(&perspective, width, height, camera_definition->z_near, camera_definition->z_far);
    result_matrix = offset * perspective;
    D3DXMatrixTranspose(reinterpret_cast<D3DXMATRIX *>(matrix), &result_matrix);
}

void build_orthographic_projection_matrix(s_cui_overlay_camera_definition const * camera_definition, float width, float height, float * matrix)
{
    float half_pixel_x = -0.5f;
    float offset_y = 0.5f;

    D3DXMATRIX offset;
    D3DXMATRIX orthographic_matrix;
    D3DXMATRIX result_matrix;

    D3DXMatrixTranslation(&offset, half_pixel_x, offset_y, 0.0f);
    D3DXMatrixOrthoLH(&orthographic_matrix, width, height, camera_definition->z_near, camera_definition->z_far);
    result_matrix = offset * orthographic_matrix;
    D3DXMatrixTranspose(reinterpret_cast<D3DXMATRIX *>(matrix), &result_matrix);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
