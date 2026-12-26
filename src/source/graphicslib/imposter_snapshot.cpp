/* ---------- headers */

#include "graphicslib\imposter_snapshot.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\bitmaps\tiff_file.h"
#include "omaha\camera\observer.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\screen_postprocess_xenon.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\sky_atm\atmosphere.h"
#include "omaha\tag_files\files.h"

#include <string.h>

/* ---------- globals */

float const c_imposter_snapshot::k_snapshot_camera_settings[6][6] =
{
    {  1.0f,  0.0f,  0.0f,  0.0f,  0.0f,  1.0f },
    { -1.0f,  0.0f,  0.0f,  0.0f,  0.0f,  1.0f },
    {  0.0f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f },
    {  0.0f, -1.0f,  0.0f,  0.0f,  0.0f,  1.0f },
    {  0.0f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f },
    {  0.0f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f },
};

float const c_imposter_snapshot::k_snapshot_view_light_directions[4][12] =
{
    { 0.0f, 0.5f, 0.5f,  0.0f, 0.0f, 1.0f,  0.0f, 1.0f, 1.0f,  0.0f, 0.0f, 1.0f },
    { 0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.5f,  0.1f, 0.0f, 0.0f,  1.0f, 0.0f, 1.0f },
    { 0.5f, 0.0f, 0.5f, -0.4f, 0.1f, 0.5f,  0.1f, 0.0f, 0.0f,  1.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f },
};

c_view_stack g_snapshot_camera_view_stack_element;
static void * g_tiff_export_handle;

/* ---------- public code */

void c_imposter_snapshot::generate_snapshots(void)
{
    generate_object_snapshots();
    generate_structure_snapshots();
    generate_thumbnails();
}

/* ---------- private code */

c_view_stack * c_imposter_snapshot::get_view_stack_element(void)
{
    return &g_snapshot_camera_view_stack_element;
}

bool c_imposter_snapshot::setup_capture_view_light(long view_index)
{
    bool success = false;

    c_lighting_interface::clear_cached_states();
    c_lighting_interface::clear_cache_per_frame();

    float const * light_dir = k_snapshot_view_light_directions[view_index];
    vector4d color;
    color.i = light_dir[8];
    color.j = light_dir[9];
    color.k = light_dir[10];
    color.l = light_dir[11];

    c_lighting_interface::set_imposter_capturing_light(
        reinterpret_cast<vector3d const *>(light_dir),
        reinterpret_cast<vector3d const *>(light_dir + 3),
        light_dir[6],
        light_dir[7],
        &color);

    success = true;
    return success;
}

void c_imposter_snapshot::setup_camera_internal(
    real_point3d const * center,
    float radius,
    matrix3x3 const * orientation,
    long view_index,
    long width,
    long height)
{
    float far_clip = 10000.0f;
    float cam_dist = radius * far_clip;

    {
        // Expand PIN(view_index, 0, 5) so XDK 9328 keeps both MAX evaluations before the pixel dimensions on the stack.
        long first;
        long clamped;
        long lower;
        if (view_index > 0)
            first = view_index;
        else
            first = 0;

        if (first < 5)
        {
            if (view_index > 0)
                clamped = view_index;
            else
                clamped = 0;
            lower = clamped;
        }
        else
            lower = 5;
        view_index = lower;
    }
    float const * cam = k_snapshot_camera_settings[view_index];

    s_observer_result observer;
    memset(&observer, 0, sizeof(observer));
    matrix3x3_transform_vector(orientation, reinterpret_cast<vector3d const *>(cam), &observer.forward);
    matrix3x3_transform_vector(orientation, reinterpret_cast<vector3d const *>(cam + 3), &observer.up);
    set_real_point3d(
        &observer.position,
        center->x - cam_dist * observer.forward.i,
        center->y - cam_dist * observer.forward.j,
        center->z - cam_dist * observer.forward.k);
    observer.vertical_field_of_view = 2.0f / far_clip;
    observer.field_of_view_scale = 1.0f;

    render_camera * camera = g_snapshot_camera_view_stack_element.get_rasterizer_camera_modifiable();
    camera->render_pixel_bounds.x0 =
        camera->render_title_safe_pixel_bounds.x0 =
        camera->window_pixel_bounds.x0 =
        camera->window_title_safe_pixel_bounds.x0 = 0;
    camera->render_pixel_bounds.y0 =
        camera->render_title_safe_pixel_bounds.y0 =
        camera->window_pixel_bounds.y0 =
        camera->window_title_safe_pixel_bounds.y0 = 0;
    {
        short short_width = static_cast<short>(width);
        camera->render_pixel_bounds.x1 =
            camera->render_title_safe_pixel_bounds.x1 =
            camera->window_pixel_bounds.x1 =
            camera->window_title_safe_pixel_bounds.x1 = short_width;
        short short_height = static_cast<short>(height);
        camera->render_pixel_bounds.y1 =
            camera->render_title_safe_pixel_bounds.y1 =
            camera->window_pixel_bounds.y1 =
            camera->window_title_safe_pixel_bounds.y1 = short_height;
    }
    camera->display_pixel_bounds.x0 = 0;
    camera->display_pixel_bounds.y0 = 0;
    camera->display_pixel_bounds.x1 = 430;
    camera->display_pixel_bounds.y1 = 240;

    render_camera_build_with_z_bound(camera, &observer, cam_dist - radius, cam_dist + radius);
    camera->vertical_field_of_view = observer.vertical_field_of_view;
    camera->field_of_view_scale = observer.field_of_view_scale;
    camera->mirrored = false;
    camera->enlarge_view = false;

    real_rectangle2d frustum_bounds;
    render_camera_build_viewport_frustum_bounds(camera, &frustum_bounds);
    float view_aspect = static_cast<float>(width) / static_cast<float>(height);
    render_camera_build_projection(
        camera,
        &frustum_bounds,
        g_snapshot_camera_view_stack_element.get_rasterizer_projection_modifiable(),
        view_aspect);

    *g_snapshot_camera_view_stack_element.get_render_camera_modifiable() =
        *g_snapshot_camera_view_stack_element.get_rasterizer_camera();
    *g_snapshot_camera_view_stack_element.get_render_projection_modifiable() =
        *g_snapshot_camera_view_stack_element.get_rasterizer_projection();
}

void c_imposter_snapshot::render_setup(void)
{
    c_rasterizer::begin(
        g_snapshot_camera_view_stack_element.get_rasterizer_camera()->render_pixel_bounds,
        g_snapshot_camera_view_stack_element.get_rasterizer_camera()->render_pixel_bounds);
    render_set_camera_into_vertex_constants(
        g_snapshot_camera_view_stack_element.get_rasterizer_camera(),
        g_snapshot_camera_view_stack_element.get_rasterizer_projection());
    c_atmosphere_fog_interface::enable_atmosphere(_atmosphere_constants_type_none, 0);
}

bool c_imposter_snapshot::open_snapshot_file(
    char const * filename,
    long tiles_x,
    long tiles_y,
    long tile_width,
    long tile_height)
{
    char const * tiff_error;
    char const * file_ext = "tif";
    bool success = false;
    char full_path[256];

    csnzprintf(full_path, sizeof(full_path), "%s.%s", filename, file_ext);

    s_file_reference file_ref;
    file_reference_create_from_path(&file_ref, full_path, false);
    success = file_create_parent_directories_if_not_present(&file_ref);
    if (!success)
    {
        goto done;
    }

    tiff_error = tiff_export_begin_tiled(
        &file_ref,
        tile_width * tiles_x,
        tile_height * tiles_y,
        tile_width,
        tile_height,
        4,
        8,
        false,
        &g_tiff_export_handle);
    success = (NULL == tiff_error);

done:
    return success;
}

bool c_imposter_snapshot::add_snapshot_tile(
    long tile_row,
    long tile_col,
    long tile_width,
    long tile_height,
    bool is_depth)
{
    if (!g_tiff_export_handle)
    {
        return false;
    }

    c_rasterizer::wait_for_gpu_idle();

    if (is_depth)
    {
        c_surface::resolve(_surface_depth_stencil, 4);
        c_rasterizer_states::set_z_buffer_mode(static_cast<e_z_buffer_mode>(2));
        c_screen_postprocess::copy(
            2,
            _surface_depth_stencil,
            static_cast<e_surface>(20),
            static_cast<e_sampler_filter_mode>(1),
            _sampler_address_clamp,
            1.0f,
            1.0f,
            1.0f,
            1.0f,
            NULL);
        c_surface::resolve(static_cast<e_surface>(20), 0);
    }
    else
    {
        c_surface::resolve(static_cast<e_surface>(25), 0);
        c_screen_postprocess::setup_rasterizer_for_postprocess(false);
        c_screen_postprocess::copy(
            42,
            static_cast<e_surface>(25),
            static_cast<e_surface>(20),
            static_cast<e_sampler_filter_mode>(1),
            _sampler_address_clamp,
            1.0f / 1.1f,
            1.0f,
            1.0f,
            1.0f,
            NULL);
    }

    c_surface::resolve(static_cast<e_surface>(20), 0);

    c_rasterizer::wait_for_gpu_idle();
    tiff_export_add_tile_from_surface(
        g_tiff_export_handle,
        static_cast<e_surface>(20),
        static_cast<e_surface>(21),
        tile_width * tile_col,
        tile_height * tile_row,
        0,
        0,
        tile_width,
        tile_height);

    return true;
}

bool c_imposter_snapshot::close_snapshot_file(void)
{
    if (g_tiff_export_handle)
    {
        tiff_export_end_tiled(g_tiff_export_handle);
        g_tiff_export_handle = NULL;
        return true;
    }
    else
    {
        return false;
    }
}

void c_imposter_snapshot::setup_thumbnail_camera(
    long object_index,
    vector3d const * forward,
    vector3d const * up,
    long size)
{
    real_point3d obj_center;
    float object_radius;
    get_object_boundings(object_index, &obj_center, &object_radius);

    float z_far = 100.0f;
    float cam_dist = object_radius * z_far;

    s_observer_result observer;
    memset(&observer, 0, sizeof(observer));
    observer.forward = *forward;
    observer.up = *up;
    set_real_point3d(
        &observer.position,
        obj_center.x - cam_dist * observer.forward.i,
        obj_center.y - cam_dist * observer.forward.j,
        obj_center.z - cam_dist * observer.forward.k);
    observer.vertical_field_of_view = 2.0f / z_far;
    observer.field_of_view_scale = 1.0f;

    render_camera * camera = g_snapshot_camera_view_stack_element.get_rasterizer_camera_modifiable();
    camera->render_pixel_bounds.x0 =
        camera->render_title_safe_pixel_bounds.x0 =
        camera->window_pixel_bounds.x0 =
        camera->window_title_safe_pixel_bounds.x0 = 0;
    camera->render_pixel_bounds.y0 =
        camera->render_title_safe_pixel_bounds.y0 =
        camera->window_pixel_bounds.y0 =
        camera->window_title_safe_pixel_bounds.y0 = 0;
    {
        short short_width = static_cast<short>(size);
        camera->render_pixel_bounds.x1 =
            camera->render_title_safe_pixel_bounds.x1 =
            camera->window_pixel_bounds.x1 =
            camera->window_title_safe_pixel_bounds.x1 = short_width;
        short short_height = static_cast<short>(size);
        camera->render_pixel_bounds.y1 =
            camera->render_title_safe_pixel_bounds.y1 =
            camera->window_pixel_bounds.y1 =
            camera->window_title_safe_pixel_bounds.y1 = short_height;
    }
    camera->display_pixel_bounds.x0 = 0;
    camera->display_pixel_bounds.y0 = 0;
    camera->display_pixel_bounds.x1 = 430;
    camera->display_pixel_bounds.y1 = 240;

    render_camera_build_with_z_bound(camera, &observer, cam_dist - object_radius, cam_dist + object_radius);
    camera->vertical_field_of_view = observer.vertical_field_of_view;
    camera->field_of_view_scale = observer.field_of_view_scale;
    camera->mirrored = false;
    camera->enlarge_view = false;

    real_rectangle2d frustum_bounds;
    render_camera_build_viewport_frustum_bounds(camera, &frustum_bounds);
    float view_aspect = 1.0f;
    render_camera_build_projection(
        camera,
        &frustum_bounds,
        g_snapshot_camera_view_stack_element.get_rasterizer_projection_modifiable(),
        view_aspect);

    *g_snapshot_camera_view_stack_element.get_render_camera_modifiable() =
        *g_snapshot_camera_view_stack_element.get_rasterizer_camera();
    *g_snapshot_camera_view_stack_element.get_render_projection_modifiable() =
        *g_snapshot_camera_view_stack_element.get_rasterizer_projection();
}
