#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\game_completion_rewards.cpp"

/* ---------- headers */

#include "omaha\game\player_rewards\game_completion_rewards.h"

#include "blamlib\player_grades.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_options.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool game_completion_rewards_get_cookie_award(e_controller_index controller_index, s_game_completion_results const * results, s_game_completion_overrides const * overrides, s_game_completion_cookie_result * cookie_result_out)
{
    bool success = false;
    if (main_game_loaded_map())
    {
        c_game_tag_defense_push_scope scope(false);
        s_game_completion_rewards_globals const * rewards_globals = game_completion_rewards_globals_get();
        assert_tag_debug_untracked_jul_11_2011(36, VALID_INDEX(results->category, k_number_of_toplevel_categories));
        if (results->category == _game_completion_rewards_category_multiplayer)
        {
            assert_tag_debug_untracked_jul_11_2011(39, VALID_INDEX(results->multiplayer_mode, k_number_of_multiplayer_game_modes));
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(43, VALID_INDEX(results->difficulty_level, k_campaign_difficulty_levels_count));
        }
        memset(cookie_result_out, 0, sizeof(*cookie_result_out));
        if (rewards_globals != NULL && rewards_globals->categories[results->category].count > 0)
        {
            s_game_completion_rewards_globals::s_category const * category = static_cast<s_game_completion_rewards_globals::s_category const *>(tag_block_get_element_with_size(&rewards_globals->categories[results->category], 0, sizeof(s_game_completion_rewards_globals::s_category)));
            if (category->subcategories[results->difficulty_level].count > 0)
            {
                s_game_completion_rewards_globals::s_reward_definition const * reward_definition = static_cast<s_game_completion_rewards_globals::s_reward_definition const *>(tag_block_get_element_with_size(&category->subcategories[results->difficulty_level], 0, sizeof(s_game_completion_rewards_globals::s_reward_definition)));
                float hopper_scaling_factor = reward_definition->hopper_scaling_factor;
                float winner_scaling_factor = reward_definition->winner_scaling_factor;
                float performance_scaling_factor = reward_definition->performance_scaling_factor;
                if (overrides != NULL && overrides->valid)
                {
                    hopper_scaling_factor *= overrides->cookie_earn_scaling_factor;
                    winner_scaling_factor *= overrides->cookie_winner_bonus_scaling_factor;
                    performance_scaling_factor *= overrides->cookie_performance_scaling_factor;
                }
                float bonus_scaling_factor = results->winner ? winner_scaling_factor : (results->performance_bonus ? performance_scaling_factor : 1.0f);
                float elapsed_minutes = static_cast<float>(FLOOR(results->game_duration_seconds, 0) / 60);
                float accumulated_cookies = 0.0f;
                if (reward_definition->cpm_falloff_curve.count > 0)
                {
                    float previous_start_time = 0.0f;
                    float cookies_per_minute = static_cast<float>(reward_definition->initial_cookies_per_minute);
                    bool in_falloff = true;
                    for (long point_index = 0; in_falloff && point_index < reward_definition->cpm_falloff_curve.count; point_index++)
                    {
                        s_game_completion_rewards_globals::s_falloff_point const * point = static_cast<s_game_completion_rewards_globals::s_falloff_point const *>(tag_block_get_element_with_size(&reward_definition->cpm_falloff_curve, point_index, sizeof(s_game_completion_rewards_globals::s_falloff_point)));
                        if (elapsed_minutes > static_cast<float>(point->start_time))
                        {
                            accumulated_cookies += cookies_per_minute * (static_cast<float>(point->start_time) - previous_start_time);
                            previous_start_time = static_cast<float>(point->start_time);
                            cookies_per_minute = static_cast<float>(point->cookies_per_minute);
                        }
                        else
                        {
                            accumulated_cookies += cookies_per_minute * (elapsed_minutes - previous_start_time);
                            in_falloff = false;
                        }
                    }
                }
                else
                {
                    accumulated_cookies = static_cast<float>(reward_definition->initial_cookies_per_minute) * elapsed_minutes;
                }
                float player_grade_multiplier = 1.0f;
                if (player_rewards_grade_and_subgrade_available(controller_index))
                {
                    e_player_grade player_grade = player_rewards_get_controller_grade(controller_index);
                    e_player_sub_grade player_sub_grade = player_rewards_get_controller_sub_grade(controller_index);
                    if (get_network_configuration().player_grades.values.valid(player_grade) && get_network_configuration().player_grades.values[player_grade].valid(player_sub_grade))
                    {
                        player_grade_multiplier = get_network_configuration().player_grades.values[player_grade][player_sub_grade];
                    }
                    else
                    {
                        generate_event(_event_error, "game:game_completion_rewards: Controller %d grade/subgrade %d/%d do not have a valid cookie multiplier in net config", controller_index, player_grade, player_sub_grade);
                    }
                }
                hopper_scaling_factor *= player_grade_multiplier;
                float cookies_for_time_spent = accumulated_cookies * hopper_scaling_factor;
                long final_time_cookies = static_cast<long>(cookies_for_time_spent);
                float cookies_after_performance = cookies_for_time_spent * bonus_scaling_factor;
                long time_spent_and_performance_cookie_count = static_cast<long>(cookies_after_performance);
                cookie_result_out->time_spent_cookies = final_time_cookies;
                cookie_result_out->time_spent_and_performance_cookies = time_spent_and_performance_cookie_count;
                assert_tag_debug_untracked_jul_11_2011(142, cookie_result_out->time_spent_cookies >= 0);
                assert_tag_debug_untracked_jul_11_2011(143, cookie_result_out->time_spent_and_performance_cookies >= 0);
                success = true;
            }
        }
    }
    return success;
}

s_game_completion_rewards_globals const * game_completion_rewards_globals_get(void)
{
    s_game_globals const * game_globals = static_cast<s_game_globals const *>(tag_get('matg', global_scenario_game_globals_index_get()));
    long globals_index = game_globals->game_completion_rewards_globals.index;
    return globals_index != NONE ? static_cast<s_game_completion_rewards_globals const *>(tag_get('gcrg', globals_index)) : NULL;
}
