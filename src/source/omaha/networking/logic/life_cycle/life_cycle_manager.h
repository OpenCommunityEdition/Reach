#ifndef __LIFE_CYCLE_MANAGER_H__
#define __LIFE_CYCLE_MANAGER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\network_life_cycle.h"
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_manager.h"

/* ---------- constants */

enum
{
    k_life_cycle_max_state_token = 8,
    k_maximum_state_change_entry_data_size = 16
};

/* ---------- definitions */

struct s_qos_listener_data
{
    bool logged_initial; // 0x0
    unsigned char m_pad_01[3];
    unsigned long update_time; // 0x4
    unsigned char qos_listener_stats[28]; // 0x8
}; // 0x24

class c_life_cycle_state_handler;
class c_matchmaking_quality;
class c_network_channel_manager;
class c_network_session;
class c_network_session_manager;

class c_life_cycle_state_manager
{
public:
    void register_state_handler(e_life_cycle_state state, c_life_cycle_state_handler * handler);
    void deregister_state_handler(e_life_cycle_state state, c_life_cycle_state_handler const * handler);
    void request_state_change(e_life_cycle_state state, long state_token, long entry_data_size, void const * entry_data);
    c_matchmaking_quality * get_matchmaking_quality(void)
    {
        return &m_matchmaking_quality;
    }
    void swap_squad_sessions(void);
    e_life_cycle_state get_current_state(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(189, m_current_state>=0&&m_current_state<k_life_cycle_state_count);
        return m_current_state;
    }
    c_network_channel_manager * get_channel_manager(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(176, m_channel_manager!=NULL);
        return m_channel_manager;
    }
    c_network_session * get_group_session(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(169, m_group_session!=NULL);
        return m_group_session;
    }
    c_network_session * get_target_session(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(162, m_target_session!=NULL);
        return m_target_session;
    }
    c_network_session * get_posse_session(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(155, m_posse_session);
        return m_posse_session;
    }
    c_network_session * get_squad_session(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(148, m_squad_session!=NULL);
        return m_squad_session;
    }
    void notify_lost_connection(e_network_lost_connection_type lost_connection_type);
    void notify_expect_squad_join(void);
    void request_leave_sessions(bool leave_and_disconnect);
    void display_state_strings(void);
    void set_pause_state(char const * state_string, bool enabled);
    bool current_state_ready_for_state_transition_or_query(void) const;
    c_life_cycle_state_handler * get_current_state_handler(void) const;
    char const * get_status_string(void) const;
    void swap_target_and_group_sessions(void);
    void swap_target_and_posse_sessions(void);
    static void dispose(void);
    void terminate(void);
    void update(void);
    void initialize(
        c_network_channel_manager * channel_manager,
        c_network_session_manager * session_manager,
        c_network_session * squad_session,
        c_network_session * posse_session,
        c_network_session * group_session,
        c_network_session * target_session);

private:
    struct s_session_messaging_data
    {
        void initialize(void);

        bool session_identifier_valid; // 0x0
        s_transport_secure_identifier session_identifier; // 0x1
        long current_cookie; // 0xC
    };

    void set_current_state(e_life_cycle_state state, long state_token, long entry_data_size, void * entry_data);
    void verify_session_states(void);
    void verify_session_hierarchy(void);
    void update_abort_matchmaking(void);
    void update_messaging(void);
    void update_session_messaging(c_network_session * session, s_session_messaging_data * messaging_data);
    bool current_life_cycle_state_should_check_group_session_for_election_messaging(void) const;
    bool current_state_prepare_for_update(void) const;
    void disband_and_reestablish_xbox_live_session(c_network_session * session);

    e_life_cycle_state m_current_state;
    long m_current_state_token;
    s_static_array<c_life_cycle_state_handler *, k_life_cycle_state_count> m_handlers;
    c_network_session_manager * m_session_manager;
    c_network_session * m_squad_session;
    c_network_session * m_posse_session;
    c_network_session * m_group_session;
    c_network_session * m_target_session;
    c_network_channel_manager * m_channel_manager;
    bool m_pending_state_change;
    unsigned char m_pad_0071[0x03];
    e_life_cycle_state m_pending_state;
    long m_pending_state_token;
    long m_pending_state_change_entry_data_size;
    unsigned char m_pending_state_change_entry_data[k_maximum_state_change_entry_data_size];
    c_matchmaking_quality m_matchmaking_quality;
    s_session_messaging_data m_squad_messaging_data;
    s_session_messaging_data m_posse_messaging_data;
    unsigned long m_last_election_toast_time;
    bool m_pause_state_enabled;
    unsigned char m_pad_38B5[0x03];
    e_life_cycle_state m_pause_state;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __LIFE_CYCLE_MANAGER_H__
