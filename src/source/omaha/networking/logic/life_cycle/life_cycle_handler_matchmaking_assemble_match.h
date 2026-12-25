#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_MATCH_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_MATCH_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_component_gather.h"
#include "omaha\networking\logic\life_cycle\life_cycle_component_search.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"

/* ---------- constants */

enum e_matchmaking_assemble_match_flags
{
    _matchmaking_assemble_match_ready_to_start_bit = 0,
    _matchmaking_assemble_match_attempted_peer_eviction_bit = 1,
    _matchmaking_assemble_match_evicting_peers_bit = 2,
    _matchmaking_assemble_match_gather_give_up_time_reached_bit = 3,
    k_matchmaking_assemble_match_flags_count = 4
};

/* ---------- definitions */

struct s_matchmaking_search_party_properties;
struct s_matchmaking_gather_party_properties;

class c_life_cycle_state_handler_matchmaking_assemble_match :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void get_progress(s_life_cycle_matchmaking_progress * progress_out);
    bool get_search_party_properties(s_matchmaking_search_party_properties * search_party_properties_out);
    bool get_gather_party_properties(s_matchmaking_gather_party_properties * gather_party_properties_out);
    bool is_gathering(void) const;
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> get_matchmaking_composition_build_flags(void);

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from_handler, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to_handler);
    virtual char const * get_state_string(void)
    {
        return "matchmaking-assemble-match";
    }
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    void update_progress(void);
    void update_group(void);
    void update_posse(void);
    void update_role(void);
    void update_searching(void);
    void update_gathering(void);
    bool continue_updating_posse(void);
    bool continue_updating_group(void);
    bool ready_to_start(void);
    bool ready_to_lockdown(void);
    unsigned long get_peer_mask_to_evict_for_team_balance(void);
    c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> build_gather_start_flags(void);

    c_flags<e_matchmaking_assemble_match_flags, unsigned char, k_matchmaking_assemble_match_flags_count> m_flags; // 0x50
    unsigned long m_ready_to_start_time; // 0x54
    s_life_cycle_qos_listener_data m_qos_listener_data; // 0x58
    unsigned long m_established_player_count_time; // 0x68
    long m_established_player_count; // 0x6C
    c_life_cycle_component_gather m_gather; // 0x70
    c_life_cycle_component_search m_search; // 0x278
    e_life_cycle_matchmaking_role m_role; // 0x8570
    unsigned long m_role_start_time; // 0x8574
}; // 0x8578

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_MATCH_H__
