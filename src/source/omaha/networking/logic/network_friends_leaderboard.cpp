#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_friends_leaderboard.cpp"

/* ---------- headers */

#include "omaha\networking\logic\network_friends_leaderboard.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\logic\network_friends.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\online\online_constants_xenon.h"
#include "omaha\networking\online\online_friend_xenon.h"
#include "omaha\networking\online\online_statistics_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

// first high score column of each hopper leaderboard, indexed by xlast index
static long const k_hopper_high_score_base_column_ids[k_xlast_max_count] =
{
    12, 46, 80, 114, 148, 182, 216, 250,
    284, 318, 352, 386, 420, 454, 488, 522,
    556, 590, 624, 658, 692, 726, 760, 794,
    828, 862, 896, 930, 964, 998, 1032, 1066
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_network_friends_leaderboard_test_enabled = false;

static s_network_friends_leaderboard_globals network_friends_leaderboard_globals;

/* ---------- public code */

bool network_friends_leaderboard_initialize(void)
{
    controller_change_notification_register(&network_friends_leaderboard_globals.controller_monitor);
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        network_friends_leaderboard_initialize_controller(controller_index);
    }
    return true;
}

void network_friends_leaderboard_dispose(void)
{
}

void network_friends_leaderboard_update(void)
{
    network_friends_leaderboard_update_query();
}

bool network_friends_leaderboard_ui_enabled(void)
{
    bool enabled = false;
    if (game_options_valid())
    {
        s_game_options const * options = game_options_get();
        enabled = options->matchmaking_enabled && options->matchmaking_options.flags.test(_game_matchmaking_options_flag_3);
    }
    enabled |= g_network_friends_leaderboard_test_enabled;
    return enabled;
}

bool network_friends_leaderboard_get_ui_friend_score(unsigned __int64 xuid, long score, s_network_friends_leaderboard_friend_score * out_friend_score)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(183, out_friend_score);
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        if (network_friends_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            unsigned __int64 controller_xuid = network_friends_leaderboard_globals.controller_monitor.controller_get_xuid(controller_index);
            if (controller_xuid == xuid)
            {
                s_network_friends_leaderboard_controller * controller = &network_friends_leaderboard_globals.controllers[controller_index];
                if (controller->flags.test(_network_friends_leaderboard_controller_scores_ready))
                {
                    long next_greater_friend_index = NONE;
                    long next_greater_score = 0;
                    long next_lesser_friend_index = NONE;
                    long next_lesser_score = 0;
                    bool found = false;
                    s_network_friends_leaderboard_friend_score result_friend_score;
                    memset(&result_friend_score, 0, sizeof(result_friend_score));
                    for (long friend_index = 0; friend_index < controller->friend_count; friend_index++)
                    {
                        s_network_friends_leaderboard_friend_score const * friend_score = &controller->friend_scores[friend_index];
                        if (friend_score->high_score > score)
                        {
                            if (next_greater_friend_index == NONE || friend_score->high_score < next_greater_score)
                            {
                                next_greater_friend_index = friend_index;
                                next_greater_score = friend_score->high_score;
                            }
                        }
                        if (friend_score->high_score < score)
                        {
                            if (next_lesser_friend_index == NONE || friend_score->high_score > next_lesser_score)
                            {
                                next_lesser_friend_index = friend_index;
                                next_lesser_score = friend_score->high_score;
                            }
                        }
                    }
                    if (next_greater_friend_index != NONE)
                    {
                        result_friend_score = controller->friend_scores[next_greater_friend_index];
                        found = true;
                    }
                    else if (next_lesser_friend_index != NONE)
                    {
                        result_friend_score = controller->friend_scores[next_lesser_friend_index];
                        found = true;
                    }
                    if (found && result_friend_score.high_score > 0)
                    {
                        *out_friend_score = result_friend_score;
                        success = true;
                    }
                }
                break;
            }
        }
    }
    if (!success && g_network_friends_leaderboard_test_enabled)
    {
        csstrnzcpy(out_friend_score->gamertag, "TheBestTheyHad", sizeof(out_friend_score->gamertag));
        out_friend_score->high_score = 1000000;
        success = true;
    }
    return success;
}

void network_friends_leaderboard_query(long xlast_index, long column_index)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        if (network_friends_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            network_friends_leaderboard_initiate_controller_query(controller_index, xlast_index, column_index);
        }
    }
}

/* ---------- private code */

void network_friends_leaderboard_initialize_controller(e_controller_index controller_index)
{
    s_network_friends_leaderboard_controller * controller = &network_friends_leaderboard_globals.controllers[controller_index];
    memset(controller, 0, sizeof(*controller));
    controller->column_index = NONE;
    controller->xlast_index = NONE;
    controller->leaderboard_id = k_online_leaderboard_id_none;
    controller->column_id = NONE;
}

void network_friends_leaderboard_initiate_controller_query(e_controller_index controller_index, long xlast_index, long column_index)
{
    s_network_friends_leaderboard_controller * controller = &network_friends_leaderboard_globals.controllers[controller_index];
    assert_tag_debug_untracked_jul_11_2011(313, VALID_INDEX(xlast_index, k_xlast_max_count));
    assert_tag_debug_untracked_jul_11_2011(314, VALID_INDEX(column_index, k_leaderboard_high_score_column_count));
    if (controller->flags.test(_network_friends_leaderboard_controller_query_in_progress))
    {
        generate_event(_event_message, "networking:friends_leaderboard: controller %d already has query in progress, can't initiate", controller_index);
    }
    else
    {
        network_friends_leaderboard_initialize_controller(controller_index);
        unsigned __int64 controller_xuid = network_friends_leaderboard_globals.controller_monitor.controller_get_xuid(controller_index);
        s_static_array<unsigned __int64, k_online_stat_query_player_count> xuids;
        long xuid_count = 0;
        s_online_stat_query leaderboard_query;
        memset(&leaderboard_query, 0, sizeof(leaderboard_query));
        leaderboard_query.leaderboard_id = online_constant_get_hopper_leaderboard_id_by_xlast_index(xlast_index);
        leaderboard_query.column_count = 1;
        leaderboard_query.column_ids[0] = k_hopper_high_score_base_column_ids[xlast_index] + column_index;
        xuids[xuid_count] = controller_xuid;
        xuid_count++;
        long number_of_friends = 0;
        if (network_friends_get_friend_count(controller_xuid, &number_of_friends))
        {
            for (long friend_index = 0; friend_index < number_of_friends; friend_index++)
            {
                s_online_friend online_friend;
                if (network_friends_get_friend(controller_xuid, friend_index, &online_friend))
                {
                    xuids[xuid_count] = online_friend.xuid;
                    xuid_count++;
                }
            }
        }
        generate_event(_event_message, "networking:friends_leaderboard: controller %d initiate friend stat query [%d xuids xlast %d column %d actual_column %d]",
            controller_index, xuid_count, xlast_index, column_index, leaderboard_query.column_ids[0]);
        if (online_stats_query_initiate(controller_index, xuid_count, xuids.get_elements(), 1, &leaderboard_query))
        {
            controller->xlast_index = xlast_index;
            controller->column_index = column_index;
            controller->leaderboard_id = leaderboard_query.leaderboard_id;
            controller->column_id = leaderboard_query.column_ids[0];
            controller->flags.set(_network_friends_leaderboard_controller_query_in_progress, true);
        }
        else
        {
            generate_event(_event_warning, "networking:friends_leaderboard: controller %d failed to initiate stat query", controller_index);
        }
    }
}

void network_friends_leaderboard_update_query(void)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        if (network_friends_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            s_network_friends_leaderboard_controller * controller = &network_friends_leaderboard_globals.controllers[controller_index];
            if (controller->flags.test(_network_friends_leaderboard_controller_query_in_progress))
            {
                network_friends_leaderboard_update_controller_query(controller_index);
            }
        }
    }
}

void network_friends_leaderboard_update_controller_query(e_controller_index controller_index)
{
    s_network_friends_leaderboard_controller * controller = &network_friends_leaderboard_globals.controllers[controller_index];
    if (controller->flags.test(_network_friends_leaderboard_controller_query_in_progress))
    {
        e_online_stats_query_status status = online_stats_query_get_status(controller_index);
        bool query_complete = true;
        if (status == _online_stats_query_in_progress)
        {
            query_complete = false;
        }
        else if (status == _online_stats_query_complete)
        {
            s_online_stat_query_result query_result;
            if (online_stats_query_get_results(controller_index, &query_result))
            {
                if (query_result.leaderboard_count != 1)
                {
                    generate_event(_event_warning, "networking:friends_leaderboard: controller %d had unexpected leaderboard count %d",
                        controller_index, query_result.leaderboard_count);
                }
                else
                {
                    s_online_stat_query_leaderboard_result const * leaderboard_result = &query_result.leaderboard_results[0];
                    if (leaderboard_result->leaderboard_id != controller->leaderboard_id)
                    {
                        generate_event(_event_warning, "networking:friends_leaderboard: controller %d had unexpected leaderboard id [%d/%d]",
                            controller_index, leaderboard_result->leaderboard_id, controller->leaderboard_id);
                    }
                    else
                    {
                        unsigned __int64 controller_xuid = network_friends_leaderboard_globals.controller_monitor.controller_get_xuid(controller_index);
                        for (long player_index = 0; player_index < leaderboard_result->player_count; player_index++)
                        {
                            s_online_player_stat_collection const * player_stats = &leaderboard_result->player_stats[player_index];
                            if (player_stats->stat_count != 1)
                            {
                                generate_event(_event_warning, "networking:friends_leaderboard: controller %d had unexpected returned stat count %d",
                                    controller_index, player_stats->stat_count);
                            }
                            else
                            {
                                s_online_stat const * stat = &player_stats->stats[0];
                                if (stat->column_id != controller->column_id)
                                {
                                    generate_event(_event_warning, "networking:friends_leaderboard: controller %d had unexpected controller stat %d/%d",
                                        controller_index, stat->column_id, controller->column_id);
                                }
                                else
                                {
                                    long high_score = stat->data.data_as_long;
                                    if (player_stats->xuid == controller_xuid)
                                    {
                                        generate_event(_event_message, "networking:friends_leaderboard: controller %d found high score [%d]",
                                            controller_index, high_score);
                                        controller->high_score = high_score;
                                    }
                                    else if (controller->friend_count < NUMBEROF(controller->friend_scores.m_elements))
                                    {
                                        s_network_friends_leaderboard_friend_score * friend_score = &controller->friend_scores[controller->friend_count];
                                        friend_score->high_score = high_score;
                                        csstrnzcpy(friend_score->gamertag, player_stats->gamertag, sizeof(friend_score->gamertag));
                                        generate_event(_event_message, "networking:friends_leaderboard: controller %d found high score for friend %s [%d]",
                                            controller_index, friend_score->gamertag, friend_score->high_score);
                                        controller->friend_count++;
                                    }
                                }
                            }
                        }
                        generate_event(_event_message, "networking:friends_leaderboard: controller %d friends high scores ready [%d friends]",
                            controller_index, controller->friend_count);
                        controller->flags.set(_network_friends_leaderboard_controller_scores_ready, true);
                    }
                }
            }
            else
            {
                generate_event(_event_warning, "networking:friends_leaderboard: controller %d failed to get query results", controller_index);
            }
        }
        else
        {
            generate_event(_event_warning, "networking:friends_leaderboard: controller %d query failed [%d]", controller_index, status);
        }
        if (query_complete)
        {
            controller->flags.set(_network_friends_leaderboard_controller_query_in_progress, false);
        }
    }
}

bool c_network_friends_leaderboard_controller_monitor::controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool should_be_monitored = false;
    should_be_monitored = flags.test(_controller_monitor_signed_in_to_live_bit) && !flags.test(_controller_monitor_guest_bit);
    return should_be_monitored;
}

void c_network_friends_leaderboard_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:friends_leaderboard: controller %d being tracked for friends leaderboards", controller_index);
    network_friends_leaderboard_initialize_controller(controller_index);
}

void c_network_friends_leaderboard_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:friends_leaderboard: controller %d being tracked for friends leaderboards", controller_index);
    network_friends_leaderboard_initialize_controller(controller_index);
}
