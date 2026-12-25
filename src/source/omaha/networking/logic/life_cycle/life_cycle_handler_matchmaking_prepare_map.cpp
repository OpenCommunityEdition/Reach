#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_matchmaking_prepare_map.cpp"

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_prepare_map.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "baselib\system_time_xenon.h"
#include "omaha\cache\security_functions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\main\levels.h"
#include "omaha\main\main_game.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_start_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\network_friends_leaderboard.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\scenario\scenario_map_variant.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_matchmaking_prepare_map::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_required_session_parameter_mask(0);
    t_network_session_parameter_mask posse_required_session_parameter_mask(0);
    t_network_session_parameter_mask group_required_session_parameter_mask =
        k_base_group_matchmaking_session_parameter_mask |
        t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_8) |
        t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_7);
    c_life_cycle_state_handler_flags state_handler_flags;
    state_handler_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_requires_posse_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_requires_group_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_matchmaking_prepare_map,
        &state_handler_flags,
        squad_required_session_parameter_mask,
        posse_required_session_parameter_mask,
        group_required_session_parameter_mask);
}

void c_life_cycle_state_handler_matchmaking_prepare_map::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_matchmaking_prepare_map::get_progress(s_life_cycle_matchmaking_progress * progress_out)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    c_network_session * posse_session = manager->get_posse_session();
    c_network_session_membership const * posse_session_membership = posse_session->get_session_membership();

    if (group_session_parameters->m_parameters.matchmaking_progress.get_allowed() &&
        group_session_parameters->m_parameters.matchmaking_hopper_list.get_allowed() &&
        group_session_parameters->m_parameters.matchmaking_hopper.get_allowed())
    {
        s_replicated_life_cycle_matchmaking_progress const * replicated_progress = group_session_parameters->m_parameters.matchmaking_progress.get();
        if (replicated_progress->progress_type == _life_cycle_matchmaking_progress_configuring_match)
        {
            s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

            progress_out->progress_type = _life_cycle_matchmaking_progress_configuring_match;
            progress_out->configuring_match.configuring_progress = replicated_progress->configuring_match;
            progress_out->configuring_match.local_peer_index = group_session_membership->local_peer_index();
            progress_out->configuring_match.local_peer_player_count = group_session_membership->get_peer(group_session_membership->local_peer_index())->player_count;
            progress_out->configuring_match.number_of_votes_per_peer = hopper->voting_configuration.number_of_votes_per_peer;
            progress_out->configuring_match.flags.set(
                _life_cycle_matchmaking_progress_configuring_match_vote_counts_visible_bit,
                hopper->voting_configuration.flags.test(_hopper_voting_configuration_vote_counts_visible_bit));
            progress_out->configuring_match.flags.set(
                _life_cycle_matchmaking_progress_configuring_match_voting_visible_bit,
                !hopper->flags.test(_network_session_matchmaking_hopper_opponents_visible_bit));
            progress_out->configuring_match.flags.set(
                _life_cycle_matchmaking_progress_configuring_match_votes_hidden_until_complete_bit,
                hopper->voting_configuration.flags.test(_hopper_voting_configuration_votes_required_bit));

            if (group_session_parameters->m_parameters.matchmaking_voting_description.get_allowed())
            {
                s_network_session_parameter_matchmaking_voting_descriptions const * voting_descriptions = group_session_parameters->m_parameters.matchmaking_voting_description.get();
                if (voting_descriptions->round_index == progress_out->configuring_match.configuring_progress.voting_round)
                {
                    progress_out->configuring_match.voting_descriptions = *voting_descriptions;
                    for (long option_index = 0; option_index < progress_out->configuring_match.voting_descriptions.voting_option_count; option_index++)
                    {
                        s_network_session_parameter_matchmaking_voting_description * voting_description = &progress_out->configuring_match.voting_descriptions.voting_descriptions[option_index];
                        if (voting_description->flags.test(_matchmaking_voting_description_campaign_difficulty_bit))
                        {
                            long difficulty_string_index;
                            c_static_wchar_string<1024> difficulty_string;
                            switch (voting_description->campaign_difficulty)
                            {
                            case 0:
                                difficulty_string_index = 341;
                                break;
                            case 1:
                                difficulty_string_index = 222;
                                break;
                            case 2:
                                difficulty_string_index = 342;
                                break;
                            case 3:
                                difficulty_string_index = 343;
                                break;
                            default:
                                difficulty_string_index = 222;
                                break;
                            }
                            user_interface_global_string_get(difficulty_string_index, &difficulty_string);
                            voting_description->game_variant.display_name.set(difficulty_string.get_string());
                        }
                        if (voting_description->flags.test(_matchmaking_voting_description_firefight_map_bit))
                        {
                            s_level_datum level;
                            if (levels_try_and_get_firefight_map((e_map_id)voting_description->map_id, &level))
                            {
                                voting_description->map_variant.display_name.set(level.name);
                            }
                        }
                    }
                    progress_out->configuring_match.flags.set(_life_cycle_matchmaking_progress_configuring_match_flag_0, true);
                }
            }

            if (group_session_parameters->m_parameters.matchmaking_voting_results.get_allowed())
            {
                s_network_session_parameter_matchmaking_voting_results const * voting_results = group_session_parameters->m_parameters.matchmaking_voting_results.get();
                if (voting_results->round_index == progress_out->configuring_match.configuring_progress.voting_round)
                {
                    progress_out->configuring_match.voting_results = *voting_results;
                    get_session_voting_results(
                        progress_out->configuring_match.configuring_progress.state,
                        true,
                        voting_results->round_index,
                        &progress_out->configuring_match.vote_counts);
                    progress_out->configuring_match.flags.set(_life_cycle_matchmaking_progress_configuring_match_flag_1, true);
                }
            }

            // look up the display name of the hopper that we are in
            {
                s_network_session_matchmaking_hopper_list const * hopper_list = group_session_parameters->m_parameters.matchmaking_hopper_list.get();
                for (long hopper_index = 0; hopper_index < hopper_list->count; hopper_index++)
                {
                    if (hopper_list->entries[hopper_index].identifier == hopper->identifier)
                    {
                        utf8_string_to_wchar_string(hopper_list->entries[hopper_index].name, progress_out->common.hopper_name, NUMBEROF(progress_out->common.hopper_name), NULL);
                        break;
                    }
                }
            }

            progress_out->common.hopper_is_ranked = false;
            progress_out->common.hopper_is_team = hopper->flags.test(_network_session_matchmaking_hopper_team_game_bit);
            progress_out->common.current_squad_player_count = posse_session_membership->get_player_count();
            progress_out->common.current_group_player_count = group_session_membership->get_player_count();
        }
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    if (group_session->is_host())
    {
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();

        c_life_cycle_helpers::close_advertised_session(group_session, true);
        if (!group_session_membership->all_peers_established())
        {
            set_status_string("waiting for peer establishment");
        }
        else if (!c_life_cycle_helpers::session_composition_valid_for_current_hopper_allow_player_drop(group_session, _life_cycle_session_type_group, NULL))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:prepare_map: group session composition has become invalid, disbanding");
            c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_composition_invalid);
        }
        else
        {
            s_replicated_life_cycle_matchmaking_progress_configuring_match progress;

            get_replicated_progress(&progress);
            if (!m_flags.test(_matchmaking_prepare_map_host_bit))
            {
                handle_host_assumption(&progress);
            }

            switch (progress.state)
            {
            case _matchmaking_configuring_match_none:
                vassert_tag_debug_untracked_jul_11_2011(244, c_life_cycle_helpers::session_get_life_cycle_mode(group_session) == _life_cycle_mode_disbanding, "invalid configuring state");
                break;
            case _matchmaking_configuring_match_voting:
                update_voting(&progress);
                break;
            case _matchmaking_configuring_match_loading_no_majority:
            case _matchmaking_configuring_match_loading_majority:
                update_loading(&progress);
                break;
            case _matchmaking_configuring_match_vetoed_countdown:
            case _matchmaking_configuring_match_load_failure_countdown:
            case _matchmaking_configuring_match_countdown:
                update_countdown(&progress);
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(260, "unknown configuring state");
                break;
            }
            set_replicated_progress(&progress);
        }
    }
    else
    {
        set_status_string("waiting");
    }

    update_matchmaking_quality_voting();
    update_friends_leaderboard_query(false);
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_prepare_map::update_for_state_transition(long state_token)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;

    switch (c_life_cycle_helpers::session_get_life_cycle_state(group_session))
    {
    case _life_cycle_state_matchmaking_prepare_map:
        switch (c_life_cycle_helpers::session_get_life_cycle_mode(group_session))
        {
        case _life_cycle_mode_active:
            result = _life_cycle_state_transition_unchanged;
            break;
        case _life_cycle_mode_disbanding:
            {
                c_network_session * posse_session = manager->get_posse_session();
                if (posse_session->is_host())
                {
                    c_life_cycle_helpers::return_session_to_matchmaking_recycle(posse_session, c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(group_session));
                }
                result = _life_cycle_state_transition_unchanged;
            }
            break;
        }
        break;
    case _life_cycle_state_in_match:
        manager->request_state_change(_life_cycle_state_in_match, c_life_cycle_helpers::session_get_life_cycle_state_token(group_session), 0, NULL);
        result = _life_cycle_state_transition_change_requested;
        break;
    }

    if (result == _life_cycle_state_transition_unchanged)
    {
        result = c_life_cycle_helpers::update_sleeping_posse_for_state_transition(get_manager());
    }
    if (result == _life_cycle_state_transition_unchanged)
    {
        result = c_life_cycle_helpers::update_sleeping_squad_for_state_transition(get_manager());
    }

    return result;
}

void c_life_cycle_state_handler_matchmaking_prepare_map::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    float auto_film_upload_roll;

    assert_tag_debug_untracked_jul_11_2011(342, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(343, entry_data==NULL);

    c_life_cycle_state_handler::enter(from, 0, NULL);

    m_flags.clear();
    m_countdown_start_time = network_time_get();
    m_loading_start_time = network_time_get();
    memset(&m_game_variant_hash, 0, sizeof(m_game_variant_hash));
    memset(&m_map_variant_hash, 0, sizeof(m_map_variant_hash));
    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);

    auto_film_upload_roll = _real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 357, 0.0f, 1.0f);
    if (auto_film_upload_roll <= get_network_configuration().sub_186C.m_f32_1878)
    {
        m_flags.set(_matchmaking_prepare_map_auto_film_upload_bit, true);
    }

    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: auto upload of film - %s", m_flags.test(_matchmaking_prepare_map_auto_film_upload_bit) ? "YES" : "NO");
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void c_life_cycle_state_handler_matchmaking_prepare_map::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    c_life_cycle_state_handler::exit(to);
    if (posse_session->is_host())
    {
        if (to->get_state() != _life_cycle_state_in_match)
        {
            c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();
            matchmaking_quality->set_aborted(c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(manager->get_group_session()));
            matchmaking_quality->submit_to_webstats();
        }
        else
        {
            update_and_submit_matchmaking_quality();
        }
    }
    if (to->get_state() == _life_cycle_state_in_match)
    {
        update_friends_leaderboard_query(true);
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: became host without required session parameters");
    if (session_type == _life_cycle_session_type_group)
    {
        c_life_cycle_helpers::disband_session(get_manager()->get_group_session(), _life_cycle_disbanding_reason_missing_session_parameters);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(420, "unexpected session type in handle_missing_required_session_parameter");
    }
}

/* ---------- private code */

void c_life_cycle_state_handler_matchmaking_prepare_map::handle_host_assumption(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    c_hopper_configuration const * current_hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();

    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: claiming host");
    assert_tag_debug_untracked_jul_11_2011(438, !m_flags.test(_matchmaking_prepare_map_host_bit));
    assert_tag_debug_untracked_jul_11_2011(439, group_session->is_host());

    {
        s_network_session_matchmaking_hopper new_hopper = *group_session_parameters->m_parameters.matchmaking_hopper.get();
        s_network_session_parameter_matchmaking_voting_rounds const * voting_rounds;

        // the new host always uses its own voting configuration
        new_hopper.voting_configuration = *current_hopper_configuration->get_voting_configuration();
        group_session_parameters->m_parameters.matchmaking_hopper.set(&new_hopper);

        voting_rounds = NULL;
        if (group_session_parameters->m_parameters.matchmaking_voting_rounds.get_allowed())
        {
            voting_rounds = group_session_parameters->m_parameters.matchmaking_voting_rounds.get();
        }

        if (voting_rounds == NULL || voting_rounds->round_count == 0)
        {
            generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: picking initial voting round");
            start_next_voting_round(progress);
        }
        else if (!multiplayer_game_hopper_voting_rounds_valid_for_current_hopper(voting_rounds))
        {
            s_network_session_parameter_matchmaking_voting_rounds empty_voting_rounds;

            generate_event(_event_error, "networking:logic:life_cycle:matchmaking_prepare_map: current voting rounds are invalid for our hopper, starting over");
            group_session_parameters->clear_parameter(_network_session_parameter_42);
            start_next_voting_round(progress);
        }
        else
        {
            long expected_round_index = voting_rounds->round_count - 1;
            bool restart_voting_round = false;

            assert_tag_debug_untracked_jul_11_2011(490, expected_round_index >= 0);
            if (progress->state == _matchmaking_configuring_match_none)
            {
                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: curret replicated progress state is invalid");
                restart_voting_round = true;
            }
            else if (progress->voting_round != expected_round_index)
            {
                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: current progress voting round doesn't match [%d != %d]", progress->voting_round, expected_round_index);
                restart_voting_round = true;
            }
            else if (progress->state == _matchmaking_configuring_match_loading_no_majority ||
                progress->state == _matchmaking_configuring_match_loading_majority ||
                progress->state == _matchmaking_configuring_match_countdown)
            {
                if (!VALID_INDEX(progress->voted_option_index, voting_rounds->voting_rounds[voting_rounds->round_count - 1].voting_option_count))
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: voted option in replication progress is not valid [%d != %d]", progress->voted_option_index, voting_rounds->round_count);
                    restart_voting_round = true;
                }
                else
                {
                    bool session_parameters_valid =
                        group_session_parameters->m_parameters.map.get_allowed() &&
                        group_session_parameters->m_parameters.matchmaking_game_configuration.get_allowed() &&
                        hopper_uses_game_variants() == group_session_parameters->m_parameters.game_variant.get_allowed() &&
                        hopper_uses_map_variants() == group_session_parameters->m_parameters.map_variant.get_allowed();
                    if (!session_parameters_valid)
                    {
                        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: session parameter state is invalid for loading stage [state %d]", progress->state);
                        restart_voting_round = true;
                    }
                    else
                    {
                        s_network_session_parameter_matchmaking_voting_option const * current_voting_option = &voting_rounds->voting_rounds[voting_rounds->round_count - 1].voting_options[progress->voted_option_index];
                        s_game_set_entry const * game_set_entry = multiplayer_game_hopper_get_game_set_entry_by_voting_option(current_voting_option, NULL);
                        if (game_set_entry == NULL)
                        {
                            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: failed to get game set entry for current voted option [state %d]", progress->state);
                            restart_voting_round = true;
                        }
                        else
                        {
                            if (!game_configuration_session_parameter_matches_game_set(game_set_entry))
                            {
                                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: game configuration session parameter doesn't match game set [state %d]", progress->state);
                                restart_voting_round = true;
                            }
                            if (!map_session_parameter_matches_game_set(game_set_entry))
                            {
                                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: map session parameter doesn't match game set [state %d]", progress->state);
                                restart_voting_round = true;
                            }
                            if (!game_variant_session_parameter_matches_game_set(&game_set_entry->game_variant_file))
                            {
                                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: game variant session parameter doesn't match game set [state %d]", progress->state);
                                restart_voting_round = true;
                            }
                            if (!map_variant_session_parameter_matches_game_set(&game_set_entry->map_variant_file))
                            {
                                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: map variant session parameter doesn't match game set [state %d]", progress->state);
                                restart_voting_round = true;
                            }
                        }
                    }
                }
            }

            if (!restart_voting_round)
            {
                s_network_session_parameter_matchmaking_voting_results const * voting_results = NULL;
                if (group_session_parameters->m_parameters.matchmaking_voting_results.get_allowed())
                {
                    voting_results = group_session_parameters->m_parameters.matchmaking_voting_results.get();
                }
                if (voting_results == NULL)
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: current voting results are not set in session parameter");
                    restart_voting_round = true;
                }
                else if (voting_results->round_index != expected_round_index)
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: current voting results don't match [%d != %d]", progress->voting_round, expected_round_index);
                    restart_voting_round = true;
                }
            }

            if (restart_voting_round)
            {
                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: resetting current voting round [%d]", expected_round_index);
                initialize_replicated_progress_for_voting_round(expected_round_index, progress);

                // the old votes no longer apply, so everyone gets to vote again
                {
                    s_network_session_parameter_matchmaking_voting_results voting_results;
                    memset(&voting_results, 0, sizeof(voting_results));
                    initialize_voting_results_for_voting_round(expected_round_index, &voting_results);
                    group_session_parameters->m_parameters.matchmaking_voting_results.set(&voting_results);
                }
            }
            else
            {
                generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: all is well, clearing timer for round [%d]", expected_round_index);
                reset_replicated_progress_timer(progress);
            }

            // the descriptions are built by the host, so they always need to be rebuilt
            {
                s_network_session_parameter_matchmaking_voting_descriptions voting_descriptions;
                memset(&voting_descriptions, 0, sizeof(voting_descriptions));
                initialize_voting_descriptions_for_voting_round(expected_round_index, &voting_rounds->voting_rounds[expected_round_index], hopper_get_game_type(), &voting_descriptions);
                group_session_parameters->m_parameters.matchmaking_voting_description.set(&voting_descriptions);
            }
        }
    }

    m_flags.set(_matchmaking_prepare_map_host_bit, true);
}

void c_life_cycle_state_handler_matchmaking_prepare_map::get_replicated_progress(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();

    memset(progress, 0, sizeof(*progress));
    if (group_session_parameters->m_parameters.matchmaking_progress.get_allowed())
    {
        s_replicated_life_cycle_matchmaking_progress const * replicated_progress = group_session_parameters->m_parameters.matchmaking_progress.get();
        if (replicated_progress->progress_type == _life_cycle_matchmaking_progress_configuring_match)
        {
            *progress = replicated_progress->configuring_match;
        }
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::set_replicated_progress(s_replicated_life_cycle_matchmaking_progress_configuring_match const * progress)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_replicated_life_cycle_matchmaking_progress replicated_progress;

    assert_tag_debug_untracked_jul_11_2011(711, group_session->is_host());

    memset(&replicated_progress, 0, sizeof(replicated_progress));
    replicated_progress.progress_type = _life_cycle_matchmaking_progress_configuring_match;
    replicated_progress.configuring_match = *progress;
    group_session_parameters->m_parameters.matchmaking_progress.set(&replicated_progress);
}

void c_life_cycle_state_handler_matchmaking_prepare_map::start_next_voting_round(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_network_session_parameter_matchmaking_voting_rounds matchmaking_voting_rounds;
    s_hopper_voting_configuration const * voting_configuration = &group_session_parameters->m_parameters.matchmaking_hopper.get()->voting_configuration;
    s_multiplayer_game_hopper_voting_round_selection_configuration round_selection_configuration;

    memset(&matchmaking_voting_rounds, 0, sizeof(matchmaking_voting_rounds));
    if (group_session_parameters->m_parameters.matchmaking_voting_rounds.get_allowed())
    {
        matchmaking_voting_rounds = *group_session_parameters->m_parameters.matchmaking_voting_rounds.get();
    }

    // the next round is picked for the participants that the match was set up with
    {
        game_machine_options const * machine_options = NULL;
        game_player_options const * player_options = NULL;
        group_session_parameters->m_parameters.initial_participants.get(&machine_options, &player_options);
        assert_tag_debug_untracked_jul_11_2011(748, machine_options);
        assert_tag_debug_untracked_jul_11_2011(749, player_options);

        round_selection_configuration.available_map_mask = group_session_membership->get_available_map_mask();
        long initial_player_count = 0;
        long initial_minimum_skill_level = 50;
        long initial_maximum_skill_level = 1;

        for (long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            if (player_options[player_index].valid)
            {
                initial_player_count++;
                initial_minimum_skill_level = CEILING(initial_minimum_skill_level, player_options[player_index].configuration.host.skill_level);
                initial_maximum_skill_level = MAX(initial_maximum_skill_level, player_options[player_index].configuration.host.skill_level);
            }
        }
        assert_tag_debug_untracked_jul_11_2011(776, initial_maximum_skill_level >= initial_minimum_skill_level);

        round_selection_configuration.player_count = initial_player_count;
        round_selection_configuration.minimum_skill_level = initial_minimum_skill_level;
        round_selection_configuration.maximum_skill_level = initial_maximum_skill_level;
    }

    if (!multiplayer_game_hoppers_pick_next_voting_round(voting_configuration, &round_selection_configuration, &matchmaking_voting_rounds))
    {
        generate_event(_event_error, "networking:logic:life_cycle:matchmaking_prepare_map: failed to pick next voting round, disbanding");
        c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_failed_to_pick_voting_round);
    }
    else
    {
        long round_index = matchmaking_voting_rounds.round_count - 1;
        s_network_session_parameter_matchmaking_voting_results voting_results;

        assert_tag_debug_untracked_jul_11_2011(797, round_index >= 0);
        assert_tag_debug_untracked_jul_11_2011(798, multiplayer_game_hopper_voting_round_valid_for_game_set(&matchmaking_voting_rounds.voting_rounds[round_index]));
        assert_tag_debug_untracked_jul_11_2011(802, multiplayer_game_hopper_voting_rounds_valid_for_current_hopper(&matchmaking_voting_rounds));

        group_session_parameters->m_parameters.matchmaking_voting_rounds.set(&matchmaking_voting_rounds);
        initialize_replicated_progress_for_voting_round(round_index, progress);

        initialize_voting_results_for_voting_round(round_index, &voting_results);
        group_session_parameters->m_parameters.matchmaking_voting_results.set(&voting_results);

        s_network_session_parameter_matchmaking_voting_descriptions voting_descriptions;
        initialize_voting_descriptions_for_voting_round(round_index, &matchmaking_voting_rounds.voting_rounds[round_index], hopper_get_game_type(), &voting_descriptions);
        group_session_parameters->m_parameters.matchmaking_voting_description.set(&voting_descriptions);
    }

    if (c_life_cycle_helpers::session_get_life_cycle_mode(group_session) == _life_cycle_mode_active)
    {
        assert_tag_debug_untracked_jul_11_2011(836, group_session_parameters->m_parameters.matchmaking_voting_description.get_allowed());
        assert_tag_debug_untracked_jul_11_2011(837, group_session_parameters->m_parameters.matchmaking_voting_rounds.get_allowed());
        assert_tag_debug_untracked_jul_11_2011(838, group_session_parameters->m_parameters.matchmaking_voting_results.get_allowed());
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::initialize_replicated_progress_for_voting_round(long round_index, s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();
    s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

    memset(progress, 0, sizeof(*progress));
    progress->state = _matchmaking_configuring_match_voting;
    progress->voting_round = round_index;
    progress->countdown_timer = hopper->voting_configuration.voting_time_seconds + 1;
    m_countdown_start_time = network_time_get();
}

void c_life_cycle_state_handler_matchmaking_prepare_map::reset_replicated_progress_timer(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();
    s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

    progress->countdown_timer = hopper->voting_configuration.voting_time_seconds + 1;
    m_countdown_start_time = network_time_get();
}

void c_life_cycle_state_handler_matchmaking_prepare_map::initialize_voting_results_for_voting_round(long round_index, s_network_session_parameter_matchmaking_voting_results * voting_results)
{
    memset(voting_results, 0, sizeof(*voting_results));
    voting_results->round_index = round_index;
}

void c_life_cycle_state_handler_matchmaking_prepare_map::initialize_voting_descriptions_for_voting_round(
    long round_index,
    s_network_session_parameter_matchmaking_voting_round const * voting_round,
    e_hopper_game_type game_type,
    s_network_session_parameter_matchmaking_voting_descriptions * voting_descriptions)
{
    if (!multiplayer_game_hoppers_build_voting_descriptions_from_voting_round(round_index, voting_round, game_type, voting_descriptions))
    {
        generate_event(_event_error, "networking:logic:life_cycle:matchmaking_prepare_map: failed to build descriptions for voting round, disbanding");
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_voting(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_network_session_parameter_matchmaking_voting_rounds const * voting_rounds;
    s_network_session_parameter_matchmaking_voting_round const * current_round = NULL;
    s_network_session_parameter_matchmaking_voting_option const * first_voting_option;
    s_network_session_parameter_matchmaking_voting_results const * voting_results;

    assert_tag_debug_untracked_jul_11_2011(914, progress->state == _matchmaking_configuring_match_voting);

    voting_rounds = group_session_parameters->m_parameters.matchmaking_voting_rounds.get();
    first_voting_option = NULL;
    assert_tag_debug_untracked_jul_11_2011(922, voting_rounds);
    assert_tag_debug_untracked_jul_11_2011(923, voting_rounds->round_count > 0);
    current_round = &voting_rounds->voting_rounds[voting_rounds->round_count - 1];
    assert_tag_debug_untracked_jul_11_2011(926, current_round->voting_option_count > 0);

    // start loading the first option while the vote is still in progress
    first_voting_option = &current_round->voting_options[0];
    update_option_loading(progress, first_voting_option);

    voting_results = NULL;
    if (group_session_parameters->m_parameters.matchmaking_voting_results.get_allowed())
    {
        voting_results = group_session_parameters->m_parameters.matchmaking_voting_results.get();
    }
    if (voting_results != NULL && voting_results->round_index == progress->voting_round)
    {
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        s_network_session_parameter_matchmaking_voting_results new_voting_results = *voting_results;

        for (long peer_index = 0; peer_index < k_network_maximum_machines_per_session; peer_index++)
        {
            if (!group_session_membership->is_peer_valid(peer_index))
            {
                new_voting_results.peer_voted_flags.set(peer_index, false);
                new_voting_results.peer_voting_results[peer_index].vote_flags.clear();
            }
        }
        group_session_parameters->m_parameters.matchmaking_voting_results.set(&new_voting_results);
    }

    if (current_round->voting_option_count == 1 && !current_round->veto_option_available)
    {
        progress->state = _matchmaking_configuring_match_loading_majority;
        progress->voted_option_index = 0;
    }
    else
    {
        s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

        progress->countdown_timer = int_max<long>(0, hopper->voting_configuration.voting_time_seconds + 1 - network_time_since(m_countdown_start_time) / 1000);
        if (progress->countdown_timer == 0)
        {
            s_static_array<unsigned long, 4> vote_counts;
            bool voting_results_success = get_session_voting_results(progress->state, false, progress->voting_round, &vote_counts);
            long winning_option_index = 0;
            unsigned long winning_vote_count = 0;

            assert_tag_debug_untracked_jul_11_2011(986, voting_results_success);
            progress->state = _matchmaking_configuring_match_loading_no_majority;
            for (long option_index = 0; option_index < current_round->voting_option_count; option_index++)
            {
                if (vote_counts[option_index] > winning_vote_count)
                {
                    winning_option_index = option_index;
                    winning_vote_count = vote_counts[option_index];
                }
            }

            if (current_round->veto_option_available && vote_counts[current_round->voting_option_count] > winning_vote_count)
            {
                progress->state = _matchmaking_configuring_match_vetoed_countdown;
            }
            else
            {
                progress->state = _matchmaking_configuring_match_loading_majority;
                progress->voted_option_index = winning_option_index;
            }
        }
    }

    if (progress->state != _matchmaking_configuring_match_voting)
    {
        switch (progress->state)
        {
        case _matchmaking_configuring_match_loading_no_majority:
        case _matchmaking_configuring_match_loading_majority:
            m_loading_start_time = network_time_get();
            break;
        case _matchmaking_configuring_match_vetoed_countdown:
            m_countdown_start_time = network_time_get();
            break;
        }
    }
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_loading(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_network_session_parameter_matchmaking_voting_rounds const * voting_rounds = group_session_parameters->m_parameters.matchmaking_voting_rounds.get();
    s_network_session_parameter_matchmaking_voting_option const * loading_option = NULL;
    s_network_session_parameter_matchmaking_voting_round const * current_round = NULL;
    long seconds_since_loading_started = network_time_since(m_loading_start_time) / 1000;

    assert_tag_debug_untracked_jul_11_2011(1046, progress->state == _matchmaking_configuring_match_loading_no_majority || progress->state == _matchmaking_configuring_match_loading_majority);
    assert_tag_debug_untracked_jul_11_2011(1050, voting_rounds);
    assert_tag_debug_untracked_jul_11_2011(1051, voting_rounds->round_count > 0);
    current_round = &voting_rounds->voting_rounds[voting_rounds->round_count - 1];
    assert_tag_debug_untracked_jul_11_2011(1054, VALID_INDEX(progress->voted_option_index, current_round->voting_option_count));
    loading_option = &current_round->voting_options[progress->voted_option_index];
    update_option_loading(progress, loading_option);

    if (seconds_since_loading_started > get_network_configuration().sub_0470_group.sub_0494.m_u32_04B8)
    {
        c_flags<long, unsigned long, 16> failed_peer_flags;
        e_matchmaking_load_failure_type load_failure_type = get_load_failure(&failed_peer_flags);
        if (load_failure_type != _matchmaking_load_failure_none)
        {
            s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

            generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: peers '%s' failed to load [reason %d]", failed_peer_flags.to_string().get_string(), load_failure_type);
            if (hopper->voting_configuration.number_of_allowed_load_failures > 0 && voting_rounds->load_failure_count < hopper->voting_configuration.number_of_allowed_load_failures)
            {
                s_network_session_parameter_matchmaking_voting_rounds new_voting_rounds = *voting_rounds;
                s_network_session_parameter_matchmaking_load_failure load_failure;

                memset(&load_failure, 0, sizeof(load_failure));
                load_failure.voting_option = *loading_option;
                load_failure.failure_type = load_failure_type;
                load_failure.veto_option_available = current_round->veto_option_available;
                new_voting_rounds.load_failures[voting_rounds->load_failure_count] = load_failure;
                new_voting_rounds.load_failure_count++;
                group_session_parameters->m_parameters.matchmaking_voting_rounds.set(&new_voting_rounds);
                progress->state = _matchmaking_configuring_match_load_failure_countdown;
                m_countdown_start_time = network_time_get();
            }
            else if (load_failure_type == _matchmaking_load_failure_game_variant || load_failure_type == _matchmaking_load_failure_map_variant)
            {
                generate_event(_event_error, "networking:logic:life_cycle:matchmaking_prepare_map: failed to load [%d], ran out of load failures, we are cooked", load_failure_type);
                c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_out_of_load_failures);
            }
            else if (load_failure_type == _matchmaking_load_failure_map)
            {
                c_network_session_membership const * group_session_membership = group_session->get_session_membership();
                bool all_peers_failed_to_load = true;

                for (long peer_index = group_session_membership->get_first_peer(); peer_index != NONE; peer_index = group_session_membership->get_next_peer(peer_index))
                {
                    if (!failed_peer_flags.test(peer_index))
                    {
                        all_peers_failed_to_load = false;
                        break;
                    }
                }

                if (all_peers_failed_to_load)
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: all peers failed to load the map, we are cooked", load_failure_type);
                    c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_all_peers_failed_to_load_map);
                }
                else if (failed_peer_flags.test(group_session_membership->local_peer_index()))
                {
                    group_session->host_boot_machine(group_session_membership->local_peer_index(), _network_session_boot_reason_2);
                    group_session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
                    c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_host_failed_to_load_map);
                }
                else
                {
                    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: kicking peers until we can load the map");
                    for (long peer_index = group_session_membership->get_first_peer(); peer_index != NONE; peer_index = group_session_membership->get_next_peer(peer_index))
                    {
                        if (failed_peer_flags.test(peer_index))
                        {
                            group_session->host_boot_machine(peer_index, _network_session_boot_reason_2);
                        }
                    }
                }
            }
        }

        if (progress->map_load_progress == 100)
        {
            m_countdown_start_time = network_time_get();
            c_life_cycle_state_handler_start_game::setup_initial_participants_fireteams(group_session, true);
            progress->state = _matchmaking_configuring_match_countdown;
        }
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_countdown(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();

    if (group_session->is_host())
    {
        switch (progress->state)
        {
        case _matchmaking_configuring_match_vetoed_countdown:
        case _matchmaking_configuring_match_load_failure_countdown:
        case _matchmaking_configuring_match_countdown:
            progress->countdown_timer = int_max<long>(0, get_network_configuration().sub_0470_group.sub_0494.m_u32_04BC + 1 - network_time_since(m_countdown_start_time) / 1000);
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1199, "unknown progress state");
            break;
        }

        if (progress->countdown_timer == 0)
        {
            switch (progress->state)
            {
            case _matchmaking_configuring_match_vetoed_countdown:
                generate_event(_event_message, "networking:logic:life-cycle:matchmaking_prepare_map: countdown is 0, starting next voting round [after veto]");
                start_next_voting_round(progress);
                break;
            case _matchmaking_configuring_match_load_failure_countdown:
                generate_event(_event_message, "networking:logic:life-cycle:matchmaking_prepare_map: countdown is 0, starting next voting round [after load failure]");
                start_next_voting_round(progress);
                break;
            case _matchmaking_configuring_match_countdown:
                generate_event(_event_message, "networking:logic:life-cycle:matchmaking_prepare_map: countdown is 0, moving to in game [progress state %d]", progress->state);
                {
                    t_network_session_parameter_mask variant_parameter_mask(0);
                    variant_parameter_mask.set(_network_session_parameter_17, true);
                    variant_parameter_mask.set(_network_session_parameter_18, true);
                    if (group_session_parameters->parameters_transmitted_to_peers(variant_parameter_mask))
                    {
                        group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_in_match);
                    }
                    else
                    {
                        generate_event(_event_warning, "networking:logic:life-cycle:matchmaking_prepare_map: countdown is 0, but game & map variants are still pending in session parameter layer, holding here until they're all in the message queue.");
                    }
                }
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(1242, "unknown progress state");
                break;
            }
        }
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_option_loading(
    s_replicated_life_cycle_matchmaking_progress_configuring_match * progress,
    s_network_session_parameter_matchmaking_voting_option const * voting_option)
{
    s_game_set_entry const * game_set = multiplayer_game_hopper_get_game_set_entry_by_voting_option(voting_option, NULL);

    assert_tag_debug_untracked_jul_11_2011(1257, game_set);
    update_game_configuration(game_set);
    update_map(game_set);
    update_game_variant_download(&game_set->game_variant_file);
    update_map_variant_download(&game_set->map_variant_file, (e_map_id)game_set->unknown44);
    update_loading_progress(progress);
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_game_configuration(s_game_set_entry const * game_set_entry)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();

    if (game_set_entry->campaign_options_valid)
    {
        group_session_parameters->m_parameters.campaign_difficulty.set((e_campaign_difficulty_level const *)&game_set_entry->unknown20);
        group_session_parameters->m_parameters.campaign_active_skulls.set((c_flags<e_game_skulls, unsigned long, k_game_skulls_count> const *)&game_set_entry->unknown28);
    }
    else
    {
        if (group_session_parameters->m_parameters.campaign_difficulty.get_allowed())
        {
            group_session_parameters->clear_parameter(_network_session_parameter_13);
        }
        if (group_session_parameters->m_parameters.campaign_active_skulls.get_allowed())
        {
            group_session_parameters->clear_parameter(_network_session_parameter_14);
        }
    }

    s_network_session_parameter_matchmaking_game_configuration game_configuration;
    memset(&game_configuration, 0, sizeof(game_configuration));
    game_configuration.flags.set(_matchmaking_game_configuration_auto_film_upload_bit, m_flags.test(_matchmaking_prepare_map_auto_film_upload_bit));
    game_configuration.game_configuration = *(s_game_set_replicated_data const *)&game_set_entry->padding2C;
    group_session_parameters->m_parameters.matchmaking_game_configuration.set(&game_configuration);
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_map(s_game_set_entry const * game_set_entry)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    bool map_valid = true;
    s_network_session_parameter_map session_map;

    memset(&session_map, 0, sizeof(session_map));
    if (map_valid)
    {
        s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

        session_map.campaign_id = hopper->game_type == _hopper_game_type_2 ? _campaign_id_default : k_campaign_id_none;
        session_map.map_id = (e_map_id)game_set_entry->unknown44;
        levels_get_path(session_map.campaign_id, session_map.map_id, session_map.scenario_path, sizeof(session_map.scenario_path));
        group_session_parameters->m_parameters.map.set(&session_map);
        assert_tag_debug_untracked_jul_11_2011(1335, map_session_parameter_matches_game_set(game_set_entry));
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_game_variant_download(s_game_set_file const * game_variant_file)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();

    if (!hopper_uses_game_variants())
    {
        assert_tag_debug_untracked_jul_11_2011(1350, !game_variant_file->valid);
        if (group_session_parameters->m_parameters.game_variant.get_allowed())
        {
            group_session_parameters->clear_parameter(_network_session_parameter_17);
        }
        m_flags.set(_matchmaking_prepare_map_game_variant_failed_bit, false);
        m_flags.set(_matchmaking_prepare_map_game_variant_ready_bit, true);
    }
    else
    {
        s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

        if (!security_hash_compare((s_network_http_request_hash const *)game_variant_file->hash, &m_game_variant_hash))
        {
            generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: initiating game variant download");
            m_game_variant_hash = *(s_network_http_request_hash const *)game_variant_file->hash;
            multiplayer_game_hopper_request_game_variant(hopper->identifier, *(c_static_string<32> const *)game_variant_file->name, (s_network_http_request_hash const *)game_variant_file->hash);
            m_flags.set(_matchmaking_prepare_map_game_variant_downloading_bit, true);
            m_flags.set(_matchmaking_prepare_map_game_variant_failed_bit, false);
            m_flags.set(_matchmaking_prepare_map_game_variant_ready_bit, false);
        }

        if (m_flags.test(_matchmaking_prepare_map_game_variant_downloading_bit))
        {
            e_network_file_load_status game_variant_load_status = multiplayer_game_hopper_game_variant_load_status();
            bool load_failed = false;
            bool load_completed = false;

            assert_tag_debug_untracked_jul_11_2011(1387, game_variant_load_status != _network_file_load_none);
            if (game_variant_load_status == _network_file_load_in_progress)
            {
                // the game variant is still downloading
            }
            else if (game_variant_load_status == _network_files_load_complete)
            {
                c_game_variant const * game_variant = multiplayer_game_hopper_get_current_game_variant();
                bool variant_has_teams = game_engine_variant_has_teams(game_variant);

                if (hopper->flags.test(_network_session_matchmaking_hopper_team_game_bit) != variant_has_teams)
                {
                    generate_event(
                        _event_error,
                        "networking:logic:life_cycle:matchmaking_prepare_map: team mismatch in hopper settings vs. game variant '%S', WTF? [HOPPER %s != VARIANT %s]",
                        game_variant->get_active_variant()->get_name(),
                        hopper->flags.test(_network_session_matchmaking_hopper_team_game_bit) ? "YES" : "NO",
                        variant_has_teams ? "YES" : "NO");
                    load_failed = true;
                }
                else if (!group_session_parameters->m_parameters.game_variant.set(game_variant))
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: failed to set game variant '%S'", game_variant->get_active_variant()->get_name());
                    load_failed = true;
                }
                else
                {
                    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: game variant '%S' now ready", game_variant->get_active_variant()->get_name());
                    assert_tag_debug_untracked_jul_11_2011(1419, game_variant_session_parameter_matches_game_set(game_variant_file));
                    load_completed = true;
                }
            }
            else
            {
                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: game variant load status %d failed", game_variant_load_status);
                load_failed = true;
            }

            if (load_failed)
            {
                m_flags.set(_matchmaking_prepare_map_game_variant_failed_bit, true);
                m_flags.set(_matchmaking_prepare_map_game_variant_downloading_bit, false);
            }
            else if (load_completed)
            {
                m_flags.set(_matchmaking_prepare_map_game_variant_ready_bit, true);
                m_flags.set(_matchmaking_prepare_map_game_variant_downloading_bit, false);
            }
        }
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_map_variant_download(s_game_set_file const * map_variant_file, e_map_id map_id)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();

    if (!hopper_uses_map_variants())
    {
        assert_tag_debug_untracked_jul_11_2011(1458, !map_variant_file->valid);
        if (group_session_parameters->m_parameters.map_variant.get_allowed())
        {
            group_session_parameters->clear_parameter(_network_session_parameter_18);
        }
        m_flags.set(_matchmaking_prepare_map_map_variant_failed_bit, false);
        m_flags.set(_matchmaking_prepare_map_map_variant_ready_bit, true);
    }
    else
    {
        s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

        if (!security_hash_compare((s_network_http_request_hash const *)map_variant_file->hash, &m_map_variant_hash))
        {
            generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: initiating map variant download");
            m_map_variant_hash = *(s_network_http_request_hash const *)map_variant_file->hash;
            multiplayer_game_hopper_request_map_variant(hopper->identifier, *(c_static_string<32> const *)map_variant_file->name, (s_network_http_request_hash const *)map_variant_file->hash);
            m_flags.set(_matchmaking_prepare_map_map_variant_downloading_bit, true);
            m_flags.set(_matchmaking_prepare_map_map_variant_failed_bit, false);
            m_flags.set(_matchmaking_prepare_map_map_variant_ready_bit, false);
        }

        if (m_flags.test(_matchmaking_prepare_map_map_variant_downloading_bit))
        {
            e_network_file_load_status map_variant_load_status = multiplayer_game_hopper_map_variant_load_status();
            bool load_failed = false;
            bool load_completed = false;

            assert_tag_debug_untracked_jul_11_2011(1495, map_variant_load_status != _network_file_load_none);
            if (map_variant_load_status == _network_file_load_in_progress)
            {
                // the map variant is still downloading
            }
            else if (map_variant_load_status == _network_files_load_complete)
            {
                c_map_variant const * map_variant = multiplayer_game_hopper_get_current_map_variant();

                if (!group_session_parameters->m_parameters.map_variant.set(map_variant))
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: failed to set map variant");
                    load_failed = true;
                }
                else if (map_variant->get_map_id() != map_id)
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: expected map id mismatch on map variant [%d != %d]", map_variant->get_map_id(), map_id);
                    load_failed = true;
                }
                else
                {
                    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: map variant '%S' now ready", map_variant->get_name());
                    assert_tag_debug_untracked_jul_11_2011(1524, map_variant_session_parameter_matches_game_set(map_variant_file));
                    load_completed = true;
                }
            }
            else
            {
                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_prepare_map: map variant load status %d failed", map_variant_load_status);
                load_failed = true;
            }

            if (load_failed)
            {
                m_flags.set(_matchmaking_prepare_map_map_variant_failed_bit, true);
                m_flags.set(_matchmaking_prepare_map_map_variant_downloading_bit, false);
            }
            else if (load_completed)
            {
                m_flags.set(_matchmaking_prepare_map_map_variant_ready_bit, true);
                m_flags.set(_matchmaking_prepare_map_map_variant_downloading_bit, false);
            }
        }
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_loading_progress(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    long minimum_load_percentage = 0;
    c_flags<long, unsigned long, 16> failed_peer_flags;
    e_network_session_map_status map_status = _network_session_map_status_none;
    bool game_variant_loaded = false;
    bool map_variant_loaded = false;

    get_map_loading_progress(&map_status, &minimum_load_percentage, &failed_peer_flags);
    get_game_variant_loading_progress(&game_variant_loaded);
    get_map_variant_loading_progress(&map_variant_loaded);
    assert_tag_debug_untracked_jul_11_2011(1566, IN_RANGE_INCLUSIVE(minimum_load_percentage, 0, 100));
    if (minimum_load_percentage == 100 && (!game_variant_loaded || !map_variant_loaded))
    {
        minimum_load_percentage = 99;
    }
    progress->map_load_progress = minimum_load_percentage;
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_friends_leaderboard_query(bool force_query)
{
    if (!m_flags.test(_matchmaking_prepare_map_friends_leaderboard_queried_bit))
    {
        s_replicated_life_cycle_matchmaking_progress_configuring_match progress;

        get_replicated_progress(&progress);
        if (progress.state == _matchmaking_configuring_match_countdown || force_query)
        {
            c_life_cycle_state_manager * manager = get_manager();
            c_network_session const * group_session = manager->get_group_session();
            c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();

            if (group_session_parameters->m_parameters.matchmaking_hopper.get_allowed() && group_session_parameters->m_parameters.matchmaking_game_configuration.get_allowed())
            {
                s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();
                s_network_session_parameter_matchmaking_game_configuration const * game_configuration = group_session_parameters->m_parameters.matchmaking_game_configuration.get();

                if (hopper->flags.test(_network_session_matchmaking_hopper_high_score_leaderboard_bit))
                {
                    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: querying friends leaderboards xlast %d column %d", hopper->xlast_index, game_configuration->game_configuration.leaderboard_column_index);
                    network_friends_leaderboard_query(hopper->xlast_index, game_configuration->game_configuration.leaderboard_column_index);
                }
                else
                {
                    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_prepare_map: hopper doesn't have friends leaderboards enabled, no query for you");
                }
                m_flags.set(_matchmaking_prepare_map_friends_leaderboard_queried_bit, true);
            }
        }
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_matchmaking_quality_voting(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    if (posse_session->is_host())
    {
        s_life_cycle_matchmaking_progress progress;

        get_progress(&progress);
        if (progress.progress_type == _life_cycle_matchmaking_progress_configuring_match &&
            progress.configuring_match.flags.test(_life_cycle_matchmaking_progress_configuring_match_flag_0) &&
            progress.configuring_match.flags.test(_life_cycle_matchmaking_progress_configuring_match_flag_1))
        {
            c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();
            s_matchmaking_quality_voting_round quality_voting_round;

            memset(&quality_voting_round, 0, sizeof(quality_voting_round));
            quality_voting_round.voting_descriptions = progress.configuring_match.voting_descriptions;
            quality_voting_round.vote_counts = progress.configuring_match.vote_counts;
            quality_voting_round.voted_option_index = progress.configuring_match.configuring_progress.voted_option_index;
            if (progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_load_failure_countdown)
            {
                quality_voting_round.encountered_load_failure = true;
            }
            matchmaking_quality->set_voting_round(progress.configuring_match.configuring_progress.voting_round, &quality_voting_round);
        }
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::get_map_loading_progress(
    e_network_session_map_status * map_status,
    long * minimum_load_percentage,
    c_flags<long, unsigned long, 16> * failed_peers) const
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();
    s_network_session_parameter_map const * current_map = group_session_parameters->m_parameters.map.get();

    assert_tag_debug_untracked_jul_11_2011(1675, current_map);
    if (current_map->scenario_path[0] == '\0')
    {
        *map_status = _network_session_map_status_failed;
        failed_peers->set_all();
    }
    else
    {
        *map_status = network_session_get_map_precache_status(group_session, current_map->map_id, minimum_load_percentage, NULL, failed_peers);
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::get_game_variant_loading_progress(bool * game_variant_loaded) const
{
    *game_variant_loaded = false;
    if (m_flags.test(_matchmaking_prepare_map_game_variant_ready_bit))
    {
        if (!hopper_uses_game_variants())
        {
            *game_variant_loaded = true;
        }
        else
        {
            c_life_cycle_state_manager * manager = get_manager();
            c_network_session const * group_session = manager->get_group_session();
            c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();

            *game_variant_loaded = group_session_parameters->parameter_transmitted_to_peers(_network_session_parameter_17);
        }
    }
}

void c_life_cycle_state_handler_matchmaking_prepare_map::get_map_variant_loading_progress(bool * map_variant_loaded) const
{
    *map_variant_loaded = false;
    if (m_flags.test(_matchmaking_prepare_map_map_variant_ready_bit))
    {
        if (!hopper_uses_map_variants())
        {
            *map_variant_loaded = true;
        }
        else
        {
            c_life_cycle_state_manager * manager = get_manager();
            c_network_session const * group_session = manager->get_group_session();
            c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();

            *map_variant_loaded = group_session_parameters->parameter_transmitted_to_peers(_network_session_parameter_18);
        }
    }
}

e_matchmaking_load_failure_type c_life_cycle_state_handler_matchmaking_prepare_map::get_load_failure(c_flags<long, unsigned long, 16> * failed_peers) const
{
    e_matchmaking_load_failure_type load_failure_type = _matchmaking_load_failure_none;

    failed_peers->clear();
    if (load_failure_type == _matchmaking_load_failure_none)
    {
        e_network_session_map_status map_status;
        long load_percentage;
        c_flags<long, unsigned long, 16> map_failed_peers;

        get_map_loading_progress(&map_status, &load_percentage, &map_failed_peers);
        if (map_status == _network_session_map_status_failed)
        {
            load_failure_type = _matchmaking_load_failure_map;
            *failed_peers = map_failed_peers;
        }
    }
    if (load_failure_type == _matchmaking_load_failure_none && m_flags.test(_matchmaking_prepare_map_game_variant_failed_bit))
    {
        load_failure_type = _matchmaking_load_failure_game_variant;
    }
    if (load_failure_type == _matchmaking_load_failure_none && m_flags.test(_matchmaking_prepare_map_map_variant_failed_bit))
    {
        load_failure_type = _matchmaking_load_failure_map_variant;
    }

    return load_failure_type;
}

bool c_life_cycle_state_handler_matchmaking_prepare_map::get_session_voting_results(
    e_matchmaking_configuring_match_state state,
    bool hide_votes,
    long round_index,
    s_static_array<unsigned long, 4> * vote_counts) const
{
    bool success = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_hopper_voting_configuration const * voting_configuration = &group_session_parameters->m_parameters.matchmaking_hopper.get()->voting_configuration;
    s_network_session_parameter_matchmaking_voting_results const * voting_results = NULL;

    vote_counts->set_all(0);
    if (group_session_parameters->m_parameters.matchmaking_voting_results.get_allowed())
    {
        voting_results = group_session_parameters->m_parameters.matchmaking_voting_results.get();
    }
    if (voting_results != NULL && voting_results->round_index == round_index)
    {
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        bool local_votes_only = false;

        if (!voting_configuration->flags.test(_hopper_voting_configuration_votes_required_bit) && hide_votes && state == _matchmaking_configuring_match_voting)
        {
            local_votes_only = true;
        }

        for (long peer_index = group_session_membership->get_first_peer(); peer_index != NONE; peer_index = group_session_membership->get_next_peer(peer_index))
        {
            bool peer_vote_handled = false;

            if (local_votes_only && peer_index != group_session_membership->local_peer_index())
            {
                peer_vote_handled = true;
            }
            else if (voting_results->peer_voted_flags.test(peer_index))
            {
                for (unsigned long vote_index = 0; vote_index < voting_results->peer_voting_results[peer_index].vote_flags.k_maximum_flag_count; vote_index++)
                {
                    if (voting_results->peer_voting_results[peer_index].vote_flags.test(vote_index))
                    {
                        (*vote_counts)[static_cast<long>(vote_index)] += group_session_membership->get_peer(peer_index)->player_count;
                        peer_vote_handled = true;
                    }
                }
            }

            if (!peer_vote_handled)
            {
                e_matchmaking_voting_system voting_system = multiplayer_game_hopper_get_voting_system();
                switch (voting_system)
                {
                case _matchmaking_voting_system_1:
                    (*vote_counts)[0] += group_session_membership->get_peer(peer_index)->player_count;
                    break;
                }
            }
        }
        success = true;
    }

    return success;
}

bool c_life_cycle_state_handler_matchmaking_prepare_map::game_configuration_session_parameter_matches_game_set(s_game_set_entry const * game_set_entry)
{
    bool result = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();

    if (group_session_parameters->m_parameters.matchmaking_game_configuration.get_allowed())
    {
        s_network_session_parameter_matchmaking_game_configuration const * matchmaking_game_configuration = group_session_parameters->m_parameters.matchmaking_game_configuration.get();
        if (memcmp(&game_set_entry->padding2C, &matchmaking_game_configuration->game_configuration, sizeof(matchmaking_game_configuration->game_configuration)) == 0)
        {
            result = true;
        }
    }

    return result;
}

bool c_life_cycle_state_handler_matchmaking_prepare_map::map_session_parameter_matches_game_set(s_game_set_entry const * game_set_entry)
{
    bool result = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();
    s_network_session_parameter_map const * map = NULL;

    if (group_session_parameters->m_parameters.map.get_allowed())
    {
        map = group_session_parameters->m_parameters.map.get();
    }
    if (map != NULL && map->map_id == (e_map_id)game_set_entry->unknown44)
    {
        result = true;
    }

    return result;
}

bool c_life_cycle_state_handler_matchmaking_prepare_map::game_variant_session_parameter_matches_game_set(s_game_set_file const * game_set_file)
{
    bool result = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();
    c_game_variant const * game_variant = NULL;

    assert_tag_debug_untracked_jul_11_2011(1927, hopper_uses_game_variants() == game_set_file->valid);
    if (!hopper_uses_game_variants())
    {
        result = !group_session_parameters->m_parameters.game_variant.get_allowed();
    }
    else
    {
        if (group_session_parameters->m_parameters.game_variant.get_allowed())
        {
            game_variant = group_session_parameters->m_parameters.game_variant.get();
        }
        if (game_variant != NULL)
        {
            result = true;
        }
    }

    return result;
}

bool c_life_cycle_state_handler_matchmaking_prepare_map::map_variant_session_parameter_matches_game_set(s_game_set_file const * game_set_file)
{
    bool result = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();
    c_map_variant const * session_map_variant = NULL;

    assert_tag_debug_untracked_jul_11_2011(1959, hopper_uses_map_variants() == game_set_file->valid);
    if (!hopper_uses_map_variants())
    {
        result = !group_session_parameters->m_parameters.map_variant.get_allowed();
    }
    else
    {
        if (group_session_parameters->m_parameters.map_variant.get_allowed())
        {
            session_map_variant = group_session_parameters->m_parameters.map_variant.get();
        }
        if (session_map_variant != NULL)
        {
            result = true;
        }
        else
        {
            result = false;
        }
    }

    return result;
}

bool c_life_cycle_state_handler_matchmaking_prepare_map::hopper_uses_game_variants(void) const
{
    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();

    return multiplayer_game_hopper_game_type_uses_game_variants(hopper_configuration->get_games_game_type());
}

bool c_life_cycle_state_handler_matchmaking_prepare_map::hopper_uses_map_variants(void) const
{
    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();

    return multiplayer_game_hopper_game_type_uses_map_variants(hopper_configuration->get_games_game_type());
}

e_hopper_game_type c_life_cycle_state_handler_matchmaking_prepare_map::hopper_get_game_type(void) const
{
    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();

    return hopper_configuration->get_games_game_type();
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_and_submit_matchmaking_quality(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    if (posse_session->is_host())
    {
        c_network_session * group_session = manager->get_group_session();
        s_network_session_matchmaking_composition composition;
        s_static_array<s_machine_locality, 16> peer_localities;
        t_network_session_matchmaking_composition_build_flags build_flags = network_life_cycle_get_matchmaking_composition_build_flags();
        e_network_session_matchmaking_composition_build_result composition_build_result = network_session_build_matchmaking_composition(build_flags, group_session, _life_cycle_session_type_group, &composition);
        long locality_count = 0;

        if (composition_build_result != _network_session_matchmaking_composition_build_result_success)
        {
            memset(&composition, 0, sizeof(composition));
        }

        // gather the locality of every machine in the group
        {
            c_network_session_membership const * group_session_membership = group_session->get_session_membership();
            for (long peer_index = group_session_membership->get_first_peer(); peer_index != NONE; peer_index = group_session_membership->get_next_peer(peer_index))
            {
                s_network_session_peer const * peer = group_session_membership->get_peer(peer_index);
                peer_localities[locality_count] = peer->locality;
                locality_count++;
            }
        }

        // submit everything that we know about the match we are starting
        {
            c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();
            matchmaking_quality->set_match_start_group_data(&composition.session_properties, locality_count, peer_localities.get_elements());
            matchmaking_quality->submit_to_webstats();
        }
    }
}
