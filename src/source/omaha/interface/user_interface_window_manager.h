#pragma once
#ifndef __USER_INTERFACE_WINDOW_MANAGER_H__
#define __USER_INTERFACE_WINDOW_MANAGER_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_window_index
{
    k_number_of_render_windows = 6
};

/* ---------- definitions */

class c_window_manager
{
public:
    bool controller_input_should_be_suppressed(e_controller_index controller_index);
};

/* ---------- prototypes */

extern e_window_index user_interface_get_window_for_controller(e_controller_index controller_index);
extern c_window_manager * window_manager_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_WINDOW_MANAGER_H__
