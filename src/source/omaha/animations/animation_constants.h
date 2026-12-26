#ifndef __ANIMATION_CONSTANTS_H__
#define __ANIMATION_CONSTANTS_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

static float const k_animation_frames_per_second = 30.0f;

enum
{
    k_animation_maximum_frames = 2000,
    k_max_object_space_offset_node_count = 16,
};

enum e_animation_blend_screen_variable_source
{
    _animation_blend_screen_variable_source_none = 0,
    _animation_blend_screen_variable_source_object_function,
    _animation_blend_screen_variable_source_horizontal_test,
    _animation_blend_screen_variable_source_vertical_test,
    _animation_blend_screen_variable_source_aim_yaw,
    _animation_blend_screen_variable_source_aim_pitch,
    _animation_blend_screen_variable_source_look_yaw,
    _animation_blend_screen_variable_source_look_pitch,
    _animation_blend_screen_variable_source_object_yaw,
    _animation_blend_screen_variable_source_object_pitch,
    _animation_blend_screen_variable_source_acceleration_yaw,
    _animation_blend_screen_variable_source_acceleration_pitch,
    _animation_blend_screen_variable_source_fp_pitch = 39,
    _animation_blend_screen_variable_source_fp_turn,
    _animation_blend_screen_variable_source_owner_variable_41,
    _animation_blend_screen_variable_source_owner_variable_42,
    k_animation_blend_screen_variable_source_count,
};

enum e_animation_blend_screen_weight_source
{
    _animation_blend_screen_weight_source_none = 0,
    _animation_blend_screen_weight_source_object_function,
    _animation_blend_screen_weight_source_acceleration_magnitude,
    _animation_blend_screen_weight_source_animation_function_0 = 4,
    _animation_blend_screen_weight_source_animation_function_1,
    _animation_blend_screen_weight_source_animation_function_2,
    _animation_blend_screen_weight_source_animation_function_3,
    k_animation_blend_screen_weight_source_count = 20,
};

enum e_animation_frame_info_types
{
    _animation_frame_info_type_none = 0,
    _animation_frame_info_type_xy_translation,
    _animation_frame_info_type_xy_translation_yaw_rotation,
    _animation_frame_info_type_xyz_translation_yaw_rotation,
    _animation_frame_info_type_xyz_translation_angle_axis_rotation,
    k_animation_frame_info_type_count,
};

enum e_animation_graph_location
{
    _animation_graph_unknown_location = 0,
    k_total_animation_graph_locations = 9,
};
typedef c_enum<e_animation_graph_location, char, _animation_graph_unknown_location, k_total_animation_graph_locations> c_animation_graph_location;

enum e_animation_state_change_flags
{
    k_number_of_animation_state_change_flags = 16,
};
typedef c_flags<e_animation_state_change_flags, unsigned short, k_number_of_animation_state_change_flags> c_animation_state_change_flags;

enum e_animation_playback_flags
{
    _animation_playback_autoplay_bit = 0,
    _animation_playback_loop_bit,
    _animation_playback_allow_random_start,
    _animation_playback_allow_random_speed,
    _animation_playback_allow_random_variation,
    _animation_playback_no_random_variation_on_loop,
    _animation_playback_force_subframe_interpolation,
    _animation_playback_ignore_frame_events,
    _animation_playback_ignore_sound_events,
    _animation_playback_ignore_effect_events,
    _animation_playback_right_arm_only,
    _animation_playback_left_arm_only,
    _animation_playback_right_arm_sounds_allowed,
    _animation_playback_left_arm_sounds_allowed,
    _animation_playback_custom_animation_bit,
    _animation_playback_acceleration_screen_bit,
    k_number_of_animation_playback_flags = 18,
};
typedef c_flags<e_animation_playback_flags, unsigned long, k_number_of_animation_playback_flags> c_animation_playback_flags;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_CONSTANTS_H__

