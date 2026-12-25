#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_FIND_AND_ASSEMBLE_TEAM_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_FIND_AND_ASSEMBLE_TEAM_H__

/* ---------- headers */

#include "networkinglib\life_cycle_state_handler.h"
#include "omaha\networking\logic\life_cycle\life_cycle_component_gather.h"
#include "omaha\networking\logic\life_cycle\life_cycle_component_search.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"

/* ---------- constants */

enum e_matchmaking_find_and_assemble_team_flags
{
    k_matchmaking_find_and_assemble_team_flags_count = 0
};

/* ---------- definitions */

struct s_life_cycle_matchmaking_progress;
struct s_matchmaking_search_party_properties;
struct s_matchmaking_gather_party_properties;

class c_life_cycle_state_handler_matchmaking_find_and_assemble_team :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void get_progress(s_life_cycle_matchmaking_progress * progress);
    bool get_search_party_properties(s_matchmaking_search_party_properties * search_party_properties);
    bool get_gather_party_properties(s_matchmaking_gather_party_properties * gather_party_properties);
    bool is_gathering(void) const;
    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void)
    {
        return "matchmaking-find-and-assemble-team";
    }
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> get_matchmaking_composition_build_flags(void);

private:
    bool continue_updating_posse(void);
    bool continue_updating_group(void);
    void update_posse(void);
    void update_group(void);
    void update_role(void);
    void update_progress(void);
    void update_gathering(void);
    void update_searching(void);
    void update_leaving(void);
    c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> build_gather_start_flags(void);

    e_life_cycle_matchmaking_role m_role; // 0x50
    c_flags<e_matchmaking_find_and_assemble_team_flags, unsigned short, k_matchmaking_find_and_assemble_team_flags_count> m_flags; // 0x54
    c_life_cycle_component_search m_component_search; // 0x58
    c_life_cycle_component_gather m_component_gather; // 0x8350
    s_life_cycle_qos_listener_data m_qos_listener_data; // 0x8554
    unsigned long m_role_start_time; // 0x8564
}; // 0x8568

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_FIND_AND_ASSEMBLE_TEAM_H__
