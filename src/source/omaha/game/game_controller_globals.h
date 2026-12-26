#pragma once
#ifndef __GAME_CONTROLLER_GLOBALS_H__
#define __GAME_CONTROLLER_GLOBALS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_input_mapping_shape
{
    _input_mapping_shape_none = 0,
    _input_mapping_shape_unit_circle,
    _input_mapping_shape_unit_square,
    k_input_mapping_shape_count,
};

/* ---------- definitions */

struct s_gamepad_stick_settings
{
    char input_shape;
    unsigned char pad_01[3];
    float peg_threshold;
    real_point2d pegged_time;
    real_point2d pegged_scale;
    float maximum_peg_angular_velocity;
    s_tag_block input_mapping_function;
};

struct s_game_globals_input_abstraction
{
    float axial_dead_zone;
    float radial_dead_zone;
};

struct s_game_globals_player_control
{
    s_tag_block move_stick_info;
    s_tag_block look_stick_info;
    float magnetism_friction;
    float magnetism_adhesion;
    float inconsequential_target_scale;
    real_point2d crosshair_location;
    float pegged_magnitude;
    float pegged_angular_threshold;
    float fireteam_command_mode_duration;
    float look_autolevelling_scale;
    float gravity_scale;
    short pad_40;
    short minimum_autolevelling_ticks;
    float minimum_angle_for_vehicle_flipping;
    float minimum_action_hold_time;
    float pegged_zoom_supression_threshold;
    long auto_unzoom_ticks;
    float minimum_vertical_velocity;
    float cooldown_time;
    vector2d double_jump_velocity;
    vector2d triple_jump_velocity;
    float throw_channel_width;
    float throw_peg_threshold;
    float throw_centered_minimum_time;
    float throw_drawing_maximum_time;
    float throw_drawn_maximum_time;
    float throw_throwing_maximum_time;
    float flick_peg_jump_maximum_time;
    float double_tap_interval_time;
};

/* ---------- prototypes */

extern bool postprocess_gamepad_stick_info_block(long tag_index, void * element, bool for_editor);
extern bool postprocess_player_control_block(long tag_index, void * element, bool for_editor);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_CONTROLLER_GLOBALS_H__
