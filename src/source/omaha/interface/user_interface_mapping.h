#pragma once
#ifndef __USER_INTERFACE_MAPPING_H__
#define __USER_INTERFACE_MAPPING_H__

/* ---------- headers */

#include "omaha\interface\user_interface_window_manager.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long user_interface_get_local_user_for_controller(e_controller_index controller_index);
extern e_controller_index user_interface_get_controller_for_local_output_user(e_output_user_index user_index);
extern long user_interface_get_player_for_local_output_user(e_output_user_index user_index);

extern long user_interface_get_local_user_window_count(void);
extern e_window_index user_interface_get_window_for_local_output_user(e_output_user_index user_index);
extern long user_interface_get_player_for_controller(e_controller_index controller);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_MAPPING_H__

