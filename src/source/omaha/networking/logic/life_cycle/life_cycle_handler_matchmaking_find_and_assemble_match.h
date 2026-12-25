#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_FIND_AND_ASSEMBLE_MATCH_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_FIND_AND_ASSEMBLE_MATCH_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

enum e_life_cycle_state_handler_flags
{
    _life_cycle_state_handler_requires_squad_session_bit = 0,
    _life_cycle_state_handler_requires_posse_session_bit = 1,
    _life_cycle_state_handler_requires_group_session_bit = 2,
    _life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit = 5,
    k_life_cycle_state_handler_flags_count = 6
};

enum e_matchmaking_find_and_assemble_match_flags
{
    k_matchmaking_find_and_assemble_match_flags_count = 0
};

enum e_life_cycle_component_gather_start_flags
{
    k_life_cycle_component_gather_start_flags_count = 2
};

enum e_life_cycle_component_search_update_flags
{
    _life_cycle_component_search_update_gathering_bit = 0,
    k_life_cycle_component_search_update_flags_count = 1
};

enum e_network_session_matchmaking_composition_build_flags
{
    k_network_session_matchmaking_composition_build_flags_count = 3
};

enum e_life_cycle_state_transition_type
{
    _life_cycle_state_transition_unhandled = 0,
    _life_cycle_state_transition_unchanged = 1,
    _life_cycle_state_transition_change_requested = 2,
    k_life_cycle_state_transition_type_count
};

enum e_life_cycle_mode
{
    _life_cycle_mode_default = 0,
    _life_cycle_mode_disbanding = 1,
    k_life_cycle_mode_count
};

enum e_life_cycle_disbanding_reason
{
    _life_cycle_disbanding_reason_none = 0,
    _life_cycle_disbanding_reason_1 = 1,
    _life_cycle_disbanding_reason_2 = 2,
    _life_cycle_disbanding_reason_3 = 3,
    _life_cycle_disbanding_reason_4 = 4,
    _life_cycle_disbanding_reason_5 = 5,
    k_life_cycle_disbanding_reason_count
};

enum e_life_cycle_matchmaking_role
{
    _life_cycle_matchmaking_role_none = 0,
    _life_cycle_matchmaking_role_searching = 1,
    _life_cycle_matchmaking_role_gathering = 2,
    k_life_cycle_matchmaking_role_count
};

enum e_network_session_matchmaking_composition_build_result
{
    _network_session_matchmaking_composition_build_result_success = 21
};

enum
{
    _life_cycle_state_matchmaking_find_and_assemble_match = 11,
    _life_cycle_state_matchmaking_assemble_match = 12,
    _life_cycle_state_matchmaking_prepare_map = 13
};

/* ---------- definitions */

struct s_life_cycle_matchmaking_progress;
struct s_matchmaking_gather_party_properties;
class c_life_cycle_state_manager;

struct s_network_session_matchmaking_composition_parties
{
    unsigned char m_data_000[0x2C0];
    long peer_count;
    unsigned char m_data_2C4[0x2C8 - 0x2C4];
};

struct s_network_session_matchmaking_composition
{
    unsigned char m_data_000[0x424];
    s_static_array<s_network_session_matchmaking_composition_parties, 2> parties;
    unsigned char m_pad_9B4[4];
};

struct s_life_cycle_qos_listener_data
{
    void initialize(void);
    unsigned char m_data[0x10];
};

class c_matchmaking_quality
{
public:
    void set_aborted(e_life_cycle_disbanding_reason reason);
    void set_role_searching(void);
    void set_role_gathering(void);
    void submit_to_webstats(void);
};

class c_life_cycle_component_search
{
public:
    void stop_search(void);
    bool searching(void) const;
    bool searching_in_desperation(void) const;
    unsigned long get_desperation_start_time(void) const;
    void update(
        c_flags<e_life_cycle_component_search_update_flags, unsigned char, k_life_cycle_component_search_update_flags_count> flags,
        c_network_session * group_session,
        e_life_cycle_session_type session_type);

    unsigned char m_data[0x82F8];
};

class c_life_cycle_component_gather
{
public:
    void stop_gather(c_network_session * group_session);
    bool gathering(void) const;
    void update(c_network_session * group_session);

    unsigned char m_data[0x204];
};

class c_life_cycle_state_manager
{
public:
    c_network_session * get_squad_session(void) const;
    c_network_session * get_posse_session(void) const;
    c_network_session * get_group_session(void) const;
    c_network_session * get_target_session(void) const;
    c_matchmaking_quality * get_matchmaking_quality(void);
    void request_state_change(e_life_cycle_state new_state, long state_token, long entry_data_size, void const * entry_data);
};

class c_life_cycle_state_handler
{
public:
    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long unknown);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

    void dispose(void);
    e_life_cycle_state get_state(void) const;
    void set_status_string(char const * status_string);

protected:
    void initialize(
        c_life_cycle_state_manager * manager,
        e_life_cycle_state state,
        c_flags<e_life_cycle_state_handler_flags, unsigned char, k_life_cycle_state_handler_flags_count> const * flags,
        t_network_session_parameter_mask squad_parameter_mask,
        t_network_session_parameter_mask posse_parameter_mask,
        t_network_session_parameter_mask group_parameter_mask);
    c_life_cycle_state_manager * get_manager(void) const;

    unsigned char m_data_04[0x50 - 0x04];
};

class c_life_cycle_helpers
{
public:
    static void get_matchmaking_progress_for_search(c_network_session const * posse_session, s_life_cycle_matchmaking_progress * progress);
    static bool get_search_party_properties(c_network_session const * group_session, c_life_cycle_component_search const * search_component, s_matchmaking_search_party_properties * properties);
    static bool get_gather_party_properties(c_network_session const * group_session, c_life_cycle_component_search const * search_component, c_life_cycle_component_gather const * gather_component, s_matchmaking_gather_party_properties * properties);
    static bool is_gathering(c_life_cycle_component_gather const * gather_component);
    static void disband_session(c_network_session * session, e_life_cycle_disbanding_reason reason);
    static void return_session_to_matchmaking_recycle(c_network_session * session, e_life_cycle_disbanding_reason reason);
    static void return_session_to_pre_game(c_network_session * session, e_life_cycle_disbanding_reason reason);
    static e_life_cycle_state session_get_life_cycle_state(c_network_session const * session);
    static e_life_cycle_mode session_get_life_cycle_mode(c_network_session const * session);
    static e_life_cycle_disbanding_reason session_get_life_cycle_disbanding_reason(c_network_session const * session);
    static long session_get_life_cycle_state_token(c_network_session const * session);
    static e_life_cycle_state_transition_type update_sleeping_posse_for_state_transition(c_life_cycle_state_manager * manager);
    static e_life_cycle_state_transition_type update_sleeping_squad_for_state_transition(c_life_cycle_state_manager * manager);
    static void session_host_abort_matchmaking(c_network_session * session);
    static bool session_state_valid_for_current_hopper(c_network_session const * session);
    static bool session_composition_valid_for_current_hopper(c_network_session const * session, e_life_cycle_session_type session_type);
    static bool target_session_state_valid_for_search_component(c_network_session const * target_session, c_life_cycle_component_search const * search_component);
    static void update_role_for_find_and_assemble(
        c_network_session * group_session,
        e_life_cycle_matchmaking_role * role,
        unsigned long * role_update_time,
        c_life_cycle_component_search * search_component,
        c_life_cycle_component_gather * gather_component,
        c_matchmaking_quality * matchmaking_quality,
        c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> gather_start_flags);
    static void update_matchmaking_search_criteria(
        c_network_session * posse_session,
        e_life_cycle_session_type session_type,
        c_network_session * group_session,
        e_life_cycle_session_type other_session_type,
        bool force);
    static void update_search_progress(
        c_network_session * posse_session,
        c_life_cycle_component_search const * search_component,
        c_network_session const * group_session,
        s_life_cycle_qos_listener_data * qos_listener_data);
    static bool session_has_minimum_player_and_peer_count_to_start_game_in_hopper(c_network_session const * session);
};

class c_life_cycle_state_handler_matchmaking_find_and_assemble_match :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void get_progress(s_life_cycle_matchmaking_progress * progress);
    bool get_search_party_properties(s_matchmaking_search_party_properties * properties);
    bool get_gather_party_properties(s_matchmaking_gather_party_properties * properties);
    bool is_gathering(void) const;
    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long unknown);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    bool continue_updating_posse(void);
    bool continue_updating_group(void);
    void update_group(void);
    void update_posse(void);
    void update_role(void);
    void update_progress(void);
    void update_gathering(void);
    void update_searching(void);
    void update_leaving(void);
    c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> build_gather_start_flags(void);

    e_life_cycle_matchmaking_role m_role; // 0x50
    unsigned long m_last_role_change_time; // 0x54
    c_flags_no_init<e_matchmaking_find_and_assemble_match_flags, unsigned short, k_matchmaking_find_and_assemble_match_flags_count> m_flags; // 0x58
    unsigned char m_pad_5A[6];
    c_life_cycle_component_search m_search_component; // 0x60
    c_life_cycle_component_gather m_gather_component; // 0x8358
    s_life_cycle_qos_listener_data m_qos_listener_data; // 0x855C
};

/* ---------- prototypes */

extern c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> network_life_cycle_get_matchmaking_composition_build_flags(void);
extern e_network_session_matchmaking_composition_build_result network_session_build_matchmaking_composition(
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> flags,
    c_network_session const * session,
    e_life_cycle_session_type session_type,
    s_network_session_matchmaking_composition * composition);

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_FIND_AND_ASSEMBLE_MATCH_H__
