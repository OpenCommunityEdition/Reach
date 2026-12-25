#pragma once
#ifndef __NETWORK_LIFE_CYCLE_H__
#define __NETWORK_LIFE_CYCLE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\logic_matchmaking_desirability.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\transport\transport_security.h"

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
    _life_cycle_state_3 = 3,
    _life_cycle_state_end_game_write_stats = 4,
    _life_cycle_state_in_game = 5,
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
    _life_cycle_disbanding_reason_select_host_no_potential_hosts = 29,
    _life_cycle_disbanding_reason_failed_to_pick_voting_round = 30,
    _life_cycle_disbanding_reason_out_of_load_failures = 31,
    _life_cycle_disbanding_reason_all_peers_failed_to_load_map = 32,
    _life_cycle_disbanding_reason_host_failed_to_load_map = 33,
    k_life_cycle_disbanding_reason_count = 34
};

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
    _matchmaking_configuring_match_1 = 1,
    _matchmaking_configuring_match_2 = 2,
    _matchmaking_configuring_match_3 = 3,
    _matchmaking_configuring_match_4 = 4,
    _matchmaking_configuring_match_5 = 5,
    _matchmaking_configuring_match_6 = 6,
    k_matchmaking_configuring_match_state_count = 7
};

enum e_life_cycle_matchmaking_progress_configuring_match_flags
{
    _life_cycle_matchmaking_progress_configuring_match_flag_0 = 0,
    _life_cycle_matchmaking_progress_configuring_match_flag_1 = 1,
    k_life_cycle_matchmaking_progress_configuring_match_flags_count = 5
};

enum e_matchmaking_voting_description_flags
{
    _matchmaking_voting_description_firefight_map_bit = 0,
    _matchmaking_voting_description_campaign_difficulty_bit = 1,
    k_matchmaking_voting_description_flags_count = 2
};

enum e_posse_formation
{
    _posse_formation_disabled = 0,
    _posse_formation_team = 1,
    _posse_formation_allied_team = 2,
    _posse_formation_group = 3,
    k_posse_formation_count = 4
};

/* ---------- definitions */

class c_bitstream;
enum e_network_session_class;
class c_network_session;
class c_network_channel_manager;
struct s_matchmaking_gather_party_properties;

struct s_matchmaking_search_party_properties;

struct s_network_session_status_data_game_details
{
    unsigned char m_pad_00[2];                                                              // 0x00
    s_network_session_privacy_mode privacy_mode;                                            // 0x02
    c_enum<e_life_cycle_state, unsigned char, 0, k_life_cycle_state_count> life_cycle_state; // 0x06
    unsigned char m_pad_07[3];                                                              // 0x07
    s_transport_session_description description;                                            // 0x0A
    unsigned char m_pad_46[4146];                                                           // 0x46
};

struct s_network_session_status_data
{
    s_network_session_status_data(void);
    unsigned char m_pad_00[24];                                 // 0x0000
    s_network_session_status_data_game_details game_details;    // 0x0018
    s_matchmaking_search_party_preferences search_party_preferences; // 0x1090
    s_matchmaking_session_properties session_properties; // 0x1098
    unsigned char m_pad_126C[4];
};
typedef char s_network_session_status_data_size_check[sizeof(s_network_session_status_data) == 4720 ? 1 : -1];

struct s_replicated_life_cycle_matchmaking_progress_search_criteria
{
    long searching_party_size_min;
    long searching_party_size_max;
    long field_08;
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

struct s_replicated_life_cycle_matchmaking_progress_assembling_match
{
    long give_up_timer_seconds;
    long field_04;
    long qos_listener_data_replies_sent;
};

struct s_replicated_life_cycle_progress_post_match
{
    bool countdown_running;
    unsigned char m_pad_01[3];
    long countdown_timer;
};

struct s_replicated_life_cycle_matchmaking_progress
{
    c_enum_no_init<e_life_cycle_matchmaking_progress_type, e_life_cycle_matchmaking_progress_type, _life_cycle_matchmaking_progress_none, k_life_cycle_matchmaking_progress_type_count> progress_type;
    union
    {
        s_replicated_life_cycle_matchmaking_progress_assembling_match assembling_match;
        s_replicated_life_cycle_progress_post_match post_match;
        unsigned char m_data[0x34];
    };
};

struct s_replicated_life_cycle_matchmaking_progress_assembling
{
    t_matchmaking_preference_flags search_preference;
    unsigned char m_pad_01[3];
    s_replicated_life_cycle_matchmaking_progress_search_criteria search_criteria;
    union
    {
        s_replicated_life_cycle_matchmaking_progress_assembling_match assembling_match;
        struct
        {
    long give_up_timer_seconds;
    long field_1C;
    long qos_listener_data_replies_sent;
        };
    };
    unsigned char m_pad_24[4];
};

struct s_replicated_life_cycle_matchmaking_progress_setting_up_match
{
    s_replicated_life_cycle_matchmaking_progress_search_criteria search_criteria;
};

template<long k_maximum_count>
class c_static_wchar_string
{
public:
    c_static_wchar_string(void);
    void clear(void);
    void set(wchar_t const * string);
    wchar_t const * get_string(void) const;
    operator wchar_t const *(void) const;

private:
    wchar_t m_string[k_maximum_count];
};

struct s_network_session_parameter_matchmaking_voting_description
{
    c_flags_no_init<e_matchmaking_voting_description_flags, unsigned char, k_matchmaking_voting_description_flags_count> flags;
    unsigned char m_pad_01[7];
    long map_id;
    c_static_wchar_string<16> game_variant_name;
    c_static_wchar_string<16> map_name;
    long campaign_difficulty; // 0x4C
};

struct s_network_session_parameter_matchmaking_peer_voting_results
{
    c_flags_no_init<unsigned long, unsigned char, 4> vote_flags;
};

struct s_network_session_parameter_matchmaking_voting_descriptions
{
    s_network_session_parameter_matchmaking_voting_descriptions(void);

    long round_index; // 0x00
    long voting_option_count; // 0x04
    s_static_array<s_network_session_parameter_matchmaking_voting_description, 3> voting_descriptions; // 0x08
    bool veto_option_available; // 0xF8
    unsigned char m_pad_F9[3];
}; // 0xFC

struct s_replicated_life_cycle_matchmaking_progress_configuring_match
{
    c_enum_no_init<e_matchmaking_configuring_match_state, e_matchmaking_configuring_match_state, _matchmaking_configuring_match_none, k_matchmaking_configuring_match_state_count> state;
    long field_04;
    long give_up_timer_seconds;
    long max_countdown;
    long field_10;
    long field_14;
    long field_18;
    s_static_array<s_network_session_parameter_matchmaking_voting_description, 3> voting_descriptions;
    bool field_10C;
    unsigned char m_pad_10D[3];
    long field_110;
    c_flags_no_init<unsigned long, unsigned long, 16> voting_results_valid_mask;
    s_static_array<s_network_session_parameter_matchmaking_peer_voting_results, 16> peer_voting_results;
    unsigned char m_pad_128[0x10];
    c_flags_no_init<e_life_cycle_matchmaking_progress_configuring_match_flags, unsigned char, k_life_cycle_matchmaking_progress_configuring_match_flags_count> flags;
    unsigned char m_pad_139[0x0F];
};

struct s_replicated_life_cycle_matchmaking_progress_post_match
{
    union
    {
        s_replicated_life_cycle_progress_post_match progress;
        struct
        {
    bool countdown_running;
    unsigned char m_pad_01[3];
    long countdown_timer;
        };
    };
    e_posse_formation posse_formation;
};

struct s_life_cycle_matchmaking_progress_common
{
    wchar_t hopper_name[32];
    long current_squad_player_count;
    long current_group_player_count;
    bool field_48;
    bool field_49;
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
    s_replicated_life_cycle_matchmaking_progress_configuring_match configuring_match;
    s_replicated_life_cycle_matchmaking_progress_post_match post_match;
};

/* ---------- prototypes */

extern bool network_initialized(void);
extern bool network_life_cycle_game_is_in_progress(void);
extern bool network_life_cycle_in_game(void);
extern bool network_life_cycle_in_group_session(c_network_session ** out_session);
extern bool network_life_cycle_in_squad_session(c_network_session ** out_session);
extern bool network_life_cycle_in_target_session(c_network_session ** out_session);
extern bool network_life_cycle_in_matchmaking(void);
extern bool network_session_interface_get_squad_session(c_network_session ** out_session);
extern bool network_life_cycle_get_channel_manager(c_network_channel_manager ** out_channel_manager);
extern e_life_cycle_state network_life_cycle_get_state(void);
extern t_network_session_matchmaking_composition_build_flags network_life_cycle_get_matchmaking_composition_build_flags(void);
extern bool network_life_cycle_get_matchmaking_search_party_properties(s_matchmaking_search_party_properties * search_party_properties_out);
extern e_life_cycle_session_type network_life_cycle_get_session_type(c_network_session const * session);
extern bool network_life_cycle_session_issues_security_challenges(c_network_session const * session);
extern bool network_life_cycle_in_system_link_advertisable_session(c_network_session ** out_session);
extern bool squad_status_build(s_network_session_status_data * out_status, bool a2);
extern void squad_status_encode(c_bitstream * packet, s_network_session_status_data const * status_data);
extern bool squad_status_decode(c_bitstream * packet, s_network_session_status_data * status_data);
extern void network_force_host_by_machine_name_local_only(char const * machine_name);
extern void network_force_squad_host_by_machine_name_local_only(char const * machine_name);
extern void network_force_posse_host_by_machine_name_local_only(char const * machine_name);
extern void network_force_group_host_by_machine_name_local_only(char const * machine_name);
extern void network_life_cycle_abort_matchmaking(void);
extern bool network_life_cycle_create_local_squad(e_network_session_class session_class);
extern void network_life_cycle_get_matchmaking_progress(s_life_cycle_matchmaking_progress * progress_out);
extern bool network_squad_session_set_hopper(unsigned short hopper_identifier);
extern unsigned short network_squad_session_get_hopper(void);
extern bool network_squad_session_set_matchmaking_preferences(t_matchmaking_preference_flags preferences);
extern t_matchmaking_preference_flags network_squad_session_get_matchmaking_search_preference(void);
extern bool network_squad_session_get_hopper_statistics(unsigned short hopper_identifier, s_matchmaking_single_hopper_statistics * hopper_statistics);
extern bool network_squad_session_get_current_hopper_statistics(s_matchmaking_single_hopper_statistics * hopper_statistics);
extern bool network_squad_session_set_matchmaking_tip(long matchmaking_tip_index);
extern long network_squad_session_get_matchmaking_tip(void);
extern bool network_life_cycle_get_matchmaking_gather_party_properties(s_matchmaking_gather_party_properties * gather_party_properties);

class c_network_session_manager;

extern bool network_life_cycle_initialize(
    c_network_channel_manager * channel_manager,
    c_network_session_manager * session_manager,
    c_network_session * squad_session,
    c_network_session * posse_session,
    c_network_session * group_session,
    c_network_session * target_session);
extern void network_life_cycle_dispose(void);
extern void network_life_cycle_update(void);
extern bool network_life_cycle_in_posse_session(c_network_session ** out_session);
extern char const * network_life_cycle_get_status_string(void);
extern char const * network_life_cycle_get_state_description(e_life_cycle_state state);
extern char const * network_life_cycle_get_session_description(c_network_session const * session);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LIFE_CYCLE_H__
