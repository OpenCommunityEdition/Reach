#ifndef __CONTROLLERS_H__
#define __CONTROLLERS_H__
#pragma once

/* ---------- headers */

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

/* ---------- prototypes */

extern e_input_user_index first_input_user(void);
extern e_input_user_index next_input_user(e_input_user_index input_user);
extern e_output_user_index first_output_user(void);
extern e_output_user_index next_output_user(e_output_user_index output_user);
extern e_controller_index first_controller(void);
extern e_controller_index next_controller(e_controller_index controller_index);
extern e_controller_index operator++(e_controller_index & controller_index, int);

/* ---------- globals */

/* ---------- public code */

#endif // __CONTROLLERS_H__
