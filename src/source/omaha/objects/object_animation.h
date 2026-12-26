#pragma once
#ifndef __OBJECT_ANIMATION_H__
#define __OBJECT_ANIMATION_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_mixing_board_indices
{
    _mixing_board_default = 0,
    _mixing_board_interpolation,
    k_total_mixing_board_indices
};
typedef c_enum<e_mixing_board_indices, unsigned char, _mixing_board_default, k_total_mixing_board_indices> c_mixing_board_index;

/* ---------- definitions */

class c_animation_manager;
class c_pose_blend_channel;
class c_animation_channel;
struct s_animation_event_data;
union real_point3d;
enum e_input_user_index;

/* ---------- prototypes */

extern void object_animation_update_data_driven_mixing_board(long object_index, c_animation_manager const * animation_manager, c_mixing_board_index mixing_board_type);
extern void object_animation_update_data_driven_blend_screen(long object_index, c_animation_manager const * animation_manager, c_pose_blend_channel * pose_blend_channel);
extern void object_animation_update_data_driven_function_overlay(long object_index, c_animation_manager const * animation_manager, c_animation_channel * animation_channel, void (*callback)(s_animation_event_data const *, long), long user_data);
extern void object_animation_capture_set_target_object(long object_index);
extern void object_animation_capture_set_target_player(long player_index);
extern void object_animation_capture_set_target_input_user(e_input_user_index user_index);
extern void object_animation_capture_set_file_name(char const * file_name);
extern void object_animation_capture_set_origin_name(long name);
extern void object_animation_capture_start_recording(void);
extern bool object_animation_capture_begin_file(void);
extern void object_animation_capture_record_frame(void);
extern bool object_animation_capture_get_cutscene_flag_origin(real_point3d * out_flag_origin);
extern void object_animation_capture_stop_recording(void);
extern void object_animation_capture_end_file(void);

/* ---------- globals */

/* ---------- public code */

#endif // __OBJECT_ANIMATION_H__

