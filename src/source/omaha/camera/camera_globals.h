#pragma once
#ifndef __CAMERA_GLOBALS_H__
#define __CAMERA_GLOBALS_H__

/* ---------- headers */

#include "omaha\camera\camera_obstruction.h"

#include "omaha\math\function_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_game_globals_camera
{
    union
    {
    unsigned char pad_00[0x10];
        s_tag_reference default_camera_track;
    };
    c_function_definition sandbox_pitch_offset; // 0x10
    unsigned char pad_24[0xD8 - 0x24];
};

struct s_camera_globals
{
    union
    {
    unsigned char pad_00[0x9C];
        struct
        {
            float camera_field_of_view_scale;
            float camera_yaw_scale;
            float camera_pitch_scale;
            float camera_forward_scale;
            float camera_side_scale;
            float camera_up_scale;
            float dead_camera_transition_time;
            float dead_camera_falling_death_transition_time;
            float dead_camera_initial_distance;
            float dead_camera_final_distance;
            float dead_camera_z_offset;
            float dead_camera_maximum_elevation;
            float dead_camera_movement_delay;
            float dead_camera_time_in_seconds;
            float dead_camera_ignore_stick_time;
            float dead_camera_ignore_button_time;
            float dead_camera_minimum_falling_velocity;
            float flying_camera_maximum_boost_speed;
            float flying_camera_time_to_maximum_boost;
            short flying_camera_boost_transition_function;
            float flying_camera_zoomed_field_of_view;
            float flying_camera_zoomed_look_speed_scale;
            float flying_camera_bounding_sphere_radius;
            float flying_camera_movement_delay;
            float flying_camera_zoom_transition_time;
            float flying_camera_vertical_time_to_max_speed;
            short flying_camera_vertical_transition_function;
            float flying_camera_survival_switch_time;
            float orbiting_camera_minimum_distance;
            float orbiting_camera_maximum_distance;
            float orbiting_camera_movement_delay;
            float orbiting_camera_z_offset;
            float orbiting_camera_minimum_elevation;
            float orbiting_camera_maximum_elevation;
            float saved_film_director_max_playback_speed;
            float saved_film_rewind_fade_out_time;
            float saved_film_rewind_fade_in_time;
            float game_director_enter_vehicle_transition_time;
            float game_director_exit_vehicle_transition_time;
        };
    };
    s_camera_obstruction_parameters sandbox_obstruction; // 0x9C
};

/* ---------- prototypes */

extern void camera_globals_initialize_from_tags(void);
extern void camera_globals_reinitialize_from_tags(void);

/* ---------- globals */

extern s_camera_globals g_camera_globals;
extern float g_objective_auto_switch_to_dead_cam_delay;
extern bool g_flying_camera_has_collision;
extern bool g_flying_camera_use_old_controls;
extern bool g_editor_director_mouse_wheel_speed_enabled;
extern float g_director_camera_speed_scale;

/* ---------- public code */

#endif // __CAMERA_GLOBALS_H__

