#pragma once
#ifndef __RENDER_FIRST_PERSON_VIEW_H__
#define __RENDER_FIRST_PERSON_VIEW_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\render\views\render_view.h"

/* ---------- constants */

/* ---------- definitions */

struct render_camera;
class c_view_stack;

class c_first_person_view :
    public c_world_view
{
public:
    c_first_person_view(void);

    static c_view_stack * get_stack_element(void);
    static c_first_person_view * get(void) { return &g_first_person_view; }
    friend class c_player_view;
    void set_camera_squish_ratio(float squish_ratio);
    void override_projection(bool apply_squish);
    void compute_visibility(e_output_user_index user_index, bool include_first_person_attachments);
    static void render_setup(void);
    void render_single_pass(e_output_user_index user_index);
    void render_static_lighting(e_output_user_index user_index);
    void render_albedo(e_output_user_index user_index);
    void render_z_prepass(e_output_user_index user_index);
    void render_lights(e_output_user_index user_index);

    static float m_fov_scale;

private:
    static c_first_person_view g_first_person_view;

    render_camera const * m_default_rasterizer_camera; // 0x04
    float m_camera_squish_ratio; // 0x08
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_enable_first_person_squish;
extern c_view_stack g_first_person_view_stack_element;

/* ---------- public code */

#endif // __RENDER_FIRST_PERSON_VIEW_H__

