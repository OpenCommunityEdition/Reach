#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_pre_game.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_pre_game.h"
#include <string.h>
#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\multiplayer_game_hopper.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\main\levels.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_active_roster.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\logic\network_lsp_leaderboard.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\network_session_parameter_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters_game.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\rasterizer\rasterizer_loading_screen.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\scenario\scenario_map_variant_utilities.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_pre_game::initialize(c_life_cycle_state_manager * manager)
{
    c_life_cycle_state_handler_flags parent_flags;
    parent_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    c_life_cycle_state_handler::initialize(manager, _life_cycle_state_pre_game, &parent_flags, t_network_session_parameter_mask(0ULL), t_network_session_parameter_mask(0ULL), t_network_session_parameter_mask(0ULL));
}

void c_life_cycle_state_handler_pre_game::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_pre_game::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();

    if (network_squad_session_get_start_mode() == _network_game_start_mode_matchmaking)
    {
        if (squad_session->is_host())
        {
            matchmaking_host_update();
        }

        c_life_cycle_helpers::matchmaking_update_required_files_for_hopper(squad_session);
    }

    if (squad_session->is_leader())
    {
        clean_disallowed_parameters();
    }

    if (squad_session->is_host())
    {
        c_network_session_parameters * session_parameters = squad_session->get_session_parameters();

        if (session_parameters->m_parameters.synchronous_out_of_sync.get_allowed())
        {
            session_parameters->clear_parameter(_network_session_parameter_45);
        }

        if (session_parameters->m_parameters.scoreboard_quality.get_allowed())
        {
            session_parameters->clear_parameter(_network_session_parameter_51);
        }

        bool host_selected = false;
        session_parameters->m_parameters.matchmaking_host_selected.set(&host_selected);
        squad_game_start_status_update();
    }

    if (c_life_cycle_helpers::session_get_life_cycle_state(squad_session) == _life_cycle_state_pre_game)
    {
        if (squad_session->is_leader())
        {
            leader_update_countdown();
        }

        if (squad_session->is_host())
        {
            host_update_countdown();
        }
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_pre_game::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();

    switch (c_life_cycle_helpers::session_get_life_cycle_state(squad_session))
    {
    case _life_cycle_state_end_game_write_stats:
        manager->request_state_change(
            _life_cycle_state_end_game_write_stats,
            c_life_cycle_helpers::session_get_life_cycle_state_token(squad_session),
            0,
            NULL);
        result = _life_cycle_state_transition_change_requested;
        break;

    case _life_cycle_state_start_game:
    case _life_cycle_state_in_game:
    {
        c_network_session_parameters const * session_parameters = squad_session->get_session_parameters();

        if (!session_parameters->m_parameters.map.get_allowed())
        {
            result = _life_cycle_state_transition_unchanged;
        }
        else
        {
            s_network_session_parameter_map const * map = session_parameters->m_parameters.map.get();
            bool leave_session = false;

            if (map->map_id == _map_id_none)
            {
                generate_event(_event_warning, "life_cycle:pre_game: map id set in session parameters is invalid, leaving session");
                leave_session = true;
            }
            else if (map->scenario_path[0] == 0)
            {
                generate_event(_event_warning, "life_cycle:pre_game: map scenario path set in session parameters is invalid, leaving session");
                leave_session = true;
            }
            else
            {
                c_network_session_membership const * session_membership = squad_session->get_session_membership();
                bool map_is_precached = false;
                bool map_precache_failure = false;
                e_map_id local_map_id = session_membership->get_local_peer()->peer_map_id;
                e_network_session_map_status local_status = session_membership->get_local_peer()->peer_map_status;

                if (local_map_id == map->map_id)
                {
                    switch (local_status)
                    {
                    case _network_session_map_status_precached:
                    case _network_session_map_status_loaded:
                        map_is_precached = true;
                        break;

                    case _network_session_map_status_none:
                    case _network_session_map_status_precaching:
                        break;

                    default:
                        generate_event(_event_warning, "life_cycle:pre_game: session is in setup or ingame state, but our map precache failed (%d)", local_status);
                        map_precache_failure = true;
                        break;
                    }
                }

                if (map_is_precached && c_rasterizer_loading_screen::start_or_update_fade_out(true))
                {
                    manager->request_state_change(
                        _life_cycle_state_start_game,
                        c_life_cycle_helpers::session_get_life_cycle_state_token(squad_session),
                        0,
                        NULL);
                    result = _life_cycle_state_transition_change_requested;
                }
                else if (map_precache_failure)
                {
                    generate_event(_event_warning, "life_cycle:pre_game: map precache failed, leaving session");
                    leave_session = true;
                }
                else
                {
                    result = _life_cycle_state_transition_unchanged;
                }
            }

            if (leave_session)
            {
                generate_event(_event_warning, "life_cycle:pre_game: failed to precache map, must leave session");
                squad_session->leave_session();
            }
        }
        break;
    }

    case _life_cycle_state_pre_game:
        result = _life_cycle_state_transition_unchanged;
        break;

    case _life_cycle_state_matchmaking_start:
    case _life_cycle_state_matchmaking_recycle:
    case _life_cycle_state_matchmaking_find_and_assemble_team:
    case _life_cycle_state_matchmaking_assemble_team:
    case _life_cycle_state_matchmaking_find_and_assemble_match:
    case _life_cycle_state_matchmaking_assemble_match:
    case _life_cycle_state_matchmaking_arbitration:
    case _life_cycle_state_matchmaking_select_host:
    case _life_cycle_state_matchmaking_prepare_map:
        manager->request_state_change(
            _life_cycle_state_matchmaking_start,
            c_life_cycle_helpers::session_get_life_cycle_state_token(squad_session),
            0,
            NULL);
        result = _life_cycle_state_transition_change_requested;
        break;
    }

    return result;
}

void c_life_cycle_state_handler_pre_game::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();

    assert_tag_debug_untracked_jul_11_2011(277, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(278, entry_data==NULL);
    c_life_cycle_state_handler::enter(from, 0, NULL);
    m_last_countdown_timer = NONE;
    m_last_countdown_timestamp = 0;
    m_game_start_timestamp = 0;

    c_network_session * target_session = manager->get_target_session();

    if (!target_session->disconnected() && target_session->session_type() == _network_session_type_2)
    {
        generate_event(_event_message, "networking:logic:life-cycle:pre-game: force disconnecting target group session");
        target_session->force_disconnect();
    }

    network_leaderboard_refresh();
    cache_file_map_clear_all_failures();
    network_session_interface_clear_peer_status_flags();
    squad_session->set_speculative_host_migration_enabled(true);
    network_squad_session_set_closed_status(_network_session_closed_in_game);
    network_join_set_join_queue_mode(_network_join_queue_mode_1);
}

void cache_file_map_clear_all_failures(void)
{
}

void c_life_cycle_state_handler_pre_game::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();

    squad_session->set_speculative_host_migration_enabled(false);

    if (squad_session->is_host())
    {
        c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
        s_network_session_parameter_game_start_status status;

        memset(&status, 0, sizeof(status));
        status.start_status = _session_game_start_status_not_pregame;
        session_parameters->m_parameters.game_start_status.set(&status);
    }

    network_interactive_session_request_campaign_quit(_network_session_request_campaign_quit_reason_none, NONE);
    c_life_cycle_state_handler::exit(to);
}

/* ---------- private code */

void c_life_cycle_state_handler_pre_game::leader_update_countdown(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_parameters * session_parameters = squad_session->get_session_parameters();

    assert_tag_debug_untracked_jul_11_2011(357, squad_session->is_leader());

    long countdown_timer = session_parameters->m_parameters.countdown_timer.get_countdown_timer();

    if (countdown_timer != m_last_countdown_timer)
    {
        m_last_countdown_timestamp = network_time_get();
        m_last_countdown_timer = countdown_timer;
    }

    if (countdown_timer >= 0 && network_time_since(m_last_countdown_timestamp) >= 1000)
    {
        if (countdown_timer > 0)
        {
            m_last_countdown_timestamp = network_time_get();
            m_last_countdown_timer = countdown_timer - 1;
            session_parameters->m_parameters.countdown_timer.request_change(true, m_last_countdown_timer, _network_game_countdown_delayed_reason_none, NULL);
        }
    }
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

void c_life_cycle_state_handler_pre_game::host_update_countdown(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
    c_network_session_membership * session_membership = squad_session->get_session_membership_for_update();
    bool stop_countdown = false;

    assert_tag_debug_untracked_jul_11_2011(398, squad_session->is_host());
    assert_tag_debug_untracked_jul_11_2011(399, squad_session->established());

    long countdown_timer = session_parameters->m_parameters.countdown_timer.get_countdown_timer();

    if (network_globals.m_skip_countdown)
    {
        countdown_timer = 0;
    }

    if (!stop_countdown && countdown_timer != NONE)
    {
        if (!session_parameters->m_parameters.game_start_status.get_allowed())
        {
            generate_event(_event_warning, "networking:logic:life-cycle:pre-game: failed to get game start status, stopping countdown");
            stop_countdown = true;
        }
        else
        {
            s_network_session_parameter_game_start_status const * status = session_parameters->m_parameters.game_start_status.get();

            if (status->start_error != _session_game_start_error_none)
            {
                generate_event(_event_warning, "networking:logic:life-cycle:pre-game: game start status has an error [%d], stopping countdown", status->start_error);
                stop_countdown = true;
            }
            else if (status->start_status == _session_game_start_status_error)
            {
                generate_event(_event_warning, "networking:logic:life-cycle:pre-game: game start status is error, stopping countdown");
                stop_countdown = true;
            }
        }
    }

    if (!stop_countdown && countdown_timer != NONE)
    {
        if (!session_parameters->m_parameters.start_mode.get_allowed())
        {
            generate_event(_event_warning, "networking:logic:life-cycle:pre-game: start mode not set, stopping countdown");
            stop_countdown = true;
        }
        else
        {
            e_network_game_start_mode start_mode = *session_parameters->m_parameters.start_mode.get();

            if (start_mode == _network_game_start_mode_none)
            {
                generate_event(_event_warning, "networking:logic:life-cycle:pre-game: start mode invalid, stopping countdown");
                stop_countdown = true;
            }
        }
    }

    if (!stop_countdown && countdown_timer == 0)
    {
        e_network_game_start_mode start_mode = *session_parameters->m_parameters.start_mode.get();
        start_mode = start_mode;

        switch (start_mode)
        {
        case _network_game_start_mode_matchmaking:
            session_parameters->m_parameters.countdown_timer.set(false, 0, _network_game_countdown_delayed_reason_none, NULL);

            if (squad_session->session_class() == _network_session_class_xbox_live)
            {
                unsigned short hopper_identifier = static_cast<unsigned short>(NONE);

                if (session_parameters->m_parameters.matchmaking_hopper.get_allowed())
                {
                    hopper_identifier = session_parameters->m_parameters.matchmaking_hopper.get()->identifier;
                }

                if (multiplayer_game_is_playable(hopper_identifier, true, true, squad_session->get_session_membership(), NULL) == _session_game_start_error_none)
                {
                    session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_start);
                }
                else
                {
                    generate_event(_event_error, "networking:life-cycle:pre-game: attempted to start matchmaking but hopper [%d] is not playable", hopper_identifier);
                }
            }
            break;

        case _network_game_start_mode_film:
        {
            s_saved_film_description const * description = session_parameters->m_parameters.saved_film_description.get();

            if (!saved_film_manager_film_valid(&description->reference))
            {
                s_saved_film_description blank_description;

                generate_event(_event_warning, "networking:logic:life-cycle:pre-game: film invalid, clearing and stopping countdown");
                network_squad_session_set_film(&blank_description);
                stop_countdown = true;
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(508, c_life_cycle_helpers::is_map_precached(squad_session, NULL));
                network_join_set_join_queue_mode(_network_join_closed_to_all_joins);
                session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_start_game);
            }
            break;
        }

        case _network_game_start_mode_custom_game:
        {
            e_campaign_id campaign_id = _campaign_id_none;
            e_map_id map_id = _map_id_none;

            if (session_membership->is_host()
                && session_membership->get_player_count() == 1
                && network_squad_session_get_map(&campaign_id, &map_id)
                && campaign_id != _campaign_id_none)
            {
                session_membership->pack_player_array();
            }

            session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_start_game);
            break;
        }

        case _network_game_start_mode_none:
        {
            // stop_countdown is always set when no start mode has been chosen
        }

        default:
            halt_tag_debug_untracked_jul_11_2011(537, "unreachable");
            break;
        }
    }

    if (stop_countdown)
    {
        generate_event(_event_warning, "networking:logic:life-cycle:pre-game: stopping countdown");
        session_parameters->m_parameters.countdown_timer.request_change(false, 0, _network_game_countdown_delayed_reason_none, NULL);
    }
}

bool saved_film_manager_film_valid(s_saved_film_reference const * reference)
{
    return false;
}

void c_life_cycle_state_handler_pre_game::matchmaking_host_update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_membership const * session_membership = squad_session->get_session_membership();
    c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
    s_network_session_matchmaking_hopper const * hopper = NULL;
    s_network_session_matchmaking_hopper_list const * hopper_list = NULL;
    unsigned short requested_hopper_identifier = static_cast<unsigned short>(NONE);

    if (!session_parameters->m_parameters.matchmaking_search_preference.get_allowed())
    {
        t_matchmaking_preference_flags preferences;

        preferences.clear();
        session_parameters->m_parameters.matchmaking_search_preference.set(&preferences);
    }

    if (session_parameters->m_parameters.matchmaking_hopper.get_allowed())
    {
        hopper = session_parameters->m_parameters.matchmaking_hopper.get();
    }

    if (session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
    {
        hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
    }

    if (session_parameters->m_parameters.matchmaking_requested_hopper.get_allowed())
    {
        requested_hopper_identifier = *session_parameters->m_parameters.matchmaking_requested_hopper.get();
    }

    unsigned short current_hopper_identifier = multiplayer_game_hopper_get_current_hopper_identifier();
    long current_season = 0;
    e_network_file_load_status hopper_load_status;

    if (!network_lsp_leaderboard_enabled())
    {
        hopper_load_status = _network_files_load_complete;
    }
    else
    {
        hopper_load_status = network_lsp_leaderboard_get_load_status();

        if (hopper_load_status == _network_files_load_complete)
        {
            current_season = network_lsp_leaderboard_get_current_season();
        }
    }

    if (hopper_load_status == _network_files_load_complete)
    {
        hopper_load_status = multiplayer_game_hopper_catalog_load_status();
    }

    if ((current_hopper_identifier == static_cast<unsigned short>(NONE)
            || (requested_hopper_identifier != static_cast<unsigned short>(NONE) && requested_hopper_identifier != current_hopper_identifier))
        && hopper_load_status == _network_files_load_complete)
    {
        unsigned short none_hopper_identifier = static_cast<unsigned short>(NONE);

        session_parameters->m_parameters.matchmaking_requested_hopper.set(&none_hopper_identifier);
        multiplayer_game_hopper_set_active_hopper_and_request_game_set(requested_hopper_identifier, true, false, static_cast<unsigned char>(NONE), session_membership);
    }

    {
        c_hopper_configuration const * current_hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration_unsafe();

        if (current_hopper_configuration != NULL
            && network_lsp_leaderboard_ready()
            && current_hopper_configuration->uses_arena_lsp_stats()
            && !current_hopper_configuration->is_active_for_current_arena_season())
        {
            multiplayer_game_hopper_set_active_hopper_and_request_game_set(
                static_cast<unsigned short>(NONE),
                true,
                true,
                current_hopper_configuration->get_hopper_equivalency_id(),
                session_membership);
        }
    }

    {
        s_network_session_matchmaking_hopper new_hopper;
        c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration_unsafe();
        bool clear_hopper = false;

        memset(&new_hopper, 0, sizeof(new_hopper));

        if (hopper_configuration == NULL)
        {
            clear_hopper = true;
        }
        else
        {
            new_hopper.identifier = hopper_configuration->get_hopper_identifier();
            new_hopper.xlast_index = static_cast<unsigned char>(hopper_configuration->get_xlast_index());
            new_hopper.voting_configuration = *hopper_configuration->get_voting_configuration();
            new_hopper.posse_formation = hopper_configuration->get_posse_formation();
            new_hopper.post_match_countdown_time_seconds = hopper_configuration->get_post_match_countdown_time_seconds() + 1;
            new_hopper.draw_probability = hopper_configuration->get_trueskill_draw_probability();
            new_hopper.beta = hopper_configuration->get_trueskill_beta_performance_variation();
            new_hopper.tau = hopper_configuration->get_trueskill_tau_dynamics_factor();
            new_hopper.repeated_opponents_to_consider_for_penalty = hopper_configuration->get_repeated_opponents_to_consider_for_penalty();
            new_hopper.repeated_opponents_skill_throttle_start = hopper_configuration->get_repeated_opponents_skill_throttle_start();
            new_hopper.repeated_opponents_skill_throttle_stop = hopper_configuration->get_repeated_opponents_skill_throttle_stop();
            new_hopper.pre_match_voice = hopper_configuration->get_pre_match_voice_configuration();
            new_hopper.in_match_voice = hopper_configuration->get_in_match_voice_configuration();
            new_hopper.post_match_voice = hopper_configuration->get_post_match_voice_configuration();
            new_hopper.game_type = hopper_configuration->get_games_game_type();
            new_hopper.player_investment_category = hopper_configuration->get_player_investment_category();
            new_hopper.flags.set(_network_session_matchmaking_hopper_restrict_open_channel_bit, hopper_configuration->get_restrict_open_channel());
            new_hopper.flags.set(_network_session_matchmaking_hopper_team_game_bit, hopper_configuration->is_team_based());
            new_hopper.flags.set(_network_session_matchmaking_hopper_ffa_scoring_for_leaderboard_writes_bit, hopper_configuration->uses_ffa_scoring_for_leaderboard_writes());
            new_hopper.flags.set(_network_session_matchmaking_hopper_ranked_bit, hopper_configuration->is_ranked());
            new_hopper.flags.set(_network_session_matchmaking_hopper_arbitrated_bit, hopper_configuration->is_arbitrated());
            new_hopper.flags.set(_network_session_matchmaking_hopper_guests_allowed_bit, hopper_configuration->are_guests_allowed());
            new_hopper.flags.set(_network_session_matchmaking_hopper_opponents_visible_bit, hopper_configuration->are_opponents_visible());
            new_hopper.flags.set(_network_session_matchmaking_hopper_arena_lsp_stats_bit, hopper_configuration->uses_arena_lsp_stats());
            new_hopper.flags.set(_network_session_matchmaking_hopper_high_score_leaderboard_bit, hopper_configuration->uses_high_score_leaderboard());

            if (new_hopper.flags.test(_network_session_matchmaking_hopper_team_game_bit))
            {
                new_hopper.valid_teams = hopper_configuration->get_valid_team_mask();

                for (e_multiplayer_team team = _multiplayer_team_first; team <= _multiplayer_team_last; team++)
                {
                    if (new_hopper.valid_teams.test(team))
                    {
                        new_hopper.teams[team].model_override_type = hopper_configuration->get_team_model_override(team);
                        new_hopper.teams[team].allegiance = hopper_configuration->get_team_allegiance(team);
                    }
                }
            }
            else
            {
                new_hopper.model_override_type = hopper_configuration->get_ffa_model_override();
            }
        }

        if (clear_hopper)
        {
            new_hopper.identifier = static_cast<unsigned short>(NONE);
            new_hopper.voting_configuration.voting_time_seconds = 10;
            new_hopper.voting_configuration.number_of_votes_per_peer = 1;
            new_hopper.voting_configuration.number_of_allowed_voting_rounds = 1;
            new_hopper.voting_configuration.number_of_allowed_veto_rounds = 1;
            new_hopper.voting_configuration.number_of_displayed_voting_categories = 1;
        }

        session_parameters->m_parameters.matchmaking_hopper.set(&new_hopper);
    }

    {
        s_network_session_matchmaking_hopper_list new_hopper_list;

        memset(&new_hopper_list, 0, sizeof(new_hopper_list));
        new_hopper_list.hopper_load_status = hopper_load_status;
        new_hopper_list.session_membership_version = session_membership->update_number();
        new_hopper_list.arena_season = current_season;

        if (hopper_load_status == _network_files_load_complete)
        {
            s_network_session_matchmaking_hopper_for_list * hopper_for_list = new_hopper_list.entries;
            s_network_session_matchmaking_hopper_category * category = new_hopper_list.hopper_categories;
            unsigned short hopper_identifier;

            for (long category_index = 0; category_index < NUMBEROF(new_hopper_list.hopper_categories); category_index++)
            {
                s_game_hopper_custom_category const * source_category = multiplayer_game_hopper_get_category_from_index(category_index);

                if (source_category == NULL)
                {
                    break;
                }

                category->category_identifier = source_category->category_identifier;
                memcpy(
                    category->name,
                    source_category->name,
                    int_min<unsigned int>(NUMBEROF(category->name), strlen(reinterpret_cast<char const *>(source_category->name)) + 1));
                category->category_image_index = source_category->category_image_index;
                category++;
                new_hopper_list.category_count++;
            }

            for (long hopper_index = 0; hopper_index < NUMBEROF(new_hopper_list.entries); hopper_index++)
            {
                hopper_identifier = multiplayer_game_hopper_get_hopper_identifier(hopper_index);

                if (hopper_identifier == static_cast<unsigned short>(NONE))
                {
                    break;
                }

                c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_hopper_configuration(hopper_identifier);

                hopper_for_list->identifier = hopper_identifier;
                hopper_for_list->category_identifier = hopper_configuration->get_hopper_category_identifier();
                hopper_for_list->category_index = hopper_configuration->get_hopper_category_index();
                hopper_for_list->hopper_equivalency_id = hopper_configuration->get_hopper_equivalency_id();
                hopper_for_list->hopper_image_index = hopper_configuration->get_image_index();
                hopper_for_list->is_hopper_visible = multiplayer_game_hopper_is_hopper_visible(hopper_identifier, session_membership);
                hopper_for_list->is_hopper_playable = multiplayer_game_is_playable(hopper_identifier, true, true, session_membership, NULL) == _session_game_start_error_none;
                hopper_for_list->is_skill_visible = false;
                hopper_for_list->game_type = hopper_configuration->get_games_game_type();
                hopper_for_list->player_investment_category = hopper_configuration->get_player_investment_category();
                memcpy(
                    hopper_for_list->name,
                    hopper_configuration->get_name(),
                    MIN(32, strlen(reinterpret_cast<char const *>(hopper_configuration->get_name())) + 1));

                if (hopper_for_list->is_hopper_visible)
                {
                    new_hopper_list.visible_category_mask.set(hopper_for_list->category_index, true);
                }

                hopper_for_list++;
                new_hopper_list.count++;
            }
        }

        session_parameters->m_parameters.matchmaking_hopper_list.set(&new_hopper_list);
    }
}

void c_life_cycle_state_handler_pre_game::squad_game_start_status_update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_membership const * session_membership = squad_session->get_session_membership();
    c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
    long host_peer_index = session_membership->host_peer_index();
    long leader_peer_index = session_membership->leader_peer_index();
    bool is_live = squad_session->session_class() == _network_session_class_xbox_live;
    bool is_matchmaking = network_squad_session_get_start_mode() == _network_game_start_mode_matchmaking;
    bool is_loading = false;
    bool in_activities = network_squad_session_get_ui_game_mode() == _gui_game_mode_campaign;
    unsigned short hopper_identifier = static_cast<unsigned short>(NONE);
    e_campaign_id campaign_id = _campaign_id_none;
    e_map_id map_id = _map_id_none;
    c_flags<long, unsigned long, 16> player_without_harddrive_mask;
    c_flags<long, unsigned long, 16> player_required_leader_mask;
    c_flags<long, unsigned long, 16> player_is_user_created_content_not_allowed_mask;
    c_flags<long, unsigned long, 16> player_with_detatched_controller_mask;
    s_network_session_parameter_game_start_status const * status = NULL;
    s_network_session_parameter_game_start_status new_status;

    if (session_parameters->m_parameters.game_start_status.get_allowed())
    {
        status = session_parameters->m_parameters.game_start_status.get();
    }

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (session_membership->is_player_valid(player_index))
        {
            s_network_session_player const * player = session_membership->get_player(player_index);
            s_network_session_peer const * peer = session_membership->get_peer(player->peer_index);

            if (!network_join_is_any_join_in_progress() && !peer->has_hard_drive)
            {
                player_without_harddrive_mask.set(player_index, true);
            }

            if (!network_join_is_any_join_in_progress() && !player->player_data.client.flags.test(_player_configuration_from_client_controller_attached_bit))
            {
                player_with_detatched_controller_mask.set(player_index, true);
            }

            if (player->peer_index == host_peer_index && player->peer_index != leader_peer_index && player_required_leader_mask.is_clear())
            {
                player_required_leader_mask.set(player_index, true);
            }

            if (!player->player_data.client.flags.test(_is_user_created_content_allowed_bit))
            {
                player_is_user_created_content_not_allowed_mask.set(player_index, true);
            }
        }
    }

    memset(&new_status, 0, sizeof(new_status));

    if (is_matchmaking)
    {
        hopper_identifier = multiplayer_game_hopper_get_current_hopper_identifier();
    }

    if (is_live && !online_is_connected_to_live())
    {
        new_status.start_error = _session_game_start_error_must_be_connected_to_live_in_live_lobby;
    }

    if (network_globals.m_detached_controller_check_disabled)
    {
        player_with_detatched_controller_mask.clear();
    }

    if (!player_with_detatched_controller_mask.is_clear())
    {
        new_status.start_error = _session_game_start_error_user_controller_not_attached;
        new_status.player_error_mask = player_with_detatched_controller_mask;
    }

    if (new_status.start_error == _session_game_start_error_none)
    {
        new_status.start_error = multiplayer_game_is_playable(hopper_identifier, is_live, is_matchmaking, session_membership, &new_status.player_error_mask);
    }

    if (new_status.start_error == _session_game_start_error_none && is_live && is_matchmaking)
    {
        s_network_session_matchmaking_hopper_list const * hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();

        if (hopper_list == NULL || hopper_list->hopper_load_status != _network_files_load_complete)
        {
            new_status.start_error = _session_game_start_error_hopper_specific_file_pending;
        }
    }

    if (!in_activities
        && new_status.start_error == _session_game_start_error_none
        && network_squad_session_get_start_mode() == _network_game_start_mode_none)
    {
        new_status.start_error = _session_game_start_error_no_map_selected;
    }

    if (new_status.start_error == _session_game_start_error_none && network_squad_session_get_start_mode() == _network_game_start_mode_film)
    {
        s_saved_film_description const * description = network_squad_session_get_film();

        if (!network_join_is_any_join_in_progress() && !player_is_user_created_content_not_allowed_mask.is_clear())
        {
            new_status.start_error = _session_game_start_error_user_content_not_permitted;
            new_status.player_error_mask = player_is_user_created_content_not_allowed_mask;
        }
        else if (session_membership->get_player_count() > 1)
        {
            new_status.start_error = _session_game_start_error_theater_too_many_players;
        }
        else if (!network_join_is_any_join_in_progress() && !player_without_harddrive_mask.is_clear())
        {
            new_status.start_error = _session_game_start_error_theater_must_have_hard_drive;
            new_status.player_error_mask = player_without_harddrive_mask;
        }
        else if (host_peer_index != leader_peer_index)
        {
            new_status.start_error = _session_game_start_error_theater_leader_must_be_host;
            new_status.player_error_mask = player_required_leader_mask;
        }
        else if (description == NULL
            || description->category == 0
            || description->category == 6)
        {
            if (description == NULL || description->category == 0)
            {
                new_status.start_error = _session_game_start_error_no_film_selected;
            }
            else
            {
                new_status.start_error = _session_game_start_error_invalid_film_selected;
            }
        }
        else if (!user_interface_session_parameters_are_valid_for_ui_game_mode(session_parameters))
        {
            new_status.start_error = _session_game_start_error_invalid_film_selected;
        }

        if (new_status.start_error == _session_game_start_error_none && description->campaign_id != _campaign_id_none)
        {
            for (long peer_index = session_membership->get_first_peer(); peer_index != NONE; peer_index = session_membership->get_next_peer(peer_index))
            {
                s_network_session_peer const * peer = session_membership->get_peer(peer_index);

                if (peer->player_count > 2)
                {
                    new_status.start_error = _session_game_start_error_too_many_local_players_for_coop;

                    for (e_input_user_index input_user_index = first_input_user(); input_user_index != k_input_user_none; input_user_index = next_input_user(input_user_index))
                    {
                        assert_tag_debug_untracked_jul_11_2011(1022, input_user_index<NUMBEROF(peer->user_player_indices));

                        if (peer->user_player_indices[input_user_index] != NONE)
                        {
                            new_status.player_error_mask.set(peer->user_player_indices[input_user_index], true);
                        }
                    }
                }
            }
        }

        if (new_status.start_error == _session_game_start_error_none
            && !network_join_is_any_join_in_progress()
            && session_parameters->m_parameters.saved_film_description.get_allowed())
        {
            s_saved_film_description const * saved_film = session_parameters->m_parameters.saved_film_description.get();
            c_flags<long, unsigned long, 16> player_incompatible_mask = session_membership->get_player_incompatible_determinism_mask(saved_film->field_220);

            if (!player_incompatible_mask.is_clear())
            {
                new_status.start_error = _session_game_start_error_theater_all_players_not_compatible_with_film;
                new_status.player_error_mask = player_incompatible_mask;
            }
        }
    }
    else if (new_status.start_error == _session_game_start_error_none && !in_activities && !is_matchmaking)
    {
        if (!network_squad_session_get_map(&campaign_id, &map_id))
        {
            new_status.start_error = _session_game_start_error_no_map_selected;
        }

        if (new_status.start_error == _session_game_start_error_none && !player_is_user_created_content_not_allowed_mask.is_clear())
        {
            c_map_variant const * map_variant = network_squad_session_get_map_variant();

            if (map_variant != NULL && !map_variant->get_built_in())
            {
                new_status.start_error = _session_game_start_error_user_content_not_permitted;
                new_status.player_error_mask = player_is_user_created_content_not_allowed_mask;
            }
        }

        if (new_status.start_error == _session_game_start_error_none)
        {
            e_gui_game_mode gui_game_mode = session_parameters->m_parameters.ui_game_mode.get_allowed() ? *session_parameters->m_parameters.ui_game_mode.get() : k_gui_game_mode_none;

            if (campaign_id != _campaign_id_none || gui_game_mode == _gui_game_mode_survival_lobby)
            {
                if (new_status.start_error == _session_game_start_error_none
                    && !network_join_is_any_join_in_progress()
                    && session_membership->get_peer_count() > 1
                    && !get_network_configuration().sub_1AF4.m_u8_1AF4)
                {
                    for (long peer_index = session_membership->get_first_peer(); peer_index != NONE; peer_index = session_membership->get_next_peer(peer_index))
                    {
                        s_network_session_peer const * peer = session_membership->get_peer(peer_index);

                        if (!peer->has_hard_drive)
                        {
                            new_status.start_error = _session_game_start_error_coop_player_missing_hdd;

                            for (e_input_user_index input_user_index = first_input_user(); input_user_index != k_input_user_none; input_user_index = next_input_user(input_user_index))
                            {
                                assert_tag_debug_untracked_jul_11_2011(1101, input_user_index<NUMBEROF(peer->user_player_indices));

                                if (peer->user_player_indices[input_user_index] != NONE)
                                {
                                    new_status.player_error_mask.set(peer->user_player_indices[input_user_index], true);
                                }
                            }
                        }
                    }
                }

                if (new_status.start_error == _session_game_start_error_none
                    && !network_join_is_any_join_in_progress()
                    && session_membership->get_peer_count() > 1
                    && get_network_configuration().sub_1AF4.m_u8_1AF5)
                {
                    bool host_has_hard_drive = session_membership->get_host_peer()->has_hard_drive;

                    for (long peer_index = session_membership->get_first_peer(); peer_index != NONE; peer_index = session_membership->get_next_peer(peer_index))
                    {
                        s_network_session_peer const * peer = session_membership->get_peer(peer_index);

                        if (peer->has_hard_drive != host_has_hard_drive)
                        {
                            new_status.start_error = _session_game_start_error_coop_player_hdd_mismatch;

                            for (e_input_user_index input_user_index = first_input_user(); input_user_index != k_input_user_none; input_user_index = next_input_user(input_user_index))
                            {
                                assert_tag_debug_untracked_jul_11_2011(1134, input_user_index<NUMBEROF(peer->user_player_indices));

                                if (peer->user_player_indices[input_user_index] != NONE)
                                {
                                    new_status.player_error_mask.set(peer->user_player_indices[input_user_index], true);
                                }
                            }
                        }
                    }
                }

                long total_player_count = session_membership->get_player_count();

                for (long peer_index = session_membership->get_first_peer(); peer_index != NONE; peer_index = session_membership->get_next_peer(peer_index))
                {
                    s_network_session_peer const * peer = session_membership->get_peer(peer_index);

                    if (peer->player_count > 2)
                    {
                        new_status.start_error = _session_game_start_error_too_many_local_players_for_coop;

                        for (e_input_user_index input_user_index = first_input_user(); input_user_index != k_input_user_none; input_user_index = next_input_user(input_user_index))
                        {
                            assert_tag_debug_untracked_jul_11_2011(1162, input_user_index<NUMBEROF(peer->user_player_indices));

                            if (peer->user_player_indices[input_user_index] != NONE)
                            {
                                new_status.player_error_mask.set(peer->user_player_indices[input_user_index], true);
                            }
                        }
                    }
                }

                if (new_status.start_error == _session_game_start_error_none)
                {
                    if (gui_game_mode == _gui_game_mode_campaign_lobby
                        && (total_player_count < 0 || total_player_count > get_network_configuration().m_u32_05CC))
                    {
                        new_status.start_error = _session_game_start_error_too_many_players_for_network_coop;
                    }
                    else if (gui_game_mode == _gui_game_mode_survival_lobby
                        && (total_player_count < 0 || total_player_count > 4))
                    {
                        new_status.start_error = _session_game_start_error_too_many_players_for_survival;
                    }
                    else if (!network_join_is_any_join_in_progress()
                        && session_membership->get_compatible_determinism_version_from_peers() == NONE)
                    {
                        new_status.start_error = _session_game_start_error_players_incompatible_for_network_coop;
                    }
                }
            }
            else
            {
                c_game_variant const * variant = network_squad_session_get_game_variant();

                if (variant != NULL && game_engine_variant_has_teams(variant))
                {
                    unsigned long team_mask = 0;
                    long team_count = 0;
                    long maximum_teams = game_engine_variant_get_maximum_team_count(variant, map_id);

                    if (maximum_teams == 0)
                    {
                        maximum_teams = k_network_multiplayer_team_maximum;
                    }

                    for (long player_index = session_membership->get_first_player(); player_index != NONE; player_index = session_membership->get_next_player(player_index))
                    {
                        s_player_configuration const * player_data = session_membership->get_player_data(player_index);

                        if (VALID_INDEX(player_data->host.team_index, k_network_multiplayer_team_maximum) && !TEST_BIT(team_mask, player_data->host.team_index))
                        {
                            SET_FLAG(team_mask, player_data->host.team_index, true);
                            team_count++;
                        }
                    }

                    if (team_count > maximum_teams)
                    {
                        new_status.start_error = _session_game_start_error_too_many_teams;
                    }
                }

                switch (gui_game_mode)
                {
                case _gui_game_mode_map_editor_lobby:
                    if (session_membership->get_player_count() > get_network_configuration().m_u32_05D0)
                    {
                        new_status.start_error = _session_game_start_error_forge_too_many_players;
                    }
                    break;
                }
            }
        }
    }

    if (!in_activities
        && new_status.start_error == _session_game_start_error_none
        && !network_join_is_any_join_in_progress())
    {
        if (is_matchmaking)
        {
            assert_tag_debug_untracked_jul_11_2011(1257, map_id == _map_id_none);
        }
        else if (!network_squad_session_get_map(&campaign_id, &map_id))
        {
            new_status.start_error = _session_game_start_error_no_map_selected;
        }
        else if (map_id == _map_id_none)
        {
            new_status.start_error = _session_game_start_error_no_map_selected;
        }

        if (new_status.start_error == _session_game_start_error_none)
        {
            long session_progress_percentage = 0;
            c_flags<long, unsigned long, 16> user_mask;
            e_network_session_map_status map_status = network_squad_session_get_map_precache_status(map_id, &session_progress_percentage, &user_mask);

            switch (map_status)
            {
            case _network_session_map_status_failed:
                new_status.start_error = _session_game_start_error_map_load_failure;
                new_status.player_error_mask = user_mask;
                break;

            case _network_session_map_status_none:
            case _network_session_map_status_precaching:
                is_loading = true;
                new_status.start_error = _session_game_start_error_map_load_precaching;
                new_status.player_error_mask.clear();
                // fall through

            case _network_session_map_status_precached:
            case _network_session_map_status_loaded:
                new_status.map_load_progress = MIN(MAX(session_progress_percentage, 0), 100);
                status_printf(
                    "session precache progress= %d (%s)",
                    session_progress_percentage,
                    map_status == _network_session_map_status_failed ? "failed" :
                    map_status == _network_session_map_status_none ? "none" :
                    map_status == _network_session_map_status_precaching ? "precaching" :
                    map_status == _network_session_map_status_precached ? "precached" :
                    map_status == _network_session_map_status_loaded ? "loaded" :
                    "<unknown precache status>");
                break;
            }

            if (!is_matchmaking && squad_session->is_host())
            {
                bool variants_transmitted = session_parameters->parameter_transmitted_to_peers(_network_session_parameter_17)
                    && session_parameters->parameter_transmitted_to_peers(_network_session_parameter_18);

                if (variants_transmitted)
                {
                    bool no_incoming_variants = !session_parameters->parameter_incoming_change_request(_network_session_parameter_17)
                        && !session_parameters->parameter_incoming_change_request(_network_session_parameter_18);

                    if (no_incoming_variants)
                    {
                        // every peer has both variants and no replacement is on its way
                    }
                    else
                    {
                        if (session_parameters->parameter_incoming_change_request(_network_session_parameter_17))
                        {
                            is_loading |= network_time_since(session_parameters->m_parameters.game_variant.get_last_change_request_chunk_receive_time()) <= 5000u;
                        }

                        if (session_parameters->parameter_incoming_change_request(_network_session_parameter_18))
                        {
                            is_loading |= network_time_since(session_parameters->m_parameters.map_variant.get_last_change_request_chunk_receive_time()) <= 5000u;
                        }
                    }
                }
                else
                {
                    is_loading = true;
                }
            }
        }
    }

    if (!is_matchmaking
        && !in_activities
        && new_status.start_error == _session_game_start_error_none
        && !network_join_is_any_join_in_progress()
        && session_parameters->m_parameters.ui_game_mode.get_allowed())
    {
        e_gui_game_mode const * game_mode = session_parameters->m_parameters.ui_game_mode.get();
        t_network_session_parameter_mask required_parameter_mask = user_interface_get_required_session_parameter_mask_for_ui_game_mode(*game_mode);

        if (new_status.start_error == _session_game_start_error_none && required_parameter_mask.test(_network_session_parameter_17))
        {
            bool game_variant_valid = true;

            if (!session_parameters->m_parameters.game_variant.get_allowed())
            {
                game_variant_valid = false;
            }
            else if (session_parameters->m_parameters.game_variant.get() == NULL)
            {
                game_variant_valid = false;
            }
            else
            {
                c_game_variant const * game_variant = session_parameters->m_parameters.game_variant.get();
                e_game_engine_type game_engine_index = game_variant->get_game_engine_index();

                switch (*game_mode)
                {
                case _gui_game_mode_campaign_lobby:
                    if (game_engine_index != 3)
                    {
                        game_variant_valid = false;
                    }
                    break;

                case _gui_game_mode_survival_lobby:
                    if (game_engine_index != 4)
                    {
                        game_variant_valid = false;
                    }
                    break;

                case _gui_game_mode_custom_games_lobby:
                    if (game_engine_index != 2)
                    {
                        game_variant_valid = false;
                    }
                    break;

                case _gui_game_mode_map_editor_lobby:
                    if (game_engine_index != 1)
                    {
                        game_variant_valid = false;
                    }
                    break;

                case _gui_game_mode_matchmaking_lobby:
                case _gui_game_mode_firefight:
                    break;
                }
            }

            if (!game_variant_valid)
            {
                new_status.start_error = _session_game_start_error_no_game_variant_selected;
            }
        }

        if (new_status.start_error == _session_game_start_error_none && required_parameter_mask.test(_network_session_parameter_18))
        {
            bool map_variant_valid = true;

            if (!session_parameters->m_parameters.map_variant.get_allowed())
            {
                map_variant_valid = false;
            }
            else if (session_parameters->m_parameters.map_variant.get() == NULL)
            {
                map_variant_valid = false;
            }

            if (!map_variant_valid)
            {
                new_status.start_error = _session_game_start_error_no_map_selected;
            }
        }

        if (new_status.start_error == _session_game_start_error_none
            && required_parameter_mask.test(_network_session_parameter_17)
            && required_parameter_mask.test(_network_session_parameter_18)
            && !map_variant_compatible_with_game_variant(session_parameters->m_parameters.map_variant.get(), session_parameters->m_parameters.game_variant.get()))
        {
            new_status.start_error = _session_game_start_error_map_variant_incompatible_with_game_variant;
        }
    }

    if (new_status.start_error == _session_game_start_error_none)
    {
        s_network_active_roster_incoming_join_session_data join_data;

        if (network_active_roster_incoming_join_in_progress(&join_data))
        {
            new_status.start_error = _session_game_start_error_incoming_join_in_progress;
        }
    }

    if (new_status.start_error != _session_game_start_error_none)
    {
        set_status_string(network_game_start_error_to_string(new_status.start_error));
        new_status.start_status = _session_game_start_status_error;
    }
    else if (in_activities)
    {
        new_status.start_status = _session_game_start_status_activities;
    }
    else if (is_loading)
    {
        new_status.start_status = _session_game_start_status_loading;
    }
    else if (network_join_is_any_join_in_progress())
    {
        new_status.start_status = _session_game_start_status_join_in_progress;
    }
    else if (network_squad_session_get_countdown_timer() >= 0)
    {
        new_status.start_status = _session_game_start_status_countdown;
    }
    else
    {
        new_status.start_status = _session_game_start_status_ready;
    }

    squad_game_start_warning_update(squad_session, &new_status);

    if (status == NULL || memcmp(status, &new_status, sizeof(new_status)) != 0)
    {
        session_parameters->m_parameters.game_start_status.set(&new_status);
    }
}

void c_life_cycle_state_handler_pre_game::squad_game_start_warning_update(c_network_session const * squad_session, s_network_session_parameter_game_start_status * status)
{
    c_network_session_membership const * session_membership = squad_session->get_session_membership();

    status->start_warning = _session_game_start_warning_none;
    status->player_warning_mask.clear();

    for (long player_index = session_membership->get_first_player(); player_index != NONE; player_index = session_membership->get_next_player(player_index))
    {
        s_network_session_player const * player = session_membership->get_player(player_index);
        s_network_session_peer const * peer = session_membership->get_peer(player->peer_index);

        if (peer->game_start_warning != _session_game_start_warning_none)
        {
            if (status->start_warning == _session_game_start_warning_none)
            {
                status->start_warning = peer->game_start_warning;
                status->player_warning_mask.set(player_index, true);
            }
            else if (peer->game_start_warning == status->start_warning)
            {
                status->player_warning_mask.set(player_index, true);
            }
        }
    }
}

void c_life_cycle_state_handler_pre_game::clean_disallowed_parameters(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_parameters * session_parameters = squad_session->get_session_parameters();

    if (session_parameters->m_parameters.ui_game_mode.get_allowed()
        && (*session_parameters->m_parameters.ui_game_mode.get() == _gui_game_mode_campaign_lobby || *session_parameters->m_parameters.ui_game_mode.get() == _gui_game_mode_survival_lobby)
        && session_parameters->m_parameters.map.get_allowed()
        && session_parameters->m_parameters.map.change_request_allowed())
    {
        e_map_id map_id = session_parameters->m_parameters.map.get()->map_id;
        s_level_datum level_datum;

        if (levels_try_and_get_campaign_map(map_id, &level_datum) && !level_datum.flags.test(_level_visible_in_ui))
        {
            s_network_session_parameter_map session_parameter_map;

            memset(&session_parameter_map, 0, sizeof(session_parameter_map));
            session_parameter_map.campaign_id = _campaign_id_default;
            session_parameter_map.map_id = _map_id_first;
            levels_get_path(session_parameter_map.campaign_id, session_parameter_map.map_id, session_parameter_map.scenario_path, NUMBEROF(session_parameter_map.scenario_path));
            session_parameters->m_parameters.map.request_change(&session_parameter_map);
            generate_event(_event_warning, "life_cycle:pre_game: map id %d was set but it's not supposed to be visible in the UI so we're setting it back to the default", map_id);
        }
    }
}
