#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_in_match.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_in_match.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_in_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_in_match::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_parameters(0ULL);
    t_network_session_parameter_mask posse_parameters(0ULL);
    t_network_session_parameter_mask group_parameters(0ULL);
    c_flags<e_life_cycle_state_handler_flags, unsigned char, k_life_cycle_state_handler_flags_count> parent_flags;
    parent_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_requires_posse_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_requires_group_session_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_in_match,
        &parent_flags,
        squad_parameters,
        posse_parameters,
        group_parameters);
    m_handled_sign_out = false;
}

void c_life_cycle_state_handler_in_match::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_in_match::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    bool ditch_session = false;
    bool sign_out_detected = false;

    if (group_session->is_host())
    {
        c_life_cycle_helpers::close_advertised_session(group_session, true);
    }

    if (m_flags.test(_life_cycle_state_handler_in_match_map_load_pending_bit))
    {
        if (!main_game_change_in_progress())
        {
            if (!group_has_required_session_parameters())
            {
                if (group_session->is_host())
                {
                    generate_event(_event_error, "networking:logic:life_cycle:in_match: group host without required session parameters, cannot load map");
                    ditch_session = true;
                }
            }
            else if (c_life_cycle_state_handler_in_game::begin_load_map(group_session, true))
            {
                m_flags.set(_life_cycle_state_handler_in_match_map_load_pending_bit, false);
            }
            else
            {
                generate_event(_event_error, "networking:logic:life_cycle:in_match: begin_load_map failed even though we have all required session parameters");
                ditch_session = true;
            }
        }
    }
    else if (m_match_game_instance == NONE)
    {
        m_match_game_instance = c_life_cycle_state_handler_in_game::end_load_map(group_session);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(108, c_life_cycle_helpers::session_get_life_cycle_state(group_session)==_life_cycle_state_in_match);

        c_life_cycle_helpers::update_main_menu_precaching();

        if (simulation_aborted())
        {
            if (c_life_cycle_helpers::update_simulation_aborted(group_session, &m_handled_simulation_abort, &m_simulation_aborted_timestamp))
            {
                // still handling the abort, stay in the session
            }
            else
            {
                generate_event(_event_warning, "networking:logic:life_cycle:in_match: simulation aborted, must ditch session");
                ditch_session = true;
            }
        }
        else
        {
            bool game_terminated = false;

            c_life_cycle_helpers::update_sign_out_detection(&m_handled_sign_out, &sign_out_detected);
            c_life_cycle_helpers::update_game_termination(group_session, m_match_game_instance, &m_game_termination_timestamp, &game_terminated);

            if (game_terminated)
            {
                generate_event(_event_message, "networking:logic:life_cycle:in_match: the game has terminiated, time to move on");
                group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_end_match_write_stats);
            }
        }
    }

    if (sign_out_detected || ditch_session)
    {
        generate_event(_event_warning, "networking:logic:life_cycle:in_match: ditching the session, leaving group, must disband and reestablish");
        group_session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
        group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_end_match_write_stats);
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_in_match::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    if (main_game_change_in_progress())
    {
        result = _life_cycle_state_transition_unchanged;
    }
    else
    {
        switch (c_life_cycle_helpers::session_get_life_cycle_state(group_session))
        {
        case _life_cycle_state_in_match:
            result = _life_cycle_state_transition_unchanged;
            break;

        default:
            manager->request_state_change(
                _life_cycle_state_end_match_write_stats,
                c_life_cycle_helpers::session_get_life_cycle_state_token(group_session),
                0,
                NULL);
            result = _life_cycle_state_transition_change_requested;
            break;
        }
    }

    return result;
}

void c_life_cycle_state_handler_in_match::enter(c_life_cycle_state_handler * from_handler, long entry_data_size, void * entry_data)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    assert_tag_debug_untracked_jul_11_2011(201, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(202, entry_data==NULL);

    c_life_cycle_state_handler::enter(from_handler, 0, NULL);

    m_match_game_instance = NONE;
    m_handled_simulation_abort = false;
    m_flags.set(_life_cycle_state_handler_in_match_map_load_pending_bit, true);
    m_game_termination_timestamp = 0;
    m_simulation_aborted_timestamp = NONE;

    group_session->set_speculative_host_migration_enabled(true);
    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
    network_banhammer_notify_match_starting();
    player_rewards_notify_game_starting();
}

void c_life_cycle_state_handler_in_match::exit(c_life_cycle_state_handler * to_handler)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    c_life_cycle_state_handler::exit(to_handler);

    group_session->set_speculative_host_migration_enabled(false);

    if (game_in_progress() && game_options_get()->game_instance == m_match_game_instance)
    {
        simulation_end(_simulation_abort_reason_exiting_in_match);
    }

    if (to_handler->get_state() != _life_cycle_state_end_match_write_stats)
    {
        network_banhammer_notify_match_quit();
        network_banhammer_upload_network_statistics();

        if (!main_game_change_in_progress())
        {
            main_menu_launch();
        }
    }
    else
    {
        c_life_cycle_helpers::handle_in_game_or_match_exit_for_game_results();
    }
}

/* ---------- private code */

bool c_life_cycle_state_handler_in_match::group_has_required_session_parameters(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    t_network_session_parameter_mask required_session_parameter_mask =
        k_base_group_matchmaking_session_parameter_mask |
        t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_8) |
        t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_7) |
        t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_44);
    bool group_has_required_session_parameters = false;

    group_has_required_session_parameters = group_session_parameters->parameters_valid(required_session_parameter_mask);
    if (group_has_required_session_parameters)
    {
        s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

        if (multiplayer_game_hopper_game_type_uses_map_variants(hopper->game_type))
        {
            required_session_parameter_mask.set(_network_session_parameter_18, true);
        }

        if (multiplayer_game_hopper_game_type_uses_game_variants(hopper->game_type))
        {
            required_session_parameter_mask.set(_network_session_parameter_17, true);
        }

        if (hopper->game_type == _hopper_game_type_2)
        {
            required_session_parameter_mask.set(_network_session_parameter_13, true);
            required_session_parameter_mask.set(_network_session_parameter_14, true);
        }

        group_has_required_session_parameters = group_session_parameters->parameters_valid(required_session_parameter_mask);
    }

    return group_has_required_session_parameters;
}
