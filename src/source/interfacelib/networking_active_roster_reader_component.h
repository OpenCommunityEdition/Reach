#pragma once
#ifndef __NETWORKING_ACTIVE_ROSTER_READER_COMPONENT_H__
#define __NETWORKING_ACTIVE_ROSTER_READER_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_active_roster.h"

/* ---------- constants */

/* ---------- definitions */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/networking_active_roster_reader_component.h"

class c_cui_update_context;

class c_networking_active_roster_reader_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
    typedef c_enum<e_network_active_roster_mode, char, _network_active_roster_mode_none, k_network_active_roster_mode_count> t_roster_mode_enum;
    typedef c_enum<e_network_active_roster_incoming_join_state, unsigned char, 0, k_network_active_roster_incoming_join_state_count> t_incoming_join_state_enum;
    typedef c_enum<e_network_active_roster_incoming_join_failure_type, unsigned char, 0, k_network_active_roster_incoming_join_failure_type_count> t_incoming_join_failure_type_enum;
    typedef c_enum<e_network_active_roster_outgoing_join_state, unsigned char, 0, k_network_active_roster_outgoing_join_state_count> t_outgoing_join_state_enum;
    typedef c_enum<e_network_active_roster_outgoing_join_failure_type, unsigned char, 0, k_network_active_roster_outgoing_join_failure_type_count> t_outgoing_join_failure_type_enum;

    c_networking_active_roster_reader_component(void);
    c_networking_active_roster_reader_component(c_networking_active_roster_reader_component const & other);

    t_controller_index_enum get_controller_index(void) const
    {
        return t_controller_index_enum(m_controller_index);
    }
    t_roster_mode_enum get_roster_mode(void) const
    {
        return t_roster_mode_enum(m_roster_mode);
    }
    bool is_incoming_join_in_progress(void) const
    {
        return m_incoming_join_in_progress;
    }
    bool get_incoming_join_state(t_incoming_join_state_enum * out_state) const
    {
        assert_tag_debug_untracked_jul_11_2011(61, out_state);
        return m_incoming_join_in_progress ? (*out_state = *reinterpret_cast<t_incoming_join_state_enum const *>(&m_incoming_join_data.state), 1) : 0;
    }
    bool get_incoming_join_wait_seconds(long * out_wait_seconds) const
    {
        assert_tag_debug_untracked_jul_11_2011(68, out_wait_seconds);
        return m_incoming_join_in_progress ? (*out_wait_seconds = m_incoming_join_data.m_unknown_04, 1) : 0;
    }
    bool get_incoming_join_failure_type(t_incoming_join_failure_type_enum * out_failure_type) const
    {
        assert_tag_debug_untracked_jul_11_2011(75, out_failure_type);
        return m_incoming_join_in_progress ? (*out_failure_type = *reinterpret_cast<t_incoming_join_failure_type_enum const *>(&m_incoming_join_data.failure_type), 1) : 0;
    }
    bool is_outgoing_join_in_progress(void) const
    {
        return m_outgoing_join_in_progress;
    }
    bool get_outgoing_join_state(t_outgoing_join_state_enum * out_state) const
    {
        assert_tag_debug_untracked_jul_11_2011(82, out_state);
        return m_outgoing_join_in_progress ? (*out_state = *reinterpret_cast<t_outgoing_join_state_enum const *>(reinterpret_cast<unsigned char const *>(&m_outgoing_join_data) + 1), 1) : 0;
    }
    bool get_outgoing_join_failure_type(t_outgoing_join_failure_type_enum * out_failure_type) const
    {
        assert_tag_debug_untracked_jul_11_2011(89, out_failure_type);
        return m_outgoing_join_in_progress ? (*out_failure_type = *reinterpret_cast<t_outgoing_join_failure_type_enum const *>(reinterpret_cast<unsigned char const *>(&m_outgoing_join_data) + 2), 1) : 0;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_controller_index m_controller_index;
    e_network_active_roster_mode m_roster_mode;
    s_network_active_roster_incoming_join_session_data m_incoming_join_data;
    bool m_incoming_join_in_progress;
    s_network_active_roster_outgoing_join_session_data m_outgoing_join_data;
    bool m_outgoing_join_in_progress;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORKING_ACTIVE_ROSTER_READER_COMPONENT_H__

