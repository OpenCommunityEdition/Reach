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
extern void player_rewards_initialize(void);
extern void player_rewards_dispose(void);
extern void player_rewards_update(float dt);
extern void player_rewards_game_ended(void);
extern void player_rewards_flush(void);
extern bool player_rewards_reward_state_ever_online(e_controller_index controller_index);
extern void player_rewards_notify_local_box_quit(void);
extern void player_rewards_write_to_profile_hs(void);
extern void player_rewards_sync_with_lsp_hs(void);
extern void player_rewards_dump_current_reward_state_hs(void);
extern void player_rewards_reinitialize_reward_state_from_storage_hs(e_controller_index controller_index);
extern void player_rewards_reset_reward_state_hs(e_controller_index controller_index);
extern void player_rewards_force_unlock_all_purchasable_items_hs(void);
extern void player_rewards_set_purchase_state_hs(e_controller_index controller_index, long item_index, long state);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_REWARDS_H__

