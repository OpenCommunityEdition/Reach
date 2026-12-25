/* ---------- headers */

#include "omaha\networking\session\network_session_security.h"

#include "baselib\system_time_xenon.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_events.h"
#include "omaha\cseries\cseries_security_xenon.h"
#include "omaha\game\player_control.h"
#include "omaha\interface\damaged_media.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\messages\network_message_gateway.h"
#include "omaha\networking\messages\network_message_queue.h"
#include "omaha\networking\messages\network_messages_session_parameters.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include <string.h>

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_security.cpp"

/* ---------- constants */

char const * k_security_challenge_failure_responses[k_security_challenge_failure_response_type_count] =
{
    "report",
    "disconnect",
    "dirty_disk",
    "machine_file",
    "assert",
};

/* ---------- definitions */

struct s_network_session_security_globals
{
    bool disable_challenges;
    c_flags<long, unsigned char, k_security_challenge_failure_response_type_count> override_response_flags;
    s_static_array<s_security_challenge_failure_response_configuration, k_security_challenge_failure_response_type_count> override_responses;
    bool challenge_force_fail;
    bool challenge_failure_on_timeout;
    unsigned long next_challenge_time;
    long failure_cache_count;
    s_static_array<s_transport_unique_identifier, k_network_session_security_failure_cache_size> failure_cache;
};

/* ---------- globals */

s_network_session_security_globals g_network_session_security_globals;

/* ---------- public code */

void network_session_security_set_challenge_response(char const * response_string, bool enabled, long max_failures)
{
    bool found = false;
    for (long response_type = 0; response_type < k_security_challenge_failure_response_type_count; response_type++)
    {
        if (strncmp(response_string, k_security_challenge_failure_responses[response_type], 32) == 0)
        {
            g_network_session_security_globals.override_response_flags.set(response_type, true);
            g_network_session_security_globals.override_responses[response_type].enabled = enabled;
            g_network_session_security_globals.override_responses[response_type].max_failures = max_failures;
            found = true;
        }
    }

    if (!found)
    {
        generate_event(_event_warning, "networking:security: failed to set challenge resonse override for %s", response_string);
    }
    else
    {
        generate_event(_event_warning, "networking:security: set challenge response override for %s", response_string);
    }
}

void network_session_security_set_challenge_failure_on_timeout(bool failure_on_timeout)
{
    g_network_session_security_globals.challenge_failure_on_timeout = failure_on_timeout;
}

void network_session_security_set_challenge_force_fail(bool force_fail)
{
    g_network_session_security_globals.challenge_force_fail = force_fail;
}

void network_session_security_disable_challenges(bool disable)
{
    g_network_session_security_globals.disable_challenges = disable;
}

c_network_session_security::c_network_session_security(void)
{
    initialize(NULL);
}

c_network_session_security::s_security_data::s_security_data(void)
{
}

c_network_session_security::s_security_challenge_data::s_security_challenge_data(void) :
    flags()
{
}

void c_network_session_security::initialize(c_network_session * session)
{
    memset(&m_data, 0, sizeof(m_data));
    m_data.challenge_data.initialize();
    m_session = session;
}

void c_network_session_security::s_security_challenge_data::initialize(void)
{
    memset(this, 0, sizeof(*this));
    peer_index = NONE;
}

void c_network_session_security::update(void)
{
    bool issues_challenges = network_life_cycle_session_issues_security_challenges(m_session);
    bool updated = false;

    if (issues_challenges && g_network_session_security_globals.disable_challenges)
    {
        issues_challenges = false;
    }

    if (issues_challenges)
    {
        e_network_session_state local_state = m_session->current_local_state();
        bool state_ready = false;

        if (local_state == _network_session_state_election)
        {
            notify_election_in_progress();
        }
        else if (local_state == _network_session_state_host_established || local_state == _network_session_state_peer_established)
        {
            state_ready = true;
        }

        if (state_ready)
        {
            synchronize_peer_data_with_session_membership();

            switch (get_state())
            {
            case _security_state_idle:
                update_idle();
                break;

            case _security_state_challenging:
                update_challenge();
                break;
            }

            updated = true;
        }
    }

    if (!updated && get_state() == _security_state_challenging)
    {
        stop_challenge(_security_challenge_result_session_unstable);
    }

    if (!issues_challenges)
    {
        initialize(m_session);
    }
}

void c_network_session_security::synchronize_peer_data_with_session_membership(void)
{
    c_network_session_membership const * membership = m_session->get_session_membership();

    for (long peer_index = 0; peer_index < 16; peer_index++)
    {
        s_security_peer_data * security_peer = &m_data.peer_data[peer_index];
        bool remove_peer = false;
        bool add_peer = false;

        if (!membership->is_peer_valid(peer_index))
        {
            if (security_peer->flags.test(_security_peer_valid_bit))
            {
                remove_peer = true;
            }
        }
        else if (!security_peer->flags.test(_security_peer_valid_bit))
        {
            add_peer = true;
        }
        else
        {
            s_transport_unique_identifier membership_identifier;
            membership->get_peer_unique_identifier(peer_index, &membership_identifier);
            if (!transport_unique_identifier_compare(&membership_identifier, &m_data.peer_data[peer_index].identifier))
            {
                remove_peer = true;
                add_peer = true;
            }
        }

        if (remove_peer)
        {
            assert_tag_debug_untracked_jul_11_2011(270, security_peer->flags.test(_security_peer_valid_bit));
            generate_event(_event_message, "networking:session:security: [%s] removing tracking of peer %d", m_session->get_id_string(), peer_index);
            memset(security_peer, 0, sizeof(*security_peer));
        }

        if (add_peer)
        {
            assert_tag_debug_untracked_jul_11_2011(281, !security_peer->flags.test(_security_peer_valid_bit));
            generate_event(_event_message, "networking:session:security: [%s] added tracking of peer %d", m_session->get_id_string(), peer_index);
            membership->get_peer_unique_identifier(peer_index, &security_peer->identifier);
            security_peer->flags.set(_security_peer_valid_bit, true);
        }

        if (security_peer->flags.test(_security_peer_valid_bit))
        {
            bool is_host = (membership->host_peer_index() == peer_index);
            bool was_host = security_peer->flags.test(_security_peer_host_bit);

            if (is_host != was_host)
            {
                notify_host_changed(is_host, peer_index);
            }
            security_peer->flags.set(_security_peer_host_bit, is_host);
        }
    }
}

void c_network_session_security::handle_challenge_failure(void)
{
    assert_tag_debug_untracked_jul_11_2011(312, get_state() == _security_state_challenging);

    bool found = false;
    for (long cache_index = 0; cache_index < g_network_session_security_globals.failure_cache_count; cache_index++)
    {
        if (transport_unique_identifier_compare(&g_network_session_security_globals.failure_cache[cache_index], &m_data.challenge_data.identifier))
        {
            found = true;
            break;
        }
    }

    if (!found && g_network_session_security_globals.failure_cache_count < g_network_session_security_globals.failure_cache.get_count())
    {
        generate_event(
            _event_message,
            "networking:session:security: [%s] added identifier %s to failure cache",
            m_session->get_id_string(),
            transport_unique_identifier_get_string(&m_data.challenge_data.identifier));
        g_network_session_security_globals.failure_cache[g_network_session_security_globals.failure_cache_count] = m_data.challenge_data.identifier;
        g_network_session_security_globals.failure_cache_count++;
    }

    {
        s_security_challenge_failure_response_configuration const * response_report = NULL;
        response_report = &get_network_configuration().banhammer.m_security_challenge_failure_responses[_security_challenge_failure_response_type_report];
        if (g_network_session_security_globals.override_response_flags.test(_security_challenge_failure_response_type_report))
        {
            response_report = &g_network_session_security_globals.override_responses[_security_challenge_failure_response_type_report];
        }
        if (should_trigger_response(response_report))
        {
            handle_challenge_failure_response_report();
        }
    }

    {
        s_security_challenge_failure_response_configuration const * response_disconnect = NULL;
        response_disconnect = &get_network_configuration().banhammer.m_security_challenge_failure_responses[_security_challenge_failure_response_type_disconnect];
        if (g_network_session_security_globals.override_response_flags.test(_security_challenge_failure_response_type_disconnect))
        {
            response_disconnect = &g_network_session_security_globals.override_responses[_security_challenge_failure_response_type_disconnect];
        }
        if (should_trigger_response(response_disconnect))
        {
            handle_challenge_failure_response_disconnect();
        }
    }

    {
        s_security_challenge_failure_response_configuration const * response_dirty_disk = NULL;
        response_dirty_disk = &get_network_configuration().banhammer.m_security_challenge_failure_responses[_security_challenge_failure_response_type_dirty_disk];
        if (g_network_session_security_globals.override_response_flags.test(_security_challenge_failure_response_type_dirty_disk))
        {
            response_dirty_disk = &g_network_session_security_globals.override_responses[_security_challenge_failure_response_type_dirty_disk];
        }
        if (should_trigger_response(response_dirty_disk))
        {
            handle_challenge_failure_response_dirty_disk();
        }
    }

    {
        s_security_challenge_failure_response_configuration const * response_machine_file = NULL;
        response_machine_file = &get_network_configuration().banhammer.m_security_challenge_failure_responses[_security_challenge_failure_response_type_machine_file];
        if (g_network_session_security_globals.override_response_flags.test(_security_challenge_failure_response_type_machine_file))
        {
            response_machine_file = &g_network_session_security_globals.override_responses[_security_challenge_failure_response_type_machine_file];
        }
        if (should_trigger_response(response_machine_file))
        {
            handle_challenge_failure_response_machine_file();
        }
    }

    {
        s_security_challenge_failure_response_configuration const * response_assert = NULL;
        response_assert = &get_network_configuration().banhammer.m_security_challenge_failure_responses[_security_challenge_failure_response_type_assert];
        if (g_network_session_security_globals.override_response_flags.test(_security_challenge_failure_response_type_assert))
        {
            response_assert = &g_network_session_security_globals.override_responses[_security_challenge_failure_response_type_assert];
        }
        if (should_trigger_response(response_assert))
        {
            handle_challenge_failure_response_assert();
        }
    }
}

void c_network_session_security::handle_challenge_failure_response_report(void)
{
    c_flags<e_network_banhammer_cheat_flags, unsigned char, k_network_banhammer_cheat_flag_count> cheat_flags;
    generate_event(_event_warning, "networking:session:security: [%s] reporting ourselves as a cheater to the banhammer", m_session->get_id_string());
    cheat_flags.set(_network_banhammer_cheat_flag_5, true);
    network_banhammer_local_box_caught_cheating(cheat_flags);
}

void c_network_session_security::handle_challenge_failure_response_disconnect(void)
{
    if (m_session->is_host())
    {
        generate_event(_event_warning, "networking:session:security: [%s] handling disconnect as host, booting peer %d", m_session->get_id_string(), m_data.challenge_data.peer_index);
        m_session->boot_peer_for_security_failure(m_data.challenge_data.peer_index);
    }
    else
    {
        generate_event(_event_warning, "networking:session:security: [%s] handling disconnect as client, disbanding", m_session->get_id_string(), m_data.challenge_data.peer_index);
        m_session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
    }
}

void c_network_session_security::handle_challenge_failure_response_dirty_disk(void)
{
    generate_event(_event_warning, "networking:session:security: [%s] popping dirty disk!", m_session->get_id_string());
    damaged_media_halt_and_display_error("session security failure");
}

void c_network_session_security::handle_challenge_failure_response_machine_file(void)
{
    generate_event(_event_warning, "networking:session:security: [%s] setting bits in out machine file", m_session->get_id_string());
    network_bandwidth_record_badness(_badness_type_cheating, true, 1, _network_quality_context_none, "security challenge failure");
}

void c_network_session_security::handle_challenge_failure_response_assert(void)
{
    generate_event(_event_warning, "networking:session:security: [%s] crashing!", m_session->get_id_string());
    halt_tag_debug_untracked_jul_11_2011(526, "failed security challenge");
}

void c_network_session_security::set_state(e_security_state state)
{
    char const * state_strings[k_security_state_count] =
    {
        "idle",
        "challenging",
    };

    assert_tag_debug_untracked_jul_11_2011(540, state != m_data.state);
    generate_event(_event_message, "networking:session:security: [%s] moving to state %s", m_session->get_id_string(), state_strings[state]);
    m_data.state = state;
}

void c_network_session_security::notify_host_changed(bool became_host, long peer_index)
{
    generate_event(
        _event_message,
        "networking:session:security: [%s] handling host ownership change [%d -> %s]",
        m_session->get_id_string(),
        peer_index,
        became_host ? "BECAME HOST" : "NO LONGER HOST");
    notify_election_in_progress();
}

void c_network_session_security::notify_election_in_progress(void)
{
    g_network_session_security_globals.next_challenge_time = network_time_get() + get_network_configuration().banhammer.m_security_challenge_election_delay_msec;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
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

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return (long)(end_time - start_time);
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

c_network_session_security::e_security_state c_network_session_security::get_state(void) const
{
    return m_data.state;
}

bool c_network_session_security::challenge_result_is_failure(e_security_challenge_result result) const
{
    bool is_failure = false;

    switch (result)
    {
    case _security_challenge_result_failure_timeout:
    case _security_challenge_result_failure_checksum:
    case _security_challenge_result_failure_salt_mismatch:
        is_failure = true;
        break;
    }

    return is_failure;
}

bool c_network_session_security::challenge_result_is_success(e_security_challenge_result result) const
{
    return result == _security_challenge_result_succeeded;
}

bool c_network_session_security::should_trigger_response(s_security_challenge_failure_response_configuration const * configuration)
{
    bool result = false;
    if (configuration->enabled && g_network_session_security_globals.failure_cache_count >= configuration->max_failures)
    {
        result = true;
    }
    return result;
}

bool c_network_session_security::should_issue_challenge_to_peer(long peer_index) const
{
    bool timing_ok = false;
    bool channel_available = false;
    s_security_peer_data const * peer = &m_data.peer_data[peer_index];
    c_network_session_membership const * membership = m_session->get_session_membership();

    assert_tag_debug_untracked_jul_11_2011(627, get_state() == _security_state_idle);

    if (peer->flags.test(_security_peer_valid_bit))
    {
        if (peer_index == membership->local_peer_index())
        {
        }
        else
        {
            long base_delay = get_network_configuration().banhammer.m_security_challenge_base_delay_msec;
            e_life_cycle_session_type session_type = network_life_cycle_get_session_type(m_session);
            assert_tag_debug_untracked_jul_11_2011(646, session_type != k_life_cycle_session_type_none);

            base_delay += session_type * get_network_configuration().banhammer.m_security_challenge_session_type_delay_msec;

            if (!m_session->is_host())
            {
                base_delay += get_network_configuration().banhammer.m_security_challenge_client_backoff_per_peer_msec
                    + get_network_configuration().banhammer.m_security_challenge_client_backoff_per_peer_msec * m_session->get_session_membership()->local_peer_index();
            }

            if (!peer->flags.test(_security_peer_challenged_bit))
            {
                base_delay += get_network_configuration().banhammer.m_security_challenge_peer_backoff_msec;
                if (network_time_since(g_network_session_security_globals.next_challenge_time) > base_delay)
                {
                    timing_ok = true;
                }
            }
            else
            {
                long rechallenge_msec = get_network_configuration().banhammer.m_security_challenge_peer_rechallenge_msec;
                if (rechallenge_msec > 0)
                {
                    base_delay += rechallenge_msec;
                    if (network_time_since(peer->last_challenge_time) > base_delay)
                    {
                        timing_ok = true;
                    }
                }
            }
        }
    }

    if (timing_ok && membership->is_peer_established(peer_index))
    {
        c_network_channel_manager * channel_manager = m_session->get_channel_manager();
        long channel_index = m_session->get_peer_channel_index(peer_index);
        if (channel_index != NONE)
        {
            bool channel_connected = channel_manager->channel_connected(m_session->channel_manager_owner(), channel_index);
            bool channel_backlogged = channel_manager->channel_backlogged(m_session->channel_manager_owner(), channel_index, _network_message_type_security, false);
            if (channel_connected && !channel_backlogged)
            {
                channel_available = true;
            }
        }
    }

    return timing_ok && channel_available;
}

bool c_network_session_security::handle_message(long peer_index, s_network_message_security const * message)
{
    bool handled = false;
    switch (message->type)
    {
    case _network_message_security_challenge:
        handled = handle_challenge(peer_index, message);
        break;

    case _network_message_security_response:
        handled = handle_response(peer_index, message);
        break;
    }
    return handled;
}

void c_network_session_security::notify_connection_lost_to_peer(long peer_index)
{
    assert_tag_debug_untracked_jul_11_2011(749, m_session->is_host());

    if (get_state() == _security_state_challenging && m_data.challenge_data.peer_index == peer_index)
    {
        generate_event(_event_message, "networking:session:security: [%s] notified that our connection to a peer we were challenging (peer %d) has been lost", m_session->get_id_string());
        stop_challenge(_security_challenge_result_lost_connection);
    }
}

bool c_network_session_security::handle_challenge(long peer_index, s_network_message_security const * message)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(769, message->type == _network_message_security_challenge);

    generate_event(
        _event_message,
        "networking:session:security: [%s] we have been challenged by peer %d [salt %I64x]",
        m_session->get_id_string(),
        peer_index,
        *(unsigned __int64 const *)message->salt);

    if (!m_session->established_or_electing())
    {
        generate_event(
            _event_message,
            "networking:session:security: [%s] we have been challenged by peer %d, but we are not established or electing",
            m_session->get_id_string(),
            peer_index);
    }
    else
    {
        s_network_message_security response;
        memset(&response, 0, sizeof(response));

        if (!m_session->get_session_id(&response.session_id))
        {
            generate_event(
                _event_error,
                "networking:session:security: [%s] we have been challenged by peer %d, but we can't get our session id?",
                m_session->get_id_string(),
                peer_index);
        }
        else
        {
            response.challenging_peer_index = peer_index;
            response.challenged_peer_index = m_session->get_session_membership()->local_peer_index();
            response.type = _network_message_security_response;
            memcpy(response.salt, message->salt, sizeof(response.salt));

            s_security_title_hash expected_hash;
            security_generate_title_hash(response.salt, sizeof(response.salt), false, &expected_hash);
            *(s_security_title_hash *)response.hash = expected_hash;

            if (g_network_session_security_globals.challenge_force_fail)
            {
                transport_secure_random(sizeof(response.hash), response.hash);
            }

            c_network_channel_manager * channel_manager = m_session->get_channel_manager();
            long channel_index = m_session->get_peer_channel_index(peer_index);
            if (channel_index == NONE)
            {
                generate_event(
                    _event_error,
                    "networking:session:security: [%s] handle challenge failed to get peer channel index for peer %d",
                    m_session->get_id_string(),
                    peer_index);
            }
            else if (!channel_manager->channel_send_message(
                m_session->channel_manager_owner(),
                channel_index,
                0,
                false,
                _network_message_type_security,
                sizeof(response),
                &response))
            {
                generate_event(
                    _event_error,
                    "networking:session:security: [%s] handle challenge failed to send message for peer %d",
                    m_session->get_id_string(),
                    peer_index);
            }
            else
            {
                generate_event(
                    _event_message,
                    "networking:session:security: [%s] sent challenge response to peer %d [salt %I64x hash %I64x]",
                    m_session->get_id_string(),
                    peer_index,
                    *(unsigned __int64 const *)response.salt,
                    *(unsigned __int64 const *)response.hash);
            }
        }
    }

    result = true;
    return result;
}

bool c_network_session_security::handle_response(long peer_index, s_network_message_security const * message)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(870, message->type == _network_message_security_response);

    generate_event(
        _event_message,
        "networking:session:security: [%s] received a challenge response from peer %d [salt %I64x hash %I64x]",
        m_session->get_id_string(),
        peer_index,
        *(unsigned __int64 const *)message->salt,
        *(unsigned __int64 const *)message->hash);

    if (!m_session->established_or_electing())
    {
        generate_event(
            _event_warning,
            "networking:session:security: [%s] received a challenge response from peer %d, but we are not established or electing",
            m_session->get_id_string(),
            peer_index);
    }
    else if (get_state() != _security_state_challenging)
    {
        generate_event(
            _event_warning,
            "networking:session:security: [%s] received a challenge response from peer %d, but we are not challengine",
            m_session->get_id_string(),
            peer_index);
    }
    else if (m_data.challenge_data.peer_index != peer_index)
    {
        generate_event(
            _event_warning,
            "networking:session:security: [%s] received a challenge response from peer %d, but we are not challenging him [%d is our target]",
            m_session->get_id_string(),
            peer_index,
            m_data.challenge_data.peer_index);
    }
    else if (memcmp(message->salt, m_data.challenge_data.salt, sizeof(message->salt)) != 0)
    {
        generate_event(
            _event_critical,
            "networking:session:security: [%s] received a challenge response from peer %d, but has a mismatched salt!",
            m_session->get_id_string(),
            peer_index);
        stop_challenge(_security_challenge_result_failure_salt_mismatch);
    }
    else
    {
        s_security_title_hash expected_hash;
        security_generate_title_hash(m_data.challenge_data.salt, sizeof(m_data.challenge_data.salt), false, &expected_hash);
        if (memcmp(expected_hash.data, message->hash, sizeof(message->hash)) != 0)
        {
            generate_event(
                _event_critical,
                "networking:session:security: [%s] received a challenge response from peer %d, but has a mismatched hash!",
                m_session->get_id_string(),
                peer_index);
            stop_challenge(_security_challenge_result_failure_checksum);
        }
        else
        {
            generate_event(
                _event_message,
                "networking:session:security: [%s] received a challenge response from peer %d, hash matches",
                m_session->get_id_string(),
                peer_index);
            stop_challenge(_security_challenge_result_succeeded);
        }
    }

    result = true;
    return result;
}

void c_network_session_security::update_idle(void)
{
    long target_peer_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(944, get_state() == _security_state_idle);

    if (m_session->is_host())
    {
        for (long peer_index = 0; peer_index < 16; peer_index++)
        {
            if (should_issue_challenge_to_peer(peer_index))
            {
                target_peer_index = peer_index;
                break;
            }
        }
    }
    else
    {
        long host_peer_index = m_session->get_session_membership()->host_peer_index();
        s_security_peer_data const * security_peer = &m_data.peer_data[host_peer_index];
        assert_tag_debug_untracked_jul_11_2011(964, security_peer->flags.test(_security_peer_valid_bit));
        assert_tag_debug_untracked_jul_11_2011(965, security_peer->flags.test(_security_peer_host_bit));

        if (should_issue_challenge_to_peer(host_peer_index))
        {
            target_peer_index = host_peer_index;
        }
    }

    if (target_peer_index != NONE)
    {
        start_challenge(target_peer_index);
    }
}

void c_network_session_security::start_challenge(long peer_index)
{
    assert_tag_debug_untracked_jul_11_2011(984, get_state() == _security_state_idle);
    assert_tag_debug_untracked_jul_11_2011(985, m_data.peer_data[peer_index].flags.test(_security_peer_valid_bit));

    generate_event(_event_message, "networking:session:security: [%s] attempting to start a challenge to peer %d", m_session->get_id_string(), peer_index);

    m_data.challenge_data.initialize();

    {
        s_network_message_security challenge;
        memset(&challenge, 0, sizeof(challenge));
        challenge.challenging_peer_index = m_session->get_session_membership()->local_peer_index();
        challenge.challenged_peer_index = peer_index;
        challenge.type = _network_message_security_challenge;
        transport_secure_random(sizeof(challenge.salt), challenge.salt);

        if (m_session->get_session_id(&challenge.session_id))
        {
            c_network_channel_manager * channel_manager = m_session->get_channel_manager();
            long channel_index = m_session->get_peer_channel_index(peer_index);
            if (channel_manager->channel_send_message(
                m_session->channel_manager_owner(),
                channel_index,
                0,
                false,
                _network_message_type_security,
                sizeof(challenge),
                &challenge))
            {
                generate_event(
                    _event_message,
                    "networking:session:security: [%s] sent a challenge to peer %d [salt %I64x]",
                    m_session->get_id_string(),
                    peer_index,
                    *(unsigned __int64 const *)challenge.salt);

                m_data.challenge_data.peer_index = peer_index;
                m_data.challenge_data.identifier = m_data.peer_data[peer_index].identifier;
                memcpy(m_data.challenge_data.salt, challenge.salt, sizeof(m_data.challenge_data.salt));
                m_data.challenge_data.flags.set(_security_challenge_host_bit, m_session->is_host());
                m_data.challenge_data.client_connection_identifier = m_session->get_connection_identifier();
                m_data.peer_data[peer_index].flags.set(_security_peer_challenged_bit, true);
                m_data.peer_data[peer_index].last_challenge_time = network_time_get();
                g_network_session_security_globals.next_challenge_time = network_time_get();
                set_state(_security_state_challenging);
            }
        }
    }
}

void c_network_session_security::update_challenge(void)
{
    assert_tag_debug_untracked_jul_11_2011(1057, get_state() == _security_state_challenging);

    bool interrupted = false;
    if (m_session->is_host() != m_data.challenge_data.flags.test(_security_challenge_host_bit))
    {
        generate_event(
            _event_message,
            "networking:session:security: [%s] we have a challenge in progress, but our local state changed [local %s != challenge %s]",
            m_session->get_id_string(),
            m_session->is_host() ? "HOST" : "CLIENT",
            m_data.challenge_data.flags.test(_security_challenge_host_bit) ? "HOST" : "CLIENT");
        interrupted = true;
    }
    else if (!m_session->is_host() && m_session->get_connection_identifier() != m_data.challenge_data.client_connection_identifier)
    {
        generate_event(
            _event_message,
            "networking:session:security: [%s] we have a challenge in progres as a client, but our conneciton to the host was interrupted [%d != %d]",
            m_session->get_id_string(),
            m_session->get_connection_identifier(),
            m_data.challenge_data.client_connection_identifier);
        interrupted = true;
    }
    else if (!m_data.peer_data[m_data.challenge_data.peer_index].flags.test(_security_peer_valid_bit))
    {
        generate_event(
            _event_message,
            "networking:session:security: [%s] we have a challenge in progres, our target peer [%d] is no longer valid ",
            m_session->get_id_string(),
            m_data.challenge_data.peer_index);
        interrupted = true;
    }
    else
    {
        c_network_channel_manager * channel_manager = m_session->get_channel_manager();
        long channel_index = m_session->get_peer_channel_index(m_data.challenge_data.peer_index);
        if (channel_index == NONE)
        {
            generate_event(
                _event_warning,
                "networking:session:security: [%s] we have a challenge in progres, our channel index to peer [%d] is invalid",
                m_session->get_id_string(),
                m_data.challenge_data.peer_index);
        }
        else if (!channel_manager->channel_connected(m_session->channel_manager_owner(), channel_index))
        {
            generate_event(
                _event_warning,
                "networking:session:security: [%s] we have a challenge in progres, our channel to peer [%d] is no longer connected",
                m_session->get_id_string(),
                m_data.challenge_data.peer_index);
            interrupted = true;
        }
    }

    if (interrupted)
    {
        stop_challenge(_security_challenge_result_challenge_state_interrupted);
    }
    else
    {
        c_network_channel_manager * channel_manager = m_session->get_channel_manager();
        long channel_index = m_session->get_peer_channel_index(m_data.challenge_data.peer_index);
        if (!m_data.challenge_data.flags.test(_security_challenge_hit_wire_bit))
        {
            c_network_channel const * channel = channel_manager->channel_get_network_channel(m_session->channel_manager_owner(), channel_index);
            assert_tag_debug_untracked_jul_11_2011(1130, channel);
            c_network_message_queue const * network_queue = channel->network_message_queue_get(_network_channel_message_queue_reliable);
            long pending_fragment_count = network_queue->get_outgoing_fragment_count(_network_message_type_security, 255);
            if (pending_fragment_count == 0)
            {
                generate_event(
                    _event_message,
                    "networking:session:security: [%s] we have a challenge in progres, and our challenge to peer %d has hit the wire",
                    m_session->get_id_string(),
                    m_data.challenge_data.peer_index);
                m_data.challenge_data.start_time = network_time_get();
                m_data.challenge_data.flags.set(_security_challenge_hit_wire_bit, true);
            }
        }
        else
        {
            long elapsed_msec = network_time_since(m_data.challenge_data.start_time);
            if (network_globals.m_security_challenges_never_timeout)
            {
                elapsed_msec = 0;
            }

            if (elapsed_msec > get_network_configuration().banhammer.m_security_challenge_timeout_msec)
            {
                generate_event(
                    _event_warning,
                    "networking:session:security: [%s] we have a challenge in progres, and our challenge to peer %d has times out",
                    m_session->get_id_string(),
                    m_data.challenge_data.peer_index);

                {
                    bool fail_on_timeout = false;
                    if (get_network_configuration().banhammer.m_security_challenge_failure_on_timeout)
                    {
                        fail_on_timeout = true;
                    }
                    if (g_network_session_security_globals.challenge_failure_on_timeout)
                    {
                        fail_on_timeout = true;
                    }

                    if (fail_on_timeout)
                    {
                        stop_challenge(_security_challenge_result_failure_timeout);
                    }
                    else
                    {
                        stop_challenge(_security_challenge_result_timeout);
                    }
                }
            }
        }
    }
}

void c_network_session_security::stop_challenge(e_security_challenge_result result)
{
    char const * result_strings[k_security_challenge_result_count] =
    {
        "none",
        "succeeded",
        "lost_connection",
        "session_unstable",
        "challenge_state_interrupted",
        "timeout",
        "failure_timeout",
        "failure_checksum",
        "failure_salt_mismatch",
    };

    s_security_peer_data * security_peer = &m_data.peer_data[m_data.challenge_data.peer_index];
    assert_tag_debug_untracked_jul_11_2011(1219, result != _security_challenge_result_none);
    assert_tag_debug_untracked_jul_11_2011(1220, get_state() == _security_state_challenging);
    if (m_data.peer_data[m_data.challenge_data.peer_index].flags.test(_security_peer_valid_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(1224, m_data.peer_data[m_data.challenge_data.peer_index].flags.test(_security_peer_challenged_bit));
    }

    generate_event(
        _event_message,
        "networking:session:security: [%s] stopped challenge to peer %d / %s -> result '%s'",
        m_session->get_id_string(),
        m_data.challenge_data.peer_index,
        transport_unique_identifier_get_string(&m_data.challenge_data.identifier),
        result_strings[result]);

    if (challenge_result_is_failure(result))
    {
        handle_challenge_failure();
    }
    else if (!challenge_result_is_success(result))
    {
        security_peer->flags.set(_security_peer_challenged_bit, false);
    }

    m_data.challenge_data.initialize();
    set_state(_security_state_idle);
}
