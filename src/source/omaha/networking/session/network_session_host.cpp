/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\networking\session\network_session_host.h"

#include "foundation\baselib\algorithms\qsort.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_events.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\main\main_game.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_game.h"
#include "omaha\networking\session\network_session_state.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_view.h"
#include "omaha\simulation\simulation_world.h"

#include <math.h>
#include <string.h>

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_host.cpp"

/* ---------- forward prototypes (to promote into canonical headers once verified) */

extern real real_min(real a, real b);

/* ---------- constants */

static char const * network_session_find_host_peer_result_flag_names[k_network_session_find_host_peer_result_flag_count] =
{
    "disallowed_or_host_banned",
    "undesirable_but_permitted_because_host_leaving",
    "full_connectivity",
};

/* ---------- globals */

bool net_host_selection_logging_verbose = false;

/* ---------- public code */

void s_network_session_find_host_peer_result_flag_string_resolver::to_string(
    e_network_session_find_host_peer_result_flag value,
    c_static_string<64> * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(44, (long)value >= (long)c_network_session_find_host_peer_result_flag::k_minimum_value);
    assert_tag_debug_untracked_jul_11_2011(44, (long)value < (long)c_network_session_find_host_peer_result_flag::k_maximum_value_plus_one);
    value = static_cast<e_network_session_find_host_peer_result_flag>(PIN((long)value, 0, k_network_session_find_host_peer_result_flag_count - 1));
    buffer->set(network_session_find_host_peer_result_flag_names[value]);
}

void c_network_session::find_and_rate_hosts(
    e_host_selection_mode selection_mode,
    c_flags<e_network_session_find_host_flags, unsigned char, 2> flags,
    e_network_session_find_host_log_level log_level,
    long minimum_peer_count,
    c_flags<long, unsigned long, 16> allowed_peers,
    c_flags<long, unsigned long, 16> preferred_peers,
    bool use_posse,
    s_network_session_find_host_results * results) const
{
    c_host_selector selector(
        this,
        selection_mode,
        flags,
        log_level,
        minimum_peer_count,
        allowed_peers,
        preferred_peers,
        use_posse);
    assert_tag_debug_untracked_jul_11_2011(156, is_host());
    assert_tag_debug_untracked_jul_11_2011(157, established());
    selector.select_host(results);
}

bool c_network_session::has_potential_hosts_for_matchmaking(bool a1, bool a2) const
{
    bool result = false;
    c_network_session_membership const * membership = get_session_membership();
    s_network_session_find_host_results find_results;
    c_flags<e_network_session_find_host_flags, unsigned char, 2> find_flags;
    c_flags<long, unsigned long, 16> host_allowed_peers;
    c_flags<long, unsigned long, 16> preferred_mask;

    e_host_selection_mode search_mode = a1 ? _host_selection_mode_distributed : _host_selection_mode_synchronous;

    find_and_rate_hosts(
        search_mode,
        find_flags,
        _network_session_find_host_log_normal,
        NONE,
        host_allowed_peers,
        preferred_mask,
        true,
        &find_results);

    if (find_results.per_peer_results.count() == 0)
    {
        generate_event(_event_message, "networking:session:potential-host: No valid hosts found.");
    }
    else
    {
        c_flags<long, unsigned long, 16> potential_hosts;
        c_flags<e_multiplayer_team, unsigned long, 16> teams;

        for (long result_index = 0; result_index < find_results.per_peer_results.count(); result_index++)
        {
            s_network_session_find_host_per_peer_result const & peer_result = find_results.per_peer_results[result_index];
            if (!peer_result.result_flags.test(_network_session_find_host_peer_result_flag_disallowed_or_banned) &&
                peer_result.result_flags.test(_network_session_find_host_peer_result_flag_full_connectivity) &&
                peer_result.requirements_met_count == find_results.active_factor_count)
            {
                potential_hosts.set(peer_result.peer_index, true);
                if (a2)
                {
                    for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
                    {
                        s_network_session_player const * player = membership->get_player(player_index);
                        if (player->peer_index == peer_result.peer_index)
                        {
                            teams.set(player->configuration.host.team_index, true);
                        }
                    }
                }
            }
        }

        if (potential_hosts.count_set() == 0)
        {
            generate_event(_event_message, "networking:session:potential-host: No potential hosts found");
        }
        else if (a2)
        {
            if (teams.count_set() < 2)
            {
                generate_event(_event_message, "networking:session:potential-host: failed to find potential hosts on multiple teams");
            }
            else
            {
                result = true;
            }
        }
        else
        {
            result = true;
        }
    }

    return result;
}

void c_network_session::process_find_host_results_to_detect_bridging(s_network_session_find_host_results const * results)
{
    c_network_session_membership const * membership = get_session_membership();
    if (results->per_peer_results.count() == 0)
    {
        generate_event(_event_status, "networking:session:potential-host: No valid hosts found.");
    }
    else
    {
        c_flags<long, unsigned long, 16> full_connectivity_peers;
        c_flags<e_multiplayer_team, unsigned long, 16> full_connectivity_teams;
        c_flags<e_multiplayer_team, unsigned long, 16> player_teams;
        s_static_array<c_flags<e_multiplayer_team, unsigned long, 16>, 16> peer_teams;

        for (long result_index = 0; result_index < results->per_peer_results.count(); result_index++)
        {
            s_network_session_find_host_per_peer_result const & peer_result = results->per_peer_results[result_index];
            if (peer_result.result_flags.test(_network_session_find_host_peer_result_flag_full_connectivity))
            {
                full_connectivity_peers.set(peer_result.peer_index, true);
                for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
                {
                    s_network_session_player const * player = membership->get_player(player_index);
                    if (player->peer_index == peer_result.peer_index &&
                        full_connectivity_teams.valid_bit(player->configuration.host.team_index))
                    {
                        full_connectivity_teams.set(player->configuration.host.team_index, true);
                    }
                }
            }

            if (peer_result.peer_index >= 0 && peer_result.peer_index < 16U)
            {
                ((s_network_session_find_host_per_peer_result *)(m_pad_00000 + 0x3C))[peer_result.peer_index] = peer_result;
            }
        }

        for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
        {
            s_network_session_player const * player = membership->get_player(player_index);
            if (peer_teams[player->peer_index].valid_bit(player->configuration.host.team_index))
            {
                peer_teams[player->peer_index].set(player->configuration.host.team_index, true);
            }
        }

        for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
        {
            s_network_session_player const * player = membership->get_player(player_index);
            if (player_teams.valid_bit(player->configuration.host.team_index))
            {
                player_teams.set(player->configuration.host.team_index, true);
            }
        }

        if (results->per_peer_results.count() >= 3 && full_connectivity_peers.count_set() == 1)
        {
            long peer_index = full_connectivity_peers.get_lowest_bit_set();
            s_machine_identifier machine_identifier;
            transport_secure_address_extract_identifier(
                membership->get_peer_address(peer_index),
                reinterpret_cast<s_transport_unique_identifier *>(&machine_identifier));
            game_results_notify_only_machine_with_full_connectivity(&machine_identifier);
        }

        if (full_connectivity_teams.count_set() == 1 && player_teams.count_set() >= 2)
        {
            e_multiplayer_team full_team = full_connectivity_teams.get_lowest_bit_set();
            for (long peer_index = 0; peer_index < 16; peer_index++)
            {
                if (peer_teams[peer_index].test(full_team))
                {
                    s_machine_identifier identifier;
                    transport_secure_address_extract_identifier(
                        membership->get_peer_address(peer_index),
                        reinterpret_cast<s_transport_unique_identifier *>(&identifier));
                    game_results_notify_machine_on_only_team_with_full_connectivity(&identifier);
                }
            }
        }
    }
}

bool c_network_session::does_peer_have_gamestate(long peer_index) const
{
    bool has_gamestate = false;
    if (game_in_progress() && !game_is_ui_shell())
    {
        c_simulation_world * world = simulation_get_world();
        c_simulation_view * client_view = NULL;
        if (world->is_distributed())
        {
            if (!world->is_dead())
            {
                assert(sizeof(s_machine_identifier) == sizeof(s_transport_unique_identifier));
                s_transport_unique_identifier machine_identifier;
                transport_secure_address_extract_identifier(
                    &m_session_membership.get_peer(peer_index)->secure_address,
                    &machine_identifier);
                client_view = world->get_client_view_by_machine_identifier(reinterpret_cast<s_machine_identifier const *>(&machine_identifier));
                if (client_view != NULL)
                {
                    if (client_view->get_view_establishment_mode() == _simulation_view_establishment_mode_established)
                    {
                        has_gamestate = true;
                    }
                    else if (client_view->get_view_establishment_mode() == _simulation_view_establishment_mode_4 &&
                        client_view->client_join_is_finished() &&
                        world->view_has_acknowledged_active_players(client_view))
                    {
                        has_gamestate = true;
                    }
                }
                else
                {
                    has_gamestate = true;
                }
            }
            else
            {
                c_network_session_membership const * membership = get_session_membership();
                unsigned char const * properties = (unsigned char const *)membership->get_peer(peer_index) + 0x30;
                long expected_determinism_version = *(long const *)((unsigned char const *)game_options_get() + 0xF830);
                if (*(long const *)(properties + 148) == expected_determinism_version &&
                    *(long const *)(properties + 152) == 4)
                {
                    has_gamestate = true;
                }
            }
        }
        else
        {
            has_gamestate = true;
        }
    }
    return has_gamestate;
}

c_host_selector::c_host_selector(
    c_network_session const * session,
    e_host_selection_mode selection_mode,
    c_flags<e_network_session_find_host_flags, unsigned char, 2> flags,
    e_network_session_find_host_log_level log_level,
    long minimum_peer_count,
    c_flags<long, unsigned long, 16> allowed_peers,
    c_flags<long, unsigned long, 16> preferred_peers,
    bool use_posse)
{
    memset(this, 0, sizeof(c_host_selector));
    m_session = session;
    m_selection_mode = selection_mode;
    m_flags = flags;
    m_log_level = log_level;
    m_minimum_peer_count = minimum_peer_count;
    m_allowed_peers = allowed_peers;
    m_preferred_peers = preferred_peers;
    m_use_posse = use_posse;
}

void c_host_selector::select_host(s_network_session_find_host_results * results)
{
    c_network_session_membership const * membership = m_session->get_session_membership();
    postprocess_parameters();
    log_initial_state();
    calculate_lowest_channel_packet_loss_pct();

    for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
    {
        if (m_log_level >= _network_session_find_host_log_normal)
        {
            generate_event(_event_message, "networking:session:host-select: Beginning evaluation of peer %s", m_session->get_peer_description(peer_index));
        }

        m_peer_data[peer_index].valid = true;
        peer_evaluate_host_qualifications(peer_index);
        if (!m_peer_data[peer_index].result_flags.test(_network_session_find_host_peer_result_flag_disallowed_or_banned))
        {
            gather_peer_factors(peer_index);
            test_peer_requirements(peer_index);
            evaluate_peer_quality(peer_index);
        }
    }

    sort();
    build_results(results);
}

e_host_selection_factor operator++(e_host_selection_factor & value, int)
{
    e_host_selection_factor result = value;
    value = static_cast<e_host_selection_factor>(value + 1);
    return result;
}

bool factor_correlates_with_quality(e_host_selection_factor factor)
{
    static bool const k_factor_correlates_with_quality[k_host_selection_factor_count] =
    {
        true,
        true,
        true,
        true,
        true,
        false,
        true,
        true,
        false,
        false,
        true,
        true,
        true,
        true,
        false,
        false,
        false,
        false,
        true,
        true,
        false,
        false,
        false,
    };
    return k_factor_correlates_with_quality[factor];
}

void c_host_selector::postprocess_parameters(void)
{
    c_network_session_membership const * membership = m_session->get_session_membership();
    s_host_selection_configuration * host_selection_config = &get_network_configuration().host_selection;
    s_host_selection_mode_configuration * host_selection_mode_config = &host_selection_config->modes[m_selection_mode];

    if (net_host_selection_logging_verbose)
    {
        m_log_level = _network_session_find_host_log_normal;
    }

    m_valid_peers = membership->get_peer_valid_flags();
    if (m_minimum_peer_count == NONE)
    {
        m_minimum_peer_count = membership->get_peer_count();
    }

    if (m_flags.test(_network_session_find_host_leaving_bit) &&
        m_valid_peers.test(membership->host_peer_index()))
    {
        m_valid_peers.set(membership->host_peer_index(), false);
        m_minimum_peer_count--;
    }

    for (e_host_selection_factor factor = static_cast<e_host_selection_factor>(0);
        factor < k_host_selection_factor_count;
        factor++)
    {
        if (((float const *)((unsigned char const *)host_selection_mode_config + 24))[factor] != 0.0f)
        {
            m_active_factors.set(factor, true);
        }
    }

    for (e_host_selection_factor factor = static_cast<e_host_selection_factor>(0);
        factor < k_host_selection_factor_count;
        factor++)
    {
        m_sorted_factors[factor] = factor;
    }

    qsort_4byte(m_sorted_factors.get_elements(), k_host_selection_factor_count, qsort_compare_strict_sort_elements, host_selection_mode_config);

    for (long index = 0; index < k_host_selection_factor_count; index++)
    {
        e_host_selection_factor factor = m_sorted_factors[index];
        if (host_selection_mode_config->sort_order[factor] == NONE)
        {
            break;
        }

        if (index == 0)
        {
            vassert_tag_debug_untracked_jul_11_2011(557, host_selection_mode_config->sort_order[factor]==0, "host_selection_mode_config->strict_sorts[factor]==0");
        }
        else
        {
            e_host_selection_factor last_factor = m_sorted_factors[index - 1];
            vassert_tag_debug_untracked_jul_11_2011(566, host_selection_mode_config->sort_order[factor] == (host_selection_mode_config->sort_order[last_factor]+1), "host_selection_mode_config->strict_sorts[factor] == (host_selection_mode_config->strict_sorts[last_factor]+1)");
        }

        if (m_log_level >= _network_session_find_host_log_normal)
        {
            generate_event(
                _event_message,
                "networking:session:host-select: strict sort factor %d is %s",
                index,
                c_enum<e_host_selection_factor, unsigned char, 0, k_host_selection_factor_count, s_host_selection_factor_string_resolver>(m_sorted_factors[index]).to_string().get_string());
        }
    }
}

void c_host_selector::log_initial_state(void)
{
    c_network_session_membership const * membership = m_session->get_session_membership();
    if (m_log_level >= _network_session_find_host_log_normal)
    {
        generate_event(
            _event_message,
            "networking:session:host-select: [%s] beginning host select, mode=%s, host_leaving=%d, target_peer_count=%d, target_peer_mask=%s, disallow_mask=%s",
            m_session->get_id_string(),
            c_enum<e_host_selection_mode, unsigned char, 0, k_host_selection_mode_count, s_host_selection_mode_string_resolver>(m_selection_mode).to_string().get_string(),
            m_flags.test(_network_session_find_host_leaving_bit),
            m_minimum_peer_count,
            m_valid_peers.to_string().get_string(),
            m_allowed_peers.to_string().get_string());

        for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
        {
            unsigned char const * peer_props = (unsigned char const *)membership->get_peer(peer_index) + 0x30;
            generate_event(
                _event_message,
                "networking:session:host-select: peer %d, upstream_kbits %4d, connectivity peers %s, probed peers %s",
                peer_index,
                *(long const *)(peer_props + 180) / 1024,
                ((c_flags_no_init<long, unsigned long, 16> const *)(peer_props + 232))->to_string().get_string(),
                ((c_flags_no_init<long, unsigned long, 16> const *)(peer_props + 236))->to_string().get_string());
        }
    }
}

void c_host_selector::calculate_lowest_channel_packet_loss_pct(void)
{
    c_network_session_membership const * membership = m_session->get_session_membership();
    m_lowest_channel_packet_loss_pct = 100.0f;

    for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
    {
        long channel_index = membership->get_channel_index(peer_index);
        if (channel_index != NONE &&
            m_session->m_channel_manager->channel_connected(m_session->channel_manager_owner(), channel_index))
        {
            s_network_managed_channel_status status;
            m_session->m_channel_manager->get_channel_status(channel_index, &status);
            m_lowest_channel_packet_loss_pct = real_min(m_lowest_channel_packet_loss_pct, *(float const *)((unsigned char const *)&status + 80));
        }
    }
}

void c_host_selector::peer_evaluate_host_qualifications(long peer_index)
{
    bool qualified = true;
    bool host_undesirable = false;
    c_network_session_membership const * membership = m_session->get_session_membership();
    s_host_selection_peer_working_data * working_data = &m_peer_data[peer_index];

    working_data->ban_flags.clear();
    for (e_output_user_index user_index = first_output_user();
        user_index != k_output_user_none;
        user_index = next_output_user(user_index))
    {
        s_network_session_player const * current_player = membership->get_player_from_peer(peer_index, user_index);
        if (current_player != NULL)
        {
            working_data->ban_flags |= current_player->configuration.client.ban_flags;
        }
    }

    if (m_allowed_peers.test(peer_index))
    {
        if (m_log_level >= _network_session_find_host_log_summary)
        {
            generate_event(_event_message, "networking:session:host-select: rejected peer %d because it was disallowed=%s", peer_index, m_allowed_peers.to_string().get_string());
        }
        qualified = false;
    }

    if (membership->get_channel_index(peer_index) != NONE &&
        !m_session->m_channel_manager->channel_connected(m_session->channel_manager_owner(), membership->get_channel_index(peer_index)))
    {
        if (m_log_level >= _network_session_find_host_log_summary)
        {
            generate_event(_event_message, "networking:session:host-select: rejected peer %d because we are not connect to it", peer_index);
        }
        qualified = false;
    }

    if (!membership->has_peer_ever_been_established(peer_index))
    {
        if (m_log_level >= _network_session_find_host_log_summary)
        {
            generate_event(
                _event_message,
                "networking:session:host-select: rejected peer %d because it is not properly established, state=%s",
                peer_index,
                network_session_peer_state_get_string(membership->get_peer_connection_state(peer_index)));
        }
        qualified = false;
    }

    if (m_flags.test(_network_session_find_host_0) &&
        peer_index != membership->host_peer_index() &&
        working_data->ban_flags.test(static_cast<e_network_banhammer_ban_flags>(12)))
    {
        if (m_log_level >= _network_session_find_host_log_summary)
        {
            generate_event(
                _event_message,
                "networking:session:host-select: rejected peer %d from a speculative migration because it's banned from speculative migration input",
                peer_index);
        }
        if (get_network_configuration().host_selection.m_u8_0058)
        {
            host_undesirable = true;
        }
    }

    if (working_data->ban_flags.test(static_cast<e_network_banhammer_ban_flags>(3)))
    {
        if (m_log_level >= _network_session_find_host_log_summary)
        {
            generate_event(
                _event_message,
                "networking:session:host-select: rejected peer %d because its banflags %08X prohibits it from hosting",
                peer_index,
                *reinterpret_cast<unsigned short const *>(&working_data->ban_flags));
        }
        host_undesirable = true;
    }

    if (m_use_posse)
    {
        if (working_data->ban_flags.test(static_cast<e_network_banhammer_ban_flags>(2)))
        {
            if (m_log_level >= _network_session_find_host_log_summary)
            {
                generate_event(
                    _event_message,
                    "networking:session:host-select: rejected peer %d because its banflags %08X prohibits it from hosting in matchmaking",
                    peer_index,
                    *reinterpret_cast<unsigned short const *>(&working_data->ban_flags));
            }
            host_undesirable = true;
        }
        if (working_data->ban_flags.test(static_cast<e_network_banhammer_ban_flags>(5)))
        {
            if (m_log_level >= _network_session_find_host_log_summary)
            {
                generate_event(
                    _event_message,
                    "networking:session:host-select: rejected peer %d because its banflags %08X specify that it's a bad client",
                    peer_index,
                    *reinterpret_cast<unsigned short const *>(&working_data->ban_flags));
            }
            host_undesirable = true;
        }
        if (working_data->ban_flags.test(static_cast<e_network_banhammer_ban_flags>(6)))
        {
            if (m_log_level >= _network_session_find_host_log_summary)
            {
                generate_event(
                    _event_message,
                    "networking:session:host-select: rejected peer %d because its banflags %08X specify that it is known to disconnect/standby",
                    peer_index,
                    *reinterpret_cast<unsigned short const *>(&working_data->ban_flags));
            }
            host_undesirable = true;
        }
    }

    if (m_log_level >= _network_session_find_host_log_normal)
    {
        generate_event(
            _event_message,
            "networking:session:host-select: peer %d %s prohibited from being host (because of bans or disallow_mask).",
            peer_index,
            qualified ? "is not" : "is");
    }

    if (!qualified)
    {
        working_data->result_flags.set(_network_session_find_host_peer_result_flag_disallowed_or_banned, true);
    }

    if (host_undesirable)
    {
        working_data->result_flags.set(_network_session_find_host_peer_result_flag_undesirable_but_permitted, true);
        if (!m_flags.test(_network_session_find_host_leaving_bit))
        {
            working_data->result_flags.set(_network_session_find_host_peer_result_flag_disallowed_or_banned, true);
        }
    }
}

void c_host_selector::gather_peer_factors(long peer_index)
{
    c_network_session_membership const * membership = m_session->get_session_membership();
    s_network_session_peer const * peer = membership->get_peer(peer_index);
    unsigned char const * properties = (unsigned char const *)membership->get_peer(peer_index) + 0x30;
    s_network_quality_live const * quality = NULL;
    s_host_selection_peer_working_data * peer_data = &m_peer_data[peer_index];
    s_host_selection_configuration const * host_selection_config = &get_network_configuration().host_selection;
    s_host_selection_mode_configuration const * host_selection_mode_config = &host_selection_config->modes[m_selection_mode];

    if (((c_network_session_parameter_base const *)((unsigned char const *)m_session->get_session_parameters() + 0x5C198))->get_allowed())
    {
        quality = &(*((c_generic_network_session_parameter<s_static_array<s_network_quality_live, 16> > const *)((unsigned char const *)m_session->get_session_parameters() + 0x5C198))->get())[peer_index];
    }
    else
    {
        generate_event(_event_warning, "networking:networking:session:host-select: live peer quality session parameter not available, assuming all is well with live quality.  This should be rare.");
    }

    {
        c_flags<long, unsigned long, 16> connected_mask = (*(c_flags_no_init<long, unsigned long, 16> const *)(properties + 232) & m_valid_peers);
        if (membership->host_peer_index() == peer_index)
        {
            connected_mask &= ~m_preferred_peers;
        }

        peer_data->factors[_host_selection_factor_connectivity] = (float)connected_mask.count_set() / (float)m_valid_peers.count_set();
        peer_data->factors[_host_selection_factor_connectivity] = real_pin(peer_data->factors[_host_selection_factor_connectivity], 0.0f, 1.0f);
        peer_data->result_flags.set(_network_session_find_host_peer_result_flag_full_connectivity, connected_mask.count_set() == m_valid_peers.count_set());

        if (peer_index == membership->host_peer_index())
        {
            peer_data->factors[_host_selection_factor_is_existing_host] = 1.0f;
        }

        long good_bandwidth = m_minimum_peer_count * *(long const *)((unsigned char const *)host_selection_mode_config + 4);
        long great_bandwidth = m_minimum_peer_count * *(long const *)((unsigned char const *)host_selection_mode_config + 0);
        float unpinned_ratio = (float)*(long const *)(properties + 180) / (float)(good_bandwidth * 1024);
        float bandwidth_ratio = real_pin(unpinned_ratio, 0.0f, 5.0f);

        if (*(long const *)(properties + 180) >= great_bandwidth * 1024)
        {
            peer_data->factors[_host_selection_factor_estimated_bandwidth_meets_good_threshold] = 1.0f;
        }
        if (bandwidth_ratio >= 1.0f)
        {
            peer_data->factors[_host_selection_factor_estimated_bandwidth_meets_great_threshold] = 1.0f;
        }
        peer_data->factors[_host_selection_factor_estimated_bandwidth] = bandwidth_ratio;

        if (quality != NULL)
        {
            peer_data->factors[_host_selection_factor_congesting_below_good_threshold] =
                (float)((quality->m_current_upstream_congestion_bps > 0 && quality->m_current_upstream_congestion_bps < great_bandwidth * 1024) ? 1 : 0);
        }
        else
        {
            peer_data->factors[_host_selection_factor_congesting_below_good_threshold] = 0.0f;
        }

        if (quality != NULL)
        {
            peer_data->factors[_host_selection_factor_latency_meets_good_threshold] =
                (float)(quality->m_current_average_latency_ms <= (float)*(long const *)((unsigned char const *)host_selection_mode_config + 8) ? 1 : 0);
            peer_data->factors[_host_selection_factor_latency_meets_great_threshold] =
                (float)(quality->m_current_average_latency_ms <= (float)*(long const *)((unsigned char const *)host_selection_mode_config + 12) ? 1 : 0);
            peer_data->factors[_host_selection_factor_latency] = quality->m_current_average_latency_ms;
        }
        else
        {
            peer_data->factors[_host_selection_factor_latency_meets_good_threshold] = 1.0f;
            peer_data->factors[_host_selection_factor_latency_meets_great_threshold] = 0.0f;
            peer_data->factors[_host_selection_factor_latency] = 100.0f;
        }

        peer_data->factors[_host_selection_factor_estimated_latency] = (float)*(long const *)(properties + 192);

        if (quality != NULL)
        {
            peer_data->factors[_host_selection_factor_latency_variance_below_good_threshold] =
                (float)(quality->m_current_average_latency_variance_ms <= (float)*(long const *)((unsigned char const *)host_selection_mode_config + 16) ? 1 : 0);
            peer_data->factors[_host_selection_factor_latency_variance_below_great_threshold] =
                (float)(quality->m_current_average_latency_variance_ms <= (float)*(long const *)((unsigned char const *)host_selection_mode_config + 20) ? 1 : 0);
        }
        else
        {
            peer_data->factors[_host_selection_factor_latency_variance_below_good_threshold] = 1.0f;
            peer_data->factors[_host_selection_factor_latency_variance_below_great_threshold] = 0.0f;
        }

        peer_data->factors[_host_selection_factor_estimated_latency_variance_below_good_threshold] =
            (float)(*(long const *)(properties + 196) <= *(long const *)((unsigned char const *)host_selection_mode_config + 16) ? 1 : 0);
        peer_data->factors[_host_selection_factor_estimated_latency_variance_below_great_threshold] =
            (float)(*(long const *)(properties + 196) <= *(long const *)((unsigned char const *)host_selection_mode_config + 20) ? 1 : 0);

        if (quality != NULL)
        {
            peer_data->factors[static_cast<e_host_selection_factor>(14)] = quality->m_current_average_packet_loss_pct;
            long channel_index = membership->get_channel_index(peer_index);
            if (channel_index != NONE &&
                m_session->m_channel_manager->channel_connected(m_session->channel_manager_owner(), channel_index))
            {
                s_host_selection_configuration const * host_selection_config_2 = &get_network_configuration().host_selection;
                s_network_managed_channel_status status;
                m_session->m_channel_manager->get_channel_status(channel_index, &status);
                if (m_lowest_channel_packet_loss_pct >= *(float const *)((unsigned char const *)&status + 80) * *(float const *)((unsigned char const *)host_selection_config_2 + 72))
                {
                }
                else
                {
                    peer_data->factors[static_cast<e_host_selection_factor>(14)] =
                        real_max(quality->m_current_average_packet_loss_pct, *(float const *)((unsigned char const *)&status + 80));
                }
            }
        }
        else
        {
            peer_data->factors[static_cast<e_host_selection_factor>(14)] = 0.0f;
        }

        peer_data->factors[static_cast<e_host_selection_factor>(15)] = *(float const *)(properties + 200);
        peer_data->factors[static_cast<e_host_selection_factor>(16)] = *(float const *)(properties + 188);
        peer_data->factors[static_cast<e_host_selection_factor>(17)] = (float)*(long const *)((unsigned char const *)peer + 352);

        if (m_session->does_peer_have_gamestate(peer_index))
        {
            peer_data->factors[static_cast<e_host_selection_factor>(18)] = 1.0f;
        }
        if (*(long const *)(properties + 216) == 1)
        {
            peer_data->factors[static_cast<e_host_selection_factor>(19)] = 1.0f;
        }

        peer_data->factors[static_cast<e_host_selection_factor>(20)] = *(float const *)(properties + 208) / 100.0f;
        peer_data->factors[static_cast<e_host_selection_factor>(21)] = *(float const *)(properties + 212) / 100.0f;
        peer_data->factors[static_cast<e_host_selection_factor>(22)] = *(float const *)(properties + 204) / 100.0f;
    }
}

void c_host_selector::test_peer_requirements(long peer_index)
{
    s_host_selection_configuration * host_selection_config = &get_network_configuration().host_selection;
    s_host_selection_mode_configuration * host_selection_mode_config = &host_selection_config->modes[m_selection_mode];
    s_host_selection_peer_working_data * peer_data = &m_peer_data[peer_index];

    for (e_host_selection_factor factor = static_cast<e_host_selection_factor>(0);
        factor < k_host_selection_factor_count;
        factor++)
    {
        if (m_active_factors.test(factor))
        {
            bool meets_requirement = false;
            if (factor_correlates_with_quality(factor))
            {
                meets_requirement = (peer_data->factors[factor] >= ((float const *)((unsigned char const *)host_selection_mode_config + 24))[factor]);
            }
            else
            {
                meets_requirement = (peer_data->factors[factor] <= ((float const *)((unsigned char const *)host_selection_mode_config + 24))[factor]);
            }
            peer_data->met_requirements.set(factor, meets_requirement);

            if (m_log_level >= _network_session_find_host_log_normal)
            {
                generate_event(
                    _event_message,
                    "networking:session:host-select: peer %d %s requirement for %s, with a value of %.2f vs. a requirement of %.2f",
                    peer_index,
                    meets_requirement ? "meets" : "doesn't meet",
                    c_enum<e_host_selection_factor, unsigned char, 0, k_host_selection_factor_count, s_host_selection_factor_string_resolver>(factor).to_string().get_string(),
                    peer_data->factors[factor],
                    ((float const *)((unsigned char const *)host_selection_mode_config + 24))[factor]);
            }
        }
    }

    if (m_log_level >= _network_session_find_host_log_normal)
    {
        generate_event(
            _event_message,
            "networking:session:host-select: peer %d meets %d/%d requirements.",
            peer_index,
            peer_data->met_requirements.count_set(),
            m_active_factors.count_set());
    }
}

void c_host_selector::evaluate_peer_quality(long peer_index)
{
    s_host_selection_configuration * host_selection_config = &get_network_configuration().host_selection;
    s_host_selection_mode_configuration * host_selection_mode_config = &host_selection_config->modes[m_selection_mode];
    s_host_selection_peer_working_data * peer_data = &m_peer_data[peer_index];

    assert_tag_debug_untracked_jul_11_2011(1102, peer_data->quality == 0.0f);

    for (e_host_selection_factor factor = static_cast<e_host_selection_factor>(0);
        factor < k_host_selection_factor_count;
        factor++)
    {
        peer_data->quality += peer_data->factors[factor] * host_selection_mode_config->weights[factor];
    }

    if (peer_data->ban_flags.test(static_cast<e_network_banhammer_ban_flags>(4)))
    {
        peer_data->quality -= host_selection_config->m_f32_0050;
        if (m_log_level >= _network_session_find_host_log_summary)
        {
            generate_event(
                _event_message,
                "networking:session:host-select: peer %d's quality reduced by %.1f due to reduced-hosting-chance ban.",
                peer_index,
                host_selection_config->m_f32_0050);
        }
    }

    if (m_log_level >= _network_session_find_host_log_normal)
    {
        c_static_string<256> quality_string;
        for (e_host_selection_factor factor = static_cast<e_host_selection_factor>(0);
            factor < k_host_selection_factor_count;
            factor++)
        {
            if (factor % 5 == 0 && factor > 0)
            {
                generate_event(_event_message, "networking:session:host-select: qual: %s", quality_string.get_string());
                quality_string.clear();
            }
            quality_string.append_print(
                "%9s/%6.3f*%8.2f + ",
                host_selection_factor_get_short_name(factor),
                peer_data->factors[factor],
                host_selection_mode_config->weights[factor]);
        }
        generate_event(_event_message, "networking:session:host-select: qual: %s", quality_string.get_string());
        generate_event(_event_message, "networking:session:host-select: peer %d has a quality of %.1f.", peer_index, peer_data->quality);
    }
}

bool c_host_selector::qsort_compare_peers(long a, long b, void const * context)
{
    long peer_a = a;
    long peer_b = b;
    c_host_selector * host_select = const_cast<c_host_selector *>(static_cast<c_host_selector const *>(context));
    bool swap = false;

    if (peer_a == NONE && peer_b != NONE)
    {
        swap = true;
    }
    else if (peer_a != NONE && peer_b == NONE)
    {
    }
    else if (peer_a == NONE && peer_b == NONE)
    {
    }
    else if (!host_select->m_peer_data[peer_a].result_flags.test(_network_session_find_host_peer_result_flag_disallowed_or_banned) &&
        host_select->m_peer_data[peer_b].result_flags.test(_network_session_find_host_peer_result_flag_disallowed_or_banned))
    {
    }
    else if (host_select->m_peer_data[peer_a].result_flags.test(_network_session_find_host_peer_result_flag_disallowed_or_banned) &&
        !host_select->m_peer_data[peer_b].result_flags.test(_network_session_find_host_peer_result_flag_disallowed_or_banned))
    {
        swap = true;
    }
    else if (host_select->m_peer_data[peer_a].result_flags.test(_network_session_find_host_peer_result_flag_disallowed_or_banned) &&
        host_select->m_peer_data[peer_b].result_flags.test(_network_session_find_host_peer_result_flag_disallowed_or_banned))
    {
    }
    else if (!host_select->m_peer_data[peer_a].result_flags.test(_network_session_find_host_peer_result_flag_undesirable_but_permitted) &&
        host_select->m_peer_data[peer_b].result_flags.test(_network_session_find_host_peer_result_flag_undesirable_but_permitted))
    {
    }
    else if (host_select->m_peer_data[peer_a].result_flags.test(_network_session_find_host_peer_result_flag_undesirable_but_permitted) &&
        !host_select->m_peer_data[peer_b].result_flags.test(_network_session_find_host_peer_result_flag_undesirable_but_permitted))
    {
        swap = true;
    }
    else if (host_select->m_peer_data[peer_a].met_requirements.count_set() > host_select->m_peer_data[peer_b].met_requirements.count_set())
    {
    }
    else if (host_select->m_peer_data[peer_b].met_requirements.count_set() > host_select->m_peer_data[peer_a].met_requirements.count_set())
    {
        swap = true;
    }
    else
    {
        s_host_selection_configuration * host_selection_config = &get_network_configuration().host_selection;
        s_host_selection_mode_configuration * host_selection_mode_config = &host_selection_config->modes[host_select->m_selection_mode];
        bool strict_differs = false;

        for (long index = 0; index < k_host_selection_factor_count; index++)
        {
            e_host_selection_factor factor = host_select->m_sorted_factors[index];
            if (host_selection_mode_config->sort_order[factor] == NONE)
            {
                break;
            }
            else
            {
                float delta = host_select->m_peer_data[peer_a].factors[factor] - host_select->m_peer_data[peer_b].factors[factor];
                bool a_worse = delta > 0.0f;
                if (!factor_correlates_with_quality(factor))
                {
                    a_worse = !a_worse;
                }
                if (fabs(delta - 0.0f) < k_real_epsilon)
                {
                }
                else
                {
                    if (a_worse)
                    {
                        strict_differs = true;
                    }
                    else
                    {
                        swap = true;
                        strict_differs = true;
                    }
                }
            }
            if (strict_differs)
            {
                break;
            }
        }

        if (!strict_differs)
        {
            float quality_delta = host_select->m_peer_data[peer_a].quality - host_select->m_peer_data[peer_b].quality;
            if (fabs(quality_delta - 0.0f) < k_real_epsilon)
            {
            }
            else if (quality_delta > 0.0f)
            {
            }
            else
            {
                swap = true;
            }
        }
    }

    return swap;
}

bool c_host_selector::qsort_compare_strict_sort_elements(long a, long b, void const * context)
{
    long first = a;
    long second = b;
    s_host_selection_mode_configuration const * mode_config = static_cast<s_host_selection_mode_configuration const *>(context);
    bool swap = false;

    if (mode_config->sort_order[first] == NONE && !(mode_config->sort_order[second] == NONE))
    {
        swap = true;
    }
    else if (!(mode_config->sort_order[first] == NONE) && mode_config->sort_order[second] == NONE)
    {
    }
    else if (mode_config->sort_order[first] == NONE && mode_config->sort_order[second] == NONE)
    {
    }
    else if (mode_config->sort_order[first] <= mode_config->sort_order[second])
    {
    }
    else
    {
        swap = true;
    }

    return swap;
}

void c_host_selector::sort(void)
{
    for (long peer_index = 0; peer_index < 16; peer_index++)
    {
        if (m_peer_data[peer_index].valid)
        {
            m_sorted_peer_indices[peer_index] = peer_index;
        }
        else
        {
            m_sorted_peer_indices[peer_index] = NONE;
        }
    }

    qsort_4byte(m_sorted_peer_indices.get_elements(), 16, qsort_compare_peers, this);
}

void c_host_selector::build_results(s_network_session_find_host_results * results)
{
    memset(results, 0, sizeof(s_network_session_find_host_results));

    for (long index = 0; index < 16; index++)
    {
        if (m_sorted_peer_indices[index] != NONE)
        {
            s_network_session_find_host_per_peer_result * result = results->per_peer_results.get(results->per_peer_results.push());
            result->peer_index = m_sorted_peer_indices[index];
            result->requirements_met_count = m_peer_data[result->peer_index].met_requirements.count_set();
            result->quality = m_peer_data[result->peer_index].quality;
            result->result_flags = m_peer_data[result->peer_index].result_flags;

            if (m_log_level >= _network_session_find_host_log_normal)
            {
                generate_event(
                    _event_message,
                    "networking:session:host-select: Results, rank %d is peer %d, requirements met %d, quality %.1f, flags %s",
                    index,
                    result->peer_index,
                    result->requirements_met_count,
                    result->quality,
                    result->result_flags.to_string().get_string());
            }
        }
    }

    results->active_factor_count = m_active_factors.count_set();
}
