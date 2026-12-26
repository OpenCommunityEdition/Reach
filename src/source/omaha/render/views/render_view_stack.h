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

    render_camera * get_rasterizer_camera_modifiable(void);
    render_projection * get_render_projection_modifiable(void);
    render_projection const * get_render_projection(void) const;

private:
    render_camera m_rasterizer_camera;
    render_projection m_rasterizer_projection;
    render_camera m_render_camera;
    render_projection m_render_projection;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_VIEW_STACK_H__

