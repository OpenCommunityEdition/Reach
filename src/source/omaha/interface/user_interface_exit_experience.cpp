/* ---------- headers */

#include "omaha\interface\user_interface_exit_experience.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\interface\gui_location_manager.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\main\levels.h"
#include "omaha\networking\online\online_achievements.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_exit_experience.cpp"

/* ---------- prototypes */

void exit_experience_state_clear(void);
void exit_experience_state_init(void);
bool exit_experience_state_finalize(void);
void exit_experience_state_award_achievements(void);

/* ---------- globals */

s_user_interface_exit_experience_globals g_user_interface_exit_experience_globals;

/* ---------- public code */

void user_interface_exit_experience_initialize(void)
{
    g_user_interface_exit_experience_globals.initialized = false;
    g_user_interface_exit_experience_globals.valid = false;
}

void user_interface_exit_experience_dispose(void)
{
}

void user_interface_exit_experience_initialize_for_new_map(void)
{
    if (!game_is_ui_shell())
    {
        exit_experience_state_clear();
        if (!game_is_playback())
        {
            exit_experience_state_init();
        }
    }
    else
    {
        exit_experience_state_finalize();
    }
}

void user_interface_exit_experience_dispose_from_old_map(void)
{
}

void user_interface_exit_experience_update(void)
{
}

void user_interface_exit_experience_notify_challenge_completed(
    e_controller_index controller_index,
    long category_index,
    long challenge_index,
    long cookie_reward)
{
    s_game_options const * options = game_options_get();
    if (options != NULL && g_user_interface_exit_experience_globals.initialized)
    {
        c_controller_interface const * controller = controller_get(controller_index);
        if (controller->is_signed_in_to_machine() && !controller->is_guest())
        {
            for (long player_index = 0; player_index < static_cast<unsigned long>(k_maximum_players); ++player_index)
            {
                if (options->players[player_index].valid &&
                    options->players[player_index].configuration.client.player_xuid == controller->get_player_xuid())
                {
                    s_exit_experience_challenge * challenge = NULL;
                    if (g_user_interface_exit_experience_globals.challenge_count < (sizeof(g_user_interface_exit_experience_globals.challenges) / sizeof(s_exit_experience_challenge)))
                    {
                        challenge = &g_user_interface_exit_experience_globals.challenges[g_user_interface_exit_experience_globals.challenge_count];
                        ++g_user_interface_exit_experience_globals.challenge_count;
                    }
                    else
                    {
                        long minimum_reward = LONG_MAX;
                        challenge = g_user_interface_exit_experience_globals.challenges;
                        for (challenge_index = 0; challenge_index < g_user_interface_exit_experience_globals.challenge_count; ++challenge_index)
                        {
                            if (minimum_reward > g_user_interface_exit_experience_globals.challenges[challenge_index].cookie_reward)
                            {
                                minimum_reward = g_user_interface_exit_experience_globals.challenges[challenge_index].cookie_reward;
                                challenge = &g_user_interface_exit_experience_globals.challenges[challenge_index];
                            }
                        }
                    }
                    challenge->category_index = category_index;
                    challenge->challenge_index = challenge_index;
                    challenge->cookie_reward = cookie_reward;
                    break;
                }
            }
        }
    }
}

void user_interface_exit_experience_notify_auto_display(void)
{
    g_user_interface_exit_experience_globals.result.auto_display = true;
}

void user_interface_exit_experience_notify_achievement_achieved(e_controller_index controller_index)
{
    s_game_options const * options = game_options_get();
    if (options != NULL && g_user_interface_exit_experience_globals.initialized)
    {
        c_controller_interface const * controller = controller_get(controller_index);
        if (controller->is_signed_in_to_machine() && !controller->is_guest())
        {
            for (long player_index = 0; player_index < static_cast<unsigned long>(k_maximum_players); ++player_index)
            {
                if (options->players[player_index].valid &&
                    options->players[player_index].configuration.client.player_xuid == controller->get_player_xuid())
                {
                    ++g_user_interface_exit_experience_globals.achievement_count;
                    break;
                }
            }
        }
    }
}

s_exit_experience_result const * user_interface_exit_experience_state_get(void)
{
    s_exit_experience_result const * result = NULL;
    if (g_user_interface_exit_experience_globals.valid)
    {
        result = &g_user_interface_exit_experience_globals.result;
    }
    return result;
}

/* ---------- private code */

int exit_experience_commendation_sort_proc(void const * a, void const * b)
{
    int result = 0;
    assert_tag_debug_untracked_jul_11_2011(210, a != NULL && b != NULL);

    s_exit_experience_commendation_delta const * other = static_cast<s_exit_experience_commendation_delta const *>(a);
    s_exit_experience_commendation_delta const * current = static_cast<s_exit_experience_commendation_delta const *>(b);
    if (other->progress > current->progress)
    {
        result = -1;
    }
    else if (other->progress < current->progress)
    {
        result = 1;
    }
    return result;
}

int exit_experience_challenge_sort_proc(void const * a, void const * b)
{
    int result = 0;
    assert_tag_debug_untracked_jul_11_2011(233, a != NULL && b != NULL);

    s_exit_experience_challenge const * other = static_cast<s_exit_experience_challenge const *>(a);
    s_exit_experience_challenge const * current = static_cast<s_exit_experience_challenge const *>(b);
    if (other->cookie_reward > current->cookie_reward)
    {
        result = -1;
    }
    else if (other->cookie_reward < current->cookie_reward)
    {
        result = 1;
    }
    return result;
}

void exit_experience_state_clear(void)
{
    g_user_interface_exit_experience_globals.initialized = false;
    g_user_interface_exit_experience_globals.valid = false;
}

void exit_experience_state_init(void)
{
    s_game_options const * options = game_options_get();
    exit_experience_state_clear();
    if (options != NULL && options->machine_options.local_machine_exists)
    {
        long controller_count = 0;
        e_controller_index signed_in_controller = k_no_controller;
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            c_controller_interface const * controller = controller_get(controller_index);
            if (controller->is_signed_in_to_machine())
            {
                ++controller_count;
                signed_in_controller = controller_index;
            }
        }

        if (controller_count == 1)
        {
            c_controller_interface const * controller = controller_get(signed_in_controller);
            if (!controller->is_guest())
            {
                s_game_options const * game_options = game_options_get();
                for (long player_index = 0; player_index < static_cast<unsigned long>(k_maximum_players); ++player_index)
                {
                    if (game_options->players[player_index].valid &&
                        game_options->players[player_index].configuration.client.player_xuid == controller->get_player_xuid())
                    {
                        reward_persistence_extract_current_reward_state(signed_in_controller, &g_user_interface_exit_experience_globals.initial_reward_state);
                        g_user_interface_exit_experience_globals.player_xuid = controller->get_player_xuid();
                        g_user_interface_exit_experience_globals.challenge_count = 0;
                        g_user_interface_exit_experience_globals.achievement_count = 0;
                        g_user_interface_exit_experience_globals.map_previously_completed = false;
                        if (game_options != NULL && game_options->game_mode == _game_mode_campaign)
                        {
                            c_player_profile_interface const * profile = NULL;
                            profile = controller->get_player_profile_interface();
                            long level_index = levels_get_campaign_level_index(_campaign_id_default, game_options->map_id);
                            if (profile->get_map_completed_at_difficulty_level(static_cast<e_campaign_game_mode>(0), level_index, game_options->campaign_difficulty))
                            {
                                g_user_interface_exit_experience_globals.map_previously_completed = true;
                            }
                        }
                        g_user_interface_exit_experience_globals.initialized = true;
                        break;
                    }
                }
            }
        }
    }
}

bool exit_experience_state_finalize(void)
{
    bool result = false;
    if (g_user_interface_exit_experience_globals.initialized)
    {
        c_game_results const * game_results = user_interface_networking_get_final_game_results();
        if (game_results == NULL)
        {
            generate_event(_event_warning, "networking:exit_experience: in exit_experience_state_finalize(), but we don't have a game results to work on");
        }
        else
        {
            e_controller_index signed_in_controller = k_no_controller;
            long player_index = NONE;
            for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
            {
                c_controller_interface const * controller = controller_get(controller_index);
                if (controller->is_signed_in_to_machine() && !controller->is_guest() &&
                    controller->get_player_xuid() == g_user_interface_exit_experience_globals.player_xuid)
                {
                    signed_in_controller = controller_index;
                    break;
                }
            }

            if (signed_in_controller != k_no_controller)
            {
                long player_count = 0;
                for (long index = 0; index < static_cast<unsigned long>(k_maximum_players); ++index)
                {
                    if (game_results->players[index].exists)
                    {
                        ++player_count;
                        if (game_results->players[index].xuid == g_user_interface_exit_experience_globals.player_xuid)
                        {
                            player_index = index;
                        }
                    }
                }

                if (player_index != NONE)
                {
                    c_controller_interface const * controller = controller_get(signed_in_controller);
                    c_player_profile_interface const * profile = NULL;
                    profile = controller->get_player_profile_interface();
                    if (profile != NULL)
                    {
                        s_persistent_reward_state current_reward_state;
                        reward_persistence_extract_current_reward_state(signed_in_controller, &current_reward_state);

                        // Fill in the result before making it visible to the UI.
                        {
                            {
                                s_game_results_player_statistics const * statistics = &game_results->player_statistics[player_index];

                                g_user_interface_exit_experience_globals.result.game_complete_cookies = statistics->statistics[27].value;
                                g_user_interface_exit_experience_globals.result.time_spent_cookies = statistics->statistics[28].value;
                                g_user_interface_exit_experience_globals.result.winning_cookies = statistics->statistics[29].value;
                                g_user_interface_exit_experience_globals.result.commendation_cookies = statistics->statistics[23].value;
                                g_user_interface_exit_experience_globals.result.challenge_cookies = statistics->statistics[24].value;
                                g_user_interface_exit_experience_globals.result.achievement_cookies = statistics->statistics[25].value;
                                g_user_interface_exit_experience_globals.result.hopper_cookies = statistics->statistics[30].value;
                                long jackpot_cookies = 0;
                                jackpot_cookies += statistics->statistics[31].value;
                                jackpot_cookies += statistics->statistics[32].value;
                                g_user_interface_exit_experience_globals.result.jackpot_cookies = jackpot_cookies;
                                g_user_interface_exit_experience_globals.result.invasion_cookies = statistics->statistics[19].value;
                                g_user_interface_exit_experience_globals.result.heat_cookies = statistics->statistics[21].value;
                            }

                            {
                                s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
                                if (commendation_globals != NULL)
                                {
                                    s_commendation_definition const * definition;
                                    s_exit_experience_commendation_delta deltas[k_maximum_persistent_commendations] = { 0 };
                                    s_persistent_commendation_state * initial = &g_user_interface_exit_experience_globals.initial_reward_state.commendations;
                                    s_persistent_commendation_state * current = &current_reward_state.commendations;
                                    for (long index = 0; index < static_cast<unsigned long>(k_maximum_persistent_commendations); ++index)
                                    {
                                        deltas[index].progress = current->commendation_array[index].progress - initial->commendation_array[index].progress;
                                        deltas[index].commendation_index = index;
                                    }

                                    qsort(deltas, k_maximum_persistent_commendations, sizeof(deltas[0]), exit_experience_commendation_sort_proc);
                                    g_user_interface_exit_experience_globals.result.commendation_count = 0;
                                    for (long index = 0;
                                         index < static_cast<unsigned long>(k_maximum_persistent_commendations) &&
                                             g_user_interface_exit_experience_globals.result.commendation_count < sizeof(g_user_interface_exit_experience_globals.result.commendations) / sizeof(g_user_interface_exit_experience_globals.result.commendations[0]) &&
                                             deltas[index].progress > 0;
                                         ++index)
                                    {
                                        if (deltas[index].commendation_index >= 0 && deltas[index].commendation_index < commendation_globals->commendations.count)
                                        {
                                            long commendation_index = deltas[index].commendation_index;
                                            definition = static_cast<s_commendation_definition const *>(
                                                tag_block_get_element_with_size(&commendation_globals->commendations, commendation_index, sizeof(s_commendation_definition)));
                                            g_user_interface_exit_experience_globals.result.commendations[index].name = definition->name;
                                            g_user_interface_exit_experience_globals.result.commendations[index].previous_progress = initial->commendation_array[commendation_index].progress;
                                            g_user_interface_exit_experience_globals.result.commendations[index].current_progress = current->commendation_array[commendation_index].progress;
                                            ++g_user_interface_exit_experience_globals.result.commendation_count;
                                        }
                                    }
                                }
                            }

                            qsort(g_user_interface_exit_experience_globals.challenges, g_user_interface_exit_experience_globals.challenge_count, sizeof(g_user_interface_exit_experience_globals.challenges[0]), exit_experience_challenge_sort_proc);
                            g_user_interface_exit_experience_globals.result.challenge_count = int_min<long>(g_user_interface_exit_experience_globals.challenge_count, 10);
                            for (long index = 0; index < g_user_interface_exit_experience_globals.result.challenge_count; ++index)
                            {
                                g_user_interface_exit_experience_globals.result.challenges[index].category_index = g_user_interface_exit_experience_globals.challenges[index].category_index;
                                g_user_interface_exit_experience_globals.result.challenges[index].challenge_index = g_user_interface_exit_experience_globals.challenges[index].challenge_index;
                                g_user_interface_exit_experience_globals.result.challenges[index].cookie_reward = g_user_interface_exit_experience_globals.challenges[index].cookie_reward;
                            }
                            g_user_interface_exit_experience_globals.result.achievement_count = g_user_interface_exit_experience_globals.achievement_count;
                            g_user_interface_exit_experience_globals.result.previous_cookies = g_user_interface_exit_experience_globals.initial_reward_state.cookies.cookie_count - profile->get_pending_bonus_value();
                            g_user_interface_exit_experience_globals.result.current_cookies = current_reward_state.cookies.cookie_count - profile->get_pending_bonus_value();
                            g_user_interface_exit_experience_globals.result.spent_cookies = player_rewards_get_spent_cookies(signed_in_controller);
                            g_user_interface_exit_experience_globals.result.is_matchmade_game = game_results->is_matchmade_game;
                            memcpy(&g_user_interface_exit_experience_globals.result.configuration, game_results->players[player_index].configuration_data, sizeof(g_user_interface_exit_experience_globals.result.configuration));
                            e_multiplayer_team team = g_user_interface_exit_experience_globals.result.configuration.host.team_index;
                            c_enum_no_init<e_player_model_choice, char, 0, k_player_model_choice_count> model_choice = g_user_interface_exit_experience_globals.result.configuration.client.appearance.player_model_choice;
                            c_game_variant const * game_variant = game_results != NULL ? reinterpret_cast<c_game_variant const *>(game_results->game_variant_data) : NULL;
                            e_multiplayer_team display_team = _multiplayer_team_none;
                            e_multiplayer_team visible_team;
                            game_results_get_visible_model_and_team(game_results, team, model_choice, &visible_team, &g_user_interface_exit_experience_globals.result.configuration.client.appearance.player_model_choice);
                            if (game_results->game_description.game_mode == _game_mode_multiplayer)
                            {
                                display_team = visible_team;
                            }
                            game_engine_variant_get_player_and_team_colors(game_variant,
                                g_user_interface_exit_experience_globals.result.configuration.client.appearance.player_model_choice, display_team, false,
                                g_user_interface_exit_experience_globals.result.configuration.client.appearance.change_color_index, g_user_interface_exit_experience_globals.result.colors);

                            {
                                s_game_results_game_description const * description = &game_results->game_description;
                                g_user_interface_exit_experience_globals.result.show_postgame_stats = true;
                                g_user_interface_exit_experience_globals.result.auto_display = false;
                                if (description != NULL && description->game_mode == _game_mode_campaign)
                                {
                                    unsigned char cooperative = player_count > 1 ? 1 : 0;
                                    if (!cooperative && !g_user_interface_exit_experience_globals.map_previously_completed && description->active_skulls.is_clear() && !description->metagame_enabled)
                                    {
                                        g_user_interface_exit_experience_globals.result.show_postgame_stats = false;
                                    }
                                }
                            }
                        }

                        g_user_interface_exit_experience_globals.valid = true;
                        result = true;
                    }
                }
            }
        }
    }

    if (result)
    {
        location_manager_get()->set_show_postgame_stats_upon_lobby_entrance(g_user_interface_exit_experience_globals.result.show_postgame_stats);
    }
    exit_experience_state_award_achievements();
    return result;
}

void c_gui_location_manager::set_show_postgame_stats_upon_lobby_entrance(bool show)
{
    m_show_postgame_stats_upon_lobby_entrance = show;
}

void exit_experience_state_award_achievements(void)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        c_controller_interface const * controller = controller_get(controller_index);
        if (controller->is_signed_in_to_machine() && !controller->is_guest())
        {
            c_enum<e_player_grade, char, k_player_grade_none, 21> grade = player_rewards_get_controller_grade(controller_index);
            if (grade >= 1)
            {
                controller_grant_achievement(controller_index, static_cast<e_achievement>(32));
            }
            if (grade >= 4)
            {
                controller_grant_achievement(controller_index, static_cast<e_achievement>(33));
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
