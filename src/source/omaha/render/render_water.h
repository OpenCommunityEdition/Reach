#pragma once
#ifndef __RENDER_WATER_H__
#define __RENDER_WATER_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    WATER_RIPPLE_DEFINITION_TAG = 'rwrd',
};

/* ---------- definitions */

struct s_water_ripple_definition
{
    unsigned char m_pad_00[0x18];
    float maximum_visibility_distance;
};

class c_water_renderer
{
public:
    static void game_interation_event_add(long ripple_index, union real_point3d const * position, union vector3d const * velocity, union vector3d const * water_velocity);
    static void setup_for_frame(long window_index, struct s_rasterizer_projection * projection, struct s_rasterizer_projection * previous_projection);
    static void animate_water_ripples(void);
    static void render_water(void);
    static void frame_advance(float elapsed_time);
    static bool get_water_visible(void);
    static bool get_underwater(void);
    static long render_water_occlusion_boxes(real_point3d const * camera_position);
};

/* ---------- prototypes */

extern void water_interaction_clear_all(long game_state_proc_flags);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_WATER_H__

