#ifndef __ANIMATION_CONSTANTS_H__
#define __ANIMATION_CONSTANTS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum
{
    k_animation_maximum_frames = 2000,
    k_max_object_space_offset_node_count = 16,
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

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_CONSTANTS_H__

