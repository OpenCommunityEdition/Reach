#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_in_game.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_in_game.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\levels.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_lsp_leaderboard.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_game.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\sound\game_sound.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool saved_film_manager_open_film_for_reading(s_saved_film_reference const * film_reference);
bool saved_film_manager_should_record_film(s_game_options const * options);
s_game_options const * saved_film_manager_get_current_game_options(void);
bool build_matchmaking_game_options_from_session_parameters(
    s_network_session_matchmaking_hopper const * hopper,
    s_network_session_parameter_matchmaking_game_configuration const * game_configuration,
    s_network_session_matchmaking_hopper_list const * hopper_list,
    s_game_matchmaking_options * options);

/* ---------- globals */

/* ---------- public code */

#define IN_GAME_HANDLED_SIMULATION_ABORT(self) (*reinterpret_cast<bool *>(&(self)->m_pad_51[0x51 - 0x51]))
#define IN_GAME_HANDLED_SIGN_OUT(self) (*reinterpret_cast<bool *>(&(self)->m_pad_51[0x52 - 0x51]))
#define IN_GAME_GAME_TERMINATION_TIMESTAMP(self) (*reinterpret_cast<unsigned long *>(&(self)->m_pad_51[0x54 - 0x51]))
#define IN_GAME_SIMULATION_ABORTED_TIMESTAMP(self) (*reinterpret_cast<unsigned long *>(&(self)->m_pad_51[0x58 - 0x51]))
#define IN_GAME_GAME_INSTANCE(self) (*reinterpret_cast<unsigned __int64 *>(&(self)->m_pad_51[0x60 - 0x51]))

void c_life_cycle_state_handler_in_game::initialize(c_life_cycle_state_manager * manager)
{
    c_life_cycle_state_handler_flags parent_flags;
    parent_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_in_game,
        &parent_flags,
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL));
    IN_GAME_GAME_INSTANCE(this) = static_cast<unsigned __int64>(NONE);
    IN_GAME_HANDLED_SIGN_OUT(this) = false;
}

void c_life_cycle_state_handler_in_game::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_in_game::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
    bool ditch_session = false;
    bool sign_out_occurred = false;

    {
        e_gui_game_mode ui_game_mode = network_squad_session_get_ui_game_mode();
        switch (ui_game_mode)
        {
        case _gui_game_mode_map_editor_lobby:
            squad_session->set_mode_based_maximum_player_count(get_network_configuration().m_u32_05D0);
            break;
        case _gui_game_mode_campaign_lobby:
            network_squad_session_set_closed_status(_network_session_closed_2);
            break;
        case _gui_game_mode_survival_lobby:
            network_squad_session_set_closed_status(_network_session_closed_5);
            break;
        case _gui_game_mode_theater_lobby:
            network_squad_session_set_closed_status(_network_session_closed_3);
            break;
        default:
            break;
        }
    }

    if (m_flags.test(_life_cycle_state_handler_in_game_map_load_pending_bit))
    {
        if (!main_game_change_in_progress())
        {
            if (!squad_has_required_session_parameters())
            {
                if (squad_session->is_host())
                {
                    generate_event(
                        _event_error,
                        "networking:logic:life_cycle:in_game: squad host without required session parameters [current %I64d], cannot load map",
                        squad_session_parameters->get_valid_parameter_mask());
                    ditch_session = true;
                }
            }
            else if (begin_load_map(squad_session, false))
            {
                m_flags.set(_life_cycle_state_handler_in_game_map_load_pending_bit, false);
            }
            else
            {
                generate_event(
                    _event_error,
                    "networking:logic:life_cycle:in_game: begin_load_map failed even though we have all required session parameters");
                ditch_session = true;
            }
        }
    }
    else if (IN_GAME_GAME_INSTANCE(this) == NONE)
    {
        IN_GAME_GAME_INSTANCE(this) = end_load_map(squad_session);
    }
    else
    {
        c_life_cycle_helpers::update_main_menu_precaching();

        if (simulation_aborted())
        {
            if (c_life_cycle_helpers::update_simulation_aborted(
                squad_session,
                &IN_GAME_HANDLED_SIMULATION_ABORT(this),
                &IN_GAME_SIMULATION_ABORTED_TIMESTAMP(this)))
            {
            }
            else
            {
                ditch_session = true;
            }
        }
        else
        {
            bool game_terminated = false;

            c_life_cycle_helpers::update_sign_out_detection(&IN_GAME_HANDLED_SIGN_OUT(this), &sign_out_occurred);
            c_life_cycle_helpers::update_game_termination(
                squad_session,
                IN_GAME_GAME_INSTANCE(this),
                &IN_GAME_GAME_TERMINATION_TIMESTAMP(this),
                &game_terminated);

            if (game_terminated)
            {
                generate_event(_event_message, "networking:logic:life_cycle:in_game: the game has terminiated, time to move on");
                squad_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_end_game_write_stats);
            }

            if (game_in_progress() && game_options_get()->game_instance == IN_GAME_GAME_INSTANCE(this))
            {
                c_network_session_parameters const * session_parameters = squad_session->get_session_parameters();
                if (session_parameters->m_parameters.map.get_allowed())
                {
                    s_network_session_parameter_map const * map = session_parameters->m_parameters.map.get();
                    s_game_options const * desired_game_options = game_options_get();
                    if (desired_game_options->campaign_id != map->campaign_id || desired_game_options->map_id != map->map_id)
                    {
                        IN_GAME_GAME_INSTANCE(this) = static_cast<unsigned __int64>(NONE);
                        m_flags.set(_life_cycle_state_handler_in_game_map_load_pending_bit, true);
                    }
                }
            }
        }
    }

    if (squad_session->is_host())
    {
        s_network_session_parameter_game_start_status const * status = NULL;
        s_network_session_parameter_game_start_status new_status;
        e_campaign_id campaign_id = _campaign_id_none;
        e_map_id map_id = _map_id_none;

        validate_host_session_parameters(squad_session);

        if (squad_session_parameters->m_parameters.game_start_status.get_allowed())
        {
            status = squad_session_parameters->m_parameters.game_start_status.get();
        }

        memset(&new_status, 0, sizeof(new_status));

        if (network_squad_session_get_map(&campaign_id, &map_id) && map_id != _map_id_none)
        {
            long session_progress_percentage = 0;
            c_flags<long, unsigned long, 16> user_mask;
            e_network_session_map_status map_status = network_squad_session_get_map_precache_status(
                map_id,
                &session_progress_percentage,
                &user_mask);

            switch (map_status)
            {
            case _network_session_map_status_failed:
                new_status.start_error = _session_game_start_error_map_load_failure;
                new_status.player_error_mask = user_mask;
                break;

            case _network_session_map_status_none:
            case _network_session_map_status_precaching:
                new_status.start_error = _session_game_start_error_map_load_precaching;
                new_status.player_error_mask.clear();
            case _network_session_map_status_precached:
            case _network_session_map_status_loaded:
                new_status.map_load_progress = (session_progress_percentage > 0 ? session_progress_percentage : 0) < 100
                    ? (session_progress_percentage > 0 ? session_progress_percentage : 0)
                    : 100;
                break;

            default:
                break;
            }
        }

        if (new_status.start_error != _session_game_start_error_none)
        {
            new_status.start_status = _session_game_start_status_error;
        }

        if (status == NULL || memcmp(status, &new_status, sizeof(new_status)) != 0)
        {
            squad_session_parameters->m_parameters.game_start_status.set(&new_status);
        }
    }

    if (sign_out_occurred || ditch_session)
    {
        generate_event(_event_error, "networking:logic:life_cycle:in_game: fatal error encountered, ditching the session");

        if (game_in_progress() && game_is_campaign() && (!simulation_aborted() || simulation_get_aborted_reason() != _simulation_abort_reason_2))
        {
            main_save_and_exit_campaign_immediately();
        }

        if (sign_out_occurred)
        {
            generate_event(_event_message, "networking:logic:life_cycle:in_game: disconnecting the session immediately");
            squad_session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
        }
        else if (squad_session->is_host())
        {
            generate_event(_event_message, "networking:logic:life_cycle:in_game: host ditching the session authoritatively");
        }
        else
        {
            generate_event(_event_message, "networking:logic:life_cycle:in_game: peer ditching the session, must disband and reestablish");
            squad_session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
        }

        squad_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_end_game_write_stats);
    }
}

bool c_network_session::set_mode_based_maximum_player_count(long maximum_player_count)
{
    return set_privacy_details(_network_session_privacy_none, _network_session_closed_none, NONE, maximum_player_count);
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_in_game::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();

    if (main_game_change_in_progress())
    {
        result = _life_cycle_state_transition_unchanged;
    }
    else
    {
        switch (c_life_cycle_helpers::session_get_life_cycle_state(squad_session))
        {
        case _life_cycle_state_in_game:
            result = _life_cycle_state_transition_unchanged;
            break;

        default:
            manager->request_state_change(
                _life_cycle_state_end_game_write_stats,
                c_life_cycle_helpers::session_get_life_cycle_state_token(squad_session),
                0,
                NULL);
            result = _life_cycle_state_transition_change_requested;
            break;
        }
    }

    return result;
}

void c_life_cycle_state_handler_in_game::enter(c_life_cycle_state_handler * from_handler, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(342, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(343, entry_data==NULL);

    c_life_cycle_state_handler::enter(from_handler, 0, NULL);

    IN_GAME_GAME_INSTANCE(this) = static_cast<unsigned __int64>(NONE);
    m_flags.clear();
    m_flags.set(_life_cycle_state_handler_in_game_map_load_pending_bit, true);
    IN_GAME_HANDLED_SIMULATION_ABORT(this) = false;
    IN_GAME_GAME_TERMINATION_TIMESTAMP(this) = 0;
    IN_GAME_SIMULATION_ABORTED_TIMESTAMP(this) = static_cast<unsigned long>(NONE);

    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    squad_session->set_speculative_host_migration_enabled(false);
    if (network_squad_session_get_ui_game_mode() == _gui_game_mode_map_editor_lobby)
    {
        squad_session->set_mode_based_maximum_player_count(get_network_configuration().m_u32_05D0);
    }

    network_squad_session_set_closed_status(_network_session_closed_not_closed);
    network_join_set_join_queue_mode(_network_join_queue_mode_1);
    player_rewards_notify_game_starting();
}

void c_life_cycle_state_handler_in_game::exit(c_life_cycle_state_handler * to_handler)
{
    c_life_cycle_state_handler::exit(to_handler);

    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    squad_session->set_speculative_host_migration_enabled(false);
    squad_session->set_mode_based_maximum_player_count(0);

    if (game_in_progress() && (game_options_get()->game_instance == IN_GAME_GAME_INSTANCE(this) || game_is_playback()))
    {
        simulation_end(_simulation_abort_reason_0);
    }
    else
    {
        generate_event(_event_message, "networking:logic:life-cycle:in-game: not calling simulation_end() on exit due to game instance");
    }

    if (to_handler->get_state() != _life_cycle_state_end_game_write_stats && !main_game_change_in_progress())
    {
        bool launch_main_menu = true;
        if (m_flags.test(_life_cycle_state_handler_in_game_core_load_pending_bit))
        {
            generate_event(_event_warning, "networking:logic:life-cycle:in-game: not launching main menu due to pending core load");
            launch_main_menu = false;
        }
        if (launch_main_menu)
        {
            main_menu_launch();
        }
    }

    if (to_handler->get_state() != _life_cycle_state_end_game_write_stats)
    {
        network_banhammer_upload_network_statistics();
    }
    else
    {
        c_life_cycle_helpers::handle_in_game_or_match_exit_for_game_results();
    }

    simulation_must_close_saved_film();
}

void c_life_cycle_state_handler_in_game::notify_core_load(void)
{
    m_flags.set(_life_cycle_state_handler_in_game_core_load_pending_bit, true);
}

bool build_matchmaking_game_options_from_session_parameters(
    s_network_session_matchmaking_hopper const * hopper,
    s_network_session_parameter_matchmaking_game_configuration const * game_configuration,
    s_network_session_matchmaking_hopper_list const * hopper_list,
    s_game_matchmaking_options * options)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(466, hopper);
    assert_tag_debug_untracked_jul_11_2011(467, hopper_list);

    memset(options, 0, sizeof(*options));
    options->hopper_identifier = hopper->identifier;
    options->hopper_type = hopper->xlast_index;
    options->flags.set(
        _game_matchmaking_options_flag_1,
        hopper->flags.test(_network_session_matchmaking_hopper_ranked_bit));
    options->flags.set(
        _game_matchmaking_options_flag_0,
        hopper->flags.test(_network_session_matchmaking_hopper_team_game_bit));
    options->flags.set(
        _game_matchmaking_options_flag_2,
        hopper->flags.test(_network_session_matchmaking_hopper_arena_lsp_stats_bit));
    options->flags.set(
        _game_matchmaking_options_flag_3,
        hopper->flags.test(_network_session_matchmaking_hopper_high_score_leaderboard_bit));
    options->flags.set(
        _game_matchmaking_options_flag_4,
        hopper->flags.test(_network_session_matchmaking_hopper_ffa_scoring_for_leaderboard_writes_bit));
    options->flags.set(
        _game_matchmaking_options_flag_5,
        game_configuration->flags.test(_matchmaking_game_configuration_auto_film_upload_bit));

    {
        bool found_hopper_name = false;
        for (long hopper_index = 0; hopper_index < hopper_list->count; hopper_index++)
        {
            if (hopper_list->entries[hopper_index].identifier == options->hopper_identifier)
            {
                utf8_string_to_wchar_string(
                    hopper_list->entries[hopper_index].name,
                    options->hopper_name,
                    NUMBEROF(options->hopper_name),
                    NULL);
                found_hopper_name = true;
                break;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(502, found_hopper_name);
    }

    options->field_48 = hopper->draw_probability;
    options->field_4C = hopper->beta;
    options->field_50 = hopper->tau;
    options->field_54 = *reinterpret_cast<c_flags_no_init<long, unsigned char, 1> const *>(&hopper->player_investment_category);
    options->field_58 = *reinterpret_cast<c_flags_no_init<long, long, 1> const *>(&hopper->posse_formation);
    options->field_5C = hopper->jackpot;
    options->field_60 = hopper->jackpot_seconds;
    options->game_configuration = *reinterpret_cast<s_matchmaking_game_configuration_data const *>(&game_configuration->game_configuration);

    if (options->flags.test(_game_matchmaking_options_flag_2))
    {
        options->season_id = network_lsp_leaderboard_get_current_season();
    }

    if (options->flags.test(_game_matchmaking_options_flag_0))
    {
        options->team_flags = hopper->valid_teams;
        for (e_multiplayer_team team_index = _multiplayer_team_first; team_index <= _multiplayer_team_last; team_index++)
        {
            if (options->team_flags.test(team_index))
            {
                options->teams[team_index].model_override_type = hopper->teams[team_index].model_override_type;
            }
        }
    }
    else
    {
        options->model_override_type = hopper->model_override_type;
    }

    return success;
}

bool c_life_cycle_state_handler_in_game::begin_load_map(c_network_session * session, bool is_matchmaking)
{
    bool pre_conditions_met = true;
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(551, !session->disconnected());
    assert_tag_debug_untracked_jul_11_2011(552, !session->leaving_session());

    c_network_session_parameters * session_parameters = session->get_session_parameters();
    bool local_machine_is_host = false;
    s_machine_identifier local_machine_identifier;
    unsigned long const * random_seed = NULL;
    unsigned __int64 const * game_instance = NULL;
    e_language const * language = NULL;
    long const * determinism_version = NULL;
    c_game_variant const * game_variant = NULL;
    c_map_variant const * map_variant = NULL;
    e_campaign_difficulty_level const * campaign_difficulty = NULL;
    e_campaign_metagame_scoring const * metagame_scoring = NULL;
    short const * campaign_insertion_point = NULL;
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> const * active_skulls = NULL;
    e_network_game_simulation_protocol const * simulation_protocol = NULL;
    game_machine_options const * machine_options = NULL;
    game_player_options const * player_options = NULL;
    long player_count = 0;
    long peer_count = 0;
    long local_peer_index = NONE;
    e_network_session_class session_class = session->session_class();
    s_network_session_parameter_map const * map = NULL;
    e_gui_game_mode const * gui_game_mode = NULL;
    s_saved_film_description const * saved_film_description = NULL;
    s_network_session_matchmaking_hopper const * hopper = NULL;
    s_network_session_parameter_matchmaking_game_configuration const * matchmaking_game_configuration = NULL;
    s_network_session_matchmaking_hopper_list const * hopper_list = NULL;
    s_game_options options;

    gui_game_mode = session_parameters->m_parameters.ui_game_mode.get();
    if (gui_game_mode == NULL)
    {
        generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get gui game mode session parameters");
        pre_conditions_met = false;
    }

    map = session_parameters->m_parameters.map.get();
    if (map == NULL)
    {
        generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get map from session parameters");
        pre_conditions_met = false;
    }

    if (gui_game_mode != NULL && *gui_game_mode != _gui_game_mode_theater_lobby)
    {
        game_instance = session_parameters->m_parameters.game_instance.get();
        if (game_instance == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get game instance from session parameters");
            pre_conditions_met = false;
        }

        random_seed = session_parameters->m_parameters.random_seed.get();
        if (random_seed == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get random seed from session parameters");
            pre_conditions_met = false;
        }

        simulation_protocol = session_parameters->m_parameters.simulation_protocol.get();
        if (simulation_protocol == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get simulation protocol from session parameters");
            pre_conditions_met = false;
        }
        else if (!VALID_INDEX(*simulation_protocol, k_network_game_simulation_protocol_count))
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, simulation protocol [%d] is invalid", *simulation_protocol);
            pre_conditions_met = false;
        }

        if (!session_parameters->m_parameters.initial_participants.get(&machine_options, &player_options))
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get initial participants from session parameters");
            pre_conditions_met = false;
        }

        if (machine_options == NULL || player_options == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, initial participants not found");
            pre_conditions_met = false;
        }
        else
        {
            unsigned long player_valid_mask = 0;
            for (long player_index = 0; player_index < k_maximum_players; player_index++)
            {
                if (player_options[player_index].valid)
                {
                    SET_FLAG(player_valid_mask, player_index, true);
                }
            }

            if (machine_options->machine_valid_mask == 0 || player_valid_mask == 0)
            {
                generate_event(
                    _event_error,
                    "networking:logic:life-cycle:in_game: can not load map, machine/player array [0x%04X/0x%04X] is empty",
                    machine_options->machine_valid_mask,
                    player_valid_mask);
                pre_conditions_met = false;
            }
        }
    }

    if (is_matchmaking)
    {
        hopper = session_parameters->m_parameters.matchmaking_hopper.get();
        if (hopper == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: matchmade game, but hopper not found");
            pre_conditions_met = false;
        }

        hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
        if (hopper_list == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: matchmade game, but hopper list not found");
            pre_conditions_met = false;
        }

        matchmaking_game_configuration = session_parameters->m_parameters.matchmaking_game_configuration.get();
        if (matchmaking_game_configuration == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: matchmade game, but game configuration not found");
            pre_conditions_met = false;
        }

        if (gui_game_mode != NULL && *gui_game_mode != _gui_game_mode_matchmaking_lobby)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: matchmade game, but gui game mode is not matchmaking?");
            pre_conditions_met = false;
        }
    }

    if (gui_game_mode != NULL && (*gui_game_mode == _gui_game_mode_campaign_lobby || *gui_game_mode == _gui_game_mode_survival_lobby))
    {
        language = session_parameters->m_parameters.language.get();
        determinism_version = session_parameters->m_parameters.determinism_version.get();
        campaign_difficulty = session_parameters->m_parameters.campaign_difficulty.get();
        metagame_scoring = session_parameters->m_parameters.campaign_metagame_scoring.get();
        campaign_insertion_point = session_parameters->m_parameters.campaign_insertion_point.get();
        active_skulls = session_parameters->m_parameters.campaign_active_skulls.get();

        if (language == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get language from session parameters");
            pre_conditions_met = false;
        }
        else if (determinism_version == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get determinism version from session parameters");
            pre_conditions_met = false;
        }
        else if (*determinism_version == NONE)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: invalid determinism version, can't continue");
            pre_conditions_met = false;
        }
        else if (campaign_difficulty == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get campaign difficulty from session parameters");
            pre_conditions_met = false;
        }
        else if (active_skulls == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get campaign active skulls from session parameters");
            pre_conditions_met = false;
        }
        else if (metagame_scoring == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get campaign metagame scoring from session parameters");
            pre_conditions_met = false;
        }
        else if (campaign_insertion_point == NULL)
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get campaign inserion point from session parameters");
            pre_conditions_met = false;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(741, *campaign_difficulty==NONE || (*campaign_difficulty>=0 && *campaign_difficulty<k_campaign_difficulty_levels_count));
            assert_tag_debug_untracked_jul_11_2011(742, VALID_INDEX(*language, k_language_count));
            assert_tag_debug_untracked_jul_11_2011(743, VALID_INDEX(*metagame_scoring, k_metagame_scoring_count));
            assert_tag_debug_untracked_jul_11_2011(744, VALID_INDEX(*campaign_insertion_point, k_max_campaign_insertion_points));
        }
    }

    if (session_parameters->m_parameters.game_variant.get_allowed())
    {
        game_variant = session_parameters->m_parameters.game_variant.get();
    }

    if (session_parameters->m_parameters.map_variant.get_allowed())
    {
        map_variant = session_parameters->m_parameters.map_variant.get();
    }

    if (pre_conditions_met && map->map_id == _map_id_none)
    {
        generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, map id is none");
        pre_conditions_met = false;
    }

    if (pre_conditions_met && map->scenario_path[0] == '\0')
    {
        generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, scenario path is empty");
        pre_conditions_met = false;
    }

    if (pre_conditions_met)
    {
        c_network_session_membership const * membership = session->get_session_membership();
        assert_tag_debug_untracked_jul_11_2011(774, membership!=NULL);
        assert_tag_debug_untracked_jul_11_2011(775, session->get_session_membership_update_number()!=NONE);

        local_machine_is_host = membership->is_host();
        transport_secure_address_extract_identifier(
            &membership->get_local_peer()->secure_address,
            reinterpret_cast<s_transport_unique_identifier *>(&local_machine_identifier));
        player_count = membership->get_player_count();
        peer_count = membership->get_peer_count();
        local_peer_index = membership->local_peer_index();
    }

    if (pre_conditions_met)
    {
        if (gui_game_mode != NULL && *gui_game_mode == _gui_game_mode_campaign_lobby)
        {
            if (player_count > 4)
            {
                generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, campaign game with too many players [%d]", player_count);
                pre_conditions_met = false;
            }
        }
        else if (gui_game_mode != NULL && *gui_game_mode == _gui_game_mode_survival_lobby)
        {
            if (player_count > 4)
            {
                generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, campaign game with too many players [%d]", player_count);
                pre_conditions_met = false;
            }
        }
        else if (gui_game_mode != NULL && *gui_game_mode != _gui_game_mode_theater_lobby && *gui_game_mode != _gui_game_mode_matchmaking_lobby)
        {
            if (game_variant == NULL)
            {
                generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, multiplayer game with no game variant?");
                pre_conditions_met = false;
            }
            if (map_variant == NULL)
            {
                generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, multiplayer game with no map variant?");
                pre_conditions_met = false;
            }

            if (pre_conditions_met && map_variant != NULL && map_variant->get_map_id() != map->map_id)
            {
                generate_event(
                    _event_error,
                    "networking:logic:life-cycle:in_game: can not launch game, map variant map id is %d but map map_id is %d.",
                    map_variant->get_map_id(),
                    map->map_id);
                pre_conditions_met = false;
            }

            if (game_variant != NULL && pre_conditions_met)
            {
                e_game_engine_type game_engine_index = game_variant->get_game_engine_index();
                switch (*gui_game_mode)
                {
                case _gui_game_mode_campaign_lobby:
                    if (game_engine_index != _game_engine_type_campaign)
                    {
                        pre_conditions_met = false;
                    }
                    break;
                case _gui_game_mode_survival_lobby:
                    if (game_engine_index != _game_engine_type_survival)
                    {
                        pre_conditions_met = false;
                    }
                    break;
                case _gui_game_mode_custom_games_lobby:
                    if (game_engine_index != _game_engine_type_megalogamengine)
                    {
                        pre_conditions_met = false;
                    }
                    break;
                case _gui_game_mode_map_editor_lobby:
                    if (game_engine_index != _game_engine_type_sandbox)
                    {
                        pre_conditions_met = false;
                    }
                    break;
                default:
                    break;
                }

                if (!pre_conditions_met)
                {
                    generate_event(
                        _event_error,
                        "networking:logic:life-cycle:in_game: game mode is %d but game engine type is %d, cannot launch.",
                        *gui_game_mode,
                        game_engine_index);
                }
            }
        }
    }

    if (pre_conditions_met && is_matchmaking)
    {
        assert_tag_debug_untracked_jul_11_2011(895, hopper);
        {
            bool uses_game_variants = multiplayer_game_hopper_game_type_uses_game_variants(hopper->game_type);
            if (uses_game_variants && game_variant == NULL)
            {
                generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, matchmade game with no game variant?");
                pre_conditions_met = false;
            }
        }
        {
            bool uses_map_variants = multiplayer_game_hopper_game_type_uses_map_variants(hopper->game_type);
            if (uses_map_variants && map_variant == NULL)
            {
                generate_event(_event_error, "networking:logic:life-cycle:in_game: can not load map, matchmade  game with no map variant?");
                pre_conditions_met = false;
            }
        }
        if (hopper->game_type == _hopper_game_type_2 || hopper->game_type == _hopper_game_type_1)
        {
            campaign_difficulty = session_parameters->m_parameters.campaign_difficulty.get();
            active_skulls = session_parameters->m_parameters.campaign_active_skulls.get();
        }
    }

    if (pre_conditions_met)
    {
        if (gui_game_mode != NULL && *gui_game_mode == _gui_game_mode_campaign_lobby && pre_conditions_met)
        {
            network_squad_session_set_closed_status(_network_session_closed_2);
        }
        if (gui_game_mode != NULL && *gui_game_mode == _gui_game_mode_survival_lobby && pre_conditions_met)
        {
            network_squad_session_set_closed_status(_network_session_closed_5);
        }
        if (gui_game_mode != NULL && *gui_game_mode == _gui_game_mode_theater_lobby)
        {
            if (session_parameters->m_parameters.saved_film_description.get_allowed())
            {
                saved_film_description = session_parameters->m_parameters.saved_film_description.get();
                if (local_machine_is_host)
                {
                    if (saved_film_manager_open_film_for_reading(&saved_film_description->reference))
                    {
                    }
                    else
                    {
                        c_static_string<256> filename;
                        saved_film_reference_get_filename(&saved_film_description->reference, &filename);
                        generate_event(_event_error, "networking:logic:life-cycle:in_game: host failed to open saved film [%s]", filename.get_string());
                        pre_conditions_met = false;
                    }
                    if (pre_conditions_met)
                    {
                        network_squad_session_set_closed_status(_network_session_closed_3);
                    }
                }
            }
            else
            {
                generate_event(_event_error, "networking:logic:life-cycle:in_game: failed to get saved film description from session parameters");
                pre_conditions_met = false;
            }
        }
    }

    if (pre_conditions_met)
    {
        if (saved_film_description != NULL)
        {
            if (peer_count == 1)
            {
                if (local_machine_is_host)
                {
                    s_game_options const * film_file_options = saved_film_manager_get_current_game_options();
                    if (film_file_options != NULL)
                    {
                        if (saved_film_description->campaign_id != film_file_options->campaign_id)
                        {
                            generate_event(
                                _event_error,
                                "networking:logic:life-cycle:in_game: campaign id mismatch between film description and film options [%d/%d]",
                                saved_film_description->campaign_id,
                                film_file_options->campaign_id);
                            pre_conditions_met = false;
                        }
                        else if (saved_film_description->map_id != film_file_options->map_id)
                        {
                            generate_event(
                                _event_error,
                                "networking:logic:life-cycle:in_game: map id mismatch between film description and film options [%d/%d]",
                                saved_film_description->map_id,
                                film_file_options->map_id);
                            pre_conditions_met = false;
                        }
                        else if (saved_film_description->field_220 != film_file_options->determinism_version)
                        {
                            generate_event(
                                _event_error,
                                "networking:logic:life-cycle:in_game: determinism version mismatch between film description and film options [%d/%d]",
                                saved_film_description->field_220,
                                film_file_options->determinism_version);
                            pre_conditions_met = false;
                        }
                        else
                        {
                            options = *film_file_options;
                            options.field_F9BC = 1;
                            options.record_saved_film = false;
                            options.film_playback_field_218 = saved_film_description->field_218;
                            options.film_playback_field_21C = saved_film_description->field_21C;
                        }
                    }
                    else
                    {
                        generate_event(_event_error, "networking:logic:life-cycle:in_game: saved film is not open, could not read game options");
                        pre_conditions_met = false;
                    }
                }
                else
                {
                    generate_event(_event_error, "networking:logic:life-cycle:in_game: local machine is not host");
                    pre_conditions_met = false;
                }
            }
            else
            {
                generate_event(_event_error, "networking:logic:life-cycle:in_game: peer count != 1");
                pre_conditions_met = false;
            }
        }
        else
        {
            long game_simulation;
            switch (*simulation_protocol)
            {
            case _network_game_simulation_protocol_none:
                game_simulation = 1;
                break;
            case _network_game_simulation_protocol_synchronous:
                game_simulation = local_machine_is_host ? 3 : 2;
                break;
            case _network_game_simulation_protocol_distributed:
                game_simulation = local_machine_is_host ? 5 : 4;
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(1084, "unreachable");
                break;
            }

            game_options_new(&options);
            options.campaign_id = map->campaign_id;
            options.map_id = map->map_id;
            csstrnzcpy(options.scenario_path, map->scenario_path, NUMBEROF(options.scenario_path));
            options.simulation_protocol = game_simulation;

            switch (session_class)
            {
            case _network_session_class_system_link:
                options.game_network_type = 1;
                break;
            case _network_session_class_2:
                options.game_network_type = 2;
                break;
            case _network_session_class_xbox_live:
                options.game_network_type = 3;
                break;
            default:
                break;
            }

            options.game_instance = *game_instance;
            options.random_seed = *random_seed;

            if (game_variant != NULL)
            {
                options.game_variant.copy_from_and_validate(game_variant);
            }

            if (*gui_game_mode == _gui_game_mode_campaign)
            {
                generate_event(_event_error, "networking:logic:life-cycle:in_game: game mode is activities?!? wtf?");
                pre_conditions_met = false;
            }
            else
            {
                if (*gui_game_mode == _gui_game_mode_campaign_lobby || *gui_game_mode == _gui_game_mode_survival_lobby)
                {
                    options.language = *language;
                    options.determinism_version = *determinism_version;
                    options.game_mode = (*gui_game_mode == _gui_game_mode_survival_lobby) ? _game_mode_survival : _game_mode_campaign;
                    options.campaign_difficulty = *campaign_difficulty;
                    options.active_skulls = *active_skulls;
                    options.metagame_scoring = *metagame_scoring;
                    options.campaign_insertion_point = *campaign_insertion_point;
                    *reinterpret_cast<s_campaign_armaments *>(options.campaign_progression) = *reinterpret_cast<s_campaign_armaments const *>(map->campaign_progression);
                    if (*metagame_scoring != _campaign_metagame_scoring_none)
                    {
                        options.metagame_enabled = true;
                    }
                    else
                    {
                        options.metagame_enabled = false;
                    }

                    s_level_insertion_datum insertion_data;
                    if (levels_try_and_get_campaign_insertion(options.map_id, &insertion_data)
                        && VALID_INDEX(options.campaign_insertion_point, insertion_data.insertion_point_count)
                        && strlen(reinterpret_cast<char const (*)[128]>(insertion_data.m_data_F08)[options.campaign_insertion_point]) != 0)
                    {
                        csstrnzcpy(
                            options.campaign_insertion_zone_set_name,
                            reinterpret_cast<char const (*)[128]>(insertion_data.m_data_F08)[options.campaign_insertion_point],
                            NUMBEROF(options.campaign_insertion_zone_set_name));
                    }
                }
                else
                {
                    if (map_variant != NULL)
                    {
                        *options.map_variant.get() = *map_variant;
                        options.map_variant.get()->validate(options.map_id);
                    }

                    if (is_matchmaking)
                    {
                        switch (hopper->game_type)
                        {
                        case _hopper_game_type_none:
                            options.game_mode = _game_mode_multiplayer;
                            break;
                        case _hopper_game_type_1:
                            if (campaign_difficulty == NULL)
                            {
                                generate_event(_event_error, "networking:logic:life-cycle:in_game: invalid firefight difficulty");
                                pre_conditions_met = false;
                            }
                            else if (active_skulls == NULL)
                            {
                                generate_event(_event_error, "networking:logic:life-cycle:in_game: firefight skulls are invalid");
                                pre_conditions_met = false;
                            }
                            else
                            {
                                options.campaign_difficulty = *campaign_difficulty;
                                options.active_skulls = *active_skulls;
                                options.metagame_enabled = true;
                                options.game_mode = _game_mode_survival;
                            }
                            break;
                        case _hopper_game_type_2:
                            if (campaign_difficulty == NULL)
                            {
                                generate_event(_event_error, "networking:logic:life-cycle:in_game: invalid campaign difficulty");
                                pre_conditions_met = false;
                            }
                            else if (active_skulls == NULL)
                            {
                                generate_event(_event_error, "networking:logic:life-cycle:in_game: skulls are invalid");
                                pre_conditions_met = false;
                            }
                            else
                            {
                                options.campaign_difficulty = *campaign_difficulty;
                                options.active_skulls = *active_skulls;
                                options.metagame_enabled = true;
                                options.metagame_scoring = static_cast<e_campaign_metagame_scoring>(1);
                                options.game_mode = _game_mode_campaign;
                            }
                            break;
                        default:
                            generate_event(_event_error, "networking:logic:life-cycle:in_game: unknown hopper game type %d", hopper->game_type);
                            pre_conditions_met = false;
                            break;
                        }

                        build_matchmaking_game_options_from_session_parameters(
                            hopper,
                            matchmaking_game_configuration,
                            hopper_list,
                            &options.matchmaking_options);
                        options.matchmaking_enabled = true;
                    }
                    else
                    {
                        options.game_mode = _game_mode_multiplayer;
                        options.matchmaking_enabled = false;
                        options.matchmaking_options.hopper_identifier = static_cast<unsigned short>(NONE);
                    }
                }
            }

            options.record_saved_film = saved_film_manager_should_record_film(&options);
            memcpy(&options.machines, machine_options, sizeof(game_machine_options));
            memcpy(&options.players, player_options, sizeof(options.players));
            options.machines.local_machine_exists = true;
            options.machines.local_machine_identifier = local_machine_identifier;
        }
    }

    if (pre_conditions_met)
    {
        char error_string[512];
        if (game_options_verify(&options, error_string, NUMBEROF(error_string)))
        {
            game_options_validate(&options);
            main_game_change(&options);
            success = true;
        }
        else
        {
            generate_event(_event_error, "networking:logic:life-cycle:in_game: map load '%s' failed, game options are invalid (%s)", options.scenario_path, error_string);
        }
    }
    else
    {
        generate_event(_event_error, "networking:logic:life-cycle:in_game: preconditions not met, cannot load map");
    }

    return success;
}

bool saved_film_manager_open_film_for_reading(s_saved_film_reference const * film_reference)
{
    return false;
}

bool saved_film_manager_should_record_film(s_game_options const * options)
{
    return false;
}

s_game_options const * saved_film_manager_get_current_game_options(void)
{
    return NULL;
}

s_game_options::s_game_options(void)
{
}

unsigned __int64 c_life_cycle_state_handler_in_game::end_load_map(c_network_session * session)
{
    unsigned __int64 game_instance = static_cast<unsigned __int64>(NONE);

    if (!main_game_change_in_progress())
    {
        c_network_session_parameters * session_parameters = session->get_session_parameters();
        s_network_session_parameter_map const * map = session_parameters->m_parameters.map.get();
        s_game_options const * desired_game_options = game_options_valid() ? game_options_get() : NULL;

        if (map != NULL && desired_game_options != NULL && desired_game_options->campaign_id == map->campaign_id && desired_game_options->map_id == map->map_id)
        {
            generate_event(_event_message, "networking:logic:life-cycle:in_game: MAP-LOAD (%d:%s) succeeded", map->map_id, map->scenario_path);

            game_instance = game_options_get()->game_instance;

            {
                bool speculative_migration_enabled = desired_game_options->simulation_protocol != 1;
                if (desired_game_options->field_F9BC != 0)
                {
                    speculative_migration_enabled = false;
                }
                session->set_speculative_host_migration_enabled(speculative_migration_enabled);
            }
        }
        else
        {
            generate_event(_event_warning, "networking:logic:life-cycle:in_game: failed to load the map, leaving");
            session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
            session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_end_game_write_stats);
        }
    }

    return game_instance;
}

bool c_life_cycle_state_handler_in_game::squad_has_required_session_parameters(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
    bool has_required_session_parameters = false;
    has_required_session_parameters = user_interface_session_parameters_are_valid_for_ui_game_mode(squad_session_parameters);
    return has_required_session_parameters;
}

void c_life_cycle_state_handler_in_game::validate_host_session_parameters(c_network_session * session)
{
    assert_tag_debug_untracked_jul_11_2011(1336, session->is_host());

    if (game_in_progress() && !game_is_ui_shell())
    {
        c_network_session_parameters * session_parameters = session->get_session_parameters();
        s_game_options const * options = game_options_get();

        if (!session_parameters->m_parameters.ui_game_mode.get_allowed())
        {
            e_gui_game_mode ui_game_mode = _gui_game_mode_custom_games_lobby;
            switch (options->game_mode)
            {
            case _game_mode_campaign:
                ui_game_mode = _gui_game_mode_campaign_lobby;
                break;
            case _game_mode_survival:
                ui_game_mode = _gui_game_mode_survival_lobby;
                break;
            case _game_mode_competitive:
                ui_game_mode = _gui_game_mode_custom_games_lobby;
                break;
            default:
                break;
            }
            generate_event(
                _event_warning,
                "networking:logic:life-cycle:in-game: we have no ui_game_mode - reset to %d/%d",
                ui_game_mode,
                options->game_mode);
            session_parameters->m_parameters.ui_game_mode.set(ui_game_mode);
        }

        if (!squad_has_required_session_parameters())
        {
            e_gui_game_mode const * ui_game_mode = session_parameters->m_parameters.ui_game_mode.get();
            t_network_session_parameter_mask required_mask =
                user_interface_get_required_session_parameter_mask_for_ui_game_mode(*ui_game_mode);

            if (required_mask.test(_network_session_parameter_game_variant) && !session_parameters->parameter_valid(_network_session_parameter_game_variant))
            {
                generate_event(_event_warning, "networking:logic:life-cycle:in-game: populating game variant session parameter from game options");
                session_parameters->m_parameters.game_variant.set(&options->game_variant);
            }

            if (required_mask.test(_network_session_parameter_map_variant) && !session_parameters->parameter_valid(_network_session_parameter_map_variant))
            {
                generate_event(_event_warning, "networking:logic:life-cycle:in-game: populating map variant session parameter from game options");
                session_parameters->m_parameters.map_variant.set(options->map_variant.get_const());
            }

            if (required_mask.test(_network_session_parameter_map) && !session_parameters->parameter_valid(_network_session_parameter_map))
            {
                generate_event(_event_warning, "networking:logic:life-cycle:in-game: populating map session parameter from game options");
                s_network_session_parameter_map map;
                memset(&map, 0, sizeof(map));
                *reinterpret_cast<s_campaign_armaments *>(map.campaign_progression) = *reinterpret_cast<s_campaign_armaments const *>(options->campaign_progression);
                map.campaign_id = options->campaign_id;
                map.map_id = options->map_id;
                csstrnzcpy(map.scenario_path, options->scenario_path, NUMBEROF(map.scenario_path));
                session_parameters->m_parameters.map.set(&map);
            }

            if (required_mask.test(_network_session_parameter_game_instance) && !session_parameters->parameter_valid(_network_session_parameter_game_instance))
            {
                generate_event(_event_warning, "networking:logic:life-cycle:in-game: populating game instance session parameter from game options");
                session_parameters->m_parameters.game_instance.set(&options->game_instance);
            }

            if (required_mask.test(_network_session_parameter_random_seed) && !session_parameters->parameter_valid(_network_session_parameter_random_seed))
            {
                generate_event(_event_warning, "networking:logic:life-cycle:in-game: populating random seed session parameter from game options");
                session_parameters->m_parameters.random_seed.set(reinterpret_cast<unsigned long const *>(&options->random_seed));
            }

            if (required_mask.test(_network_session_parameter_simulation_protocol) && !session_parameters->parameter_valid(_network_session_parameter_simulation_protocol))
            {
                e_network_game_simulation_protocol protocol = _network_game_simulation_protocol_distributed;
                generate_event(_event_warning, "networking:logic:life-cycle:in-game: populating simulation protocol session parameter from game options");
                switch (options->simulation_protocol)
                {
                case 1:
                    protocol = _network_game_simulation_protocol_none;
                    break;
                case 2:
                case 3:
                    protocol = _network_game_simulation_protocol_synchronous;
                    break;
                case 4:
                case 5:
                    protocol = _network_game_simulation_protocol_distributed;
                    break;
                default:
                    break;
                }
                session_parameters->m_parameters.simulation_protocol.set(&protocol);
            }

            if (required_mask.test(_network_session_parameter_initial_participants) && !session_parameters->parameter_valid(_network_session_parameter_initial_participants))
            {
                generate_event(_event_warning, "networking:logic:life-cycle:in-game: populating initial participants session parameter from game options");
                game_machine_options machines;
                machines = options->machine_options;
                machines.local_machine_exists = false;
                memset(&machines.local_machine_identifier, 0, sizeof(machines.local_machine_identifier));
                session_parameters->m_parameters.initial_participants.set(&machines, options->players.get_elements());
            }

            if (required_mask.test(_network_session_parameter_end_game) && !session_parameters->parameter_valid(_network_session_parameter_end_game))
            {
                bool end_game = false;
                generate_event(_event_warning, "networking:logic:life-cycle:in-game: populating end game session parameter from game options");
                session_parameters->m_parameters.end_game.set(&end_game);
            }
        }
    }
}
