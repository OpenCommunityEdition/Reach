#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_MATCH_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_MATCH_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_component_gather.h"
#include "omaha\networking\logic\life_cycle\life_cycle_component_search.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"

/* ---------- constants */

enum e_matchmaking_assemble_match_flags
{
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
    c_flags<e_matchmaking_assemble_match_flags, unsigned char, k_matchmaking_assemble_match_flags_count> m_flags;
    unsigned char m_pad_51[0x70 - 0x51];
    c_life_cycle_component_gather m_gather;
    unsigned char m_pad_274[0x278 - 0x274];
    c_life_cycle_component_search m_search;
    unsigned char m_pad_8570[0x8578 - 0x8570];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_MATCH_H__
