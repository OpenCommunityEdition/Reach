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
#include "omaha\networking\transport\transport.h"

/* ---------- constants */

enum e_network_session_matchmaking_composition_flags
{
    _network_session_matchmaking_composition_has_guests_bit = 0,
    _network_session_matchmaking_composition_big_party_bit = 2,
    _network_session_matchmaking_composition_team_matching_bit = 3,
    k_network_session_matchmaking_composition_flags_count = 6,
};

enum e_dlc_map_pack
{
    _dlc_map_pack_1 = 0,
    _dlc_map_pack_2 = 1,
    _dlc_map_pack_3 = 2,
    k_dlc_map_pack_count = 6,
};

enum e_network_social_axis
{
    _network_social_axis_motivation = 0,
    _network_social_axis_tone = 1,
    _network_social_axis_chattiness = 2,
    _network_social_axis_teamwork = 3,
    k_network_social_axis_count = 4,
};

/* ---------- definitions */

typedef c_flags_no_init<e_network_session_matchmaking_composition_flags, unsigned char, k_network_session_matchmaking_composition_flags_count> t_network_session_matchmaking_composition_flags;
typedef c_flags_no_init<e_dlc_map_pack, unsigned char, k_dlc_map_pack_count> t_dlc_map_pack_flags;

struct s_matchmaking_session_properties
{
    unsigned short hopper_identifier; // 0x0
    unsigned char unknown2[0x10A]; // 0x2
    long average_skill_level; // 0x10C
    long max_skill_level; // 0x110
    long min_skill_level; // 0x114
    float average_mu; // 0x118
    long average_grade; // 0x11C
    s_static_array<long, 16> party_sizes; // 0x120
    unsigned char unknown160[0x44]; // 0x160
    e_online_nat_type most_restrictive_nat_type; // 0x1A4
    t_dlc_map_pack_flags dlc_map_packs; // 0x1A8
    s_static_array<float, 4> social_axes; // 0x1AC
    e_language language; // 0x1BC
    unsigned char unknown1C0[4]; // 0x1C0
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

/* ---------- prototypes */

extern void network_session_matchmaking_composition_build_weighted_properties_normalized_values(s_matchmaking_session_properties const * session_properties, s_matchmaking_session_weighted_properties * weighted_properties_out);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_COMPOSITION_H__

