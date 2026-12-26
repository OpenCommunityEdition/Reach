/* ---------- headers */

#include "omaha\interface\user_interface_network_search.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\players.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_search.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_network_search.cpp"

/* ---------- constants */

long const k_maximum_available_squads_for_recruiting = 25;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool user_interface_available_squads_initialize(e_controller_index controller_index, long squad_search_flags)
{
    return network_search_start(
        controller_index,
        _category_system_link,
        k_maximum_available_squads_for_recruiting,
        squad_search_flags,
        user_interface_memory_allocation());
}

void user_interface_available_squads_dispose(void)
{
    if (network_search_alive())
    {
        network_search_stop();
    }
}

bool user_interface_available_squads_ready(void)
{
    return network_search_alive();
}

void user_interface_available_squads_set_active(e_controller_index controller_index, bool active)
{
    if (network_search_alive())
    {
        network_search_active(controller_index, active);
    }
}

bool user_interface_available_squads_is_search_complete(void)
{
    bool complete = false;
    if (network_search_alive())
    {
        complete = network_search_is_complete();
    }
    return complete;
}

long user_interface_available_squads_iterate(long available_squad_index)
{
    long result_squad_index = NONE;
    if (network_search_alive())
    {
        long test_session_index = available_squad_index == NONE ? 0 : available_squad_index + 1;
        while (test_session_index < network_search_session_count())
        {
            if (network_search_session(test_session_index) != NULL)
            {
                result_squad_index = test_session_index;
                break;
            }
            test_session_index++;
        }
    }
    return result_squad_index;
}

long user_interface_available_squads_find_by_player(unsigned __int64 const * xuid, s_player_identifier const * player_identifier)
{
    assert_tag_debug_untracked_jul_11_2011(95, xuid || player_identifier);
    long result_squad_index = NONE;
    for (long available_squad_index = user_interface_available_squads_iterate(NONE);
        available_squad_index != NONE;
        available_squad_index = user_interface_available_squads_iterate(available_squad_index))
    {
        if (user_interface_available_squad_exists(available_squad_index))
        {
            s_available_session const * session = user_interface_available_squad_get(available_squad_index);
            if (session != NULL && session->connect_established)
            {
                s_network_session_status_data const * status_data = user_interface_available_squad_get_status(available_squad_index);
                s_network_session_status_data_game_details const * game_details = &status_data->game_details;
                for (long player_index = 0; player_index < game_details->player_count; player_index++)
                {
                    s_network_session_status_data_player const * player = &game_details->players[player_index];
                    if ((xuid && player->xuid == *xuid) ||
                        (player_identifier && player_identifier_is_valid(player_identifier) && player_identifier_compare(player_identifier, &player->player_identifier)))
                    {
                        result_squad_index = available_squad_index;
                        break;
                    }
                }
            }
        }
    }
    return result_squad_index;
}

bool user_interface_available_squad_exists(long available_squad_index)
{
    bool exists = false;
    if (network_search_alive())
    {
        if (network_search_session(available_squad_index) != NULL)
        {
            exists = true;
        }
    }
    return exists;
}

s_network_session_status_data const * user_interface_available_squad_get_status(long available_squad_index)
{
    s_network_session_status_data const * result = NULL;
    if (network_search_alive())
    {
        s_available_session const * session = network_search_session(available_squad_index);
        if (session != NULL)
        {
            s_network_session_status_data const * status_data = &session->status_data;
            bool valid = true;
            valid = valid && (status_data->game_details.player_count >= 0);
            valid = valid && (status_data->game_details.player_count <= k_network_maximum_players_per_session);
            if (valid)
            {
                result = status_data;
            }
            else
            {
                generate_event(_event_warning, "user_interface_available_squad_get_status: got invalid status_data");
            }
        }
    }
    return result;
}

s_available_session * user_interface_available_squad_get(long available_squad_index)
{
    return network_search_session(available_squad_index);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
