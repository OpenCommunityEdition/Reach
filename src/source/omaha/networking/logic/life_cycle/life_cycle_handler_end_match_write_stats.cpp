#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_end_match_write_stats.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_end_match_write_stats.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\data_mining\data_mine_management.h"
#include "omaha\game\game_lsp_statistics.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\logic\network_lsp_leaderboard.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_managed_session.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\tools\network_webstats.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_end_match_write_stats::initialize(c_life_cycle_state_manager * manager)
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
        _life_cycle_state_end_match_write_stats,
        &parent_flags,
        squad_parameters,
        posse_parameters,
        group_parameters);
}

void c_life_cycle_state_handler_end_match_write_stats::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_end_match_write_stats::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    if (group_session->is_host())
    {
        c_life_cycle_helpers::close_advertised_session(group_session, true);
    }

    if (!m_flags.test(_end_match_write_stats_initiated_bit))
    {
        bool suppress_stat_write = false;
        if (!game_results_ready_for_stats_write())
        {
            generate_event(
                _event_warning,
                "networking:logic:life_cycle:end_match_write_stats: game results not ready for stat write, suppressing stat write");

            suppress_stat_write = true;
        }
        else if (!online_is_connected_to_live())
        {
            generate_event(
                _event_warning,
                "networking:logic:life_cycle:end_match_write_stats: not connected to live, suppressing stat write");

            suppress_stat_write = true;
        }
        m_flags.set(_end_match_write_stats_suppressed_bit, suppress_stat_write);
        m_flags.set(_end_match_write_stats_initiated_bit, true);
    }

    if (!m_flags.test(_end_match_write_stats_completed_bit))
    {
        if (!m_flags.test(_end_match_write_stats_suppressed_bit) && !m_flags.test(_end_match_write_stats_write_completed_bit))
        {
            update_write_stats();
        }
        else if (!m_flags.test(_end_match_write_stats_suppressed_bit) && !m_flags.test(_end_match_write_stats_arena_upload_completed_bit))
        {
            update_arena_stats_submission();
        }
        else if (!m_flags.test(_end_match_write_stats_suppressed_bit) && !m_flags.test(_end_match_write_stats_end_session_completed_bit))
        {
            update_session_end();
        }
        else if (!m_flags.test(_end_match_write_stats_webstats_submitted_bit) && group_session->is_host())
        {
            update_submit_webstats();
        }
        else if (!m_flags.test(_end_match_write_stats_data_mine_upload_completed_bit))
        {
            update_data_mine_upload();
        }
        else
        {
            stats_write_mark_complete();
        }
    }

    if (group_session->is_host() && m_flags.test(_end_match_write_stats_completed_bit) && c_life_cycle_helpers::all_peers_have_main_menu_ready(group_session))
    {
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        set_status_string("waiting for peers to finish");
        if (group_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_stats_written_bit))
        {
            c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
            group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_prepare_rematch);
        }
    }

    if (!data_mine_enabled())
    {
        if (network_time_since(m_end_match_write_stats_start_time) > get_network_configuration().sub_0470_group.sub_0494.m_u32_04C4 * 1000)
        {
            if (!m_flags.test(_end_match_write_stats_completed_bit))
            {
                generate_event(
                    _event_warning,
                    "networking:logic:life-cycle:end_match_write_stats: we exceeded the grief timer, and had not written stats, force completing");

                stats_write_mark_complete();
            }

            if (group_session->is_host() && c_life_cycle_helpers::all_peers_have_main_menu_ready(group_session))
            {
                c_network_session_membership const * group_session_membership = group_session->get_session_membership();
                if (!group_session_membership->get_local_peer()->status_flags.test(_network_session_peer_properties_status_match_stats_written_bit))
                {
                    generate_event(
                        _event_warning,
                        "networking:logic:life-cycle:end_match_write_stats: host is taking too long to write stats, bailing!");

                    group_session->host_boot_machine(group_session_membership->local_peer_index(), _network_session_boot_blocking_stats_write);
                    {
                        c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
                        group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_prepare_rematch);
                    }
                }
                else
                {
                    unsigned long peer_kick_mask = 0;
                    for (long peer_index = group_session_membership->get_first_peer(); peer_index != NONE; peer_index = group_session_membership->get_next_peer(peer_index))
                    {
                        if (!group_session_membership->get_peer(peer_index)->status_flags.test(_network_session_peer_properties_status_match_stats_written_bit))
                        {
                            SET_FLAG(peer_kick_mask, peer_index, true);
                        }
                    }

                    if (peer_kick_mask != 0)
                    {
                        for (long peer_index = 0; peer_index < k_network_maximum_machines_per_session; peer_index++)
                        {
                            if (TEST_BIT(peer_kick_mask, peer_index))
                            {
                                generate_event(
                                    _event_warning,
                                    "networking:logic:life-cycle:end_match_write_stats: peer %d is taking too long to write stats, kicking!",
                                    peer_index);

                                group_session->host_boot_machine(peer_index, _network_session_boot_blocking_stats_write);
                            }
                        }
                    }
                }
            }
        }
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

e_life_cycle_state_transition_type c_life_cycle_state_handler_end_match_write_stats::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    bool state_work_completed = m_flags.test(_end_match_write_stats_completed_bit);
    if (!state_work_completed)
    {
        result = _life_cycle_state_transition_unchanged;
    }
    else
    {
        c_life_cycle_state_manager * manager = get_manager();
        c_network_session * group_session = manager->get_group_session();
        switch (c_life_cycle_helpers::session_get_life_cycle_state(group_session))
        {
        case _life_cycle_state_end_match_write_stats:
            result = result = _life_cycle_state_transition_unchanged;
            break;

        default:
            manager->request_state_change(
                _life_cycle_state_matchmaking_prepare_rematch,
                c_life_cycle_helpers::session_get_life_cycle_state_token(group_session),
                0,
                NULL);
            result = _life_cycle_state_transition_change_requested;
            break;
        }
    }

    return result;
}

void c_life_cycle_state_handler_end_match_write_stats::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(250, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(251, entry_data==NULL);

    c_life_cycle_state_handler::enter(from, 0, NULL);

    m_flags.clear();
    m_end_match_write_stats_start_time = network_time_get();

    assert_tag_debug_untracked_jul_11_2011(259, !network_session_interface_test_peer_status_flag(_network_session_peer_properties_status_match_stats_written_bit));

    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
    network_banhammer_upload_network_statistics();
    network_webstats_force_reset();
}

void c_life_cycle_state_handler_end_match_write_stats::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_handler::exit(to);
}

void c_life_cycle_state_handler_end_match_write_stats::update_write_stats(void)
{
    c_life_cycle_state_manager const * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();

    set_status_string("writing final stats");

    if (!m_flags.test(_end_match_write_stats_write_initiated_bit))
    {
        e_network_leaderboard_write_status write_status = network_leaderboard_get_write_status();
        if (write_status == _network_leaderboard_write_in_progress)
        {
            if (!m_flags.test(_end_match_write_stats_write_blocked_bit))
            {
                generate_event(
                    _event_warning,
                    "networking:logic:life_cycle:end_match_write_stats: leaderboard write is blocked due to running task, waiting..");

                m_flags.set(_end_match_write_stats_write_blocked_bit, true);
            }
        }
        else
        {
            c_game_results const * final_game_results = game_results_get_final_results();

            assert_tag_debug_untracked_jul_11_2011(307, !m_flags.test(_end_match_write_stats_write_completed_bit));
            assert_tag_debug_untracked_jul_11_2011(308, game_results_get_game_finalized());
            assert_tag_debug_untracked_jul_11_2011(309, final_game_results);
            assert_tag_debug_untracked_jul_11_2011(310, final_game_results->initialized);
            assert_tag_debug_untracked_jul_11_2011(311, final_game_results->is_matchmade_game);

            if (m_flags.test(_end_match_write_stats_write_blocked_bit))
            {
                generate_event(
                    _event_warning,
                    "networking:logic:life_cycle:end_match_write_stats: leaderboard write is unblocked, good to go..");

                m_flags.set(_end_match_write_stats_write_blocked_bit, false);
            }

            network_banhammer_notify_match_ending(final_game_results);
            write_waypoint_stats(final_game_results);
            network_leaderboard_write_stats(group_session->managed_session_index(), final_game_results);
            m_flags.set(_end_match_write_stats_write_initiated_bit, true);
        }
    }

    if (m_flags.test(_end_match_write_stats_write_initiated_bit) && !m_flags.test(_end_match_write_stats_write_completed_bit))
    {
        e_network_leaderboard_write_status stat_write_status = network_leaderboard_get_write_status();
        switch (stat_write_status)
        {
        case _network_leaderboard_write_in_progress:
            break;

        case _network_leaderboard_write_completed:
            m_flags.set(_end_match_write_stats_write_completed_bit, true);
            break;

        default:
            generate_event(
                _event_warning,
                "networking:logic:life_cycle:end_match_write_stats: leaderboard write failed [state %d]",
                stat_write_status);

            m_flags.set(_end_match_write_stats_write_completed_bit, true);
            break;
        }
    }
}

void c_life_cycle_state_handler_end_match_write_stats::update_arena_stats_submission(void)
{
    set_status_string("writing arena stats");

    if (!m_flags.test(_end_match_write_stats_arena_upload_initiated_bit))
    {
        c_game_results const * final_game_results = game_results_get_final_results();

        assert_tag_debug_untracked_jul_11_2011(363, !m_flags.test(_end_match_write_stats_arena_upload_completed_bit));
        assert_tag_debug_untracked_jul_11_2011(364, game_results_get_game_finalized());
        assert_tag_debug_untracked_jul_11_2011(365, final_game_results);
        assert_tag_debug_untracked_jul_11_2011(366, final_game_results->initialized);
        assert_tag_debug_untracked_jul_11_2011(367, final_game_results->is_matchmade_game);

        if (final_game_results->matchmaking_options.flags.test(_game_matchmaking_options_flag_2))
        {
            generate_event(
                _event_message,
                "networking:logic:life_cycle:end_match_write_stats: initiating lsp stats submission");

            network_lsp_leaderboard_submit_results(final_game_results);
        }
        else
        {
            generate_event(
                _event_message,
                "networking:logic:life_cycle:end_match_write_stats: hopper doesn't use arena stats, not submitting");

            m_flags.set(_end_match_write_stats_arena_upload_completed_bit, true);
        }

        m_flags.set(_end_match_write_stats_arena_upload_initiated_bit, true);
    }

    if (m_flags.test(_end_match_write_stats_arena_upload_initiated_bit) &&
        !m_flags.test(_end_match_write_stats_arena_upload_completed_bit) &&
        !network_lsp_leaderboard_submission_in_progress())
    {
        generate_event(
            _event_message,
            "networking:logic:life_cycle:end_match_write_stats: lsp stats submission complete");

        m_flags.set(_end_match_write_stats_arena_upload_completed_bit, true);
    }
}

void c_life_cycle_state_handler_end_match_write_stats::update_session_end(void)
{
    c_life_cycle_state_manager const * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    long managed_session_index = group_session->managed_session_index();

    set_status_string("ending session");

    if (!m_flags.test(_end_match_write_stats_end_session_initiated_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(410, !m_flags.test(_end_match_write_stats_end_session_completed_bit));

        generate_event(
            _event_message,
            "networking:logic:life_cycle:end_match_write_stats: ending group session 0x%08X",
            managed_session_index);

        managed_session_game_end(managed_session_index);

        {
            c_network_session const * squad_session = manager->get_squad_session();
            long squad_managed_session_index = squad_session->managed_session_index();

            generate_event(
                _event_message,
                "networking:logic:life_cycle:end_match_write_stats: ending squad session 0x%08X",
                squad_managed_session_index);

            managed_session_game_end(squad_managed_session_index);
        }

        m_flags.set(_end_match_write_stats_end_session_initiated_bit, true);
    }

    if (!m_flags.test(_end_match_write_stats_end_session_completed_bit))
    {
        c_flags_no_init<e_managed_session_status_flags, unsigned short, k_managed_session_status_flags_count> session_status_flags = managed_session_get_status(managed_session_index);
        if (session_status_flags.test(_managed_session_game_end_in_progress_bit))
        {
            return;
        }

        if (session_status_flags.test(_managed_session_game_ended_bit))
        {
            m_flags.set(_end_match_write_stats_end_session_completed_bit, true);
        }
        else if (session_status_flags.test(_managed_session_game_end_failed_bit))
        {
            generate_event(
                _event_warning,
                "networking:logic:life_cycle:end_match_write_stats: failed to end session");

            m_flags.set(_end_match_write_stats_end_session_completed_bit, true);
        }
    }
}

bool c_life_cycle_state_handler_end_match_write_stats::game_results_ready_for_stats_write(void)
{
    bool ready = false;
    c_life_cycle_state_manager const * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();

    assert_tag_debug_untracked_jul_11_2011(464, group_session->session_class() == _network_session_class_xbox_live);

    if (!game_results_get_game_finalized())
    {
        generate_event(
            _event_warning,
            "networking:logic:life_cycle:end_match_write_stats: game results not finalized, can't write stats");
    }
    else
    {
        c_game_results const * final_game_results = game_results_get_final_results();
        if (final_game_results == NULL)
        {
            generate_event(
                _event_error,
                "networking:logic:life_cycle:end_match_write_stats: can't get final game results, can't write stats");
        }
        else if (!final_game_results->initialized)
        {
            generate_event(
                _event_error,
                "networking:logic:life_cycle:end_match_write_stats: game results not initialized, can't write stats");
        }
        else if (!final_game_results->is_matchmade_game)
        {
            generate_event(
                _event_error,
                "networking:logic:life_cycle:end_match_write_stats: game results are not for matchmaking? can't write stats");
        }
        else
        {
            if (final_game_results->unreliable)
            {
                generate_event(
                    _event_warning,
                    "networking:logic:life_cycle:end_match_write_stats: game results marked unreliable, writing anyway");
            }

            if (final_game_results->game_end_reason == _game_results_game_end_reason_none)
            {
                generate_event(
                    _event_warning,
                    "networking:logic:life_cycle:end_match_write_stats: game results have no game end reason, writing anyway");
            }
            else if (final_game_results->game_end_reason >= _game_results_game_end_simulation_first_reason)
            {
                generate_event(
                    _event_warning,
                    "networking:logic:life_cycle:end_match_write_stats: game results marked game ended due to simulation abort (#%d), writing anyway",
                    final_game_results->game_end_reason);
            }

            ready = true;
        }
    }

    return ready;
}

void c_life_cycle_state_handler_end_match_write_stats::stats_write_mark_complete(void)
{
    assert_tag_debug_untracked_jul_11_2011(516, !m_flags.test(_end_match_write_stats_completed_bit));

    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_stats_written_bit, true);
    m_flags.set(_end_match_write_stats_completed_bit, true);
}

void c_life_cycle_state_handler_end_match_write_stats::update_submit_webstats(void)
{
    c_game_results const * final_game_results = game_results_get_final_results();
    bool webstats_submitted = true;

    assert_tag_debug_untracked_jul_11_2011(530, !m_flags.test(_end_match_write_stats_webstats_submitted_bit));

    set_status_string("submitting webstats");

    if (final_game_results == NULL)
    {
        generate_event(
            _event_warning,
            "networking:logic:life_cycle:end_match_write_stats: can't submit webstats, can't get final game results");
    }
    else if (!final_game_results->finalized)
    {
        generate_event(
            _event_warning,
            "networking:logic:life_cycle:end_match_write_stats: can't submit webstats, final game results not finalized?");
    }
    else
    {
        webstats_submitted = game_lsp_submit_result(final_game_results);
    }

    m_flags.set(_end_match_write_stats_webstats_submitted_bit, webstats_submitted);
}

void c_life_cycle_state_handler_end_match_write_stats::update_data_mine_upload(void)
{
    set_status_string("submitting datamine");

    if (data_mine_enabled())
    {
        if (!m_flags.test(_end_match_write_stats_data_mine_upload_initiated_bit))
        {
            generate_event(
                _event_message,
                "networking:logic:life_cycle:end_match_write_stats: initiated data mine upload");

            assert_tag_debug_untracked_jul_11_2011(563, !m_flags.test(_end_match_write_stats_data_mine_upload_completed_bit));

            get_manager()->get_channel_manager()->prioritize_upload_bandwidth(true);
            data_mine_upload_no_dialog();
            m_flags.set(_end_match_write_stats_data_mine_upload_initiated_bit, true);
        }

        if (m_flags.test(_end_match_write_stats_data_mine_upload_initiated_bit) &&
            !m_flags.test(_end_match_write_stats_data_mine_upload_completed_bit) &&
            !data_mine_uploading_files())
        {
            generate_event(
                _event_message,
                "networking:logic:life_cycle:end_match_write_stats: data mine upload complete");

            m_flags.set(_end_match_write_stats_data_mine_upload_completed_bit, true);
        }
    }
    else
    {
        generate_event(
            _event_message,
            "networking:logic:life_cycle:end_match_write_stats: data mining not enabled, marking upload completed");

        m_flags.set(_end_match_write_stats_data_mine_upload_initiated_bit, true);
        m_flags.set(_end_match_write_stats_data_mine_upload_completed_bit, true);
    }
}

void c_life_cycle_state_handler_end_match_write_stats::write_waypoint_stats(c_game_results const * final_game_results)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->is_signed_in_to_live() && !controller->is_guest() && controller->is_gold_live())
        {
            unsigned __int64 controller_xuid = controller->get_player_xuid();
            for (unsigned long player_index = 0; player_index < k_maximum_players; player_index++)
            {
                s_game_results_player_data const * player = &final_game_results->players[player_index];
                if (player->exists &&
                    final_game_results->player_statistics[player_index].statistics[_game_results_statistic_games_played].value == 1 &&
                    player->xuid == controller_xuid)
                {
                    c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
                    if (profile == NULL)
                    {
                        generate_event(
                            _event_error,
                            "networking:logic:life_cycle:end_match_write_stats: failed to write waypoint integration flags for controller %d",
                            controller_index);
                    }
                    else
                    {
                        generate_event(
                            _event_message,
                            "networking:logic:life_cycle:end_match_write_stats: set waypoint integration flags for controller %d",
                            controller_index);

                        c_flags<e_waypoint_integration_flags, unsigned long, k_waypoint_integration_flags_count> flags = profile->get_waypoint_integration_flags();
                        flags.set(_waypoint_integration_flag_0, true);
                        profile->set_waypoint_integration_flags(flags);
                    }
                }
            }
        }
    }
}
