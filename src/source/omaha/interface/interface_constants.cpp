/* ---------- headers */

#include "omaha\interface\interface_constants.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_globals.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_vertex_definitions.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\views\render_view_stack.h"

#include <string.h>

/* ---------- constants */

#define INTERFACE_CONSTANTS_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\interface_constants.cpp"

/* ---------- definitions */

/* ---------- prototypes */

static render_camera const * get_render_camera(void);
static void calculate_aspect_ratio_scaling(void);
static void calculate_authoring_to_target_dimensions_scaling(void);

/* ---------- globals */

/* ---------- private variables */

static int16_point2d const authored_bounds_table[] =
{
    { static_cast<short>(k_default_render_resolution_x), static_cast<short>(k_default_render_resolution_y) },
    { 640, 480 }
};

static vector2d g_aspect_ratio_scale = { { 1.0f, 1.0f } };
static vector2d g_aspect_ratio_scale_for_gui_elements = { { 1.0f, 1.0f } };

/* ---------- public code */

void interface_get_current_display_or_window_settings(
    short_rectangle2d * out_render_bounds,
    short_rectangle2d * out_render_title_safe_bounds,
    short_rectangle2d * out_display_bounds,
    short_rectangle2d * out_display_title_safe_bounds)
{
    if (c_view_stack::top() != NULL)
    {
        interface_get_current_window_settings(out_render_bounds, out_render_title_safe_bounds, out_display_bounds, out_display_title_safe_bounds);
    }
    else
    {
        interface_get_current_display_settings(out_render_bounds, out_render_title_safe_bounds, out_display_bounds, out_display_title_safe_bounds);
    }
}

void interface_get_current_display_settings(
    short_rectangle2d * out_render_bounds,
    short_rectangle2d * out_render_title_safe_bounds,
    short_rectangle2d * out_display_bounds,
    short_rectangle2d * out_display_title_safe_bounds)
{
    if (out_render_bounds != NULL)
    {
        c_rasterizer::get_fullscreen_render_pixel_bounds(out_render_bounds);
    }
    if (out_render_title_safe_bounds != NULL)
    {
        c_rasterizer::get_fullscreen_render_title_safe_pixel_bounds(out_render_title_safe_bounds);
    }
    if (out_display_bounds != NULL)
    {
        if (c_rasterizer::get_is_widescreen())
        {
            c_rasterizer::get_fullscreen_render_pixel_bounds(out_display_bounds);
        }
        else
        {
            set_rectangle2d(out_display_bounds, 0, 640, 0, 480);
        }
    }
    if (out_display_title_safe_bounds != NULL)
    {
        if (c_rasterizer::get_is_widescreen())
        {
            c_rasterizer::get_fullscreen_render_title_safe_pixel_bounds(out_display_title_safe_bounds);
        }
        else if (c_rasterizer::get_is_high_definition())
        {
            set_rectangle2d(out_display_title_safe_bounds, 32, 608, 24, 456);
        }
        else
        {
            set_rectangle2d(out_display_title_safe_bounds, 48, 592, 36, 444);
        }
    }
}

void interface_get_current_window_settings(
    short_rectangle2d * out_render_window_bounds,
    short_rectangle2d * out_render_window_title_safe_bounds,
    short_rectangle2d * out_display_window_bounds,
    short_rectangle2d * out_display_window_title_safe_bounds)
{
    assert_decomp(c_view_stack::top(), INTERFACE_CONSTANTS_FILE, 139);

    render_camera const * r_camera = c_view_stack::top()->get_rasterizer_camera();

    if (out_render_window_bounds != NULL)
    {
        *out_render_window_bounds = r_camera->window_pixel_bounds;
    }

    if (out_render_window_title_safe_bounds != NULL)
    {
        *out_render_window_title_safe_bounds = r_camera->window_title_safe_pixel_bounds;
    }

    if (out_display_window_bounds != NULL || out_display_window_title_safe_bounds != NULL)
    {
        vector2d aspect_ratio_scaling = interface_get_aspect_ratio_scaling();

        aspect_ratio_scaling.i = 1.0f / aspect_ratio_scaling.i;
        aspect_ratio_scaling.j = 1.0f / aspect_ratio_scaling.j;

        if (out_display_window_bounds != NULL)
        {
            *out_display_window_bounds = r_camera->window_pixel_bounds;
            interface_scale_rectangle2d_for_xenon_scaler(out_display_window_bounds, &aspect_ratio_scaling);
        }

        if (out_display_window_title_safe_bounds != NULL)
        {
            *out_display_window_title_safe_bounds = r_camera->window_title_safe_pixel_bounds;
            interface_scale_rectangle2d_for_xenon_scaler(out_display_window_title_safe_bounds, &aspect_ratio_scaling);
        }
    }
}

e_authored_ui_aspect_ratio interface_get_closest_authored_ui_aspect_ratio(void)
{
    e_authored_ui_aspect_ratio result_aspect_ratio = _authored_ui_aspect_ratio_16x9;

    short_rectangle2d render_window_bounds;
    interface_get_current_display_settings(NULL, NULL, &render_window_bounds, NULL);
    if (render_window_bounds.x1 - render_window_bounds.x0 == authored_bounds_table[_authored_ui_aspect_ratio_4x3].x &&
        render_window_bounds.y1 - render_window_bounds.y0 == authored_bounds_table[_authored_ui_aspect_ratio_4x3].y)
    {
        result_aspect_ratio = _authored_ui_aspect_ratio_4x3;
    }

    return result_aspect_ratio;
}

int16_point2d interface_get_closest_authoring_screen_dimensions(void)
{
    e_authored_ui_aspect_ratio aspect_ratio = interface_get_closest_authored_ui_aspect_ratio();
    assert_decomp(VALID_INDEX(aspect_ratio, k_authored_ui_aspect_ratio_count), INTERFACE_CONSTANTS_FILE, 195);
    return authored_bounds_table[aspect_ratio];
}

int16_point2d interface_get_content_authoring_screen_dimensions(void)
{
    return authored_bounds_table[_authored_ui_aspect_ratio_16x9];
}

vector2d interface_get_aspect_ratio_scaling(void)
{
    calculate_aspect_ratio_scaling();
    return g_aspect_ratio_scale;
}

vector2d interface_get_authoring_to_target_dimensions_scaling(void)
{
    calculate_authoring_to_target_dimensions_scaling();
    vector2d scale = g_aspect_ratio_scale_for_gui_elements;
    return scale;
}

vector2d interface_get_authoring_aspect_conversion_scaling(e_authored_ui_aspect_ratio destination_aspect)
{
    vector2d aspect_ratio_scale;
    aspect_ratio_scale.i = 1.0f;
    aspect_ratio_scale.j = 1.0f;

    s_user_interface_shared_globals const * ui_shared_globals = user_interface_shared_tag_globals_try_and_get();
    if (ui_shared_globals != NULL)
    {
        assert_decomp(VALID_INDEX(destination_aspect, NUMBEROF(ui_shared_globals->aspect_ratio_content_scale_factor)), INTERFACE_CONSTANTS_FILE, 233);
        aspect_ratio_scale = ui_shared_globals->aspect_ratio_content_scale_factor[destination_aspect];
    }
    return aspect_ratio_scale;
}

void interface_scale_screenspace_vertices_for_xenon_scaler(
    rasterizer_vertex_screen * vertices,
    long vertex_count,
    vector2d const * aspect_ratio_scale)
{
    while (--vertex_count >= 0)
    {
        vertices[vertex_count].position.x *= aspect_ratio_scale->i;
        vertices[vertex_count].position.y *= aspect_ratio_scale->j;
    }
}

void interface_scale_points_for_xenon_scaler(
    int16_point2d * points,
    long point_count,
    vector2d const * aspect_ratio_scale)
{
    while (--point_count >= 0)
    {
        points[point_count].x = static_cast<short>(static_cast<float>(points[point_count].x) * aspect_ratio_scale->i);
        points[point_count].y = static_cast<short>(static_cast<float>(points[point_count].y) * aspect_ratio_scale->j);
    }
}

void interface_scale_points_for_xenon_scaler(
    real_point2d * points,
    long point_count,
    vector2d const * aspect_ratio_scale)
{
    while (--point_count >= 0)
    {
        points[point_count].x *= aspect_ratio_scale->i;
        points[point_count].y *= aspect_ratio_scale->j;
    }
}

void interface_scale_rectangle2d_for_xenon_scaler(
    short_rectangle2d * rectangle,
    vector2d const * aspect_ratio_scale)
{
    rectangle->x0 = static_cast<short>(static_cast<float>(rectangle->x0) * aspect_ratio_scale->i);
    rectangle->x1 = static_cast<short>(static_cast<float>(rectangle->x1) * aspect_ratio_scale->i);
    rectangle->y0 = static_cast<short>(static_cast<float>(rectangle->y0) * aspect_ratio_scale->j);
    rectangle->y1 = static_cast<short>(static_cast<float>(rectangle->y1) * aspect_ratio_scale->j);
}

void interface_scale_real_rectangle2d_for_xenon_scaler(
    real_rectangle2d * rectangle,
    vector2d const * aspect_ratio_scale)
{
    rectangle->x0 *= aspect_ratio_scale->i;
    rectangle->x1 *= aspect_ratio_scale->i;
    rectangle->y0 *= aspect_ratio_scale->j;
    rectangle->y1 *= aspect_ratio_scale->j;
}

real_point3d * interface_get_render_camera_position(real_point3d * position)
{
    render_camera const * camera = get_render_camera();

    assert_decomp(position!=NULL, INTERFACE_CONSTANTS_FILE, 311);

    if (camera != NULL)
    {
        *position = camera->position;
    }
    else
    {
        memset(position, 0, sizeof(real_point3d));
    }

    return position;
}

vector3d * interface_get_render_camera_forward(vector3d * forward)
{
    render_camera const * camera = get_render_camera();

    assert_decomp(forward!=NULL, INTERFACE_CONSTANTS_FILE, 330);

    if (camera != NULL)
    {
        *forward = camera->forward;
    }
    else
    {
        memset(forward, 0, sizeof(vector3d));
    }

    return forward;
}

vector3d * interface_get_render_camera_up(vector3d * up)
{
    render_camera const * camera = get_render_camera();

    assert_decomp(up!=NULL, INTERFACE_CONSTANTS_FILE, 349);

    if (camera != NULL)
    {
        *up = camera->up;
    }
    else
    {
        memset(up, 0, sizeof(vector3d));
    }

    return up;
}

bool interface_is_split_screen(void)
{
    bool split_screen = user_interface_controller_get_signed_in_controller_count() > 1;
    return split_screen;
}

bool interface_is_hi_rez_split_screen(void)
{
    bool is_high_rez_split_screen = false;
    return is_high_rez_split_screen;
}

/* ---------- private code */

static render_camera const * get_render_camera(void)
{
    c_view_stack const * top = c_view_stack::top();
    render_camera const * camera = top != NULL ? top->get_rasterizer_camera() : NULL;
    return camera;
}

static void calculate_aspect_ratio_scaling(void)
{
    bool const calculate_aspect_ratio_scale = !c_rasterizer::get_is_widescreen();
    if (calculate_aspect_ratio_scale)
    {
        static long x_display_width = 0;
        static long x_display_height = 0;
        static long x_render_target_width = 0;
        static long x_render_target_height = 0;

        short_rectangle2d render_target_bounds;
        short_rectangle2d display_bounds;

        interface_get_current_display_settings(&render_target_bounds, NULL, &display_bounds, NULL);

        if (display_bounds.x1 - display_bounds.x0 != x_display_width
            || display_bounds.y1 - display_bounds.y0 != x_display_height
            || render_target_bounds.x1 - render_target_bounds.x0 != x_render_target_width
            || render_target_bounds.y1 - render_target_bounds.y0 != x_render_target_height)
        {
            x_display_width = display_bounds.x1 - display_bounds.x0;
            x_display_height = display_bounds.y1 - display_bounds.y0;
            x_render_target_width = render_target_bounds.x1 - render_target_bounds.x0;
            x_render_target_height = render_target_bounds.y1 - render_target_bounds.y0;

            if (x_display_width != 0 && x_display_height != 0)
            {
                g_aspect_ratio_scale.i = static_cast<float>(x_render_target_width) / static_cast<float>(x_display_width);
                g_aspect_ratio_scale.j = static_cast<float>(x_render_target_height) / static_cast<float>(x_display_height);
            }
            else
            {
                g_aspect_ratio_scale.i = 1.0f;
                g_aspect_ratio_scale.j = 1.0f;
            }
        }
    }
}

static void calculate_authoring_to_target_dimensions_scaling(void)
{
    bool const calculate_aspect_ratio_scale = !c_rasterizer::get_is_widescreen();
    if (calculate_aspect_ratio_scale)
    {
        static long x_target_width = 0;
        static long x_target_height = 0;

        short_rectangle2d display_bounds;
        interface_get_current_display_settings(NULL, NULL, &display_bounds, NULL);

        if (display_bounds.x1 - display_bounds.x0 != x_target_width
            || display_bounds.y1 - display_bounds.y0 != x_target_height)
        {
            x_target_width = display_bounds.x1 - display_bounds.x0;
            x_target_height = display_bounds.y1 - display_bounds.y0;

            if (x_target_width != 0 && x_target_height != 0)
            {
                int16_point2d authoring_bounds = interface_get_closest_authoring_screen_dimensions();
                float const aspect_width = static_cast<float>(x_target_width) / static_cast<float>(authoring_bounds.x);
                float const aspect_height = static_cast<float>(x_target_height) / static_cast<float>(authoring_bounds.y);

                g_aspect_ratio_scale_for_gui_elements.i = (aspect_width > aspect_height) ? aspect_height : aspect_width;
                g_aspect_ratio_scale_for_gui_elements.j = (aspect_width > aspect_height) ? aspect_height : aspect_width;
            }
            else
            {
                g_aspect_ratio_scale_for_gui_elements.i = 1.0f;
                g_aspect_ratio_scale_for_gui_elements.j = 1.0f;
            }
        }
    }
}
