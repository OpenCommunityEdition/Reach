#pragma once
#ifndef __NETWORK_LIFE_CYCLE_H__
#define __NETWORK_LIFE_CYCLE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_configuration.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\logic_matchmaking_desirability.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum e_life_cycle_session_type
{
    k_life_cycle_session_type_none = -1,
    _life_cycle_session_type_squad = 0,
    _life_cycle_session_type_posse = 1,
    _life_cycle_session_type_group = 2,
    k_life_cycle_session_type_count = 3
};

enum e_life_cycle_state
{
    _life_cycle_state_none = 0,
    _life_cycle_state_pre_game = 1,
    _life_cycle_state_start_game = 2,
    _life_cycle_state_in_game = 3,
    _life_cycle_state_end_game_write_stats = 4,
    _life_cycle_state_leaving = 5,
    _life_cycle_state_joining = 6,
    _life_cycle_state_matchmaking_start = 7,
    _life_cycle_state_matchmaking_recycle = 8,
    _life_cycle_state_matchmaking_find_and_assemble_team = 9,
    _life_cycle_state_matchmaking_assemble_team = 10,
    _life_cycle_state_matchmaking_find_and_assemble_match = 11,
    _life_cycle_state_matchmaking_assemble_match = 12,
    _life_cycle_state_matchmaking_arbitration = 13,
    _life_cycle_state_matchmaking_select_host = 14,
    _life_cycle_state_matchmaking_prepare_map = 15,
    _life_cycle_state_in_match = 16,
    _life_cycle_state_end_match_write_stats = 17,
    _life_cycle_state_matchmaking_prepare_rematch = 18,
    _life_cycle_state_post_match = 19,
    k_life_cycle_state_count
};

enum e_life_cycle_mode
{
    _life_cycle_mode_active = 0,
    _life_cycle_mode_disbanding = 1,
    _life_cycle_mode_sleeping = 2,
    k_life_cycle_mode_count = 3
};

enum e_life_cycle_disbanding_reason
{
    _life_cycle_disbanding_reason_none = 0,
    _life_cycle_disbanding_reason_searching_too_long = 1,
    _life_cycle_disbanding_reason_searching_too_long_pre_game = 2,
    _life_cycle_disbanding_reason_cant_update_posse = 3,
    _life_cycle_disbanding_reason_cant_update_group = 4,
    _life_cycle_disbanding_reason_missing_session_parameters = 5,
    _life_cycle_disbanding_reason_composition_invalid = 6,
    _life_cycle_disbanding_reason_recycle_idle_controller = 7,
    _life_cycle_disbanding_reason_recycle_cant_start_matchmaking = 8,
    _life_cycle_disbanding_reason_recycle_failed_to_create_group = 9,
    _life_cycle_disbanding_reason_recycle_failed_to_create_group_preconditions = 10,
    _life_cycle_disbanding_reason_recycle_group_became_unestablished = 11,
    _life_cycle_disbanding_reason_recycle_peers_failed_to_join_group = 12,
    _life_cycle_disbanding_reason_recycle_waiting_for_sync = 13,
    _life_cycle_disbanding_reason_assemble_posse_member_evicted = 14,
    _life_cycle_disbanding_reason_arbitration_initial_host_left = 15,
    _life_cycle_disbanding_reason_arbitration_exceeded_establishment_and_connectivity_time = 16,
    _life_cycle_disbanding_reason_arbitration_hit_failsafe_timer = 17,
    _life_cycle_disbanding_reason_arbitration_group_became_invalid = 18,
    _life_cycle_disbanding_reason_arbitration_teams_became_invalid = 19,
    _life_cycle_disbanding_reason_arbitration_peer_failed_arbitration = 20,
    _life_cycle_disbanding_reason_arbitration_host_failed_arbitration = 21,
    _life_cycle_disbanding_reason_arbitration_failed_to_resolve_results = 22,
    _life_cycle_disbanding_reason_arbitration_failed_to_pick_teams = 23,
    _life_cycle_disbanding_reason_arbitration_no_potential_hosts = 24,
    _life_cycle_disbanding_reason_arbitration_failed_to_set_initial_participants = 25,
    _life_cycle_disbanding_reason_arbitration_missing_session_parameters = 26,
    _life_cycle_disbanding_reason_arbitration_peer_failed_to_start_match = 27,
    _life_cycle_disbanding_reason_arbitration_failed_to_write_initial_stats = 28,
    _life_cycle_disbanding_reason_select_host_no_potential_hosts = 29,
    _life_cycle_disbanding_reason_failed_to_pick_voting_round = 30,
    _life_cycle_disbanding_reason_out_of_load_failures = 31,
    _life_cycle_disbanding_reason_all_peers_failed_to_load_map = 32,
    _life_cycle_disbanding_reason_host_failed_to_load_map = 33,
    k_life_cycle_disbanding_reason_count = 34
};

enum e_network_lost_connection_type;
enum e_network_session_boot_reason;

enum e_life_cycle_matchmaking_progress_type
{
    _life_cycle_matchmaking_progress_none = 0,
    _life_cycle_matchmaking_progress_searching_for_match = 1,
    _life_cycle_matchmaking_progress_assembling_match = 2,
    _life_cycle_matchmaking_progress_setting_up_match = 3,
    _life_cycle_matchmaking_progress_configuring_match = 4,
    _life_cycle_matchmaking_progress_post_match = 5,
    k_life_cycle_matchmaking_progress_type_count = 6
};

enum e_matchmaking_configuring_match_state
{
    _matchmaking_configuring_match_none = 0,
    _matchmaking_configuring_match_voting = 1,
    _matchmaking_configuring_match_loading_no_majority = 2,
    _matchmaking_configuring_match_loading_majority = 3,
    _matchmaking_configuring_match_vetoed_countdown = 4,
    _matchmaking_configuring_match_load_failure_countdown = 5,
    _matchmaking_configuring_match_countdown = 6,
    k_matchmaking_configuring_match_state_count = 7
};

enum e_life_cycle_matchmaking_progress_configuring_match_flags
{
    _life_cycle_matchmaking_progress_configuring_match_flag_0 = 0,
    _life_cycle_matchmaking_progress_configuring_match_flag_1 = 1,
    _life_cycle_matchmaking_progress_configuring_match_vote_counts_visible_bit = 2,
    _life_cycle_matchmaking_progress_configuring_match_voting_visible_bit = 3,
    _life_cycle_matchmaking_progress_configuring_match_votes_hidden_until_complete_bit = 4,
    k_life_cycle_matchmaking_progress_configuring_match_flags_count = 5
};

enum e_network_session_qos_status_data_type
{
    _network_session_qos_status_data_none = 0,
    _network_session_qos_status_data_squad = 1,
    _network_session_qos_status_data_matchmaking = 2,
    k_network_session_qos_status_data_type_count
};

enum e_matchmaking_search_query_state
{
    _matchmaking_search_query_state_none = 0,
    _matchmaking_search_query_state_1 = 1,
    _matchmaking_search_query_state_2 = 2,
    k_matchmaking_search_query_state_count = 3
};

enum e_replicated_life_cycle_matchmaking_query_result_state
{
    _replicated_life_cycle_matchmaking_query_result_state_none = 0,
    _replicated_life_cycle_matchmaking_query_result_state_qos_needed = 1,
    _replicated_life_cycle_matchmaking_query_result_state_probe_completed = 2,
    _replicated_life_cycle_matchmaking_query_result_state_full_qos_completed = 3,
    _replicated_life_cycle_matchmaking_query_result_state_joining = 4,
    _replicated_life_cycle_matchmaking_query_result_state_unsuitable = 5,
    k_replicated_life_cycle_matchmaking_query_result_state_count = 6
};

enum e_matchmaking_voting_description_flags
{
    _matchmaking_voting_description_firefight_map_bit = 0,
    _matchmaking_voting_description_campaign_difficulty_bit = 1,
    k_matchmaking_voting_description_flags_count = 2
};

/* ---------- definitions */

class c_bitstream;
enum e_campaign_difficulty_level;
enum e_network_session_class;
enum e_network_join_refuse_reason;
class c_network_session;
class c_network_session_manager;
class c_network_channel_manager;
struct s_network_session_find_host_results;

struct s_matchmaking_search_party_properties;

struct s_campaign_id_string_resolver;

struct s_network_session_status_game_data
{
    e_game_engine_type game_engine_type;                                                              // 0x00
    s_static_string<16> playlist_name;                                                                // 0x04
    unsigned char m_pad_14[2];                                                                        // 0x14
    c_static_wchar_string<16> game_variant_name;                                                      // 0x16
    unsigned char m_pad_36[2];                                                                        // 0x36
    c_static_wchar_string<16> map_variant_name;                                                       // 0x38
    unsigned char m_pad_58;                                                                           // 0x58
    c_enum<e_campaign_id, char, _campaign_id_none, 4, s_campaign_id_string_resolver> campaign_id;     // 0x59
    unsigned char m_pad_5A[2];                                                                        // 0x5A
    e_campaign_difficulty_level campaign_difficulty_level;                                            // 0x5C
    e_map_id map_id;                                                                                  // 0x60
    bool has_teams;                                                                                   // 0x64
    unsigned char m_pad_65;                                                                           // 0x65
    short target_score;                                                                               // 0x66
    short current_score;                                                                              // 0x68
    unsigned char m_pad_6A[2];                                                                        // 0x6A
    long game_engine_timer_type;                                                                      // 0x6C
    long game_engine_timer_seconds;                                                                   // 0x70
    unsigned char m_pad_74[4];                                                                        // 0x74
};
typedef char s_network_session_status_game_data_size_check[sizeof(s_network_session_status_game_data) == 0x78 ? 1 : -1];

struct s_network_session_status_data_player
{
    s_network_session_status_data_player(void);
    unsigned char m_pad_00;
    s_player_identifier player_identifier; // 0x01
    unsigned char m_pad_09[0x30 - 0x09];
    unsigned __int64 xuid; // 0x30
    unsigned char m_pad_38[0xF8 - 0x38];
};
typedef char s_network_session_status_data_player_size_check[sizeof(s_network_session_status_data_player) == 0xF8 ? 1 : -1];

struct s_network_session_status_data_game_details
{
    unsigned char m_pad_00[2];                                                              // 0x00
    s_network_session_privacy_mode privacy_mode;                                            // 0x02
    c_enum<e_life_cycle_state, unsigned char, 0, k_life_cycle_state_count> life_cycle_state; // 0x06
    unsigned char m_pad_07[3];                                                              // 0x07
    s_transport_session_description description;                                            // 0x0A
    unsigned char m_pad_46[0x58 - 0x46];                                                    // 0x46
    union
    {
    unsigned __int64 m_optional_game_details[(0x1078 - 0x58) / sizeof(unsigned __int64)];   // 0x58
        struct
        {
            unsigned char m_pad_58[0x7A - 0x58];
            short player_count; // 0x7A
            unsigned char m_pad_7C[0x80 - 0x7C];
            s_static_array<s_network_session_status_data_player, k_network_maximum_players_per_session> players; // 0x80
        };
        struct
        {
            c_static_wchar_string<16> film_name;                                            // 0x58
            unsigned char m_pad_78[0x1000 - 0x78];                                          // 0x78
            s_network_session_status_game_data game_data;                                   // 0x1000
        };
        struct
        {
            unsigned char m_pad_58_presence[0x1060 - 0x58];                                 // 0x58
            long session_status_value;                                                      // 0x1060
            bool in_matchmaking;                                                            // 0x1064
        };
    };
};

struct s_network_session_status_data
{
    s_network_session_status_data(void);
    unsigned char m_pad_00[0x10]; // 0x0000
    e_network_session_qos_status_data_type session_mode; // 0x0010
    unsigned char m_pad_14[0x18 - 0x14];
    s_network_session_status_data_game_details game_details;    // 0x0018
    s_matchmaking_gather_party_properties gather_party_properties; // 0x1090
    unsigned char m_pad_126C[4];
};

typedef char s_network_session_status_data_size_check[sizeof(s_network_session_status_data) == 4720 ? 1 : -1];

struct s_replicated_life_cycle_matchmaking_progress_search_criteria
{
    long searching_party_size_min;
    long searching_party_size_max;
    bool search_party_big_and_mixed;
    unsigned char m_pad_09[3];
    long hopper_required_player_count;
    long hopper_preferred_player_count;
};

struct s_replicated_life_cycle_matchmaking_progress_searching
{
    t_matchmaking_preference_flags search_preference;
    unsigned char m_pad_01[3];
    s_replicated_life_cycle_matchmaking_progress_search_criteria search_criteria;
    long search_stage;
    long field_1C;
    long contacted_session_count;
    long potential_session_count;
    long search_queries_submitted;
    unsigned char m_pad_2C[0x20];
};

struct s_replicated_life_cycle_matchmaking_query_result
{
    c_enum_no_init<e_replicated_life_cycle_matchmaking_query_result_state, unsigned char, 0, k_replicated_life_cycle_matchmaking_query_result_state_count> state;
};

struct s_replicated_life_cycle_matchmaking_progress_searching_for_match
{
    long search_stage;
    c_enum_no_init<e_matchmaking_search_query_state, unsigned char, 0, k_matchmaking_search_query_state_count> query_stage;
    unsigned char m_pad_05[3];
    long contacted_session_count;
    long potential_session_count;
    long search_queries_submitted;
    long qos_listener_data_replies_sent;
    s_static_array<s_replicated_life_cycle_matchmaking_query_result, 25> query_results;
};

struct s_replicated_life_cycle_matchmaking_progress_assembling_match
{
    long give_up_timer_seconds;
    long give_up_timer_maximum_seconds;
    long qos_listener_data_replies_sent;
};

struct s_replicated_life_cycle_progress_post_match
{
    bool countdown_running;
    unsigned char m_pad_01[3];
    long countdown_timer;
};

struct s_replicated_life_cycle_matchmaking_progress_assembling
{
    t_matchmaking_preference_flags search_preference;
    unsigned char m_pad_01[3];
    s_replicated_life_cycle_matchmaking_progress_search_criteria search_criteria;
    s_replicated_life_cycle_matchmaking_progress_assembling_match assembling_match;
    unsigned char m_pad_24[4];
};

struct s_replicated_life_cycle_matchmaking_progress_setting_up_match
{
    s_replicated_life_cycle_matchmaking_progress_search_criteria search_criteria;
};

struct s_network_session_parameter_matchmaking_voting_description_file
{
    c_static_wchar_string<16> display_name;
};

struct s_network_session_parameter_matchmaking_voting_description
{
    c_flags<e_matchmaking_voting_description_flags, unsigned char, k_matchmaking_voting_description_flags_count> flags; // 0x00
    unsigned char m_pad_01[3];
    long game_set_entry_index; // 0x04
    long map_id; // 0x08
    s_network_session_parameter_matchmaking_voting_description_file game_variant; // 0x0C
    s_network_session_parameter_matchmaking_voting_description_file map_variant; // 0x2C
    e_campaign_difficulty_level campaign_difficulty; // 0x4C
}; // 0x50

struct s_network_session_parameter_matchmaking_peer_voting_results
{
    c_flags_no_init<unsigned long, unsigned char, 4> vote_flags;
};

struct s_network_session_parameter_matchmaking_voting_descriptions
{
    long round_index; // 0x00
    long voting_option_count; // 0x04
    s_static_array<s_network_session_parameter_matchmaking_voting_description, 3> voting_descriptions; // 0x08
    bool veto_option_available; // 0xF8
    unsigned char m_pad_F9[3];
}; // 0xFC

struct s_network_session_parameter_life_cycle
{
    c_enum<e_life_cycle_state, unsigned char, _life_cycle_state_none, k_life_cycle_state_count> state; // 0x0
    c_enum<e_life_cycle_mode, unsigned char, _life_cycle_mode_active, k_life_cycle_mode_count> mode; // 0x1
    unsigned char m_pad_02[2];
    long state_token; // 0x4
    c_enum<e_life_cycle_disbanding_reason, unsigned char, _life_cycle_disbanding_reason_none, k_life_cycle_disbanding_reason_count> disbanding_reason; // 0x8
    unsigned char m_pad_09[3];
}; // 0xC

struct s_network_session_parameter_matchmaking_voting_results
{
    long round_index; // 0x00
    c_flags_no_init<unsigned long, unsigned long, 16> peer_voted_flags; // 0x04
    s_static_array<s_network_session_parameter_matchmaking_peer_voting_results, 16> peer_voting_results; // 0x08
}; // 0x18

struct s_replicated_life_cycle_matchmaking_progress_configuring_match
{
    c_enum_no_init<e_matchmaking_configuring_match_state, e_matchmaking_configuring_match_state, _matchmaking_configuring_match_none, k_matchmaking_configuring_match_state_count> state; // 0x00
    long voting_round; // 0x04
    long countdown_timer; // 0x08
    long map_load_progress; // 0x0C
    long voted_option_index; // 0x10
}; // 0x14

struct s_life_cycle_matchmaking_progress_configuring_match
{
    s_replicated_life_cycle_matchmaking_progress_configuring_match configuring_progress; // 0x000
    s_network_session_parameter_matchmaking_voting_descriptions voting_descriptions; // 0x014
    s_network_session_parameter_matchmaking_voting_results voting_results; // 0x110
    s_static_array<unsigned long, 4> vote_counts; // 0x128
    c_flags_no_init<e_life_cycle_matchmaking_progress_configuring_match_flags, unsigned char, k_life_cycle_matchmaking_progress_configuring_match_flags_count> flags; // 0x138
    unsigned char m_pad_139[3];
    long local_peer_index; // 0x13C
    long local_peer_player_count; // 0x140
    long number_of_votes_per_peer; // 0x144
}; // 0x148

struct s_replicated_life_cycle_matchmaking_progress
{
    c_enum_no_init<e_life_cycle_matchmaking_progress_type, e_life_cycle_matchmaking_progress_type, _life_cycle_matchmaking_progress_none, k_life_cycle_matchmaking_progress_type_count> progress_type; // 0x00
    union
    {
        s_replicated_life_cycle_matchmaking_progress_searching_for_match searching_for_match;
        s_replicated_life_cycle_matchmaking_progress_assembling_match assembling_match;
        s_replicated_life_cycle_matchmaking_progress_configuring_match configuring_match;
        s_replicated_life_cycle_progress_post_match post_match;
    }; // 0x04
}; // 0x38

struct s_replicated_life_cycle_matchmaking_progress_post_match
{
    s_replicated_life_cycle_progress_post_match progress;
    e_posse_formation posse_formation;
};

struct s_life_cycle_matchmaking_progress_common
{
    wchar_t hopper_name[32];
    long current_squad_player_count;
    long current_group_player_count;
    bool hopper_is_ranked;
    bool hopper_is_team;
    unsigned char m_pad_4A[2];
};

struct s_life_cycle_matchmaking_progress
{
    s_life_cycle_matchmaking_progress(void);

    e_life_cycle_matchmaking_progress_type progress_type;
    s_life_cycle_matchmaking_progress_common common;
    s_replicated_life_cycle_matchmaking_progress_searching searching;
    s_replicated_life_cycle_matchmaking_progress_assembling assembling;
    s_replicated_life_cycle_matchmaking_progress_setting_up_match setting_up_match;
    s_life_cycle_matchmaking_progress_configuring_match configuring_match;
    s_replicated_life_cycle_matchmaking_progress_post_match post_match;
};

/* ---------- prototypes */

extern bool network_initialized(void);
extern bool network_life_cycle_game_is_in_progress(void);
extern bool network_life_cycle_in_game(void);
extern bool network_life_cycle_in_group_session(c_network_session ** out_session);
extern bool network_life_cycle_in_squad_session(c_network_session ** out_session);
extern bool network_life_cycle_in_target_session(c_network_session ** out_session);
extern c_network_session * network_life_cycle_get_squad_session_for_join(void);
extern c_network_session * network_life_cycle_get_posse_session_for_join(void);
extern c_network_session * network_life_cycle_get_group_session_for_join(void);
extern c_network_session * network_life_cycle_get_target_session_for_join(void);
extern void network_life_cycle_swap_squad_sessions(void);
extern void network_life_cycle_swap_target_and_posse_sessions(void);
extern void network_life_cycle_swap_target_and_group_sessions(void);
extern void network_life_cycle_pause(char const * state_string, bool enabled);
extern void network_life_cycle_display_state_strings(void);
extern void network_life_cycle_notify_lost_connection(e_network_lost_connection_type lost_connection_type);
extern void network_life_cycle_notify_booted_from_session(e_network_session_boot_reason boot_reason);
extern e_life_cycle_session_type network_life_cycle_in_interactive_session(c_network_session ** out_session);
extern bool network_life_cycle_can_change_network_files(void);
extern bool network_life_cycle_session_should_use_posse_membership_for_election(c_network_session const * session);
extern bool network_life_cycle_session_should_handoff_on_reestablish_after_election(c_network_session const * session);
extern bool network_life_cycle_session_should_migrate_on_disband_and_reestablish(c_network_session const * session);
extern bool network_life_cycle_session_should_track_peer_leave_reasons(c_network_session const * session);
extern void network_life_cycle_notify_disband_and_reestablish(c_network_session const * session);
extern bool network_life_cycle_should_show_scoreboard_during_start_game(void);
extern void network_life_cycle_set_host_selection_data(s_network_session_find_host_results const * host_selection_results);
extern bool network_life_cycle_in_matchmaking(void);
extern bool network_life_cycle_in_matchmaking_prepare_map(void);
extern bool network_life_cycle_in_matchmaking_and_tracking_badness(void);
extern bool network_life_cycle_state_in_matchmaking(e_life_cycle_state life_cycle_state);
extern e_network_join_refuse_reason network_squad_session_is_joinable(void);
extern long network_squad_session_get_host_player_index(void);
extern bool network_squad_session_set_closed_by_user(bool closed_by_user);
extern bool network_session_interface_get_squad_session(c_network_session ** out_session);
extern bool network_life_cycle_get_channel_manager(c_network_channel_manager ** out_channel_manager);
extern e_life_cycle_state network_life_cycle_get_state(void);
extern t_network_session_matchmaking_composition_build_flags network_life_cycle_get_matchmaking_composition_build_flags(void);
extern void network_life_cycle_notify_out_of_sync(bool determinism_failure);
extern bool network_life_cycle_in_posse_session(c_network_session ** out_session);
extern bool network_life_cycle_get_matchmaking_search_party_properties(s_matchmaking_search_party_properties * search_party_properties_out);
extern e_life_cycle_session_type network_life_cycle_get_session_type(c_network_session const * session);
extern bool network_life_cycle_session_issues_security_challenges(c_network_session const * session);
extern bool network_life_cycle_in_system_link_advertisable_session(c_network_session ** out_session);
extern bool squad_status_build(s_network_session_status_data * out_status, bool a2);
extern void squad_status_encode(c_bitstream * packet, s_network_session_status_data const * status_data);
extern bool squad_status_decode(c_bitstream * packet, s_network_session_status_data * status_data);
extern void squad_status_clear_for_comparison(s_network_session_status_data * status_data);
extern void network_session_qos_status_initialize(s_network_session_status_data * status_data);
extern void network_force_host_by_machine_name_local_only(char const * machine_name);
extern void network_force_squad_host_by_machine_name_local_only(char const * machine_name);
extern void network_force_posse_host_by_machine_name_local_only(char const * machine_name);
extern void network_force_group_host_by_machine_name_local_only(char const * machine_name);
extern void network_life_cycle_abort_matchmaking(void);
extern bool network_life_cycle_create_local_squad(e_network_session_class session_class);
extern void network_life_cycle_update(void);
extern void network_life_cycle_get_matchmaking_progress(s_life_cycle_matchmaking_progress * progress_out);
extern bool network_squad_session_set_hopper(unsigned short hopper_identifier);
extern unsigned short network_squad_session_get_hopper(void);
extern bool network_squad_session_set_matchmaking_preferences(t_matchmaking_preference_flags preferences);
extern t_matchmaking_preference_flags network_squad_session_get_matchmaking_search_preference(void);
extern bool network_squad_session_get_hopper_statistics(unsigned short hopper_identifier, s_matchmaking_single_hopper_statistics * hopper_statistics);
extern bool network_squad_session_get_current_hopper_statistics(s_matchmaking_single_hopper_statistics * hopper_statistics);
extern bool network_squad_session_set_matchmaking_tip(long matchmaking_tip_index);
extern long network_squad_session_get_matchmaking_tip(void);
extern bool network_life_cycle_initialize(c_network_channel_manager * channel_manager, c_network_session_manager * session_manager, c_network_session * squad, c_network_session * posse, c_network_session * group, c_network_session * target);
extern void network_life_cycle_dispose(void);
extern char const * network_life_cycle_get_status_string(void);
extern char const * network_life_cycle_get_session_state_description(c_network_session const * session);
extern char const * network_life_cycle_get_session_mode_description(c_network_session const * session);
extern char const * network_life_cycle_get_state_description(e_life_cycle_state life_cycle_state);
extern char const * network_life_cycle_get_mode_description(e_life_cycle_mode life_cycle_mode);
extern char const * network_life_cycle_get_session_description(c_network_session const * session);
extern char const * network_life_cycle_get_disbanding_reason_description(e_life_cycle_disbanding_reason disbanding_reason);
extern bool network_life_cycle_map_load_pending(void);
extern bool network_life_cycle_game_ending(void);
extern bool network_life_cycle_desires_qos_reply_block_for_group(void);
extern void network_life_cycle_request_leave(bool leave_and_disconnect);
extern bool network_life_cycle_is_leaving_and_disconnecting(void);
extern void network_life_cycle_prepare_for_squad_join(void);
extern void network_life_cycle_notify_core_load(void);
extern void network_life_cycle_end(void);
extern bool network_life_cycle_squad_is_offline(void);
extern bool network_life_cycle_can_abort_matchmaking(void);
extern bool network_life_cycle_can_handle_outgoing_active_roster_join_requests(void);
extern bool network_life_cycle_can_handle_incoming_active_roster_join_requests(void);
extern bool network_life_cycle_should_check_for_simulation_abort(void);
extern bool network_life_cycle_get_matchmaking_gather_party_properties(s_matchmaking_gather_party_properties * gather_party_properties);

class c_network_session_manager;

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LIFE_CYCLE_H__
