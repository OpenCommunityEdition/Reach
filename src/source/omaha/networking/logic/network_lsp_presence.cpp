#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_lsp_presence.cpp"

/* ---------- headers */

#include "omaha\networking\logic\network_lsp_presence.h"

#include <string.h>

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\logic\network_active_roster_join_manager.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\storage\network_storage_files.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\tools\http_stream.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void network_lsp_presence_build_desired_heartbeat(void);
bool network_lsp_presence_build_desired_heartbeat_from_session(c_network_session const * session, s_network_lsp_heartbeat_data * heartbeat_data);
void network_lsp_presence_build_heartbeat_session_player(s_player_configuration const * configuration, s_network_lsp_heartbeat_session_player_data * destination);
void network_lsp_presence_build_heartbeat_player(s_player_configuration const * configuration, s_network_lsp_heartbeat_player_data * destination);
bool network_lsp_presence_can_build_heartbeat(c_network_session const * session);
bool network_lsp_presence_build_desired_heartbeat_no_session(s_network_lsp_heartbeat_data * heartbeat_data);
void network_lsp_presence_update_request(void);
void network_lsp_presence_write_to_disk(char const * filename, void const * buffer, long size);
void network_lsp_presence_handle_response(s_lsp_presence_heartbeat_blf_chunk const * request, s_lsp_presence_heartbeat_response_blf_chunk const * response);
void network_lsp_presence_update_file_debugging(void);

/* ---------- globals */

static bool g_network_lsp_presence_write_blfs_to_file = false;
static s_network_lsp_presence_globals network_lsp_presence_globals;

/* ---------- public code */

bool network_lsp_presence_initialize(void)
{
    network_lsp_presence_globals.flags.clear();
    network_lsp_presence_globals.downloader.reset();
    memset(&network_lsp_presence_globals.desired_heartbeat, 0, sizeof(network_lsp_presence_globals.desired_heartbeat));
    memset(&network_lsp_presence_globals.pending_heartbeat, 0, sizeof(network_lsp_presence_globals.pending_heartbeat));
    memset(&network_lsp_presence_globals.active_heartbeat, 0, sizeof(network_lsp_presence_globals.active_heartbeat));
    memset(&network_lsp_presence_globals.last_response, 0, sizeof(network_lsp_presence_globals.last_response));
    network_lsp_presence_globals.last_heartbeat_success_time = 0;
    network_lsp_presence_globals.last_heartbeat_failure_time = 0;
    network_lsp_presence_globals.last_heartbeat_change_time = 0;
    return true;
}

void network_lsp_presence_update(void)
{
    network_lsp_presence_build_desired_heartbeat();
    network_lsp_presence_update_request();
    network_lsp_presence_update_file_debugging();
}

void network_lsp_presence_dispose(void)
{
}

bool network_lsp_presence_hearteat_in_progress(void)
{
    return network_lsp_presence_globals.flags.test(_network_lsp_presence_flag_in_progress);
}

bool network_lsp_presence_last_hearteat_failed(void)
{
    return network_lsp_presence_globals.flags.test(_network_lsp_presence_flag_last_heartbeat_failed);
}

void network_lsp_presence_write_blfs_to_file(bool write_to_file)
{
    g_network_lsp_presence_write_blfs_to_file = write_to_file;
}

c_network_lsp_presence_query::c_network_lsp_presence_query(void) :
    m_downloader(),
    m_query(),
    m_flags()
{
    m_flags.clear();
    m_query_type = _presence_query_type_none;
    m_downloader.reset();
}

s_lsp_presence_query_blf_chunk::s_lsp_presence_query_blf_chunk(void)
{
    header.setup(k_chunk_type, sizeof(*this), k_version_major, k_version_minor);
}

e_download_status c_network_lsp_presence_query::update(void)
{
    e_download_status status = _http_download_status_none;
    char const * data = NULL;
    long data_length = 0;

    assert_tag_debug_untracked_jul_11_2011(156, is_busy());
    status = m_downloader.get_data(&data, &data_length);
    if (status == _http_download_status_pending)
    {
    }
    else
    {
        m_flags.set(_presence_query_flag_busy, false);
        if (status == _http_download_status_succeeded)
        {
            if (m_query_type == _presence_query_type_players)
            {
                s_lsp_presence_player_query_response_data response;
                if (!get_results_players(&response))
                {
                    generate_event(
                        _event_warning,
                        "networking:lsp-presence: player query succeeded, but had no response");
                }
                else
                {
                    generate_event(
                        _event_message,
                        "networking:lsp-presence: player query succeeded [%d requested, %d players returned]",
                        m_query.query_data.request_count,
                        response.result_count);
                }
            }
            else if (m_query_type == _presence_query_type_2)
            {
                halt_tag_debug_untracked_jul_11_2011(188, "unsupported");
            }
        }
        else
        {
            generate_event(
                _event_warning,
                "networking:lsp-presence: query type %d failed [%d]",
                m_query_type,
                status);
        }
    }
    return status;
}

bool c_network_lsp_presence_query::query_players(long player_count, unsigned __int64 const * player_xuids)
{
    bool stage = false;
    if (!is_busy())
    {
        assert_tag_debug_untracked_jul_11_2011(210, VALID_COUNT(player_count, NUMBEROF(m_query.query_data.requests)));
        memset(&m_query.query_data, 0, sizeof(m_query.query_data));
        m_query.query_data.query_version = 0;
        m_query.query_data.request_count = player_count;
        memcpy(m_query.query_data.requests.get_elements(), player_xuids, player_count * sizeof(unsigned __int64));
        m_downloader.reset();
        c_downloader_url primary;
        online_url_make_presence_query(&primary);
        m_downloader.set_url(&primary);
        c_http_post_source post_source;
        c_static_string<256> content_type;
        content_type.print("application/x-%s-presence", version_get_project_name());
        post_source.set_source_as_buffer(reinterpret_cast<char const *>(&m_query), sizeof(m_query));
        post_source.set_content_type(content_type.get_string());
        m_downloader.set_http_post_source(&post_source);
        m_query_type = _presence_query_type_players;
        m_flags.set(_presence_query_flag_busy, true);
        stage = true;
    }
    return stage;
}

void c_network_lsp_presence_query::reset_query(void)
{
    m_downloader.reset();
}

bool c_network_lsp_presence_query::is_busy(void) const
{
    bool busy = false;
    busy = m_flags.test(_presence_query_flag_busy);
    if (busy)
    {
        assert_tag_debug_untracked_jul_11_2011(263, m_query_type != _presence_query_type_none);
    }
    return busy;
}

bool c_network_lsp_presence_query::get_results_players(s_lsp_presence_player_query_response_data * out_results)
{
    bool found = false;
    char const * response_data = NULL;
    long data_length = 0;
    e_download_status result = _http_download_status_none;

    assert_tag_debug_untracked_jul_11_2011(277, !is_busy());
    assert_tag_debug_untracked_jul_11_2011(278, m_query_type == _presence_query_type_players);
    vassert_tag_debug_untracked_jul_11_2011(279, out_results != NULL, "player_response");
    memset(out_results, 0, sizeof(*out_results));
    result = m_downloader.get_data(&response_data, &data_length);
    if (result == _http_download_status_succeeded)
    {
        long chunk_size = 0;
        char const * chunk_data = NULL;
        if (network_blf_find_chunk(
                response_data,
                data_length,
                false,
                s_lsp_presence_player_query_response_data::k_chunk_type,
                s_lsp_presence_player_query_response_data::k_version_major,
                &chunk_size,
                &chunk_data,
                NULL,
                NULL,
                NULL) &&
            chunk_data != NULL)
        {
            vassert_tag_debug_untracked_jul_11_2011(301, chunk_data != NULL, "response_chunk");
            *out_results = reinterpret_cast<s_lsp_presence_player_query_response_blf_chunk const *>(chunk_data - sizeof(s_blf_header))->response_data;
            found = true;
        }
    }
    return found;
}

void network_lsp_presence_build_desired_heartbeat(void)
{
    c_network_session * end = NULL;
    network_lsp_presence_globals.flags.set(_network_lsp_presence_flag_has_desired_heartbeat, false);
    if (online_is_connected_to_live())
    {
        s_lsp_presence_heartbeat_blf_chunk desired_heartbeat;
        s_network_lsp_heartbeat_data * heartbeat_data = &desired_heartbeat.heartbeat_data;
        bool left = false;
        if (network_session_interface_get_squad_session(&end))
        {
            left = network_lsp_presence_build_desired_heartbeat_from_session(end, heartbeat_data);
        }
        else
        {
            left = network_lsp_presence_build_desired_heartbeat_no_session(heartbeat_data);
        }
        if (left)
        {
            if (memcmp(&network_lsp_presence_globals.desired_heartbeat, &desired_heartbeat, sizeof(desired_heartbeat)) != 0)
            {
                network_lsp_presence_globals.desired_heartbeat = desired_heartbeat;
                network_lsp_presence_globals.last_heartbeat_change_time = network_time_get();
            }
            else if (network_time_since(network_lsp_presence_globals.last_heartbeat_change_time) >= 3000)
            {
                network_lsp_presence_globals.pending_heartbeat = network_lsp_presence_globals.desired_heartbeat;
                network_lsp_presence_globals.flags.set(_network_lsp_presence_flag_has_desired_heartbeat, true);
            }
        }
    }
}

s_lsp_presence_heartbeat_blf_chunk::s_lsp_presence_heartbeat_blf_chunk(void) :
    heartbeat_data()
{
    header.setup(k_chunk_type, sizeof(*this), k_version_major, k_version_minor);
}

s_network_lsp_heartbeat_player_data::s_network_lsp_heartbeat_player_data(void)
{
}

s_network_lsp_heartbeat_data::s_network_lsp_heartbeat_data(void) :
    session_data()
{
}

unsigned long network_time_get(void)
{
    unsigned long result;
    if (network_time_globals.clock_paused)
    {
        result = network_time_globals.time;
    }
    else
    {
        result = network_time_get_exact();
    }
    return result;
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

bool network_lsp_presence_build_desired_heartbeat_from_session(c_network_session const * session, s_network_lsp_heartbeat_data * heartbeat_data)
{
    bool built = false;
    memset(heartbeat_data, 0, sizeof(*heartbeat_data));
    if (network_lsp_presence_can_build_heartbeat(session))
    {
        s_network_session_status_data squad_status_data;
        if (squad_status_build(&squad_status_data, false))
        {
            c_network_session_membership const * roster = session->get_session_membership();
            vassert_tag_debug_untracked_jul_11_2011(394, squad_status_data.session_mode == _network_session_qos_status_data_squad, "squad_status_data.session_mode == _network_session_qos_status_data_lobby_or_game");
            vassert_tag_debug_untracked_jul_11_2011(395, squad_status_data.game_details.m_pad_46[0x50 - 0x46] != 0, "squad_status_data.game_details.optional_game_details_valid");

            s_network_session_peer const * peer_info = roster->get_peer(roster->local_peer_index());
            heartbeat_data->session_id = squad_status_data.game_details.description.id;
            unsigned __int64 machine_id = 0;
            if (transport_secure_address_get_secure_machine_id(&peer_info->secure_address, &machine_id))
            {
                heartbeat_data->host_machine_id = machine_id;
            }

            long peer_index = roster->local_peer_index();
            heartbeat_data->local_player_count = 0;
            for (long player_index = 0; player_index < k_network_maximum_players_per_session; ++player_index)
            {
                if (roster->is_player_valid(player_index))
                {
                    s_network_session_player const * player = roster->get_player(player_index);
                    if (player->peer_index == peer_index)
                    {
                        s_network_lsp_heartbeat_player_data * player_data = &heartbeat_data->local_players[heartbeat_data->local_player_count];
                        network_lsp_presence_build_heartbeat_player(&player->player_data, player_data);
                        ++heartbeat_data->local_player_count;
                    }
                }
            }

            heartbeat_data->is_host = session->is_host();
            if (heartbeat_data->is_host)
            {
                s_network_lsp_heartbeat_session_data * session_info = &heartbeat_data->session_data;
                session_info->ui_game_mode = network_squad_session_get_ui_game_mode();
                session_info->session_game_mode = user_interface_get_session_game_mode();
                if (session_info->ui_game_mode == _gui_game_mode_multiplayer)
                {
                    session_info->hopper_identifier = network_squad_session_get_hopper();
                }
                if (squad_status_data.game_details.in_matchmaking)
                {
                    session_info->in_matchmaking = true;
                }
                session_info->session_status_value = squad_status_data.game_details.session_status_value;
                session_info->privacy_mode = squad_status_data.game_details.privacy_mode;
                session_info->maximum_player_count = static_cast<unsigned char>(*reinterpret_cast<unsigned short const *>(&squad_status_data.game_details.m_pad_46[0]));
                session_info->player_count = 0;
                for (long player_index = roster->get_first_player(); player_index != NONE; player_index = roster->get_next_player(player_index))
                {
                    if (roster->is_player_established(player_index))
                    {
                        s_network_session_player const * player = roster->get_player(player_index);
                        s_network_lsp_heartbeat_session_player_data * entry = &session_info->players[session_info->player_count];
                        network_lsp_presence_build_heartbeat_session_player(&player->player_data, entry);
                        ++session_info->player_count;
                    }
                }

                {
                    s_network_active_roster_outgoing_join_queued_join_lsp_request queued_join;
                    if (network_active_roster_outgoing_join_get_squad_host_queued_join_lsp_request(&queued_join))
                    {
                        if (queued_join.player_count != session_info->player_count)
                        {
                            generate_event(
                                _event_warning,
                                "networking:lsp_presence: queued join request player count'd doesn't match membership, not sending [%d/%d]",
                                queued_join.player_count,
                                session_info->player_count);
                        }
                        else
                        {
                            session_info->queued_join_xuid = queued_join.xuid;
                            session_info->queued_join_session_id = queued_join.session_id;
                        }
                    }
                }

                {
                    s_network_active_roster_incoming_join_session_data join_info;
                    if (network_active_roster_incoming_join_failed())
                    {
                        session_info->incoming_join_failed = true;
                    }
                }
            }
            built = true;
        }
    }
    return built;
}

void network_lsp_presence_build_heartbeat_session_player(s_player_configuration const * configuration, s_network_lsp_heartbeat_session_player_data * destination)
{
    destination->xuid = configuration->client.player_xuid;
    destination->team_index = static_cast<unsigned char>(static_cast<e_multiplayer_team>(configuration->host.team_index));
}

void network_lsp_presence_build_heartbeat_player(s_player_configuration const * configuration, s_network_lsp_heartbeat_player_data * destination)
{
    destination->xuid = configuration->client.player_xuid;
    destination->client_flags = configuration->client.flags;
    destination->bungienet_user_flags = configuration->client.bungienet_user_flags;
    destination->player_grade = configuration->client.player_grade;
    destination->player_sub_grade = configuration->client.player_sub_grade;
    destination->appearance_data_size = 40;
    memcpy(destination->appearance_data.get_elements(), &configuration->client.appearance, destination->appearance_data_size);
}

bool network_lsp_presence_can_build_heartbeat(c_network_session const * session)
{
    bool can_build = false;
    bool result = false;
    bool mode_valid = false;
    bool valid_mode = false;
    if (session->established() && session->get_session_membership()->all_peers_established())
    {
        if (!session->leaving_session())
        {
            result = true;
        }
    }
    if (!network_join_is_join_to_squad_in_progress())
    {
        mode_valid = true;
    }
    if (network_squad_session_get_ui_game_mode() != k_gui_game_mode_none && user_interface_get_session_game_mode() != _session_game_mode_none)
    {
        valid_mode = true;
    }
    can_build = result && mode_valid && valid_mode;
    return can_build;
}

bool network_lsp_presence_build_desired_heartbeat_no_session(s_network_lsp_heartbeat_data * heartbeat_data)
{
    bool built = false;
    memset(heartbeat_data, 0, sizeof(*heartbeat_data));
    s_transport_secure_address local_address;
    unsigned __int64 machine_id;
    if (transport_secure_address_get(&local_address) &&
        transport_secure_address_get_secure_machine_id(&local_address, &machine_id))
    {
        heartbeat_data->host_machine_id = machine_id;
    }

    for (e_output_user_index user_index = first_output_user(); user_index != k_output_user_none; user_index = next_output_user(user_index))
    {
        s_player_configuration configuration;
        s_player_voice_settings voice_settings;
        e_controller_index ctrl_index;
        if (network_session_interface_get_is_user_signed_in(user_index) &&
            network_session_interface_get_local_user_properties(user_index, &ctrl_index, &configuration, &voice_settings))
        {
            if (controller_get(ctrl_index)->is_signed_in_to_live())
            {
                s_network_lsp_heartbeat_player_data * player_data = &heartbeat_data->local_players[heartbeat_data->local_player_count];
                network_lsp_presence_build_heartbeat_player(&configuration, player_data);
                ++heartbeat_data->local_player_count;
            }
        }
    }

    if (heartbeat_data->local_player_count > 0)
    {
        heartbeat_data->is_host = true;
        heartbeat_data->session_data.ui_game_mode = _gui_game_mode_campaign;
        heartbeat_data->session_data.session_game_mode = _session_game_mode_pregame;
        s_network_session_privacy_mode privacy_mode;
        memset(&privacy_mode, 0, sizeof(privacy_mode));
        privacy_mode.privacy_mode = static_cast<e_network_session_privacy>(3);
        privacy_mode.is_closed_by_user = true;
        heartbeat_data->session_data.privacy_mode = privacy_mode;
        heartbeat_data->session_data.maximum_player_count = heartbeat_data->local_player_count;
        heartbeat_data->session_data.player_count = 0;

        for (e_output_user_index user_index = first_output_user(); user_index != k_output_user_none; user_index = next_output_user(user_index))
        {
            s_player_configuration configuration;
            s_player_voice_settings voice_settings;
            e_controller_index ctrl_index;
            if (network_session_interface_get_is_user_signed_in(user_index) &&
                network_session_interface_get_local_user_properties(user_index, &ctrl_index, &configuration, &voice_settings))
            {
                if (controller_get(ctrl_index)->is_signed_in_to_live())
                {
                    s_network_lsp_heartbeat_session_player_data * session_player = &heartbeat_data->session_data.players[heartbeat_data->session_data.player_count];
                    network_lsp_presence_build_heartbeat_session_player(&configuration, session_player);
                    ++heartbeat_data->session_data.player_count;
                }
            }
        }

        assert_tag_debug_untracked_jul_11_2011(644, heartbeat_data->session_data.player_count == heartbeat_data->local_player_count);
        built = true;
    }
    return built;
}

void network_lsp_presence_update_request(void)
{
    s_network_configuration_sub_1B70 const * config = &get_network_configuration().sub_1B70;
    if (network_lsp_presence_globals.flags.test(_network_lsp_presence_flag_in_progress))
    {
        char const * buffer = NULL;
        long response_length = 0;
        e_download_status state = network_lsp_presence_globals.downloader.get_data(&buffer, &response_length);
        bool finished = true;
        bool had_error = false;
        if (state == _http_download_status_pending)
        {
            finished = false;
        }
        else if (state == _http_download_status_succeeded)
        {
            char const * chunk_ptr = NULL;
            long chunk_size = 0;
            long chunk_disp = 0;
            short minor_version = 0;
            bool eof_found = false;
            bool valid = network_blf_find_chunk(
                buffer,
                response_length,
                false,
                s_lsp_presence_heartbeat_response_blf_chunk::k_chunk_type,
                s_lsp_presence_heartbeat_response_blf_chunk::k_version_major,
                &chunk_size,
                &chunk_ptr,
                &chunk_disp,
                &minor_version,
                &eof_found);
            if (!valid)
            {
                generate_event(
                    _event_warning,
                    "networking:lsp-presence: heartbeat succeeded, response was not valid [failed]");
                had_error = true;
            }
            else
            {
                vassert_tag_debug_untracked_jul_11_2011(744, chunk_ptr != NULL, "response");
                generate_event(
                    _event_message,
                    "networking:lsp-presence: heartbeat succeeded with response");
                network_lsp_presence_handle_response(
                    &network_lsp_presence_globals.active_heartbeat,
                    reinterpret_cast<s_lsp_presence_heartbeat_response_blf_chunk const *>(chunk_ptr - sizeof(s_blf_header)));
            }
        }
        else
        {
            generate_event(
                _event_warning,
                "networking:lsp-presence: heartbeat upload failed [%d]",
                state);
            had_error = true;
        }

        if (finished)
        {
            network_lsp_presence_globals.flags.set(_network_lsp_presence_flag_last_heartbeat_failed, had_error);
            network_lsp_presence_globals.flags.set(_network_lsp_presence_flag_in_progress, false);
            if (had_error)
            {
                network_lsp_presence_globals.last_heartbeat_failure_time = network_time_get();
            }
            else
            {
                network_lsp_presence_globals.last_heartbeat_success_time = network_time_get();
            }
        }
    }
    else
    {
        bool should_send = false;
        if (network_lsp_presence_globals.flags.test(_network_lsp_presence_flag_has_desired_heartbeat))
        {
            if (network_time_since(network_lsp_presence_globals.last_heartbeat_success_time) > config->m_u32_1B70)
            {
                should_send = true;
            }
            else if (network_active_roster_incoming_join_state_desires_heartbeat() &&
                network_time_since(network_lsp_presence_globals.last_heartbeat_success_time) > config->m_u32_1B7C)
            {
                should_send = true;
            }
            else if (memcmp(&network_lsp_presence_globals.active_heartbeat, &network_lsp_presence_globals.pending_heartbeat, sizeof(network_lsp_presence_globals.active_heartbeat)) != 0)
            {
                should_send = true;
            }

            if (should_send)
            {
                if (network_lsp_presence_globals.flags.test(_network_lsp_presence_flag_last_heartbeat_failed) &&
                    network_time_since(network_lsp_presence_globals.last_heartbeat_failure_time) < config->m_u32_1B78)
                {
                    should_send = false;
                }
                else if (network_time_since(network_lsp_presence_globals.last_heartbeat_success_time) < config->m_u32_1B74)
                {
                    should_send = false;
                }
            }

            if (should_send)
            {
                network_lsp_presence_globals.active_heartbeat = network_lsp_presence_globals.desired_heartbeat;
                network_lsp_presence_globals.downloader.reset();
                c_downloader_url target_url;
                online_url_make_presence_heartbeat(&target_url);
                network_lsp_presence_globals.downloader.set_url(&target_url);
                c_http_post_source post_source;
                c_static_string<256> content_type;
                content_type.print("application/x-%s-presence", version_get_project_name());
                post_source.set_source_as_buffer(
                    reinterpret_cast<char const *>(&network_lsp_presence_globals.active_heartbeat),
                    sizeof(network_lsp_presence_globals.active_heartbeat));
                post_source.set_content_type(content_type.get_string());
                network_lsp_presence_globals.downloader.set_http_post_source(&post_source);
                network_lsp_presence_globals.flags.set(_network_lsp_presence_flag_in_progress, true);
                if (g_network_lsp_presence_write_blfs_to_file)
                {
                    s_lsp_presence_heartbeat_blffile blf_file;
                    blf_file.start_of_file.initialize();
                    strncpy(blf_file.start_of_file.file_type, "heartbeat request", sizeof(blf_file.start_of_file.file_type));
                    blf_file.heartbeat_chunk = network_lsp_presence_globals.active_heartbeat;
                    blf_file.end_of_file.initialize();
                    blf_file.end_of_file.authentication_data_size = offsetof(s_lsp_presence_heartbeat_blffile, end_of_file);
                    c_static_string<256> blf_name;
                    blf_name.print("heartbeat_request_%d.blf", network_time_get());
                    network_lsp_presence_write_to_disk(blf_name.get_string(), &blf_file, sizeof(blf_file));
                }
            }
        }
    }
}

s_lsp_presence_heartbeat_blffile::s_lsp_presence_heartbeat_blffile(void) :
    start_of_file(),
    heartbeat_chunk(),
    end_of_file()
{
}

void network_lsp_presence_write_to_disk(char const * filename, void const * buffer, long size)
{
    c_debug_output_path volume;
    unsigned long error = 0;
    s_file_reference segment;
    file_reference_create_from_path(&segment, volume.get_path(filename), false);
    if (file_exists(&segment))
    {
        file_delete(&segment);
    }
    if (file_create(&segment) && file_open(&segment, _permission_write_bit, &error))
    {
        file_write(&segment, size, buffer);
    }
    file_close(&segment);
}

void network_lsp_presence_handle_response(s_lsp_presence_heartbeat_blf_chunk const * request, s_lsp_presence_heartbeat_response_blf_chunk const * response)
{
    if (response->response_data.machine_file_requires_download)
    {
        network_storage_files_notify_machine_file_requires_download();
    }

    for (long player_index = 0; player_index < request->heartbeat_data.local_player_count; ++player_index)
    {
        if (response->response_data.user_file_requires_download.test(player_index))
        {
            s_network_lsp_heartbeat_player_data const * player_data = &request->heartbeat_data.local_players[player_index];
            for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
            {
                c_controller_interface * controller = controller_get(controller_index);
                if (controller->is_signed_in_to_live() && controller->get_player_xuid() == player_data->xuid)
                {
                    network_storage_files_notify_user_file_requires_download(controller_index);
                    break;
                }
            }
        }
    }

    {
        s_network_active_roster_outgoing_join_queued_join_lsp_response queued_response;
        s_network_active_roster_outgoing_join_queued_join_lsp_request queued_request;
        memset(&queued_request, 0, sizeof(queued_request));
        memset(&queued_response, 0, sizeof(queued_response));
        queued_request.xuid = request->heartbeat_data.session_data.queued_join_xuid;
        queued_request.session_id = request->heartbeat_data.session_data.queued_join_session_id;
        queued_request.player_count = request->heartbeat_data.session_data.player_count;
        queued_response.response_value = response->response_data.queued_join_response_value;
        queued_response.session_token = response->response_data.queued_join_session_token;
        queued_response.result = *reinterpret_cast<unsigned char const *>(&response->response_data.queued_join_result);
        network_active_roster_outgoing_queued_join_notify_response(&queued_request, &queued_response);
    }

    {
        s_network_active_roster_incoming_join_queued_join_lsp_data expected_players;
        memset(&expected_players, 0, sizeof(expected_players));
        expected_players.player_count = response->response_data.expected_player_count;
        for (long player_index = 0; player_index < expected_players.player_count; ++player_index)
        {
            expected_players.players[player_index] = response->response_data.expected_players[player_index];
        }
        network_active_roster_incoming_join_notify_expected_players(&expected_players, request->heartbeat_data.session_data.incoming_join_failed);
    }

    network_lsp_presence_globals.last_response = *response;
    if (g_network_lsp_presence_write_blfs_to_file)
    {
        c_static_string<256> filename;
        s_lsp_presence_heartbeat_response_blffile blf_file;
        blf_file.response_chunk = *response;
        filename.print("heartbeat_response_%d.blf", network_time_get());
        network_lsp_presence_write_to_disk(filename.get_string(), &blf_file, sizeof(blf_file));
    }
}

s_lsp_presence_heartbeat_response_blffile::s_lsp_presence_heartbeat_response_blffile(void) :
    start_of_file(),
    response_chunk(),
    end_of_file()
{
}

s_lsp_presence_heartbeat_response_blf_chunk::s_lsp_presence_heartbeat_response_blf_chunk(void) :
    response_data()
{
    header.setup(k_chunk_type, sizeof(*this), k_version_major, k_version_minor);
}

s_network_lsp_heartbeat_response_data::s_network_lsp_heartbeat_response_data(void) :
    user_file_requires_download(),
    queued_join_result()
{
}

void network_lsp_presence_update_file_debugging(void)
{
}
