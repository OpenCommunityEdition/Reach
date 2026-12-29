#pragma once
#ifndef __CUI_RENDER_VIEW_H__
#define __CUI_RENDER_VIEW_H__

/* ---------- headers */

#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"

/* ---------- constants */

enum e_cui_camera_pivot_corner
{
    _cui_camera_pivot_corner_top_left = 0,
    _cui_camera_pivot_corner_top_right = 1,
    _cui_camera_pivot_corner_bottom_right = 2,
    _cui_camera_pivot_corner_bottom_left = 3,
    k_cui_camera_pivot_corner_count
};

/* ---------- definitions */

struct s_cui_overlay_camera_definition
{
    long resolution_name;
    c_enum_no_init<e_cui_camera_pivot_corner, char, _cui_camera_pivot_corner_top_left, k_cui_camera_pivot_corner_count, s_default_enum_string_resolver> pivot_corner;
    char unused0;
    short unused1;
    float z_near;
    float z_far;
    float roll_degrees;
    float pitch_degrees;
};

struct s_cui_render_camera
{
    s_cui_render_camera(void);

    real_matrix4x3 rotation;
    real_point3d position;
};

class c_cui_render_view
{
public:
    enum e_camera
    {
        _camera_2d = 0,
        _camera_3d = 1,
        k_camera_count
    };

    enum e_projection
    {
        _projection_perspective = 0,
        _projection_orthographic = 1,
        k_projection_count
    };

    c_cui_render_view(e_camera camera, e_projection projection);

    void initialize(s_cui_overlay_camera_definition const * camera_definition, float width, float height);

    real_matrix4x3 const * get_default_camera_matrix(void) const
    {
        return m_active_model_view_matrix;
    }

    real_matrix4x3 const * get_2d_camera_matrix(void) const
    {
        return &m_2d_model_view_matrix;
    }

    real_matrix4x3 const * get_3d_camera_matrix(void) const
    {
        return &m_3d_model_view_matrix;
    }

    float const * get_default_projection_matrix(void) const
    {
        return m_active_projection_matrix;
    }

    float const * get_perspective_projection_matrix(void) const
    {
        return m_perspective_projection_matrix;
    }

    float const * get_orthographic_projection_matrix(void) const
    {
        return m_orthographic_projection_matrix;
    }

private:
    s_cui_render_camera m_camera;
    real_matrix4x3 m_2d_model_view_matrix;
    real_matrix4x3 m_3d_model_view_matrix;
    real_matrix4x3 const * m_active_model_view_matrix;
    float m_perspective_projection_matrix[16];
    float m_orthographic_projection_matrix[16];
    float const * m_active_projection_matrix;
};

class c_cui_render_views
{
public:
    c_cui_render_views(e_window_index window_index, e_surface surface);

    c_cui_render_view const * get_window_view(void) const
    {
        return &m_window_view;
    }

    c_cui_render_view const * get_offscreen_surface_view(void) const
    {
        return &m_surface_view;
    }

private:
    s_cui_overlay_camera_definition m_camera_definition;
    c_cui_render_view m_window_view;
    c_cui_render_view m_surface_view;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_RENDER_VIEW_H__

