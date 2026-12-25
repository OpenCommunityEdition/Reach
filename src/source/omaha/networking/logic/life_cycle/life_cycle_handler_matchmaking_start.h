#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_START_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_START_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_matchmaking_start_flags
{
    _matchmaking_start_entered_as_host_bit = 0,
    _matchmaking_start_left_initial_posse_bit = 1,
    _matchmaking_start_squad_ready_bit = 2,
    _matchmaking_start_search_criteria_updated_bit = 3,
    _matchmaking_start_waiting_for_squad_start_bit = 4,
    _matchmaking_start_posse_creation_started_bit = 5,
    _matchmaking_start_posse_created_bit = 6,
    _matchmaking_start_posse_start_initiated_bit = 7,
    _matchmaking_start_posse_start_completed_bit = 8,
    _matchmaking_start_posse_start_failed_bit = 9,
    _matchmaking_start_waiting_for_squad_peers_bit = 10,
    k_matchmaking_start_flags_count = 11
};

/* ---------- definitions */

struct s_life_cycle_matchmaking_progress;
enum e_network_session_parameter_session_messaging_type;

class c_life_cycle_state_handler_matchmaking_start :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void get_progress(s_life_cycle_matchmaking_progress * progress_out);

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void)
    {
        return "matchmaking-start";
    }
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    bool squad_allowed_to_start_matchmaking(bool log_failure);
    void update_squad_ready(void);
    void update_posse_creation(void);
    void create_posse_session(void);
    void update_posse_start(void);
    void posse_start_mark_complete(void);
    void posse_start_mark_failed(void);
    void finish_posse_session_creation(void);
    void return_squad_to_pre_game(e_network_session_parameter_session_messaging_type messaging_type);

    c_flags<e_matchmaking_start_flags, unsigned short, k_matchmaking_start_flags_count> m_flags; // 0x50
    unsigned long m_waiting_for_squad_start_time; // 0x54
    unsigned long m_posse_creation_start_time; // 0x58
    unsigned long m_waiting_for_squad_peers_start_time; // 0x5C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_START_H__
