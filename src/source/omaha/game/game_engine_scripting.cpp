/* ---------- headers */

#include "omaha\game\game_engine_scripting.h"

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\hs\object_lists.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\simulation_queue_global_events.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void game_engine_scripting_initialize(void)
{
}

void game_engine_scripting_dispose(void)
{
}

void game_engine_scripting_initialize_for_new_map(void)
{
}

void game_engine_scripting_dispose_from_old_map(void)
{
}

long game_engine_player_count_by_team(e_multiplayer_team team_index)
{
    long count = 0;

    if (team_index >= _multiplayer_team_first && team_index < k_multiplayer_team_count)
    {
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next())
        {
            if (game_get_player_team(iterator.get_index()).get_multiplayer_team() == team_index)
            {
                count++;
            }
        }
    }
    else
    {
        generate_event(_event_warning, "invalid team index #%ld", team_index);
    }

    return count;
}

long game_engine_players_by_team(e_multiplayer_team team_index)
{
    long player_list_index = NONE;

    if (team_index >= _multiplayer_team_first && team_index < k_multiplayer_team_count)
    {
        player_list_index = object_list_new();
        if (player_list_index != NONE)
        {
            for (long player_index = data_next_index(player_data, NONE);
                player_index != NONE;
                player_index = data_next_index(player_data, player_index))
            {
                player_datum * player = static_cast<player_datum *>(datum_get(player_data, player_index));
                if (player->unit_index != NONE && player->team.get_multiplayer_team() == team_index)
                {
                    object_list_add(player_list_index, player->unit_index);
                }
            }
        }
    }
    else
    {
        generate_event(_event_warning, "invalid team index #%ld passed to game_engine_players_by_team", team_index);
    }

    return player_list_index;
}

long game_engine_active_player_count_by_team(e_multiplayer_team team_index)
{
    long count = 0;

    if (team_index >= _multiplayer_team_first && team_index < k_multiplayer_team_count)
    {
        for (long player_index = data_next_index(player_data, NONE);
            player_index != NONE;
            player_index = data_next_index(player_data, player_index))
        {
            player_datum * player = static_cast<player_datum *>(datum_get(player_data, player_index));
            if (player->team.get_multiplayer_team() == team_index &&
                (player->unit_index != NONE || player->remaining_lives > 0))
            {
                count++;
            }
        }
    }
    else
    {
        generate_event(_event_warning, "invalid team index #%ld passed to game_engine_active_player_count_by_team", team_index);
    }

    return count;
}

void game_engine_finish_game(void)
{
    if (game_in_progress() && game_is_multiplayer() && game_is_authoritative())
    {
        simulation_queue_game_global_event_insert(_simulation_queue_game_global_event_type_game_won);
    }
}

void game_engine_game_won(e_multiplayer_team team_index)
{
    if (game_is_authoritative())
    {
        if (game_engine_has_teams())
        {
            if (team_index >= _multiplayer_team_first && team_index < k_multiplayer_team_count)
            {
                bool end_game_instead_of_round = true;
                game_engine_end_round_with_winner(team_index, end_game_instead_of_round, _game_engine_end_condition_scripting);
            }
            else
            {
                generate_event(_event_warning, "invalid team index #%ld passed to game_engine_game_won", team_index);
            }
        }
        else
        {
            generate_event(_event_warning, "game_engine_game_won: not a team game!");
        }
    }
}

void game_engine_respawn_override_timers(e_multiplayer_team team_index)
{
    if (game_is_authoritative() && team_index >= _multiplayer_team_first && team_index < k_multiplayer_team_count)
    {
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next())
        {
            player_datum * player = iterator.get_datum();
            if (player->team.get_multiplayer_team() == team_index && player->m_unknown_28C > 0)
            {
                long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(iterator.get_index());
                s_player_navpoint_data * player_navpoint_data = &game_engine_globals->player_navpoint_data[absolute_player_index];

                player->m_unknown_28C = 0;
                player_navpoint_data->last_living_location_valid = false;
            }
        }
    }
}

void game_engine_form_team_allegiance(e_campaign_team campaign_team, e_multiplayer_team multiplayer_team)
{
    generate_event(_event_error, "networking: game engine attempting to set allegiances?");
}

void game_engine_ai_scripting_allegiance(e_campaign_team campaign_team, e_multiplayer_team multiplayer_team)
{
    if (campaign_team >= _campaign_team_first && campaign_team < k_campaign_team_count)
    {
        if (multiplayer_team >= _multiplayer_team_first && multiplayer_team < k_multiplayer_team_count)
        {
            if (game_is_authoritative())
            {
                game_engine_form_team_allegiance(campaign_team, multiplayer_team);
            }
        }
        else
        {
            generate_event(_event_warning, "mp_ai_allegiance: invalid multiplayer team #%d!", multiplayer_team);
        }
    }
    else
    {
        generate_event(_event_warning, "mp_ai_allegiance: invalid campaign team #%d!", campaign_team);
    }
}

void game_engine_mp_team_allegiance(e_multiplayer_team team1_index, e_multiplayer_team team2_index)
{
    if (team1_index >= _multiplayer_team_first && team1_index < k_multiplayer_team_count)
    {
        if (team2_index >= _multiplayer_team_first && team2_index < k_multiplayer_team_count)
        {
            if (game_is_authoritative())
            {
                generate_event(_event_error, "networking: game_engine_mp_team_allegiance attempting to set allegiances?");
            }
        }
        else
        {
            generate_event(_event_warning, "mp_allegiance: invalid multiplayer team #%d!", team2_index);
        }
    }
    else
    {
        generate_event(_event_warning, "mp_allegiance: invalid multiplayer team #%d!", team1_index);
    }
}

/* ---------- private code */
