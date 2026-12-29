/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "interfacelib\user_interface_rewards.h"
#include "omaha\cache\security_functions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\game\player_rewards\player_cookie_purchase_definitions.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\chud\chud_messaging.h"
#include "omaha\interface\waypoint_profile_manager.h"
#include "omaha\main\levels_dlc.h"
#include "omaha\math\integer_math.h"
#include "omaha\memory\crc.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence_lsp.h"

#include <limits.h>
#include <string.h>
#include <time.h>

/* ---------- constants */

static char const * const k_persistence_file = "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp";

/* ---------- globals */

char const * persistent_reward_state_source_strings[k_persistent_rewards_state_source_count] =
{
    "_persistent_rewards_state_source_none",
    "_persistent_rewards_state_source_profile",
    "_persistent_rewards_state_source_LSP",
};

bool g_player_reward_disable_cookie_daily_caps = false;
bool g_player_reward_disable_lsp_syncs = false;
bool g_rewards_disable_automatic_purchase_sanitization = false;
s_reward_persistence_globals g_reward_persistence_globals;

/* ---------- public code */

void reward_persistence_initialize(reward_persistence_jackpot_callback jackpot_callback)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    zero_and_reconstruct(globals);
    controller_change_notification_register(&globals->controller_monitor);
    globals->jackpot_callback = jackpot_callback;
    reward_persistence_lsp_initialize();
    reward_persistence_lsp_set_callbacks(lsp_sync_completed_callback, lsp_sync_failing_callback);
    globals->initialized = true;
}

void reward_persistence_dispose(void)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    globals->initialized = false;
    controller_change_notification_unregister(&globals->controller_monitor);
    reward_persistence_lsp_dispose();
}

void reward_persistence_update(void)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        s_controller_reward_state * controller_reward_state = controller_reward_state_try_and_get(controller_index);
        if (controller_reward_state != NULL)
        {
            reward_persistence_update_controller(controller_index);
        }
    }

    if (globals->sync_with_lsp_requested)
    {
        for (e_controller_index controller_index = first_controller();
             controller_index != k_no_controller;
             controller_index = next_controller(controller_index))
        {
            s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
            if (controller_reward_state != NULL)
            {
                assert_decomp(controller_reward_state->controller_signed_in, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 382);
                assert_decomp(controller_reward_state->user_reward_state_source!=_persistent_rewards_state_source_none, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 383);
                reward_persistence_build_and_start_lsp_sync(controller_index);
            }
        }
        globals->sync_with_lsp_requested = false;
    }

    reward_persistence_lsp_update();
}

void reward_persistence_game_ended(void)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
        if (controller_reward_state != NULL)
        {
            bool matches_jackpot = false;
            controller_reward_state->user_reward_state.last_game_hopper_identifier = network_squad_session_get_hopper();
            controller_reward_state->user_reward_state.last_game_timestamp = time(NULL);
            s_matchmaking_game_configuration_data const * game_configuration = &game_results_get_current_results()->matchmaking_options.game_configuration;
            controller_reward_state->user_reward_state.last_game_set_entry_index = game_configuration->game_set_entry_index;
            if (controller_reward_state->local_box_quit)
            {
                generate_event(_event_warning, "player_rewards:persistence: marking last game as quit.");
                controller_reward_state->user_reward_state.last_game_was_quit = true;
                controller_reward_state->local_box_quit = false;
            }
            if (controller_reward_state->user_reward_state.jackpot_cookies > 0)
            {
                if (controller_reward_state->user_reward_state.jackpot_hopper_identifier == 0xFFFF)
                {
                    matches_jackpot = controller_reward_state->user_reward_state.last_game_hopper_identifier != 0xFFFF;
                }
                else
                {
                    matches_jackpot = controller_reward_state->user_reward_state.last_game_hopper_identifier == controller_reward_state->user_reward_state.jackpot_hopper_identifier;
                }
            }
            if (matches_jackpot)
            {
                double seconds_remaining = difftime(controller_reward_state->user_reward_state.jackpot_expiration_timestamp, time(NULL));
                if (seconds_remaining > 0.0)
                {
                    if (globals->jackpot_callback != NULL)
                    {
                        globals->jackpot_callback(controller_index, controller_reward_state->user_reward_state.jackpot_cookies);
                    }
                    controller_reward_state->user_reward_state.jackpot_cookies_awarded += controller_reward_state->user_reward_state.jackpot_cookies;
                    controller_reward_state->user_reward_state.jackpot_cookies = 0;
                }
            }
        }
    }
}

void reward_persistence_sync_with_lsp(void)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    globals->sync_with_lsp_requested = true;
}

void reward_persistence_write_to_profile(void)
{
    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
        if (controller_reward_state != NULL)
        {
            c_controller_interface * controller = controller_get(controller_index);
            c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
            if (player_profile != NULL)
            {
                reward_persistence_reward_state_write_to_profile(controller->get_player_xuid(), controller_reward_state, player_profile);
            }
        }
    }
}

void reward_persistence_notify_network_configuration_changed(void)
{
}

void reward_persistence_notify_local_box_quit(void)
{
    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
        if (controller_reward_state != NULL)
        {
            controller_reward_state->local_box_quit = true;
        }
    }
}

void reward_persistence_set_commendation_definition_checksum(unsigned long checksum)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    assert_decomp(globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 547);
    globals->commendation_definition_checksum = checksum;
}

void reward_persistence_set_purchase_definition_checksum(unsigned long checksum)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    assert_decomp(globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 558);
    globals->purchase_definition_checksum = checksum;
}

unsigned long reward_persistence_get_commendation_definition_checksum(void)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    assert_decomp(globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 569);
    return globals->commendation_definition_checksum;
}

unsigned long reward_persistence_get_purchase_definition_checksum(void)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    assert_decomp(globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 580);
    return globals->purchase_definition_checksum;
}

long reward_persistence_add_cookies(e_controller_index controller_index, long number_of_cookies, bool bypass_daily_caps)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    long cookies_to_add = 0;
    if (controller_reward_state != NULL)
    {
        c_flags<e_network_banhammer_ban_flags, unsigned short, k_network_banhammer_ban_flags_count> ban_flags = network_banhammer_get_controller_ban_flags(controller_index);
        if (ban_flags.test(_network_banhammer_ban_flag_cookie_earning))
        {
            generate_event(_event_warning, "player_rewards:persistence:cookie_log: not awarding %d cookies, player is banned from cookie earn", number_of_cookies);
        }
        else
        {
        bool is_online = reward_persistence_controller_can_earn_online_rewards(controller_index);
        cookies_to_add = number_of_cookies;
        if (cookies_to_add == 0)
        {
            generate_event(_event_message, "player_rewards:persistence:cookie_log: Trying to add zero cookies, not allowed.");
        }
        else if (cookies_to_add < 0)
        {
            cookies_to_add = 0;
            generate_event(_event_error, "player_rewards:persistence:cookie_log: Trying to add negative cookies, not allowed.");
        }

        if (!bypass_daily_caps && !g_player_reward_disable_cookie_daily_caps)
        {
            long current_daily_cookies = 0;
            long daily_cap = LONG_MAX;
            if (controller_reward_state->user_reward_state.flags.test(_player_reward_flag_online_user))
            {
                s_player_grade_configuration const * config = &get_network_configuration().player_grades;
                current_daily_cookies = controller_reward_state->user_reward_state.rewards_today_online.cookies.cookie_count;
                daily_cap = config->m_u32_1D04;
                if (!is_online)
                {
                    current_daily_cookies = controller_reward_state->user_reward_state.rewards_today_offline.cookies.cookie_count;
                    daily_cap = config->m_u32_1D00;
                }
            }

            if (current_daily_cookies + cookies_to_add > daily_cap)
            {
                if (current_daily_cookies >= daily_cap)
                {
                    cookies_to_add = 0;
                    generate_event(_event_warning, "player_rewards:persistence:cookie_log: User hit daily %s cookie cap, reward rejected", is_online ? "online" : "offline");
                }
                else
                {
                    cookies_to_add = daily_cap - current_daily_cookies;
                    generate_event(_event_warning, "player_rewards:persistence:cookie_log: User hit daily %s cookie cap, reward modified from %d to %d", is_online ? "online" : "offline", number_of_cookies, cookies_to_add);
                }
                if (!is_online && !controller_reward_state->notified_offline_cookie_cap_reached)
                {
                    user_interface_notify_daily_offline_cookie_cap_reached(controller_index);
                    controller_reward_state->notified_offline_cookie_cap_reached = true;
                }
                if (is_online && !controller_reward_state->notified_online_cookie_cap_reached)
                {
                    user_interface_notify_daily_online_cookie_cap_reached(controller_index);
                    controller_reward_state->notified_online_cookie_cap_reached = true;
                }
            }
        }
        else
        {
            generate_event(_event_warning, "player_rewards:persistence:cookie_log: bypassing local cookie caps to award %d cookies to controller %d", number_of_cookies, controller_index);
        }

        if (cookies_to_add > 0)
        {
            persistent_reward_state_add_cookies(&controller_reward_state->user_reward_state.rewards_all_time.cookies, cookies_to_add);
            if (is_online)
            {
                persistent_reward_state_add_cookies(&controller_reward_state->user_reward_state.rewards_today_online.cookies, cookies_to_add);
            }
            else
            {
                persistent_reward_state_add_cookies(&controller_reward_state->user_reward_state.rewards_today_offline.cookies, cookies_to_add);
            }
            generate_event(
                _event_verbose,
                "player_rewards:persistence:cookie_log: cookie add successful. controller_index %d, number_of_cookies %d.  New Total: %d.  Online Today: %d.  Offline Today: %d",
                controller_index,
                cookies_to_add,
                controller_reward_state->user_reward_state.rewards_all_time.cookies.cookie_count,
                controller_reward_state->user_reward_state.rewards_today_online.cookies.cookie_count,
                controller_reward_state->user_reward_state.rewards_today_offline.cookies.cookie_count);
            controller_reward_state->user_reward_state.last_modification_timestamp = time(NULL);
        }
        else
        {
            generate_event(_event_message, "player_rewards:persistence:cookie_log: cookie add rejected in reward_persistence_add_cookies. controller_index %d, number_of_cookies %d.", controller_index, cookies_to_add);
        }
        }
    }
    else
    {
        generate_event(_event_error, "player_rewards:persistence:cookie_log: Cannot add cookies because reward state is not available.controller_index %d, number_of_cookies %d.", controller_index, cookies_to_add);
    }
    return cookies_to_add;
}

long reward_persistence_get_cookie_total(e_controller_index controller_index)
{
    long result = -1;
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    if (controller_reward_state != NULL)
    {
        c_controller_interface * controller = controller_get(controller_index);
        c_player_profile_interface const * player_profile = NULL;
        if (controller->player_profile_interface_has_valid_contents())
        {
            player_profile = controller->get_player_profile_interface();
        }
        result = controller_reward_state->user_reward_state.rewards_all_time.cookies.cookie_count;
        if (player_profile != NULL)
        {
            result = int_max(0, result - player_profile->get_pending_bonus_value());
        }
    }
    else
    {
        if (controller_get(controller_index)->is_signed_in_to_machine())
        {
            static unsigned long last_warning_time = 0;
            if (system_milliseconds() > last_warning_time + 1000)
            {
                generate_event(_event_warning, "player_rewards:persistence: Cannot get cookie total because reward state is not available.controller_index %d.", controller_index);
                last_warning_time = system_milliseconds();
            }
        }
    }
    return result;
}

bool reward_persistence_cookie_purchasable_item_buy(e_controller_index controller_index, long item_absolute_index)
{
    bool end = false;
    s_controller_reward_state * kind = controller_reward_state_get_if_ready(controller_index);
    if (kind != NULL)
    {
        if (item_absolute_index != NONE)
        {
            bool tier = false;
            c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * previous =
                get_purchase_property_flags_const(&kind->user_reward_state.rewards_all_time.purchases, item_absolute_index);
            if (previous != NULL)
            {
                tier = previous->test(_purchase_owned);
                if (!tier)
                {
                    persistent_reward_state_record_purchase(&kind->user_reward_state.rewards_all_time.purchases, item_absolute_index);
                    if (kind->user_reward_state_source == _persistent_rewards_state_source_LSP)
                    {
                        persistent_reward_state_record_purchase(&kind->user_reward_state.rewards_today_online.purchases, item_absolute_index);
                    }
                    else
                    {
                        persistent_reward_state_record_purchase(&kind->user_reward_state.rewards_today_offline.purchases, item_absolute_index);
                    }
                    update_cached_purchasable_items_percentage_owned(controller_index);
                    kind->user_reward_state.last_modification_timestamp = time(NULL);
                    generate_event(_event_message, "player_rewards:persistence: item purchased. controller_index %d, item_absolute_index %d.", controller_index, item_absolute_index);
                    end = true;
                }
                else
                {
                    generate_event(_event_error, "player_rewards:persistence: item already owned in reward_persistence_cookie_purchasable_item_purchase.  controller_index %d, item_absolute_index %d.", controller_index, item_absolute_index);
                }
            }
            else
            {
                generate_event(_event_error, "player_rewards:persistence: can't get state for item (probably out of range) in reward_persistence_cookie_purchasable_item_purchase.  controller_index %d, item_absolute_index %d.", controller_index, item_absolute_index);
            }

            if (end)
            {
                if (!kind->user_reward_state.purchase_orders.full())
                {
                    kind->user_reward_state.purchase_orders.push_back(static_cast<short>(item_absolute_index));
                }
                else
                {
                    generate_event(_event_error, "player_rewards:persistence: failed to record purchase order because it's full, WHAT?controller_index %d, item_absolute_index %d.", controller_index, item_absolute_index);
                }
            }
        }
        else
        {
            generate_event(_event_error, "player_rewards:persistence: item_absolute_index is NONE in reward_persistence_cookie_purchasable_item_purchase.  controller_index %d.", controller_index);
        }
    }
    else
    {
        generate_event(_event_error, "player_rewards:persistence: Cannot purchase because reward state is not available. controller_index %d, item_absolute_index %d.", controller_index, item_absolute_index);
    }
    return end;
}

bool reward_persistence_cookie_purchasable_item_owned(e_controller_index controller_index, long item_absolute_index)
{
    bool owned = false;
    if (controller_reward_state_get_if_ready(controller_index) != NULL)
    {
        c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * flags =
            get_purchase_property_flags_for_controller_const(controller_index, item_absolute_index);
        if (flags != NULL)
        {
            owned = flags->test(_purchase_owned);
        }
    }
    owned = owned || reward_persistence_cookie_purchasable_item_force_owned(controller_index, item_absolute_index);
    return owned;
}

bool reward_persistence_cookie_purchasable_item_force_owned(e_controller_index controller_index, long item_absolute_index)
{
    return reward_persistence_cookie_purchasable_item_granted_by_LSP_or_DLC(controller_index, item_absolute_index)
        || purchasable_item_owned_through_waypoint(controller_index, item_absolute_index);
}

bool reward_persistence_cookie_purchasable_item_forced_visible_and_purchasable(e_controller_index controller_index, long item_absolute_index)
{
    bool result = false;
    if (controller_reward_state_get_if_ready(controller_index) != NULL)
    {
        c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * flags =
            get_purchase_property_flags_for_controller_const(controller_index, item_absolute_index);
        if (flags != NULL)
        {
            result = flags->test(_purchase_forced_visible_and_purchasable);
        }
    }
    return result;
}

bool reward_persistence_cookie_purchasable_item_bypassed(e_controller_index controller_index, long item_absolute_index)
{
    bool result = false;
    if (controller_reward_state_get_if_ready(controller_index) != NULL)
    {
        c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * flags =
            get_purchase_property_flags_for_controller_const(controller_index, item_absolute_index);
        if (flags != NULL)
        {
            result = flags->test(_purchase_bypassed);
        }
    }
    return result;
}

bool reward_persistence_cookie_purchasable_item_granted_by_LSP_or_DLC(e_controller_index controller_index, long item_absolute_index)
{
    return reward_persistence_cookie_purchasable_item_granted_by_LSP(controller_index, item_absolute_index)
        || reward_persistence_cookie_purchasable_item_granted_by_DLC(controller_index, item_absolute_index);
}

bool reward_persistence_cookie_purchasable_item_granted_by_LSP(e_controller_index controller_index, long item_absolute_index)
{
    bool result = false;
    if (controller_reward_state_get_if_ready(controller_index) != NULL)
    {
        c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * flags =
            get_purchase_property_flags_for_controller_const(controller_index, item_absolute_index);
        if (flags != NULL)
        {
            result = flags->test(_purchase_granted);
        }
    }
    return result;
}

bool reward_persistence_cookie_purchasable_item_granted_by_DLC(e_controller_index controller_index, long item_absolute_index)
{
    return purchasable_item_owned_through_dlc(controller_index, item_absolute_index);
}

bool reward_persistence_cookie_purchasable_item_banned(e_controller_index controller_index, long item_absolute_index)
{
    bool result = false;
    if (controller_reward_state_get_if_ready(controller_index) != NULL)
    {
        c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * flags =
            get_purchase_property_flags_for_controller_const(controller_index, item_absolute_index);
        if (flags != NULL)
        {
            result = flags->test(_purchase_banned);
        }
    }
    return result;
}

bool reward_persistence_commendation_increment(e_controller_index controller_index, long commendation_absolute_index)
{
    bool result = false;
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    if (controller_reward_state != NULL)
    {
        if (commendation_absolute_index != NONE)
        {
            if (controller_reward_state->user_reward_state_source == _persistent_rewards_state_source_LSP)
            {
                s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
                persistent_reward_state_increment_commendation(&controller_reward_state->user_reward_state.rewards_all_time, commendation_absolute_index);
                persistent_reward_state_increment_commendation(&controller_reward_state->user_reward_state.rewards_today_online, commendation_absolute_index);
                controller_reward_state->user_reward_state.last_modification_timestamp = time(NULL);
                if (commendation_globals != NULL
                    && commendation_absolute_index >= 0
                    && commendation_absolute_index < commendation_globals->commendations.count)
                {
                    s_commendation_definition const * definition = static_cast<s_commendation_definition const *>(
                        tag_block_get_element_with_size(&commendation_globals->commendations, commendation_absolute_index, sizeof(s_commendation_definition)));
                    generate_event(_event_message, "player_rewards:persistence: Incrementing commendation %s.  controller_index %d", string_id_get(definition->name), controller_index);
                    long progress = reward_persistence_commendation_get_progress(controller_index, commendation_absolute_index);
                    if (progress == 1 || (definition->progression_display_interval != 0 && (progress % definition->progression_display_interval) == 0))
                    {
                        chud_messaging_post_progression_toast(
                            player_mapping_get_player_by_input_controller(controller_index),
                            definition->name,
                            static_cast<float>(commendation_globals->progression_display_time));
                    }
                }
                result = true;
            }
            else
            {
                static volatile long x_event_category_index = -1;
                s_event_properties properties = { _event_error, 0, x_event_category_index };
                if (event_query(&properties))
                {
                    long event_id = event_process(&properties, "player_rewards:persistence: controller_index #%d earned commendation #%d offline, this shouldn't be possible", controller_index, commendation_absolute_index);
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &x_event_category_index);
                    }
                }
            }
        }
        else
        {
            generate_event(_event_error, "player_rewards:persistence: commendation_absolute_index is NONE in reward_persistence_commendation_increment.  controller_index %d, commendation_absolute_index %d.", controller_index, commendation_absolute_index);
        }
    }
    else
    {
        generate_event(_event_error, "player_rewards:persistence: Cannot increment commendation because reward state is not available. controller_index %d, commendation_absolute_index %d.", controller_index, commendation_absolute_index);
    }
    return result;
}

long reward_persistence_commendation_get_progress(e_controller_index controller_index, long commendation_absolute_index)
{
    long progress = -1;
    s_controller_reward_state * start = controller_reward_state_get_if_ready(controller_index);
    if (start != NULL)
    {
        if (commendation_absolute_index != NONE)
        {
            s_persistent_commendation_state const * commendations = &start->user_reward_state.rewards_all_time.commendations;
            s_persistent_per_commendation_state const * entry = &commendations->commendation_array[commendation_absolute_index];
            progress = entry->progress;
        }
        else
        {
            generate_event(_event_error, "player_rewards:persistence: commendation_absolute_index is NONE in reward_persistence_commendation_get_progress.  controller_index %d, commendation_absolute_index %d.", controller_index, commendation_absolute_index);
        }
    }
    return progress;
}

bool reward_persistence_controller_has_synced_with_lsp(e_controller_index controller_index)
{
    bool valid = false;
    s_controller_reward_state * secondary = controller_reward_state_get_if_ready(controller_index);
    if (secondary != NULL)
    {
        valid = secondary->user_reward_state_source == _persistent_rewards_state_source_LSP;
    }
    return valid;
}

bool reward_persistence_controller_is_online_user(e_controller_index controller_index)
{
    bool result = false;
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    if (controller_reward_state != NULL)
    {
        result = controller_reward_state->user_reward_state.flags.test(_player_reward_flag_online_user);
    }
    return result;
}

void reward_persistence_notify_controller_wants_to_become_online_rewards_player(e_controller_index controller_index)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    if (controller_reward_state != NULL)
    {
        if (controller_reward_state->last_lsp_authenticated_reward_state_valid)
        {
            reward_persistence_set_reward_state_from_LSP(controller_index, &controller_reward_state->last_lsp_authenticated_reward_state);
        }
        else
        {
            generate_event(_event_warning, "player_rewards:persistence: Cannot upgrade to online rewards player, controller has no last_lsp_authenticated_reward_state. controller_index %d.", controller_index);
        }
    }
    else
    {
        generate_event(_event_warning, "player_rewards:persistence: Cannot upgrade to online rewards player, reward state is not available. controller_index %d.", controller_index);
    }
}

void reward_persistence_extract_current_reward_state(e_controller_index controller_index, s_persistent_reward_state * out_reward_state)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    memset(out_reward_state, 0, sizeof(s_persistent_reward_state));
    if (controller_reward_state != NULL)
    {
        *out_reward_state = controller_reward_state->user_reward_state.rewards_all_time;
    }
    else
    {
        generate_event(_event_warning, "player_rewards:persistence: Cannot extract_current_reward_state, reward state is not available. controller_index %d.", controller_index);
    }
}

unsigned char reward_persistence_get_purchasable_items_percentage_owned(e_controller_index controller_index)
{
    unsigned char desc = 0;
    s_controller_reward_state * max_val = controller_reward_state_try_and_get(controller_index);
    if (max_val != NULL)
    {
        desc = max_val->cached_purchasable_items_percentage_owned;
    }
    return desc;
}

void reward_persistence_dump_current_reward_state_hs(void)
{
    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
        if (controller_reward_state != NULL)
        {
            s_user_reward_state * user_state = &controller_reward_state->user_reward_state;
            char time_buffer[32];
            generate_event(_event_warning, "player_rewards:persistence: Dumping current reward state for controller %d", controller_index);
            generate_event(_event_warning, "player_rewards:persistence: user_reward_state_source %s", persistent_reward_state_source_strings[controller_reward_state->user_reward_state_source]);
            ctime_s(time_buffer, sizeof(time_buffer), &controller_reward_state->last_profile_sync_timestamp);
            generate_event(_event_warning, "player_rewards:persistence: last profile sync timestamp %s", time_buffer);
            ctime_s(time_buffer, sizeof(time_buffer), &controller_reward_state->last_lsp_sync_completed_timestamp);
            generate_event(_event_warning, "player_rewards:persistence: last lsp sync completed timestamp %s", time_buffer);
            ctime_s(time_buffer, sizeof(time_buffer), &controller_reward_state->last_lsp_sync_modification_timestamp);
            generate_event(_event_warning, "player_rewards:persistence: last modification timestamp from last lsp sync %s", time_buffer);
            generate_event(_event_warning, "player_rewards:persistence: all time: cookies %d, cookie award count %d", user_state->rewards_all_time.cookies.cookie_count, user_state->rewards_all_time.cookies.cookie_award_count);
            generate_event(_event_warning, "player_rewards:persistence: today online: cookies %d, cookie award count %d", user_state->rewards_today_online.cookies.cookie_count, user_state->rewards_today_online.cookies.cookie_award_count);
            generate_event(_event_warning, "player_rewards:persistence: today offline: cookies %d, cookie award count %d", user_state->rewards_today_offline.cookies.cookie_count, user_state->rewards_today_offline.cookies.cookie_award_count);
            generate_event(_event_warning, "player_rewards:persistence: today day index (day since jan 1 1970, user time zone) %d", user_state->today_day_index);
            ctime_s(time_buffer, sizeof(time_buffer), &user_state->last_modification_timestamp);
            generate_event(_event_warning, "player_rewards:persistence: last modification timestamp %s", time_buffer);
            generate_event(_event_warning, "player_rewards:persistence: has passed through insecure storage: %s", user_state->flags.test(_player_reward_flag_passed_through_insecure_storage) ? "Yes" : "No");
            generate_event(_event_warning, "player_rewards:persistence: timezone (seconds offset from UTC): %d", user_state->timezone_offset_seconds);
        }
    }
}

void reward_persistence_reinitialize_reward_state_from_storage_hs(e_controller_index controller_index)
{
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        s_reward_persistence_globals * globals = &g_reward_persistence_globals;
        s_controller_reward_state * controller_reward_state = &globals->controller_reward_states[controller_index];
        memset(controller_reward_state, 0, sizeof(s_controller_reward_state));
        controller_reward_state->controller_signed_in = true;
        controller_reward_state->user_reward_state_source = _persistent_rewards_state_source_none;
    }
    else
    {
        generate_event(_event_error, "player_rewards:persistence: Invalid controller index passed to reward_persistence_reinitialize_reward_state_from_storage_hs().");
    }
}

void reward_persistence_commendation_set_progress(e_controller_index controller_index, long commendation_absolute_index, long progress)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    if (controller_reward_state != NULL)
    {
        if (commendation_absolute_index != NONE)
        {
            s_persistent_commendation_state * commendations = &controller_reward_state->user_reward_state.rewards_all_time.commendations;
            s_persistent_per_commendation_state * entry = &commendations->commendation_array[commendation_absolute_index];
            entry->progress = static_cast<short>(progress > SHRT_MAX ? SHRT_MAX : progress);
        }
        else
        {
            generate_event(_event_error, "player_rewards:persistence: commendation_absolute_index is NONE in reward_persistence_commendation_set_progress.  controller_index %d, commendation_absolute_index %d.", controller_index, commendation_absolute_index);
        }
    }
    else
    {
        generate_event(_event_warning, "player_rewards:persistence: Cannot get commendation progress because reward state is not available. controller_index %d, commendation_absolute_index %d.", controller_index, commendation_absolute_index);
    }
}

void reward_persistence_reset_reward_state_hs(e_controller_index controller_index)
{
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        s_reward_persistence_globals * globals = &g_reward_persistence_globals;
        s_controller_reward_state * controller_reward_state = &globals->controller_reward_states[controller_index];
        c_enum<e_persistent_rewards_state_source, unsigned char, _persistent_rewards_state_source_none, k_persistent_rewards_state_source_count> saved_source = controller_reward_state->user_reward_state_source;
        bool saved_signed_in = controller_reward_state->controller_signed_in;
        memset(controller_reward_state, 0, sizeof(s_controller_reward_state));
        controller_reward_state->controller_signed_in = saved_signed_in;
        controller_reward_state->user_reward_state_source = saved_source;
        reward_persistence_write_to_profile();
        reward_persistence_sync_with_lsp();
    }
    else
    {
        generate_event(_event_error, "player_rewards:persistence: Invalid controller index passed to reward_persistence_reset_reward_state_hs().");
    }
}

void reward_persistence_set_purchase_state_hs(e_controller_index controller_index, long item_absolute_index, long purchase_state)
{
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
        if (controller_reward_state != NULL)
        {
            controller_reward_state->user_reward_state.rewards_all_time.purchases.purchase_array[item_absolute_index].set_unsafe(static_cast<unsigned char>(purchase_state));
        }
    }
}

void reward_persistence_update_controller(e_controller_index controller_index)
{
    s_controller_reward_state * parent = controller_reward_state_get(controller_index);
    switch (parent->user_reward_state_source)
    {
    case _persistent_rewards_state_source_none:
        {
            c_controller_interface * stage = controller_get(controller_index);
            if (stage->get_player_profile_interface() != NULL && stage->player_profile_interface_has_valid_contents())
            {
                c_player_profile_interface * inner = stage->get_player_profile_interface_writable();
                if (inner != NULL)
                {
                    reward_persistence_reward_state_read_from_profile(stage->get_player_xuid(), parent, inner);
                }
            }
        }
        break;
    case _persistent_rewards_state_source_profile:
        reward_persistence_build_and_start_lsp_sync(controller_index);
        break;
    case _persistent_rewards_state_source_LSP:
        if (!online_is_connected_to_live())
        {
            parent->user_reward_state_source = _persistent_rewards_state_source_profile;
            generate_event(_event_warning, "player_rewards:persistence: downgrading controller %d from source_LSP to source_profile because we are no longer connected to live.", controller_index);
        }
        break;
    }

    if (parent->user_reward_state_source != _persistent_rewards_state_source_none)
    {
        double dt_sync = difftime(parent->user_reward_state.last_modification_timestamp, parent->last_profile_sync_timestamp);
        bool should_sync = dt_sync >= 0.0;
        double since_sync = difftime(time(NULL), parent->last_profile_sync_timestamp);
        bool past_limit = since_sync >= 300.0;
        if (should_sync && past_limit)
        {
            c_controller_interface * stage = controller_get(controller_index);
            c_player_profile_interface * inner = stage->get_player_profile_interface_writable();
            if (inner != NULL)
            {
                reward_persistence_reward_state_write_to_profile(stage->get_player_xuid(), parent, inner);
            }
        }
    }

    if (parent->user_reward_state_source != _persistent_rewards_state_source_none)
    {
        double elapsed = difftime(parent->user_reward_state.last_modification_timestamp, parent->last_lsp_sync_modification_timestamp);
        bool enough_time_since_lsp = elapsed >= 0.0;
        double dt_mod = difftime(time(NULL), parent->last_lsp_sync_completed_timestamp);
        bool modified_since_lsp = dt_mod >= 600.0;
        if (enough_time_since_lsp && modified_since_lsp)
        {
            reward_persistence_build_and_start_lsp_sync(controller_index);
        }
    }

    if (parent->user_reward_state_source != _persistent_rewards_state_source_none)
    {
        reward_persistence_update_time_tracking(parent);
    }

    if (!g_rewards_disable_automatic_purchase_sanitization)
    {
        reward_persistence_controller_sanitize_owned_purchases(controller_index);
    }
}

void reward_persistence_build_and_start_lsp_sync(e_controller_index controller_index)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    reward_persistence_verify_definition_checksums_are_valid();
    if (controller_reward_state != NULL)
    {
        s_user_reward_state * map = &controller_reward_state->user_reward_state;
        s_lsp_upload_reward_state upload_state;
        upload_state.rewards_all_time = map->rewards_all_time;
        upload_state.rewards_today_online = map->rewards_today_online;
        upload_state.rewards_today_offline = map->rewards_today_offline;
        upload_state.purchase_orders = map->purchase_orders;
        upload_state.today_day_index = map->today_day_index;
        upload_state.timezone_offset_seconds = map->timezone_offset_seconds;
        upload_state.commendation_definition_checksum = globals->commendation_definition_checksum;
        upload_state.purchase_definition_checksum = globals->purchase_definition_checksum;
        upload_state.last_modification_timestamp = map->last_modification_timestamp;
        upload_state.passed_through_insecure_storage = map->flags.test(_player_reward_flag_passed_through_insecure_storage);
        upload_state.player_name.set_wchar(controller_get(controller_index)->get_display_name());
        upload_state.last_game_hopper_identifier = map->last_game_hopper_identifier;
        upload_state.last_game_set_entry_index = map->last_game_set_entry_index;
        upload_state.last_game_timestamp = map->last_game_timestamp;
        upload_state.last_game_was_quit = map->last_game_was_quit;
        upload_state.jackpot_cookies_awarded = map->jackpot_cookies_awarded;
        upload_state.last_read_cookie_count = controller_reward_state->last_read_cookie_count;
        upload_state.last_read_canary_timestamp = controller_reward_state->last_read_canary_timestamp;
        upload_state.last_read_canary1 = controller_reward_state->last_read_canary1;
        upload_state.last_read_xuid = controller_reward_state->last_read_xuid;
        upload_state.last_read_canary2 = controller_reward_state->last_read_canary2;

        bool should_sync = true;
        should_sync = should_sync && !g_player_reward_disable_lsp_syncs;
        if (controller_reward_state->lsp_sync_completed && !controller_reward_state->user_reward_state.flags.test(_player_reward_flag_online_user))
        {
            should_sync = false;
        }
        if (!controller_get(controller_index)->is_signed_in_to_live())
        {
            should_sync = false;
        }
        if (should_sync)
        {
            reward_persistence_lsp_start_sync(controller_index, &upload_state);
        }
    }
}

void lsp_sync_completed_callback(
    c_enum<e_lsp_download_completed_result, unsigned char, _lsp_download_completed_result_succeeded, k_lsp_download_completed_result_count> result,
    e_controller_index controller_index,
    s_lsp_upload_reward_state const * uploaded_state,
    s_lsp_download_reward_state const * downloaded_state)
{
    s_controller_reward_state * owner = controller_reward_state_try_and_get(controller_index);
    if (result == _lsp_download_completed_result_succeeded && owner != NULL)
    {
        long purchase_list_count = cookie_purchase_get_global_item_count();
        owner->last_lsp_authenticated_reward_state.user_reward_state = owner->user_reward_state;
        owner->last_lsp_authenticated_reward_state.bonus_cookies = downloaded_state->bonus_cookies;
        owner->last_lsp_authenticated_reward_state.bonus_is_generic = downloaded_state->bonus_is_generic;
        s_user_reward_state * reward_state_to_correct = &owner->last_lsp_authenticated_reward_state.user_reward_state;
        s_persistent_reward_state params;
        s_persistent_reward_state backup;
        s_persistent_reward_state_delta options;
        params = reward_state_to_correct->rewards_all_time;
        backup = reward_state_to_correct->rewards_all_time;
        reward_persistence_subtract_persistent_states(&options, &downloaded_state->rewards_all_time, &uploaded_state->rewards_all_time);
        reward_persistence_apply_persistent_state_delta(&reward_state_to_correct->rewards_all_time, &backup, &options);

        s_persistent_purchase_state const * left = &downloaded_state->rewards_all_time.purchases;
        s_persistent_purchase_state * local_purchase_state = &reward_state_to_correct->rewards_all_time.purchases;
        {
            s_persistent_purchase_state span;
            memset(&span, 0, sizeof(s_persistent_purchase_state));
            for (long purchase_index = 0; purchase_index < span.purchase_array.get_count(); ++purchase_index)
            {
                bool status = false;
                if (purchase_index >= 0 && purchase_index < purchase_list_count)
                {
                    s_cookie_purchase_definition const * level = cookie_purchase_global_item_get_definition(purchase_index);
                    if (level->flags.test(_cookie_purchase_flag_lsp_authoritative))
                    {
                        status = true;
                    }
                }
                span.purchase_array[purchase_index] = left->purchase_array[purchase_index];
                if (!status)
                {
                    span.purchase_array[purchase_index].set(
                        _purchase_owned,
                        local_purchase_state->purchase_array[purchase_index].test(_purchase_owned)
                            || left->purchase_array[purchase_index].test(_purchase_owned));
                }
            }
            *local_purchase_state = span;
        }

        if (!uploaded_state->passed_through_insecure_storage)
        {
            for (long purchase_index = 0; purchase_index < local_purchase_state->purchase_array.get_count(); ++purchase_index)
            {
                if (uploaded_state->rewards_all_time.purchases.purchase_array[purchase_index].test(_purchase_owned)
                    && !downloaded_state->rewards_all_time.purchases.purchase_array[purchase_index].test(_purchase_owned))
                {
                    local_purchase_state->purchase_array[purchase_index].set(_purchase_owned, false);
                }
            }
        }

        {
            long selection = get_total_cost_of_items(controller_index, local_purchase_state);
            do
            {
                if (selection <= reward_state_to_correct->rewards_all_time.cookies.cookie_count)
                {
                    break;
                }
                c_static_stack<long, k_maximum_persistent_purchases> bounds;
                for (long purchase_index = 0; purchase_index < purchase_list_count; ++purchase_index)
                {
                    if (local_purchase_state->purchase_array[purchase_index].test(_purchase_owned)
                        && !local_purchase_state->purchase_array[purchase_index].test(_purchase_granted)
                        && !reward_persistence_cookie_purchasable_item_granted_by_DLC(controller_index, purchase_index))
                    {
                        bounds.push_back(purchase_index);
                    }
                }
                qsort_elements(bounds.get_elements(), bounds.count(), sizeof(long), compare_purchases_for_highest_rank_and_cost, left);
                for (long i = 0; i < bounds.count(); ++i)
                {
                    long purchase_index = bounds[i];
                    s_cookie_purchase_definition const * level = cookie_purchase_global_item_get_definition(purchase_index);
                    local_purchase_state->purchase_array[purchase_index].set(_purchase_owned, false);
                    selection -= level->cookie_cost;
                    assert_decomp(!local_purchase_state->purchase_array[purchase_index].test(_purchase_granted), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 1843);
                    assert_decomp(!reward_persistence_cookie_purchasable_item_granted_by_DLC(controller_index, purchase_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 1844);
                    generate_event(_event_warning, "player_rewards:persistence: removing purchase item %d from controller %d because we don't have enough money and it is the least legit item we own.", purchase_index, controller_index);
                    if (selection <= reward_state_to_correct->rewards_all_time.cookies.cookie_count)
                    {
                        break;
                    }
                }
            } while (0);
        }

        for (long purchase_index = 0; purchase_index < k_maximum_persistent_purchases; ++purchase_index)
        {
            if (local_purchase_state->purchase_array[purchase_index].test(_purchase_banned))
            {
                local_purchase_state->purchase_array[purchase_index].set(_purchase_owned, false);
            }
        }
        for (long purchase_index = purchase_list_count; purchase_index < local_purchase_state->purchase_array.get_count(); ++purchase_index)
        {
            local_purchase_state->purchase_array[purchase_index].clear();
        }
        assert_decomp(get_total_cost_of_items(controller_index, &reward_state_to_correct->rewards_all_time.purchases) <= reward_state_to_correct->rewards_all_time.cookies.cookie_count, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 1883);

        if (reward_state_to_correct->purchase_orders.count() > 0)
        {
            long new_count = 0;
            s_persistent_purchase_state const * remote_purchases = &downloaded_state->rewards_all_time.purchases;
            for (long i = 0; i < reward_state_to_correct->purchase_orders.count(); ++i)
            {
                if (remote_purchases->purchase_array[i].test(_purchase_owned))
                {
                    reward_state_to_correct->purchase_orders[new_count] = reward_state_to_correct->purchase_orders[i];
                    ++new_count;
                }
            }
            reward_state_to_correct->purchase_orders.resize(new_count);
        }

        reward_state_to_correct->jackpot_hopper_identifier = downloaded_state->jackpot_hopper_identifier;
        reward_state_to_correct->jackpot_cookies = downloaded_state->jackpot_cookies;
        reward_state_to_correct->jackpot_expiration_timestamp = downloaded_state->jackpot_expiration_timestamp;
        reward_state_to_correct->jackpot_cookies_awarded -= uploaded_state->jackpot_cookies_awarded;
        if (reward_state_to_correct->jackpot_cookies_awarded < 0)
        {
            generate_event(_event_error, "player_rewards:persistence: jackpot cookies awarded went below zero.");
            reward_state_to_correct->jackpot_cookies_awarded = 0;
        }
        if (uploaded_state->last_game_hopper_identifier == reward_state_to_correct->last_game_hopper_identifier
            && uploaded_state->last_game_set_entry_index == reward_state_to_correct->last_game_set_entry_index
            && uploaded_state->last_game_timestamp == reward_state_to_correct->last_game_timestamp)
        {
            reward_state_to_correct->last_game_hopper_identifier = 0xFFFF;
            reward_state_to_correct->last_game_set_entry_index = 0;
            reward_state_to_correct->last_game_timestamp = 0;
            reward_state_to_correct->last_game_was_quit = false;
        }

        owner->last_lsp_authenticated_reward_state_valid = true;
        {
            bool queue = false;
            if (owner->user_reward_state.flags.test(_player_reward_flag_online_user))
            {
                queue = true;
            }
            else
            {
                s_persistent_reward_state_delta candidate;
                reward_persistence_subtract_persistent_states(&candidate, &reward_state_to_correct->rewards_all_time, &owner->user_reward_state.rewards_all_time);
                if (candidate.cookies.cookie_count < 0)
                {
                    user_interface_ask_user_to_become_online_rewards_player(controller_index, -candidate.cookies.cookie_count);
                    generate_event(_event_message, "player_rewards:persistence: Controller %d is being given the pinocchio prompt.", controller_index);
                }
                else
                {
                    queue = true;
                    generate_event(_event_message, "player_rewards:persistence: Controller %d was just upgraded to online rewards automatically.", controller_index);
                }
            }
            if (queue)
            {
                reward_persistence_set_reward_state_from_LSP(controller_index, &owner->last_lsp_authenticated_reward_state);
            }
        }
        owner->lsp_sync_completed = true;
        owner->last_lsp_sync_completed_timestamp = time(NULL);
        owner->last_lsp_sync_modification_timestamp = uploaded_state->last_modification_timestamp;
        if (memcmp(&params, &reward_state_to_correct->rewards_all_time, sizeof(s_persistent_reward_state)) != 0)
        {
            c_controller_interface * segment = controller_get(controller_index);
            c_player_profile_interface * world = segment->get_player_profile_interface_writable();
            if (world != NULL)
            {
                reward_persistence_reward_state_write_to_profile(segment->get_player_xuid(), owner, world);
            }
            owner->user_reward_state.last_modification_timestamp = time(NULL);
        }
        generate_event(_event_message, "player_rewards:persistence: lsp sync completed successfully for controller %d.", controller_index);
    }
}

bool compare_purchases_for_highest_rank_and_cost(void const * a, void const * b, void const * context)
{
    bool flag = false;
    long a_idx = *static_cast<long const *>(a);
    long slot = *static_cast<long const *>(b);
    s_cookie_purchase_definition const * purchase_a_definition = cookie_purchase_global_item_get_definition(a_idx);
    s_cookie_purchase_definition const * purchase_b_definition = cookie_purchase_global_item_get_definition(slot);
    s_persistent_purchase_state const * downloaded_purchases = static_cast<s_persistent_purchase_state const *>(context);
    assert_decomp(purchase_a_definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 1585);
    assert_decomp(purchase_b_definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 1586);

    e_player_grade a_grade;
    e_player_sub_grade sub_tier_a;
    e_player_grade second_grade;
    e_player_sub_grade sub_tier_b;
    cookie_purchase_item_get_minimum_purchasable_grade_and_subgrade(purchase_a_definition, &a_grade, &sub_tier_a);
    cookie_purchase_item_get_minimum_purchasable_grade_and_subgrade(purchase_b_definition, &second_grade, &sub_tier_b);
    long cost_left = purchase_a_definition->cookie_cost;
    long cost_right = purchase_b_definition->cookie_cost;

    if (!cookie_purchase_item_can_be_unlocked_by_dlc(a_idx) && cookie_purchase_item_can_be_unlocked_by_dlc(slot))
    {
        flag = true;
    }
    else if (cookie_purchase_item_can_be_unlocked_by_dlc(a_idx) == cookie_purchase_item_can_be_unlocked_by_dlc(slot))
    {
        if (downloaded_purchases->purchase_array[a_idx].test(_purchase_owned)
            && !downloaded_purchases->purchase_array[slot].test(_purchase_owned))
        {
            flag = true;
        }
        else if (downloaded_purchases->purchase_array[a_idx].test(_purchase_owned)
            == downloaded_purchases->purchase_array[slot].test(_purchase_owned))
        {
            if (second_grade > a_grade)
            {
                flag = true;
            }
            else if (second_grade == a_grade)
            {
                if (sub_tier_b > sub_tier_a)
                {
                    flag = true;
                }
                else if (sub_tier_b == sub_tier_a)
                {
                    if (cost_right > cost_left)
                    {
                        flag = true;
                    }
                }
            }
        }
    }
    return flag;
}

long get_total_cost_of_items(e_controller_index controller_index, s_persistent_purchase_state const * purchase_state)
{
    long total_cost = 0;
    long num_entries = cookie_purchase_get_global_item_count();
    for (long i = 0; i < num_entries; ++i)
    {
        s_cookie_purchase_definition const * override_val = cookie_purchase_global_item_get_definition(i);
        if (override_val != NULL
            && purchase_state->purchase_array[i].test(_purchase_owned)
            && !purchase_state->purchase_array[i].test(_purchase_granted)
            && !reward_persistence_cookie_purchasable_item_granted_by_DLC(controller_index, i))
        {
            total_cost += override_val->cookie_cost;
        }
    }
    return total_cost;
}

void lsp_sync_failing_callback(e_controller_index controller_index, long failing_duration_milliseconds)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_try_and_get(controller_index);
    if (controller_reward_state != NULL)
    {
        long const k_lsp_timeout_milliseconds = 30000;
        if (failing_duration_milliseconds >= k_lsp_timeout_milliseconds
            && controller_reward_state->user_reward_state_source == _persistent_rewards_state_source_LSP)
        {
            controller_reward_state->user_reward_state_source = _persistent_rewards_state_source_profile;
            generate_event(_event_warning, "player_rewards:persistence: downgrading controller %d from source_LSP to source_profile because lsp syncs have been failing for %d milliseconds (lsp rewards endpoint down?).", controller_index, failing_duration_milliseconds);
        }
    }
    else
    {
        generate_event(_event_message, "player_rewards:persistence: !controller_reward_state in lsp_sync_failing_callback for controller %d.", controller_index);
    }
}

s_controller_reward_state * controller_reward_state_get_if_ready(e_controller_index controller_index)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_try_and_get(controller_index);
    if (controller_reward_state != NULL && controller_reward_state->user_reward_state_source == _persistent_rewards_state_source_none)
    {
        controller_reward_state = NULL;
    }
    return controller_reward_state;
}

s_controller_reward_state * controller_reward_state_get(e_controller_index controller_index)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_try_and_get(controller_index);
    assert_decomp(controller_reward_state, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2077);
    return controller_reward_state;
}

s_controller_reward_state * controller_reward_state_try_and_get(e_controller_index controller_index)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    s_controller_reward_state * controller_reward_state = NULL;
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        controller_reward_state = &globals->controller_reward_states[controller_index];
        if (!controller_reward_state->controller_signed_in)
        {
            controller_reward_state = NULL;
        }
    }
    else
    {
        static unsigned long last_warning_time = 0;
        if (system_milliseconds() > last_warning_time + 1000)
        {
            generate_event(_event_error, "player_rewards:persistence: Out of range controller provided.");
            last_warning_time = system_milliseconds();
        }
    }
    return controller_reward_state;
}

void persistent_reward_state_add_cookies(s_persistent_cookie_state * cookie_state, long number_of_cookies)
{
    cookie_state->cookie_count += ((number_of_cookies > 0 ? number_of_cookies : 0) < LONG_MAX - cookie_state->cookie_count)
        ? (number_of_cookies > 0 ? number_of_cookies : 0)
        : (LONG_MAX - cookie_state->cookie_count);
    if (cookie_state->cookie_award_count < LONG_MAX)
    {
        cookie_state->cookie_award_count++;
    }
}

void persistent_reward_state_record_purchase(s_persistent_purchase_state * purchase_state, long item_absolute_index)
{
    c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> * flags =
        get_purchase_property_flags(purchase_state, item_absolute_index);
    flags->set(_purchase_owned, true);
}

void persistent_reward_state_increment_commendation(s_persistent_reward_state * reward_state, long commendation_absolute_index)
{
    if (commendation_absolute_index >= 0 && commendation_absolute_index < static_cast<unsigned long>(k_maximum_persistent_commendations))
    {
        long new_progress = reward_state->commendations.commendation_array[commendation_absolute_index].progress + 1;
        reward_state->commendations.commendation_array[commendation_absolute_index].progress = static_cast<short>(new_progress > SHRT_MAX ? SHRT_MAX : new_progress);
    }
    else
    {
        generate_event(_event_warning, "player_rewards:persistence: Trying to increment commendation %d (out of range [%d, %d]).", commendation_absolute_index, 0, k_maximum_persistent_commendations);
    }
}

void reward_persistence_reward_state_read_from_profile(unsigned __int64 player_xuid, s_controller_reward_state * controller_reward_state, c_player_profile_interface * player_profile)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    s_profile_user_reward_state profile_reward_state;
    bool checksum_mismatch = false;
    player_profile->get_reward_state(&profile_reward_state);
    reward_persistence_verify_definition_checksums_are_valid();
    if (profile_reward_state.flags.test(_player_reward_flag_passed_through_insecure_storage))
    {
        if (profile_reward_state.commendation_definition_checksum != globals->commendation_definition_checksum
            || profile_reward_state.purchase_definition_checksum != globals->purchase_definition_checksum)
        {
            generate_event(_event_error, "player_rewards:persistence: Ignoring profile-stored reward state (purchases & etc) for controller %d because the commendation or purchase definition tag changed since this profile was saved.", player_profile->get_controller_index());
            checksum_mismatch = true;
        }
        controller_reward_state->user_reward_state.flags = profile_reward_state.flags;
    }
    if (!checksum_mismatch)
    {
        controller_reward_state->user_reward_state.rewards_all_time = profile_reward_state.rewards_all_time;
        controller_reward_state->user_reward_state.rewards_today_online = profile_reward_state.rewards_today_online;
        controller_reward_state->user_reward_state.rewards_today_offline = profile_reward_state.rewards_today_offline;
        controller_reward_state->user_reward_state.today_day_index = profile_reward_state.today_day_index;
        controller_reward_state->user_reward_state.last_modification_timestamp = time(NULL);
    }
    update_cached_purchasable_items_percentage_owned(player_profile->get_controller_index());
    controller_reward_state->user_reward_state_source = _persistent_rewards_state_source_profile;
    controller_reward_state->last_profile_sync_timestamp = time(NULL);
    reward_persistence_update_time_tracking(controller_reward_state);
    if (!profile_reward_state.flags.test(_player_reward_flag_passed_through_insecure_storage))
    {
        s_profile_user_reward_state updated_profile_reward_state;
        reward_persistence_reward_state_write_to_profile(player_xuid, controller_reward_state, player_profile);
        player_profile->get_reward_state(&updated_profile_reward_state);
        reward_persistence_record_last_read_canary_state(controller_reward_state, &updated_profile_reward_state);
    }
    else if (!checksum_mismatch)
    {
        reward_persistence_record_last_read_canary_state(controller_reward_state, &profile_reward_state);
    }
}

void reward_persistence_record_last_read_canary_state(s_controller_reward_state * controller_reward_state, s_profile_user_reward_state const * profile_reward_state)
{
    assert_decomp(controller_reward_state, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2219);
    assert_decomp(profile_reward_state, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2220);
    controller_reward_state->last_read_cookie_count = profile_reward_state->rewards_all_time.cookies.cookie_count;
    controller_reward_state->last_read_canary_timestamp = profile_reward_state->canary_timestamp;
    controller_reward_state->last_read_canary1 = profile_reward_state->canary1;
    controller_reward_state->last_read_xuid = profile_reward_state->xuid;
    controller_reward_state->last_read_canary2 = profile_reward_state->canary2;
}

void reward_persistence_reward_state_write_to_profile(unsigned __int64 player_xuid, s_controller_reward_state * controller_reward_state, c_player_profile_interface * player_profile)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    s_profile_user_reward_state profile_reward_state;
    reward_persistence_verify_definition_checksums_are_valid();
    memset(&profile_reward_state, 0, sizeof(s_profile_user_reward_state));
    profile_reward_state.rewards_all_time = controller_reward_state->user_reward_state.rewards_all_time;
    profile_reward_state.rewards_today_online = controller_reward_state->user_reward_state.rewards_today_online;
    profile_reward_state.rewards_today_offline = controller_reward_state->user_reward_state.rewards_today_offline;
    profile_reward_state.today_day_index = controller_reward_state->user_reward_state.today_day_index;
    profile_reward_state.commendation_definition_checksum = globals->commendation_definition_checksum;
    profile_reward_state.purchase_definition_checksum = globals->purchase_definition_checksum;
    profile_reward_state.flags = controller_reward_state->user_reward_state.flags;
    profile_reward_state.canary_timestamp = time(NULL);
    profile_reward_state.xuid = player_xuid;
    profile_reward_state.canary1 = reward_persistence_compute_canary1(profile_reward_state.canary_timestamp, profile_reward_state.rewards_all_time.cookies.cookie_count);
    profile_reward_state.canary2 = reward_persistence_compute_canary2(profile_reward_state.xuid, profile_reward_state.rewards_all_time.cookies.cookie_count);
    player_profile->set_reward_state(&profile_reward_state, true);
    controller_reward_state->last_profile_sync_timestamp = time(NULL);
}

__int64 reward_persistence_compute_canary1(__int64 timestamp, long cookie_count)
{
    __int64 step = 0;
    s_reward_persistence_canary_data next;
    memset(&next, 0, sizeof(s_reward_persistence_canary_data));
    next.signature = 'TIMM';
    next.cookie_count = cookie_count;
    next.timestamp = timestamp;
    s_network_http_request_hash hash;
    if (security_calculate_hash(&next, sizeof(s_reward_persistence_canary_data), false, &hash))
    {
        memcpy(&step, &hash, sizeof(step));
    }
    return step;
}

long reward_persistence_compute_canary2(unsigned __int64 player_xuid, long cookie_count)
{
    long const k_divisor = 10000;
    long client = static_cast<long>((~player_xuid) & 0xFFFFFFFFULL);
    client -= cookie_count / k_divisor;
    return client;
}

void reward_persistence_update_time_tracking(s_controller_reward_state * controller_reward_state)
{
    long previous_timezone_offset = controller_reward_state->user_reward_state.timezone_offset_seconds;
    _get_timezone(&controller_reward_state->user_reward_state.timezone_offset_seconds);
    if (controller_reward_state->user_reward_state.timezone_offset_seconds != previous_timezone_offset)
    {
        generate_event(_event_warning, "player_rewards:persistence: User timezone changed from %d to %d.", previous_timezone_offset, controller_reward_state->user_reward_state.timezone_offset_seconds);
    }
    {
        long current_day_index = get_days_since_january_1_2000_local_time();
        if (controller_reward_state->user_reward_state.today_day_index != current_day_index)
        {
            generate_event(
                _event_warning,
                "player_rewards:persistence: User daily rewards tracking reset because day index went from %d to %d (timezone %d seconds offset from UTC)",
                controller_reward_state->user_reward_state.today_day_index,
                current_day_index,
                controller_reward_state->user_reward_state.timezone_offset_seconds);
            controller_reward_state->user_reward_state.today_day_index = current_day_index;
            memset(&controller_reward_state->user_reward_state.rewards_today_offline, 0, sizeof(s_persistent_offline_reward_state));
            memset(&controller_reward_state->user_reward_state.rewards_today_online, 0, sizeof(s_persistent_reward_state));
            controller_reward_state->user_reward_state.last_modification_timestamp = time(NULL);
        }
    }
}

bool reward_persistence_controller_can_earn_online_rewards(e_controller_index controller_index)
{
    bool bottom = false;
    s_controller_reward_state * section = controller_reward_state_get_if_ready(controller_index);
    if (section != NULL)
    {
        bottom = section->user_reward_state_source == _persistent_rewards_state_source_LSP;
    }
    return bottom;
}

long get_days_since_january_1_2000_local_time(void)
{
    time_t active = time(NULL);
    time_t child = 0;
    long seconds_since = 0;
    tm jan_1_2000_tm;
    memset(&jan_1_2000_tm, 0, sizeof(tm));
    jan_1_2000_tm.tm_year = 100;
    jan_1_2000_tm.tm_mon = 0;
    jan_1_2000_tm.tm_mday = 1;
    jan_1_2000_tm.tm_hour = 0;
    jan_1_2000_tm.tm_min = 0;
    jan_1_2000_tm.tm_sec = 0;
    child = mktime(&jan_1_2000_tm);
    assert_decomp(jan_1_2000_tm.tm_year==100, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2383);
    assert_decomp(jan_1_2000_tm.tm_mon==0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2384);
    assert_decomp(jan_1_2000_tm.tm_mday==1, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2385);
    assert_decomp(jan_1_2000_tm.tm_hour==0 || jan_1_2000_tm.tm_hour==1, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2388);
    assert_decomp(jan_1_2000_tm.tm_min==0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2389);
    assert_decomp(jan_1_2000_tm.tm_sec==0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2390);
    assert_decomp(jan_1_2000_tm.tm_yday==0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2391);
    seconds_since = static_cast<long>(difftime(active, child));
    seconds_since = seconds_since > 0 ? seconds_since : 0;
    return seconds_since / (60 * 60 * 24);
}

void reward_persistence_apply_persistent_state_delta(s_persistent_reward_state * out_reward_state, s_persistent_reward_state const * input_reward_state_1, s_persistent_reward_state_delta const * delta)
{
    assert_decomp(out_reward_state!=input_reward_state_1, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2407);
    memset(out_reward_state, 0, sizeof(s_persistent_reward_state));
    __int64 new_award_count = input_reward_state_1->cookies.cookie_award_count + delta->cookies.cookie_award_count;
    out_reward_state->cookies.cookie_award_count = static_cast<long>(new_award_count > LONG_MAX ? LONG_MAX : new_award_count);
    __int64 mode = input_reward_state_1->cookies.cookie_count + delta->cookies.cookie_count;
    out_reward_state->cookies.cookie_count = static_cast<long>(mode > LONG_MAX ? LONG_MAX : mode);

    for (long i = 0; i < out_reward_state->commendations.commendation_array.get_count(); ++i)
    {
        long new_progress = input_reward_state_1->commendations.commendation_array[i].progress + delta->commendations.commendation_array[i].progress;
        out_reward_state->commendations.commendation_array[i].progress = static_cast<short>(new_progress > SHRT_MAX ? SHRT_MAX : new_progress);
    }

    for (long i = 0; i < out_reward_state->purchases.purchase_array.get_count(); ++i)
    {
        out_reward_state->purchases.purchase_array[i] = input_reward_state_1->purchases.purchase_array[i];
    }
}

void reward_persistence_subtract_persistent_states(s_persistent_reward_state_delta * out_delta, s_persistent_reward_state const * input_reward_state_1, s_persistent_reward_state const * input_reward_state_2)
{
    memset(out_delta, 0, sizeof(s_persistent_reward_state_delta));
    __int64 sector = input_reward_state_1->cookies.cookie_award_count - input_reward_state_2->cookies.cookie_award_count;
    out_delta->cookies.cookie_award_count = static_cast<long>(sector > LONG_MAX ? LONG_MAX : sector);
    __int64 diff_cookie_count = input_reward_state_1->cookies.cookie_count - input_reward_state_2->cookies.cookie_count;
    out_delta->cookies.cookie_count = static_cast<long>(diff_cookie_count > LONG_MAX ? LONG_MAX : diff_cookie_count);

    for (long i = 0; i < out_delta->commendations.commendation_array.get_count(); ++i)
    {
        long diff_progress = input_reward_state_1->commendations.commendation_array[i].progress - input_reward_state_2->commendations.commendation_array[i].progress;
        out_delta->commendations.commendation_array[i].progress = static_cast<short>(diff_progress > SHRT_MAX ? SHRT_MAX : diff_progress);
    }

    for (long i = 0; i < out_delta->purchases.purchase_array.get_count(); ++i)
    {
        out_delta->purchases.purchase_array[i] = input_reward_state_2->purchases.purchase_array[i];
        out_delta->purchases.purchase_array[i] ^= input_reward_state_1->purchases.purchase_array[i];
    }
}

c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> * get_purchase_property_flags(s_persistent_purchase_state * purchase_state, long item_absolute_index)
{
    c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> * result = NULL;
    if (item_absolute_index >= 0 && item_absolute_index < static_cast<unsigned long>(k_maximum_persistent_purchases))
    {
        result = &purchase_state->purchase_array[item_absolute_index];
    }
    return result;
}

c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * get_purchase_property_flags_const(s_persistent_purchase_state const * purchase_state, long item_absolute_index)
{
    c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * result = NULL;
    if (item_absolute_index >= 0 && item_absolute_index < static_cast<unsigned long>(k_maximum_persistent_purchases))
    {
        result = &purchase_state->purchase_array[item_absolute_index];
    }
    return result;
}

c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * get_purchase_property_flags_for_controller_const(e_controller_index controller_index, long item_absolute_index)
{
    c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * result = NULL;
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    if (controller_reward_state != NULL)
    {
        if (item_absolute_index != NONE)
        {
            result = get_purchase_property_flags_const(&controller_reward_state->user_reward_state.rewards_all_time.purchases, item_absolute_index);
        }
        else
        {
            generate_event(_event_error, "player_rewards:persistence: item_absolute_index is NONE in get_purchase_property_flags_for_controller_const.  controller_index %d, item_absolute_index %d.", controller_index, item_absolute_index);
        }
    }
    else
    {
        generate_event(_event_error, "player_rewards:persistence: Cannot get purchase property flags because reward state is not available. controller_index %d, item_absolute_index %d.", controller_index, item_absolute_index);
    }
    return result;
}

void reward_persistence_verify_definition_checksums_are_valid(void)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    if (globals->commendation_definition_checksum == crc_new())
    {
        static long warning_count = 0;
        if (warning_count++ < 1)
        {
            generate_event(_event_error, "player_rewards:persistence: commendation_definition_checksum is uninitialized.");
        }
    }
    if (globals->purchase_definition_checksum == crc_new())
    {
        static long warning_count = 0;
        if (warning_count++ < 1)
        {
            generate_event(_event_error, "player_rewards:persistence: purchase_definition_checksum is uninitialized.");
        }
    }
}

void reward_persistence_set_reward_state_from_LSP(e_controller_index controller_index, s_pending_lsp_authenticated_user_state const * lsp_authenticated_user_state)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    assert_decomp(controller_reward_state, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence.cpp", 2579);
    controller_reward_state->user_reward_state = lsp_authenticated_user_state->user_reward_state;
    controller_reward_state->user_reward_state_source = _persistent_rewards_state_source_LSP;
    controller_reward_state->user_reward_state.flags.set(_player_reward_flag_passed_through_insecure_storage, false);
    controller_reward_state->user_reward_state.flags.set(_player_reward_flag_online_user, true);
    if (lsp_authenticated_user_state->bonus_cookies > 0)
    {
        e_cookie_award_type award_type;
        if (!lsp_authenticated_user_state->bonus_is_generic)
        {
            award_type = _cookie_award_type_new_user_loyalty_bonus;
        }
        else
        {
            award_type = _cookie_award_type_generic_bonus;
        }
        user_interface_notify_cookie_award_granted(controller_index, lsp_authenticated_user_state->bonus_cookies, award_type);
    }
    update_cached_purchasable_items_percentage_owned(controller_index);
}

bool purchasable_item_owned_through_dlc(e_controller_index controller_index, long item_absolute_index)
{
    unsigned long dlc_unlock_flags = 0;
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        dlc_unlock_flags = levels_dlc_get_controller_unlock_flags(controller_index);
    }
    return dlc_unlock_flags != 0 && cookie_purchase_item_unlocked_by_dlc(dlc_unlock_flags, item_absolute_index);
}

bool purchasable_item_owned_through_waypoint(e_controller_index controller_index, long item_absolute_index)
{
    bool result = false;
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        s_waypoint_controller_data controller_data;
        result = waypoint_profile_manager_get_controller_data(controller_index, &controller_data)
            && controller_data.unlock_flags.count_set() != 0
            && cookie_purchase_item_unlocked_by_waypoint(controller_data.unlock_flags.get_unsafe(), item_absolute_index);
    }
    return result;
}

void update_cached_purchasable_items_percentage_owned(e_controller_index controller_index)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_try_and_get(controller_index);
    if (controller_reward_state != NULL)
    {
        controller_reward_state->cached_purchasable_items_percentage_owned = cookie_purchase_calculate_percent_owned(controller_index);
    }
}

void reward_persistence_controller_sanitize_owned_purchases(e_controller_index controller_index)
{
    s_controller_reward_state * controller_reward_state = controller_reward_state_get_if_ready(controller_index);
    if (controller_reward_state != NULL)
    {
        s_persistent_purchase_state * purchase_state = &controller_reward_state->user_reward_state.rewards_all_time.purchases;
        for (long i = 0; i < purchase_state->purchase_array.get_count(); ++i)
        {
            if (purchase_state->purchase_array[i].test(_purchase_owned)
                && !purchase_state->purchase_array[i].test(_purchase_granted)
                && !reward_persistence_cookie_purchasable_item_granted_by_DLC(controller_index, i))
            {
                long item_count = cookie_purchase_get_global_item_count();
                if (i >= 0 && i < item_count)
                {
                    if (cookie_purchase_item_is_purchasable_prerequisites(controller_index, i)
                        && cookie_purchase_item_is_purchasable_lsp(controller_index, i))
                    {
                    }
                    else
                    {
                        purchase_state->purchase_array[i].set(_purchase_owned, false);
                        generate_event(_event_warning, "player_rewards:persistence: removing purchase item %d from controller %d because he does not have the prerequisites or the LSP banned him from it.", i, controller_index);
                    }
                }
                else
                {
                    purchase_state->purchase_array[i].set(_purchase_owned, false);
                    generate_event(_event_warning, "player_rewards:persistence: removing purchase item %d from controller %d because we have no tag defining such a purchase.", i, controller_index);
                }
            }
        }
    }
}

bool c_reward_persistence_controller_monitor::controller_should_be_monitored(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool result = false;
    result = flags.test(_controller_monitor_flag_1_bit) && !flags.test(_controller_monitor_guest_bit);
    return result;
}

void c_reward_persistence_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    s_controller_reward_state * controller_reward_state = &globals->controller_reward_states[controller_index];
    generate_event(_event_message, "player_rewards:persistence: controller %d being tracked", controller_index);
    reward_persistence_lsp_reset_controller_state_for_sign_in_change(controller_index);
    controller_reward_state->controller_signed_in = true;
    controller_reward_state->user_reward_state_source = _persistent_rewards_state_source_none;
}

void c_reward_persistence_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    s_reward_persistence_globals * globals = &g_reward_persistence_globals;
    s_controller_reward_state * controller_reward_state = &globals->controller_reward_states[controller_index];
    generate_event(_event_message, "player_rewards:persistence: controller %d no longer being tracked", controller_index);
    reward_persistence_lsp_reset_controller_state_for_sign_in_change(controller_index);
    zero_and_reconstruct(controller_reward_state);
}
