#ifndef __NETWORK_SESSION_PARAMETER_TYPES_H__
#define __NETWORK_SESSION_PARAMETER_TYPES_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_network_session_parameter_type
{
    k_network_session_parameter_type_none = -1,
    _network_session_parameter_0 = 0,
    _network_session_parameter_1 = 1,
    _network_session_parameter_2 = 2,
    _network_session_parameter_3 = 3,
    _network_session_parameter_5 = 5,
    _network_session_parameter_6 = 6,
    _network_session_parameter_7 = 7,
    _network_session_parameter_8 = 8,
    _network_session_parameter_9 = 9,
    _network_session_parameter_10 = 10,
    _network_session_parameter_11 = 11,
    _network_session_parameter_12 = 12,
    _network_session_parameter_13 = 13,
    _network_session_parameter_14 = 14,
    _network_session_parameter_15 = 15,
    _network_session_parameter_16 = 16,
    _network_session_parameter_17 = 17,
    _network_session_parameter_18 = 18,
    _network_session_parameter_19 = 19,
    _network_session_parameter_22 = 22,
    _network_session_parameter_23 = 23,
    _network_session_parameter_27 = 27,
    _network_session_parameter_28 = 28,
    _network_session_parameter_29 = 29,
    _network_session_parameter_30 = 30,
    _network_session_parameter_31 = 31,
    _network_session_parameter_32 = 32,
    _network_session_parameter_33 = 33,
    _network_session_parameter_34 = 34,
    _network_session_parameter_35 = 35,
    _network_session_parameter_36 = 36,
    _network_session_parameter_37 = 37,
    _network_session_parameter_38 = 38,
    _network_session_parameter_39 = 39,
    _network_session_parameter_40 = 40,
    _network_session_parameter_41 = 41,
    _network_session_parameter_42 = 42,
    _network_session_parameter_43 = 43,
    _network_session_parameter_44 = 44,
    _network_session_parameter_45 = 45,
    _network_session_parameter_51 = 51,
    _network_session_parameter_52 = 52,
    // names from the registration strings
    _network_session_parameter_session_size = 0,
    _network_session_parameter_life_cycle = 1,
    _network_session_parameter_privacy_mode = 2,
    _network_session_parameter_ui_game_mode = 3,
    _network_session_parameter_start_mode = 4,
    _network_session_parameter_end_game = 5,
    _network_session_parameter_map = 6,
    _network_session_parameter_initial_participants = 7,
    _network_session_parameter_game_instance = 8,
    _network_session_parameter_random_seed = 9,
    _network_session_parameter_language = 10,
    _network_session_parameter_determinism_version = 11,
    _network_session_parameter_simulation_protocol = 12,
    _network_session_parameter_campaign_difficulty = 13,
    _network_session_parameter_active_skulls = 14,
    _network_session_parameter_campaign_metagame_scoring = 15,
    _network_session_parameter_campaign_insertion_point = 16,
    _network_session_parameter_game_variant = 17,
    _network_session_parameter_map_variant = 18,
    _network_session_parameter_saved_film = 19,
    _network_session_parameter_game_start_status = 20,
    _network_session_parameter_countdown_timer = 21,
    _network_session_parameter_requested_remote_join_data = 22,
    _network_session_parameter_remote_join_data = 23,
    _network_session_parameter_active_roster_outgoing_join_request = 24,
    _network_session_parameter_active_roster_outgoing_join_data = 25,
    _network_session_parameter_active_roster_incoming_join_data = 26,
    _network_session_parameter_matchmaking_arbitration_nonce = 27,
    _network_session_parameter_host_selected = 28,
    _network_session_parameter_matchmaking_hopper_list = 29,
    _network_session_parameter_matchmaking_requested_hopper = 30,
    _network_session_parameter_matchmaking_hopper = 31,
    _network_session_parameter_matchmaking_abort_requested = 32,
    _network_session_parameter_matchmaking_preferences = 33,
    _network_session_parameter_matchmaking_progress = 34,
    _network_session_parameter_matchmaking_progress_search_criteria = 35,
    _network_session_parameter_matchmaking_assembly_peer_evict_mask = 36,
    _network_session_parameter_matchmaking_rematch_data = 37,
    _network_session_parameter_matchmaking_hopper_statistics = 38,
    _network_session_parameter_matchmaking_tip = 39,
    _network_session_parameter_matchmaking_messaging = 40,
    _network_session_parameter_matchmaking_voting_results = 41,
    _network_session_parameter_matchmaking_voting_rounds = 42,
    _network_session_parameter_matchmaking_voting_descriptions = 43,
    _network_session_parameter_matchmaking_game_configuration = 44,
    _network_session_parameter_synchronous_out_of_sync = 45,
    _network_session_parameter_request_campaign_quit = 46,
    _network_session_parameter_leader_properties = 47,
    _network_session_parameter_synchronous_halt_state = 48,
    _network_session_parameter_speculative_migration = 49,
    _network_session_parameter_voice_repeater = 50,
    _network_session_parameter_scoreboard_quality = 51,
    _network_session_parameter_network_quality = 52,
    k_network_session_parameter_type_count = 53
};

/* ---------- definitions */

typedef c_flags<e_network_session_parameter_type, unsigned __int64, k_network_session_parameter_type_count> t_network_session_parameter_mask;
typedef c_flags_no_init<e_network_session_parameter_type, unsigned __int64, k_network_session_parameter_type_count> t_network_session_parameter_mask_no_init;

extern void network_session_parameter_types_register(class c_network_session_parameter_type_collection * session_parameter_types);
/* ---------- prototypes */

inline e_network_session_parameter_type operator++(e_network_session_parameter_type & value, int)
{
    e_network_session_parameter_type old_value = value;
    value = static_cast<e_network_session_parameter_type>(value + 1);
    return old_value;
}

/* ---------- globals */

static t_network_session_parameter_mask const k_network_session_parameter_high_priority_mask =
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_0) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_1) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_2) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_3);

static t_network_session_parameter_mask const k_network_session_parameters_activities_mask =
    t_network_session_parameter_mask(0ULL);

static t_network_session_parameter_mask const k_network_session_parameters_campaign_mask =
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_6) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_8) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_9) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_10) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_11) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_12) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_17) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_13) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_14) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_15) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_16) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_7);

static t_network_session_parameter_mask const k_network_session_parameters_survival_mask =
    k_network_session_parameters_campaign_mask;

static t_network_session_parameter_mask const k_network_session_parameters_matchmaking_mask =
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_22) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_23) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_27) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_28) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_29) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_30) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_31) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_32) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_33) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_34) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_35) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_36) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_37) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_38) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_39) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_40) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_41) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_42) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_43) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_44);

static t_network_session_parameter_mask const k_network_session_parameters_multiplayer_mask =
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_6) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_8) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_9) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_12) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_17) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_18) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_7) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_5);

static t_network_session_parameter_mask const k_network_session_parameters_map_editor_mask =
    k_network_session_parameters_multiplayer_mask;

static t_network_session_parameter_mask const k_network_session_parameters_theatre_mask =
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_6) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_19);

static t_network_session_parameter_mask const k_network_session_parameters_game_settings_mask =
    k_network_session_parameters_activities_mask |
    k_network_session_parameters_campaign_mask |
    k_network_session_parameters_matchmaking_mask |
    k_network_session_parameters_multiplayer_mask |
    k_network_session_parameters_map_editor_mask |
    k_network_session_parameters_theatre_mask |
    k_network_session_parameters_survival_mask;

#endif // __NETWORK_SESSION_PARAMETER_TYPES_H__
