#pragma once
#ifndef __RENDER_TEXTURE_CAMERA_VIEW_H__
#define __RENDER_TEXTURE_CAMERA_VIEW_H__

/* ---------- headers */
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\rasterizer\rasterizer_textures.h"


/* ---------- constants */

/* ---------- definitions */
struct D3DSurface;
struct s_observer_result;
class c_view_stack;
enum e_output_user_index;

class c_texture_camera_view
{
public:
    static c_texture_camera_view * get(void) { return &g_texture_camera_view; }
    void initialize(void);
    void setup_camera(s_observer_result const * observer_result, e_output_user_index output_user_index);
    static c_view_stack * get_view_stack_element(void);
    void render_texture_camera(long player_window_index);
    static void render_setup(void);
    void set_render_flags(unsigned long flags) { m_render_flags = flags; }
    void set_render_target(c_rasterizer_texture_ref color_target, c_rasterizer_texture_ref depth_target, c_rasterizer_texture_ref a3, long a4, e_surface surface, c_rasterizer_texture_ref a6)
    {
        m_color_texture = color_target;
        m_depth_texture = depth_target;
        m_texture_3 = a3;
        m_render_target_param = a4;
        m_surface = surface;
        m_texture_4 = a6;
    }
    void set_render_target(D3DSurface * color_surface, D3DSurface * depth_surface, D3DSurface * a3, long a4, D3DSurface * a5)
    {
        m_color_surface = color_surface;
        m_depth_surface = depth_surface;
        m_surface_3 = a3;
        m_render_target_param = a4;
        m_surface_4 = a5;
    }
protected:
    static c_texture_camera_view g_texture_camera_view;
    unsigned char m_pad_00[0xA30];
    unsigned long m_render_flags;
    unsigned char m_pad_A34[0x10];
    c_rasterizer_texture_ref m_color_texture;
    c_rasterizer_texture_ref m_depth_texture;
    c_rasterizer_texture_ref m_texture_3;
    c_rasterizer_texture_ref m_texture_4;
    long m_render_target_param;
    D3DSurface * m_color_surface;
    D3DSurface * m_depth_surface;
    D3DSurface * m_surface_3;
    D3DSurface * m_surface_4;
    e_surface m_surface;
};


/* ---------- prototypes */

extern void render_texture_camera_on(void);
extern void render_texture_camera_render_mode(long mode);
extern void render_texture_camera_attach_to_object(long object_index, long marker_name);
extern void render_texture_camera_align_to_attached_object(void);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_TEXTURE_CAMERA_VIEW_H__

