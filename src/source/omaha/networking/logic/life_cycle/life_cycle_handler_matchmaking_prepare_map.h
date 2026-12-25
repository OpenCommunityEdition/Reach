#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_PREPARE_MAP_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_PREPARE_MAP_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

#include "networkinglib\life_cycle_state_handler.h"
#include "omaha\cache\security_functions.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

enum e_matchmaking_prepare_map_flags
{
    _matchmaking_prepare_map_host_bit = 0,
    _matchmaking_prepare_map_game_variant_downloading_bit = 1,
    _matchmaking_prepare_map_game_variant_failed_bit = 2,
    _matchmaking_prepare_map_game_variant_ready_bit = 3,
    _matchmaking_prepare_map_map_variant_downloading_bit = 4,
    _matchmaking_prepare_map_map_variant_failed_bit = 5,
    _matchmaking_prepare_map_map_variant_ready_bit = 6,
    _matchmaking_prepare_map_friends_leaderboard_queried_bit = 7,
    _matchmaking_prepare_map_auto_film_upload_bit = 8,
    k_matchmaking_prepare_map_flags_count = 9
};

/* ---------- definitions */

class c_life_cycle_state_manager;
struct s_game_set_entry;
struct s_game_set_file;

class c_life_cycle_state_handler_matchmaking_prepare_map :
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
        return "matchmaking-prepare-map";
    }
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    void handle_host_assumption(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
    void get_replicated_progress(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
    void set_replicated_progress(s_replicated_life_cycle_matchmaking_progress_configuring_match const * progress);
    void start_next_voting_round(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
    void initialize_replicated_progress_for_voting_round(long round_index, s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
    void reset_replicated_progress_timer(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
    void initialize_voting_results_for_voting_round(long round_index, s_network_session_parameter_matchmaking_voting_results * voting_results);
    void initialize_voting_descriptions_for_voting_round(long round_index, s_network_session_parameter_matchmaking_voting_round const * voting_round, e_hopper_game_type game_type, s_network_session_parameter_matchmaking_voting_descriptions * voting_descriptions);
    void update_voting(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
    void update_loading(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
    void update_countdown(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
    void update_option_loading(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress, s_network_session_parameter_matchmaking_voting_option const * voting_option);
    void update_game_configuration(s_game_set_entry const * game_set_entry);
    void update_map(s_game_set_entry const * game_set_entry);
    void update_game_variant_download(s_game_set_file const * game_variant_file);
    void update_map_variant_download(s_game_set_file const * map_variant_file, e_map_id map_id);
    void update_loading_progress(s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
    void update_friends_leaderboard_query(bool force_query);
    void update_matchmaking_quality_voting(void);
    void get_map_loading_progress(e_network_session_map_status * map_status, long * minimum_load_percentage, c_flags<long, unsigned long, 16> * failed_peers) const;
    void get_game_variant_loading_progress(bool * game_variant_loaded) const;
    void get_map_variant_loading_progress(bool * map_variant_loaded) const;
    e_matchmaking_load_failure_type get_load_failure(c_flags<long, unsigned long, 16> * failed_peers) const;
    bool get_session_voting_results(e_matchmaking_configuring_match_state state, bool hide_votes, long round_index, s_static_array<unsigned long, 4> * vote_counts) const;
    bool game_configuration_session_parameter_matches_game_set(s_game_set_entry const * game_set_entry);
    bool map_session_parameter_matches_game_set(s_game_set_entry const * game_set_entry);
    bool game_variant_session_parameter_matches_game_set(s_game_set_file const * game_set_file);
    bool map_variant_session_parameter_matches_game_set(s_game_set_file const * game_set_file);
    bool hopper_uses_game_variants(void) const;
    bool hopper_uses_map_variants(void) const;
    e_hopper_game_type hopper_get_game_type(void) const;
    void update_and_submit_matchmaking_quality(void);

    c_flags<e_matchmaking_prepare_map_flags, unsigned short, k_matchmaking_prepare_map_flags_count> m_flags; // 0x50
    unsigned long m_countdown_start_time; // 0x54
    unsigned long m_loading_start_time; // 0x58
    s_network_http_request_hash m_game_variant_hash; // 0x5C
    s_network_http_request_hash m_map_variant_hash; // 0x70
};

/* ---------- prototypes */

template<typename t_type>
extern t_type int_max(t_type const & a, t_type const & b);

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_PREPARE_MAP_H__
