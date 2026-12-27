#ifndef __CONTROLLERS_H__
#define __CONTROLLERS_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_input_user_index
{
    k_input_user_none = -1,
    _input_user_none = -1,
    _input_user_0 = 0,
    k_number_of_input_users = 4
};

enum e_controller_index
{
    k_no_controller = -1,
    _controller_0 = 0,
    k_number_of_controllers = 4,
    k_any_controller = 255
};

enum e_output_user_index;

#define VALID_CONTROLLER(controller_index) ((controller_index) >= 0 && (controller_index) < k_number_of_controllers)

/* ---------- definitions */

enum e_remappable_button
{
    _remappable_button_0 = 0,
    _remappable_button_left_trigger = 0,
    _remappable_button_1 = 1,
    _remappable_button_right_trigger = 1,
    _remappable_button_2 = 2,
    _remappable_button_left_thumb = 2,
    _remappable_button_3 = 3,
    _remappable_button_right_thumb = 3,
    _remappable_button_4 = 4,
    _remappable_button_a = 4,
    _remappable_button_5 = 5,
    _remappable_button_b = 5,
    _remappable_button_6 = 6,
    _remappable_button_x = 6,
    _remappable_button_7 = 7,
    _remappable_button_y = 7,
    _remappable_button_8 = 8,
    _remappable_button_left_bumper = 8,
    _remappable_button_9 = 9,
    _remappable_button_right_bumper = 9,
    k_number_of_remappable_buttons = 10,
    k_remappable_button_count = 10
};

/* ---------- prototypes */

extern e_input_user_index first_input_user(void);
extern e_input_user_index next_input_user(e_input_user_index input_user);
extern e_output_user_index first_output_user(void);
extern e_output_user_index next_output_user(e_output_user_index output_user);
extern e_controller_index first_controller(void);
extern e_controller_index next_controller(e_controller_index controller_index);
extern e_controller_index operator++(e_controller_index & controller_index, int);

/* ---------- globals */

static c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> const k_remappable_action_defaults[k_number_of_remappable_buttons] =
{
    _remappable_button_4,
    _remappable_button_6,
    _remappable_button_7,
    _remappable_button_9,
    _remappable_button_5,
    _remappable_button_8,
    _remappable_button_0,
    _remappable_button_1,
    _remappable_button_2,
    _remappable_button_3,
};

/* ---------- public code */

#endif // __CONTROLLERS_H__
