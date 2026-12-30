#pragma once
#ifndef __RENDER_VIEW_H__
#define __RENDER_VIEW_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_view_stack;
struct s_cluster_reference;
enum e_output_user_index;

struct s_frame_texture_camera
{
    real_point3d position;
    union
    {
    unsigned char pad_0C[0x194 - 0x0C];
        struct
        {
            vector3d forward;
            vector3d up;
            unsigned char reserved_24[0x88 - 0x24];
            float vertical_field_of_view;
            float horizontal_field_of_view;
            short width;
            short height;
            char name[256];
        };
    };
};

struct s_render_visibility_object_data
{
    unsigned char pad_00[0x20];
    real_point3d position;
    float object_bounding_radius;
};

struct s_render_visibility_object_datum
{
    s_render_visibility_object_data object;
};

class c_world_view
{
public:
    c_world_view(void);
    void get_starting_cluster(c_view_stack * view, s_cluster_reference * cluster_reference);

private:
    bool m_using_stored_cluster;
    unsigned char m_stored_cluster[3];
};

/* ---------- prototypes */

extern void render_debug_window_render(e_output_user_index output_user_index);
extern void render_debug_frame_render(void);
extern float rasterizer_camera_get_fov_scale(void);
extern float rasterizer_camera_get_fov_pixel_linear_scale(void);
extern bool object_within_visibility_distance_of_any_camera(long object_index, float min_view_distance, float max_view_distance, float * estimated_visibility_scale);

/* ---------- globals */

extern bool render_debug_pix_events;

/* ---------- public code */

#endif // __RENDER_VIEW_H__

