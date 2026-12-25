#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_ARBITRATION_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_ARBITRATION_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\online\online_arbitration_xenon.h"

/* ---------- constants */

enum e_matchmaking_arbitration_flags
{
    _matchmaking_arbitration_entered_as_host_bit = 0,
    _matchmaking_arbitration_checked_arbitration_enabled_bit = 1,
    _matchmaking_arbitration_arbitration_enabled_bit = 2,
    _matchmaking_arbitration_initiated_bit = 3,
    _matchmaking_arbitration_blocked_bit = 4,
    _matchmaking_arbitration_complete_bit = 5,
    _matchmaking_arbitration_complete_as_host_bit = 6,
    _matchmaking_arbitration_set_teams_bit = 7,
    _matchmaking_arbitration_repeated_play_set_bit = 8,
    _matchmaking_arbitration_set_initial_participants_bit = 9,
    _matchmaking_arbitration_failed_bit = 10,
    _matchmaking_arbitration_start_match_session_initiated_bit = 11,
    _matchmaking_arbitration_start_match_session_completed_bit = 12,
    _matchmaking_arbitration_start_match_session_failed_bit = 13,
    _matchmaking_arbitration_start_match_initial_stats_write_initiated_bit = 14,
    _matchmaking_arbitration_start_match_initial_stats_write_completed_bit = 15,
    _matchmaking_arbitration_start_match_initial_stats_write_failed_bit = 16,
    _matchmaking_arbitration_start_match_initial_stats_write_blocked_bit = 17,
    _matchmaking_arbitration_failed_not_enough_hosts_bit = 18,
    _matchmaking_arbitration_waiting_for_repeated_play_ready_bit = 19,
    _matchmaking_arbitration_waiting_for_clients_to_arbitrate_bit = 20,
    k_matchmaking_arbitration_flags_count = 21
};

enum e_arbitration_failsafe_stage
{
    _arbitration_failsafe_stage_none = 0,
    _arbitration_failsafe_stage_waiting_for_clients_to_arbitrate = 1,
    _arbitration_failsafe_stage_waiting_for_repeated_play = 2,
    _arbitration_failsafe_stage_waiting_for_session_start = 3,
    _arbitration_failsafe_stage_waiting_for_stats_write = 4,
    _arbitration_failsafe_stage_waiting_for_start_match = 5,
    k_arbitration_failsafe_stage_count = 6
};

/* ---------- definitions */

class c_life_cycle_state_handler_matchmaking_arbitration :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void get_progress(s_life_cycle_matchmaking_progress * progress_out);
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> get_matchmaking_composition_build_flags(void);

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from_handler, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to_handler);
    virtual char const * get_state_string(void)
    {
        return "matchmaking-arbitration";
    }
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    void update_progress(void);
    void update_arbitration(void);
    bool session_membership_matches_arbitration_registration_results(void);
    void mark_arbitration_complete(void);
    void mark_arbitration_failed(void);
    void update_start_match(void);
    void update_initial_stats_write(void);
    bool ready_to_start(void);
    void start_match_mark_complete(void);
    void start_match_mark_failed(void);
    void initial_stats_write_mark_complete(void);
    void initial_stats_write_mark_failed(void);
    bool ready_to_update_repeated_play(void);
    void update_repeated_play(void);
    void advance_failsafe_stage(e_arbitration_failsafe_stage stage);

    c_flags<e_matchmaking_arbitration_flags, unsigned long, k_matchmaking_arbitration_flags_count> m_flags; // 0x50
    unsigned long m_failsafe_start_time; // 0x54
    e_arbitration_failsafe_stage m_failsafe_stage; // 0x58
    s_arbitration_registration_result m_arbitration_registration_results; // 0x60
};

/* ---------- prototypes */

/* ---------- globals */

extern char const * k_arbitration_failsafe_stage_descriptions[];

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_ARBITRATION_H__
