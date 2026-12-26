#pragma once
#ifndef __FIRST_PERSON_ANIMATION_H__
#define __FIRST_PERSON_ANIMATION_H__

/* ---------- headers */

#include "omaha\animations\animation_constants.h"
#include "omaha\objects\object_animation.h"

/* ---------- constants */

/* ---------- definitions */

enum e_output_user_index;
class c_animation_manager;
class c_pose_blend_channel;

/* ---------- prototypes */

extern void first_person_animation_update_data_driven_mixing_board(
    long weapon_index,
    e_output_user_index output_user_index,
    long weapon_slot,
    c_animation_manager const * animation_manager,
    c_mixing_board_index mixing_board_type);

extern void first_person_animation_update_data_driven_blend_screen(
    long weapon_index,
    e_output_user_index output_user_index,
    long weapon_slot,
    c_animation_manager const * animation_manager,
    c_pose_blend_channel * pose_blend_channel);

extern float first_person_animation_get_variable_value(
    long weapon_index,
    e_output_user_index output_user_index,
    long weapon_slot,
    long graph_index,
    e_animation_blend_screen_variable_source variable_source,
    long function_name);

extern float first_person_animation_get_weight_value(
    long weapon_index,
    e_output_user_index output_user_index,
    long weapon_slot,
    c_animation_manager const * animation_manager,
    long graph_index,
    e_animation_blend_screen_weight_source weight_source,
    long function_name);

/* ---------- globals */

/* ---------- public code */

#endif // __FIRST_PERSON_ANIMATION_H__

