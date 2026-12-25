#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_session_interface.cpp"

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\networking\logic\network_session_interface.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\language.h"
#include "omaha\data_mining\data_mine_management.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_appearance.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\levels.h"
#include "omaha\main\loading.h"
#include "omaha\main\main_game.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\crc.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\network_active_roster_join_manager.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\networking\logic\network_party.h"
#include "omaha\networking\logic\network_session_membership_interface.h"
#include "omaha\networking\logic\network_session_parameter_interface.h"
#include "omaha\networking\messages\network_messages_session_membership.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\online\online_friend_xenon.h"
#include "omaha\networking\online\online_party_xenon.h"
#include "omaha\networking\online\online_session_search_xenon.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\online\online_user_xenon.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_manager.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_game.h"
#include "omaha\networking\session\network_session_parameters_quality.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_qos.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\saved_games\storage_device.h"
#include "omaha\saved_games\storage_device_manager.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\text\unicode.h"

#include <stdio.h>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * k_peer_status_flag_descriptions[k_network_session_peer_properties_status_flags_count] =
{
    "game-stats-written",
    "match-ready-to-start",
    "match-ready-to-recycle",
    "match-posse-started",
    "match-posse-start-failed",
    "match-arbitration-succeeded",
    "match-arbitration-failed",
    "match-teams-selected",
    "match-repeated-play-set",
    "match-started",
    "match-start-failed",
    "match-initial-stats-written",
    "match-initial-stats-write-failed",
    "match-stats-written",
    "match-rematch-client",
    "match-rematch-host",
    "match-rematch-complete",
    "match-host-selection-complete",
    "match-post-match-countdown",
    "match-idle-controller",
    "match-ready-for-next-match",
    "match-simulation-aborted",
    "match-request-sync-bit",
    "match-acknowledge-sync-bit"
};

static float const k_social_preference_without_voice_device = -1.0f;

static s_network_session_interface_globals session_interface_globals;

/* ---------- public code */

bool network_session_interface_initialize(
    c_network_session_manager * session_manager)
{
    memset(&session_interface_globals, 0, sizeof(session_interface_globals));
    session_interface_globals.session_manager = session_manager;
    session_interface_globals.initialized = true;
    session_interface_globals.ready_hopper_identifier = static_cast<unsigned short>(NONE);
    session_interface_globals.game_start_warning = _session_game_start_warning_none;
    session_interface_globals.game_start_error = _session_game_start_error_none;
    session_interface_globals.local_specific_film_time = static_cast<unsigned long>(NONE);
    session_interface_globals.dlc_monitor.initialize();
    for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
    {
        assert_tag_debug_untracked_jul_11_2011(272, output_user_index<NUMBEROF(session_interface_globals.users));
        session_interface_globals.users[output_user_index].desired_multiplayer_team = _multiplayer_team_none;
    }
    if (!network_get_machine_name(session_interface_globals.machine_name, NUMBEROF(session_interface_globals.machine_name)))
    {
        session_interface_globals.machine_name[0] = 0;
    }
    return session_interface_globals.initialized;
}

void s_network_session_interface_dlc_monitor::initialize(void)
{
    map_id = k_map_id_none;
    hopper_identifier = static_cast<unsigned short>(NONE);
}

void network_session_interface_dispose(void)
{
    memset(&session_interface_globals, 0, sizeof(session_interface_globals));
}

void network_session_interface_update(void)
{
    c_network_session * session = NULL;
    assert_tag_debug_untracked_jul_11_2011(304, session_interface_globals.initialized);
    network_session_interface_update_local_state();
    network_session_interface_update_local_users();
    network_session_interface_update_dlc_monitor();
    for (long session_index = 0; session_index < k_network_maximum_sessions; session_index++)
    {
        session = session_interface_globals.session_manager->get_session(session_index);
        if (!session->disconnected())
        {
            network_session_interface_update_session(session);
        }
    }
    network_session_interface_update_join_a_friend();
    {
        c_network_session * squad_session = NULL;
        if (network_session_interface_get_squad_session(&squad_session))
        {
            c_network_session_parameters const * session_parameters = squad_session->get_session_parameters();
            if (session_parameters->m_parameters.leader_properties.get_allowed())
            {
                s_network_session_parameter_leader_properties const * leader_properties = session_parameters->m_parameters.leader_properties.get();
                online_url_use_user_override_hopper_directory(leader_properties->override_hopper_directory);
            }
        }
    }
}

void network_session_interface_reset(
    long session_index)
{
    assert_tag_debug_untracked_jul_11_2011(348, session_index>=0 && session_index<k_network_maximum_sessions);
    memset(&session_interface_globals.peer_session_data[session_index], 0, sizeof(session_interface_globals.peer_session_data[session_index]));
    for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
    {
        memset(&session_interface_globals.users[output_user_index].session_data[session_index], 0, sizeof(session_interface_globals.users[output_user_index].session_data[session_index]));
    }
}

bool network_squad_session_set_closed_status(
    e_network_session_closed_status closed_status)
{
    bool success = false;
    c_network_session * session = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        success = session->set_closed_mode(closed_status);
    }
    return success;
}

bool network_squad_session_set_countdown_timer(
    bool start_countdown,
    long countdown_timer,
    e_network_game_countdown_delayed_reason delayed_reason,
    e_output_user_index output_user_index)
{
    bool success = false;
    c_network_session * session = NULL;
    assert_tag_debug_untracked_jul_11_2011(385, countdown_timer>=0);
    assert_tag_debug_untracked_jul_11_2011(386, VALID_INDEX(output_user_index, k_number_of_output_users));
    if (network_session_interface_get_squad_session(&session))
    {
        s_network_session_interface_user const * user = &session_interface_globals.users[output_user_index];
        if (network_session_interface_local_user_exists(output_user_index))
        {
            c_network_session_parameters * session_parameters = session->get_session_parameters();
            if (session_parameters->m_parameters.countdown_timer.request_change(start_countdown, countdown_timer, delayed_reason, &user->identifier))
            {
                success = true;
            }
            else
            {
                generate_event(_event_error, "networking:logic:session: countdown timer request [%s, %d] failed", start_countdown ? "start" : "stop", countdown_timer);
            }
        }
        else
        {
            generate_event(_event_warning, "networking:logic:session: countdown-timer responsible user [#%d] does not exist", output_user_index);
        }
    }
    return success;
}

long network_squad_session_get_player_count(void)
{
    long player_count = NONE;
    c_network_session * session = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        player_count = session->get_player_count();
    }
    return player_count;
}

long network_squad_session_get_maximum_player_count(void)
{
    long maximum_player_count = k_network_maximum_players_per_session;
    c_network_session * session = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        maximum_player_count = session->get_maximum_player_count();
    }
    return maximum_player_count;
}

bool network_squad_session_set_maximum_player_count(
    long maximum_player_count)
{
    bool success = false;
    c_network_session * session = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters * session_parameters = session->get_session_parameters();
        if (maximum_player_count < session->get_session_membership()->get_player_count())
        {
            generate_event(_event_warning, "networking:session: can't set maximum player count to less that we we already have");
        }
        else
        {
            success = session_parameters->m_parameters.session_size.request_set_max_player_count(maximum_player_count);
        }
    }
    return success;
}

bool network_squad_session_local_peer_is_leader(void)
{
    bool local_peer_is_leader = false;
    c_network_session * session = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        local_peer_is_leader = session->is_leader();
    }
    return local_peer_is_leader;
}

bool network_squad_session_local_peer_is_host(void)
{
    bool is_host = false;
    c_network_session * session = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        is_host = session->is_host();
    }
    return is_host;
}

bool network_squad_session_whack_to_offline_session_class(void)
{
    bool success = false;
    c_network_session * session = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        if (session->session_class() != _network_session_class_system_link)
        {
            session->whack_session_to_offline_session_class();
        }
        success = true;
    }
    return success;
}

long network_squad_session_get_best_host_estimated_maximum_player_count(void)
{
    long maximum_player_count = 0;
    c_network_session * session = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_membership const * session_membership = session->get_session_membership();
        matchmaking_evaluate_session_composition_host_quality(session_membership, NULL, NULL, &maximum_player_count, NULL);
    }
    return maximum_player_count;
}

bool network_squad_session_delegate_leadership(
    long player_index)
{
    c_network_session * squad_session = NULL;
    long local_peer_index;
    long leader_peer_index;
    long peer_count;
    c_flags<long, unsigned long, 16> peer_valid_flags;
    s_network_session_peer const * peers;
    c_flags<long, unsigned long, 16> player_valid_flags;
    s_network_session_player const * players;
    bool delegated = false;
    assert_tag_debug_untracked_jul_11_2011(544, player_index>=0 && player_index<k_maximum_players);
    if (network_session_interface_get_squad_session(&squad_session)
        && network_squad_session_get_membership(&local_peer_index, NULL, &leader_peer_index, &peer_count, &peer_valid_flags, &peers, NULL, &player_valid_flags, &players))
    {
        if (local_peer_index == leader_peer_index)
        {
            if (player_valid_flags.test(player_index))
            {
                s_network_session_player const * player = &players[player_index];
                if (player->peer_index != local_peer_index)
                {
                    assert_tag_debug_untracked_jul_11_2011(557, VALID_INDEX(player->peer_index, k_network_maximum_machines_per_session));
                    assert_tag_debug_untracked_jul_11_2011(558, peer_valid_flags.test(player->peer_index));
                    if (squad_session->leader_request_delegate_leadership(&peers[player->peer_index].secure_address))
                    {
                        delegated = true;
                    }
                    else
                    {
                        generate_event(_event_error, "networking:logic:squad: failed to delegate leadership to player [#%d] peer [#%d]", player_index, player->peer_index);
                    }
                }
                else
                {
                    generate_event(_event_error, "networking:logic:squad: can't delegate leadership to player [#%d], they are on our local machine [peer #%d]", player_index, local_peer_index);
                }
            }
            else
            {
                generate_event(_event_error, "networking:logic:squad: can't delegate leadership to invalid player index [#%d]", player_index);
            }
        }
        else
        {
            generate_event(_event_error, "networking:logic:squad: can't delegate leadership, we are not leader of our squad");
        }
    }
    else
    {
        generate_event(_event_error, "networking:logic:squad: can't delegate leadership, no established squad session exists");
    }
    return delegated;
}

bool network_squad_session_delegate_host(
    long player_index)
{
    c_network_session * squad_session = NULL;
    long local_peer_index;
    long host_peer_index;
    long peer_count;
    c_flags<long, unsigned long, 16> peer_valid_flags;
    s_network_session_peer const * peers;
    c_flags<long, unsigned long, 16> player_valid_flags;
    s_network_session_player const * players;
    bool delegated = false;
    assert_tag_debug_untracked_jul_11_2011(606, player_index>=0 && player_index<k_maximum_players);
    if (network_session_interface_get_squad_session(&squad_session)
        && network_squad_session_get_membership(&local_peer_index, &host_peer_index, NULL, &peer_count, &peer_valid_flags, &peers, NULL, &player_valid_flags, &players))
    {
        if (local_peer_index == host_peer_index)
        {
            if (player_valid_flags.test(player_index))
            {
                s_network_session_player const * player = &players[player_index];
                if (player->peer_index != local_peer_index)
                {
                    assert_tag_debug_untracked_jul_11_2011(619, VALID_INDEX(player->peer_index, k_network_maximum_machines_per_session));
                    assert_tag_debug_untracked_jul_11_2011(620, peer_valid_flags.test(player->peer_index));
                    if (squad_session->host_delegate_host(player->peer_index, false))
                    {
                        delegated = true;
                    }
                    else
                    {
                        generate_event(_event_error, "networking:logic:squad: failed to delegate host to player [#%d] peer [#%d]", player_index, player->peer_index);
                    }
                }
                else
                {
                    generate_event(_event_error, "networking:logic:squad: can't delegate host to player [#%d], they are on our local machine [peer #%d]", player_index, local_peer_index);
                }
            }
            else
            {
                generate_event(_event_error, "networking:logic:squad: can't delegate host to invalid player index [#%d]", player_index);
            }
        }
        else
        {
            generate_event(_event_error, "networking:logic:squad: can't delegate host, we are not host of our squad [#%d != #%d]", local_peer_index, host_peer_index);
        }
    }
    else
    {
        generate_event(_event_error, "networking:logic:squad: can't delegate host, no established squad session exists");
    }
    return delegated;
}

bool network_squad_session_boot_player(
    long player_index,
    e_network_session_boot_reason boot_reason)
{
    c_network_session * squad_session = NULL;
    long local_peer_index;
    long leader_peer_index;
    long peer_count;
    c_flags<long, unsigned long, 16> peer_valid_flags;
    s_network_session_peer const * peers;
    c_flags<long, unsigned long, 16> player_valid_flags;
    s_network_session_player const * players;
    bool booted = false;
    assert_tag_debug_untracked_jul_11_2011(670, player_index>=0 && player_index<k_maximum_players);
    if (network_session_interface_get_squad_session(&squad_session)
        && network_squad_session_get_membership(&local_peer_index, NULL, &leader_peer_index, &peer_count, &peer_valid_flags, &peers, NULL, &player_valid_flags, &players))
    {
        if (local_peer_index == leader_peer_index)
        {
            if (player_valid_flags.test(player_index))
            {
                s_network_session_player const * player = &players[player_index];
                if (player->peer_index != local_peer_index)
                {
                    assert_tag_debug_untracked_jul_11_2011(683, VALID_INDEX(player->peer_index, k_network_maximum_machines_per_session));
                    assert_tag_debug_untracked_jul_11_2011(684, peer_valid_flags.test(player->peer_index));
                    if (squad_session->leader_request_boot_machine(&peers[player->peer_index].secure_address, boot_reason))
                    {
                        booted = true;
                    }
                    else
                    {
                        generate_event(_event_error, "networking:logic:squad: failed to boot player [#%d] peer [#%d]", player_index, player->peer_index);
                    }
                }
                else
                {
                    generate_event(_event_error, "networking:logic:squad: failed to boot player [#%d], they are on our local machine peer [#%d]", player_index, local_peer_index);
                }
            }
            else
            {
                generate_event(_event_error, "networking:logic:squad: can't boot invalid player index [#%d]", player_index);
            }
        }
        else
        {
            generate_event(_event_error, "networking:logic:squad: can't boot player [#%d], we are not leader of our squad us [#%d] != leader [#%d]", player_index, local_peer_index, leader_peer_index);
        }
    }
    else
    {
        generate_event(_event_error, "networking:logic:squad: can't boot player, no squad session exists");
    }
    return booted;
}

void network_session_interface_handle_message(
    e_session_network_message message)
{
    switch (message)
    {
    case _session_network_message_guide_opened:
        if (network_session_interface_local_machine_in_sessions_with_peers())
        {
            session_interface_globals.was_guide_opened_during_a_multiplayer_session = true;
        }
        else
        {
            session_interface_globals.was_guide_opened_during_a_multiplayer_session = true;
        }
        generate_event(_event_message, "networking:logic:session: processing 'guide opened' message [%s]", session_interface_globals.was_guide_opened_during_a_multiplayer_session ? "IN SESSION WITH DUDES" : "ALONE");
        break;
    case _session_network_message_guide_closed:
        break;
    case _session_network_message_2:
        break;
    case _session_network_message_live_connection_gained:
        online_set_is_connected_to_live(true);
        break;
    case _session_network_message_all_players_signed_out:
        generate_event(_event_message, "networking:logic:session: processing 'all players signed out' message");
        network_session_interface_handle_lost_connection(_network_lost_connection_all_players_signed_out);
        break;
    case _session_network_message_live_connection_lost:
        generate_event(_event_message, "networking:logic:session: processing 'lost connection to live' message");
        network_session_interface_handle_lost_connection(_network_lost_connection_live);
        break;
    case _session_network_message_network_connection_lost:
        generate_event(_event_message, "networking:logic:session: processing 'network connection lost' message");
        network_session_interface_handle_lost_connection(_network_lost_connection_ethernet);
        break;
    default:
        generate_event(_event_warning, "networking:logic:session: unknown network message %d", message);
        break;
    }
}

bool network_session_interface_local_machine_in_sessions_with_peers(void)
{
    bool in_session_with_peers = false;
    if (!in_session_with_peers)
    {
        c_network_session * squad_session = NULL;
        if (network_life_cycle_in_squad_session(&squad_session))
        {
            in_session_with_peers = network_session_interface_local_machine_in_session_with_peers(squad_session);
        }
    }
    if (!in_session_with_peers)
    {
        c_network_session * posse_session = NULL;
        if (network_life_cycle_in_posse_session(&posse_session))
        {
            in_session_with_peers = network_session_interface_local_machine_in_session_with_peers(posse_session);
        }
    }
    if (!in_session_with_peers)
    {
        c_network_session * group_session = NULL;
        if (network_life_cycle_in_group_session(&group_session))
        {
            in_session_with_peers = network_session_interface_local_machine_in_session_with_peers(group_session);
        }
    }
    return in_session_with_peers;
}

bool network_session_interface_local_machine_in_session_with_peers(
    c_network_session const * session)
{
    bool has_peers = false;
    c_network_session_membership const * session_membership = session->get_session_membership_unsafe();
    if (session_membership != NULL && session_membership->get_peer_count() > 1)
    {
        has_peers = true;
    }
    return has_peers;
}

void network_session_interface_handle_lost_connection(
    e_network_lost_connection_type lost_connection_type)
{
    online_set_is_connected_to_live(false);
    network_life_cycle_notify_lost_connection(lost_connection_type);
}

bool network_session_interface_was_guide_opened_during_a_multiplayer_session(void)
{
    return session_interface_globals.was_guide_opened_during_a_multiplayer_session;
}

void network_session_interface_set_local_name(
    wchar_t const * machine_name,
    wchar_t const * session_name)
{
    assert_tag_debug_untracked_jul_11_2011(987, machine_name);
    assert_tag_debug_untracked_jul_11_2011(988, session_name);
    assert_tag_debug_untracked_jul_11_2011(989, session_interface_globals.initialized);
    if (session_interface_globals.machine_name[0] == 0 || ustrstr(session_interface_globals.machine_name, L"unknown_user") != NULL)
    {
        ustrnzcpy(session_interface_globals.machine_name, machine_name, NUMBEROF(session_interface_globals.machine_name));
    }
    ustrnzcpy(session_interface_globals.session_name, session_name, NUMBEROF(session_interface_globals.session_name));
}

void network_session_interface_add_local_user(
    e_output_user_index output_user_index,
    s_player_identifier const * player_identifier)
{
    assert_tag_debug_untracked_jul_11_2011(1010, VALID_INDEX(output_user_index, k_number_of_output_users));
    s_network_session_interface_user * user = &session_interface_globals.users[output_user_index];
    for (long check_user_index = 0; check_user_index < NUMBEROF(session_interface_globals.users); check_user_index++)
    {
        if (session_interface_globals.users[check_user_index].user_state == _network_interface_user_state_13)
        {
            session_interface_globals.users[check_user_index].user_state = _network_interface_user_state_none;
        }
    }
    memset(user, 0, sizeof(*user));
    user->user_state = _network_interface_user_state_valid;
    user->identifier = *player_identifier;
    generate_event(_event_message, "networking:logic:session: local user %d set player identifier=%s", output_user_index, player_identifier_get_string(&user->identifier));
}

void network_session_interface_remove_local_user(
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(1036, VALID_INDEX(output_user_index, k_number_of_output_users));
    s_network_session_interface_user * user = &session_interface_globals.users[output_user_index];
    generate_event(_event_message, "networking:logic:session: local user %d removed, player identifier=%s", output_user_index, player_identifier_get_string(&user->identifier));
    memset(user, 0, sizeof(*user));
    user->desired_multiplayer_team = _multiplayer_team_none;
}

bool network_session_interface_get_is_zombie_local_user(
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(1049, VALID_INDEX(output_user_index, k_number_of_output_users));
    return session_interface_globals.users[output_user_index].user_state == _network_interface_user_state_zombie;
}

void network_session_interface_set_is_zombie_local_user(
    e_output_user_index output_user_index,
    bool is_zombie)
{
    assert_tag_debug_untracked_jul_11_2011(1058, VALID_INDEX(output_user_index, k_number_of_output_users));
    if (is_zombie)
    {
        session_interface_globals.users[output_user_index].user_state = _network_interface_user_state_zombie;
    }
    else
    {
        memset(&session_interface_globals.users[output_user_index], 0, sizeof(session_interface_globals.users[output_user_index]));
    }
}

bool network_session_interface_local_user_exists(
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(1075, VALID_INDEX(output_user_index, NUMBEROF(session_interface_globals.users)));
    e_network_interface_user_state user_state = session_interface_globals.users[output_user_index].user_state;
    return user_state == _network_interface_user_state_valid;
}

e_network_interface_user_state network_session_interface_get_local_user_state(
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(1086, VALID_INDEX(output_user_index, NUMBEROF(session_interface_globals.users)));
    return session_interface_globals.users[output_user_index].user_state;
}

void network_session_interface_set_local_user_state(
    e_output_user_index output_user_index,
    e_network_interface_user_state user_state)
{
    if (output_user_index != k_output_user_none || user_state != _network_interface_user_state_none)
    {
        assert_tag_debug_untracked_jul_11_2011(1097, VALID_INDEX(output_user_index, NUMBEROF(session_interface_globals.users)));
        if (!network_session_interface_local_user_exists(output_user_index))
        {
            session_interface_globals.users[output_user_index].user_state = user_state;
        }
        else
        {
            generate_event(_event_warning, "networking:logic:session: requested to connect local user #%d who already exists", output_user_index);
        }
    }
}

bool network_session_interface_get_is_user_signed_in(
    e_output_user_index output_user_index)
{
    bool is_signed_in = false;
    assert_tag_debug_untracked_jul_11_2011(1116, VALID_INDEX(output_user_index, NUMBEROF(session_interface_globals.users)));
    switch (session_interface_globals.users[output_user_index].user_state)
    {
    case _network_interface_user_state_valid:
    case _network_interface_user_state_zombie:
    case _network_interface_user_state_3:
    case _network_interface_user_state_4:
    case _network_interface_user_state_5:
    case _network_interface_user_state_6:
    case _network_interface_user_state_7:
    case _network_interface_user_state_8:
    case _network_interface_user_state_9:
    case _network_interface_user_state_10:
    case _network_interface_user_state_11:
        is_signed_in = true;
        break;
    }
    return is_signed_in;
}

bool network_session_interface_get_local_user_identifier(
    e_output_user_index output_user_index,
    s_player_identifier * player_identifier,
    bool allow_users_in_erroneous_states)
{
    assert_tag_debug_untracked_jul_11_2011(1143, VALID_INDEX(output_user_index, k_number_of_output_users));
    assert_tag_debug_untracked_jul_11_2011(1144, player_identifier);
    bool success = allow_users_in_erroneous_states ? session_interface_globals.users[output_user_index].user_state != _network_interface_user_state_none : network_session_interface_local_user_exists(output_user_index);
    if (success)
    {
        *player_identifier = session_interface_globals.users[output_user_index].identifier;
    }
    return success;
}

unsigned __int64 network_session_interface_get_local_user_xuid(
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(1161, VALID_INDEX(output_user_index, k_number_of_output_users));
    return session_interface_globals.users[output_user_index].player_data.client.player_xuid;
}

bool network_session_interface_is_local_user_silver_or_gold_live(
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(1169, VALID_INDEX(output_user_index, k_number_of_output_users));
    return session_interface_globals.users[output_user_index].player_data.client.flags.test(_is_silver_or_gold_live_bit);
}

bool network_session_interface_is_local_user_online_enabled(
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(1177, VALID_INDEX(output_user_index, k_number_of_output_users));
    return session_interface_globals.users[output_user_index].player_data.client.flags.test(_is_online_enabled_bit);
}

bool network_session_interface_is_user_created_content_allowed(
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(1185, VALID_INDEX(output_user_index, k_number_of_output_users));
    return session_interface_globals.users[output_user_index].player_data.client.flags.test(_is_user_created_content_allowed_bit);
}

bool network_session_interface_is_friend_created_content_allowed(
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(1193, VALID_INDEX(output_user_index, k_number_of_output_users));
    return session_interface_globals.users[output_user_index].player_data.client.flags.test(_is_friend_created_content_allowed_bit);
}

void network_session_interface_set_local_user_xuid(
    e_output_user_index output_user_index,
    unsigned __int64 player_xuid,
    bool is_silver_or_gold_live,
    bool is_online_enabled,
    bool is_free_live_gold_account,
    bool is_user_created_content_allowed,
    bool is_friend_created_content_allowed)
{
    assert_tag_debug_untracked_jul_11_2011(1207, VALID_INDEX(output_user_index, k_number_of_output_users));
    s_network_session_interface_user * user = &session_interface_globals.users[output_user_index];
    if (player_xuid != user->player_data.client.player_xuid
        || is_silver_or_gold_live != user->player_data.client.flags.test(_is_silver_or_gold_live_bit)
        || is_online_enabled != user->player_data.client.flags.test(_is_online_enabled_bit)
        || is_free_live_gold_account != user->player_data.client.flags.test(_is_free_live_gold_account_bit)
        || is_user_created_content_allowed != user->player_data.client.flags.test(_is_user_created_content_allowed_bit)
        || is_friend_created_content_allowed != user->player_data.client.flags.test(_is_friend_created_content_allowed_bit))
    {
        user->player_update_number++;
        user->player_data.client.player_xuid = player_xuid;
        user->player_data.client.flags.set(_is_silver_or_gold_live_bit, is_silver_or_gold_live);
        user->player_data.client.flags.set(_is_online_enabled_bit, is_online_enabled);
        user->player_data.client.flags.set(_is_free_live_gold_account_bit, is_free_live_gold_account);
        user->player_data.client.flags.set(_is_user_created_content_allowed_bit, is_user_created_content_allowed);
        user->player_data.client.flags.set(_is_friend_created_content_allowed_bit, is_friend_created_content_allowed);
        generate_event(
            _event_message,
            "networking:logic:session: local user %d set player xuid=%0I64X, live=%d, online=%d, free=%d, user_content=%d, friend_content=%d",
            output_user_index,
            player_xuid,
            is_silver_or_gold_live,
            is_online_enabled,
            is_free_live_gold_account,
            is_user_created_content_allowed,
            is_friend_created_content_allowed);
    }
}

e_multiplayer_team network_session_interface_get_team_index(
    e_output_user_index output_user_index)
{
    e_multiplayer_team team_index = _multiplayer_team_none;
    assert_tag_debug_untracked_jul_11_2011(1238, VALID_INDEX(output_user_index, k_number_of_output_users));
    assert_tag_debug_untracked_jul_11_2011(1239, network_session_interface_local_user_exists(output_user_index));
    s_network_session_interface_user const * user = &session_interface_globals.users[output_user_index];
    c_network_session * session = NULL;
    if (user->desired_multiplayer_team != NONE)
    {
        team_index = user->desired_multiplayer_team;
    }
    else if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_membership const * session_membership = session->get_session_membership();
        long player_index = session_membership->get_local_peer()->user_player_indices[output_user_index];
        if (player_index != NONE)
        {
            s_player_configuration const * player_data = &session_membership->get_player(player_index)->configuration;
            team_index = player_data->host.team_index;
        }
    }
    return team_index;
}

void network_session_interface_set_desired_multiplayer_team(
    e_output_user_index output_user_index,
    e_multiplayer_team desired_multiplayer_team)
{
    assert_tag_debug_untracked_jul_11_2011(1268, VALID_INDEX(output_user_index, k_number_of_output_users));
    assert_tag_debug_untracked_jul_11_2011(1269, network_session_interface_local_user_exists(output_user_index));
    s_network_session_interface_user * user = &session_interface_globals.users[output_user_index];
    c_network_session * session = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        user->desired_multiplayer_team_session_index = session->session_index();
        user->desired_multiplayer_team = desired_multiplayer_team;
        user->player_update_number++;
    }
}

bool network_session_interface_get_local_user_properties(
    e_output_user_index output_user_index,
    e_controller_index * controller_index,
    s_player_configuration * player_data,
    s_player_voice_settings * player_voice_settings)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1290, VALID_INDEX(output_user_index, k_number_of_output_users));
    if (network_session_interface_local_user_exists(output_user_index))
    {
        if (controller_index != NULL)
        {
            *controller_index = session_interface_globals.users[output_user_index].controller_index;
        }
        if (player_data != NULL)
        {
            *player_data = session_interface_globals.users[output_user_index].player_data;
        }
        if (player_voice_settings != NULL)
        {
            *player_voice_settings = session_interface_globals.users[output_user_index].player_voice_settings;
        }
        success = true;
    }
    return success;
}

void network_session_interface_set_local_user_properties(
    e_output_user_index output_user_index,
    e_controller_index controller_index,
    s_player_configuration const * player_data,
    s_player_voice_settings const * player_voice_settings)
{
    assert_tag_debug_untracked_jul_11_2011(1309, VALID_INDEX(output_user_index, k_number_of_output_users));
    assert_tag_debug_untracked_jul_11_2011(1310, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(1311, player_data);
    assert_tag_debug_untracked_jul_11_2011(1312, player_voice_settings);
    assert_tag_debug_untracked_jul_11_2011(1314, ustrlen(player_data->client.desired_name)<=NUMBEROF(player_data->client.desired_name));
    assert_tag_debug_untracked_jul_11_2011(1316, player_appearance_valid(&player_data->client.appearance));
    assert_tag_debug_untracked_jul_11_2011(1318, network_session_interface_local_user_exists(output_user_index));
    if (memcmp(&session_interface_globals.users[output_user_index].player_data, player_data, sizeof(*player_data)) != 0
        || session_interface_globals.users[output_user_index].controller_index != controller_index
        || memcmp(&session_interface_globals.users[output_user_index].player_voice_settings, player_voice_settings, sizeof(*player_voice_settings)) != 0)
    {
        session_interface_globals.users[output_user_index].player_update_number++;
        session_interface_globals.users[output_user_index].controller_index = controller_index;
        session_interface_globals.users[output_user_index].player_data = *player_data;
        session_interface_globals.users[output_user_index].player_voice_settings = *player_voice_settings;
        player_configuration_client_validate(&player_data->client);
    }
}

void network_session_interface_set_local_user_override_hopper_directory(
    e_output_user_index output_user_index,
    char const * override_directory)
{
    generate_event(_event_message, "networking:logic:session: setting hopper override directory for user %d to %s", output_user_index, override_directory);
    if (output_user_index != k_output_user_none)
    {
        assert_tag_debug_untracked_jul_11_2011(1347, VALID_INDEX(output_user_index, k_number_of_output_users));
        assert_tag_debug_untracked_jul_11_2011(1348, override_directory);
        memset(session_interface_globals.users[output_user_index].override_hopper_directory, 0, sizeof(session_interface_globals.users[output_user_index].override_hopper_directory));
        strncpy(session_interface_globals.users[output_user_index].override_hopper_directory, override_directory, sizeof(session_interface_globals.users[output_user_index].override_hopper_directory));
    }
}

void network_session_interface_set_live_service_qos(
    s_transport_qos_result const * qos_result)
{
    s_network_quality const * network_quality = network_bandwidth_get_quality();
    assert_tag_debug_untracked_jul_11_2011(1360, qos_result);
    session_interface_globals.has_live_service_qos_result = true;
    memcpy(&session_interface_globals.live_service_qos_result, qos_result, sizeof(session_interface_globals.live_service_qos_result));
    session_interface_globals.estimated_bandwidth_bps = network_quality->m_estimated.m_estimated_upstream_bps;
    generate_event(
        _event_message,
        "networking:logic:session: service qos %d/%d %d/%d %.1f/%.1f nat %d est bw %.1f",
        qos_result->probes_sent,
        qos_result->probes_received,
        qos_result->ping_msec_minimum,
        qos_result->ping_msec_median,
        static_cast<float>(qos_result->m_downstream_bandwidth_bps) / 1024.0f,
        static_cast<float>(qos_result->m_upstream_bandwidth_bps) / 1024.0f,
        online_get_nat_type(),
        static_cast<float>(session_interface_globals.estimated_bandwidth_bps) / 1024.0f);
}

void network_session_interface_clear_peer_status_flags(void)
{
    c_network_session_peer_properties_status_flags old_flags = session_interface_globals.peer_status_flags;
    session_interface_globals.peer_status_flags.clear();
    if (old_flags != session_interface_globals.peer_status_flags)
    {
        generate_event(_event_message, "networking:logic:life_cycle: clearning peer status flags");
        network_session_force_update_all_session_local_peer_properties();
    }
}

void network_session_interface_set_peer_status_flag(
    e_network_session_peer_properties_status_flags flag,
    bool value)
{
    c_network_session_peer_properties_status_flags old_flags = session_interface_globals.peer_status_flags;
    session_interface_globals.peer_status_flags.set(flag, value);
    if (old_flags != session_interface_globals.peer_status_flags)
    {
        generate_event(_event_message, "networking:logic:life_cycle: setting peer status flag '%s' to %s", k_peer_status_flag_descriptions[flag], value ? "TRUE" : "FALSE");
        network_session_force_update_all_session_local_peer_properties();
    }
}

bool network_session_interface_test_peer_status_flag(
    e_network_session_peer_properties_status_flags flag)
{
    return session_interface_globals.peer_status_flags.test(flag);
}

void network_session_interface_set_ready_hopper_identifier(
    unsigned short hopper_identifier)
{
    session_interface_globals.ready_hopper_identifier = hopper_identifier;
}

void network_session_interface_notify_set_local_specific_film(
    s_saved_film_description const * saved_film_description)
{
    assert_tag_debug_untracked_jul_11_2011(1500, saved_film_description);
    session_interface_globals.local_specific_film = *saved_film_description;
    session_interface_globals.local_specific_film_time = network_time_get();
}

unsigned long network_time_get(void)
{
    unsigned long time;
    if (network_time_globals.clock_paused)
    {
        time = network_time_globals.time;
    }
    else
    {
        time = network_time_get_exact();
    }
    return time;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void network_session_interface_set_matchmaking_team_nonce(
    unsigned __int64 team_nonce)
{
    session_interface_globals.matchmaking_team_nonce = team_nonce;
}

void network_session_interface_clear_matchmaking_team_nonce(void)
{
    session_interface_globals.matchmaking_team_nonce = 0;
}

void network_session_interface_set_session_messaging(
    c_network_session * session,
    e_network_session_parameter_session_messaging_type messaging_type)
{
    c_network_session_parameters * session_parameters = session->get_session_parameters();
    generate_event(_event_message, "networking:session: session %s messaging moving to %d", network_life_cycle_get_session_description(session), messaging_type);
    session_parameters->m_parameters.session_messaging.set(messaging_type);
}

bool network_session_interface_is_selecting_new_host(void)
{
    bool is_selecting_new_host = false;
    c_network_session * session = NULL;
    if (network_session_interface_get_interactive_session(&session)
        && (session->current_local_state() == _network_session_state_host_handoff || session->current_local_state() == _network_session_state_election))
    {
        is_selecting_new_host = true;
    }
    return is_selecting_new_host;
}

bool network_session_interface_is_connecting_to_new_host(void)
{
    bool is_connecting_to_new_host = false;
    c_network_session * session = NULL;
    if (network_session_interface_get_interactive_session(&session) && session->current_local_state() == _network_session_state_host_reestablish)
    {
        is_connecting_to_new_host = true;
    }
    return is_connecting_to_new_host;
}

bool network_session_interface_get_live_connection_info(
    s_transport_qos_result * qos_result,
    e_online_nat_type * nat_type,
    long * estimated_bandwidth_bps)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1580, qos_result);
    assert_tag_debug_untracked_jul_11_2011(1581, nat_type);
    if (session_interface_globals.has_live_service_qos_result)
    {
        memcpy(qos_result, &session_interface_globals.live_service_qos_result, sizeof(*qos_result));
        *nat_type = online_get_nat_type();
        *estimated_bandwidth_bps = session_interface_globals.estimated_bandwidth_bps;
        success = true;
    }
    return success;
}

bool network_session_interface_wants_main_menu_to_load(void)
{
    bool wants_main_menu = false;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    if (life_cycle_state == _life_cycle_state_end_game_write_stats || life_cycle_state == _life_cycle_state_end_match_write_stats)
    {
        wants_main_menu = true;
    }
    return wants_main_menu;
}

wchar_t const * network_squad_session_get_session_name(void)
{
    c_network_session * session = NULL;
    wchar_t const * session_name = NULL;
    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_membership const * session_membership = session->get_session_membership();
        session_name = session_membership->get_peer(session_membership->leader_peer_index())->peer_session_name;
    }
    return session_name;
}

e_network_session_class network_squad_session_get_session_class(void)
{
    c_network_session * session = NULL;
    e_network_session_class session_class = _network_session_class_offline;
    if (network_session_interface_get_squad_session(&session))
    {
        session_class = session->session_class();
    }
    return session_class;
}

void network_session_interface_update_local_state(void)
{
    c_network_session * session = NULL;
    e_map_id map_id = k_map_id_none;
    e_network_session_map_status map_status = _network_session_map_status_none;
    unsigned __int64 current_game_instance = static_cast<unsigned __int64>(NONE);
    bool dlc_ready = levels_is_dlc_ready();
    bool dlc_ready_changed = dlc_ready != session_interface_globals.dlc_ready;
    bool dlc_became_ready = dlc_ready_changed && dlc_ready;
    float progress = 0.0f;
    network_session_interface_update_peer_status_flags();
    if (network_session_interface_get_interactive_session(&session))
    {
        bool map_progress_valid = false;
        short campaign_insertion_point_index = NONE;
        e_scenario_type scenario_type = k_scenario_type_none;
        c_static_string<128> scenario_path;
        if (user_interface_in_matchmaking_pre_game_lobby())
        {
            unsigned short hopper_identifier = user_interface_matchmaking_get_hopper();
            s_hopper_information hopper_information;
            if (hopper_identifier != static_cast<unsigned short>(NONE) && user_interface_matchmaking_get_hopper_information(hopper_identifier, &hopper_information))
            {
                bool load_shared_map = false;
                switch (hopper_information.game_type)
                {
                case _hopper_game_type_1:
                case _hopper_game_type_2:
                    load_shared_map = true;
                    break;
                }
                if (load_shared_map)
                {
                    scenario_type = _scenario_type_single_player_shared;
                    scenario_path.set("maps\\campaign.map");
                }
                else
                {
                    map_status = _network_session_map_status_loaded;
                    progress = 1.0f;
                }
            }
        }
        else
        {
            c_network_session_parameters const * session_parameters = session->get_session_parameters();
            if (session_parameters->m_parameters.map.get_allowed())
            {
                s_network_session_parameter_map const * map = NULL;
                bool load_main_menu = network_session_interface_wants_main_menu_to_load();
                s_network_session_parameter_map main_menu_map;
                if (load_main_menu)
                {
                    memset(&main_menu_map, 0, sizeof(main_menu_map));
                    main_menu_map.campaign_id = k_campaign_id_none;
                    main_menu_map.map_id = k_main_menu_map_id;
                    levels_get_path(main_menu_map.campaign_id, main_menu_map.map_id, main_menu_map.scenario_path, NUMBEROF(main_menu_map.scenario_path));
                    map = &main_menu_map;
                }
                else
                {
                    map = session_parameters->m_parameters.map.get();
                    if (session_parameters->m_parameters.campaign_insertion_point.get_allowed())
                    {
                        campaign_insertion_point_index = *session_parameters->m_parameters.campaign_insertion_point.get();
                    }
                }
                if (map != NULL && map->map_id != k_map_id_none && map->scenario_path[0] != 0)
                {
                    bool map_is_running = false;
                    map_id = map->map_id;
                    if (game_in_progress())
                    {
                        s_game_options const * options = game_options_get();
                        map_is_running = options->campaign_id == map->campaign_id;
                        map_is_running = map_is_running && options->map_id == map->map_id;
                        map_is_running = map_is_running && strncmp(map->scenario_path, options->scenario_path, NUMBEROF(options->scenario_path)) == 0;
                    }
                    if (map_is_running)
                    {
                        map_status = _network_session_map_status_loaded;
                        progress = 1.0f;
                    }
                    else
                    {
                        scenario_type = static_cast<e_scenario_type>(map->campaign_id == k_campaign_id_none);
                        scenario_path.set(map->scenario_path);
                    }
                }
            }
        }
        if (scenario_type != k_scenario_type_none && !scenario_path.is_empty())
        {
            e_map_load_status load_status = main_load_map_status_with_insertion_point(campaign_insertion_point_index, scenario_path.get_string());
            progress = network_session_interface_calculate_map_progress(scenario_type, campaign_insertion_point_index, scenario_path.get_string());
            switch (load_status)
            {
            case _map_load_status_none:
            case _map_load_status_waiting_for_load:
                map_status = _network_session_map_status_precaching;
                map_progress_valid = true;
                break;
            case _map_load_status_load_in_progress:
                if (scenario_type == _scenario_type_single_player_shared)
                {
                    map_status = _network_session_map_status_precached;
                }
                map_progress_valid = true;
                break;
            case _map_load_status_loaded:
                map_status = _network_session_map_status_precached;
                map_progress_valid = true;
                if (get_network_configuration().sub_17F0.m_u8_17F8 && data_mine_uploading_files())
                {
                    map_status = _network_session_map_status_precaching;
                    progress = 0.0f;
                }
                break;
            case _map_load_status_load_failed:
                map_status = _network_session_map_status_failed;
                if (session_interface_globals.current_map_status != map_status)
                {
                    generate_event(_event_error, "networking:logic:session: failed to load map '%s'", scenario_path.get_string());
                }
                break;
            }
            if ((map_status != _network_session_map_status_failed || dlc_became_ready) && load_status != _map_load_status_loaded && scenario_type != _scenario_type_single_player_shared)
            {
                if (dlc_became_ready)
                {
                    cache_files_reset_failed_dlc_maps();
                }
                main_load_map_with_insertion_point(campaign_insertion_point_index, scenario_path.get_string(), _map_load_type_1);
            }
        }
        if (!map_progress_valid)
        {
            network_session_interface_invalidate_map_progress();
        }
    }
    if (game_in_progress() && !game_is_ui_shell())
    {
        s_game_options const * options = game_options_get();
        current_game_instance = options->game_instance;
    }
    session_interface_globals.current_map_id = map_id;
    session_interface_globals.current_map_status = map_status;
    session_interface_globals.current_map_progress_percentage = static_cast<long>(progress * 100.0f);
    session_interface_globals.current_game_instance = current_game_instance;
    session_interface_globals.dlc_ready = dlc_ready;
    assert_tag_debug_untracked_jul_11_2011(1878, progress!=1.0f||(session_interface_globals.current_map_progress_percentage==100));
}

void cache_files_reset_failed_dlc_maps(void)
{
}

void network_session_interface_update_peer_status_flags(void)
{
    bool match_simulation_aborted = false;
    if (game_in_progress() && !game_is_ui_shell() && network_life_cycle_should_check_for_simulation_abort())
    {
        match_simulation_aborted = simulation_aborted();
    }
    if (network_join_is_join_to_squad_in_progress())
    {
        match_simulation_aborted = false;
    }
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_simulation_aborted_bit, match_simulation_aborted);
}

void network_session_interface_update_local_users(void)
{
    for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
    {
        s_network_session_interface_user const * user = &session_interface_globals.users[output_user_index];
        bool remove_user = false;
        if (user->user_state != _network_interface_user_state_none && user->user_state != _network_interface_user_state_valid)
        {
            switch (user->user_state)
            {
            case _network_interface_user_state_7:
            case _network_interface_user_state_8:
            case _network_interface_user_state_9:
                if (game_in_progress() && game_is_ui_shell())
                {
                    remove_user = true;
                }
                break;
            case _network_interface_user_state_6:
                if (game_in_progress() && game_is_ui_shell() && !network_life_cycle_in_matchmaking())
                {
                    remove_user = true;
                }
                break;
            }
            if (remove_user)
            {
                generate_event(
                    _event_message,
                    "networking:logic:session: local user #%d player identifier '%s' being removed because error state (%d) no longer applies",
                    output_user_index,
                    player_identifier_get_string(&user->identifier),
                    user->user_state);
                network_session_interface_remove_local_user(output_user_index);
            }
        }
    }
}

void network_session_interface_update_dlc_monitor(void)
{
    if (network_lsp_dlc_map_manifest_ready() && levels_is_dlc_ready())
    {
        e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
        if (life_cycle_state == _life_cycle_state_pre_game)
        {
            c_network_session * session = NULL;
            if (network_session_interface_get_squad_session(&session))
            {
                if (network_squad_session_get_start_mode() == _network_game_start_mode_matchmaking && session_interface_globals.ready_hopper_identifier != static_cast<unsigned short>(NONE))
                {
                    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_hopper_configuration(session_interface_globals.ready_hopper_identifier);
                    if (hopper_configuration != NULL)
                    {
                        unsigned __int64 required_map_mask = multiplayer_game_hopper_get_required_map_mask_from_game_set();
                        unsigned __int64 map_mask = multiplayer_game_hopper_get_map_mask_from_game_set();
                        unsigned __int64 available_map_mask = levels_get_available_map_mask();
                        bool missing_dlc = false;
                        for (long map_index = 0; map_index < 64; map_index++)
                        {
                            if ((required_map_mask & (1ui64 << map_index)) != 0 && (available_map_mask & (1ui64 << map_index)) == 0)
                            {
                                e_map_id map_id = network_configuration_get_map_id_from_map_index(map_index);
                                if (map_id != k_map_id_none && network_lsp_dlc_map_is_dlc(map_id))
                                {
                                    missing_dlc = true;
                                    break;
                                }
                            }
                            else if ((map_mask & (1ui64 << map_index)) != 0 && (available_map_mask & (1ui64 << map_index)) == 0)
                            {
                                e_map_id map_id = network_configuration_get_map_id_from_map_index(map_index);
                                if (map_id != k_map_id_none && network_lsp_dlc_map_is_dlc(map_id))
                                {
                                    missing_dlc = true;
                                    break;
                                }
                            }
                        }
                        if (missing_dlc)
                        {
                            if (session_interface_globals.dlc_monitor.hopper_identifier != session_interface_globals.ready_hopper_identifier)
                            {
                                user_interface_networking_handle_missing_required_dlc();
                            }
                            network_session_interface_set_game_start_warning(_session_game_start_warning_2);
                            session_interface_globals.dlc_monitor.hopper_identifier = session_interface_globals.ready_hopper_identifier;
                        }
                        else
                        {
                            network_session_interface_set_game_start_warning(_session_game_start_warning_none);
                            session_interface_globals.dlc_monitor.hopper_identifier = static_cast<unsigned short>(NONE);
                        }
                    }
                }
                else if (session_interface_globals.current_map_id != k_map_id_none)
                {
                    bool missing_dlc = false;
                    unsigned __int64 available_map_mask = levels_get_available_map_mask();
                    long map_index = levels_get_map_index(session_interface_globals.current_map_id);
                    if (network_lsp_dlc_map_is_dlc(session_interface_globals.current_map_id) && (available_map_mask & (1ui64 << map_index)) == 0)
                    {
                        missing_dlc = true;
                    }
                    if (missing_dlc)
                    {
                        if (session_interface_globals.dlc_monitor.map_id != session_interface_globals.current_map_id)
                        {
                            user_interface_networking_handle_missing_required_dlc();
                        }
                        network_session_interface_set_game_start_warning(_session_game_start_warning_1);
                        session_interface_globals.dlc_monitor.map_id = session_interface_globals.current_map_id;
                    }
                    else
                    {
                        network_session_interface_set_game_start_warning(_session_game_start_warning_none);
                        session_interface_globals.dlc_monitor.map_id = k_map_id_none;
                    }
                }
            }
        }
    }
}

void network_session_set_player_failure_reason(
    e_output_user_index output_user_index,
    e_network_join_refuse_reason refuse_reason)
{
    assert_tag_debug_untracked_jul_11_2011(2053, VALID_INDEX(output_user_index, k_number_of_output_users));
    s_network_session_interface_user * user = &session_interface_globals.users[output_user_index];
    switch (refuse_reason)
    {
    case _network_join_refuse_reason_20:
        user->user_state = _network_interface_user_state_3;
        break;
    case _network_join_refuse_reason_32:
        user->user_state = _network_interface_user_state_4;
        break;
    case _network_join_refuse_reason_7:
        user->user_state = _network_interface_user_state_10;
        break;
    case _network_join_refuse_reason_8:
        user->user_state = _network_interface_user_state_11;
        break;
    case _network_join_refuse_reason_18:
        user->user_state = _network_interface_user_state_6;
        break;
    case _network_join_refuse_reason_31:
        user->user_state = _network_interface_user_state_8;
        break;
    case _network_join_refuse_reason_35:
        user->user_state = _network_interface_user_state_9;
        break;
    case _network_join_refuse_reason_30:
        user->user_state = _network_interface_user_state_7;
        break;
    default:
        user->user_state = _network_interface_user_state_5;
        break;
    }
}

void network_session_interface_update_session(
    c_network_session * session)
{
    long session_index = session->session_index();
    assert_tag_debug_untracked_jul_11_2011(2160, session);
    if (session->established() && !session->leaving_session() && session->is_channel_to_host_connected())
    {
        c_network_session_membership const * membership = session->get_session_membership();
        c_network_session_parameters const * parameters = session->get_session_parameters();
        s_network_session_parameter_request_campaign_quit const * campaign_quit = NULL;
        network_session_interface_reset_session_state_if_necessary(session);
        if (parameters->m_parameters.request_campaign_quit.get_allowed())
        {
            campaign_quit = parameters->m_parameters.request_campaign_quit.get();
        }
        assert_tag_debug_untracked_jul_11_2011(2181, membership);
        network_session_update_local_peer_properties(session);
        network_session_update_session_parameter_transmission_periods(session);
        network_session_update_network_quality_session_parameter(session);
        if (session->is_leader())
        {
            network_session_update_local_specific_parameters(session);
        }
        if (session->get_session_parameters()->m_parameters.speculative_migration.set_allowed() && session->get_session_parameters()->m_parameters.speculative_migration.get_allowed())
        {
            s_network_session_parameter_speculative_migration speculative_migration = *reinterpret_cast<s_network_session_parameter_speculative_migration const *>(session->get_session_parameters()->m_parameters.speculative_migration.get());
            if (speculative_migration.m_field_00 == 0 && speculative_migration.m_required_quality_improvement != get_network_configuration().host_selection.m_f32_0048)
            {
                speculative_migration.m_required_quality_improvement = get_network_configuration().host_selection.m_f32_0048;
                session->get_session_parameters()->m_parameters.speculative_migration.set(&speculative_migration);
            }
        }
        {
            long added_player_count = 0;
            for (long pass_index = 0; pass_index < 2; pass_index++)
            {
                for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
                {
                    s_network_session_interface_user * user = &session_interface_globals.users[output_user_index];
                    bool is_guest = online_xuid_is_guest_account(user->player_data.client.player_xuid);
                    if ((pass_index == 0 && !is_guest) || (pass_index == 1 && is_guest))
                    {
                        bool must_remove = false;
                        bool must_add = false;
                        if (network_session_interface_local_user_exists(output_user_index)
                            && !membership->does_player_exist(&user->identifier, membership->local_peer_index(), output_user_index))
                        {
                            must_add = true;
                        }
                        if (membership->does_player_exist(NULL, membership->local_peer_index(), output_user_index)
                            && (user->user_state == _network_interface_user_state_none || must_add))
                        {
                            must_remove = true;
                        }
                        if (must_remove)
                        {
                            network_session_update_user_removal(session, output_user_index);
                        }
                        else if (network_session_interface_local_user_exists(output_user_index))
                        {
                            e_network_join_refuse_reason refuse_reason = _network_join_refuse_reason_none;
                            if (must_add)
                            {
                                if (!is_guest)
                                {
                                    added_player_count++;
                                }
                                if (is_guest && added_player_count > 0)
                                {
                                    refuse_reason = _network_join_refuse_reason_21;
                                }
                                else if ((game_in_progress() && !game_is_campaign_or_survival()) || campaign_quit == NULL || campaign_quit->reason == _network_session_request_campaign_quit_reason_none)
                                {
                                    refuse_reason = session->peer_request_player_add_status(output_user_index, &user->identifier);
                                    assert_tag_debug_untracked_jul_11_2011(2284, refuse_reason != _network_join_refuse_reason_none);
                                    if (refuse_reason == _network_join_refuse_reason_21)
                                    {
                                        session->peer_request_player_add(
                                            output_user_index,
                                            &user->identifier,
                                            session_interface_globals.users[output_user_index].player_update_number,
                                            user->controller_index,
                                            &user->player_data.client,
                                            &user->player_voice_settings);
                                    }
                                    else
                                    {
                                        network_session_set_player_failure_reason(output_user_index, refuse_reason);
                                        session->peer_complete_player_add(output_user_index, &user->identifier);
                                    }
                                }
                                else
                                {
                                    refuse_reason = _network_join_refuse_reason_21;
                                }
                            }
                            else
                            {
                                session->peer_complete_player_add(output_user_index, &user->identifier);
                            }
                            if (refuse_reason == _network_join_refuse_reason_none)
                            {
                                long player_index = membership->get_player_from_identifier(&user->identifier);
                                s_network_session_player const * player = membership->get_player(player_index);
                                if (user->desired_multiplayer_team != NONE)
                                {
                                    c_network_session_membership const * session_membership = session->get_session_membership();
                                    c_network_session_parameters const * session_parameters = session->get_session_parameters();
                                    bool reset_team = true;
                                    if (session_parameters->m_parameters.game_variant.get_allowed())
                                    {
                                        c_game_variant const * variant = session_parameters->m_parameters.game_variant.get();
                                        if (variant != NULL && game_engine_variant_has_teams(variant))
                                        {
                                            reset_team = false;
                                        }
                                    }
                                    if (!reset_team)
                                    {
                                        reset_team = true;
                                        long local_player_index = session_membership->get_local_peer()->user_player_indices[output_user_index];
                                        if (local_player_index != NONE)
                                        {
                                            s_player_configuration const * player_data = &session_membership->get_player(local_player_index)->configuration;
                                            if (player_data->host.team_index != user->desired_multiplayer_team)
                                            {
                                                reset_team = false;
                                            }
                                        }
                                    }
                                    if (reset_team)
                                    {
                                        user->desired_multiplayer_team = _multiplayer_team_none;
                                        user->player_update_number++;
                                    }
                                }
                                {
                                    bool must_update = false;
                                    s_network_session_interface_user * update_user = &session_interface_globals.users[output_user_index];
                                    if (player->controller_index == k_no_controller)
                                    {
                                        must_update = true;
                                    }
                                    else if (!update_user->session_data[session_index].player_properties_sent)
                                    {
                                        must_update = true;
                                    }
                                    else if (update_user->player_update_number != update_user->session_data[session_index].player_update_number)
                                    {
                                        must_update = true;
                                    }
                                    if (must_update)
                                    {
                                        network_session_update_user_properties(session, output_user_index);
                                    }
                                }
                            }
                        }
                        else
                        {
                            user->session_data[session->session_index()].user_remove_from_session_time = 0;
                        }
                    }
                }
            }
        }
        if (session->is_host())
        {
            network_session_check_properties(session, false);
        }
    }
}

bool c_network_session::is_channel_to_host_connected(void) const
{
    bool is_connected = false;
    if (is_host())
    {
        is_connected = true;
    }
    else
    {
        is_connected = m_channel_manager->channel_connected(channel_manager_owner(), m_session_membership.get_host_channel_index());
    }
    return is_connected;
}

void network_session_interface_reset_session_state_if_necessary(
    c_network_session const * session)
{
    long session_index = session->session_index();
    long connection_identifier = session->get_connection_identifier();
    long host_peer_index = session->get_session_membership()->host_peer_index();
    bool reset_session = false;
    s_transport_secure_identifier session_id;
    session->get_session_id(&session_id);
    s_transport_secure_address host_address = *session->get_session_membership()->get_peer_address(host_peer_index);
    if (!transport_secure_identifier_compare(&session_id, &session_interface_globals.peer_session_data[session_index].session_id))
    {
        generate_event(
            _event_message,
            "networking:logic:session: %s session identifier changed %s -> %s, resetting state",
            network_life_cycle_get_session_description(session),
            transport_secure_identifier_get_string(&session_interface_globals.peer_session_data[session_index].session_id),
            transport_secure_identifier_get_string(&session_id));
        reset_session = true;
    }
    else if (!transport_secure_address_compare(&host_address, &session_interface_globals.peer_session_data[session_index].host_address))
    {
        generate_event(_event_message, "networking:logic:session: %s session host address changed, resetting state", network_life_cycle_get_session_description(session));
        reset_session = true;
    }
    else if (connection_identifier != session_interface_globals.peer_session_data[session_index].connection_identifier)
    {
        generate_event(
            _event_message,
            "networking:logic:session: %s session connection identifier %d -> %d, resetting state",
            network_life_cycle_get_session_description(session),
            session_interface_globals.peer_session_data[session_index].connection_identifier,
            connection_identifier);
        reset_session = true;
    }
    if (reset_session)
    {
        network_session_interface_reset(session_index);
        session_interface_globals.peer_session_data[session_index].session_id = session_id;
        session_interface_globals.peer_session_data[session_index].host_address = host_address;
        session_interface_globals.peer_session_data[session_index].connection_identifier = connection_identifier;
    }
}

long c_network_session::get_connection_identifier(void) const
{
    return m_connection_identifier;
}

void network_session_interface_notify_game_variant_changed(
    c_network_session * session)
{
    assert_tag_debug_untracked_jul_11_2011(2418, session->is_host());
    network_session_check_properties(session, true);
}

void network_session_interface_set_game_start_warning(
    e_session_game_start_warning game_start_warning)
{
    if (session_interface_globals.game_start_warning != game_start_warning)
    {
        generate_event(
            _event_message,
            "networking:session:interface: game start warning moving from '%s' -> '%s'",
            network_game_start_warning_to_string(session_interface_globals.game_start_warning),
            network_game_start_warning_to_string(game_start_warning));
        session_interface_globals.game_start_warning = game_start_warning;
    }
}

void network_session_interface_set_game_start_error(
    e_session_game_start_error game_start_error)
{
    if (session_interface_globals.game_start_error != game_start_error)
    {
        generate_event(
            _event_message,
            "networking:session:interface: game start error moving from '%s' -> '%s'",
            network_game_start_error_to_string(session_interface_globals.game_start_error),
            network_game_start_error_to_string(game_start_error));
        session_interface_globals.game_start_error = game_start_error;
    }
}

void network_session_interface_clear_speculative_migration_history(void)
{
    for (long session_index = 0; session_index < k_network_maximum_sessions; session_index++)
    {
        c_network_session * session = session_interface_globals.session_manager->get_session(session_index);
        if (!session->disconnected())
        {
            session->reset_speculative_migration_state();
        }
    }
}

void c_network_session::reset_speculative_migration_state(void)
{
    m_speculative_migration_state_reset = true;
}

bool network_session_interface_get_social_preferences(
    s_network_social_preferences * out_preferences,
    bool ignore_party_voice)
{
    bool success = false;
    e_controller_index controller_index = controller_get_first_signed_in_controller_with_real_profile();
    s_network_social_preferences preferences;
    memset(&preferences, 0, sizeof(preferences));
    if (controller_index != k_no_controller)
    {
        c_controller_interface const * controller = controller_get(controller_index);
        c_player_profile_interface const * player_profile = controller->get_player_profile_interface();
        player_profile->get_social_preferences(&preferences);
        if (!ignore_party_voice && !get_network_configuration().sub_1AF4.m_u8_1B03)
        {
            bool in_party_voice = false;
            s_online_party online_party;
            if (online_party_get_membership(&online_party))
            {
                for (long player_index = 0; player_index < online_party.player_count; player_index++)
                {
                    s_online_party_user const * party_user = &online_party.players[player_index];
                    if (party_user->xuid == controller->get_player_xuid())
                    {
                        if (online_party_user_is_in_party_voice(party_user))
                        {
                            in_party_voice = true;
                        }
                        break;
                    }
                }
            }
            if (!voice_device_is_connected(controller_index) || in_party_voice)
            {
                preferences.axis_values[_network_social_axis_chattiness] = k_social_preference_without_voice_device;
            }
        }
        success = true;
    }
    *out_preferences = preferences;
    return success;
}

bool voice_device_is_connected(
    e_controller_index controller_index)
{
    return false;
}

void network_session_interface_set_social_preferences(
    s_network_social_preferences const * preferences)
{
    e_controller_index controller_index = controller_get_first_signed_in_controller_with_real_profile();
    s_network_social_preferences social_preferences;
    memset(&social_preferences, 0, sizeof(social_preferences));
    if (controller_index != k_no_controller)
    {
        c_controller_interface * controller = controller_get(controller_index);
        c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
        if (player_profile == NULL)
        {
            generate_event(_event_warning, "networking:session_interface: failed to get writable controller access for setting social prefs [controller %d]", controller_index);
        }
        else
        {
            player_profile->set_social_preferences(preferences, true);
        }
    }
}

bool network_session_interface_get_squad_session(
    c_network_session ** out_session)
{
    bool success = false;
    if (network_life_cycle_in_squad_session(out_session) && (*out_session)->established_or_electing())
    {
        success = true;
    }
    return success;
}

bool network_session_interface_get_posse_session(
    c_network_session ** out_session)
{
    bool success = false;
    if (network_life_cycle_in_posse_session(out_session) && (*out_session)->established_or_electing())
    {
        success = true;
    }
    return success;
}

bool network_session_interface_get_group_session(
    c_network_session ** out_session)
{
    bool success = false;
    if (network_life_cycle_in_group_session(out_session) && (*out_session)->established_or_electing())
    {
        success = true;
    }
    return success;
}

bool network_session_interface_get_interactive_session(
    c_network_session ** out_session)
{
    bool success = false;
    if (network_life_cycle_in_interactive_session(out_session) != k_life_cycle_session_type_none && (*out_session)->established_or_electing())
    {
        success = true;
    }
    return success;
}

bool network_session_interface_interactive_session_is_squad(void)
{
    return network_session_interface_interactive_session_get_type() == _life_cycle_session_type_squad;
}

bool network_session_interface_interactive_session_is_posse(void)
{
    return network_session_interface_interactive_session_get_type() == _life_cycle_session_type_posse;
}

bool network_session_interface_interactive_session_is_group(void)
{
    return network_session_interface_interactive_session_get_type() == _life_cycle_session_type_group;
}

e_life_cycle_session_type network_session_interface_interactive_session_get_type(void)
{
    c_network_session * session = NULL;
    e_life_cycle_session_type session_type = k_life_cycle_session_type_none;
    if (network_session_interface_get_interactive_session(&session))
    {
        session_type = network_life_cycle_in_interactive_session(&session);
        assert_tag_debug_untracked_jul_11_2011(2640, session_type != k_life_cycle_session_type_none);
    }
    return session_type;
}

c_flags<long, unsigned long, 16> network_session_interface_get_session_player_party_mask(
    c_network_session * session,
    long player_index,
    e_life_cycle_session_type session_type)
{
    c_flags<long, unsigned long, 16> player_mask;
    player_mask.clear();
    assert_tag_debug_untracked_jul_11_2011(2655, session);
    assert_tag_debug_untracked_jul_11_2011(2656, session_type != _life_cycle_session_type_group);
    c_network_session_membership const * session_membership = session->get_session_membership();
    if (session_membership->is_player_valid(player_index))
    {
        long player_peer_index = session_membership->get_player(player_index)->peer_index;
        c_flags<long, unsigned long, 16> party_mask;
        party_mask.clear();
        for (long peer_index = session_membership->get_first_peer(); peer_index != NONE; peer_index = session_membership->get_next_peer(peer_index))
        {
            c_flags<long, unsigned long, 16> peer_mask = session_membership->get_peer(peer_index)->party_host_peer_masks[session_type];
            if (peer_mask.test(player_peer_index))
            {
                party_mask = peer_mask;
                break;
            }
        }
        for (long party_peer_index = session_membership->get_first_peer(); party_peer_index != NONE; party_peer_index = session_membership->get_next_peer(party_peer_index))
        {
            if (party_mask.test(party_peer_index))
            {
                s_network_session_peer const * peer = session_membership->get_peer(party_peer_index);
                for (long user_index = 0; user_index < NUMBEROF(peer->user_player_indices); user_index++)
                {
                    if (peer->user_player_indices[user_index] != NONE)
                    {
                        player_mask.set(peer->user_player_indices[user_index], true);
                    }
                }
            }
        }
    }
    return player_mask;
}

c_flags<long, unsigned long, 16> network_session_interface_get_interactive_session_player_party_mask(
    long player_index,
    e_life_cycle_session_type session_type)
{
    c_flags<long, unsigned long, 16> player_mask;
    c_network_session * session = NULL;
    player_mask.clear();
    if (network_session_interface_get_interactive_session(&session))
    {
        player_mask = network_session_interface_get_session_player_party_mask(session, player_index, session_type);
    }
    return player_mask;
}

void network_session_force_update_all_session_local_peer_properties(void)
{
    c_network_session * session = NULL;
    for (long session_index = 0; session_index < k_network_maximum_sessions; session_index++)
    {
        session = session_interface_globals.session_manager->get_session(session_index);
        if (session->established() && !session->leaving_session())
        {
            network_session_interface_reset_session_state_if_necessary(session);
            network_session_update_local_peer_properties(session);
            network_session_update_session_parameter_transmission_periods(session);
            network_session_update_network_quality_session_parameter(session);
        }
    }
}

void network_session_update_local_peer_properties(
    c_network_session * session)
{
    long session_index = session->session_index();
    s_network_session_peer_properties peer_properties;
    s_network_session_peer const * peer = session->get_session_membership()->get_local_peer();
    s_network_session_interface_user_peer_session_data * user_peer_session_data = &session_interface_globals.peer_session_data[session_index];
    c_network_channel_manager * channel_manager;
    memset(&peer_properties, 0, sizeof(peer_properties));
    network_life_cycle_get_channel_manager(&channel_manager);
    assert_tag_debug_untracked_jul_11_2011(2803, channel_manager!=NULL);
    ustrnzcpy(peer_properties.peer_name, session_interface_globals.machine_name, NUMBEROF(peer_properties.peer_name));
    ustrnzcpy(peer_properties.peer_session_name, session_interface_globals.session_name, NUMBEROF(peer_properties.peer_session_name));
    {
        long state_token = 0;
        if (session->get_session_parameters()->m_parameters.life_cycle.get_allowed())
        {
            state_token = session->get_session_parameters()->m_parameters.life_cycle.get()->state_token;
        }
        peer_properties.state_token = state_token;
    }
    if (network_bandwidth_get_quality() != NULL)
    {
        peer_properties.estimated_quality = network_bandwidth_get_quality()->m_estimated;
        peer_properties.estimated_quality.sanitize_for_encode();
    }
    peer_properties.language = get_current_language();
    network_session_calculate_peer_connectivity(session, &peer_properties.connectivity);
    peer_properties.nat_type = online_get_nat_type();
    peer_properties.locality = *network_banhammer_get_machine_locality();
    network_session_interface_get_social_preferences(&peer_properties.social_preferences, false);
    peer_properties.has_hard_drive = shell_has_utility_drive();
    peer_properties.installed_to_hard_drive = shell_running_off_hdd();
    peer_properties.available_map_mask = levels_get_available_map_mask();
    peer_properties.available_dlc_map_pack_mask = network_lsp_dlc_get_available_map_pack_mask();
    peer_properties.ready_hopper_identifier = session_interface_globals.ready_hopper_identifier;
    peer_properties.game_start_warning = session_interface_globals.game_start_warning;
    peer_properties.game_start_error = session_interface_globals.game_start_error;
    peer_properties.peer_map_id = session_interface_globals.current_map_id;
    peer_properties.peer_map_status = session_interface_globals.current_map_status;
    peer_properties.peer_map_progress_percentage = session_interface_globals.current_map_progress_percentage;
    peer_properties.peer_game_instance = session_interface_globals.current_game_instance;
    if (user_peer_session_data->peer_properties_sent)
    {
        peer_properties.hard_drive_space = user_peer_session_data->peer_properties.hard_drive_space;
        peer_properties.hard_drive_free_space = user_peer_session_data->peer_properties.hard_drive_free_space;
    }
    else
    {
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            c_storage_device_accessor storage_device(controller_index);
            if (storage_device->get_device_type() == _storage_device_type_hard_drive)
            {
                peer_properties.hard_drive_space = static_cast<unsigned char>(static_cast<float>(storage_device->get_total_storage_bytes()) / (1024.0f * 1024.0f * 1024.0f));
                peer_properties.hard_drive_free_space = static_cast<unsigned char>(static_cast<float>(storage_device->get_total_free_bytes()) / (1024.0f * 1024.0f * 1024.0f));
            }
        }
    }
    game_get_determinism_versions(&peer_properties.determinism_version, &peer_properties.determinism_compatible_version);
    {
        c_network_session * squad_session = NULL;
        if (network_life_cycle_in_squad_session(&squad_session) && squad_session->established_or_electing())
        {
            peer_properties.party_host_peer_masks[_life_cycle_session_type_squad] = network_session_build_host_party_masks(squad_session, session);
        }
        else
        {
            peer_properties.party_host_peer_masks[_life_cycle_session_type_squad].clear();
        }
    }
    {
        c_network_session * posse_session = NULL;
        if (network_life_cycle_in_posse_session(&posse_session) && posse_session->established_or_electing())
        {
            peer_properties.party_host_peer_masks[_life_cycle_session_type_posse] = network_session_build_host_party_masks(posse_session, session);
        }
        else
        {
            peer_properties.party_host_peer_masks[_life_cycle_session_type_posse].clear();
        }
    }
    peer_properties.matchmaking_team_nonce = session_interface_globals.matchmaking_team_nonce;
    peer_properties.flags = session_interface_globals.peer_status_flags;
    if (game_in_progress())
    {
        s_online_party local_party;
        s_online_party non_local_party;
        if (network_party_get_membership_local(&local_party) && network_party_get_membership_non_local(&non_local_party))
        {
            s_online_party online_party;
            assert_tag_debug_untracked_jul_11_2011(2935, network_party_get_membership(&online_party));
            assert_tag_debug_untracked_jul_11_2011(2936, online_party.player_count==(local_party.player_count+non_local_party.player_count));
            peer_properties.online_party_player_count = static_cast<char>(local_party.player_count + non_local_party.player_count);
            for (long local_user_index = 0; local_user_index < local_party.player_count; local_user_index++)
            {
                long local_player_index = players_find_by_player_xuid(&local_party.players[local_user_index].xuid);
                if (local_player_index != NONE && online_party_user_is_in_party_voice(&local_party.players[local_user_index]))
                {
                    for (long non_local_user_index = 0; non_local_user_index < non_local_party.player_count; non_local_user_index++)
                    {
                        long non_local_player_index = players_find_by_player_xuid(&non_local_party.players[non_local_user_index].xuid);
                        if (non_local_player_index != NONE
                            && online_party_user_is_in_party_voice(&non_local_party.players[non_local_user_index])
                            && game_player_is_enemy(local_player_index, non_local_player_index))
                        {
                            peer_properties.online_party_players_on_enemy_team = true;
                        }
                    }
                }
            }
        }
    }
    if (user_peer_session_data->peer_properties_sent)
    {
        peer_properties.squad_session_friend_count = user_peer_session_data->peer_properties.squad_session_friend_count;
    }
    else
    {
        c_network_session * friend_session = NULL;
        peer_properties.squad_session_friend_count = 0;
        if (network_life_cycle_in_squad_session(&friend_session) && friend_session->established_or_electing())
        {
            c_network_session_membership const * membership = friend_session->get_session_membership();
            for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
            {
                c_controller_interface const * controller = controller_get(controller_index);
                if (controller->is_signed_in_to_live() && !controller->is_guest())
                {
                    for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
                    {
                        s_network_session_player const * player = membership->get_player(player_index);
                        if (player->peer_index != membership->local_peer_index() && online_user_is_friend(controller_index, player->configuration.client.player_xuid))
                        {
                            peer_properties.squad_session_friend_count++;
                        }
                    }
                }
            }
        }
    }
    peer_properties.squad_session_friend_count = PIN(peer_properties.squad_session_friend_count, 0, 15);
    {
        s_network_message_membership_update_peer_properties properties_update;
        memset(&properties_update, 0, sizeof(properties_update));
        c_network_session_membership::build_peer_properties_update(
            &peer_properties,
            user_peer_session_data->peer_properties_sent ? &user_peer_session_data->peer_properties : NULL,
            &properties_update);
        unsigned char buffer[10240];
        c_bitstream bitstream(buffer, sizeof(buffer));
        bitstream.begin_writing(1);
        peer_properties_update_encode(&bitstream, &properties_update);
        bitstream.finish_writing(NULL);
        assert_tag_debug_untracked_jul_11_2011(3042, !bitstream.error_occurred());
        bitstream.begin_consistency_check();
        peer_properties_update_decode(&bitstream, &properties_update);
        bitstream.finish_consistency_check();
        assert_tag_debug_untracked_jul_11_2011(3047, !bitstream.error_occurred());
        c_network_session_membership::apply_peer_properties_update(&peer_properties, &properties_update);
    }
    s_transport_secure_address secure_address;
    if (!transport_secure_address_get(&secure_address))
    {
        transport_secure_address_build_from_identifier(transport_unique_identifier_get(), &secure_address);
    }
    {
        bool must_update = false;
        long local_peer_index = session->get_session_membership()->local_peer_index();
        if (session->get_session_membership()->is_peer_joined(local_peer_index))
        {
            if (!user_peer_session_data->peer_properties_sent)
            {
                must_update = true;
            }
            else if (memcmp(&secure_address, &user_peer_session_data->secure_address, sizeof(secure_address)) != 0)
            {
                must_update = true;
            }
            else if (memcmp(&peer_properties, &user_peer_session_data->peer_properties, sizeof(peer_properties)) != 0)
            {
                long update_interval_msec = 0;
                e_session_property_priority_state priority_state = network_session_interface_get_session_property_priority_state(session);
                switch (priority_state)
                {
                case _session_property_priority_interactive_pregame:
                case _session_property_priority_background_pregame:
                    update_interval_msec = get_network_configuration().sub_0578.m_u32_059C;
                    break;
                case _session_property_priority_interactive_in_game:
                    update_interval_msec = get_network_configuration().sub_0578.m_u32_05A0;
                    break;
                case _session_property_priority_background_in_game:
                    update_interval_msec = get_network_configuration().sub_0578.m_u32_05A4;
                    break;
                default:
                    halt_tag_debug_untracked_jul_11_2011(3107, "unreachable");
                    break;
                }
                if (network_time_since(user_peer_session_data->peer_properties_update_time) > update_interval_msec)
                {
                    must_update = true;
                }
            }
        }
        if (must_update)
        {
            s_network_message_membership_update_peer_properties peer_properties_update;
            unsigned long baseline_checksum = 0;
            memset(&peer_properties_update, 0, sizeof(peer_properties_update));
            c_network_session_membership::build_peer_properties_update(
                &peer_properties,
                user_peer_session_data->peer_properties_sent ? &user_peer_session_data->peer_properties : NULL,
                &peer_properties_update);
            if (user_peer_session_data->peer_properties_sent)
            {
                s_network_session_peer_properties baseline_properties;
                memcpy(&baseline_properties, &user_peer_session_data->peer_properties, sizeof(baseline_properties));
                baseline_properties.clear_for_checksum();
                baseline_checksum = fast_checksum(fast_checksum_new(), &baseline_properties);
            }
            generate_event(
                _event_message,
                "networking:logic:session: %s requesting peer-properties update [chk %d] (machine:%ls session-name:%ls) name_updated?%s map_id?%s map?%s game%s map_mask%s dlc_pack_mask%s social_pref%s conn_flags%s locality%s prop_ver%s nonces%s team_nonce%s flags%s state_token%s online_party%s",
                network_life_cycle_get_session_description(session),
                baseline_checksum,
                session_interface_globals.machine_name,
                session_interface_globals.session_name,
                peer_properties_update.peer_name_updated ? "Y" : "N",
                peer_properties_update.peer_map_id_updated ? "Y" : "N",
                peer_properties_update.peer_map_updated ? "Y" : "N",
                peer_properties_update.peer_game_instance_updated ? "Y" : "N",
                peer_properties_update.available_map_mask_updated ? "Y" : "N",
                peer_properties_update.available_dlc_map_pack_mask_updated ? "Y" : "N",
                peer_properties_update.social_preferences_updated ? "Y" : "N",
                peer_properties_update.connection_update_flags.to_string().get_string(),
                peer_properties_update.versions_updated ? "Y" : "N",
                peer_properties_update.locality_updated ? "Y" : "N",
                peer_properties_update.party_host_peer_masks_updated ? "Y" : "N",
                peer_properties_update.matchmaking_team_nonce_updated ? "Y" : "N",
                peer_properties_update.flags_updated ? "Y" : "N",
                peer_properties_update.state_token_updated ? "Y" : "N",
                peer_properties_update.online_party_updated ? "Y" : "N");
            if (session->peer_request_properties_update(&secure_address, &peer_properties_update, user_peer_session_data->peer_properties_sent, baseline_checksum))
            {
                user_peer_session_data->secure_address = secure_address;
                user_peer_session_data->peer_properties = peer_properties;
                user_peer_session_data->peer_properties_update_time = network_time_get();
                user_peer_session_data->peer_properties_sent = true;
            }
            else
            {
                generate_event(_event_error, "networking:logic:session: unable to send peer-properties update");
            }
        }
    }
}

long network_time_since(
    unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(
    unsigned long start_time,
    unsigned long end_time)
{
    return end_time - start_time;
}

void s_network_session_peer_properties::clear_for_checksum(void)
{
    party_host_peer_masks.set_memory(0);
}

bool c_network_session_membership::is_peer_joined(long peer_index) const
{
    return get_peer(peer_index)->connection_state >= _network_session_peer_state_established;
}

void network_session_calculate_peer_connectivity(
    c_network_session const * session,
    s_network_session_peer_connectivity * connectivity)
{
    c_network_channel_manager * channel_manager = NULL;
    c_network_session_membership const * membership;
    c_flags<long, unsigned long, 16> old_probed_mask;
    assert_tag_debug_untracked_jul_11_2011(735, connectivity);
    network_life_cycle_get_channel_manager(&channel_manager);
    assert_tag_debug_untracked_jul_11_2011(739, channel_manager!=NULL);
    assert_tag_debug_untracked_jul_11_2011(743, session->established());
    membership = session->get_session_membership();
    assert_tag_debug_untracked_jul_11_2011(745, membership!=NULL);
    old_probed_mask = membership->get_local_peer()->connectivity.peer_probed_mask;
    memset(connectivity, 0, sizeof(*connectivity));
    for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
    {
        bool has_connectivity = false;
        bool was_probed = false;
        if (peer_index == membership->local_peer_index())
        {
            has_connectivity = true;
            was_probed = true;
        }
        else
        {
            long channel_index = session->get_peer_channel_index(peer_index);
            if (channel_index != NONE)
            {
                if (channel_manager->channel_ever_connected(session->channel_manager_owner(), channel_index)
                    || channel_manager->channel_dead(session->channel_manager_owner(), channel_index))
                {
                    was_probed = true;
                    if (!session->is_host() && channel_manager->channel_connected(session->channel_manager_owner(), channel_index))
                    {
                        has_connectivity = true;
                    }
                    else if (session->is_host() && !channel_manager->channel_dead(session->channel_manager_owner(), channel_index))
                    {
                        has_connectivity = true;
                    }
                }
            }
        }
        if (has_connectivity)
        {
            connectivity->peer_connectivity_mask.set(peer_index, true);
        }
        if (was_probed || old_probed_mask.test(peer_index))
        {
            connectivity->peer_probed_mask.set(peer_index, true);
        }
    }
}

e_session_property_priority_state network_session_interface_get_session_property_priority_state(
    c_network_session * session)
{
    c_network_session * interactive_session = NULL;
    e_session_property_priority_state priority_state = _session_property_priority_interactive_pregame;
    network_session_interface_get_interactive_session(&interactive_session);
    if (game_in_progress() && !game_is_ui_shell())
    {
        if (interactive_session != NULL && session == interactive_session)
        {
            priority_state = _session_property_priority_interactive_in_game;
        }
        else
        {
            priority_state = _session_property_priority_background_in_game;
        }
    }
    else if (interactive_session != NULL && session == interactive_session)
    {
        priority_state = _session_property_priority_interactive_pregame;
    }
    else
    {
        priority_state = _session_property_priority_background_pregame;
    }
    return priority_state;
}

c_flags<long, unsigned long, 16> network_session_build_host_party_masks(
    c_network_session const * session,
    c_network_session const * target_session)
{
    c_flags<long, unsigned long, 16> host_party_mask;
    host_party_mask.clear();
    if (session->established_or_electing() && session->is_host())
    {
        c_network_session_membership const * membership = session->get_session_membership();
        c_network_session_membership const * target_membership = target_session->get_session_membership();
        for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
        {
            s_network_session_peer const * peer = membership->get_peer(peer_index);
            long target_peer_index = target_membership->get_peer_from_secure_address(&peer->secure_address);
            if (target_peer_index != NONE)
            {
                assert_tag_debug_untracked_jul_11_2011(2775, !host_party_mask.test(target_peer_index));
                host_party_mask.set(target_peer_index, true);
            }
        }
        if (!host_party_mask.is_clear())
        {
            assert_tag_debug_untracked_jul_11_2011(2783, host_party_mask.test(target_membership->local_peer_index()));
        }
    }
    return host_party_mask;
}

void network_session_update_session_parameter_transmission_periods(
    c_network_session * session)
{
    e_session_property_priority_state priority_state = network_session_interface_get_session_property_priority_state(session);
    switch (priority_state)
    {
    case _session_property_priority_interactive_pregame:
    case _session_property_priority_background_pregame:
        session->get_session_parameters()->set_transmission_periods(_network_session_parameter_52, 30.0f, 1.0f);
        break;
    case _session_property_priority_interactive_in_game:
        session->get_session_parameters()->set_transmission_periods(_network_session_parameter_52, 30.0f, 1.0f);
        break;
    case _session_property_priority_background_in_game:
        session->get_session_parameters()->set_transmission_periods(_network_session_parameter_52, 60.0f, 10.0f);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(3219, "unreachable");
        break;
    }
}

void network_session_update_network_quality_session_parameter(
    c_network_session * session)
{
    s_network_quality const * network_quality = network_bandwidth_get_quality();
    if (network_quality != NULL)
    {
        c_network_session_parameters * session_parameters = session->get_session_parameters();
        long host_peer_index = session->get_session_membership()->host_peer_index();
        long local_peer_index = session->get_session_membership()->local_peer_index();
        if (local_peer_index == host_peer_index && !session_parameters->m_parameters.live_quality.get_allowed())
        {
            s_network_quality_live_for_all_peers live_quality;
            live_quality.clear();
            session_parameters->m_parameters.live_quality.set(&live_quality);
        }
        session_parameter_network_quality_request_change(&session_parameters->m_parameters.live_quality, &network_quality->m_live, session->get_session_membership()->local_peer_index());
    }
}

void network_session_update_local_specific_parameters(
    c_network_session * session)
{
    c_network_session_parameters * session_parameters = session->get_session_parameters();
    assert_tag_debug_untracked_jul_11_2011(3262, session->is_leader());
    if (session_parameters->m_parameters.saved_film_description.get_allowed())
    {
        s_saved_film_description const * description = session_parameters->m_parameters.saved_film_description.get();
        bool description_is_valid = false;
        if (description->category == 0 || description->category == 6)
        {
            description_is_valid = true;
        }
        else if (session_interface_globals.local_specific_film_time != NONE)
        {
            long elapsed_time = network_time_since(session_interface_globals.local_specific_film_time);
            if (memcmp(description, &session_interface_globals.local_specific_film, sizeof(*description)) == 0)
            {
                description_is_valid = true;
            }
            else if (elapsed_time < get_network_configuration().sub_0578.m_u32_0584)
            {
                description_is_valid = true;
            }
        }
        if (!description_is_valid)
        {
            s_saved_film_description blank_description;
            if (network_squad_session_set_film(&blank_description))
            {
                generate_event(_event_message, "networking:logic:session: cleared invalid saved film description");
            }
            else
            {
                generate_event(_event_warning, "networking:logic:session: saved film description is invalid and could not be reset");
            }
            session_interface_globals.local_specific_film_time = network_time_get();
        }
    }
    {
        char const * override_hopper_directory = NULL;
        s_network_session_parameter_leader_properties const * current_leader_properties = NULL;
        s_network_session_parameter_leader_properties leader_properties;
        memset(&leader_properties, 0, sizeof(leader_properties));
        for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
        {
            if (network_session_interface_local_user_exists(output_user_index))
            {
                s_network_session_interface_user const * user = &session_interface_globals.users[output_user_index];
                if (user->override_hopper_directory[0] != 0 && (override_hopper_directory == NULL || strcmp(user->override_hopper_directory, override_hopper_directory) < 0))
                {
                    override_hopper_directory = user->override_hopper_directory;
                }
            }
        }
        if (override_hopper_directory != NULL)
        {
            strncpy(leader_properties.override_hopper_directory, override_hopper_directory, NUMBEROF(leader_properties.override_hopper_directory));
        }
        if (session_parameters->m_parameters.leader_properties.get_allowed())
        {
            current_leader_properties = session_parameters->m_parameters.leader_properties.get();
        }
        if (current_leader_properties == NULL || strcmp(leader_properties.override_hopper_directory, current_leader_properties->override_hopper_directory) != 0)
        {
            session_parameters->m_parameters.leader_properties.request_change(&leader_properties);
        }
    }
}

void network_session_update_user_removal(
    c_network_session * session,
    e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(3368, VALID_INDEX(output_user_index, k_number_of_output_users));
    s_network_session_interface_user * user = &session_interface_globals.users[output_user_index];
    assert_tag_debug_untracked_jul_11_2011(3372, session);
    assert_tag_debug_untracked_jul_11_2011(3373, VALID_INDEX(output_user_index, k_number_of_output_users));
    long session_index = session->session_index();
    if (network_time_since(user->session_data[session_index].user_remove_from_session_time) >= get_network_configuration().sub_0578.m_u32_057C)
    {
        if (session->peer_request_player_remove(output_user_index))
        {
            user->session_data[session_index].user_remove_from_session_time = network_time_get();
        }
        else
        {
            generate_event(_event_error, "networking:logic:session: user removal request failed");
        }
    }
}

void network_session_update_user_properties(
    c_network_session * session,
    e_output_user_index output_user_index)
{
    s_network_session_interface_user * user = &session_interface_globals.users[output_user_index];
    long session_index = session->session_index();
    s_network_session_interface_user_session_data * user_session_data = &user->session_data[session_index];
    s_player_configuration_from_client session_player_configuration = user->player_data.client;
    c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> update_flags;
    unsigned long baseline_checksum = 0;
    update_flags.clear();
    player_configuration_client_validate(&session_player_configuration);
    if (user->desired_multiplayer_team != _multiplayer_team_none && session_index == user->desired_multiplayer_team_session_index)
    {
        session_player_configuration.user_selected_team_index = user->desired_multiplayer_team;
    }
    if (user->session_data[session_index].player_properties_sent)
    {
        update_flags = player_configuration_client_build_update_flags(&session_player_configuration, &user_session_data->player_data_from_client);
        if (update_flags.is_clear() && memcmp(&user_session_data->player_data_from_client, &session_player_configuration, sizeof(session_player_configuration)) != 0)
        {
            static unsigned long last_stale_data_warning_time = 0;
            if (system_milliseconds() > last_stale_data_warning_time + 1000)
            {
                generate_event(_event_error, "networking:session:player_properties: Update flags are clear, but configuration is different.  Will cause stale data.");
                last_stale_data_warning_time = system_milliseconds();
            }
        }
    }
    else
    {
        update_flags.set_all();
    }
    if (user_session_data->player_properties_sent)
    {
        baseline_checksum = fast_checksum(fast_checksum_new(), &user_session_data->player_data_from_client);
    }
    {
        bool must_update = false;
        if (!user_session_data->player_properties_sent)
        {
            must_update = true;
        }
        else
        {
            bool properties_changed = !update_flags.is_clear() || memcmp(&user_session_data->player_voice_settings, &user->player_voice_settings, sizeof(user_session_data->player_voice_settings)) != 0;
            if (properties_changed)
            {
                long update_interval_msec = 0;
                e_session_property_priority_state priority_state = network_session_interface_get_session_property_priority_state(session);
                switch (priority_state)
                {
                case _session_property_priority_interactive_pregame:
                case _session_property_priority_background_pregame:
                    update_interval_msec = get_network_configuration().sub_0578.m_u32_0590;
                    break;
                case _session_property_priority_interactive_in_game:
                    update_interval_msec = get_network_configuration().sub_0578.m_u32_0594;
                    break;
                case _session_property_priority_background_in_game:
                    update_interval_msec = get_network_configuration().sub_0578.m_u32_0598;
                    break;
                default:
                    halt_tag_debug_untracked_jul_11_2011(3497, "unreachable");
                    break;
                }
                must_update = network_time_since(user_session_data->player_properties_update_time) >= update_interval_msec;
            }
        }
        if (must_update)
        {
            if (session->peer_request_player_desired_properties_update(
                output_user_index,
                session_interface_globals.users[output_user_index].player_update_number,
                user->controller_index,
                update_flags,
                &session_player_configuration,
                user_session_data->player_properties_sent,
                baseline_checksum,
                &user->player_voice_settings))
            {
                user_session_data->player_properties_sent = true;
                user_session_data->player_data_from_client = session_player_configuration;
                user_session_data->player_voice_settings = user->player_voice_settings;
                user_session_data->player_update_number = user->player_update_number;
                user_session_data->player_properties_update_time = network_time_get();
            }
            else
            {
                generate_event(_event_error, "networking:logic:session: failed to send player properties request");
            }
        }
    }
}

void network_session_check_properties(
    c_network_session * session,
    bool force_update)
{
    assert_tag_debug_untracked_jul_11_2011(3539, session);
    assert_tag_debug_untracked_jul_11_2011(3540, session->is_host());
    bool check = true;
    if (session->membership_is_locked())
    {
        check = false;
    }
    if (check)
    {
        c_network_session_parameters * session_parameters = session->get_session_parameters();
        long session_index = session->session_index();
        bool is_team_game = false;
        long team_count = k_multiplayer_team_count;
        bool needs_team_update = false;
        c_game_variant const * variant = NULL;
        if (game_in_progress() && !game_is_ui_shell())
        {
            variant = &game_options_get()->game_variant;
        }
        else if (session_parameters->m_parameters.game_variant.get_allowed())
        {
            variant = session_parameters->m_parameters.game_variant.get();
        }
        if (session_interface_globals.peer_session_data[session_index].membership_update_number != session->get_session_membership_update_number() || force_update)
        {
            c_network_session_membership * membership = session->get_session_membership_for_update();
            wchar_t const * player_names[k_network_maximum_players_per_session] = { NULL };
            s_network_session_player * players = membership->get_players();
            bool names_changed = false;
            assert_tag_debug_untracked_jul_11_2011(3584, membership!=NULL);
            needs_team_update = true;
            for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
            {
                if (players[player_index].configuration.client.desired_name[0] == 0)
                {
                    memset(players[player_index].configuration.host.name, 0, sizeof(players[player_index].configuration.host.name));
                }
                else if (players[player_index].configuration.host.name[0] != 0)
                {
                    player_names[player_index] = players[player_index].configuration.host.name;
                }
            }
            for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
            {
                if (players[player_index].configuration.host.name[0] != 0
                    && ustrcmp(players[player_index].configuration.client.desired_name, players[player_index].configuration.host.name) != 0)
                {
                    bool is_unique = true;
                    if (!online_xuid_is_guest_account(players[player_index].configuration.client.player_xuid))
                    {
                        for (long probing_player_index = membership->get_first_player(); probing_player_index != NONE; probing_player_index = membership->get_next_player(probing_player_index))
                        {
                            if (player_names[probing_player_index] != NULL && ustrcmp(players[player_index].configuration.client.desired_name, player_names[probing_player_index]) == 0)
                            {
                                is_unique = false;
                                break;
                            }
                        }
                    }
                    if (is_unique)
                    {
                        memset(players[player_index].configuration.host.name, 0, sizeof(players[player_index].configuration.host.name));
                        ustrncpy(players[player_index].configuration.host.name, players[player_index].configuration.client.desired_name, NUMBEROF(players[player_index].configuration.host.name));
                        names_changed = true;
                    }
                    else if (!network_is_random_player_name(players[player_index].configuration.host.name))
                    {
                        network_get_unique_player_name(players[player_index].configuration.host.name, NUMBEROF(players[player_index].configuration.host.name), NUMBEROF(player_names), player_names);
                        names_changed = true;
                    }
                    player_names[player_index] = players[player_index].configuration.host.name;
                }
            }
            for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
            {
                if (players[player_index].configuration.client.desired_name[0] != 0 && players[player_index].configuration.host.name[0] == 0)
                {
                    bool is_unique = true;
                    if (!online_xuid_is_guest_account(players[player_index].configuration.client.player_xuid))
                    {
                        for (long probing_player_index = membership->get_first_player(); probing_player_index != NONE; probing_player_index = membership->get_next_player(probing_player_index))
                        {
                            if (player_names[probing_player_index] != NULL && ustrcmp(players[player_index].configuration.client.desired_name, player_names[probing_player_index]) == 0)
                            {
                                is_unique = false;
                                break;
                            }
                        }
                    }
                    if (is_unique)
                    {
                        memset(players[player_index].configuration.host.name, 0, sizeof(players[player_index].configuration.host.name));
                        ustrncpy(players[player_index].configuration.host.name, players[player_index].configuration.client.desired_name, NUMBEROF(players[player_index].configuration.host.name));
                        names_changed = true;
                    }
                    else
                    {
                        network_get_unique_player_name(players[player_index].configuration.host.name, NUMBEROF(players[player_index].configuration.host.name), NUMBEROF(player_names), player_names);
                        names_changed = true;
                    }
                    player_names[player_index] = players[player_index].configuration.host.name;
                }
            }
            if (names_changed)
            {
                membership->player_data_updated();
            }
            session_interface_globals.peer_session_data[session_index].membership_update_number = session->get_session_membership_update_number();
        }
        if (session->session_type() == _network_session_type_squad)
        {
            bool assign_new_players_to_first_team = false;
            if (variant != NULL)
            {
                is_team_game = game_engine_variant_has_teams(variant);
                if (session_parameters->m_parameters.map.get_allowed())
                {
                    s_network_session_parameter_map const * map = session_parameters->m_parameters.map.get();
                    assert_tag_debug_untracked_jul_11_2011(3761, map);
                    team_count = game_engine_variant_get_maximum_team_count(variant, map->map_id);
                }
                if (variant->get_game_engine_index() == _game_engine_type_survival)
                {
                    assign_new_players_to_first_team = true;
                }
            }
            if (team_count != 0 || !is_team_game)
            {
                if (needs_team_update
                    || session_interface_globals.peer_session_data[session_index].variant_has_teams != is_team_game
                    || session_interface_globals.peer_session_data[session_index].variant_maximum_team_count != team_count)
                {
                    network_session_update_team_indices(session, is_team_game, team_count, assign_new_players_to_first_team);
                    session_interface_globals.peer_session_data[session_index].variant_has_teams = is_team_game;
                    session_interface_globals.peer_session_data[session_index].variant_maximum_team_count = team_count;
                }
            }
        }
    }
}

s_network_session_player * c_network_session_membership::get_players(void)
{
    return m_players;
}

void network_session_update_team_indices(
    c_network_session * session,
    bool variant_has_teams,
    long maximum_team_count,
    bool assign_new_players_to_first_team)
{
    c_network_session_membership * membership = session->get_session_membership_for_update();
    s_network_session_player * players = membership->get_players();
    bool team_indices_updated = false;
    if (!variant_has_teams)
    {
        for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
        {
            e_multiplayer_team new_team_index = static_cast<e_multiplayer_team>(player_index);
            if (new_team_index != players[player_index].configuration.host.team_index)
            {
                team_indices_updated = true;
                players[player_index].configuration.host.team_index = new_team_index;
            }
        }
    }
    else
    {
        long players_per_team[k_multiplayer_team_count] = { 0 };
        bool force_team[k_multiplayer_team_count] = { false };
        long represented_team_count = 0;
        for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
        {
            e_multiplayer_team user_selected_team_index = players[player_index].configuration.client.user_selected_team_index;
            e_multiplayer_team current_team_index = players[player_index].configuration.host.assigned_team_index;
            if (current_team_index == _multiplayer_team_none)
            {
                if (assign_new_players_to_first_team)
                {
                    players[player_index].configuration.host.assigned_team_index = _multiplayer_team_first;
                    if (players_per_team[_multiplayer_team_first] == 0)
                    {
                        represented_team_count++;
                    }
                    players_per_team[_multiplayer_team_first]++;
                }
                team_indices_updated = true;
            }
            else if (user_selected_team_index != _multiplayer_team_none && user_selected_team_index >= _multiplayer_team_first && user_selected_team_index < maximum_team_count && user_selected_team_index != current_team_index)
            {
                players[player_index].configuration.host.assigned_team_index = user_selected_team_index;
                if (players_per_team[user_selected_team_index] == 0)
                {
                    represented_team_count++;
                }
                players_per_team[user_selected_team_index]++;
                team_indices_updated = true;
            }
            else if (current_team_index < _multiplayer_team_first || current_team_index >= maximum_team_count)
            {
                players[player_index].configuration.host.assigned_team_index = _multiplayer_team_none;
                team_indices_updated = true;
            }
            else if (current_team_index != _multiplayer_team_none && current_team_index < maximum_team_count)
            {
                if (players_per_team[current_team_index] == 0)
                {
                    represented_team_count++;
                }
                players_per_team[current_team_index]++;
            }
        }
        for (long team_index = 0; represented_team_count < 2; team_index++)
        {
            if (players_per_team[team_index] == 0)
            {
                force_team[team_index] = true;
                represented_team_count++;
            }
        }
        for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
        {
            e_multiplayer_team current_team_index = players[player_index].configuration.host.assigned_team_index;
            if (current_team_index == _multiplayer_team_none)
            {
                long fewest_players = k_maximum_players;
                long fewest_players_team = k_multiplayer_team_none;
                for (long team_index = 0; team_index < maximum_team_count; team_index++)
                {
                    if (players_per_team[team_index] < fewest_players && (players_per_team[team_index] > 0 || force_team[team_index]))
                    {
                        fewest_players = players_per_team[team_index];
                        fewest_players_team = team_index;
                    }
                }
                assert_tag_debug_untracked_jul_11_2011(3937, fewest_players_team != k_multiplayer_team_none);
                players[player_index].configuration.host.assigned_team_index = static_cast<e_multiplayer_team>(fewest_players_team);
                players_per_team[fewest_players_team]++;
                assert_tag_debug_untracked_jul_11_2011(3943, team_indices_updated == true);
            }
        }
        for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
        {
            if (players[player_index].configuration.host.team_index != players[player_index].configuration.host.assigned_team_index)
            {
                players[player_index].configuration.host.team_index = players[player_index].configuration.host.assigned_team_index;
                team_indices_updated = true;
            }
        }
    }
    if (team_indices_updated)
    {
        membership->player_data_updated();
    }
}

e_network_session_map_status network_squad_session_get_map_precache_status(
    e_map_id map_id,
    long * out_progress,
    c_flags<long, unsigned long, 16> * out_mask)
{
    c_network_session * session = NULL;
    e_network_session_map_status status = _network_session_map_status_none;
    if (network_session_interface_get_squad_session(&session))
    {
        status = network_session_get_map_precache_status(session, map_id, out_progress, out_mask, NULL);
    }
    return status;
}

e_network_session_map_status network_session_get_map_precache_status(
    c_network_session const * session,
    e_map_id map_id,
    long * out_progress_percentage,
    c_flags<long, unsigned long, 16> * out_player_mask,
    c_flags<long, unsigned long, 16> * out_failed_peer_mask)
{
    e_network_session_map_status status = _network_session_map_status_none;
    long progress_percentage = 0;
    c_flags<long, unsigned long, 16> precaching_peer_mask;
    c_flags<long, unsigned long, 16> failed_peer_mask;
    assert_tag_debug_untracked_jul_11_2011(3997, session->is_host());
    {
        c_network_session_membership const * membership = session->get_session_membership();
        status = _network_session_map_status_loaded;
        progress_percentage = 100;
        for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
        {
            s_network_session_peer const * peer = membership->get_peer(peer_index);
            e_network_session_map_status peer_map_status = peer->peer_map_status;
            long peer_progress_percentage = peer->peer_map_progress_percentage;
            if (peer->peer_map_id != map_id)
            {
                peer_map_status = _network_session_map_status_none;
                peer_progress_percentage = 0;
            }
            if (peer_map_status == _network_session_map_status_none || peer_map_status == _network_session_map_status_precaching)
            {
                progress_percentage = CEILING(progress_percentage, peer_progress_percentage);
                precaching_peer_mask.set(peer_index, true);
                if (status != _network_session_map_status_failed && peer_map_status < status)
                {
                    status = peer_map_status;
                }
            }
            else if (peer_map_status == _network_session_map_status_failed)
            {
                status = _network_session_map_status_failed;
                progress_percentage = 0;
                failed_peer_mask.set(peer_index, true);
            }
            else if (peer_map_status < status)
            {
                status = peer_map_status;
            }
        }
    }
    if (out_progress_percentage != NULL)
    {
        *out_progress_percentage = progress_percentage;
    }
    if (out_player_mask != NULL)
    {
        c_flags<long, unsigned long, 16> peer_mask = !failed_peer_mask.is_clear() ? failed_peer_mask : precaching_peer_mask;
        c_flags<long, unsigned long, 16> user_mask;
        long peer_index = 0;
        {
            c_network_session_membership const * membership = session->get_session_membership();
            while (!peer_mask.is_clear())
            {
                if (peer_mask.test(0))
                {
                    s_network_session_peer const * peer = membership->get_peer(peer_index);
                    for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
                    {
                        assert_tag_debug_untracked_jul_11_2011(4069, VALID_INDEX(output_user_index, NUMBEROF(peer->user_player_indices)));
                        if (peer->user_player_indices[output_user_index] != NONE)
                        {
                            user_mask.set(peer->user_player_indices[output_user_index], true);
                        }
                    }
                }
                peer_mask >>= 1;
                peer_index++;
            }
        }
        *out_player_mask = user_mask;
    }
    if (out_failed_peer_mask != NULL)
    {
        *out_failed_peer_mask = failed_peer_mask;
    }
    return status;
}

void network_session_interface_join_friend(
    char const * friend_name)
{
    online_cancel_find_a_friend(true);
    session_interface_globals.join_search_in_progress = false;
    session_interface_globals.join_as_squad = false;
    session_interface_globals.join_friend_name[0] = 0;
    memset(&session_interface_globals.join_session_id, 0, sizeof(session_interface_globals.join_session_id));
    session_interface_globals.join_friend_loop_delay_msec = 0;
    session_interface_globals.join_friend_loop_randomized_delay_msec = 0;
    g_eula_accepted = true;
    if (csstricmp(friend_name, "none") != 0)
    {
        strcpy_s(session_interface_globals.join_friend_name, NUMBEROF(session_interface_globals.join_friend_name), friend_name);
    }
}

void network_session_interface_join_squad_to_friend(
    char const * friend_name)
{
    c_network_session * session = NULL;
    online_cancel_find_a_friend(true);
    session_interface_globals.join_search_in_progress = false;
    session_interface_globals.join_as_squad = false;
    session_interface_globals.join_friend_name[0] = 0;
    memset(&session_interface_globals.join_session_id, 0, sizeof(session_interface_globals.join_session_id));
    session_interface_globals.join_friend_loop_delay_msec = 0;
    session_interface_globals.join_friend_loop_randomized_delay_msec = 0;
    g_eula_accepted = true;
    if (csstricmp(friend_name, "none") == 0)
    {
        return;
    }
    if (network_session_interface_get_squad_session(&session))
    {
        if (session->is_leader())
        {
            strcpy_s(session_interface_globals.join_friend_name, NUMBEROF(session_interface_globals.join_friend_name), friend_name);
            session_interface_globals.join_as_squad = true;
        }
        else
        {
            generate_event(_event_warning, "networking:logic: net_join_squad_to_friend failed because you're not the leader of the squad");
        }
    }
    else
    {
        generate_event(_event_warning, "networking:logic: net_join_squad_to_friend failed because you're not in a squad");
    }
}

void network_session_interface_join_sessionid(
    char const * session_id_string)
{
    online_cancel_find_a_friend(true);
    session_interface_globals.join_search_in_progress = false;
    session_interface_globals.join_as_squad = false;
    session_interface_globals.join_friend_name[0] = 0;
    if (sscanf(session_id_string, "0x%I64x", &session_interface_globals.join_session_id) == 0)
    {
        *reinterpret_cast<unsigned __int64 *>(&session_interface_globals.join_session_id) = 0;
    }
    session_interface_globals.join_friend_loop_delay_msec = 0;
    session_interface_globals.join_friend_loop_randomized_delay_msec = 0;
}

void network_session_interface_join_squad_to_sessionid(
    char const * session_id_string)
{
    c_network_session * session = NULL;
    session_interface_globals.join_search_in_progress = false;
    session_interface_globals.join_as_squad = false;
    session_interface_globals.join_friend_name[0] = 0;
    memset(&session_interface_globals.join_session_id, 0, sizeof(session_interface_globals.join_session_id));
    session_interface_globals.join_friend_loop_delay_msec = 0;
    session_interface_globals.join_friend_loop_randomized_delay_msec = 0;
    if (network_session_interface_get_squad_session(&session))
    {
        if (session->is_leader())
        {
            if (sscanf(session_id_string, "0x%I64x", &session_interface_globals.join_session_id) == 0)
            {
                *reinterpret_cast<unsigned __int64 *>(&session_interface_globals.join_session_id) = 0;
            }
            else
            {
                session_interface_globals.join_as_squad = true;
            }
        }
        else
        {
            generate_event(_event_error, "networking:logic: net_join_squad_to_friend failed because you're not the leader of the squad");
        }
    }
    else
    {
        generate_event(_event_error, "networking:logic: net_join_squad_to_friend failed because you're not in a squad");
    }
}

void network_session_interface_enable_join_friend_loop(
    long loop_delay_seconds)
{
    c_network_session * session = NULL;
    online_cancel_find_a_friend(true);
    session_interface_globals.join_search_in_progress = false;
    session_interface_globals.join_as_squad = false;
    session_interface_globals.join_friend_name[0] = 0;
    memset(&session_interface_globals.join_session_id, 0, sizeof(session_interface_globals.join_session_id));
    session_interface_globals.join_friend_loop_delay_msec = 0;
    session_interface_globals.join_friend_loop_randomized_delay_msec = 0;
    g_eula_accepted = true;
    if (network_session_interface_get_squad_session(&session))
    {
        session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
    }
    else
    {
        network_life_cycle_create_local_squad(_network_session_class_xbox_live);
        user_interface_networking_enter_pregame_location(_gui_game_mode_custom_games_lobby);
    }
    session_interface_globals.join_friend_loop_delay_msec = loop_delay_seconds * 1000;
    session_interface_globals.join_friend_loop_randomized_delay_msec = session_interface_globals.join_friend_loop_delay_msec
        + _random_range(
            get_local_random_seed_address(),
            NULL,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            4244,
            static_cast<short>(-session_interface_globals.join_friend_loop_delay_msec / 2),
            static_cast<short>(session_interface_globals.join_friend_loop_delay_msec / 2));
    session_interface_globals.join_friend_loop_time = network_time_get();
}

void network_session_interface_update_join_a_friend(void)
{
    s_network_session_interface_globals * data = &session_interface_globals;
    c_network_session * session = NULL;
    s_transport_secure_identifier empty_session_id;
    s_transport_secure_identifier session_id_to_join;
    memset(&empty_session_id, 0, sizeof(empty_session_id));
    memset(&session_id_to_join, 0, sizeof(session_id_to_join));
    memcpy(&session_id_to_join, &data->join_session_id, sizeof(session_id_to_join));
    bool all_names_set = true;
    bool any_name_set = false;
    for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
    {
        assert_tag_debug_untracked_jul_11_2011(4267, output_user_index<NUMBEROF(data->users));
        if (network_session_interface_local_user_exists(output_user_index))
        {
            if (data->users[output_user_index].player_data.client.desired_name[0] == 0)
            {
                all_names_set = false;
                break;
            }
            else
            {
                any_name_set = true;
            }
        }
    }
    network_session_interface_get_squad_session(&session);
    if (game_in_progress()
        && !network_join_is_join_to_squad_in_progress()
        && (session == NULL || session->established())
        && all_names_set
        && any_name_set
        && !get_alpha_is_locked_down())
    {
        if (data->join_friend_name[0] != 0)
        {
            wchar_t wide_friend_name[16];
            ascii_string_to_wchar_string(data->join_friend_name, wide_friend_name, NUMBEROF(wide_friend_name), NULL);
            if (session != NULL)
            {
                c_network_session_membership const * membership = session->get_session_membership();
                for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
                {
                    s_player_configuration const * player_data = membership->get_player_data(player_index);
                    if (ustricmp(player_data->client.desired_name, wide_friend_name) == 0)
                    {
                        data->join_friend_name[0] = 0;
                        break;
                    }
                }
            }
            else
            {
                for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
                {
                    assert_tag_debug_untracked_jul_11_2011(4327, output_user_index<NUMBEROF(data->users));
                    if ((network_session_interface_local_user_exists(output_user_index) && ustricmp(data->users[output_user_index].player_data.client.desired_name, wide_friend_name) == 0)
                        || ustricmp(wide_friend_name, L"self") == 0)
                    {
                        data->join_friend_name[0] = 0;
                        network_life_cycle_create_local_squad(_network_session_class_xbox_live);
                        user_interface_networking_enter_pregame_location(_gui_game_mode_custom_games_lobby);
                        break;
                    }
                }
            }
        }
        if (memcmp(&session_id_to_join, &empty_session_id, sizeof(session_id_to_join)) != 0 && session != NULL)
        {
            s_transport_secure_identifier current_session_id;
            if (session->get_session_id(&current_session_id) && memcmp(&session_id_to_join, &current_session_id, sizeof(session_id_to_join)) == 0)
            {
                memset(&session_id_to_join, 0, sizeof(session_id_to_join));
                memset(&data->join_session_id, 0, sizeof(data->join_session_id));
            }
        }
        if (data->join_friend_name[0] != 0 && !data->join_search_in_progress)
        {
            s_transport_secure_identifier friend_session_id;
            e_find_a_friend friend_result = online_find_friend(data->join_friend_name, NULL, &friend_session_id);
            if (friend_result == _find_a_friend_not_found)
            {
                generate_event(_event_error, "networking:logic: net_join_friend, wahhhhh! %s is not your friend", data->join_friend_name);
                data->join_friend_name[0] = 0;
            }
            else if (friend_result == _find_a_friend_found)
            {
                memcpy(&session_id_to_join, &friend_session_id, sizeof(session_id_to_join));
            }
        }
        if (memcmp(&session_id_to_join, &empty_session_id, sizeof(session_id_to_join)) != 0 && !data->join_search_in_progress)
        {
            e_controller_index search_controller_index = k_no_controller;
            for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
            {
                if (online_user_get_flags(controller_index).test(_online_user_signed_in_to_live_bit))
                {
                    search_controller_index = controller_index;
                    break;
                }
            }
            if (search_controller_index != k_no_controller)
            {
                if (online_session_search_by_id_initiate(1, &session_id_to_join, search_controller_index))
                {
                    data->join_search_in_progress = true;
                }
                else
                {
                    generate_event(_event_error, "networking:logic: net_join_friend, unable to search for friend %s", data->join_friend_name);
                    data->join_friend_name[0] = 0;
                    memset(&session_interface_globals.join_session_id, 0, sizeof(session_interface_globals.join_session_id));
                }
            }
            else
            {
                generate_event(_event_error, "networking:logic: net_join_friend, no controller is signed in to a profile");
                data->join_friend_name[0] = 0;
                memset(&session_interface_globals.join_session_id, 0, sizeof(session_interface_globals.join_session_id));
            }
        }
        if (!data->join_search_in_progress
            && data->join_friend_loop_delay_msec != 0
            && network_time_since(data->join_friend_loop_time) > data->join_friend_loop_randomized_delay_msec)
        {
            s_transport_secure_identifier joinable_session_id;
            e_find_a_friend friend_result = online_find_next_joinable_friend(NULL, &joinable_session_id);
            if (friend_result == _find_a_friend_found)
            {
                e_controller_index search_controller_index = k_no_controller;
                for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
                {
                    if (online_user_get_flags(controller_index).test(_online_user_signed_in_to_live_bit))
                    {
                        search_controller_index = controller_index;
                        break;
                    }
                }
                if (search_controller_index != k_no_controller && online_session_search_by_id_initiate(1, &joinable_session_id, search_controller_index))
                {
                    data->join_search_in_progress = true;
                    if (session != NULL && session->is_leader())
                    {
                        data->join_as_squad = _random_boolean(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 4439);
                    }
                    else
                    {
                        data->join_as_squad = false;
                    }
                }
            }
        }
        if (data->join_search_in_progress)
        {
            e_online_session_search_status search_status = online_session_search_by_id_get_status();
            if (search_status == _online_session_search_status_succeeded)
            {
                s_online_session_search_by_id_results search_results;
                if (online_session_search_by_id_get_results(&search_results) && search_results.result_count == 1)
                {
                    if (session != NULL && session->compare_session_id(&search_results.results[0].session_id))
                    {
                        data->join_friend_name[0] = 0;
                    }
                    else
                    {
                        network_active_roster_join_manager_notify_outgoing_join();
                        network_join_to_remote_squad(
                            _network_join_squad_join_source_none,
                            !session_interface_globals.join_as_squad,
                            false,
                            true,
                            _network_session_class_xbox_live,
                            &search_results.results[0].session_id,
                            &search_results.results[0].key,
                            &search_results.results[0].host_address);
                    }
                    data->join_search_in_progress = false;
                }
                else
                {
                    data->join_search_in_progress = false;
                }
            }
            else if (search_status != _online_session_search_status_searching)
            {
                data->join_search_in_progress = false;
            }
        }
    }
    else
    {
        session_interface_globals.join_friend_loop_time = network_time_get();
        session_interface_globals.join_friend_loop_randomized_delay_msec = session_interface_globals.join_friend_loop_delay_msec
            + _random_range(
                get_local_random_seed_address(),
                NULL,
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                4503,
                static_cast<short>(-session_interface_globals.join_friend_loop_delay_msec / 2),
                static_cast<short>(session_interface_globals.join_friend_loop_delay_msec / 2));
    }
}

bool network_session_interface_is_in_test_loop(void)
{
    bool in_test_loop = false;
    if (session_interface_globals.join_friend_loop_delay_msec != 0)
    {
        in_test_loop = true;
    }
    else if (network_globals.m_test_loop_count != 0)
    {
        in_test_loop = true;
    }
    return in_test_loop;
}

float network_session_interface_calculate_map_progress(
    e_scenario_type scenario_type,
    short insertion_point,
    char const * scenario_path)
{
    float progress;
    e_map_load_status load_status = main_load_map_status_with_insertion_point(insertion_point, scenario_path);
    float map_load_progress = main_load_map_loading_progress(scenario_type, insertion_point, scenario_path);
    if (session_interface_globals.map_progress_scenario_type == scenario_type
        && strncmp(session_interface_globals.map_progress_scenario_path, scenario_path, NUMBEROF(session_interface_globals.map_progress_scenario_path)) == 0
        && session_interface_globals.map_progress_insertion_point == insertion_point
        && session_interface_globals.map_progress_load_status <= load_status)
    {
        if (map_load_progress >= 1.0f || session_interface_globals.map_progress_initial_progress >= 1.0f)
        {
            progress = 1.0f;
        }
        else
        {
            progress = (map_load_progress - session_interface_globals.map_progress_initial_progress) / (1.0f - session_interface_globals.map_progress_initial_progress);
            progress = PIN(progress, 0.0f, 1.0f);
        }
    }
    else
    {
        session_interface_globals.map_progress_scenario_type = scenario_type;
        csstrnzcpy(session_interface_globals.map_progress_scenario_path, scenario_path, NUMBEROF(session_interface_globals.map_progress_scenario_path));
        session_interface_globals.map_progress_initial_progress = PIN(map_load_progress, 0.0f, 1.0f);
        session_interface_globals.map_progress_insertion_point = insertion_point;
        progress = map_load_progress >= 1.0f ? 1.0f : 0.0f;
    }
    session_interface_globals.map_progress_load_status = static_cast<short>(load_status);
    return progress;
}

void network_session_interface_invalidate_map_progress(void)
{
    session_interface_globals.map_progress_scenario_type = k_scenario_type_none;
    session_interface_globals.map_progress_load_status = 0;
}

/* ---------- private code */
