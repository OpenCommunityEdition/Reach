#pragma once
#ifndef __USER_INTERFACE_REWARDS_H__
#define __USER_INTERFACE_REWARDS_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_cookie_award_type
{
    _cookie_award_type_new_user_loyalty_bonus = 0,
    _cookie_award_type_generic_bonus = 1,
    k_cookie_award_type_count = 2
};

/* ---------- definitions */

/* ---------- prototypes */

extern void user_interface_notify_daily_offline_cookie_cap_reached(e_controller_index controller_index);
extern void user_interface_notify_daily_online_cookie_cap_reached(e_controller_index controller_index);
extern void user_interface_ask_user_to_become_online_rewards_player(e_controller_index controller_index, long loss_count);
extern void user_interface_notify_cookie_award_granted(e_controller_index controller_index, long cookie_count, e_cookie_award_type award_type);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_REWARDS_H__
