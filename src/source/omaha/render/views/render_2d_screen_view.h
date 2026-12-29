#pragma once
#ifndef __RENDER_2D_SCREEN_VIEW_H__
#define __RENDER_2D_SCREEN_VIEW_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"

/* ---------- constants */

/* ---------- definitions */

struct s_observer_result;
class c_view_stack;

class c_ui_view
{
public:
    c_ui_view(void);

    static c_ui_view * get(void);
    static c_view_stack * get_view_stack_element(void);

    void setup_camera(s_observer_result const * observer, e_surface render_surface);
    void render(void);
    void set_is_screenshot(bool is_screenshot);

private:
    bool m_is_screenshot;      // 0x0
    e_surface m_render_surface; // 0x4

    static c_ui_view g_ui_view;
};

class c_fullscreen_view
{
public:
    static c_fullscreen_view * get(void);
    static c_view_stack * get_view_stack_element(void);
    static void render_setup(void);
    static void render_blank_frame(rgb_color const * background_color);
    static void render_post_player_views(long player_window_count);
    static void render_debug_stuff_while_loading(void);

    void setup_camera(s_observer_result const * observer);
    void render(void);

private:
    static c_fullscreen_view g_fullscreen_view;
};

/* ---------- prototypes */

/* ---------- globals */

extern c_view_stack g_2d_view_stack_element;

/* ---------- public code */

#endif // __RENDER_2D_SCREEN_VIEW_H__

