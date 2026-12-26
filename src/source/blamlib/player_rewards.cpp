/* ---------- headers */

#include "blamlib\player_rewards.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\game\player_rewards\player_cookie_purchase_definitions.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\game\player_rewards\player_cookies.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\memory\crc.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void handle_jackpot(e_controller_index controller_index, long cookie_count);

/* ---------- globals */

/* ---------- public code */

void player_rewards_initialize(void)
{
    reward_persistence_initialize(handle_jackpot);
    reward_persistence_set_commendation_definition_checksum(commendation_globals_generate_checksum());
    reward_persistence_set_purchase_definition_checksum(cookie_purchase_definition_generate_checksum());
}

void player_rewards_dispose(void)
{
    reward_persistence_dispose();
}

void player_rewards_update(float dt)
{
    reward_persistence_update();

    if (reward_persistence_get_commendation_definition_checksum() == crc_new())
    {
        reward_persistence_set_commendation_definition_checksum(commendation_globals_generate_checksum());
    }

    if (reward_persistence_get_purchase_definition_checksum() == crc_new())
    {
        reward_persistence_set_purchase_definition_checksum(cookie_purchase_definition_generate_checksum());
    }
}

void player_rewards_game_ended(void)
{
    reward_persistence_game_ended();
}

void player_rewards_flush(void)
{
    reward_persistence_sync_with_lsp();
    reward_persistence_write_to_profile();
}

bool player_rewards_reward_state_is_online(e_controller_index controller_index)
{
    return reward_persistence_controller_has_synced_with_lsp(controller_index);
}

bool player_rewards_reward_state_ever_online(e_controller_index controller_index)
{
    return reward_persistence_controller_is_online_user(controller_index);
}

void player_rewards_notify_network_configuration_changed(void)
{
    reward_persistence_notify_network_configuration_changed();
}

void player_rewards_notify_local_box_quit(void)
{
    reward_persistence_notify_local_box_quit();
}

void player_rewards_write_to_profile_hs(void)
{
    reward_persistence_write_to_profile();
}

void player_rewards_sync_with_lsp_hs(void)
{
    reward_persistence_sync_with_lsp();
}

void player_rewards_dump_current_reward_state_hs(void)
{
    reward_persistence_dump_current_reward_state_hs();
}

void player_rewards_reinitialize_reward_state_from_storage_hs(e_controller_index controller_index)
{
    reward_persistence_reinitialize_reward_state_from_storage_hs(controller_index);
}

void player_rewards_reset_reward_state_hs(e_controller_index controller_index)
{
    reward_persistence_reset_reward_state_hs(controller_index);
}

void player_rewards_force_unlock_all_purchasable_items_hs(void)
{
    cookie_purchase_force_grant_all_prerequisites_hs();
}

void player_rewards_set_purchase_state_hs(e_controller_index controller_index, long item_index, long state)
{
    reward_persistence_set_purchase_state_hs(controller_index, item_index, state);
}

/* ---------- private code */

static void handle_jackpot(e_controller_index controller_index, long cookie_count)
{
    generate_event(_event_message, "networking:player_reward: %d controller just got an lsp jackpot of %d", controller_index, cookie_count);
    player_rewards_add_cookies_to_controller(controller_index, cookie_count, _cookie_award_client_authoritative_type_lsp_jackpot);
}
