#pragma once
#ifndef __USER_INTERFACE_UTILITIES_H__
#define __USER_INTERFACE_UTILITIES_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum e_user_interface_show_busy_state;

/* ---------- definitions */

template<long k_maximum_count>
class c_static_wchar_string;

class c_controller_input_message;

class c_start_menu_screen_widget
{
public:
    static bool handle_global_start_button_press(c_controller_input_message const * message);
};

class c_player_loadout_menu
{
public:
    static bool is_showing_loadout_menu(e_controller_index controller_index);
    static bool handle_controller_input(c_controller_input_message const * message);
};

/* ---------- prototypes */

extern bool user_interface_global_string_get(long string_id, c_static_wchar_string<1024> * out_string);
extern bool user_interface_should_show_console_scoreboard(e_user_interface_show_busy_state * out_state);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_UTILITIES_H__
