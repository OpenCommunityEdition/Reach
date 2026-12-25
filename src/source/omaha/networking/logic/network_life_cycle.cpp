#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_life_cycle.cpp"

/* ---------- headers */

#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session.h"
#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\multiplayer_game_hopper.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\logic_qos_reply_manager.h"
#include "omaha\networking\logic\network_life_cycle_globals.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_constants_xenon.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

char const * k_life_cycle_state_descriptions[k_life_cycle_state_count] =
{
    "none",
    "pre-game",
    "start-game",
    "in-game",
    "end-game-write-stats",
    "leaving",
    "joining",
    "matchmaking-start",
    "matchmaking-recycle",
    "matchmaking-find-and-assemble-team",
    "matchmaking-assemble-team",
    "matchmaking-find-and-assemble-match",
    "matchmaking-assemble-match",
    "matchmaking-arbitration",
    "matchmaking-select-host",
    "matchmaking-prepare-map",
    "in-match",
    "end-match-write-stats",
    "end-match-prepare-rematch",
    "post-match"
};

char const * k_life_cycle_mode_descriptions[k_life_cycle_mode_count] =
{
    "updating",
    "disbanding",
    "waiting"
};

char const * k_life_cycle_disbanding_reason[k_life_cycle_disbanding_reason_count] =
{
    "none",
    "searching_too_long",
    "searching_too_long_pre_game",
    "cant_update_posse",
    "cant_update_group",
    "missing_session_parameters",
    "composition_invalid",
    "recycle_idle_controller",
    "recycle_cant_start_matchmaking",
    "recycle_failed_to_create_group",
    "recycle_failed_to_create_group_preconditions",
    "recycle_group_became_unestablished",
    "recycle_peers_failed_to_join_group",
    "recycle_waiting_for_sync",
    "assemble_posse_member_evicted",
    "arbitration_initial_host_left",
    "arbitration_exceeded_est_and_conn_time",
    "arbitration_hit_failsafe_timer",
    "arbitration_group_became_invalid",
    "arbitration_teams_became_invalid",
    "arbitration_peer_failed_arbitration",
    "arbitration_host_failed_arbitration",
    "arbitration_failed_to_resolve_results",
    "arbitration_failed_to_pick_teams",
    "arbitration_failed_to_find_potential_host_or_hosts",
    "arbitration_failed_to_set_initial_perticipants",
    "arbitration_host_with_missing_session_parameters",
    "arbitration_peer_failed_to_start_match",
    "arbitration_failed_to_write_initial_stats",
    "host_selection_failed_to_find_potential_host_or_hosts",
    "prepare_map_failed_to_pick_voting_round",
    "prepare_map_host_load_failures",
    "prepare_map_all_peers_failed_to_load",
    "prepare_map_booted"
};

/* ---------- definitions */

/* ---------- prototypes */

static void network_life_cycle_disconnect_sessions(void);

/* ---------- globals */

static s_network_life_cycle_globals life_cycle_globals;

/* ---------- public code */

bool network_life_cycle_initialize(
    c_network_channel_manager * channel_manager,
    c_network_session_manager * session_manager,
    c_network_session * squad,
    c_network_session * posse,
    c_network_session * group,
    c_network_session * target)
{
    assert_tag_debug_untracked_jul_11_2011(173, !life_cycle_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(174, squad);
    assert_tag_debug_untracked_jul_11_2011(175, posse);
    assert_tag_debug_untracked_jul_11_2011(176, group);
    assert_tag_debug_untracked_jul_11_2011(177, target);
    life_cycle_globals.life_cycle_state_manager.initialize(channel_manager, session_manager, squad, posse, group, target);
    life_cycle_globals.life_cycle_state_handler_none.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_pre_game.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_start_game.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_in_game.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_end_game_write_stats.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_leaving.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_joining.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_matchmaking_start.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_matchmaking_recycle.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_team.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_team.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_match.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_match.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_matchmaking_select_host.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_matchmaking_arbitration.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_matchmaking_prepare_map.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_in_match.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_end_match_write_stats.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_end_match_prepare_rematch.initialize(&life_cycle_globals.life_cycle_state_manager);
    life_cycle_globals.life_cycle_state_handler_post_match.initialize(&life_cycle_globals.life_cycle_state_manager);
    multiplayer_game_hopper_initialize();
    logic_qos_reply_manager_initialize();
    life_cycle_globals.initialized = true;
    return life_cycle_globals.initialized;
}

void network_life_cycle_dispose(void)
{
    multiplayer_game_hopper_dispose();
    logic_qos_reply_manager_dispose();
    life_cycle_globals.life_cycle_state_handler_none.dispose();
    life_cycle_globals.life_cycle_state_handler_pre_game.dispose();
    life_cycle_globals.life_cycle_state_handler_start_game.dispose();
    life_cycle_globals.life_cycle_state_handler_in_game.dispose();
    life_cycle_globals.life_cycle_state_handler_end_game_write_stats.dispose();
    life_cycle_globals.life_cycle_state_handler_leaving.dispose();
    life_cycle_globals.life_cycle_state_handler_matchmaking_start.dispose();
    life_cycle_globals.life_cycle_state_handler_matchmaking_recycle.dispose();
    life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_team.dispose();
    life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_team.dispose();
    life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_match.dispose();
    life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_match.dispose();
    life_cycle_globals.life_cycle_state_handler_matchmaking_select_host.dispose();
    life_cycle_globals.life_cycle_state_handler_matchmaking_arbitration.dispose();
    life_cycle_globals.life_cycle_state_handler_matchmaking_prepare_map.dispose();
    life_cycle_globals.life_cycle_state_handler_in_match.dispose();
    life_cycle_globals.life_cycle_state_handler_end_match_write_stats.dispose();
    life_cycle_globals.life_cycle_state_handler_end_match_prepare_rematch.dispose();
    life_cycle_globals.life_cycle_state_handler_post_match.dispose();
    life_cycle_globals.initialized = false;
}

e_life_cycle_state network_life_cycle_get_state(void)
{
    e_life_cycle_state life_cycle_state = _life_cycle_state_none;
    if (life_cycle_globals.initialized)
    {
        life_cycle_state = life_cycle_globals.life_cycle_state_manager.get_current_state();
    }
    return life_cycle_state;
}

char const * network_life_cycle_get_status_string(void)
{
    char const * status_string = "";
    if (life_cycle_globals.initialized)
    {
        status_string = life_cycle_globals.life_cycle_state_manager.get_status_string();
    }
    return status_string;
}

char const * network_life_cycle_get_session_state_description(c_network_session const * session)
{
    char const * description = "UNKNOWN";
    assert_tag_debug_untracked_jul_11_2011(275, session);
    if (session->established_or_electing())
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.life_cycle.get_allowed())
        {
            description = k_life_cycle_state_descriptions[session_parameters->m_parameters.life_cycle.get()->state];
        }
    }
    return description;
}

char const * network_life_cycle_get_session_mode_description(c_network_session const * session)
{
    char const * description = "UNKNOWN";
    assert_tag_debug_untracked_jul_11_2011(295, session);
    if (session->established_or_electing())
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.life_cycle.get_allowed())
        {
            description = k_life_cycle_mode_descriptions[session_parameters->m_parameters.life_cycle.get()->mode];
        }
    }
    return description;
}

char const * network_life_cycle_get_state_description(e_life_cycle_state life_cycle_state)
{
    return k_life_cycle_state_descriptions[life_cycle_state];
}

char const * network_life_cycle_get_mode_description(e_life_cycle_mode life_cycle_mode)
{
    return k_life_cycle_mode_descriptions[life_cycle_mode];
}

char const * network_life_cycle_get_session_description(c_network_session const * session)
{
    char const * description = "UNKNOWN";
    if (session == life_cycle_globals.life_cycle_state_manager.get_squad_session())
    {
        description = "SQUAD";
    }
    else if (session == life_cycle_globals.life_cycle_state_manager.get_posse_session())
    {
        description = "POSSE";
    }
    else if (session == life_cycle_globals.life_cycle_state_manager.get_group_session())
    {
        description = "GROUP";
    }
    else if (session == life_cycle_globals.life_cycle_state_manager.get_target_session())
    {
        description = "TARGET";
    }
    return description;
}

char const * network_life_cycle_get_disbanding_reason_description(e_life_cycle_disbanding_reason disbanding_reason)
{
    return k_life_cycle_disbanding_reason[disbanding_reason];
}

e_life_cycle_session_type network_life_cycle_get_session_type(c_network_session const * session)
{
    e_life_cycle_session_type session_type = k_life_cycle_session_type_none;
    if (session == life_cycle_globals.life_cycle_state_manager.get_squad_session())
    {
        session_type = _life_cycle_session_type_squad;
    }
    else if (session == life_cycle_globals.life_cycle_state_manager.get_posse_session())
    {
        session_type = _life_cycle_session_type_posse;
    }
    else if (session == life_cycle_globals.life_cycle_state_manager.get_group_session())
    {
        session_type = _life_cycle_session_type_group;
    }
    return session_type;
}

bool network_life_cycle_map_load_pending(void)
{
    bool map_load_pending = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    if (life_cycle_state == _life_cycle_state_in_game)
    {
        c_life_cycle_state_handler_in_game const * in_game_handler = static_cast<c_life_cycle_state_handler_in_game const *>(life_cycle_globals.life_cycle_state_manager.get_current_state_handler());
        if (in_game_handler->is_map_load_pending())
        {
            map_load_pending = true;
        }
    }
    else if (life_cycle_state == _life_cycle_state_in_match)
    {
        c_life_cycle_state_handler_in_match const * in_match_handler = static_cast<c_life_cycle_state_handler_in_match const *>(life_cycle_globals.life_cycle_state_manager.get_current_state_handler());
        if (in_match_handler->is_map_load_pending())
        {
            map_load_pending = true;
        }
    }
    return map_load_pending;
}

bool network_life_cycle_game_ending(void)
{
    bool game_ending = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    switch (life_cycle_state)
    {
    case _life_cycle_state_end_game_write_stats:
    case _life_cycle_state_end_match_write_stats:
    case _life_cycle_state_matchmaking_prepare_rematch:
        game_ending = true;
        break;
    }
    return game_ending;
}

bool network_life_cycle_game_is_in_progress(void)
{
    bool game_in_progress = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    if (life_cycle_state == _life_cycle_state_in_game || life_cycle_state == _life_cycle_state_in_match)
    {
        game_in_progress = true;
    }
    return game_in_progress;
}

bool network_life_cycle_desires_qos_reply_block_for_group(void)
{
    bool result = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    if (!get_network_configuration().sub_1AF4.m_u8_1B01)
    {
        switch (life_cycle_state)
        {
        case _life_cycle_state_matchmaking_find_and_assemble_team:
            result = life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_team.is_gathering();
            break;
        case _life_cycle_state_matchmaking_assemble_team:
            result = life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_team.is_gathering();
            break;
        case _life_cycle_state_matchmaking_find_and_assemble_match:
            result = life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_match.is_gathering();
            break;
        case _life_cycle_state_matchmaking_assemble_match:
            result = life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_match.is_gathering();
            break;
        }
    }
    else
    {
        switch (life_cycle_state)
        {
        case _life_cycle_state_matchmaking_find_and_assemble_team:
        case _life_cycle_state_matchmaking_assemble_team:
        case _life_cycle_state_matchmaking_find_and_assemble_match:
        case _life_cycle_state_matchmaking_assemble_match:
            result = true;
            break;
        }
    }
    return result;
}

void network_life_cycle_request_leave(bool leave_and_disconnect)
{
    life_cycle_globals.life_cycle_state_manager.request_leave_sessions(leave_and_disconnect);
}

bool network_life_cycle_is_leaving_and_disconnecting(void)
{
    bool leaving_and_disconnecting = false;
    if (network_life_cycle_get_state() == _life_cycle_state_leaving)
    {
        leaving_and_disconnecting = life_cycle_globals.life_cycle_state_handler_leaving.is_leaving_and_disconnecting();
    }
    return leaving_and_disconnecting;
}

void network_life_cycle_prepare_for_squad_join(void)
{
    life_cycle_globals.life_cycle_state_manager.notify_expect_squad_join();
}

void network_life_cycle_notify_core_load(void)
{
    if (life_cycle_globals.life_cycle_state_manager.get_current_state() == _life_cycle_state_in_game)
    {
        life_cycle_globals.life_cycle_state_handler_in_game.notify_core_load();
    }
}

void network_life_cycle_end(void)
{
    if (!life_cycle_globals.initialized || network_life_cycle_get_state() == _life_cycle_state_none)
    {
        if (!life_cycle_globals.initialized)
        {
            generate_event(_event_error, "networking:lifecycle: calling network_life_cycle_end() w/ uninitialized lifecycle globals");
        }
        if (network_life_cycle_get_state() == _life_cycle_state_none)
        {
            generate_event(_event_error, "networking:lifecycle: calling network_life_cycle_end() w/ life cycle state == _life_cycle_state_none");
        }
        generate_event(_event_error, "networking:lifecycle: network_life_cycle_end() aborted!");
    }
    else
    {
        generate_event(_event_message, "networking:lifecycle: calling life cycle end");
        network_life_cycle_disconnect_sessions();
        life_cycle_globals.life_cycle_state_manager.terminate();
    }
}

bool network_life_cycle_squad_is_offline(void)
{
    bool is_offline_squad = false;
    assert_tag_debug_untracked_jul_11_2011(551, life_cycle_globals.initialized);
    c_network_session const * squad_session = life_cycle_globals.life_cycle_state_manager.get_squad_session();
    is_offline_squad = squad_session->established() && squad_session->session_class() == _network_session_class_system_link;
    return is_offline_squad;
}

void network_life_cycle_get_matchmaking_progress(s_life_cycle_matchmaking_progress * progress_out)
{
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    memset(progress_out, 0, sizeof(*progress_out));
    progress_out->progress_type = _life_cycle_matchmaking_progress_none;
    if (life_cycle_globals.life_cycle_state_manager.current_state_ready_for_state_transition_or_query())
    {
        switch (life_cycle_state)
        {
        case _life_cycle_state_matchmaking_start:
            life_cycle_globals.life_cycle_state_handler_matchmaking_start.get_progress(progress_out);
            break;
        case _life_cycle_state_matchmaking_recycle:
            life_cycle_globals.life_cycle_state_handler_matchmaking_recycle.get_progress(progress_out);
            break;
        case _life_cycle_state_matchmaking_find_and_assemble_team:
            life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_team.get_progress(progress_out);
            break;
        case _life_cycle_state_matchmaking_assemble_team:
            life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_team.get_progress(progress_out);
            break;
        case _life_cycle_state_matchmaking_find_and_assemble_match:
            life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_match.get_progress(progress_out);
            break;
        case _life_cycle_state_matchmaking_assemble_match:
            life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_match.get_progress(progress_out);
            break;
        case _life_cycle_state_matchmaking_select_host:
            life_cycle_globals.life_cycle_state_handler_matchmaking_select_host.get_progress(progress_out);
            break;
        case _life_cycle_state_matchmaking_arbitration:
            life_cycle_globals.life_cycle_state_handler_matchmaking_arbitration.get_progress(progress_out);
            break;
        case _life_cycle_state_matchmaking_prepare_map:
            life_cycle_globals.life_cycle_state_handler_matchmaking_prepare_map.get_progress(progress_out);
            break;
        case _life_cycle_state_post_match:
            life_cycle_globals.life_cycle_state_handler_post_match.get_progress(progress_out);
            break;
        }
    }
}

bool network_life_cycle_can_abort_matchmaking(void)
{
    bool can_abort = false;
    e_life_cycle_state life_cycle_state = life_cycle_globals.life_cycle_state_manager.get_current_state();
    assert_tag_debug_untracked_jul_11_2011(618, life_cycle_globals.initialized);
    if (life_cycle_state == _life_cycle_state_matchmaking_start ||
        life_cycle_state == _life_cycle_state_matchmaking_recycle ||
        life_cycle_state == _life_cycle_state_matchmaking_find_and_assemble_team ||
        life_cycle_state == _life_cycle_state_matchmaking_assemble_team ||
        life_cycle_state == _life_cycle_state_matchmaking_find_and_assemble_match ||
        life_cycle_state == _life_cycle_state_matchmaking_assemble_match ||
        life_cycle_state == _life_cycle_state_post_match)
    {
        can_abort = true;
    }
    return can_abort;
}

void network_life_cycle_abort_matchmaking(void)
{
    if (network_life_cycle_can_abort_matchmaking())
    {
        c_network_session * squad_session = life_cycle_globals.life_cycle_state_manager.get_squad_session();
        if (!squad_session->disconnected() && squad_session->established() && !squad_session->leaving_session())
        {
            if (squad_session->is_leader())
            {
                c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
                bool abort_matchmaking = true;
                session_parameters->m_parameters.matchmaking_abort_requested.request_change(&abort_matchmaking);
            }
            else
            {
                generate_event(_event_warning, "networking:logic:matchmaking: only leader can abort matchmaking");
            }
        }
        else
        {
            generate_event(_event_warning, "networking:logic:matchmaking: can't abort matchmaking due to session state");
        }
    }
    else
    {
        generate_event(_event_warning, "networking:logic:matchmaking: attempt to abort matchmaking when we can't");
    }
}

bool network_life_cycle_can_handle_outgoing_active_roster_join_requests(void)
{
    bool result = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    switch (life_cycle_state)
    {
    case _life_cycle_state_pre_game:
        result = true;
        break;
    }
    return result;
}

bool network_life_cycle_can_handle_incoming_active_roster_join_requests(void)
{
    bool result = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    switch (life_cycle_state)
    {
    case _life_cycle_state_pre_game:
        result = true;
        break;
    }
    return result;
}

bool network_life_cycle_should_check_for_simulation_abort(void)
{
    bool check_for_abort = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    switch (life_cycle_state)
    {
    case _life_cycle_state_in_game:
    case _life_cycle_state_in_match:
        check_for_abort = true;
        break;
    }
    return check_for_abort;
}

bool network_life_cycle_get_matchmaking_search_party_properties(s_matchmaking_search_party_properties * search_party_properties_out)
{
    bool result = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    switch (life_cycle_state)
    {
    case _life_cycle_state_matchmaking_find_and_assemble_team:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_team.get_search_party_properties(search_party_properties_out);
        break;
    case _life_cycle_state_matchmaking_assemble_team:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_team.get_search_party_properties(search_party_properties_out);
        break;
    case _life_cycle_state_matchmaking_find_and_assemble_match:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_match.get_search_party_properties(search_party_properties_out);
        break;
    case _life_cycle_state_matchmaking_assemble_match:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_match.get_search_party_properties(search_party_properties_out);
        break;
    }
    return result;
}

bool network_life_cycle_get_matchmaking_gather_party_properties(s_matchmaking_gather_party_properties * gather_party_properties_out)
{
    bool result = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    switch (life_cycle_state)
    {
    case _life_cycle_state_matchmaking_find_and_assemble_team:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_team.get_gather_party_properties(gather_party_properties_out);
        break;
    case _life_cycle_state_matchmaking_assemble_team:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_team.get_gather_party_properties(gather_party_properties_out);
        break;
    case _life_cycle_state_matchmaking_find_and_assemble_match:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_match.get_gather_party_properties(gather_party_properties_out);
        break;
    case _life_cycle_state_matchmaking_assemble_match:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_match.get_gather_party_properties(gather_party_properties_out);
        break;
    }
    return result;
}

c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, 3> network_life_cycle_get_matchmaking_composition_build_flags(void)
{
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, 3> result;
    result.clear();
    switch (life_cycle_state)
    {
    case _life_cycle_state_matchmaking_find_and_assemble_team:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_team.get_matchmaking_composition_build_flags();
        break;
    case _life_cycle_state_matchmaking_assemble_team:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_team.get_matchmaking_composition_build_flags();
        break;
    case _life_cycle_state_matchmaking_assemble_match:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_assemble_match.get_matchmaking_composition_build_flags();
        break;
    case _life_cycle_state_matchmaking_arbitration:
        result = life_cycle_globals.life_cycle_state_handler_matchmaking_arbitration.get_matchmaking_composition_build_flags();
        break;
    }
    return result;
}

void network_life_cycle_notify_out_of_sync(bool determinism_failure)
{
    s_network_session_parameter_synchronous_out_of_sync out_of_sync;
    out_of_sync.out_of_sync = true;
    out_of_sync.determinism_failure = determinism_failure;
    c_network_session * active_session = NULL;
    if (network_session_interface_get_interactive_session(&active_session))
    {
        active_session->get_session_parameters()->m_parameters.synchronous_out_of_sync.request_change(&out_of_sync);
    }
}

bool network_life_cycle_in_squad_session(c_network_session ** out_session)
{
    bool in_session = false;
    if (life_cycle_globals.initialized)
    {
        c_network_session * squad_session = life_cycle_globals.life_cycle_state_manager.get_squad_session();
        if (!squad_session->disconnected())
        {
            if (out_session != NULL)
            {
                *out_session = squad_session;
            }
            in_session = true;
        }
    }
    return in_session;
}

bool network_life_cycle_in_posse_session(c_network_session ** out_session)
{
    bool in_session = false;
    if (life_cycle_globals.initialized)
    {
        c_network_session * posse_session = life_cycle_globals.life_cycle_state_manager.get_posse_session();
        if (!posse_session->disconnected())
        {
            if (out_session != NULL)
            {
                *out_session = posse_session;
            }
            in_session = true;
        }
    }
    return in_session;
}

bool network_life_cycle_in_group_session(c_network_session ** out_session)
{
    bool in_session = false;
    if (life_cycle_globals.initialized)
    {
        c_network_session * group_session = life_cycle_globals.life_cycle_state_manager.get_group_session();
        if (!group_session->disconnected())
        {
            if (out_session != NULL)
            {
                *out_session = group_session;
            }
            in_session = true;
        }
    }
    return in_session;
}

bool network_life_cycle_in_target_session(c_network_session ** out_session)
{
    bool in_session = false;
    if (life_cycle_globals.initialized)
    {
        c_network_session * target_session = life_cycle_globals.life_cycle_state_manager.get_target_session();
        if (!target_session->disconnected())
        {
            if (out_session != NULL)
            {
                *out_session = target_session;
            }
            in_session = true;
        }
    }
    return in_session;
}

c_network_session * network_life_cycle_get_squad_session_for_join(void)
{
    c_network_session * squad_session = NULL;
    if (life_cycle_globals.initialized)
    {
        squad_session = life_cycle_globals.life_cycle_state_manager.get_squad_session();
    }
    return squad_session;
}

c_network_session * network_life_cycle_get_posse_session_for_join(void)
{
    c_network_session * posse_session = NULL;
    if (life_cycle_globals.initialized)
    {
        posse_session = life_cycle_globals.life_cycle_state_manager.get_posse_session();
    }
    return posse_session;
}

c_network_session * network_life_cycle_get_group_session_for_join(void)
{
    c_network_session * group_session = NULL;
    if (life_cycle_globals.initialized)
    {
        group_session = life_cycle_globals.life_cycle_state_manager.get_group_session();
    }
    return group_session;
}

c_network_session * network_life_cycle_get_target_session_for_join(void)
{
    c_network_session * target_session = NULL;
    if (life_cycle_globals.initialized)
    {
        target_session = life_cycle_globals.life_cycle_state_manager.get_target_session();
    }
    return target_session;
}

void network_life_cycle_swap_squad_sessions(void)
{
    if (life_cycle_globals.initialized)
    {
        life_cycle_globals.life_cycle_state_manager.swap_squad_sessions();
    }
}

void network_life_cycle_swap_target_and_posse_sessions(void)
{
    if (life_cycle_globals.initialized)
    {
        life_cycle_globals.life_cycle_state_manager.swap_target_and_posse_sessions();
    }
}

void network_life_cycle_swap_target_and_group_sessions(void)
{
    if (life_cycle_globals.initialized)
    {
        life_cycle_globals.life_cycle_state_manager.swap_target_and_group_sessions();
    }
}

void network_life_cycle_pause(char const * state_string, bool enabled)
{
    life_cycle_globals.life_cycle_state_manager.set_pause_state(state_string, enabled);
}

void network_life_cycle_display_state_strings(void)
{
    life_cycle_globals.life_cycle_state_manager.display_state_strings();
}

void network_life_cycle_notify_lost_connection(e_network_lost_connection_type lost_connection_type)
{
    life_cycle_globals.life_cycle_state_manager.notify_lost_connection(lost_connection_type);
}

void network_life_cycle_notify_booted_from_session(e_network_session_boot_reason boot_reason)
{
    generate_event(_event_message, "networking:logic:life-cycle: notified that we have been booted from a session [reason %d]", boot_reason);
    user_interface_networking_notify_booted_from_session(boot_reason);
}

e_life_cycle_session_type network_life_cycle_in_interactive_session(c_network_session ** out_session)
{
    e_life_cycle_session_type session_type = k_life_cycle_session_type_none;
    switch (network_life_cycle_get_state())
    {
    case _life_cycle_state_none:
    case _life_cycle_state_leaving:
    case _life_cycle_state_joining:
        break;
    case _life_cycle_state_pre_game:
    case _life_cycle_state_start_game:
    case _life_cycle_state_in_game:
    case _life_cycle_state_end_game_write_stats:
    case _life_cycle_state_matchmaking_start:
        if (network_life_cycle_in_squad_session(out_session))
        {
            session_type = _life_cycle_session_type_squad;
        }
        break;
    case _life_cycle_state_matchmaking_recycle:
    case _life_cycle_state_matchmaking_find_and_assemble_team:
    case _life_cycle_state_matchmaking_assemble_team:
    case _life_cycle_state_matchmaking_find_and_assemble_match:
    case _life_cycle_state_matchmaking_assemble_match:
    case _life_cycle_state_matchmaking_arbitration:
    case _life_cycle_state_matchmaking_select_host:
        if (network_life_cycle_in_posse_session(out_session))
        {
            session_type = _life_cycle_session_type_posse;
        }
        break;
    case _life_cycle_state_matchmaking_prepare_map:
    case _life_cycle_state_in_match:
    case _life_cycle_state_end_match_write_stats:
    case _life_cycle_state_matchmaking_prepare_rematch:
    case _life_cycle_state_post_match:
        if (network_life_cycle_in_group_session(out_session))
        {
            session_type = _life_cycle_session_type_group;
        }
        break;
    }
    return session_type;
}

bool network_life_cycle_in_system_link_advertisable_session(c_network_session ** out_session)
{
    bool advertise_session = false;
    if (life_cycle_globals.initialized)
    {
        c_network_session * squad_session = life_cycle_globals.life_cycle_state_manager.get_squad_session();
        if (squad_session->is_host() && squad_session->session_class() == _network_session_class_2 && squad_session->has_managed_session_connection())
        {
            if (out_session != NULL)
            {
                *out_session = squad_session;
            }
            advertise_session = true;
        }
    }
    return advertise_session;
}

bool network_life_cycle_get_channel_manager(c_network_channel_manager ** channel_manager)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1114, channel_manager);
    *channel_manager = NULL;
    if (life_cycle_globals.initialized)
    {
        *channel_manager = life_cycle_globals.life_cycle_state_manager.get_channel_manager();
        result = true;
    }
    return result;
}

bool network_life_cycle_can_change_network_files(void)
{
    bool can_change_network_files = false;
    switch (network_life_cycle_get_state())
    {
    case _life_cycle_state_none:
    case _life_cycle_state_pre_game:
    case _life_cycle_state_in_game:
    case _life_cycle_state_end_game_write_stats:
    case _life_cycle_state_in_match:
    case _life_cycle_state_end_match_write_stats:
    case _life_cycle_state_matchmaking_prepare_rematch:
    case _life_cycle_state_post_match:
        can_change_network_files = true;
        break;
    }
    return can_change_network_files;
}

bool network_life_cycle_session_should_use_posse_membership_for_election(c_network_session const * session)
{
    bool result = false;
    if (session == life_cycle_globals.life_cycle_state_manager.get_group_session())
    {
        e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
        switch (life_cycle_state)
        {
        case _life_cycle_state_matchmaking_assemble_team:
        case _life_cycle_state_matchmaking_assemble_match:
        case _life_cycle_state_post_match:
            result = true;
            break;
        }
    }
    return result;
}

bool network_life_cycle_session_should_handoff_on_reestablish_after_election(c_network_session const * session)
{
    bool should_handoff = false;
    return should_handoff;
}

bool network_life_cycle_session_should_migrate_on_disband_and_reestablish(c_network_session const * session)
{
    bool should_migrate = false;
    if (session == life_cycle_globals.life_cycle_state_manager.get_group_session())
    {
        should_migrate = true;
    }
    return should_migrate;
}

bool network_life_cycle_session_should_track_peer_leave_reasons(c_network_session const * session)
{
    c_network_session * interactive_session = NULL;
    bool track_leave_reasons = false;
    if (network_life_cycle_in_interactive_session(&interactive_session) != k_life_cycle_session_type_none && session == interactive_session)
    {
        track_leave_reasons = true;
    }
    return track_leave_reasons;
}

bool network_life_cycle_session_issues_security_challenges(c_network_session const * session)
{
    bool issues_challenges = false;
    if (session->session_class() == _network_session_class_xbox_live)
    {
        c_life_cycle_state_handler const * state_handler = life_cycle_globals.life_cycle_state_manager.get_current_state_handler();
        if (state_handler->test_flag(_life_cycle_state_handler_requires_group_session_bit) && session == life_cycle_globals.life_cycle_state_manager.get_group_session())
        {
            switch (network_life_cycle_get_state())
            {
            case _life_cycle_state_matchmaking_prepare_map:
            case _life_cycle_state_in_match:
            case _life_cycle_state_end_match_write_stats:
            case _life_cycle_state_matchmaking_prepare_rematch:
            case _life_cycle_state_post_match:
                issues_challenges = true;
                break;
            }
        }
        else if (state_handler->test_flag(_life_cycle_state_handler_requires_squad_session_bit) && session == life_cycle_globals.life_cycle_state_manager.get_squad_session())
        {
            issues_challenges = true;
        }
    }
    issues_challenges = false;
    if (!version_is_tracked_build())
    {
        bool untracked_build = true;
        if (untracked_build)
        {
            issues_challenges = false;
        }
    }
    if (issues_challenges && get_network_configuration().banhammer.m_u8_0609 && !network_life_cycle_in_matchmaking())
    {
        issues_challenges = false;
    }
    return issues_challenges;
}

void network_life_cycle_notify_disband_and_reestablish(c_network_session const * session)
{
    bool disband_squad = false;
    bool disband_posse = false;
    if (session == life_cycle_globals.life_cycle_state_manager.get_squad_session())
    {
        generate_event(_event_message, "networking:logic:life_cycle: notified that SQUAD has been disbanded and reestablished");
    }
    else if (session == life_cycle_globals.life_cycle_state_manager.get_posse_session())
    {
        generate_event(_event_message, "networking:logic:life_cycle: notified that POSSE has been disbanded and reestablished");
        disband_squad = true;
    }
    else if (session == life_cycle_globals.life_cycle_state_manager.get_group_session())
    {
        generate_event(_event_message, "networking:logic:life_cycle: notified that GROUP has been disbanded and reestablished");
        disband_squad = true;
        disband_posse = true;
    }
    if (disband_squad)
    {
        c_network_session * squad_session = life_cycle_globals.life_cycle_state_manager.get_squad_session();
        if (squad_session->disconnected())
        {
            generate_event(_event_warning, "networking:logic:life_cycle: squad disconnected, can't disband and reestablish");
        }
        else
        {
            squad_session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
        }
    }
    if (disband_posse)
    {
        c_network_session * posse_session = life_cycle_globals.life_cycle_state_manager.get_posse_session();
        if (posse_session->disconnected())
        {
            generate_event(_event_warning, "networking:logic:life_cycle: posse disconnected, can't disband and reestablish");
        }
        else
        {
            posse_session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
        }
    }
}

bool network_life_cycle_should_show_scoreboard_during_start_game(void)
{
    bool show_scoreboard = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    switch (life_cycle_state)
    {
    case _life_cycle_state_start_game:
        show_scoreboard = true;
        break;
    }
    return show_scoreboard;
}

void network_life_cycle_set_host_selection_data(s_network_session_find_host_results const * host_selection_results)
{
    c_matchmaking_quality * matchmaking_quality = life_cycle_globals.life_cycle_state_manager.get_matchmaking_quality();
    if (!matchmaking_quality->has_set_group_game_host_selection_data())
    {
        matchmaking_quality->set_group_game_host_selection_data(host_selection_results);
    }
}

bool network_life_cycle_create_local_squad(e_network_session_class squad_session_class)
{
    bool squad_created = false;
    assert_tag_debug_untracked_jul_11_2011(1414, life_cycle_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(1415, squad_session_class>=0 && squad_session_class<k_network_session_class_count);
    c_network_session * squad_session = life_cycle_globals.life_cycle_state_manager.get_squad_session();
    if (squad_session->leaving_session())
    {
        squad_session->force_disconnect();
    }
    if (squad_session->disconnected())
    {
        c_flags<e_session_creation_flags, unsigned char, k_session_creation_flags_count> creation_flags;
        bool squad_is_live = squad_session_class == _network_session_class_xbox_live;
        generate_event(_event_message, "networking:logic:create_local_squad: creating a new local squad, live=%d", squad_is_live);
        creation_flags.set(_session_creation_master_bit, true);
        creation_flags.set(_session_creation_uses_presence_bit, squad_is_live);
        s_online_context creation_contexts[2] =
        {
            { _online_context_id_game_mode, _online_context_value_game_mode_non_matchmaking },
            { _online_context_id_game_type, _online_context_value_game_type_standard }
        };
        if (squad_session->create_host_session(creation_flags, squad_session_class, _transport_platform_unknown, NULL, creation_contexts, 2))
        {
            squad_created = true;
            network_session_interface_update_session(squad_session);
        }
        else
        {
            generate_event(_event_error, "networking:logic:create: squad creation failed");
        }
    }
    else
    {
        generate_event(_event_warning, "networking:logic:create: can't create, squad already in state %s", squad_session->get_state_string());
    }
    return squad_created;
}

void network_life_cycle_update(void)
{
    if (life_cycle_globals.initialized)
    {
        multiplayer_game_hopper_update();
        life_cycle_globals.life_cycle_state_manager.update();
        logic_qos_reply_manager_update();
    }
}

bool network_life_cycle_in_matchmaking(void)
{
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    return network_life_cycle_state_in_matchmaking(life_cycle_state);
}

bool network_life_cycle_in_matchmaking_prepare_map(void)
{
    return network_life_cycle_get_state() == _life_cycle_state_matchmaking_prepare_map;
}

bool network_life_cycle_in_matchmaking_and_tracking_badness(void)
{
    bool tracking_badness = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    switch (life_cycle_state)
    {
    case _life_cycle_state_matchmaking_select_host:
    case _life_cycle_state_matchmaking_prepare_map:
    case _life_cycle_state_in_match:
    case _life_cycle_state_end_match_write_stats:
        tracking_badness = true;
        break;
    }
    return tracking_badness;
}

bool network_life_cycle_state_in_matchmaking(e_life_cycle_state life_cycle_state)
{
    return life_cycle_state == _life_cycle_state_matchmaking_start ||
        life_cycle_state == _life_cycle_state_matchmaking_recycle ||
        life_cycle_state == _life_cycle_state_matchmaking_find_and_assemble_team ||
        life_cycle_state == _life_cycle_state_matchmaking_assemble_team ||
        life_cycle_state == _life_cycle_state_matchmaking_find_and_assemble_match ||
        life_cycle_state == _life_cycle_state_matchmaking_assemble_match ||
        life_cycle_state == _life_cycle_state_matchmaking_arbitration ||
        life_cycle_state == _life_cycle_state_matchmaking_select_host ||
        life_cycle_state == _life_cycle_state_matchmaking_prepare_map ||
        life_cycle_state == _life_cycle_state_in_match ||
        life_cycle_state == _life_cycle_state_end_match_write_stats ||
        life_cycle_state == _life_cycle_state_matchmaking_prepare_rematch ||
        life_cycle_state == _life_cycle_state_post_match;
}

bool network_life_cycle_in_game(void)
{
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    return life_cycle_state == _life_cycle_state_in_match || life_cycle_state == _life_cycle_state_in_game;
}

e_network_join_refuse_reason network_squad_session_is_joinable(void)
{
    e_network_join_refuse_reason result = _network_join_refuse_reason_none;
    c_network_session * squad_session = NULL;
    if (network_life_cycle_in_squad_session(&squad_session) && squad_session->established())
    {
        c_network_session_membership const * membership = squad_session->get_session_membership();
        if (network_life_cycle_in_matchmaking())
        {
            result = _network_join_refuse_reason_18;
        }
        else if (membership->get_player_count() > squad_session->get_maximum_player_count())
        {
            result = _network_join_refuse_reason_7;
        }
    }
    return result;
}

long network_squad_session_get_host_player_index(void)
{
    c_network_session * squad_session = NULL;
    long host_player_index = NONE;
    if (network_life_cycle_in_squad_session(&squad_session) && squad_session->established())
    {
        c_network_session_membership const * membership = squad_session->get_session_membership();
        long host_peer_index = membership->host_peer_index();
        for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
        {
            if (membership->is_player_valid(player_index))
            {
                s_network_session_player const * player = membership->get_player(player_index);
                if (player->peer_index == host_peer_index)
                {
                    host_player_index = player_index;
                    break;
                }
            }
        }
    }
    return host_player_index;
}

bool network_squad_session_set_closed_by_user(bool closed_by_user)
{
    bool result = false;
    c_network_session * squad_session = NULL;
    if (network_life_cycle_in_squad_session(&squad_session))
    {
        squad_session->set_closed_by_user(closed_by_user);
        result = true;
    }
    return result;
}

/* ---------- private code */

static void network_life_cycle_disconnect_sessions(void)
{
    {
        c_network_session * squad_session = life_cycle_globals.life_cycle_state_manager.get_squad_session();
        generate_event(_event_message, "networking:lifecycle: FORCE-DISCONNECTING SQUAD");
        squad_session->force_disconnect();
    }
    {
        c_network_session * group_session = life_cycle_globals.life_cycle_state_manager.get_group_session();
        generate_event(_event_message, "networking:lifecycle: FORCE-DISCONNECTING GROUP");
        group_session->force_disconnect();
    }
}
