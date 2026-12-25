#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_matchmaking_prepare_rematch.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_prepare_rematch.h"

#include "baselib\system_time_xenon.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_events.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_state.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_rematch_join_data_request_interval_msec = 500
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_end_match_prepare_rematch::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_parameters(0);
    t_network_session_parameter_mask posse_parameters(0);
    t_network_session_parameter_mask group_parameters(
        t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_31) |
        t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_29));
    c_life_cycle_state_handler_flags parent_flags;
    parent_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_requires_posse_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_requires_group_session_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_matchmaking_prepare_rematch,
        &parent_flags,
        squad_parameters,
        posse_parameters,
        group_parameters);
}

void c_life_cycle_state_handler_end_match_prepare_rematch::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_end_match_prepare_rematch::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();

    c_network_session * local_posse_session = manager->get_posse_session();
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_rematch_client_bit, !local_posse_session->is_host());
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_rematch_host_bit, local_posse_session->is_host());

    c_network_session * current_group_session = manager->get_group_session();
    if (current_group_session->is_host())
    {
        c_life_cycle_helpers::close_advertised_session(current_group_session, true);
        update_group_host();
    }

    c_network_session * current_posse_session = manager->get_posse_session();
    if (current_posse_session->is_host())
    {
        update_posse_host();
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_end_match_prepare_rematch::update_for_state_transition(long state_token)
{
    c_life_cycle_state_manager * manager = get_manager();
    e_life_cycle_state_transition_type transition_type = _life_cycle_state_transition_unhandled;
    c_network_session * current_group_session = manager->get_group_session();

    switch (c_life_cycle_helpers::session_get_life_cycle_state(current_group_session))
    {
    case _life_cycle_state_matchmaking_prepare_rematch:
        transition_type = _life_cycle_state_transition_unchanged;
        break;
    case _life_cycle_state_post_match:
        manager->request_state_change(
            _life_cycle_state_post_match,
            c_life_cycle_helpers::session_get_life_cycle_state_token(current_group_session),
            0,
            NULL);
        transition_type = _life_cycle_state_transition_change_requested;
        break;
    }

    return transition_type;
}

void c_life_cycle_state_handler_end_match_prepare_rematch::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(133, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(134, entry_data==NULL);
    c_life_cycle_state_handler::enter(from, 0, NULL);
    m_flags.clear();
    m_join_data_request_time = 0;
    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
}

void c_life_cycle_state_handler_end_match_prepare_rematch::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_handler::exit(to);
    get_manager()->get_channel_manager()->prioritize_upload_bandwidth(false);
    if (!main_game_change_in_progress())
    {
        main_menu_launch();
    }
}

void c_life_cycle_state_handler_end_match_prepare_rematch::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
    generate_event(_event_warning, "networking:logic:life_cycle:prepare_rematch: became host without required session parameters");

    if (session_type == _life_cycle_session_type_group)
    {
        c_network_session * group_session = get_manager()->get_group_session();
        c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
        group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_post_match);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(177, "unexpected session type in handle_missing_required_session_parameter");
    }
}

/* ---------- private code */

void c_life_cycle_state_handler_end_match_prepare_rematch::update_group_host(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    bool rematch_complete = false;

    if (group_session_membership->all_peers_established())
    {
        s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();
        if (hopper->posse_formation == _posse_formation_disabled)
        {
            generate_event(_event_message, "networking:logic:life-cycle:prepare-rematch: posse formation is none, so exiting to post match");
            rematch_complete = true;
        }
        else
        {
            bool peers_ready = true;
            for (long peer_index = group_session_membership->get_first_peer();
                peer_index != NONE;
                peer_index = group_session_membership->get_next_peer(peer_index))
            {
                if (!group_session_membership->get_peer(peer_index)->status_flags.test(_network_session_peer_properties_status_match_rematch_client_bit) &&
                    !group_session_membership->get_peer(peer_index)->status_flags.test(_network_session_peer_properties_status_match_rematch_host_bit))
                {
                    peers_ready = false;
                }
            }

            if (peers_ready)
            {
                if (!group_session_parameters->m_parameters.matchmaking_rematch_data.get_allowed())
                {
                    s_static_array<c_flags<long, unsigned long, 16>, 16> rematch_team_peers;
                    s_network_session_parameter_matchmaking_rematch_data rematch_data;

                    generate_event(
                        _event_message,
                        "networking:logic:life-cycle:prepare-rematch: starting to build rematch data [posse formation %d]",
                        hopper->posse_formation);
                    memset(&rematch_data, 0, sizeof(rematch_data));

                    for (long peer_index = group_session_membership->get_first_peer();
                        peer_index != NONE;
                        peer_index = group_session_membership->get_next_peer(peer_index))
                    {
                        if (group_session_membership->get_peer(peer_index)->status_flags.test(_network_session_peer_properties_status_match_rematch_host_bit))
                        {
                            long team_index = get_peer_rematch_team_index(peer_index);
                            generate_event(
                                _event_message,
                                "networking:logic:life-cycle:prepare-rematch: peer %d is on rematch team %d",
                                peer_index,
                                team_index);
                            if (team_index != NONE)
                            {
                                rematch_team_peers[team_index].set(peer_index, true);
                            }
                        }
                    }

                    for (long team_index = 0; team_index < 16; team_index++)
                    {
                        long peer_count = rematch_team_peers[team_index].count_set();
                        if (peer_count > 1)
                        {
                            s_network_session_parameter_matchmaking_rematch_team_data & rematch_team_data = rematch_data.teams[team_index];
                            c_flags<long, unsigned long, 16> valid_peer_flags;
                            c_flags<long, unsigned long, 16> ineligible_peers;
                            c_flags<long, unsigned long, 16> no_preferred_peers;
                            s_network_session_find_host_results find_results;
                            c_flags<e_network_session_find_host_flags, unsigned char, k_network_session_find_host_flag_count> find_flags;

                            valid_peer_flags = group_session_membership->get_peer_valid_flags();
                            ineligible_peers = valid_peer_flags ^ rematch_team_peers[team_index];
                            group_session->find_and_rate_hosts(
                                static_cast<e_host_selection_mode>(0),
                                find_flags,
                                _network_session_find_host_log_normal,
                                peer_count,
                                ineligible_peers,
                                no_preferred_peers,
                                true,
                                &find_results);
                            if (find_results.get_best_host_peer_index() != NONE)
                            {
                                generate_event(
                                    _event_message,
                                    "networking:logic:life-cycle:prepare-rematch: team %d using rematch host %d/%S",
                                    team_index,
                                    find_results.get_best_host_peer_index(),
                                    group_session_membership->get_peer(find_results.get_best_host_peer_index())->name);
                                rematch_team_data.host_peer_index = find_results.get_best_host_peer_index();
                                rematch_data.team_valid_mask.set(team_index, true);
                            }
                        }
                    }

                    group_session_parameters->m_parameters.matchmaking_rematch_data.set(&rematch_data);
                }

                rematch_complete = true;
                if (group_session_membership->get_peer_count() > 1)
                {
                    s_network_session_parameter_matchmaking_rematch_data const * rematch_data = group_session_parameters->m_parameters.matchmaking_rematch_data.get();
                    assert_tag_debug_untracked_jul_11_2011(305, rematch_data);

                    for (long peer_index = group_session_membership->get_first_peer();
                        peer_index != NONE;
                        peer_index = group_session_membership->get_next_peer(peer_index))
                    {
                        if (group_session_membership->get_peer(peer_index)->status_flags.test(_network_session_peer_properties_status_match_rematch_host_bit))
                        {
                            long team_index = get_peer_rematch_team_index(peer_index);
                            if (team_index != NONE &&
                                rematch_data->team_valid_mask.test(team_index) &&
                                rematch_data->teams[team_index].host_peer_index != peer_index &&
                                !group_session_membership->get_peer(peer_index)->status_flags.test(_network_session_peer_properties_status_match_rematch_complete_bit))
                            {
                                rematch_complete = false;
                            }
                        }
                    }
                }
            }
        }
    }

    if (!rematch_complete)
    {
        unsigned long time_since_enter = network_time_since(get_enter_time());
        if (time_since_enter >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04D0 * 1000)
        {
            generate_event(_event_warning, "networking:logic:life-cycle:prepare-rematch: rematch is taking too long, exiting!");
            rematch_complete = true;
        }
    }

    if (rematch_complete)
    {
        generate_event(_event_message, "networking:logic:life-cycle:prepare-rematch: rematch is complete");
        group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_post_match);
    }
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void c_life_cycle_state_handler_end_match_prepare_rematch::update_posse_host(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    if (m_flags.test(_end_match_prepare_rematch_join_in_progress_bit))
    {
        e_life_cycle_join_result join_result = network_join_get_join_result();
        if (join_result == _life_cycle_join_result_in_progress)
        {
            // the join has not finished yet, check again next update
        }
        else
        {
            bool join_succeeded = join_result == _life_cycle_join_result_none;
            if (!join_succeeded)
            {
                generate_event(_event_message, "networking:logic:life_cycle:prepare-rematch: join attempt failed [%d]", join_result);
                network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_rematch_complete_bit, true);
            }
            else
            {
                generate_event(_event_message, "networking:logic:life_cycle:prepare-rematch: join succeeded");
                network_join_leave_posse_session_and_swap_if_necessary(_join_destination_posse);
                assert_tag_debug_untracked_jul_11_2011(390, network_join_is_leaving_or_will_leave_posse());
                m_flags.set(_end_match_prepare_rematch_leaving_posse_bit, true);
            }
            m_flags.set(_end_match_prepare_rematch_join_in_progress_bit, false);
            network_join_clear_join_result();
        }
    }
    else if (m_flags.test(_end_match_prepare_rematch_leaving_posse_bit))
    {
        if (!network_join_is_leaving_or_will_leave_posse())
        {
            generate_event(_event_message, "networking:logic:life_cycle:prepare-rematch: leaving posse for join complete");
            network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_rematch_complete_bit, true);
            m_flags.set(_end_match_prepare_rematch_leaving_posse_bit, false);
        }
    }
    else
    {
        c_network_session * group_session = manager->get_group_session();
        c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();

        if (group_session_parameters->m_parameters.matchmaking_rematch_data.get_allowed())
        {
            s_network_session_parameter_matchmaking_rematch_data const * session_rematch_data = group_session_parameters->m_parameters.matchmaking_rematch_data.get();
            long local_peer_index = group_session->get_session_membership()->local_peer_index();
            long team_index = get_peer_rematch_team_index(local_peer_index);

            if (team_index != NONE && session_rematch_data->team_valid_mask.test(team_index))
            {
                s_network_session_parameter_matchmaking_rematch_team_data const & team_data = session_rematch_data->teams[team_index];
                if (session_rematch_data->teams[team_index].host_peer_index != local_peer_index)
                {
                    if (m_flags.test(_end_match_prepare_rematch_is_rematch_host_bit))
                    {
                        generate_event(_event_message, "networking:logic:life_cycle:prepare-rematch: we are no longer a rematch host");
                        network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
                        m_flags.set(_end_match_prepare_rematch_is_rematch_host_bit, false);
                    }

                    if (!group_session_membership->is_peer_valid(team_data.host_peer_index))
                    {
                        generate_event(
                            _event_warning,
                            "networking:logic:life_cycle:prepare-rematch: our team posse host peer %d is not valid, marking ourselves as done",
                            team_data.host_peer_index);
                        network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_rematch_complete_bit, true);
                        m_flags.set(_end_match_prepare_rematch_host_invalid_bit, true);
                        m_flags.set(_end_match_prepare_rematch_join_initiated_bit, true);
                    }
                    else if (team_data.join_data_valid && !m_flags.test(_end_match_prepare_rematch_join_initiated_bit))
                    {
                        generate_event(
                            _event_message,
                            "networking:logic:life_cycle:prepare-rematch: initiating join to posse %S",
                            group_session_membership->get_peer(team_data.host_peer_index)->name);
                        network_join_posse_to_remote_posse(
                            &team_data.host_description.id,
                            reinterpret_cast<s_transport_secure_key const *>(team_data.host_description.key),
                            &team_data.host_description.host_address);
                        m_flags.set(_end_match_prepare_rematch_join_in_progress_bit, true);
                        m_flags.set(_end_match_prepare_rematch_join_initiated_bit, true);
                    }
                }
                else
                {
                    bool update_required = false;
                    s_transport_session_description session_description;
                    e_transport_platform platform;

                    if (!m_flags.test(_end_match_prepare_rematch_is_rematch_host_bit))
                    {
                        generate_event(_event_message, "networking:logic:life_cycle:prepare-rematch: we have been chosen to be a rematch host");
                        network_join_set_join_queue_mode(_network_join_open_to_join_posse);
                        m_flags.set(_end_match_prepare_rematch_is_rematch_host_bit, true);
                    }

                    if (managed_session_get_security_information(posse_session->managed_session_index(), false, &session_description, &platform))
                    {
                        if (!team_data.join_data_valid ||
                            memcmp(&team_data.host_description, &session_description, sizeof(session_description)) != 0)
                        {
                            update_required = true;
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "networking:logic:life_cycle:prepare-rematch: rematch host failed to get security information for posse session, rematch may fail!");
                    }

                    if (update_required && network_time_since(m_join_data_request_time) >= k_rematch_join_data_request_interval_msec)
                    {
                        s_network_session_parameter_matchmaking_rematch_data requested_rematch_data;
                        memset(&requested_rematch_data, 0, sizeof(requested_rematch_data));
                        requested_rematch_data.team_valid_mask.set(team_index, true);
                        requested_rematch_data.teams[team_index] = session_rematch_data->teams[team_index];
                        requested_rematch_data.teams[team_index].join_data_valid = true;
                        requested_rematch_data.teams[team_index].host_description = session_description;
                        group_session_parameters->m_parameters.matchmaking_rematch_data.request_change(&requested_rematch_data);
                        generate_event(_event_message, "networking:logic:life_cycle:prepare-rematch: rematch host requested our join data to be updated");
                        m_join_data_request_time = network_time_get();
                    }
                }
            }
        }
    }
}

long c_life_cycle_state_handler_end_match_prepare_rematch::get_player_rematch_team_index(long player_index)
{
    long rematch_team_index = NONE;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

    if (hopper->posse_formation == _posse_formation_team)
    {
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        s_network_session_player const * player = group_session_membership->get_player(player_index);
        rematch_team_index = player->configuration.host.team_index;
    }
    else if (hopper->posse_formation == _posse_formation_group)
    {
        rematch_team_index = 0;
    }
    else if (hopper->posse_formation == _posse_formation_allied_team)
    {
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        s_network_session_player const * player = group_session_membership->get_player(player_index);
        if (hopper->valid_teams.test(player->configuration.host.team_index))
        {
            rematch_team_index = hopper->teams[player->configuration.host.team_index].allegiance;
        }
    }

    return rematch_team_index;
}

long c_life_cycle_state_handler_end_match_prepare_rematch::get_peer_rematch_team_index(long peer_index)
{
    long rematch_team_index = NONE;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();

    for (long player_index = group_session_membership->get_first_player();
        player_index != NONE;
        player_index = group_session_membership->get_next_player(player_index))
    {
        s_network_session_player const * player = group_session_membership->get_player(player_index);
        if (player->peer_index == peer_index)
        {
            rematch_team_index = get_player_rematch_team_index(player_index);
            if (rematch_team_index != NONE)
            {
                break;
            }
        }
    }

    return rematch_team_index;
}

/* ---------- reverse engineering */
