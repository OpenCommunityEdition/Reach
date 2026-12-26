#pragma once
#ifndef __WAYPOINT_PROFILE_MANAGER_H__
#define __WAYPOINT_PROFILE_MANAGER_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_waypoint_profile_unlock_flags
{
    k_waypoint_profile_unlock_flags_count = 16
};

/* ---------- definitions */

struct s_waypoint_controller_data
{
    c_flags<e_waypoint_profile_unlock_flags, unsigned short, k_waypoint_profile_unlock_flags_count> unlock_flags; // 0x0
}; // 0x2

/* ---------- prototypes */

extern bool waypoint_profile_manager_get_controller_data(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index, s_waypoint_controller_data * out_controller_data);

/* ---------- globals */

/* ---------- public code */

#endif // __WAYPOINT_PROFILE_MANAGER_H__

