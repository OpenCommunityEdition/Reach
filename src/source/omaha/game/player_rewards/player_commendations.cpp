#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\player_commendations.cpp"

/* ---------- headers */

#include "omaha\game\player_rewards\player_commendations.h"

#include "blamlib\player_rewards.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\game\player_rewards\player_cookies.h"
#include "omaha\interface\chud\chud_messaging.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\online\online_achievements.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_allow_offline_commendations;

/* ---------- public code */

bool player_rewards_commendation_progress_increment_for_controller(e_controller_index controller_index, long commendation_name)
{
    bool success = false;
    s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
    if (commendation_globals != NULL)
    {
        long commendation_index = commendation_globals_get_commendation_definition_index_by_name(commendation_globals, commendation_name);
        if (commendation_index != NONE)
        {
            success = player_rewards_commendation_progress_increment_local(controller_index, commendation_index);
        }
        else
        {
            generate_event(_event_error, "player_rewards:commendations: failed to resolve commendation id %d to a valid commendation index.", commendation_name);
        }
    }
    return success;
}

bool player_rewards_commendation_progress_increment_local(e_controller_index controller_index, long commendation_absolute_index)
{
    bool success = false;
    if (!player_rewards_reward_state_is_online(controller_index) && !g_allow_offline_commendations)
    {
        generate_event(_event_warning, "player_rewards:commendations: commendation_progress_increment_local tried to grant a commendation (index %d) to an offline rewards controller.  This will be denied by the LSP, so we're not going to increment it locally.", commendation_absolute_index);
    }
    else
    {
        long old_progress = reward_persistence_commendation_get_progress(controller_index, commendation_absolute_index);
        success = reward_persistence_commendation_increment(controller_index, commendation_absolute_index);
        if (success)
        {
            s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
            if (commendation_globals != NULL)
            {
                s_commendation_definition const * commendation = static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&commendation_globals->commendations, commendation_absolute_index, sizeof(s_commendation_definition)));
                if (commendation_definition_get_progress_level(commendation, reward_persistence_commendation_get_progress(controller_index, commendation_absolute_index)) >=
                    commendation_get_cookie_reward_cap_level(commendation_globals, commendation))
                {
                    player_rewards_add_cookies_to_controller(controller_index, commendation->post_cap_reward_value, _cookie_award_client_authoritative_type_commendation);
                }
                else
                {
                    player_rewards_add_cookies_to_controller(controller_index, commendation->reward_value, _cookie_award_client_authoritative_type_commendation);
                }
                {
                    long new_progress = reward_persistence_commendation_get_progress(controller_index, commendation_absolute_index);
                    e_commendation_progression_level old_commendation_progression_level = commendation_definition_get_progress_level(commendation, old_progress);
                    e_commendation_progression_level new_commendation_progression_level = commendation_definition_get_progress_level(commendation, new_progress);
                    assert_tag_debug_untracked_jul_11_2011(126, old_commendation_progression_level<=new_commendation_progression_level);
                    for (e_commendation_progression_level level = static_cast<e_commendation_progression_level>(old_commendation_progression_level + 1); level <= new_commendation_progression_level; ++level)
                    {
                        player_rewards_add_cookies_to_controller(controller_index, commendation->progression_level_reward_values[level], _cookie_award_client_authoritative_type_commendation);
                        chud_messaging_post_commendation_callout(player_mapping_get_player_by_input_controller(controller_index), commendation->name, commendation_globals->callout_display_time, level);
                    }
                    if (new_commendation_progression_level >= _commendation_progression_level_silver)
                    {
                        controller_grant_achievement(controller_index, _achievement_commendation_silver);
                    }
                    assert_tag_debug_untracked_jul_11_2011(150, new_commendation_progression_level==commendation_definition_get_progress_level(commendation, reward_persistence_commendation_get_progress(controller_index, commendation_absolute_index)));
                }
            }
            game_results_local_commendation_increment(controller_index, commendation_absolute_index);
        }
    }
    return success;
}

e_commendation_progression_level & operator++(e_commendation_progression_level & level)
{
    level = static_cast<e_commendation_progression_level>(level + 1);
    return level;
}

e_commendation_progression_level commendation_get_cookie_reward_cap_level(s_commendation_globals_definition const * commendation_globals, s_commendation_definition const * commendation)
{
    e_commendation_progression_level cap_level = commendation_globals->reward_level_cap;
    if (commendation->post_cap_reward_value != 0)
    {
        cap_level = static_cast<e_commendation_progression_level>(commendation->override_reward_level_cap - 1);
    }
    return cap_level;
}

bool player_rewards_commendation_progress_increment_for_player(long player_index, long commendation_name)
{
    bool success = true;
    bool added = false;
    bool is_playback = game_is_playback();
    bool player_is_local = true;
    s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
    if (commendation_globals != NULL)
    {
        long commendation_index = commendation_globals_get_commendation_definition_index_by_name(commendation_globals, commendation_name);
        if (commendation_index != NONE)
        {
            e_controller_index controller_index = player_mapping_get_input_controller(player_index);
            if (controller_index != k_no_controller)
            {
                success = player_rewards_commendation_progress_increment_local(controller_index, commendation_index);
                added = success;
                player_is_local = true;
            }
            else
            {
                player_is_local = false;
            }
            if (success && game_is_authoritative() && game_results_get_game_recording())
            {
                game_results_commendation_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), commendation_index);
                added = true;
            }
        }
        else
        {
            generate_event(_event_error, "player_rewards:commendations: failed to resolve commendation id %d to a valid commendation index.", commendation_name);
        }
    }
    if (!added)
    {
        if (!player_is_local && is_playback)
        {
            // film playback never increments the game results of remote players
        }
        else
        {
            generate_event(_event_warning, "player_rewards:commendations: incrementing of commendation had no effect - didn't successfully grant to a local player or increment game results.");
        }
    }
    return success;
}

long player_rewards_commendation_get_progress(e_controller_index controller_index, long commendation_name)
{
    long progress = 0;
    s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
    if (commendation_globals != NULL)
    {
        long commendation_index = commendation_globals_get_commendation_definition_index_by_name(commendation_globals, commendation_name);
        if (commendation_index != NONE)
        {
            progress = reward_persistence_commendation_get_progress(controller_index, commendation_index);
        }
        else
        {
            generate_event(_event_error, "player_rewards:commendations: failed to resolve commendation id %d to a valid commendation index.", commendation_name);
        }
    }
    return progress;
}

long player_rewards_commendation_get_next_level_goal(e_controller_index controller_index, long commendation_name)
{
    long next_level_goal = 0;
    s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
    if (commendation_globals != NULL)
    {
        long index = commendation_globals_get_commendation_definition_index_by_name(commendation_globals, commendation_name);
        s_commendation_definition const * commendation_definition = static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&commendation_globals->commendations, index, sizeof(s_commendation_definition)));
        assert_tag_debug_untracked_jul_11_2011(299, commendation_definition);
        e_commendation_progression_level next_level = commendation_definition_get_next_progress_level(commendation_definition, reward_persistence_commendation_get_progress(controller_index, index));
        if (next_level != k_commendation_progression_level_none)
        {
            next_level_goal = commendation_definition->progression_level_goals[next_level];
        }
    }
    return next_level_goal;
}

unsigned char player_rewards_commendation_calculate_percent_completed(e_controller_index controller_index)
{
    c_game_tag_defense_push_scope tag_scope(false);
    s_commendation_globals_definition const * globals = commendation_globals_try_and_get();
    long achieved_levels = 0;
    long levels_available = 0;
    if (globals != NULL)
    {
        for (long commendation_index = 0; commendation_index < globals->commendations.count; commendation_index++)
        {
            s_commendation_definition const * commendation_definition = static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&globals->commendations, commendation_index, sizeof(s_commendation_definition)));
            long progress = reward_persistence_commendation_get_progress(controller_index, commendation_index);
            e_commendation_progression_level level = commendation_definition_get_progress_level(commendation_definition, progress);
            if (level != NONE)
            {
                achieved_levels += PIN(level, 0, _commendation_progression_level_onyx);
            }
            levels_available += _commendation_progression_level_onyx;
        }
    }
    unsigned char percent_completed = 0;
    if (levels_available > 0)
    {
        percent_completed = static_cast<unsigned char>(PIN(achieved_levels * 100 / levels_available, 0, 100));
    }
    return percent_completed;
}

void player_rewards_commendation_progress_increment_hs(e_controller_index controller_index, long commendation_name)
{
    player_rewards_commendation_progress_increment_for_controller(controller_index, commendation_name);
}

bool player_rewards_commendation_set_progress_for_controller_hs(e_controller_index controller_index, long commendation_name, long progress)
{
    bool success = false;
    s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
    if (commendation_globals != NULL)
    {
        long commendation_index = commendation_globals_get_commendation_definition_index_by_name(commendation_globals, commendation_name);
        if (commendation_index != NONE)
        {
            reward_persistence_commendation_set_progress(controller_index, commendation_index, progress);
        }
        else
        {
            generate_event(_event_error, "player_rewards:commendations: failed to resolve commendation id %d to a valid commendation index.", commendation_name);
        }
    }
    return success;
}
