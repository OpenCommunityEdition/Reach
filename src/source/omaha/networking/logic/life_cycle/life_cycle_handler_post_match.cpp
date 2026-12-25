#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_post_match.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_post_match.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\sound\game_sound.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_post_match::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_required_session_parameter_mask(0);
    t_network_session_parameter_mask posse_required_session_parameter_mask(0);
    t_network_session_parameter_mask group_required_session_parameter_mask =
        t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_31) |
        t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_29);
    c_life_cycle_state_handler_flags state_handler_flags;

    state_handler_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_requires_posse_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_requires_group_session_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_post_match,
        &state_handler_flags,
        squad_required_session_parameter_mask,
        posse_required_session_parameter_mask,
        group_required_session_parameter_mask);
}

void c_life_cycle_state_handler_post_match::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_post_match::get_progress(s_life_cycle_matchmaking_progress * progress_out)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();

    assert_tag_debug_untracked_jul_11_2011(92, progress_out);

    if (group_session_parameters->m_parameters.matchmaking_hopper.get_allowed() &&
        group_session_parameters->m_parameters.matchmaking_hopper_list.get_allowed() &&
        group_session_parameters->m_parameters.matchmaking_progress.get_allowed())
    {
        c_network_session const * posse_session = manager->get_posse_session();
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        s_replicated_life_cycle_matchmaking_progress const * progress = group_session_parameters->m_parameters.matchmaking_progress.get();

        if (progress->progress_type == _life_cycle_matchmaking_progress_post_match)
        {
            s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();
            c_network_session_membership const * posse_session_membership = posse_session->get_session_membership();

            progress_out->progress_type = _life_cycle_matchmaking_progress_post_match;
            progress_out->post_match.progress = progress->post_match;
            progress_out->post_match.posse_formation = group_session_parameters->m_parameters.matchmaking_hopper.get()->posse_formation;

            s_network_session_matchmaking_hopper_list const * network_hopper_list = group_session_parameters->m_parameters.matchmaking_hopper_list.get();
            for (long hopper_index = 0; hopper_index < network_hopper_list->count; hopper_index++)
            {
                if (network_hopper_list->entries[hopper_index].identifier == hopper->identifier)
                {
                    utf8_string_to_wchar_string(network_hopper_list->entries[hopper_index].name, progress_out->common.hopper_name, NUMBEROF(progress_out->common.hopper_name), NULL);
                    break;
                }
            }

            progress_out->common.hopper_is_ranked = false;
            progress_out->common.hopper_is_team = hopper->flags.test(_network_session_matchmaking_hopper_team_game_bit);
            progress_out->common.current_squad_player_count = posse_session_membership->get_player_count();
            progress_out->common.current_group_player_count = group_session_membership->get_player_count();
        }
    }
}

void c_life_cycle_state_handler_post_match::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    c_life_cycle_helpers::matchmaking_update_required_files_for_hopper(posse_session);
    update_leader_idle_controllers();

    if (!m_flags.test(_life_cycle_post_match_in_main_menu_bit) &&
        game_in_progress() &&
        !main_game_change_in_progress() &&
        game_is_ui_shell())
    {
        generate_event(_event_message, "networking:logic:life-cycle:post-match: loaded main_menu, ready for post-match");
        network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_post_match_countdown_bit, true);
        m_flags.set(_life_cycle_post_match_in_main_menu_bit, true);
    }

    if (!m_flags.test(_life_cycle_post_match_refreshed_stats_bit))
    {
        s_replicated_life_cycle_progress_post_match post_match_progress;
        get_state_from_progress(&post_match_progress);

        if (post_match_progress.countdown_running &&
            post_match_progress.countdown_timer <= get_network_configuration().sub_0470_group.sub_0494.m_u32_04D8)
        {
            network_leaderboard_refresh();
            m_flags.set(_life_cycle_post_match_refreshed_stats_bit, true);
        }
    }

    if (!m_flags.test(_life_cycle_post_match_ready_for_next_match_bit))
    {
        s_replicated_life_cycle_progress_post_match post_match_progress;
        get_state_from_progress(&post_match_progress);

        if (post_match_progress.countdown_running && post_match_progress.countdown_timer == 0)
        {
            generate_event(_event_message, "networking:logic:life-cycle:post-match: countdown hit 0, acknowledging...");
            m_flags.set(_life_cycle_post_match_ready_for_next_match_bit, true);
            network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_ready_for_next_match_bit, true);
        }
    }

    {
        c_network_session * group_session = manager->get_group_session();
        if (group_session->is_host())
        {
            c_life_cycle_helpers::close_advertised_session(group_session, true);
            update_group_host();
        }
    }

    if (posse_session->is_host())
    {
        update_posse_host();
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_post_match::update_for_state_transition(long state_token)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    e_life_cycle_state_transition_type state_transition_type = _life_cycle_state_transition_unhandled;

    switch (c_life_cycle_helpers::session_get_life_cycle_state(group_session))
    {
    case _life_cycle_state_post_match:
        switch (c_life_cycle_helpers::session_get_life_cycle_mode(group_session))
        {
        case _life_cycle_mode_active:
            state_transition_type = _life_cycle_state_transition_unchanged;
            break;
        case _life_cycle_mode_disbanding:
            {
                c_network_session * posse_session = manager->get_posse_session();
                if (posse_session->is_host())
                {
                    c_life_cycle_helpers::return_session_to_matchmaking_recycle(posse_session, c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(group_session));
                }
                state_transition_type = _life_cycle_state_transition_unchanged;
            }
            break;
        }
        break;
    }

    if (state_transition_type == _life_cycle_state_transition_unchanged)
    {
        state_transition_type = c_life_cycle_helpers::update_sleeping_posse_for_state_transition(get_manager());
    }

    if (state_transition_type == _life_cycle_state_transition_unchanged)
    {
        state_transition_type = c_life_cycle_helpers::update_sleeping_squad_for_state_transition(get_manager());
    }

    return state_transition_type;
}

void c_life_cycle_state_handler_post_match::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(266, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(267, entry_data==NULL);

    c_life_cycle_state_handler::enter(from, 0, NULL);

    network_session_interface_set_ready_hopper_identifier(static_cast<unsigned short>(NONE));
    network_session_interface_set_game_start_error(_session_game_start_error_none);
    m_flags.clear();
    m_waiting_for_stats_replication_timer = 0;
    m_countdown_seconds_timer = 0;
    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
}

void c_life_cycle_state_handler_post_match::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_manager * manager = get_manager();

    c_life_cycle_state_handler::exit(to);

    if (!m_flags.test(_life_cycle_post_match_refreshed_stats_bit))
    {
        network_leaderboard_refresh();
        m_flags.set(_life_cycle_post_match_refreshed_stats_bit, true);
    }

    {
        c_network_session * squad_session = manager->get_squad_session();
        if (squad_session->is_host())
        {
            c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
            c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();

            if (squad_session_membership->peer_property_flag_test_any_peer(_network_session_peer_properties_status_match_idle_controller_bit))
            {
                generate_event(_event_warning, "networking:logic:life-cycle:post-match: our squad leader has an idle controller, going back to idle");
                network_session_interface_set_session_messaging(squad_session, _network_session_parameter_session_messaging_idle_controller);
                squad_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_pre_game);
            }
        }
    }
}

void c_life_cycle_state_handler_post_match::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
    generate_event(_event_warning, "networking:logic:life_cycle:post_match: became host without required session parameters, restarting matchmaking");

    if (session_type == _life_cycle_session_type_group)
    {
        c_life_cycle_helpers::disband_session(get_manager()->get_group_session(), _life_cycle_disbanding_reason_missing_session_parameters);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(333, "unexpected session type in handle_missing_required_session_parameter");
    }
}

/* ---------- private code */

void c_life_cycle_state_handler_post_match::update_group_host(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    s_replicated_life_cycle_progress_post_match post_match_progress;

    assert_tag_debug_untracked_jul_11_2011(349, group_session->is_host());

    get_state_from_progress(&post_match_progress);

    if (group_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_post_match_countdown_bit))
    {
        if (!m_flags.test(_life_cycle_post_match_timer_countdown_bit))
        {
            generate_event(_event_message, "networking:logic:life_cycle:post-match: all peers have loaded the main menu, starting countdown timer");
            m_countdown_seconds_timer = network_time_get();
            m_flags.set(_life_cycle_post_match_timer_countdown_bit, true);
        }

        long seconds_elapsed = network_time_since(m_countdown_seconds_timer) / 1000;
        if (seconds_elapsed > 0)
        {
            post_match_progress.countdown_timer = FLOOR(post_match_progress.countdown_timer - seconds_elapsed, 0);
            m_countdown_seconds_timer = network_time_get();
        }

        post_match_progress.countdown_running = true;
    }

    update_progress(&post_match_progress);
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void c_life_cycle_state_handler_post_match::update_posse_host(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    assert_tag_debug_untracked_jul_11_2011(386, posse_session->is_host());

    if (!m_flags.test(_life_cycle_post_match_ready_for_matchmaking_recycle_bit))
    {
        bool countdown_complete = false;
        s_replicated_life_cycle_progress_post_match post_match_progress;

        get_state_from_progress(&post_match_progress);
        if (post_match_progress.countdown_running && post_match_progress.countdown_timer == 0)
        {
            countdown_complete = true;
        }

        if (countdown_complete)
        {
            generate_event(_event_message, "networking:logic:life-cycle:post-match: posse host ready to return to recycle");
            m_flags.set(_life_cycle_post_match_ready_for_matchmaking_recycle_bit, true);
        }
    }

    if (m_flags.test(_life_cycle_post_match_ready_for_matchmaking_recycle_bit) && posse_host_ready_for_matchmaking_recycle())
    {
        c_network_session_parameters * posse_session_parameters = posse_session->get_session_parameters();

        if (get_network_configuration().sub_0470_group.sub_0494.m_u8_04D4)
        {
            posse_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_pre_game);
        }
        else
        {
            posse_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_recycle);
        }
    }
}

void c_life_cycle_state_handler_post_match::get_state_from_progress(s_replicated_life_cycle_progress_post_match * progress_out)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();

    memset(progress_out, 0, sizeof(*progress_out));
    progress_out->countdown_timer = group_session_parameters->m_parameters.matchmaking_hopper.get()->post_match_countdown_time_seconds;

    if (group_session_parameters->m_parameters.matchmaking_progress.get_allowed())
    {
        s_replicated_life_cycle_matchmaking_progress const * progress = group_session_parameters->m_parameters.matchmaking_progress.get();
        if (progress->progress_type == _life_cycle_matchmaking_progress_post_match)
        {
            *progress_out = progress->post_match;
        }
    }
}

void c_life_cycle_state_handler_post_match::update_progress(s_replicated_life_cycle_progress_post_match const * progress_in)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_replicated_life_cycle_matchmaking_progress progress;

    memset(&progress, 0, sizeof(progress));
    progress.progress_type = _life_cycle_matchmaking_progress_post_match;
    progress.post_match = *progress_in;
    group_session_parameters->m_parameters.matchmaking_progress.set(&progress);
}

bool c_life_cycle_state_handler_post_match::posse_host_ready_for_matchmaking_recycle(void)
{
    bool ready_for_recycle = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * posse_session = manager->get_posse_session();
    c_network_session_membership const * posse_session_membership = posse_session->get_session_membership();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();

    assert_tag_debug_untracked_jul_11_2011(482, posse_session->is_host());

    if (posse_session_membership->all_peers_established() &&
        group_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_ready_for_next_match_bit))
    {
        ready_for_recycle = true;

        if (!m_flags.test(_life_cycle_post_match_waiting_for_stats_replication_bit))
        {
            generate_event(_event_message, "networking:logic:life-cycle:post-match: posse host started waiting for stats replication");
            m_waiting_for_stats_replication_timer = network_time_get();
            m_flags.set(_life_cycle_post_match_waiting_for_stats_replication_bit, true);
        }

        {
            bool stats_valid_for_all_posse_players = true;
            for (long player_index = posse_session_membership->get_first_player(); player_index != NONE; player_index = posse_session_membership->get_next_player(player_index))
            {
                s_network_session_player const * player = posse_session_membership->get_player(player_index);
                if (!network_leaderboard_player_stats_valid(player))
                {
                    stats_valid_for_all_posse_players = false;
                    break;
                }
            }

            if (!stats_valid_for_all_posse_players)
            {
                if (network_time_since(m_waiting_for_stats_replication_timer) > get_network_configuration().sub_0578.m_u32_058C)
                {
                    generate_event(_event_warning, "networking:logic:life-cycle:post_match: exceeded stats replication timer threshold");
                    ready_for_recycle = true;
                }
                else
                {
                    ready_for_recycle = false;
                }
            }
        }
    }

    return ready_for_recycle;
}

void c_life_cycle_state_handler_post_match::update_leader_idle_controllers(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * squad_session = manager->get_squad_session();
    c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();
    long local_peer_index = squad_session_membership->local_peer_index();

    if (squad_session_membership->leader_peer_index() == local_peer_index)
    {
        bool any_controller_idle = false;
        bool any_controller_active = false;

        for (long player_index = squad_session_membership->get_first_player(); player_index != NONE; player_index = squad_session_membership->get_next_player(player_index))
        {
            s_network_session_player const * player = squad_session_membership->get_player(player_index);
            if (player->peer_index == local_peer_index && player->controller_index != k_no_controller)
            {
                if (network_banhammer_controller_idle_for_too_long(player->controller_index))
                {
                    any_controller_idle = true;
                }
                else
                {
                    any_controller_active = true;
                }
            }
        }

        if (any_controller_idle && !any_controller_active)
        {
            network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_idle_controller_bit, true);
        }
    }
}
