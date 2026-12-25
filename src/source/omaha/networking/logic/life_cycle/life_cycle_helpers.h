#pragma once
#ifndef __LIFE_CYCLE_HELPERS_H__
#define __LIFE_CYCLE_HELPERS_H__

/* ---------- headers */

#include "omaha\networking\logic\network_life_cycle.h"

#include "omaha\networking\logic\life_cycle\life_cycle_component_gather.h"
#include "omaha\networking\logic\life_cycle\life_cycle_component_search.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"

/* ---------- constants */

enum e_life_cycle_matchmaking_role
{
    _life_cycle_matchmaking_role_unknown = 0,
    _life_cycle_matchmaking_role_searching = 1,
    _life_cycle_matchmaking_role_gathering = 2
};

enum e_initial_participants_setup_flags
{
    _initial_participants_setup_matchmaking_bit = 0,
    _initial_participants_setup_modify_skill_update_weight_with_game_quality_bit = 1,
    k_initial_participants_setup_flags_count = 2
};

/* ---------- definitions */

class c_life_cycle_state_manager;

class c_game_variant;
class c_network_session;
struct s_network_session_matchmaking_composition;
struct game_player_options;
struct s_matchmaking_session_properties;
struct s_qos_listener_data;
struct s_matchmaking_search_party_properties;
struct s_matchmaking_gather_party_properties;

struct s_life_cycle_qos_listener_data
{
    void initialize(void);

    long m_unknown_00[2]; // 0x0
    unsigned long update_time; // 0x8
    long m_unknown_0C; // 0xC
}; // 0x10

class c_life_cycle_helpers
{
public:
    static void update_advertised_session(s_matchmaking_session_properties const * session_properties);
    static void close_advertised_session(c_network_session * session, bool a2);
    static void update_qos_listener_data(c_network_session * session, s_qos_listener_data * qos_listener_data);
    static void session_host_abort_matchmaking(c_network_session * session);
    static bool setup_initial_participants(c_network_session * session, c_flags<e_initial_participants_setup_flags, unsigned char, k_initial_participants_setup_flags_count> setup_flags);
    static void initial_participants_build_fireteam_indices(
        bool a1,
        c_network_session const * session,
        c_game_variant const * game_variant,
        game_player_options const * player_options,
        game_player_options * new_player_options);
    static void disband_session(c_network_session * session, e_life_cycle_disbanding_reason disbanding_reason);
    static void return_session_to_pre_game(c_network_session * session, e_life_cycle_disbanding_reason disbanding_reason);
    static void return_session_to_matchmaking_start(c_network_session * session, e_life_cycle_disbanding_reason disbanding_reason);
    static void return_session_to_matchmaking_recycle(c_network_session * session, e_life_cycle_disbanding_reason disbanding_reason);
    static bool session_state_valid_for_current_hopper(c_network_session const * session);
    static bool session_composition_valid_for_current_hopper(c_network_session const * session, e_life_cycle_session_type session_type);
    static bool session_peers_established_in_session(c_network_session const * session, c_network_session const * target_session);
    static bool session_has_full_team_for_team_matchmaking(c_network_session const * session);
    static bool session_has_minimum_player_and_peer_count_to_start_game_in_hopper(c_network_session const * session);
    static bool all_players_in_group_are_in_single_posse(c_network_session const * group_session);
    static void get_matchmaking_progress_for_search(c_network_session const * session, s_life_cycle_matchmaking_progress * progress);
    static void get_matchmaking_progress_for_setting_up_match(c_network_session * posse_session, c_network_session * group_session, s_life_cycle_matchmaking_progress * progress_out);
    static void update_search_progress(c_network_session * session, c_life_cycle_component_search const * component_search, c_network_session const * group_session, s_life_cycle_qos_listener_data * qos_listener_data);
    static void update_gather_progress(c_network_session * session, long gather_start_time, c_network_session const * qos_session, s_life_cycle_qos_listener_data * qos_listener_data);
    static void update_matchmaking_search_criteria(c_network_session * session, e_life_cycle_session_type session_type, c_network_session * party_session, e_life_cycle_session_type party_session_type, bool a5);
    static void matchmaking_update_required_files_for_hopper(c_network_session const * session);
    static bool all_peers_have_main_menu_ready(c_network_session const * session);
    static e_life_cycle_state session_get_life_cycle_state(c_network_session const * session);
    static long session_get_life_cycle_state_token(c_network_session const * session);
    static e_life_cycle_mode session_get_life_cycle_mode(c_network_session const * session);
    static e_life_cycle_disbanding_reason session_get_life_cycle_disbanding_reason(c_network_session const * session);
    static e_life_cycle_state_transition_type update_sleeping_squad_for_state_transition(c_life_cycle_state_manager * manager);
    static e_life_cycle_state_transition_type update_sleeping_posse_for_state_transition(c_life_cycle_state_manager * manager);
    static e_life_cycle_state_transition_type update_for_state_token_changes(
        c_life_cycle_state_manager * manager,
        long state_token,
        c_network_session const * session,
        e_life_cycle_state state,
        long entry_data_size,
        void const * entry_data);
    static void update_role_for_find_and_assemble(
        c_network_session * session,
        e_life_cycle_matchmaking_role * role,
        unsigned long * role_start_time,
        c_life_cycle_component_search * component_search,
        c_life_cycle_component_gather * component_gather,
        c_matchmaking_quality * matchmaking_quality,
        c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> gather_start_flags);
    static void update_role_for_assemble(
        c_network_session * session,
        long * established_player_count,
        unsigned long * established_player_count_time,
        c_life_cycle_component_search * component_search,
        c_life_cycle_component_gather * component_gather,
        c_matchmaking_quality * matchmaking_quality,
        t_life_cycle_component_gather_start_flags gather_start_flags);
    static bool get_search_party_properties(c_network_session const * session, c_life_cycle_component_search const * component_search, s_matchmaking_search_party_properties * search_party_properties);
    static bool get_gather_party_properties(c_network_session const * session, c_life_cycle_component_search const * component_search, c_life_cycle_component_gather const * component_gather, s_matchmaking_gather_party_properties * gather_party_properties);
    static bool is_gathering(c_life_cycle_component_gather const * component_gather);
    static bool target_session_state_valid_for_search_component(c_network_session const * target_session, c_life_cycle_component_search const * component_search);
    static bool pick_teams(c_network_session * session, e_life_cycle_session_type session_type, bool a3);
    static bool can_pick_teams_with_party_exclude_mask(c_network_session * session, e_life_cycle_session_type session_type, unsigned long party_exclude_mask);
    static void update_main_menu_precaching(void);
    static bool update_simulation_aborted(c_network_session * session, bool * handled_simulation_abort, unsigned long * simulation_aborted_timestamp);
    static void update_game_termination(c_network_session * session, unsigned __int64 game_instance, unsigned long * game_termination_timestamp, bool * game_terminated);
    static void update_sign_out_detection(bool * handled_sign_out, bool * sign_out_detected);
    static void handle_in_game_or_match_exit_for_game_results(void);
    static bool is_map_precached(c_network_session const * session, unsigned long * out_player_mask);
    static bool session_composition_valid_for_current_hopper_allow_player_drop(c_network_session const * session, e_life_cycle_session_type session_type, s_network_session_matchmaking_composition * composition);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HELPERS_H__
