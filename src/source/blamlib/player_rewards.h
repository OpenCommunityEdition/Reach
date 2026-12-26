#pragma once
#ifndef __PLAYER_REWARDS_H__
#define __PLAYER_REWARDS_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool player_rewards_reward_state_is_online(e_controller_index controller_index);
extern void player_rewards_notify_network_configuration_changed(void);
extern bool player_rewards_reward_state_is_online(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_REWARDS_H__

