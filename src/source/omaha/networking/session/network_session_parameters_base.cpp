#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_base.cpp"

/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_base.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameter_type_collection.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_network_session_parameter_base::c_network_session_parameter_base(void)
{
    m_update_priority = k_parameter_update_priority_none;
    m_change_request_access = k_parameter_change_request_access_none;
    m_update_transmission_period = 0.0f;
    m_change_request_transmission_period = 0.0f;
    m_parameter_type = static_cast<e_network_session_parameter_type>(NONE);
    m_parameter_type_description = NULL;
    m_session = NULL;
    m_transmitted_peer_updates.clear();
    m_transmitted_peer_clears.clear();
    m_last_peer_update_timestamps.set_all(NONE);
    m_last_change_request_timestamp = NONE;
    m_flags.clear();
}

void c_network_session_parameter_base::initialize(
    e_network_session_parameter_type parameter_type,
    char const * parameter_type_description,
    e_parameter_update_priority update_priority,
    e_parameter_change_request_access change_request_access,
    c_network_session * session)
{
    assert_tag_debug_untracked_jul_11_2011(49, session);
    assert_tag_debug_untracked_jul_11_2011(50, parameter_type != k_network_session_parameter_type_none);
    assert_tag_debug_untracked_jul_11_2011(51, parameter_type_description);
    assert_tag_debug_untracked_jul_11_2011(52, update_priority != k_parameter_update_priority_none);
    assert_tag_debug_untracked_jul_11_2011(53, change_request_access != k_network_session_parameter_type_none);
    m_parameter_type = parameter_type;
    m_parameter_type_description = parameter_type_description;
    m_update_priority = update_priority;
    m_change_request_access = change_request_access;
    m_session = session;
}

void c_network_session_parameter_base::set_transmission_periods(float update_transmission_period, float change_request_transmission_period)
{
    m_update_transmission_period = update_transmission_period;
    m_change_request_transmission_period = change_request_transmission_period;
}

void c_network_session_parameter_base::build_update(
    long peer_index,
    s_network_session_parameter_update * update,
    long update_size) const
{
    assert_tag_debug_untracked_jul_11_2011(79, update);
    assert_tag_debug_untracked_jul_11_2011(80, update_size == get_update_size());
    get_update_payload(peer_index, update->payload);
}

bool c_network_session_parameter_base::handle_update(
    s_network_session_parameter_update const * update,
    long update_size)
{
    bool handled_update = false;
    assert_tag_debug_untracked_jul_11_2011(93, update);
    assert_tag_debug_untracked_jul_11_2011(94, update->payload);
    assert_tag_debug_untracked_jul_11_2011(95, update_size == get_update_size());
    handled_update = handle_update_payload(update->payload);
    if (handled_update && parameter_data_ready_for_consumption())
    {
        if (!m_flags.test(_network_session_parameter_valid_bit))
        {
            generate_event(_event_message, "networking:session_parameters: [%s] parameter %d [%s] update handled and data now available",
                get_session_description(), m_parameter_type, m_parameter_type_description);
        }
        m_flags.set(_network_session_parameter_valid_bit, true);
    }
    else
    {
        if (m_flags.test(_network_session_parameter_valid_bit))
        {
            generate_event(_event_message, "networking:session_parameters: [%s] parameter %d [%s] handled update & invalidated parameter.",
                get_session_description(), m_parameter_type, m_parameter_type_description);
        }
        m_flags.set(_network_session_parameter_valid_bit, false);
    }
    return handled_update;
}

long c_network_session_parameter_base::get_update_size(void) const
{
    long update_size = get_update_payload_size() + sizeof(s_network_session_parameter_update);
    return update_size;
}

void c_network_session_parameter_base::build_change_request(
    long local_peer_index,
    long host_peer_index,
    void * payload,
    long payload_size) const
{
    assert_tag_debug_untracked_jul_11_2011(146, payload);
    assert_tag_debug_untracked_jul_11_2011(147, payload_size == get_change_request_payload_size());
    get_change_request_payload(local_peer_index, host_peer_index, payload);
}

bool c_network_session_parameter_base::handle_change_request(
    void const * change_request,
    long change_request_size)
{
    bool handled_change_request = false;
    assert_tag_debug_untracked_jul_11_2011(160, change_request);
    assert_tag_debug_untracked_jul_11_2011(161, change_request_size == get_change_request_size());
    handled_change_request = handle_change_request_payload(change_request);
    if (handled_change_request)
    {
        generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] change request handled",
            get_session_description(), m_parameter_type, m_parameter_type_description);
    }
    return handled_change_request;
}

long c_network_session_parameter_base::get_change_request_size(void) const
{
    long change_request_size = get_change_request_payload_size();
    return change_request_size;
}

bool c_network_session_parameter_base::peer_requires_update(long peer_index) const
{
    bool requires_update = false;
    if (get_allowed())
    {
        requires_update = !m_transmitted_peer_updates.test(peer_index);
        if (m_update_transmission_period > 0.0f)
        {
            long period_msec = static_cast<long>(m_update_transmission_period * 1000.0f);
            if (m_last_peer_update_timestamps[peer_index] == NONE || network_time_since(m_last_peer_update_timestamps[peer_index]) > period_msec)
            {
                // never sent, or the transmission period has elapsed: the update may go out
            }
            else
            {
                requires_update = false;
            }
        }
    }
    return requires_update;
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

inline unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

bool c_network_session_parameter_base::peer_requires_clear(long peer_index) const
{
    bool requires_clear = false;
    if (!get_allowed())
    {
        requires_clear = !m_transmitted_peer_clears.test(peer_index);
    }
    return requires_clear;
}

bool c_network_session_parameter_base::get_allowed(void) const
{
    return m_flags.test(_network_session_parameter_valid_bit);
}

bool c_network_session_parameter_base::set_allowed(void) const
{
    bool allowed = false;
    allowed = m_session->established() && m_session->is_host();
    return allowed;
}

char const * c_network_session_parameter_base::get_set_denied_reason(void) const
{
    char const * reason = "NONE";
    if (!set_allowed())
    {
        if (!m_session->established())
        {
            reason = "not established";
        }
        else if (!m_session->is_host())
        {
            reason = "not host";
        }
    }
    return reason;
}

bool c_network_session_parameter_base::change_request_allowed(void) const
{
    bool allowed = false;
    if (m_session->established())
    {
        if (m_change_request_access == _parameter_change_request_access_peer)
        {
            allowed = true;
        }
        else if (m_change_request_access == _parameter_change_request_access_leader)
        {
            allowed = m_session->is_leader();
        }
    }
    return allowed;
}

char const * c_network_session_parameter_base::get_change_request_denied_reason(void) const
{
    char const * reason = "NONE";
    if (!change_request_allowed())
    {
        if (!m_session->established())
        {
            reason = "not established";
        }
        else if (m_change_request_access == _parameter_change_request_access_default)
        {
            reason = "access is read only";
        }
        else if (m_change_request_access == _parameter_change_request_access_leader && !m_session->is_leader())
        {
            reason = "not leader";
        }
    }
    return reason;
}

e_parameter_update_priority c_network_session_parameter_base::get_update_priority(void) const
{
    return m_update_priority;
}

e_parameter_change_request_access c_network_session_parameter_base::get_change_request_access(void) const
{
    return m_change_request_access;
}

bool c_network_session_parameter_base::desires_change_request(void) const
{
    bool result = m_flags.test(_network_session_parameter_desires_change_request_bit);
    if (m_change_request_transmission_period > 0.0f)
    {
        long period_msec = static_cast<long>(m_change_request_transmission_period * 1000.0f);
        if (m_last_change_request_timestamp == NONE || network_time_since(m_last_change_request_timestamp) > period_msec)
        {
            // never sent, or the transmission period has elapsed: the request may go out
        }
        else
        {
            result = false;
        }
    }
    return result;
}

char const * c_network_session_parameter_base::get_session_description(void) const
{
    char const * session_description = "UNKNOWN";
    if (m_session != NULL && m_session->get_session_id(NULL))
    {
        session_description = m_session->get_id_string();
    }
    return session_description;
}

unsigned long c_network_session_parameter_base::get_last_peer_update_timestamp(long peer_index) const
{
    return m_last_peer_update_timestamps[peer_index];
}

void c_network_session_parameter_base::clear(void)
{
    if (get_allowed())
    {
        generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] clearing",
            get_session_description(), m_parameter_type, m_parameter_type_description);
        m_transmitted_peer_updates.clear();
        m_transmitted_peer_clears.clear();
        m_flags.clear();
        notify_clear();
        m_last_peer_update_timestamps.set_all(NONE);
    }
}

void c_network_session_parameter_base::set_update_required(void)
{
    assert_tag_debug_untracked_jul_11_2011(391, set_allowed());
    generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] marking dirty",
        get_session_description(), m_parameter_type, m_parameter_type_description);
    m_flags.set(_network_session_parameter_valid_bit, true);
    m_transmitted_peer_updates.clear();
    m_transmitted_peer_clears.clear();
    notify_set_update_required();
}

void c_network_session_parameter_base::notify_update_sent_to_peer(long peer_index)
{
    generate_event(_event_status, "networking:session_parameters: [%s] notify parameter %d update sent to peer %d",
        get_session_description(), m_parameter_type, peer_index);
    notify_update_payload_sent_to_peer(peer_index);
    if (can_set_peer_no_longer_requires_update(peer_index))
    {
        set_peer_no_longer_requires_update(peer_index);
        generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] marking peer %d no longer requires update",
            get_session_description(), m_parameter_type, m_parameter_type_description, peer_index);
    }
    m_last_peer_update_timestamps[peer_index] = network_time_get();
}

void c_network_session_parameter_base::notify_clear_sent_to_peer(long peer_index)
{
    set_peer_no_longer_requires_clear(peer_index);
}

void c_network_session_parameter_base::set_desires_change_request(void)
{
    generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] desires change request",
        get_session_description(), m_parameter_type, m_parameter_type_description);
    m_flags.set(_network_session_parameter_desires_change_request_bit, true);
    notify_set_change_request();
}

void c_network_session_parameter_base::notify_change_request_sent(void)
{
    generate_event(_event_status, "networking:session_parameters: [%s] notify parameter %d change request sent to host",
        get_session_description(), m_parameter_type);
    notify_change_request_payload_sent();
    if (can_clear_change_request_desired())
    {
        set_change_request_no_longer_desired();
        generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] change request sent",
            get_session_description(), m_parameter_type, m_parameter_type_description);
    }
    m_last_change_request_timestamp = network_time_get();
}

void c_network_session_parameter_base::reset_peer_state(long peer_index)
{
    generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] resetting peer %d state",
        get_session_description(), m_parameter_type, m_parameter_type_description, peer_index);
    m_transmitted_peer_updates.set(peer_index, false);
    m_transmitted_peer_clears.set(peer_index, false);
    m_last_peer_update_timestamps[peer_index] = NONE;
    notify_reset_peer_state(peer_index);
}

void c_network_session_parameter_base::transition_state_to_become_host(void)
{
    generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] transitioning to host",
        get_session_description(), m_parameter_type, m_parameter_type_description);
    m_transmitted_peer_updates.clear();
    m_transmitted_peer_clears.clear();
    m_last_peer_update_timestamps.set_all(NONE);
    m_flags &= c_flags<e_network_session_parameter_base_flags, unsigned char, k_network_session_parameter_base_flags_count>(FLAG(_network_session_parameter_valid_bit));
    notify_transition_state_to_become_host();
}

void c_network_session_parameter_base::validate_buffer(
    long size,
    void const * buffer,
    void * old_buffer,
    void * new_buffer)
{
    c_bitstream encoded_message(static_cast<unsigned char *>(new_buffer), size);
    encoded_message.begin_writing(1);
    g_network_session_parameter_type_collection->encode_update(m_parameter_type, &encoded_message, buffer, size);
    encoded_message.finish_writing(NULL);
    memset(old_buffer, 0, size);
    encoded_message.begin_reading();
    g_network_session_parameter_type_collection->decode_update(m_parameter_type, &encoded_message, old_buffer, size);
    encoded_message.finish_reading();
    if (memcmp(buffer, old_buffer, size) != 0)
    {
        for (long byte_index = 0; byte_index < size; byte_index++)
        {
            if (static_cast<unsigned char const *>(buffer)[byte_index] != static_cast<unsigned char const *>(old_buffer)[byte_index])
            {
                vassert_tag_debug_untracked_jul_11_2011(553, false, c_string_builder("session parameter %s validation failed [byte index %d]", m_parameter_type_description, byte_index));
            }
        }
    }
}

void c_network_session_parameter_base::notify_set_update_required(void)
{
}

void c_network_session_parameter_base::notify_set_change_request(void)
{
}

void c_network_session_parameter_base::notify_update_payload_sent_to_peer(long peer_index)
{
}

void c_network_session_parameter_base::notify_change_request_payload_sent(void)
{
}

bool c_network_session_parameter_base::can_set_peer_no_longer_requires_update(long peer_index)
{
    return true;
}

bool c_network_session_parameter_base::can_clear_change_request_desired(void)
{
    return true;
}

bool c_network_session_parameter_base::parameter_data_ready_for_consumption(void) const
{
    return true;
}

bool c_network_session_parameter_base::is_chunked(void) const
{
    return false;
}

bool c_network_session_parameter_base::change_request_incoming(void) const
{
    return false;
}

/* ---------- private code */

void c_network_session_parameter_base::set_peer_no_longer_requires_update(long peer_index)
{
    assert_tag_debug_untracked_jul_11_2011(629, !m_transmitted_peer_updates.test(peer_index));
    generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] peer %d no longer requires update",
        get_session_description(), m_parameter_type, m_parameter_type_description, peer_index);
    m_transmitted_peer_updates.set(peer_index, true);
}

void c_network_session_parameter_base::set_peer_no_longer_requires_clear(long peer_index)
{
    assert_tag_debug_untracked_jul_11_2011(645, !m_transmitted_peer_clears.test(peer_index));
    generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] peer %d no longer requires clear",
        get_session_description(), m_parameter_type, m_parameter_type_description, peer_index);
    m_transmitted_peer_clears.set(peer_index, true);
}

void c_network_session_parameter_base::set_change_request_no_longer_desired(void)
{
    assert_tag_debug_untracked_jul_11_2011(661, desires_change_request());
    generate_event(_event_status, "networking:session_parameters: [%s] parameter %d [%s] change request no longer desired",
        get_session_description(), m_parameter_type, m_parameter_type_description);
    m_flags.set(_network_session_parameter_desires_change_request_bit, false);
}
