#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_MATCHMAKING_H__
#define __NETWORK_SESSION_PARAMETERS_MATCHMAKING_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_generic.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum
{
    k_matchmaking_voting_options_per_round = 3,
    k_matchmaking_maximum_voting_rounds = 12,
    k_matchmaking_maximum_load_failures = 4,
    k_hopper_image_count = 64
};

static t_network_session_parameter_mask const k_base_squad_matchmaking_session_parameter_mask =
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_31) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_29) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_33);

static t_network_session_parameter_mask const k_base_posse_matchmaking_session_parameter_mask =
    k_base_squad_matchmaking_session_parameter_mask;

static t_network_session_parameter_mask const k_base_group_matchmaking_session_parameter_mask =
    k_base_posse_matchmaking_session_parameter_mask |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_28) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_27) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_8) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_12) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_9);

enum e_network_session_parameter_session_messaging_type
{
    _network_session_parameter_session_messaging_none = 0,
    _network_session_parameter_session_messaging_idle_controller = 1,
    _network_session_parameter_session_messaging_search_timed_out = 2,
    _network_session_parameter_session_messaging_matchmaking_start_failed = 3,
    _network_session_parameter_session_messaging_restarting_search_match_quality = 4,
    _network_session_parameter_session_messaging_restarting_search = 5,
    _network_session_parameter_session_messaging_active_roster_incoming_queued_join = 6,
    _network_session_parameter_session_messaging_active_roster_incoming_join_cancelled = 7,
    _network_session_parameter_session_messaging_active_roster_incoming_join_failed = 8,
    _network_session_parameter_session_messaging_active_roster_incoming_join_failed_privacy = 9,
    _network_session_parameter_session_messaging_active_roster_queued_join_failed = 10,
    k_network_session_parameter_session_messaging_type_count = 11
};

enum e_matchmaking_load_failure_type
{
    _matchmaking_load_failure_none = 0,
    _matchmaking_load_failure_map = 1,
    _matchmaking_load_failure_map_variant = 2,
    _matchmaking_load_failure_game_variant = 3,
    k_matchmaking_load_failure_type_count = 4
};

/* ---------- definitions */

class c_bitstream;

struct s_matchmaking_single_hopper_statistics
{
    long total_population;
    long hopper_population;
};

struct s_network_session_parameter_matchmaking_rematch_team_data
{
    long host_peer_index; // 0x00
    bool join_data_valid; // 0x04
    s_transport_session_description host_description; // 0x05
}; // 0x44

struct s_network_session_parameter_matchmaking_rematch_data
{
    c_flags<long, unsigned long, 16> team_valid_mask;
    s_static_array<s_network_session_parameter_matchmaking_rematch_team_data, 16> teams;
};

class c_network_session_parameter_matchmaking_rematch_data :
    public c_generic_network_session_parameter<s_network_session_parameter_matchmaking_rematch_data>
{
public:
    virtual bool request_change(s_network_session_parameter_matchmaking_rematch_data const * rematch_data);

private:
    virtual bool handle_change_request_payload(void const * payload);
    bool change_request_data_valid(s_network_session_parameter_matchmaking_rematch_data const * rematch_data);
};

struct s_network_session_parameter_session_messaging
{
    e_network_session_parameter_session_messaging_type type;
    long display_cookie;
    long player_sequence_number;
};

class c_network_session_parameter_session_messaging :
    public c_generic_network_session_parameter<s_network_session_parameter_session_messaging>
{
public:
    bool set(e_network_session_parameter_session_messaging_type type);
};

class c_network_session_parameter_matchmaking_voting_results :
    public c_generic_network_session_parameter<s_network_session_parameter_matchmaking_voting_results>
{
public:
    virtual bool request_change(s_network_session_parameter_matchmaking_voting_results const * change_request);

private:
    virtual bool handle_change_request_payload(void const * payload);
    bool change_request_data_valid(s_network_session_parameter_matchmaking_voting_results const * change_request);
};

struct s_network_session_parameter_matchmaking_voting_option
{
    e_map_id map_id; // 0x00
    unsigned char game_variant_hash[20]; // 0x04
    unsigned char map_variant_hash[20]; // 0x18
    s_game_set_entry_campaign_and_survival_data campaign_and_survival_data; // 0x2C
}; // 0x3C

struct s_network_session_parameter_matchmaking_voting_round
{
    long voting_option_count; // 0x00
    s_static_array<s_network_session_parameter_matchmaking_voting_option, k_matchmaking_voting_options_per_round> voting_options; // 0x04
    bool veto_option_available; // 0xB8
    unsigned char m_pad_B9[3];
}; // 0xBC

struct s_network_session_parameter_matchmaking_load_failure
{
    c_enum_no_init<e_matchmaking_load_failure_type, e_matchmaking_load_failure_type, _matchmaking_load_failure_none, k_matchmaking_load_failure_type_count> failure_type; // 0x00
    s_network_session_parameter_matchmaking_voting_option voting_option; // 0x04
    bool veto_option_available; // 0x40
    unsigned char m_pad_41[3];
}; // 0x44

struct s_network_session_parameter_matchmaking_voting_rounds
{
    long round_count; // 0x000
    s_static_array<s_network_session_parameter_matchmaking_voting_round, k_matchmaking_maximum_voting_rounds> voting_rounds; // 0x004
    long load_failure_count; // 0x8D4
    s_static_array<s_network_session_parameter_matchmaking_load_failure, k_matchmaking_maximum_load_failures> load_failures; // 0x8D8
}; // 0x9E8

/* ---------- prototypes */

extern void matchmaking_arbitration_nonce_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_arbitration_nonce_decode_function(c_bitstream * packet, void * data, long data_size);
extern void host_selected_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool host_selected_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_hopper_list_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_hopper_list_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_requested_hopper_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_requested_hopper_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_hopper_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_hopper_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_abort_requested_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_abort_requested_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_preferences_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_preferences_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_progress_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_progress_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_progress_search_criteria_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_progress_search_criteria_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_assembly_peer_evict_mask_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_assembly_peer_evict_mask_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_rematch_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_rematch_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_suppress_progress_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_suppress_progress_decode_function(c_bitstream * packet, void * data, long data_size);
extern void session_messaging_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool session_messaging_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_hopper_statistics_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_hopper_statistics_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_tip_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_tip_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_voting_results_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_voting_results_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_voting_rounds_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_voting_rounds_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_voting_descriptions_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_voting_descriptions_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_game_configuration_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool matchmaking_game_configuration_decode_function(c_bitstream * packet, void * data, long data_size);
extern void matchmaking_progress_encode_searching_for_match(c_bitstream * packet, s_replicated_life_cycle_matchmaking_progress_searching_for_match const * progress);
extern bool matchmaking_progress_decode_searching_for_match(c_bitstream * packet, s_replicated_life_cycle_matchmaking_progress_searching_for_match * progress);
extern void matchmaking_progress_encode_assembling_match(c_bitstream * packet, s_replicated_life_cycle_matchmaking_progress_assembling_match const * progress);
extern bool matchmaking_progress_decode_assembling_match(c_bitstream * packet, s_replicated_life_cycle_matchmaking_progress_assembling_match * progress);
extern void matchmaking_progress_encode_configuring_match(c_bitstream * packet, s_replicated_life_cycle_matchmaking_progress_configuring_match const * progress);
extern bool matchmaking_progress_decode_configuring_match(c_bitstream * packet, s_replicated_life_cycle_matchmaking_progress_configuring_match * progress);
extern void matchmaking_progress_encode_post_match(c_bitstream * packet, s_replicated_life_cycle_progress_post_match const * progress);
extern bool matchmaking_progress_decode_post_match(c_bitstream * packet, s_replicated_life_cycle_progress_post_match * progress);
extern void matchmaking_voting_option_encode_function(c_bitstream * packet, s_network_session_parameter_matchmaking_voting_option const * voting_option);
extern bool matchmaking_voting_option_decode_function(c_bitstream * packet, s_network_session_parameter_matchmaking_voting_option * voting_option);
extern void matchmaking_voting_round_encode_function(c_bitstream * packet, s_network_session_parameter_matchmaking_voting_round const * voting_round);
extern bool matchmaking_voting_round_decode_function(c_bitstream * packet, s_network_session_parameter_matchmaking_voting_round * voting_round);
extern void matchmaking_voting_description_encode_function(c_bitstream * packet, s_network_session_parameter_matchmaking_voting_description const * description);
extern bool matchmaking_voting_description_decode_function(c_bitstream * packet, s_network_session_parameter_matchmaking_voting_description * description);
extern void matchmaking_voting_description_file_encode_function(c_bitstream * packet, s_network_session_parameter_matchmaking_voting_description_file const * file);
extern bool matchmaking_voting_description_file_decode_function(c_bitstream * packet, s_network_session_parameter_matchmaking_voting_description_file * file);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_MATCHMAKING_H__
