#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_session_parameter_interface.cpp"

/* ---------- headers */

#include "omaha\networking\logic\network_session_parameter_interface.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\game\game_engine.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\storage\network_storage_files.h"
#include "omaha\networking\network_globals.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool network_squad_session_can_set_game_settings(void)
{
    c_network_session * session = NULL;
    bool is_session_leader = false;
    bool in_valid_state = false;

    if (network_session_interface_get_squad_session(&session) && session->established() && session->is_leader())
    {
        is_session_leader = true;
    }

    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    switch (life_cycle_state)
    {
    case _life_cycle_state_none:
    case _life_cycle_state_pre_game:
        in_valid_state = true;
        break;
    }

    return is_session_leader && in_valid_state;
}

bool network_squad_session_set_start_mode(e_network_game_start_mode start_mode)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.start_mode.request_change(&start_mode);
        }
    }

    return success;
}

void network_squad_session_get_map(e_campaign_id * campaign_id, e_map_id * map_id, char * scenario_path)
{
    c_network_session * session = NULL;

    *campaign_id = k_campaign_id_none;
    *map_id = _map_id_none;
    *scenario_path = '\0';

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.map.get_allowed())
        {
            s_network_session_parameter_map const * map_parameter = session_parameters->m_parameters.map.get();
            if (map_parameter != NULL)
            {
                *campaign_id = map_parameter->campaign_id;
                *map_id = map_parameter->map_id;
                csstrnzcpy(scenario_path, map_parameter->scenario_path, sizeof(map_parameter->scenario_path));
            }
        }
    }
}

bool network_squad_session_set_map(e_campaign_id campaign_id, e_map_id map_id, char const * scenario_path)
{
    bool success = false;
    c_network_session * session = NULL;

    assert_tag_debug_untracked_jul_11_2011(105, scenario_path!=NULL);
    assert_tag_debug_untracked_jul_11_2011(106, scenario_path[0]!='\0');
    assert_tag_debug_untracked_jul_11_2011(107, map_id!=_map_id_none);

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            s_network_session_parameter_map map_parameter;

            memset(&map_parameter, 0, sizeof(map_parameter));
            map_parameter.campaign_id = campaign_id;
            map_parameter.map_id = map_id;
            csstrnzcpy(map_parameter.scenario_path, scenario_path, sizeof(map_parameter.scenario_path));
            success = session_parameters->m_parameters.map.request_change(&map_parameter);
            success = success && session_parameters->m_parameters.countdown_timer.request_change(false, 0, _network_game_countdown_delayed_reason_none, NULL);
            assert_tag_debug_untracked_jul_11_2011(128, success);
        }
    }

    return success;
}

bool network_squad_session_set_hopper(unsigned short hopper_identifier)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.matchmaking_requested_hopper.request_change(&hopper_identifier);
        }
    }

    return success;
}

bool network_squad_session_set_matchmaking_preferences(t_matchmaking_preference_flags preferences)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.matchmaking_search_preference.request_change(&preferences);
        }
    }

    return success;
}

unsigned short network_squad_session_get_hopper(void)
{
    c_network_session * session = NULL;
    unsigned short hopper_identifier = static_cast<unsigned short>(NONE);

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper.get_allowed())
        {
            hopper_identifier = session_parameters->m_parameters.matchmaking_hopper.get()->identifier;
        }
    }

    return hopper_identifier;
}

long network_squad_session_get_hopper_xlast_index(void)
{
    c_network_session * session = NULL;
    long xlast_index = NONE;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper.get_allowed())
        {
            xlast_index = session_parameters->m_parameters.matchmaking_hopper.get()->xlast_index;
        }
    }

    return xlast_index;
}

t_matchmaking_preference_flags network_squad_session_get_matchmaking_search_preference(void)
{
    c_network_session * session = NULL;
    t_matchmaking_preference_flags search_preference;
    search_preference.clear();

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_search_preference.get_allowed())
        {
            search_preference = *session_parameters->m_parameters.matchmaking_search_preference.get();
        }
    }

    return search_preference;
}

bool network_squad_session_set_simulation_protocol(e_network_game_simulation_protocol simulation_protocol)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.simulation_protocol.request_change(&simulation_protocol);
        }
    }

    return success;
}

bool network_squad_session_set_ui_game_mode(e_gui_game_mode game_mode)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.ui_game_mode.request_change(game_mode);
        }
    }

    return success;
}

bool network_squad_session_set_map_variant(c_map_variant const * map_variant)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.map_variant.request_change(map_variant);
        }
    }

    return success;
}

bool network_squad_session_set_game_variant(c_game_variant const * game_variant)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            e_network_game_simulation_protocol simulation_protocol;

            if (network_globals.m_distributed_simulation_forced)
            {
                simulation_protocol = _network_game_simulation_protocol_distributed;
            }
            else if (network_globals.m_distributed_simulation_disabled)
            {
                simulation_protocol = _network_game_simulation_protocol_synchronous;
            }
            else if (session->session_class() == _network_session_class_system_link)
            {
                simulation_protocol = _network_game_simulation_protocol_none;
            }
            else if (game_variant == NULL)
            {
                simulation_protocol = _network_game_simulation_protocol_none;
            }
            else
            {
                simulation_protocol = game_engine_get_desired_simulation_protocol(game_variant->get_game_engine_index());
            }

            success = session_parameters->m_parameters.game_variant.request_change(game_variant);
            success = success && session_parameters->m_parameters.simulation_protocol.request_change(&simulation_protocol);
            success = success && session_parameters->m_parameters.countdown_timer.request_change(false, 0, _network_game_countdown_delayed_reason_none, NULL);
        }
    }

    return success;
}

bool network_squad_session_set_film(s_saved_film_description const * film)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            // the original assigns this pointer to itself
            c_network_session_parameters * session_parameters = session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.saved_film_description.request_change(film);
            success = success && session_parameters->m_parameters.countdown_timer.request_change(false, 0, _network_game_countdown_delayed_reason_none, NULL);
        }
    }

    return success;
}

e_campaign_difficulty_level network_squad_session_get_campaign_difficulty(void)
{
    c_network_session * session = NULL;
    e_campaign_difficulty_level campaign_difficulty = _campaign_difficulty_level_normal;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.campaign_difficulty.get_allowed())
        {
            campaign_difficulty = *session_parameters->m_parameters.campaign_difficulty.get();
        }
    }

    return campaign_difficulty;
}

bool network_squad_session_set_campaign_difficulty(e_campaign_difficulty_level campaign_difficulty)
{
    bool success = false;
    c_network_session * session = NULL;

    assert_tag_debug_untracked_jul_11_2011(377, campaign_difficulty==NONE || (campaign_difficulty>=0 && campaign_difficulty<k_campaign_difficulty_levels_count));

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.campaign_difficulty.request_change(&campaign_difficulty);
            success = success && session_parameters->m_parameters.countdown_timer.request_change(false, 0, _network_game_countdown_delayed_reason_none, NULL);
        }
    }

    return success;
}

bool network_squad_session_controls_coop_game_options(bool * out_is_host)
{
    bool in_squad_session = false;
    c_network_session * session = NULL;
    bool is_host = false;

    assert_tag_debug_untracked_jul_11_2011(399, out_is_host);

    if (network_session_interface_get_squad_session(&session))
    {
        in_squad_session = true;
        is_host = session->is_host();
    }

    *out_is_host = is_host;
    return in_squad_session;
}

bool network_squad_session_set_coop_game_options(e_campaign_id campaign_id, e_map_id map_id, char const * scenario_path, short insertion_point, s_campaign_armaments * campaign_armaments, unsigned __int64 game_instance)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        if (session->is_host())
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            s_network_session_parameter_map map_parameter;

            memset(&map_parameter, 0, sizeof(map_parameter));
            map_parameter.campaign_id = campaign_id;
            map_parameter.map_id = map_id;
            *reinterpret_cast<s_campaign_armaments *>(map_parameter.campaign_progression) = *campaign_armaments;
            csstrnzcpy(map_parameter.scenario_path, scenario_path, sizeof(map_parameter.scenario_path));
            success = session_parameters->m_parameters.map.set(&map_parameter);
            success = success && session_parameters->m_parameters.campaign_insertion_point.set(&insertion_point);
            success = success && session_parameters->m_parameters.game_instance.set(&game_instance);
        }
        else
        {
            success = true;
        }
    }

    return success;
}

bool network_squad_session_set_active_skulls(c_flags<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.campaign_active_skulls.request_change(&active_skulls);
            success = success && session_parameters->m_parameters.countdown_timer.request_change(false, 0, _network_game_countdown_delayed_reason_none, NULL);
        }
    }

    return success;
}

e_campaign_metagame_scoring network_squad_session_get_campaign_metagame_scoring(void)
{
    c_network_session * session = NULL;
    e_campaign_metagame_scoring metagame_scoring = _campaign_metagame_scoring_none;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.campaign_metagame_scoring.get_allowed())
        {
            metagame_scoring = *session_parameters->m_parameters.campaign_metagame_scoring.get();
        }
    }

    return metagame_scoring;
}

bool network_squad_session_set_campaign_metagame_scoring(e_campaign_metagame_scoring metagame_scoring)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.campaign_metagame_scoring.request_change(&metagame_scoring);
            success = success && session_parameters->m_parameters.countdown_timer.request_change(false, 0, _network_game_countdown_delayed_reason_none, NULL);
        }
    }

    return success;
}

bool network_squad_session_set_campaign_insertion_point(short insertion_point)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_squad_session_can_set_game_settings())
    {
        if (network_session_interface_get_squad_session(&session))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            success = session_parameters->m_parameters.campaign_insertion_point.request_change(&insertion_point);
            success = success && session_parameters->m_parameters.countdown_timer.request_change(false, 0, _network_game_countdown_delayed_reason_none, NULL);
        }
    }

    return success;
}

e_network_game_start_mode network_squad_session_get_start_mode(void)
{
    c_network_session * session = NULL;
    e_network_game_start_mode start_mode = _network_game_start_mode_none;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.start_mode.get_allowed())
        {
            start_mode = *session_parameters->m_parameters.start_mode.get();
        }
    }

    return start_mode;
}

bool network_squad_session_set_session_privacy_mode(e_network_session_privacy privacy_mode)
{
    c_network_session * session = NULL;
    bool success = false;

    if (network_session_interface_get_squad_session(&session))
    {
        success = session->set_privacy_mode(privacy_mode);
    }

    return success;
}

e_network_game_privacy network_squad_session_get_game_privacy_mode(void)
{
    c_network_session * session = NULL;
    e_network_game_privacy game_privacy_mode = _network_game_privacy_open;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.privacy_mode.get_allowed())
        {
            game_privacy_mode = session_parameters->m_parameters.privacy_mode.get()->get_game_privacy();
        }
    }

    return game_privacy_mode;
}

e_network_session_privacy network_squad_session_get_session_privacy_mode(void)
{
    c_network_session * session = NULL;
    e_network_session_privacy session_privacy_mode = _network_session_privacy_1;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.privacy_mode.get_allowed())
        {
            session_privacy_mode = session_parameters->m_parameters.privacy_mode.get()->privacy_mode;
        }
    }

    return session_privacy_mode;
}

bool network_squad_session_get_closed(void)
{
    c_network_session * session = NULL;
    bool session_closed = true;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.privacy_mode.get_allowed())
        {
            s_network_session_privacy_mode const * privacy = session_parameters->m_parameters.privacy_mode.get();
            session_closed = privacy->is_closed();
        }
    }

    return session_closed;
}

bool network_squad_session_get_hopper_statistics(unsigned short hopper_identifier, s_matchmaking_single_hopper_statistics * hopper_statistics)
{
    bool success = false;

    if (network_life_cycle_can_change_network_files())
    {
        s_network_storage_title_files const * title_files = network_storage_files_get_title_files();

        memset(hopper_statistics, 0, sizeof(*hopper_statistics));
        hopper_statistics->hopper_population = NONE;
        hopper_statistics->total_population = NONE;

        if (title_files->online_population_statistics.ready_with_data())
        {
            s_online_population_statistics_blf_chunk const * population_statistics = title_files->online_population_statistics.get();

            hopper_statistics->hopper_population = 0;
            hopper_statistics->total_population = population_statistics->total_population;

            if (hopper_identifier != static_cast<unsigned short>(NONE))
            {
                for (long statistic_index = 0; statistic_index < population_statistics->statistic_count; statistic_index++)
                {
                    s_online_population_statistic const * statistic = &population_statistics->statistics[statistic_index];

                    if (statistic->type == 2 && statistic->identifier == hopper_identifier)
                    {
                        hopper_statistics->hopper_population += statistic->population;
                    }
                }
            }

            success = true;
        }
    }

    return success;
}

bool network_squad_session_get_current_hopper_statistics(s_matchmaking_single_hopper_statistics * hopper_statistics)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper_statistics.get_allowed())
        {
            *hopper_statistics = *session_parameters->m_parameters.matchmaking_hopper_statistics.get();
            success = true;
        }
    }

    return success;
}

long network_squad_session_get_matchmaking_tip(void)
{
    long tip_index = 0;
    c_network_session * session = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_tip.get_allowed())
        {
            tip_index = *session_parameters->m_parameters.matchmaking_tip.get();
        }
    }

    return tip_index;
}

bool network_squad_session_set_matchmaking_tip(long matchmaking_tip_index)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters * session_parameters = session->get_session_parameters();
        success = session_parameters->m_parameters.matchmaking_tip.set(&matchmaking_tip_index);
    }

    return success;
}

bool network_squad_session_end_game(void)
{
    bool success = false;
    c_network_session * session = NULL;
    bool end_game_request;

    if (network_life_cycle_get_state() == _life_cycle_state_in_game)
    {
        if (network_session_interface_get_squad_session(&session))
        {
            if (session->is_leader())
            {
                c_network_session_parameters * session_parameters = session->get_session_parameters();

                end_game_request = true;
                if (session_parameters->m_parameters.end_game.request_change(&end_game_request))
                {
                    success = true;
                }
                else
                {
                    generate_event(_event_error, "networking:logic:squad: failed to request end game");
                }
            }
            else
            {
                generate_event(_event_error, "networking:logic:squad: can not end game, we are not leader of our squad");
            }
        }
        else
        {
            generate_event(_event_error, "networking:logic:squad: can not end game, no squad session exists");
        }
    }
    else
    {
        generate_event(_event_message, "networking:logic:squad: can not end game, not in correct life cycle state (current state=%d)", network_life_cycle_get_state());
    }

    return success;
}

long network_squad_session_get_countdown_timer(void)
{
    c_network_session * session = NULL;
    long countdown_timer = NONE;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.countdown_timer.get_allowed())
        {
            countdown_timer = session_parameters->m_parameters.countdown_timer.get_countdown_timer();
        }
    }

    return countdown_timer;
}

e_network_game_countdown_delayed_reason network_squad_session_get_countdown_delayed_reason(void)
{
    e_network_game_countdown_delayed_reason delayed_reason = _network_game_countdown_delayed_reason_none;
    c_network_session * session = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.countdown_timer.get_allowed())
        {
            delayed_reason = session_parameters->m_parameters.countdown_timer.get_countdown_delayed_reason();
        }
    }

    return delayed_reason;
}

long network_squad_session_get_countdown_delayed_culprit(void)
{
    c_network_session * session = NULL;
    long culprit_player_index = NONE;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.countdown_timer.get_allowed())
        {
            s_player_identifier const * culprit = session_parameters->m_parameters.countdown_timer.get_countdown_delayed_culprit();
            if (culprit != NULL)
            {
                c_network_session_membership const * membership = session->get_session_membership();
                for (long player_index = membership->get_first_player();
                    player_index != NONE;
                    player_index = membership->get_next_player(player_index))
                {
                    if (memcmp(membership->get_player_identifier(player_index), culprit, sizeof(*culprit)) == 0)
                    {
                        culprit_player_index = player_index;
                        break;
                    }
                }
            }
        }
    }

    return culprit_player_index;
}

long network_squad_session_get_percent_loaded(void)
{
    c_network_session * session = NULL;
    long percent_loaded = NONE;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.game_start_status.get_allowed())
        {
            s_network_session_parameter_game_start_status const * game_start_status = session_parameters->m_parameters.game_start_status.get();
            if (game_start_status->start_error == _session_game_start_error_map_load_precaching)
            {
                percent_loaded = game_start_status->map_load_progress;
            }
        }
    }

    return percent_loaded;
}

bool network_squad_session_get_map(e_campaign_id * campaign_id, e_map_id * map_id)
{
    c_network_session * session = NULL;
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(873, campaign_id);
    assert_tag_debug_untracked_jul_11_2011(874, map_id);

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.map.get_allowed())
        {
            s_network_session_parameter_map const * map_parameter = session_parameters->m_parameters.map.get();
            *campaign_id = map_parameter->campaign_id;
            *map_id = map_parameter->map_id;
            success = true;
        }
    }

    return success;
}

c_game_variant const * network_squad_session_get_game_variant(void)
{
    c_network_session * session = NULL;
    c_game_variant const * game_variant = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.game_variant.get_allowed())
        {
            game_variant = session_parameters->m_parameters.game_variant.get();
        }
    }

    return game_variant;
}

bool network_squad_session_game_variant_change_request_in_flight(void)
{
    bool request_in_flight = false;
    c_network_session * session = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session->is_leader() && session_parameters->m_parameters.game_variant.desires_change_request())
        {
            request_in_flight = true;
        }
    }

    return request_in_flight;
}

bool network_squad_session_game_variant_incoming(void)
{
    bool variant_incoming = false;
    c_network_session * session = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.game_variant.change_incoming())
        {
            variant_incoming = true;
        }
    }

    return variant_incoming;
}

s_saved_film_description const * network_squad_session_get_film(void)
{
    c_network_session * session = NULL;
    s_saved_film_description const * film = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.saved_film_description.get_allowed())
        {
            film = session_parameters->m_parameters.saved_film_description.get();
        }
    }

    return film;
}

c_map_variant const * network_squad_session_get_map_variant(void)
{
    c_network_session * session = NULL;
    c_map_variant const * map_variant = NULL;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.map_variant.get_allowed())
        {
            map_variant = session_parameters->m_parameters.map_variant.get();
        }
    }

    return map_variant;
}

c_flags<e_game_skulls, unsigned long, k_game_skulls_count> network_squad_session_get_active_skulls(void)
{
    c_network_session * session = NULL;
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls;
    active_skulls.clear();

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.campaign_active_skulls.get_allowed())
        {
            active_skulls = *session_parameters->m_parameters.campaign_active_skulls.get();
        }
    }

    return active_skulls;
}

short network_squad_session_get_campaign_insertion_point(void)
{
    c_network_session * session = NULL;
    short insertion_point = 0;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.campaign_insertion_point.get_allowed())
        {
            insertion_point = *session_parameters->m_parameters.campaign_insertion_point.get();
        }
    }

    return insertion_point;
}

e_gui_game_mode network_squad_session_get_ui_game_mode(void)
{
    c_network_session * session = NULL;
    e_gui_game_mode game_mode = k_gui_game_mode_none;

    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.ui_game_mode.get_allowed())
        {
            game_mode = *session_parameters->m_parameters.ui_game_mode.get();
        }
    }

    return game_mode;
}

bool network_interactive_session_request_campaign_quit(e_network_session_request_campaign_quit_reason quit_reason, long channel_index)
{
    bool success = false;
    c_network_session * session = NULL;

    if (network_session_interface_get_interactive_session(&session))
    {
        c_network_session_membership const * session_membership = session->get_session_membership();
        c_network_session_parameters * session_parameters = session->get_session_parameters();
        long peer_index = NONE;
        s_network_session_parameter_request_campaign_quit quit_data;

        if (channel_index != NONE)
        {
            peer_index = session_membership->get_peer_from_managed_channel(channel_index);
        }

        quit_data.reason = static_cast<e_network_session_request_campaign_quit_reason>(quit_reason);
        quit_data.peer_index = peer_index != NONE ? peer_index : session_membership->local_peer_index();
        success = session_parameters->m_parameters.request_campaign_quit.request_change(&quit_data);
    }

    return success;
}

bool network_interactive_session_get_campaign_quit(void)
{
    bool campaign_quit = false;
    c_network_session * session = NULL;

    if (network_session_interface_get_interactive_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.request_campaign_quit.get_allowed())
        {
            campaign_quit = session_parameters->m_parameters.request_campaign_quit.get()->reason != 0;
        }
    }

    return campaign_quit;
}

c_game_variant const * network_interactive_session_get_game_variant(void)
{
    c_network_session * session = NULL;
    c_game_variant const * game_variant = NULL;

    if (network_session_interface_get_interactive_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.game_variant.get_allowed())
        {
            game_variant = session_parameters->m_parameters.game_variant.get();
        }
    }

    return game_variant;
}

void network_interactive_session_get_map(e_campaign_id * campaign_id, e_map_id * map_id, char * scenario_path)
{
    c_network_session * session = NULL;

    *campaign_id = k_campaign_id_none;
    *map_id = _map_id_none;
    *scenario_path = '\0';

    if (network_session_interface_get_interactive_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.map.get_allowed())
        {
            s_network_session_parameter_map const * map_parameter = session_parameters->m_parameters.map.get();
            if (map_parameter != NULL)
            {
                *campaign_id = map_parameter->campaign_id;
                *map_id = map_parameter->map_id;
                csstrnzcpy(scenario_path, map_parameter->scenario_path, sizeof(map_parameter->scenario_path));
            }
        }
    }
}

/* ---------- private code */
