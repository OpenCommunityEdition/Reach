#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_end_game_write_stats.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_end_game_write_stats.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\data_mining\data_mine_management.h"
#include "omaha\game\game_lsp_statistics.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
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

void c_life_cycle_state_handler_end_game_write_stats::initialize(c_life_cycle_state_manager * manager)
{
    c_flags<e_life_cycle_state_handler_flags, unsigned char, k_life_cycle_state_handler_flags_count> parent_flags;
    parent_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_end_game_write_stats,
        &parent_flags,
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL));
}

void c_life_cycle_state_handler_end_game_write_stats::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_end_game_write_stats::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    if (!m_flags.test(_end_game_write_stats_completed_bit))
    {
        if (!m_flags.test(_end_game_write_stats_session_start_completed_bit))
        {
            update_session_start();
        }
        else if (!m_flags.test(_end_game_write_stats_session_end_completed_bit))
        {
            update_session_end();
        }
        else if (!m_flags.test(_end_game_write_stats_webstats_submitted_bit) && squad_session->is_host())
        {
            update_submit_webstats();
        }
        else if (!m_flags.test(_end_game_write_stats_data_mine_upload_completed_bit))
        {
            update_data_mine_upload();
        }
        else
        {
            stats_write_mark_complete();
        }
    }
    if (squad_session->is_host() &&
        c_life_cycle_helpers::all_peers_have_main_menu_ready(squad_session) &&
        m_flags.test(_end_game_write_stats_completed_bit))
    {
        c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();
        if (squad_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_game_stats_written_bit))
        {
            c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
            squad_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_pre_game);
        }
    }
    if (!data_mine_enabled() &&
        network_time_since(m_end_game_write_stats_start_time) > get_network_configuration().sub_0470_group.sub_0494.m_u32_04C4 * 1000)
    {
        if (!m_flags.test(_end_game_write_stats_completed_bit))
        {
            generate_event(_event_warning, "networking:logic:life-cycle:end_match_write_stats: we exceeded the grief timer, and had not written stats, force completing");
            stats_write_mark_complete();
        }
        if (squad_session->is_host() && c_life_cycle_helpers::all_peers_have_main_menu_ready(squad_session))
        {
            c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();
            if (!squad_session_membership->get_local_peer()->status_flags.test(_network_session_peer_properties_status_match_stats_written_bit))
            {
                generate_event(_event_warning, "networking:logic:life-cycle:end_game_write_stats: host is taking too long to write stats, bailing!");
                squad_session->host_boot_machine(squad_session_membership->local_peer_index(), _network_session_boot_blocking_stats_write);
                squad_session->get_session_parameters()->m_parameters.life_cycle.set_state(_life_cycle_state_pre_game);
            }
            else
            {
                unsigned long peer_kick_mask = 0;
                for (long peer_index = squad_session_membership->get_first_peer(); peer_index != NONE; peer_index = squad_session_membership->get_next_peer(peer_index))
                {
                    if (!squad_session_membership->get_peer(peer_index)->status_flags.test(_network_session_peer_properties_status_match_stats_written_bit))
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
                            generate_event(_event_warning, "networking:logic:life-cycle:end_game_write_stats: peer %d is taking too long to write stats, kicking!", peer_index);
                            squad_session->host_boot_machine(peer_index, _network_session_boot_blocking_stats_write);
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

e_life_cycle_state_transition_type c_life_cycle_state_handler_end_game_write_stats::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    bool state_work_completed = m_flags.test(_end_game_write_stats_completed_bit);
    if (!state_work_completed)
    {
        result = _life_cycle_state_transition_unchanged;
    }
    else
    {
        c_life_cycle_state_manager * manager = get_manager();
        c_network_session const * squad_session = manager->get_squad_session();
        switch (c_life_cycle_helpers::session_get_life_cycle_state(squad_session))
        {
        case _life_cycle_state_end_game_write_stats:
            result = _life_cycle_state_transition_unchanged;
            break;
        default:
            manager->request_state_change(_life_cycle_state_pre_game, c_life_cycle_helpers::session_get_life_cycle_state_token(squad_session), 0, NULL);
            result = _life_cycle_state_transition_change_requested;
            break;
        }
    }
    return result;
}

void c_life_cycle_state_handler_end_game_write_stats::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(206, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(207, entry_data==NULL);
    c_life_cycle_state_handler::enter(from, 0, NULL);
    m_flags.clear();
    if (from->get_state() != _life_cycle_state_in_game)
    {
        m_flags.set(_end_game_write_stats_bypassed_bit, true);
    }
    m_end_game_write_stats_start_time = network_time_get();
    assert_tag_debug_untracked_jul_11_2011(221, !network_session_interface_test_peer_status_flag(_network_session_peer_properties_status_game_stats_written_bit));
    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
    network_banhammer_upload_network_statistics();
    network_webstats_force_reset();
}

void c_life_cycle_state_handler_end_game_write_stats::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_handler::exit(to);
    if (!main_game_change_in_progress())
    {
        main_menu_launch();
    }
}

/* ---------- private code */

void c_life_cycle_state_handler_end_game_write_stats::stats_write_mark_complete(void)
{
    assert_tag_debug_untracked_jul_11_2011(263, !m_flags.test(_end_game_write_stats_completed_bit));
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_game_stats_written_bit, true);
    m_flags.set(_end_game_write_stats_completed_bit, true);
}

void c_life_cycle_state_handler_end_game_write_stats::update_session_start(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    long managed_session_index = squad_session->managed_session_index();
    set_status_string("starting session");
    if (!m_flags.test(_end_game_write_stats_session_start_initiated_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(282, !m_flags.test(_end_game_write_stats_session_start_completed_bit));
        generate_event(_event_message, "networking:logic:life_cycle:end_game_write_stats: starting session 0x%08X", managed_session_index);
        managed_session_game_start(managed_session_index);
        m_flags.set(_end_game_write_stats_session_start_initiated_bit, true);
    }
    if (!m_flags.test(_end_game_write_stats_session_start_completed_bit))
    {
        c_flags_no_init<e_managed_session_status_flags, unsigned short, k_managed_session_status_flags_count> session_status_flags = managed_session_get_status(managed_session_index);
        if (session_status_flags.test(_managed_session_game_start_in_progress_bit))
        {
            // still waiting for the session to start
        }
        else if (session_status_flags.test(_managed_session_game_started_bit))
        {
            m_flags.set(_end_game_write_stats_session_start_completed_bit, true);
        }
        else if (session_status_flags.test(_managed_session_game_start_failed_bit))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:end_game_write_stats: failed to start session");
            m_flags.set(_end_game_write_stats_session_start_completed_bit, true);
        }
    }
}

void c_life_cycle_state_handler_end_game_write_stats::update_session_end(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    long managed_session_index = squad_session->managed_session_index();
    set_status_string("ending session");
    if (!m_flags.test(_end_game_write_stats_session_end_initiated_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(327, !m_flags.test(_end_game_write_stats_session_end_completed_bit));
        generate_event(_event_message, "networking:logic:life_cycle:end_game_write_stats: ending session 0x%08X", managed_session_index);
        managed_session_game_end(managed_session_index);
        m_flags.set(_end_game_write_stats_session_end_initiated_bit, true);
    }
    if (!m_flags.test(_end_game_write_stats_session_end_completed_bit))
    {
        c_flags_no_init<e_managed_session_status_flags, unsigned short, k_managed_session_status_flags_count> session_status_flags = managed_session_get_status(managed_session_index);
        if (session_status_flags.test(_managed_session_game_end_in_progress_bit))
        {
            // still waiting for the session to end
        }
        else if (session_status_flags.test(_managed_session_game_ended_bit))
        {
            m_flags.set(_end_game_write_stats_session_end_completed_bit, true);
        }
        else if (session_status_flags.test(_managed_session_game_end_failed_bit))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:end_game_write_stats: failed to end session, have to leave");
            m_flags.set(_end_game_write_stats_session_end_completed_bit, true);
        }
    }
}

void c_life_cycle_state_handler_end_game_write_stats::update_submit_webstats(void)
{
    c_game_results const * final_game_results = game_results_get_final_results();
    bool webstats_submitted = true;
    assert_tag_debug_untracked_jul_11_2011(367, !m_flags.test(_end_game_write_stats_webstats_submitted_bit));
    set_status_string("submitting webstats");
    if (final_game_results == NULL)
    {
        generate_event(_event_warning, "networking:logic:life_cycle:end_game_write_stats: can't submit webstats, can't get final game results");
    }
    else if (!final_game_results->finalized)
    {
        generate_event(_event_warning, "networking:logic:life_cycle:end_game_write_stats: can't submit webstats, final game results not finalized?");
    }
    else
    {
        webstats_submitted = game_lsp_submit_result(final_game_results);
    }
    m_flags.set(_end_game_write_stats_webstats_submitted_bit, webstats_submitted);
}

void c_life_cycle_state_handler_end_game_write_stats::update_data_mine_upload(void)
{
    set_status_string("submitting datamine");
    if (data_mine_enabled())
    {
        if (!m_flags.test(_end_game_write_stats_data_mine_upload_initiated_bit))
        {
            generate_event(_event_message, "networking:logic:life_cycle:end_game_write_stats: initiated data mine upload");
            assert_tag_debug_untracked_jul_11_2011(400, !m_flags.test(_end_game_write_stats_data_mine_upload_completed_bit));
            get_manager()->get_channel_manager()->prioritize_upload_bandwidth(true);
            data_mine_upload_no_dialog();
            m_flags.set(_end_game_write_stats_data_mine_upload_initiated_bit, true);
        }
        if (m_flags.test(_end_game_write_stats_data_mine_upload_initiated_bit) &&
            !m_flags.test(_end_game_write_stats_data_mine_upload_completed_bit) &&
            !data_mine_uploading_files())
        {
            generate_event(_event_message, "networking:logic:life_cycle:end_game_write_stats: data mine upload complete");
            m_flags.set(_end_game_write_stats_data_mine_upload_completed_bit, true);
        }
    }
    else
    {
        generate_event(_event_message, "networking:logic:life_cycle:end_game_write_stats: data mining not enabled, marking upload completed");
        m_flags.set(_end_game_write_stats_data_mine_upload_initiated_bit, true);
        m_flags.set(_end_game_write_stats_data_mine_upload_completed_bit, true);
    }
}
