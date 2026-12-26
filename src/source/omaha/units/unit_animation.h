#pragma once
#ifndef __UNIT_ANIMATION_H__
#define __UNIT_ANIMATION_H__

/* ---------- headers */

#include "omaha\animations\animation_constants.h"

/* ---------- constants */

/* ---------- definitions */

struct real_matrix4x3;

/* ---------- prototypes */

extern float unit_animation_get_variable_value(
    long unit_index,
    long graph_index,
    e_animation_blend_screen_variable_source variable_source,
    long function_name,
    long object_index,
    real_matrix4x3 * matrix);

extern float unit_animation_get_weight_value(
    long unit_index,
    long graph_index,
    e_animation_blend_screen_weight_source weight_source,
    long function_name);

/* ---------- globals */

/* ---------- public code */

#endif // __UNIT_ANIMATION_H__

