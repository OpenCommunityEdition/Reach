#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\team_utilities.cpp"

/* ---------- headers */

#include "omaha\interface\components\team_utilities.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- prototypes */

extern bool user_interface_squad_exists(void);
extern c_game_variant const * user_interface_squad_get_game_variant(void);
extern void user_interface_controller_set_desired_multiplayer_team(e_controller_index controller_index, e_multiplayer_team team);

/* ---------- public code */

c_team_switch_request_manager::c_team_switch_request_manager(long switch_delay_milliseconds) :
    m_switch_delay_milliseconds(switch_delay_milliseconds)
{
    for (long i = 0; i < k_number_of_controllers; i++)
    {
        m_requests[i].active = false;
    }
}

bool c_team_switch_request_manager::request_team_switch(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team)
{
    assert_tag_debug_untracked_jul_11_2011(39, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(40, VALID_INDEX(game_team, k_multiplayer_team_game_team_count));

    bool result = false;
    if (user_interface_squad_exists())
    {
        c_game_variant const * game_variant = user_interface_squad_get_game_variant();
        if (game_variant && game_engine_variant_has_teams(game_variant))
        {
            result = request_team_switch(game_variant, controller_index, current_time, game_team);
        }
    }
    return result;
}

bool c_team_switch_request_manager::request_team_switch_prev(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team)
{
    assert_tag_debug_untracked_jul_11_2011(63, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(64, VALID_INDEX(game_team, k_multiplayer_team_game_team_count));

    bool result = false;
    if (user_interface_squad_exists())
    {
        c_game_variant const * game_variant = user_interface_squad_get_game_variant();
        if (game_variant && game_engine_variant_has_teams(game_variant))
        {
            e_multiplayer_team new_team = _multiplayer_team_none;
            if (VALID_INDEX(game_team, k_multiplayer_team_game_team_count))
            {
                new_team = get_prev_team(game_variant, game_team);
            }
            else
            {
                game_engine_variant_get_first_available_team(game_variant, &new_team);
            }

            result = request_team_switch(game_variant, controller_index, current_time, new_team);
        }
    }
    return result;
}

bool c_team_switch_request_manager::request_team_switch_next(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team)
{
    assert_tag_debug_untracked_jul_11_2011(98, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(99, VALID_INDEX(game_team, k_multiplayer_team_game_team_count));

    bool result = false;
    if (user_interface_squad_exists())
    {
        c_game_variant const * game_variant = user_interface_squad_get_game_variant();
        if (game_variant && game_engine_variant_has_teams(game_variant))
        {
            e_multiplayer_team new_team = _multiplayer_team_none;
            if (VALID_INDEX(game_team, k_multiplayer_team_game_team_count))
            {
                new_team = get_next_team(game_variant, game_team);
            }
            else
            {
                game_engine_variant_get_first_available_team(game_variant, &new_team);
            }

            result = request_team_switch(game_variant, controller_index, current_time, new_team);
        }
    }
    return result;
}

void c_team_switch_request_manager::immediate_switch(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team, e_multiplayer_team new_team)
{
    c_game_variant const * game_variant = user_interface_squad_exists() ? user_interface_squad_get_game_variant() : 0;
    bool team_available = game_variant && game_engine_variant_has_teams(game_variant) && game_engine_variant_team_available(game_variant, new_team);

    if (team_available && controller_get(controller_index)->in_use())
    {
        s_team_switch_request & request = m_requests[controller_index];
        if (game_team != new_team)
        {
            request.team = new_team;
            request.sent = true;
            request.active = true;
            request.time = current_time;
            user_interface_controller_set_desired_multiplayer_team(controller_index, new_team);
            user_interface_controller_update_network_properties(controller_index);
        }
        else
        {
            request.active = false;
        }
    }
}

bool c_team_switch_request_manager::is_controller_switching_teams(e_controller_index controller_index) const
{
    assert_tag_debug_untracked_jul_11_2011(164, VALID_CONTROLLER(controller_index));

    s_team_switch_request const & request = m_requests[controller_index];
    return request.active && !request.sent;
}

void c_team_switch_request_manager::update(void)
{
    c_game_variant const * game_variant = user_interface_squad_exists() ? user_interface_squad_get_game_variant() : 0;
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        s_team_switch_request & request = m_requests[controller_index];
        if (request.active)
        {
            bool team_available = game_variant && game_engine_variant_has_teams(game_variant) && game_engine_variant_team_available(game_variant, request.team);
            if (!team_available || !controller_get(controller_index)->in_use())
            {
                request.active = false;
            }
        }
    }
}

void c_team_switch_request_manager::update_request(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team)
{
    assert_tag_debug_untracked_jul_11_2011(203, VALID_CONTROLLER(controller_index));

    s_team_switch_request & request = m_requests[controller_index];
    unsigned long next_request_time = request.time + m_switch_delay_milliseconds;
    if (request.active && current_time >= next_request_time)
    {
        if (request.team != game_team)
        {
            user_interface_controller_set_desired_multiplayer_team(controller_index, request.team);
            user_interface_controller_update_network_properties(controller_index);
            request.time = current_time;
            request.sent = true;
        }
        else
        {
            request.active = false;
        }
    }
}

bool c_team_switch_request_manager::request_team_switch(c_game_variant const * game_variant, e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team)
{
    bool result = false;
    if (VALID_INDEX(game_team, k_multiplayer_team_game_team_count) && game_engine_variant_team_available(game_variant, game_team))
    {
        s_team_switch_request & request = m_requests[controller_index];
        request.time = current_time;
        request.team = game_team;
        request.active = true;
        request.sent = false;
        result = true;
    }
    return result;
}

void c_multiplayer_team_names::update(c_game_variant const * game_variant)
{
    for (long team_index = _multiplayer_team_first; team_index <= _multiplayer_team_last; team_index++)
    {
        e_multiplayer_team team = static_cast<e_multiplayer_team>(team_index);
        s_info & info = m_teams[team_index];
        bool use_default_name = true;
        if (game_variant && game_engine_variant_team_available(game_variant, team) && game_engine_variant_team_get_description(game_variant, team, &info.name))
        {
            use_default_name = false;
            info.name_id = 0;
        }
        if (use_default_name)
        {
            info.name_id = 0;
            game_engine_get_default_team_name(static_cast<e_multiplayer_team>(team_index), &m_teams[team_index].name);
        }
    }
}

e_multiplayer_team get_prev_team(c_game_variant const * game_variant, e_multiplayer_team game_team)
{
    long team_index = game_team - 1;
    while (team_index != game_team)
    {
        if (team_index < _multiplayer_team_first)
        {
            team_index = _multiplayer_team_last;
        }
        if (game_engine_variant_team_available(game_variant, static_cast<e_multiplayer_team>(team_index)))
        {
            game_team = static_cast<e_multiplayer_team>(team_index);
            break;
        }
        else
        {
            team_index--;
        }
    }
    return game_team;
}

e_multiplayer_team get_next_team(c_game_variant const * game_variant, e_multiplayer_team game_team)
{
    long team_index = game_team + 1;
    while (team_index != game_team)
    {
        if (team_index > _multiplayer_team_last)
        {
            team_index = _multiplayer_team_first;
        }
        if (game_engine_variant_team_available(game_variant, static_cast<e_multiplayer_team>(team_index)))
        {
            game_team = static_cast<e_multiplayer_team>(team_index);
            break;
        }
        else
        {
            team_index++;
        }
    }
    return game_team;
}
