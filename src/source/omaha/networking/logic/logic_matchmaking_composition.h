#pragma once
#ifndef __LOGIC_MATCHMAKING_COMPOSITION_H__
#define __LOGIC_MATCHMAKING_COMPOSITION_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\storage\game\network_storage_machine_file_definitions.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\transport\transport.h"

/* ---------- constants */

enum e_network_session_matchmaking_composition_flags
{
    _network_session_matchmaking_composition_has_guests_bit = 0,
    _network_session_matchmaking_composition_big_party_bit = 2,
    _network_session_matchmaking_composition_team_matching_bit = 3,
    _network_session_matchmaking_composition_valid_bit = 5,
    k_network_session_matchmaking_composition_flags_count = 6,
};

enum e_dlc_map_pack
{
    _dlc_map_pack_1 = 0,
    _dlc_map_pack_2 = 1,
    _dlc_map_pack_3 = 2,
    k_dlc_map_pack_count = 6,
};

enum e_network_session_matchmaking_composition_build_result
{
    _network_session_matchmaking_composition_build_result_none = 0,
    _network_session_matchmaking_composition_build_result_success = 21,
    k_network_session_matchmaking_composition_build_result_count
};

enum e_network_session_matchmaking_composition_build_flags
{
    _network_session_matchmaking_composition_build_team_matchmaking_bit = 0,
    _network_session_matchmaking_composition_build_player_team_indices_bit = 1,
    k_network_session_matchmaking_composition_build_flags_count = 3
};

/* ---------- definitions */

class c_network_session;
enum e_life_cycle_session_type;

typedef c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> t_network_session_matchmaking_composition_build_flags;
typedef c_flags_no_init<e_network_session_matchmaking_composition_flags, unsigned char, k_network_session_matchmaking_composition_flags_count> t_network_session_matchmaking_composition_flags;
typedef c_flags_no_init<e_dlc_map_pack, unsigned char, k_dlc_map_pack_count> t_dlc_map_pack_flags;

struct s_matchmaking_session_player_properties
{
    long peer_index; // 0x0
    s_static_array<long, 2> party_indices; // 0x4
    long team_index; // 0xC
}; // 0x10

struct s_matchmaking_session_properties
{
    unsigned short hopper_identifier; // 0x0
    unsigned char unknown2[2]; // 0x2
    long player_count; // 0x4
    c_flags_no_init<long, unsigned long, 16> player_valid_flags; // 0x8
    s_static_array<s_matchmaking_session_player_properties, 16> players; // 0xC
    long average_skill_level; // 0x10C
    long max_skill_level; // 0x110
    long min_skill_level; // 0x114
    float average_mu; // 0x118
    long average_grade; // 0x11C
    s_static_array<long, 16> party_sizes; // 0x120
    s_static_array<long, 16> party_player_counts_can_join; // 0x160
    unsigned char unknown1A0[0x4]; // 0x1A0
    e_online_nat_type most_restrictive_nat_type; // 0x1A4
    t_dlc_map_pack_flags dlc_map_packs; // 0x1A8
    s_static_array<float, 4> social_axes; // 0x1AC
    e_language language; // 0x1BC
    e_online_nat_type nat_type; // 0x1C0
    s_machine_locality locality; // 0x1C4
    t_matchmaking_preference_flags search_preference; // 0x1D0
    t_network_session_matchmaking_composition_flags flags; // 0x1D1
};

struct s_matchmaking_session_weighted_property
{
    bool valid; // 0x0
    float value; // 0x4
    float weight; // 0x8
};

struct s_matchmaking_session_weighted_properties
{
    s_static_array<s_matchmaking_session_weighted_property, k_hopper_query_weight_count> properties; // 0x0
};

struct s_network_session_player_matchmaking_composition
{
    long m_unknown_00[9]; // 0x0
}; // 0x24

struct s_network_session_party_matchmaking_composition
{
    long player_count; // 0x0
    long m_unknown_04[10]; // 0x4
}; // 0x2C

struct s_network_session_matchmaking_composition_parties
{
    s_static_array<s_network_session_party_matchmaking_composition, 16> parties; // 0x0
    long party_count; // 0x2C0
}; // 0x2C4

struct s_network_session_matchmaking_composition
{
    t_network_session_matchmaking_composition_build_flags build_flags; // 0x0
    unsigned char m_pad_01[3];
    e_life_cycle_session_type session_type; // 0x4
    s_matchmaking_session_properties session_properties; // 0x8
    long m_unknown_1DC; // 0x1DC
    s_static_array<s_network_session_player_matchmaking_composition, 16> players; // 0x1E0
    long m_unknown_420; // 0x420
    s_static_array<s_network_session_matchmaking_composition_parties, 2> parties; // 0x424
    long m_unknown_9AC[3]; // 0x9AC
}; // 0x9B8

/* ---------- prototypes */

extern void network_session_matchmaking_composition_build_weighted_properties_normalized_values(s_matchmaking_session_properties const * session_properties, s_matchmaking_session_weighted_properties * weighted_properties_out);
extern e_network_session_matchmaking_composition_build_result network_session_build_matchmaking_composition(
    t_network_session_matchmaking_composition_build_flags build_flags,
    c_network_session const * session,
    e_life_cycle_session_type session_type,
    s_network_session_matchmaking_composition * composition);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_COMPOSITION_H__
