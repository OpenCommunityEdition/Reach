#pragma once
#ifndef __OBSERVER_H__
#define __OBSERVER_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

#ifndef __HORIZONTAL_FIELD_OF_VIEW_LIMITS_DEFINED__
#define __HORIZONTAL_FIELD_OF_VIEW_LIMITS_DEFINED__
static float const k_horizontal_field_of_view_min = 1.0f * k_degrees_to_radians;
static float const k_horizontal_field_of_view_max = 150.0f * k_degrees_to_radians;
#endif

enum e_adjust_for_fov_scale
{
    _adjust_for_fov_scale_no = 0,
    _adjust_for_fov_scale_yes,
};

/* ---------- definitions */

struct s_observer_result
{
    real_point3d position;
    s_location location;
    unsigned char m_data_0E[0x10 - 0x0E];
    vector3d translational_velocity;
    vector3d velocity;
    vector3d forward;
    vector3d up;
    float horizontal_field_of_view;
    unsigned long depth_of_field_flags;
    float near_focal_plane_distance;
    float far_focal_plane_distance;
    float focal_depth;
    float blur_amount;
    float aspect_ratio;
    float view_offset[2];
    float magic_crosshair_offset;
    unsigned char m_data_68[0x6C - 0x68];
    float vertical_field_of_view;
    float field_of_view_scale;
};

/* ---------- prototypes */

extern bool active_user_close_to_point_not_deterministic(real_point3d const * point, float distance, e_adjust_for_fov_scale adjust_for_fov_scale);
extern s_observer_result const * observer_get_camera(e_output_user_index user_index);
extern s_observer_result const * observer_try_and_get_camera(e_output_user_index user_index);
extern bool observer_command_has_finished(e_output_user_index user_index);
extern void observer_initialize_before_saved_game(long game_state_proc_flags);
extern void observer_initialize_for_saved_game(long game_state_proc_flags);
extern void observer_initialize_after_load_saved_game(long game_state_proc_flags);

/* ---------- globals */

/* ---------- public code */

#endif // __OBSERVER_H__

