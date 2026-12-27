#pragma once
#ifndef __OBSERVER_H__
#define __OBSERVER_H__

/* ---------- headers */

#include "omaha\camera\camera_obstruction.h"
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

enum e_observer_command_flags
{
    _observer_command_valid_bit = 0,
    _observer_command_ignore_obstructions_bit = 5,
    _observer_command_has_collision_ignore_objects_bit = 6,
    _observer_command_variable_up_bit = 10,
    _observer_command_has_safe_position_bit = 11,
    _observer_command_can_modify_fov_bit = 12,
    _observer_command_collision_free_pill_bit = 14,
};

enum
{
    _observer_time_valid_bit = 0,
    _observer_time_force_bit = 1,
};

enum
{
    _observer_focus_position = 0,
    _observer_focus_distance = 3,
    _observer_field_of_view = 4,
    _observer_orientation = 5,
};

/* ---------- definitions */

struct s_observer_command
{
    unsigned long flags; // 0x00
    real_point3d focus_position; // 0x04
    vector3d focus_offset; // 0x10
    real_point2d view_offset; // 0x1C
    float focus_distance; // 0x24
    float horizontal_field_of_view; // 0x28
    vector3d forward; // 0x2C
    vector3d up; // 0x38
    union
    {
    unsigned char m_data_44[0x98 - 0x44];
        struct
        {
            vector3d focus_velocity; // 0x44
            unsigned char m_data_50[0x88 - 0x50];
            real_point3d safe_position; // 0x88
            float timer; // 0x94
        };
    };
    long collision_ignore_objects[2]; // 0x98
    long collision_ignore_objects_count; // 0xA0
    union
    {
    unsigned char m_data_A4[0xB8 - 0xA4];
        struct
        {
            real_point3d pill_base; // 0xA4
            float pill_radius; // 0xB0
            float pill_height; // 0xB4
        };
    };
    s_camera_obstruction_parameters obstruction; // 0xB8
    union
    {
    unsigned char m_data_D0[0x104 - 0xD0];
        struct
        {
            unsigned char parameter_flags[6]; // 0xD0
            unsigned char m_data_D6[2];
            float parameter_timers[6]; // 0xD8
        };
    };
};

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

extern float observer_suggested_field_of_view(void);
extern void observer_validate_camera_command(s_observer_command * command);
extern void observer_apply_focus_offset(real_point3d * position, vector3d const * focus_offset, vector3d const * forward, vector3d const * up);
extern bool active_user_close_to_point_not_deterministic(real_point3d const * point, float distance, e_adjust_for_fov_scale adjust_for_fov_scale);
extern s_observer_result const * observer_get_camera(e_output_user_index user_index);
extern s_observer_result const * observer_try_and_get_camera(e_output_user_index user_index);
extern bool observer_command_has_finished(e_output_user_index user_index);
extern void observer_initialize_before_saved_game(long game_state_proc_flags);
extern void observer_initialize_for_saved_game(long game_state_proc_flags);
extern void observer_initialize_after_load_saved_game(long game_state_proc_flags);
extern void observer_adopt_global_update_list(void);
extern bool observer_result_valid(e_output_user_index output_user_index);

/* ---------- globals */

/* ---------- public code */

#endif // __OBSERVER_H__

