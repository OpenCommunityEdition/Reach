#pragma once
#ifndef __RENDER_RAIN_OCCLUSION_H__
#define __RENDER_RAIN_OCCLUSION_H__

/* ---------- headers */

#include "omaha\units\units.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\render\views\render_player_view.h"
#include "omaha\render\views\render_view.h"
#include "omaha\visibility\visibility_collection.h"
#include "omaha\visibility\visibility.h"

/* ---------- constants */

/* ---------- definitions */

enum e_pass;

struct s_oriented_bounding_box
{
    real_matrix4x3 transform;
    vector3d half_size;
};

struct s_rain_visibility_input : s_visibility_input
{
    unsigned char m_region_storage[0x1A150 - sizeof(s_visibility_input)];
};

class c_rain_occlusion_view : public c_world_view
{
public:
    static c_rain_occlusion_view * get(void);
    static c_view_stack * get_view_stack_element(void);
    static void render_setup(void);
    bool setup_shadow_camera_and_projection(long width, long height);
    void build_visibility_projection(void);
    void compute_visibility(void);
    void submit_visibility_and_render(void);
    void render(e_output_user_index user, long player_window);
    void set_rain_occlusion_setting(s_rain_occlusion_parameter * settings);
    void rain_occlusion_from_design_tag(e_pass pass, bool cull, bool all_instances);
    static c_rain_occlusion_view g_rain_occlusion_view;

private:
    s_oriented_bounding_box bounds;
    render_camera camera;
    visibility_projection visibility;
    unsigned char m_visibility_reserved[0x230 - sizeof(visibility_projection)];
    render_projection projection;
    s_rain_occlusion_parameter * settings;
};

/* ---------- prototypes */

extern void render_camera_build_orthogonal_projection(s_oriented_bounding_box const * bounds, short_rectangle2d const * viewport, render_projection * projection);
extern void render_visibility_build_projection(render_camera const * camera, render_projection const * projection, s_cluster_reference cluster, visibility_projection * result);
extern void render_debug_rain_occlusion(bool enabled);
extern void debug_render_rain_occlusion(void);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_RAIN_OCCLUSION_H__

