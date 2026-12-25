#pragma once
#ifndef __USER_INTERFACE_CONTROLLER_H__
#define __USER_INTERFACE_CONTROLLER_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void user_interface_controller_set_griefer(e_controller_index controller_index, bool is_griefer);
extern void user_interface_controller_update_network_properties(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_CONTROLLER_H__
