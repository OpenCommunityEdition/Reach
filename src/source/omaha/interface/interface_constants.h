#pragma once
#ifndef __INTERFACE_CONSTANTS_H__
#define __INTERFACE_CONSTANTS_H__

/* ---------- headers */

#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    NUMBER_OF_INTERFACE_TAGS = 14,
};

enum e_authored_ui_aspect_ratio
{
    _authored_ui_aspect_ratio_16x9 = 0,
    _authored_ui_aspect_ratio_4x3,
    k_authored_ui_aspect_ratio_count
};

/* ---------- definitions */

struct rasterizer_vertex_screen;
union short_rectangle2d;

/* ---------- prototypes */

extern void interface_get_current_display_or_window_settings(short_rectangle2d * out_render_bounds, short_rectangle2d * out_render_title_safe_bounds, short_rectangle2d * out_display_bounds, short_rectangle2d * out_display_title_safe_bounds);
extern void interface_get_current_display_settings(
    short_rectangle2d * render_bounds,
    short_rectangle2d * render_title_safe_bounds,
    short_rectangle2d * display_bounds,
    short_rectangle2d * display_title_safe_bounds);

extern void interface_get_current_window_settings(
    short_rectangle2d * render_bounds,
    short_rectangle2d * render_title_safe_bounds,
    short_rectangle2d * display_bounds,
    short_rectangle2d * display_title_safe_bounds);

extern e_authored_ui_aspect_ratio interface_get_closest_authored_ui_aspect_ratio(void);
extern int16_point2d interface_get_closest_authoring_screen_dimensions(void);
extern int16_point2d interface_get_content_authoring_screen_dimensions(void);
extern vector2d interface_get_aspect_ratio_scaling(void);
extern vector2d interface_get_authoring_to_target_dimensions_scaling(void);
extern vector2d interface_get_authoring_aspect_conversion_scaling(e_authored_ui_aspect_ratio destination_aspect);
extern void interface_scale_screenspace_vertices_for_xenon_scaler(rasterizer_vertex_screen * vertices, long vertex_count, vector2d const * aspect_ratio_scale);
extern void interface_scale_points_for_xenon_scaler(int16_point2d * points, long point_count, vector2d const * aspect_ratio_scale);
extern void interface_scale_points_for_xenon_scaler(real_point2d * points, long point_count, vector2d const * aspect_ratio_scale);
extern void interface_scale_rectangle2d_for_xenon_scaler(short_rectangle2d * rectangle, vector2d const * aspect_ratio_scale);
extern void interface_scale_real_rectangle2d_for_xenon_scaler(real_rectangle2d * rectangle, vector2d const * aspect_ratio_scale);
extern real_point3d * interface_get_render_camera_position(real_point3d * position);
extern vector3d * interface_get_render_camera_forward(vector3d * forward);
extern vector3d * interface_get_render_camera_up(vector3d * up);
extern bool interface_is_split_screen(void);
extern bool interface_is_hi_rez_split_screen(void);

/* ---------- globals */

/* ---------- public code */

#endif // __INTERFACE_CONSTANTS_H__
