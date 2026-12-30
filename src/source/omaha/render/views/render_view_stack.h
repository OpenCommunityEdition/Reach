#pragma once
#ifndef __RENDER_VIEW_STACK_H__
#define __RENDER_VIEW_STACK_H__

/* ---------- headers */

#include "omaha\render\render_cameras.h"

/* ---------- constants */

/* ---------- definitions */

class c_view_stack
{
public:
    static c_view_stack * top(void);
    static c_view_stack * bottom(void);
    static void begin(c_view_stack * view, void (* callback)(void));
    static void end(void);
    static void abort_current_view_stack(void);
    static long get_current_stack_level(void);
    void get_matrix(real_matrix4x3 * camera);
    void set_cameras(render_camera const * render_cam, render_camera const * rasterizer_cam);

    render_camera * get_rasterizer_camera_modifiable(void);
    render_camera const * get_rasterizer_camera(void) const;
    render_camera * get_render_camera_modifiable(void);
    render_camera const * get_render_camera(void) const;
    render_projection const * get_rasterizer_projection(void) const;
    render_projection * get_rasterizer_projection_modifiable(void);
    render_projection * get_render_projection_modifiable(void);
    render_projection const * get_render_projection(void) const;

private:
    static long g_view_stack_top;
    static c_view_stack * g_view_stack[];

    render_camera m_rasterizer_camera;
    render_projection m_rasterizer_projection;
    render_camera m_render_camera;
    render_projection m_render_projection;
    void (*m_callback)(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_VIEW_STACK_H__

