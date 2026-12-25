#ifndef __NETWORK_SESSION_PARAMETERS_GENERIC_H__
#define __NETWORK_SESSION_PARAMETERS_GENERIC_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\session\network_session_parameters_base.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_generic.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename t_type>
c_generic_network_session_parameter_data<t_type>::c_generic_network_session_parameter_data(void)
{
    clear_internal();
}

template<typename t_type>
void c_generic_network_session_parameter_data<t_type>::get_update_payload(long peer_index, void * payload_out) const
{
    t_type * payload = static_cast<t_type *>(payload_out);
    assert_tag_debug_untracked_jul_11_2011(72, payload_out);
    *payload = m_parameter_data;
}

template<typename t_type>
long c_generic_network_session_parameter_data<t_type>::get_update_payload_size(void) const
{
    return sizeof(m_parameter_data);
}

template<typename t_type>
bool c_generic_network_session_parameter_data<t_type>::handle_update_payload(void const * payload)
{
    t_type const * parameter_data = static_cast<t_type const *>(payload);
    assert_tag_debug_untracked_jul_11_2011(92, payload);
    m_parameter_data = *parameter_data;
    return true;
}

template<typename t_type>
void c_generic_network_session_parameter_data<t_type>::get_change_request_payload(long peer_index, long payload_size, void * payload_out) const
{
    t_type * payload = static_cast<t_type *>(payload_out);
    assert_tag_debug_untracked_jul_11_2011(107, payload_out);
    *payload = m_request_data;
}

template<typename t_type>
long c_generic_network_session_parameter_data<t_type>::get_change_request_payload_size(void) const
{
    return sizeof(m_request_data);
}

template<typename t_type>
bool c_generic_network_session_parameter_data<t_type>::handle_change_request_payload(void const * payload)
{
    t_type const * parameter_data = static_cast<t_type const *>(payload);
    assert_tag_debug_untracked_jul_11_2011(127, payload);
    if (memcmp(&m_parameter_data, parameter_data, sizeof(m_parameter_data)) != 0 || !get_allowed())
    {
        m_parameter_data = *parameter_data;
        set_update_required();
        validate();
    }
    return true;
}

template<typename t_type>
void c_generic_network_session_parameter_data<t_type>::notify_reset_peer_state(long peer_index)
{
}

template<typename t_type>
void c_generic_network_session_parameter_data<t_type>::notify_clear(void)
{
    clear_internal();
}

template<typename t_type>
void c_generic_network_session_parameter_data<t_type>::notify_transition_state_to_become_host(void)
{
    memset(&m_request_data, 0, sizeof(m_request_data));
}

template<typename t_type>
void c_generic_network_session_parameter_data<t_type>::clear_internal(void)
{
    memset(&m_parameter_data, 0, sizeof(m_parameter_data));
    memset(&m_request_data, 0, sizeof(m_request_data));
}

template<typename t_type>
t_type const * c_generic_network_session_parameter<t_type>::get(void) const
{
    t_type const * parameter_data = 0;
    if (get_allowed())
    {
        parameter_data = &m_parameter_data;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters: [%s] failed to get parameter %d [%s], data not available", get_session_description(), m_parameter_type, m_parameter_type_description);
    }
    return parameter_data;
}

template<typename t_type>
t_type const * c_generic_network_session_parameter<t_type>::get_request(void) const
{
    t_type const * parameter_data = 0;
    if (desires_change_request())
    {
        parameter_data = &m_request_data;
    }
    return parameter_data;
}

template<typename t_type>
bool c_generic_network_session_parameter<t_type>::set(t_type const * parameter)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(246, parameter);
    generate_event(_event_status, "networking:session_parameters: [%s] parameter type %d [%s] being set", get_session_description(), m_parameter_type, m_parameter_type_description);
    if (set_allowed())
    {
        if (memcmp(&m_parameter_data, parameter, sizeof(m_parameter_data)) != 0 || !get_allowed())
        {
            m_parameter_data = *parameter;
            set_update_required();
            validate();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters: [%s] failed to set parameter %d [%s], access denied [%s]", get_session_description(), m_parameter_type, m_parameter_type_description, get_set_denied_reason());
    }
    return success;
}

template<typename t_type>
bool c_generic_network_session_parameter<t_type>::request_change(t_type const * parameter)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(283, parameter);
    generate_event(_event_status, "networking:session_parameters: [%s] parameter type %d [%s] change request", get_session_description(), m_parameter_type, m_parameter_type_description);
    if (set_allowed())
    {
        success = set(parameter);
    }
    else if (change_request_allowed())
    {
        m_request_data = *parameter;
        validate_request();
        if (!get_allowed() || memcmp(&m_parameter_data, &m_request_data, sizeof(m_parameter_data)) != 0)
        {
            set_desires_change_request();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters: [%s] failed to request change for parameter %d [%s], access denied [%s]", get_session_description(), m_parameter_type, m_parameter_type_description, get_change_request_denied_reason());
    }
    return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __NETWORK_SESSION_PARAMETERS_GENERIC_H__
