#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_start_game.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_start_game.h"

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_configuration.h"
#include "omaha\main\main_game.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_start_game::initialize(c_life_cycle_state_manager * manager)
{
    c_life_cycle_state_handler_flags state_handler_flags;

    state_handler_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_start_game,
        &state_handler_flags,
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL));
}

void c_life_cycle_state_handler_start_game::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_start_game::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();

    if (squad_session->is_host())
    {
        c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
        bool attempted_delegation = false;
        bool start_game = false;

        if (squad_session_parameters->m_parameters.matchmaking_host_selected.get_allowed())
        {
            attempted_delegation = *squad_session_parameters->m_parameters.matchmaking_host_selected.get();
        }

        start_game = check_host(squad_session, m_allow_delegation, &attempted_delegation);
        squad_session_parameters->m_parameters.matchmaking_host_selected.set(&attempted_delegation);
        start_game = start_game && !is_waiting_for_session_parameters();

        if (start_game)
        {
            c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
            c_flags<e_initial_participants_setup_flags, unsigned char, k_initial_participants_setup_flags_count> setup_flags;

            setup_flags.clear();
            bool success = c_life_cycle_helpers::setup_initial_participants(squad_session, setup_flags);
            assert_tag_debug_untracked_jul_11_2011(85, success);

            set_unique_game_parameters();
            session_parameters->m_parameters.countdown_timer.set(false, 0, _network_game_countdown_delayed_reason_none, NULL);
            session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_in_game);
        }
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_start_game::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    e_life_cycle_state squad_life_cycle_state = c_life_cycle_helpers::session_get_life_cycle_state(squad_session);

    switch (squad_life_cycle_state)
    {
    case _life_cycle_state_start_game:
        result = _life_cycle_state_transition_unchanged;
        break;
    case _life_cycle_state_in_game:
        manager->request_state_change(_life_cycle_state_in_game, c_life_cycle_helpers::session_get_life_cycle_state_token(squad_session), 0, NULL);
        result = _life_cycle_state_transition_change_requested;
        break;
    default:
        generate_event(_event_warning, "networking:logic:session: start_game encountered unexpected session parameter life cycle state (%d)", squad_life_cycle_state);
        break;
    }

    return result;
}

void c_life_cycle_state_handler_start_game::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();

    assert_tag_debug_untracked_jul_11_2011(142, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(143, entry_data==NULL);

    c_life_cycle_state_handler::enter(from, 0, NULL);

    m_allow_delegation = true;
    squad_session->set_speculative_host_migration_enabled(false);
    get_manager()->get_channel_manager()->prioritize_upload_bandwidth(false);

    c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
    if (squad_session_parameters->m_parameters.start_mode.get_allowed())
    {
        e_network_game_start_mode start_mode = *squad_session_parameters->m_parameters.start_mode.get();
        if (start_mode == _network_game_start_mode_film)
        {
            m_allow_delegation = false;
        }
    }

    if (squad_session->is_host())
    {
        squad_session_parameters->clear_parameter(_network_session_parameter_7);
    }

    network_squad_session_set_closed_status(_network_session_closed_in_game);
    network_join_set_join_queue_mode(_network_join_queue_mode_1);
}

void c_life_cycle_state_handler_start_game::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_handler::exit(to);
}

bool c_life_cycle_state_handler_start_game::is_waiting_for_session_parameters(void)
{
    bool waiting_for_session_parameters = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();

    if (squad_session->is_host())
    {
        t_network_session_parameter_mask required_parameter_mask = 0;

        required_parameter_mask.set(_network_session_parameter_17, true);
        required_parameter_mask.set(_network_session_parameter_18, true);
        waiting_for_session_parameters = !squad_session->get_session_parameters()->parameters_transmitted_to_peers(required_parameter_mask);
    }

    return waiting_for_session_parameters;
}

/* ---------- private code */

void c_life_cycle_state_handler_start_game::set_unique_game_parameters(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();

    if (squad_session->is_host())
    {
        c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
        bool game_is_film = false;
        e_gui_game_mode const * ui_game_mode = session_parameters->m_parameters.ui_game_mode.get();

        if (ui_game_mode != NULL && *ui_game_mode == _gui_game_mode_theater_lobby)
        {
            game_is_film = true;
        }

        if (!game_is_film)
        {
            {
                unsigned __int64 game_instance = 0;
                transport_secure_random(sizeof(game_instance), reinterpret_cast<unsigned char *>(&game_instance));
                session_parameters->m_parameters.game_instance.set(&game_instance);
            }

            {
                unsigned long random_seed = generate_random_seed();
                session_parameters->m_parameters.random_seed.set(&random_seed);
            }

            {
                e_language map_language = get_map_language();
                session_parameters->m_parameters.language.set(&map_language);
            }

            {
                long determinism_version = squad_session_membership->get_compatible_determinism_version_from_peers();
                if (determinism_version != NONE)
                {
                    long local_determinism_version = 0;
                    long local_compatible_determinism_version = 0;

                    game_get_determinism_versions(&local_determinism_version, &local_compatible_determinism_version);
                    assert_tag_debug_untracked_jul_11_2011(273, IN_RANGE_INCLUSIVE(determinism_version, local_compatible_determinism_version, local_determinism_version));
                }
                session_parameters->m_parameters.determinism_version.set(&determinism_version);
            }

            if (!session_parameters->m_parameters.game_variant.get_allowed() || session_parameters->m_parameters.game_variant.get() == NULL)
            {
                generate_event(_event_warning, "networking:logic:session: we don't have a game variant, but we should...not setting up fireteams, and we are about to bail when we move on to in-game");
            }
            else
            {
                setup_initial_participants_fireteams(squad_session, false);
            }
        }

        {
            bool end_game = false;
            session_parameters->m_parameters.end_game.set(&end_game);
        }

        {
            s_network_session_parameter_request_campaign_quit request_campaign_quit;
            memset(&request_campaign_quit, 0, sizeof(request_campaign_quit));
            session_parameters->m_parameters.request_campaign_quit.set(&request_campaign_quit);
        }
    }
}

bool c_life_cycle_state_handler_start_game::check_host(c_network_session * session, bool allow_delegation, bool * attempted_delegation)
{
    bool start_game = false;

    assert_tag_debug_untracked_jul_11_2011(319, attempted_delegation!=NULL);

    if (session->is_host())
    {
        bool allow_host_delegation = allow_delegation;

        if (!network_bandwidth_get_online_network_environment())
        {
            allow_host_delegation = false;
        }

        if (network_globals.m_skip_host_delegation)
        {
            allow_host_delegation = false;
        }

        if (allow_host_delegation)
        {
            if (session->delegating_host())
            {
                start_game = false;
            }
            else if (!session->host_established())
            {
                start_game = false;
            }
            else if (*attempted_delegation)
            {
                start_game = true;
            }
            else
            {
                *attempted_delegation = true;
                if (session->host_delegate_host(NONE, true))
                {
                    generate_event(_event_message, "networking:logic:session: attempting to delegated host");
                    start_game = false;
                }
                else
                {
                    generate_event(_event_error, "networking:logic:session: failed to delegate host");
                    start_game = true;
                }
            }
        }
        else
        {
            start_game = true;
        }
    }
    else
    {
        *attempted_delegation = false;
        start_game = false;
    }

    return start_game;
}

void c_life_cycle_state_handler_start_game::setup_initial_participants_fireteams(c_network_session * session, bool a2)
{
    c_game_variant const * game_variant = NULL;
    c_network_session_membership const * session_membership = session->get_session_membership();
    c_network_session_parameters * session_parameters = session->get_session_parameters();

    assert_tag_debug_untracked_jul_11_2011(400, session->is_host());
    assert_tag_debug_untracked_jul_11_2011(401, session_parameters->m_parameters.game_variant.get_allowed());

    game_variant = session_parameters->m_parameters.game_variant.get();
    if (game_engine_variant_has_teams(game_variant) && game_engine_variant_uses_fireteams(game_variant))
    {
        game_machine_options const * machine_options = NULL;
        game_player_options const * player_options = NULL;

        assert_tag_debug_untracked_jul_11_2011(411, session_parameters->m_parameters.initial_participants.get_allowed());
        generate_event(_event_message, "networking:logic:life-cycle:start-game: setting up initial participant fireteams");

        if (!session_parameters->m_parameters.initial_participants.get(&machine_options, &player_options))
        {
            halt_tag_debug_untracked_jul_11_2011(417, "initial participants must be valid");
            generate_event(_event_error, "networking:logic:life-cycle:start-game: failed to get initial participants but they are valid?");
        }
        else
        {
            game_player_options new_player_options[k_maximum_players];

            c_life_cycle_helpers::initial_participants_build_fireteam_indices(a2, session, game_variant, player_options, new_player_options);
            generate_event(_event_message, "networking:logic:life-cycle:start-game: fireteam selection follows - ");

            for (long player_index = session_membership->get_first_player(); player_index != NONE; player_index = session_membership->get_next_player(player_index))
            {
                if (player_options->valid)
                {
                    assert_tag_debug_untracked_jul_11_2011(440, new_player_options[player_index].valid);
                    generate_event(
                        _event_message,
                        "networking:logic:life-cycle:start-game: %S team %d fireteam %d",
                        new_player_options[player_index].configuration.host.name,
                        new_player_options[player_index].configuration.host.team_index,
                        new_player_options[player_index].fireteam_index);
                }
            }

            session_parameters->m_parameters.initial_participants.set(machine_options, new_player_options);
        }
    }
    else
    {
        generate_event(_event_message, "networking:logic:life-cycle:start-game: variant does not support teams and fireteams, doing nothing");
    }
}
