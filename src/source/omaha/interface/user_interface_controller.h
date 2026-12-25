#pragma once
#ifndef __USER_INTERFACE_CONTROLLER_H__
#define __USER_INTERFACE_CONTROLLER_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_game_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> user_interface_controller_get_bungienet_user(e_controller_index controller_index);
extern void user_interface_controller_set_griefer(e_controller_index controller_index, bool is_griefer);
extern void user_interface_controller_update_network_properties(e_controller_index controller_index);
extern e_controller_index user_interface_controller_get_first_xbox_live_signed_in_non_guest(void);
extern void user_interface_controller_set_daily_offline_cookie_cap_reached(e_controller_index controller_index, bool cap_reached);
extern void user_interface_controller_set_daily_online_cookie_cap_reached(e_controller_index controller_index, bool cap_reached);
extern void user_interface_controller_set_online_cookie_loss_count(e_controller_index controller_index, long loss_count);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_CONTROLLER_H__
