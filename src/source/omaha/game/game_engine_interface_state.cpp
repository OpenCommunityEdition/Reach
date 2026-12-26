#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_interface_state.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_interface_state.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\camera\director.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_display.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\interface\chud\chud_navpoints.h"
#include "omaha\main\main_game.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\unicode.h"
#include "omaha\units\units.h"

#include <limits.h>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool game_engine_get_hud_interface_state(e_output_user_index output_user_index, game_engine_interface_state * interface_state)
{
    c_game_statborg * statborg = game_engine_get_statborg();
    bool success = true;

    memset(interface_state, 0, sizeof(*interface_state));
    interface_state->engine_type = game_engine_get_type();

    if (current_game_variant()->get_game_engine_index() == _game_engine_type_custom)
    {
        interface_state->variant_name_string.set_utf8(current_game_variant()->get_custom_variant()->get_engine_name());
    }
    else
    {
        usnzprintf(interface_state->variant_name_string.get_buffer(), NUMBEROF(interface_state->variant_name_string.get_buffer()), L"%s", current_game_variant()->get_active_variant()->get_name());
    }

    long player_index = player_mapping_get_player_by_output_user(output_user_index);

    if (player_index != NONE && statborg)
    {
        bool use_total_score = false;
        player_datum const * player = player_get(player_index);

        if (game_engine_get_score_to_win_round() == 1 || game_is_survival())
        {
            use_total_score = true;
        }

        long talker_index = game_engine_get_current_talker(player_index);

        if (talker_index != NONE)
        {
            player_datum const * talker = player_get(talker_index);

            interface_state->player_talking = true;
            usnzprintf(interface_state->talking_player_name, NUMBEROF(interface_state->talking_player_name), L"%s", talker->current_configuration.host.name);
        }

        if (VALID_INDEX(player->team.get_multiplayer_team(), k_network_multiplayer_team_maximum))
        {
            interface_state->timed_game = game_engine_get_round_time_limit_seconds() != 0;
            game_engine_parse_utf_character(_utf32_round_time_remaining, interface_state->time_left_string, NUMBEROF(interface_state->time_left_string));
            interface_state->round_starting = game_engine_round_condition_test(_game_engine_round_condition_6);

            if (use_total_score)
            {
                interface_state->score_max = game_engine_get_score_to_win_round() * game_engine_get_number_of_rounds();
            }
            else
            {
                interface_state->score_max = game_engine_get_score_to_win_round();
            }

            if (game_engine_has_teams())
            {
                e_multiplayer_team opposing_team_index;
                e_multiplayer_team friendly_team_index = _multiplayer_team_none;
                long our_team_score = SHRT_MIN;
                e_multiplayer_team their_team_index = _multiplayer_team_none;
                long best_enemy_score = SHRT_MIN;
                c_game_variant const * variant = current_game_variant();

                for (e_multiplayer_team team_index = _multiplayer_team_first; team_index < k_multiplayer_team_count; team_index++)
                {
                    if (game_engine_is_team_active(team_index) && !game_engine_team_is_enemy(player->team.get_multiplayer_team(), team_index))
                    {
                        long team_score = game_engine_get_team_score_for_display(team_index, use_total_score);

                        if (team_score > our_team_score)
                        {
                            our_team_score = team_score;
                            friendly_team_index = team_index;
                        }
                    }
                }

                for (opposing_team_index = _multiplayer_team_first; opposing_team_index < k_multiplayer_team_count; opposing_team_index++)
                {
                    if (game_engine_is_team_active(opposing_team_index) && game_engine_team_is_enemy(player->team.get_multiplayer_team(), opposing_team_index))
                    {
                        long team_score = game_engine_get_team_score_for_display(opposing_team_index, use_total_score);

                        if (team_score > best_enemy_score)
                        {
                            their_team_index = opposing_team_index;
                            best_enemy_score = team_score;
                        }
                    }
                }

                if (friendly_team_index != NONE)
                {
                    interface_state->friendly_score_available = true;
                    interface_state->friendly_score = our_team_score;
                    interface_state->friendly_color.rgb = game_engine_variant_get_team_color(variant, friendly_team_index);
                    interface_state->friendly_color.alpha = 1.0f;
                    interface_state->enemy_team_or_player_index = their_team_index;
                }

                if (their_team_index != NONE)
                {
                    interface_state->enemy_score_available = true;
                    interface_state->enemy_score = best_enemy_score;
                    interface_state->enemy_color.rgb = game_engine_variant_get_team_color(variant, their_team_index);
                    interface_state->enemy_color.alpha = 1.0f;
                    interface_state->friendly_over_enemy = our_team_score > best_enemy_score;
                }
                else
                {
                    interface_state->enemy_score_available = false;
                    interface_state->friendly_over_enemy = true;
                }
            }
            else
            {
                long our_player_score = game_engine_get_player_score_for_display(player_index, use_total_score);
                long best_other_player_index = NONE;
                long best_other_score = SHRT_MIN;
                rgb_color player_colors[4];
                c_player_in_game_iterator player_iterator;

                player_iterator.begin();
                while (player_iterator.next())
                {
                    if (player_iterator.get_index() != player_index)
                    {
                        long other_score = game_engine_get_player_score_for_display(player_iterator.get_index(), use_total_score);

                        if (other_score > best_other_score)
                        {
                            best_other_player_index = player_iterator.get_index();
                            best_other_score = other_score;
                        }
                    }
                }

                if (best_other_player_index != NONE)
                {
                    c_static_wchar_string<256> score_string; // never used, but the target constructs it here
                    player_datum const * other_player = player_get(best_other_player_index);

                    interface_state->enemy_score_available = true;
                    network_get_player_colors(other_player->current_configuration.client.appearance.player_model_choice, other_player->current_configuration.client.change_color_index, player_colors);
                    interface_state->enemy_color.rgb = player_colors[0];
                    interface_state->enemy_color.alpha = 1.0f;
                    interface_state->enemy_score = best_other_score;
                    interface_state->friendly_over_enemy = our_player_score > best_other_score;
                }
                else
                {
                    interface_state->enemy_score_available = false;
                    interface_state->friendly_over_enemy = true;
                }

                interface_state->friendly_score_available = true;
                network_get_player_colors(player->current_configuration.client.appearance.player_model_choice, player->current_configuration.client.change_color_index, player_colors);
                interface_state->friendly_color.rgb = player_colors[0];
                interface_state->friendly_color.alpha = 1.0f;
                interface_state->friendly_score = our_player_score;
                interface_state->enemy_team_or_player_index = best_other_player_index;
            }
        }
        else
        {
            success = false;
        }

        if (game_engine_globals->grace_period_timer.is_counting_down())
        {
            interface_state->timed_game = true;
        }
        else if (game_engine_globals->sudden_death_timer.is_counting_down())
        {
            interface_state->in_sudden_death = true;
            interface_state->timed_game = current_game_variant()->get_active_variant()->get_miscellaneous_options()->get_sudden_death_time_limit_option()->get_value() > 0;
        }

        if (player->objective_respawn_time_seconds != -1.0f)
        {
            interface_state->local_player_respawning = true;

            switch (player->respawn_safety_status)
            {
            case 0:
                interface_state->respawn_failures[0] = true;
                break;
            case 1:
                interface_state->respawn_failures[1] = true;
                break;
            case 2:
                interface_state->respawn_failures[2] = true;
                break;
            case 3:
                interface_state->respawn_failures[3] = true;
                break;
            case 4:
                interface_state->respawn_failures[4] = true;
                break;
            case 5:
                interface_state->respawn_failures[5] = true;
                break;
            default:
#line 249
                halt_tag_debug_untracked_jul_11_2011(249, "unreachable");
                break;
            }
        }

        if (player->flags.test(_player_flag_14))
        {
            interface_state->local_player_flag_14 = true;
        }

        {
            real_point3d camera_position = *global_origin3d;
            vector3d camera_forward = *global_forward3d;
            c_player_in_game_iterator player_iterator;

            if (player->unit_index != NONE)
            {
                director_game_camera_deterministic(player->unit_index, &camera_position, &camera_forward);
            }

            player_iterator.begin();
            while (player_iterator.next())
            {
                s_player_navpoint_data const * navpoint_data = &game_engine_globals->player_navpoint_data[player_iterator.get_absolute_index()];

                interface_state->player_statuses[player_iterator.get_absolute_index()].player_index = player_iterator.get_index();
                interface_state->player_statuses[player_iterator.get_absolute_index()].flags.set(_mp_player_status_valid_bit, true);
                interface_state->player_statuses[player_iterator.get_absolute_index()].flags.set(_mp_player_status_firing_bit, navpoint_data->current_navpoint_action == _player_navpoint_action_firing);
                interface_state->player_statuses[player_iterator.get_absolute_index()].flags.set(_mp_player_status_talking_bit, navpoint_data->current_navpoint_action == _player_navpoint_action_talking);
                interface_state->player_statuses[player_iterator.get_absolute_index()].flags.set(_mp_player_status_taking_damage_bit, navpoint_data->current_navpoint_action == _player_navpoint_action_taking_damage);
                interface_state->player_statuses[player_iterator.get_absolute_index()].flags.set(_mp_player_status_respawning_bit, player_iterator.get_datum()->objective_respawn_time_seconds != NONE);

                if (player_iterator.get_datum()->unit_index != NONE && player->unit_index != NONE)
                {
                    interface_state->player_statuses[player_iterator.get_absolute_index()].flags.set(_mp_player_status_in_line_of_sight_bit, game_engine_globals->player_line_of_sight_flags[output_user_index].test(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index)));
                }
            }
        }

        if (current_game_engine())
        {
            current_game_engine()->get_hud_interface_state(player_index, interface_state);
        }

        if (interface_state->in_sudden_death)
        {
            c_static_wchar_string<256> string;

            game_engine_get_universal_string(_string_id_sudden_death, &string);

            if (interface_state->timed_game)
            {
                string.append(interface_state->time_left_string);
            }

            string.copy_to(interface_state->time_left_string, NUMBEROF(interface_state->time_left_string));
        }

        if (interface_state->score_max <= 0)
        {
            interface_state->score_max = 1;

            if (interface_state->friendly_score_available)
            {
                interface_state->score_max = MAX(interface_state->score_max, interface_state->friendly_score);
            }

            if (interface_state->enemy_score_available)
            {
                interface_state->score_max = MAX(interface_state->score_max, interface_state->enemy_score);
            }
        }
    }
    else
    {
        success = false;
    }

    return success;
}

bool game_engine_get_objective_status(e_output_user_index output_user_index, s_objective_status * status)
{
    bool result = false;
    long player_index = player_mapping_get_player_by_output_user(output_user_index);

    memset(status, 0, sizeof(*status));

    if (current_game_engine() && game_in_progress())
    {
        result = current_game_engine()->get_objective_interface_state(player_index, status);
    }

    return result;
}

bool game_engine_minimap_available(e_output_user_index output_user_index)
{
    long player_index = player_mapping_get_player_by_output_user(output_user_index);
    bool available = false;

    if (current_game_engine())
    {
        available = current_game_engine()->minimap_available(player_index);
    }

    return available;
}

/* ---------- private code */
