#pragma once
#ifndef __LOGIC_MATCHMAKING_CONFIGURATION_H__
#define __LOGIC_MATCHMAKING_CONFIGURATION_H__

/* ---------- headers */

#include "omaha\interface\user_interface_matchmaking.h"

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

enum e_matchmaking_voting_system
{
    _matchmaking_voting_system_1 = 1,
    k_matchmaking_voting_system_count
};

/* ---------- definitions */

class c_game_variant;
class c_map_variant;
struct s_network_http_request_hash;

struct s_multiplayer_game_hopper_voting_round_selection_configuration
{
    unsigned __int64 available_map_mask; // 0x00
    long player_count; // 0x08
    long minimum_skill_level; // 0x0C
    long maximum_skill_level; // 0x10
};

class c_hopper_configuration;
class c_network_session_membership;
enum e_session_game_start_error;

/* ---------- prototypes */

extern c_hopper_configuration const * multiplayer_game_hoppers_get_hopper_configuration(unsigned short hopper_identifier);
extern unsigned __int64 multiplayer_game_hopper_get_map_mask_from_game_set(void);
extern unsigned __int64 multiplayer_game_hopper_get_required_map_mask_from_game_set(void);

extern c_hopper_configuration const * multiplayer_game_hoppers_get_current_hopper_configuration(void);
extern bool multiplayer_game_hoppers_pick_next_voting_round(
    s_hopper_voting_configuration const * voting_configuration,
    s_multiplayer_game_hopper_voting_round_selection_configuration const * selection_configuration,
    s_network_session_parameter_matchmaking_voting_rounds * voting_rounds);
extern bool multiplayer_game_hoppers_build_voting_descriptions_from_voting_round(
    long round_index,
    s_network_session_parameter_matchmaking_voting_round const * voting_round,
    e_hopper_game_type game_type,
    s_network_session_parameter_matchmaking_voting_descriptions * voting_descriptions);
extern bool multiplayer_game_hopper_voting_round_valid_for_game_set(s_network_session_parameter_matchmaking_voting_round const * voting_round);
extern bool multiplayer_game_hopper_voting_rounds_valid_for_current_hopper(s_network_session_parameter_matchmaking_voting_rounds const * voting_rounds);
extern s_game_set_entry const * multiplayer_game_hopper_get_game_set_entry_by_voting_option(s_network_session_parameter_matchmaking_voting_option const * voting_option, long * game_set_entry_index);
extern void multiplayer_game_hopper_request_game_variant(unsigned short hopper_identifier, char const * game_variant_name, s_network_http_request_hash const * game_variant_hash);
extern void multiplayer_game_hopper_request_map_variant(unsigned short hopper_identifier, char const * map_variant_name, s_network_http_request_hash const * map_variant_hash);
extern e_network_file_load_status multiplayer_game_hopper_game_variant_load_status(void);
extern e_network_file_load_status multiplayer_game_hopper_map_variant_load_status(void);
extern c_game_variant const * multiplayer_game_hopper_get_current_game_variant(void);
extern c_map_variant const * multiplayer_game_hopper_get_current_map_variant(void);
extern e_matchmaking_voting_system multiplayer_game_hopper_get_voting_system(void);
extern e_session_game_start_error multiplayer_game_is_playable(
    unsigned short hopper_identifier,
    bool a2,
    bool a3,
    c_network_session_membership const * membership,
    c_flags<long, unsigned long, 16> * player_mask_out);
extern e_network_file_load_status multiplayer_game_hopper_game_set_load_status(void);
extern long multiplayer_game_hopper_compute_skill_match_delta(void);
extern void multiplayer_game_hopper_normalize_mu(float mu, float * normalized_out);
extern void multiplayer_game_hopper_normalize_skill(long skill, float * normalized_out);
extern void multiplayer_game_hopper_normalize_locality_x(float locality_x, float * normalized_out);
extern void multiplayer_game_hopper_normalize_locality_y(float locality_y, float * normalized_out);
extern void multiplayer_game_hopper_normalize_locality_z(float locality_z, float * normalized_out);
extern void multiplayer_game_hopper_normalize_player_grade(enum e_player_grade grade, float * normalized_out);
extern void multiplayer_game_hopper_normalize_dlc_pack(bool has_dlc, float * normalized_out);
extern void multiplayer_game_hopper_normalize_social_axis(float value, float * normalized_out);
extern void multiplayer_game_hopper_normalize_language(e_language language, float * normalized_out);
extern void multiplayer_game_hopper_normalize_guest(bool has_guests, float * normalized_out);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_CONFIGURATION_H__
