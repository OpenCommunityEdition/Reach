#pragma once
#ifndef __RENDER_LIGHTS_H__
#define __RENDER_LIGHTS_H__


enum e_output_user_index;
class c_lights_view
{
public:
    void render(e_output_user_index user_index, long window_index, struct D3DSurface * color, struct D3DSurface * depth, class c_rasterizer_texture_ref * diffuse, class c_rasterizer_texture_ref * specular, class c_rasterizer_texture_ref * shadow, bool render_to_texture);
    static c_lights_view * get(void);
    static void submit_attachments(e_output_user_index output_user_index);
    void clear_simple_light_draw_list(e_output_user_index output_user_index);
    void clear_cheap_screenspace_light_draw_list(void);
    void build_simple_light_draw_list(long player_window_index);
    void add_structure_marker_cheap_screenspace_lights_to_draw_list(void);
    void submit_simple_light_draw_list_to_shader(void) const;
    void submit_simple_light_draw_list_to_vertex_shader(void) const;
    void submit_simple_light_draw_list_to_vertex_shader(long start, long count);
    void set_light_intensity_scale(float scale);
};

/* ---------- globals */

extern bool debug_lights;
extern bool debug_light_passes;

#endif // __RENDER_LIGHTS_H__
