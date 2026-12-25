#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\player_cookies.cpp"

/* ---------- headers */

#include "omaha\game\player_rewards\player_cookies.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\game\player_rewards\player_cookie_purchase_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long player_rewards_reconcile_cookies_from_game_results(e_controller_index controller_index, long cookies_already_awarded, long cookies_in_game_results, e_cookie_award_host_authoritative_type award_type)
{
    bool bypass_daily_caps = false;
    long cookies_to_award = FLOOR(cookies_in_game_results - cookies_already_awarded, 0);
    long cookies_added = 0;
    if (cookies_to_award > 0)
    {
        cookies_added = player_rewards_add_cookies_direct(controller_index, cookies_to_award, bypass_daily_caps);
    }
    return cookies_added;
}

long player_rewards_add_cookies_direct(e_controller_index controller_index, long cookie_count, bool bypass_daily_caps)
{
    long cookies_awarded = 0;
    e_player_grade old_player_grade = player_rewards_get_controller_grade(controller_index);
    e_player_sub_grade old_player_sub_grade = player_rewards_get_controller_sub_grade(controller_index);
    assert_tag_debug_untracked_jul_11_2011(46, VALID_CONTROLLER(controller_index));
    cookies_awarded = reward_persistence_add_cookies(controller_index, cookie_count, bypass_daily_caps);
    e_player_grade new_player_grade = player_rewards_get_controller_grade(controller_index);
    e_player_sub_grade new_player_sub_grade = player_rewards_get_controller_sub_grade(controller_index);
    if (player_rewards_grade_and_subgrade_available(controller_index))
    {
        if (new_player_grade > old_player_grade)
        {
            player_rewards_notify_grade_advancement(controller_index, old_player_grade, new_player_grade);
        }
        else if (new_player_grade == old_player_grade && new_player_sub_grade > old_player_sub_grade)
        {
            player_rewards_notify_sub_grade_advancement(controller_index, old_player_sub_grade, new_player_sub_grade);
        }
    }
    return cookies_awarded;
}

bool player_rewards_add_cookies_to_controller_hs(e_controller_index controller_index, long cookie_count)
{
    return player_rewards_add_cookies_to_controller(controller_index, cookie_count, _cookie_award_client_authoritative_type_console_scripting);
}

bool player_rewards_add_cookies_to_controller(e_controller_index controller_index, long cookie_count, e_cookie_award_client_authoritative_type award_type)
{
    bool success = false;
    if (VALID_CONTROLLER(controller_index))
    {
        success = player_rewards_add_cookies_local(controller_index, cookie_count, award_type);
    }
    else
    {
        generate_event(_event_error, "player_rewards:cookies: controller_index passed to player_rewards_add_cookies_local is invalid.");
    }
    return success;
}

bool player_rewards_add_cookies_local(e_controller_index controller_index, long cookie_count, e_cookie_award_client_authoritative_type award_type)
{
    bool bypass_daily_caps = award_type == _cookie_award_client_authoritative_type_lsp_jackpot;
    long cookies_added = player_rewards_add_cookies_direct(controller_index, cookie_count, bypass_daily_caps);
    game_results_local_cookies_add(controller_index, cookies_added, award_type);
    long player_index = player_mapping_get_player_by_input_controller(controller_index);
    if (player_index != NONE)
    {
        chud_awarded_cookies(player_index, cookies_added);
    }
    return cookies_added > 0;
}

bool player_rewards_add_cookies_to_player_hs(long player_index, long cookie_count)
{
    return player_rewards_add_cookies_to_player(player_index, cookie_count, _cookie_award_host_authoritative_type_mission_scripting);
}

bool player_rewards_add_cookies_to_player(long player_index, long cookie_count, e_cookie_award_host_authoritative_type award_type)
{
    bool success = true;
    bool added = false;
    bool is_playback = game_is_playback();
    if (game_is_authoritative() && game_results_get_game_recording())
    {
        game_results_cookies_add(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), cookie_count, award_type);
        added = true;
    }
    if (!added)
    {
        if (is_playback)
        {
            // film playback never increments the game results
        }
        else
        {
            generate_event(_event_warning, "player_rewards:cookies: addition of cookies had no effect - didn't successfully grant to a local player or increment game results.");
        }
    }
    return success;
}

long player_rewards_get_cookie_total(e_controller_index controller_index)
{
    long cookie_total = 0;
    if (VALID_CONTROLLER(controller_index))
    {
        cookie_total = reward_persistence_get_cookie_total(controller_index);
    }
    else
    {
        static unsigned long x_last_log_time = 0;
        if (system_milliseconds() > x_last_log_time + 1000)
        {
            generate_event(_event_error, "player_rewards:cookies: player_rewards_get_cookie_total called with invalid controller index, returning 0.");
            x_last_log_time = system_milliseconds();
        }
    }
    return cookie_total;
}

long player_rewards_get_spent_cookies(e_controller_index controller_index)
{
    long spent_cookies = 0;
    if (VALID_CONTROLLER(controller_index))
    {
        long item_count = cookie_purchase_get_global_item_count();
        for (long item_absolute_index = 0; item_absolute_index < item_count; item_absolute_index++)
        {
            if (reward_persistence_cookie_purchasable_item_owned(controller_index, item_absolute_index) &&
                !reward_persistence_cookie_purchasable_item_granted_by_LSP_or_DLC(controller_index, item_absolute_index))
            {
                s_cookie_purchase_definition const * definition = cookie_purchase_global_item_get_definition(item_absolute_index);
                spent_cookies += definition->cookie_cost;
            }
        }
    }
    else
    {
        static unsigned long x_last_log_time = 0;
        if (system_milliseconds() > x_last_log_time + 1000)
        {
            generate_event(_event_error, "player_rewards:cookies: player_rewards_get_spent_cookies called with invalid controller index, returning 0.");
            x_last_log_time = system_milliseconds();
        }
    }
    return spent_cookies;
}

long player_rewards_get_available_cookies(e_controller_index controller_index)
{
    long cookie_total = player_rewards_get_cookie_total(controller_index);
    long cookies_spent = player_rewards_get_spent_cookies(controller_index);
    return cookie_total - cookies_spent;
}

void player_rewards_notify_grade_advancement(e_controller_index controller_index, e_player_grade old_grade, e_player_grade new_grade)
{
    c_controller_interface * controller = controller_get(controller_index);
    c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
    assert_tag_debug_untracked_jul_11_2011(249, new_grade > old_grade);
    if (player_profile != NULL)
    {
        player_profile->set_recently_advanced_grades(true);
    }
}

void player_rewards_notify_sub_grade_advancement(e_controller_index controller_index, e_player_sub_grade old_sub_grade, e_player_sub_grade new_sub_grade)
{
    c_controller_interface * controller = controller_get(controller_index);
    c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
    assert_tag_debug_untracked_jul_11_2011(267, new_sub_grade > old_sub_grade);
    if (player_profile != NULL)
    {
        player_profile->set_recently_advanced_sub_grades(true);
    }
}
