#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_TEAM_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_TEAM_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_component_gather.h"
#include "omaha\networking\logic\life_cycle\life_cycle_component_search.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\network_life_cycle.h"

/* ---------- constants */

enum e_matchmaking_assemble_team_flags
{
    _matchmaking_assemble_team_gather_give_up_time_reached_bit = 0,
    k_matchmaking_assemble_team_flags_count = 1
};

/* ---------- definitions */

struct s_matchmaking_gather_party_properties;
struct s_matchmaking_search_party_properties;

class c_life_cycle_state_handler_matchmaking_assemble_team :
    public c_life_cycle_state_handler
{
public:
    c_life_cycle_state_handler_matchmaking_assemble_team(void);
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void get_progress(s_life_cycle_matchmaking_progress * progress_out);
    bool get_search_party_properties(s_matchmaking_search_party_properties * search_party_properties_out);
    bool get_gather_party_properties(s_matchmaking_gather_party_properties * gather_party_properties_out);
    bool is_gathering(void) const;
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> get_matchmaking_composition_build_flags(void);

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void);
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
    t_life_cycle_component_gather_start_flags build_gather_start_flags(void);

    c_flags<e_matchmaking_assemble_team_flags, unsigned char, k_matchmaking_assemble_team_flags_count> m_flags; // 0x050
    s_life_cycle_qos_listener_data m_qos_listener_data; // 0x054
    unsigned long m_established_player_count_time; // 0x064
    long m_established_player_count; // 0x068
    c_life_cycle_component_gather m_gather; // 0x06C
    c_life_cycle_component_search m_search; // 0x270
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_TEAM_H__

