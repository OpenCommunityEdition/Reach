#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_constants_xenon.cpp"

/* ---------- headers */

#include "omaha\networking\online\online_constants_xenon.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

unsigned long k_online_session_search_query_id_map[k_online_session_search_query_id_count] = { 0 };

unsigned long k_online_leaderboard_id_map[k_online_leaderboard_id_count] =
{
    0xFFFF0000, 0x00000003, 0x00000002, 0xFFFF0001, 0xFFFE0001, 0x00000004,
    0xFFFF0002, 0xFFFE0002, 0x00000005, 0xFFFF0003, 0xFFFE0003, 0x00000006,
    0xFFFF0004, 0xFFFE0004, 0x00000007, 0xFFFF0005, 0xFFFE0005, 0x00000008,
    0xFFFF0006, 0xFFFE0006, 0x00000009, 0xFFFF0007, 0xFFFE0007, 0x0000000A,
    0xFFFF0008, 0xFFFE0008, 0x0000000B, 0xFFFF0009, 0xFFFE0009, 0x0000000C,
    0xFFFF000A, 0xFFFE000A, 0x0000000D, 0xFFFF000B, 0xFFFE000B, 0x0000000E,
    0xFFFF000C, 0xFFFE000C, 0x0000000F, 0xFFFF000D, 0xFFFE000D, 0x00000010,
    0xFFFF000E, 0xFFFE000E, 0x00000011, 0xFFFF000F, 0xFFFE000F, 0x00000012,
    0xFFFF0010, 0xFFFE0010, 0x00000013, 0xFFFF0011, 0xFFFE0011, 0x00000014,
    0xFFFF0012, 0xFFFE0012, 0x00000015, 0xFFFF0013, 0xFFFE0013, 0x00000016,
    0xFFFF0014, 0xFFFE0014, 0x00000021, 0xFFFF0015, 0xFFFE0015, 0x00000018,
    0xFFFF0016, 0xFFFE0016, 0x00000019, 0xFFFF0017, 0xFFFE0017, 0x0000001A,
    0xFFFF0018, 0xFFFE0018, 0x0000001B, 0xFFFF0019, 0xFFFE0019, 0x0000001C,
    0xFFFF001A, 0xFFFE001A, 0x0000001D, 0xFFFF001B, 0xFFFE001B, 0x0000001E,
    0xFFFF001C, 0xFFFE001C, 0x0000001F, 0xFFFF001D, 0xFFFE001D, 0x00000020,
    0xFFFF001E, 0xFFFE001E, 0x00000017, 0xFFFF001F, 0xFFFE001F, 0x00000022,
    0xFFFF0020, 0xFFFE0020,
};

unsigned long k_online_context_id_map[k_online_context_id_count] =
{
    0x0000800B, 0x0000800A, 0x00000016, 0x00000013, 0x00000014, 0x00000015,
    0x00000017, 0x0000001B, 0x00000021, 0x0000001D, 0x00008001, 0x00000020,
};

unsigned long k_online_context_value_map[k_online_context_value_count] =
{
    0, 1, 0, 1, 0, 0, 1, 2, 0, 1, 2, 0, 1, 2, 3, 4,
    5, 6, 7, 8, 9, 10, 0, 0, 1, 2, 1, 2, 3, 4, 5, 6,
    7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
    23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 0, 1, 2, 3, 0, 1,
    2, 3, 4, 5, 6, 0, 1, 2, 3, 11, 0, 1, 2, 10, 3, 4,
    12, 5, 9, 6, 7, 8,
};

unsigned long k_online_property_id_map[k_online_property_id_count] =
{
    0x10008103, 0x10008101, 0x40008109, 0x20008108, 0x5000810A, 0x10008010,
    0x3000800E, 0x3000800F, 0x1000800A, 0x1000800B, 0x1000800D, 0x10000003,
    0x10000005, 0x1000008E, 0x1000008F, 0x10000090, 0x10000091, 0x10000092,
    0x10000093, 0x10000094, 0x10000095, 0x10000096, 0x10000097, 0x10000098,
    0x10000099, 0x1000009A, 0x1000009B, 0x1000009C, 0x1000009D, 0x1000009E,
    0x1000009F, 0x100000A0, 0x100000A1, 0x100000A2, 0x100000A3, 0x100000A4,
    0x100000A5, 0x100000A6, 0x100000A7, 0x100000A8, 0x100000A9, 0x100000AA,
    0x100000AB, 0x100000AC, 0x100000AD, 0x10000086, 0x10000087, 0x10000088,
    0x10000089, 0x1000008A, 0x1000008B, 0x1000008C, 0x1000008D, 0x10000015,
    0x1000002B, 0x1000002C, 0x1000002D, 0x10000037, 0x1000003A, 0x1000003B,
    0x1000003C, 0x1000003D, 0x1000003E, 0x1000003F, 0x10000040, 0x10000041,
    0x10000042, 0x10000043, 0x10000051, 0x10000052, 0x10000053, 0x10000054,
    0x10000055, 0x10000056, 0x1000004D, 0x5000002A, 0x10000050, 0x50000071,
    0x50000072, 0x50000073, 0x100000AF, 0x100000B0, 0x100000B1, 0x10000049,
    0x1000004A, 0x5000004E, 0x5000004F, 0x10000047, 0x10000048, 0x50000074,
    0x50000077, 0x50000075, 0x50000078, 0x50000076, 0x50000079, 0x50000059,
    0x5000005A, 0x5000005B, 0x5000005C, 0x5000007A, 0x5000007B, 0x5000007C,
    0x5000007D, 0x5000007E, 0x5000007F, 0x50000080, 0x50000081, 0x50000082,
    0x50000083, 0x50000084, 0x50000085, 0x500000AE, 0x20000014,
};

e_online_data_type k_online_property_data_type_map[k_online_property_id_count] =
{
    _online_data_integer, // gamer_language
    _online_data_integer, // gamer_zone
    _online_data_unicode, // gamer_hostname
    _online_data_integer, // affiliate_score
    _online_data_integer, // session_score
    _online_data_integer, // draw_probability
    _online_data_double, // beta
    _online_data_double, // tau
    _online_data_integer, // relative_score
    _online_data_integer, // session_team
    _online_data_integer, // skill_hill_climbing_factor
    _online_data_integer, // hopper_games_played
    _online_data_integer, // hopper_games_won
    _online_data_integer, // hopper_high_score_0
    _online_data_integer, // hopper_high_score_1
    _online_data_integer, // hopper_high_score_2
    _online_data_integer, // hopper_high_score_3
    _online_data_integer, // hopper_high_score_4
    _online_data_integer, // hopper_high_score_5
    _online_data_integer, // hopper_high_score_6
    _online_data_integer, // hopper_high_score_7
    _online_data_integer, // hopper_high_score_8
    _online_data_integer, // hopper_high_score_9
    _online_data_integer, // hopper_high_score_10
    _online_data_integer, // hopper_high_score_11
    _online_data_integer, // hopper_high_score_12
    _online_data_integer, // hopper_high_score_13
    _online_data_integer, // hopper_high_score_14
    _online_data_integer, // hopper_high_score_15
    _online_data_integer, // hopper_high_score_16
    _online_data_integer, // hopper_high_score_17
    _online_data_integer, // hopper_high_score_18
    _online_data_integer, // hopper_high_score_19
    _online_data_integer, // hopper_high_score_20
    _online_data_integer, // hopper_high_score_21
    _online_data_integer, // hopper_high_score_22
    _online_data_integer, // hopper_high_score_23
    _online_data_integer, // hopper_high_score_24
    _online_data_integer, // hopper_high_score_25
    _online_data_integer, // hopper_high_score_26
    _online_data_integer, // hopper_high_score_27
    _online_data_integer, // hopper_high_score_28
    _online_data_integer, // hopper_high_score_29
    _online_data_integer, // hopper_high_score_30
    _online_data_integer, // hopper_high_score_31
    _online_data_integer, // global_matchmade_games_played
    _online_data_integer, // global_matchmade_games_won
    _online_data_integer, // global_matchmade_campaign_games_played
    _online_data_integer, // global_matchmade_firefight_games_played
    _online_data_integer, // global_matchmade_multiplayer_games_played
    _online_data_integer, // global_matchmade_campaign_kills
    _online_data_integer, // global_matchmade_firefight_kills
    _online_data_integer, // global_matchmade_multiplayer_kills
    _online_data_integer, // hopper_identifier
    _online_data_integer, // lowest_skill_level
    _online_data_integer, // highest_skill_level
    _online_data_integer, // average_skill_level
    _online_data_integer, // language_override
    _online_data_integer, // mixed_skill_override
    _online_data_integer, // joinable_party_size_1
    _online_data_integer, // joinable_party_size_2
    _online_data_integer, // joinable_party_size_3
    _online_data_integer, // joinable_party_size_4
    _online_data_integer, // joinable_party_size_5
    _online_data_integer, // joinable_party_size_6
    _online_data_integer, // joinable_party_size_7
    _online_data_integer, // joinable_party_size_8
    _online_data_integer, // joinable_party_size_9
    _online_data_integer, // joinable_party_size_10
    _online_data_integer, // joinable_party_size_11
    _online_data_integer, // joinable_party_size_12
    _online_data_integer, // joinable_party_size_13
    _online_data_integer, // joinable_party_size_14
    _online_data_integer, // joinable_party_size_15
    _online_data_integer, // nat_type
    _online_data_float, // average_mu
    _online_data_integer, // team_matching
    _online_data_float, // locality_x
    _online_data_float, // locality_y
    _online_data_float, // locality_z
    _online_data_integer, // pref good connection
    _online_data_integer, // pref skill
    _online_data_integer, // pref language
    _online_data_integer, // min_average_skill_level
    _online_data_integer, // max_average_skill_level
    _online_data_float, // min_average_mu
    _online_data_float, // max_average_mu
    _online_data_integer, // min_skill_level
    _online_data_integer, // max_skill_level
    _online_data_float, // min_locality_x
    _online_data_float, // max_locality_x
    _online_data_float, // min_locality_y
    _online_data_float, // max_locality_y
    _online_data_float, // min_locality_z
    _online_data_float, // max_locality_z
    _online_data_float, // weighted_average_party_mu
    _online_data_float, // weighted_min_party_skill
    _online_data_float, // weighted_max_party_skill
    _online_data_float, // weighted_average_party_skill
    _online_data_float, // weighted_social_motivation
    _online_data_float, // weighted_social_tone
    _online_data_float, // weighted_social_chattiness
    _online_data_float, // weighted_social_teamwork
    _online_data_float, // weighted_locality_x
    _online_data_float, // weighted_locality_y
    _online_data_float, // weighted_locality_z
    _online_data_float, // weighted_language
    _online_data_float, // weighted_average_experience
    _online_data_float, // weighted_dlc_1
    _online_data_float, // weighted_dlc_2
    _online_data_float, // weighted_dlc_3
    _online_data_float, // weighted_has_guests
    _online_data_qword, // unused
};

char const * k_online_context_id_names[k_online_context_id_count] =
{
    "game_mode",
    "game_type",
    "non_matchmade_game_mode",
    "game_size",
    "map_size",
    "game_rules",
    "lobby",
    "campaign_difficulty",
    "matchmaking_hopper_type",
    "multiplayer_map",
    "presence",
    "survival_space",
};

char const * k_online_property_id_names[k_online_property_id_count] =
{
    "gamer_language",
    "gamer_zone",
    "gamer_hostname",
    "affiliate_score",
    "session_score",
    "draw_probability",
    "beta",
    "tau",
    "relative_score",
    "session_team",
    "skill_hill_climbing_factor",
    "hopper_games_played",
    "hopper_games_won",
    "hopper_high_score_0",
    "hopper_high_score_1",
    "hopper_high_score_2",
    "hopper_high_score_3",
    "hopper_high_score_4",
    "hopper_high_score_5",
    "hopper_high_score_6",
    "hopper_high_score_7",
    "hopper_high_score_8",
    "hopper_high_score_9",
    "hopper_high_score_10",
    "hopper_high_score_11",
    "hopper_high_score_12",
    "hopper_high_score_13",
    "hopper_high_score_14",
    "hopper_high_score_15",
    "hopper_high_score_16",
    "hopper_high_score_17",
    "hopper_high_score_18",
    "hopper_high_score_19",
    "hopper_high_score_20",
    "hopper_high_score_21",
    "hopper_high_score_22",
    "hopper_high_score_23",
    "hopper_high_score_24",
    "hopper_high_score_25",
    "hopper_high_score_26",
    "hopper_high_score_27",
    "hopper_high_score_28",
    "hopper_high_score_29",
    "hopper_high_score_30",
    "hopper_high_score_31",
    "global_matchmade_games_played",
    "global_matchmade_games_won",
    "global_matchmade_campaign_games_played",
    "global_matchmade_firefight_games_played",
    "global_matchmade_multiplayer_games_played",
    "global_matchmade_campaign_kills",
    "global_matchmade_firefight_kills",
    "global_matchmade_multiplayer_kills",
    "hopper_identifier",
    "lowest_skill_level",
    "highest_skill_level",
    "average_skill_level",
    "language_override",
    "mixed_skill_override",
    "joinable_party_size_1",
    "joinable_party_size_2",
    "joinable_party_size_3",
    "joinable_party_size_4",
    "joinable_party_size_5",
    "joinable_party_size_6",
    "joinable_party_size_7",
    "joinable_party_size_8",
    "joinable_party_size_9",
    "joinable_party_size_10",
    "joinable_party_size_11",
    "joinable_party_size_12",
    "joinable_party_size_13",
    "joinable_party_size_14",
    "joinable_party_size_15",
    "nat_type",
    "average_mu",
    "team_matching",
    "locality_x",
    "locality_y",
    "locality_z",
    "pref good connection",
    "pref skill",
    "pref language",
    "min_average_skill_level",
    "max_average_skill_level",
    "min_average_mu",
    "max_average_mu",
    "min_skill_level",
    "max_skill_level",
    "min_locality_x",
    "max_locality_x",
    "min_locality_y",
    "max_locality_y",
    "min_locality_z",
    "max_locality_z",
    "weighted_average_party_mu",
    "weighted_min_party_skill",
    "weighted_max_party_skill",
    "weighted_average_party_skill",
    "weighted_social_motivation",
    "weighted_social_tone",
    "weighted_social_chattiness",
    "weighted_social_teamwork",
    "weighted_locality_x",
    "weighted_locality_y",
    "weighted_locality_z",
    "weighted_language",
    "weighted_average_experience",
    "weighted_dlc_1",
    "weighted_dlc_2",
    "weighted_dlc_3",
    "weighted_has_guests",
    "unused",
};

static s_online_column_map const k_online_leaderboard_column_map_global[8] =
{
    { 1, _online_leaderboard_column_id_global_matchmade_games_played },
    { 2, _online_leaderboard_column_id_global_matchmade_games_won },
    { 3, _online_leaderboard_column_id_global_matchmade_campaign_games_played },
    { 4, _online_leaderboard_column_id_global_matchmade_firefight_games_played },
    { 5, _online_leaderboard_column_id_global_matchmade_multiplayer_games_played },
    { 6, _online_leaderboard_column_id_global_matchmade_campaign_kills },
    { 7, _online_leaderboard_column_id_global_matchmade_firefight_kills },
    { 8, _online_leaderboard_column_id_global_matchmade_multiplayer_kills },
};

static s_online_column_map const k_online_leaderboard_column_map_skill[2] =
{
    { 63, _online_leaderboard_column_id_skill_mu },
    { 64, _online_leaderboard_column_id_skill_sigma },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_0[34] =
{
    { 2, _online_leaderboard_column_id_hopper_0_games_played },
    { 3, _online_leaderboard_column_id_hopper_0_games_won },
    { 1, _online_leaderboard_column_id_hopper_0_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_0_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_0_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_0_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_0_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_0_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_0_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_0_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_0_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_0_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_0_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_0_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_0_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_0_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_0_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_0_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_0_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_0_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_0_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_0_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_0_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_0_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_0_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_0_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_0_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_0_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_0_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_0_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_0_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_0_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_0_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_0_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_1[34] =
{
    { 2, _online_leaderboard_column_id_hopper_1_games_played },
    { 3, _online_leaderboard_column_id_hopper_1_games_won },
    { 1, _online_leaderboard_column_id_hopper_1_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_1_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_1_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_1_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_1_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_1_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_1_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_1_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_1_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_1_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_1_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_1_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_1_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_1_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_1_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_1_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_1_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_1_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_1_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_1_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_1_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_1_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_1_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_1_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_1_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_1_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_1_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_1_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_1_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_1_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_1_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_1_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_2[34] =
{
    { 2, _online_leaderboard_column_id_hopper_2_games_played },
    { 3, _online_leaderboard_column_id_hopper_2_games_won },
    { 1, _online_leaderboard_column_id_hopper_2_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_2_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_2_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_2_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_2_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_2_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_2_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_2_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_2_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_2_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_2_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_2_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_2_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_2_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_2_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_2_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_2_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_2_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_2_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_2_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_2_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_2_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_2_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_2_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_2_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_2_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_2_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_2_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_2_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_2_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_2_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_2_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_3[34] =
{
    { 2, _online_leaderboard_column_id_hopper_3_games_played },
    { 3, _online_leaderboard_column_id_hopper_3_games_won },
    { 1, _online_leaderboard_column_id_hopper_3_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_3_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_3_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_3_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_3_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_3_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_3_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_3_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_3_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_3_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_3_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_3_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_3_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_3_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_3_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_3_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_3_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_3_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_3_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_3_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_3_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_3_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_3_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_3_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_3_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_3_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_3_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_3_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_3_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_3_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_3_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_3_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_4[34] =
{
    { 2, _online_leaderboard_column_id_hopper_4_games_played },
    { 3, _online_leaderboard_column_id_hopper_4_games_won },
    { 1, _online_leaderboard_column_id_hopper_4_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_4_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_4_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_4_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_4_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_4_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_4_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_4_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_4_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_4_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_4_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_4_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_4_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_4_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_4_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_4_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_4_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_4_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_4_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_4_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_4_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_4_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_4_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_4_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_4_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_4_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_4_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_4_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_4_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_4_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_4_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_4_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_5[34] =
{
    { 2, _online_leaderboard_column_id_hopper_5_games_played },
    { 3, _online_leaderboard_column_id_hopper_5_games_won },
    { 1, _online_leaderboard_column_id_hopper_5_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_5_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_5_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_5_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_5_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_5_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_5_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_5_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_5_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_5_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_5_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_5_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_5_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_5_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_5_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_5_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_5_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_5_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_5_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_5_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_5_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_5_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_5_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_5_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_5_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_5_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_5_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_5_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_5_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_5_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_5_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_5_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_6[34] =
{
    { 2, _online_leaderboard_column_id_hopper_6_games_played },
    { 3, _online_leaderboard_column_id_hopper_6_games_won },
    { 1, _online_leaderboard_column_id_hopper_6_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_6_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_6_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_6_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_6_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_6_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_6_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_6_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_6_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_6_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_6_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_6_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_6_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_6_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_6_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_6_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_6_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_6_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_6_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_6_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_6_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_6_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_6_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_6_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_6_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_6_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_6_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_6_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_6_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_6_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_6_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_6_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_7[34] =
{
    { 2, _online_leaderboard_column_id_hopper_7_games_played },
    { 3, _online_leaderboard_column_id_hopper_7_games_won },
    { 1, _online_leaderboard_column_id_hopper_7_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_7_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_7_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_7_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_7_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_7_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_7_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_7_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_7_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_7_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_7_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_7_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_7_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_7_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_7_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_7_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_7_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_7_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_7_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_7_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_7_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_7_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_7_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_7_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_7_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_7_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_7_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_7_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_7_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_7_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_7_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_7_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_8[34] =
{
    { 2, _online_leaderboard_column_id_hopper_8_games_played },
    { 3, _online_leaderboard_column_id_hopper_8_games_won },
    { 1, _online_leaderboard_column_id_hopper_8_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_8_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_8_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_8_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_8_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_8_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_8_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_8_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_8_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_8_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_8_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_8_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_8_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_8_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_8_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_8_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_8_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_8_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_8_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_8_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_8_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_8_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_8_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_8_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_8_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_8_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_8_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_8_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_8_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_8_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_8_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_8_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_9[34] =
{
    { 2, _online_leaderboard_column_id_hopper_9_games_played },
    { 3, _online_leaderboard_column_id_hopper_9_games_won },
    { 1, _online_leaderboard_column_id_hopper_9_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_9_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_9_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_9_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_9_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_9_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_9_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_9_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_9_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_9_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_9_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_9_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_9_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_9_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_9_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_9_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_9_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_9_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_9_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_9_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_9_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_9_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_9_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_9_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_9_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_9_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_9_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_9_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_9_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_9_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_9_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_9_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_10[34] =
{
    { 2, _online_leaderboard_column_id_hopper_10_games_played },
    { 3, _online_leaderboard_column_id_hopper_10_games_won },
    { 1, _online_leaderboard_column_id_hopper_10_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_10_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_10_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_10_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_10_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_10_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_10_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_10_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_10_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_10_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_10_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_10_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_10_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_10_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_10_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_10_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_10_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_10_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_10_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_10_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_10_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_10_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_10_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_10_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_10_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_10_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_10_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_10_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_10_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_10_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_10_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_10_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_11[34] =
{
    { 2, _online_leaderboard_column_id_hopper_11_games_played },
    { 3, _online_leaderboard_column_id_hopper_11_games_won },
    { 1, _online_leaderboard_column_id_hopper_11_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_11_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_11_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_11_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_11_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_11_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_11_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_11_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_11_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_11_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_11_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_11_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_11_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_11_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_11_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_11_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_11_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_11_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_11_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_11_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_11_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_11_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_11_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_11_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_11_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_11_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_11_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_11_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_11_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_11_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_11_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_11_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_12[34] =
{
    { 2, _online_leaderboard_column_id_hopper_12_games_played },
    { 3, _online_leaderboard_column_id_hopper_12_games_won },
    { 1, _online_leaderboard_column_id_hopper_12_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_12_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_12_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_12_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_12_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_12_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_12_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_12_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_12_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_12_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_12_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_12_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_12_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_12_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_12_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_12_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_12_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_12_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_12_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_12_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_12_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_12_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_12_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_12_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_12_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_12_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_12_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_12_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_12_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_12_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_12_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_12_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_13[34] =
{
    { 2, _online_leaderboard_column_id_hopper_13_games_played },
    { 3, _online_leaderboard_column_id_hopper_13_games_won },
    { 1, _online_leaderboard_column_id_hopper_13_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_13_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_13_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_13_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_13_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_13_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_13_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_13_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_13_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_13_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_13_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_13_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_13_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_13_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_13_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_13_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_13_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_13_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_13_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_13_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_13_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_13_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_13_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_13_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_13_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_13_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_13_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_13_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_13_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_13_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_13_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_13_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_14[34] =
{
    { 2, _online_leaderboard_column_id_hopper_14_games_played },
    { 3, _online_leaderboard_column_id_hopper_14_games_won },
    { 1, _online_leaderboard_column_id_hopper_14_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_14_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_14_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_14_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_14_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_14_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_14_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_14_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_14_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_14_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_14_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_14_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_14_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_14_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_14_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_14_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_14_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_14_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_14_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_14_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_14_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_14_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_14_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_14_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_14_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_14_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_14_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_14_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_14_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_14_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_14_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_14_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_15[34] =
{
    { 2, _online_leaderboard_column_id_hopper_15_games_played },
    { 3, _online_leaderboard_column_id_hopper_15_games_won },
    { 1, _online_leaderboard_column_id_hopper_15_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_15_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_15_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_15_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_15_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_15_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_15_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_15_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_15_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_15_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_15_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_15_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_15_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_15_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_15_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_15_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_15_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_15_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_15_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_15_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_15_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_15_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_15_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_15_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_15_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_15_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_15_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_15_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_15_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_15_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_15_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_15_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_16[34] =
{
    { 2, _online_leaderboard_column_id_hopper_16_games_played },
    { 3, _online_leaderboard_column_id_hopper_16_games_won },
    { 1, _online_leaderboard_column_id_hopper_16_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_16_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_16_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_16_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_16_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_16_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_16_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_16_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_16_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_16_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_16_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_16_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_16_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_16_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_16_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_16_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_16_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_16_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_16_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_16_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_16_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_16_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_16_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_16_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_16_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_16_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_16_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_16_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_16_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_16_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_16_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_16_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_17[34] =
{
    { 2, _online_leaderboard_column_id_hopper_17_games_played },
    { 3, _online_leaderboard_column_id_hopper_17_games_won },
    { 1, _online_leaderboard_column_id_hopper_17_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_17_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_17_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_17_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_17_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_17_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_17_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_17_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_17_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_17_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_17_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_17_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_17_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_17_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_17_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_17_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_17_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_17_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_17_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_17_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_17_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_17_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_17_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_17_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_17_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_17_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_17_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_17_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_17_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_17_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_17_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_17_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_18[34] =
{
    { 2, _online_leaderboard_column_id_hopper_18_games_played },
    { 3, _online_leaderboard_column_id_hopper_18_games_won },
    { 1, _online_leaderboard_column_id_hopper_18_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_18_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_18_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_18_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_18_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_18_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_18_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_18_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_18_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_18_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_18_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_18_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_18_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_18_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_18_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_18_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_18_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_18_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_18_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_18_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_18_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_18_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_18_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_18_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_18_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_18_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_18_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_18_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_18_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_18_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_18_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_18_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_19[34] =
{
    { 2, _online_leaderboard_column_id_hopper_19_games_played },
    { 3, _online_leaderboard_column_id_hopper_19_games_won },
    { 1, _online_leaderboard_column_id_hopper_19_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_19_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_19_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_19_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_19_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_19_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_19_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_19_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_19_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_19_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_19_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_19_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_19_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_19_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_19_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_19_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_19_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_19_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_19_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_19_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_19_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_19_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_19_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_19_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_19_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_19_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_19_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_19_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_19_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_19_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_19_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_19_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_20[34] =
{
    { 2, _online_leaderboard_column_id_hopper_20_games_played },
    { 3, _online_leaderboard_column_id_hopper_20_games_won },
    { 1, _online_leaderboard_column_id_hopper_20_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_20_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_20_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_20_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_20_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_20_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_20_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_20_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_20_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_20_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_20_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_20_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_20_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_20_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_20_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_20_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_20_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_20_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_20_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_20_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_20_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_20_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_20_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_20_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_20_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_20_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_20_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_20_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_20_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_20_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_20_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_20_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_21[34] =
{
    { 2, _online_leaderboard_column_id_hopper_21_games_played },
    { 3, _online_leaderboard_column_id_hopper_21_games_won },
    { 1, _online_leaderboard_column_id_hopper_21_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_21_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_21_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_21_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_21_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_21_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_21_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_21_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_21_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_21_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_21_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_21_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_21_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_21_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_21_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_21_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_21_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_21_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_21_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_21_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_21_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_21_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_21_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_21_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_21_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_21_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_21_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_21_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_21_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_21_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_21_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_21_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_22[34] =
{
    { 2, _online_leaderboard_column_id_hopper_22_games_played },
    { 3, _online_leaderboard_column_id_hopper_22_games_won },
    { 1, _online_leaderboard_column_id_hopper_22_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_22_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_22_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_22_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_22_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_22_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_22_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_22_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_22_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_22_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_22_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_22_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_22_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_22_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_22_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_22_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_22_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_22_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_22_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_22_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_22_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_22_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_22_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_22_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_22_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_22_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_22_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_22_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_22_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_22_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_22_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_22_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_23[34] =
{
    { 2, _online_leaderboard_column_id_hopper_23_games_played },
    { 3, _online_leaderboard_column_id_hopper_23_games_won },
    { 1, _online_leaderboard_column_id_hopper_23_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_23_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_23_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_23_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_23_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_23_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_23_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_23_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_23_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_23_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_23_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_23_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_23_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_23_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_23_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_23_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_23_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_23_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_23_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_23_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_23_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_23_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_23_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_23_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_23_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_23_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_23_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_23_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_23_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_23_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_23_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_23_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_24[34] =
{
    { 2, _online_leaderboard_column_id_hopper_24_games_played },
    { 3, _online_leaderboard_column_id_hopper_24_games_won },
    { 1, _online_leaderboard_column_id_hopper_24_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_24_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_24_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_24_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_24_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_24_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_24_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_24_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_24_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_24_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_24_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_24_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_24_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_24_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_24_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_24_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_24_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_24_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_24_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_24_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_24_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_24_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_24_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_24_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_24_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_24_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_24_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_24_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_24_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_24_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_24_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_24_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_25[34] =
{
    { 2, _online_leaderboard_column_id_hopper_25_games_played },
    { 3, _online_leaderboard_column_id_hopper_25_games_won },
    { 1, _online_leaderboard_column_id_hopper_25_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_25_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_25_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_25_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_25_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_25_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_25_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_25_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_25_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_25_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_25_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_25_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_25_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_25_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_25_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_25_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_25_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_25_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_25_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_25_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_25_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_25_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_25_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_25_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_25_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_25_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_25_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_25_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_25_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_25_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_25_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_25_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_26[34] =
{
    { 2, _online_leaderboard_column_id_hopper_26_games_played },
    { 3, _online_leaderboard_column_id_hopper_26_games_won },
    { 1, _online_leaderboard_column_id_hopper_26_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_26_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_26_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_26_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_26_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_26_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_26_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_26_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_26_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_26_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_26_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_26_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_26_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_26_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_26_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_26_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_26_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_26_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_26_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_26_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_26_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_26_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_26_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_26_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_26_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_26_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_26_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_26_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_26_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_26_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_26_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_26_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_27[34] =
{
    { 2, _online_leaderboard_column_id_hopper_27_games_played },
    { 3, _online_leaderboard_column_id_hopper_27_games_won },
    { 1, _online_leaderboard_column_id_hopper_27_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_27_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_27_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_27_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_27_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_27_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_27_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_27_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_27_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_27_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_27_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_27_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_27_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_27_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_27_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_27_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_27_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_27_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_27_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_27_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_27_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_27_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_27_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_27_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_27_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_27_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_27_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_27_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_27_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_27_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_27_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_27_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_28[34] =
{
    { 2, _online_leaderboard_column_id_hopper_28_games_played },
    { 3, _online_leaderboard_column_id_hopper_28_games_won },
    { 1, _online_leaderboard_column_id_hopper_28_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_28_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_28_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_28_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_28_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_28_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_28_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_28_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_28_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_28_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_28_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_28_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_28_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_28_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_28_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_28_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_28_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_28_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_28_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_28_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_28_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_28_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_28_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_28_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_28_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_28_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_28_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_28_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_28_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_28_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_28_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_28_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_29[34] =
{
    { 2, _online_leaderboard_column_id_hopper_29_games_played },
    { 3, _online_leaderboard_column_id_hopper_29_games_won },
    { 1, _online_leaderboard_column_id_hopper_29_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_29_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_29_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_29_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_29_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_29_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_29_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_29_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_29_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_29_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_29_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_29_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_29_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_29_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_29_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_29_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_29_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_29_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_29_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_29_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_29_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_29_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_29_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_29_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_29_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_29_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_29_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_29_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_29_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_29_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_29_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_29_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_30[34] =
{
    { 2, _online_leaderboard_column_id_hopper_30_games_played },
    { 3, _online_leaderboard_column_id_hopper_30_games_won },
    { 1, _online_leaderboard_column_id_hopper_30_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_30_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_30_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_30_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_30_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_30_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_30_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_30_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_30_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_30_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_30_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_30_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_30_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_30_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_30_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_30_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_30_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_30_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_30_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_30_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_30_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_30_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_30_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_30_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_30_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_30_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_30_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_30_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_30_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_30_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_30_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_30_high_score_31 },
};

static s_online_column_map const k_online_leaderboard_column_map_hopper_31[34] =
{
    { 2, _online_leaderboard_column_id_hopper_31_games_played },
    { 3, _online_leaderboard_column_id_hopper_31_games_won },
    { 1, _online_leaderboard_column_id_hopper_31_high_score_0 },
    { 4, _online_leaderboard_column_id_hopper_31_high_score_1 },
    { 5, _online_leaderboard_column_id_hopper_31_high_score_2 },
    { 6, _online_leaderboard_column_id_hopper_31_high_score_3 },
    { 7, _online_leaderboard_column_id_hopper_31_high_score_4 },
    { 8, _online_leaderboard_column_id_hopper_31_high_score_5 },
    { 9, _online_leaderboard_column_id_hopper_31_high_score_6 },
    { 10, _online_leaderboard_column_id_hopper_31_high_score_7 },
    { 11, _online_leaderboard_column_id_hopper_31_high_score_8 },
    { 12, _online_leaderboard_column_id_hopper_31_high_score_9 },
    { 13, _online_leaderboard_column_id_hopper_31_high_score_10 },
    { 14, _online_leaderboard_column_id_hopper_31_high_score_11 },
    { 15, _online_leaderboard_column_id_hopper_31_high_score_12 },
    { 16, _online_leaderboard_column_id_hopper_31_high_score_13 },
    { 17, _online_leaderboard_column_id_hopper_31_high_score_14 },
    { 18, _online_leaderboard_column_id_hopper_31_high_score_15 },
    { 19, _online_leaderboard_column_id_hopper_31_high_score_16 },
    { 20, _online_leaderboard_column_id_hopper_31_high_score_17 },
    { 21, _online_leaderboard_column_id_hopper_31_high_score_18 },
    { 22, _online_leaderboard_column_id_hopper_31_high_score_19 },
    { 23, _online_leaderboard_column_id_hopper_31_high_score_20 },
    { 24, _online_leaderboard_column_id_hopper_31_high_score_21 },
    { 25, _online_leaderboard_column_id_hopper_31_high_score_22 },
    { 26, _online_leaderboard_column_id_hopper_31_high_score_23 },
    { 27, _online_leaderboard_column_id_hopper_31_high_score_24 },
    { 28, _online_leaderboard_column_id_hopper_31_high_score_25 },
    { 29, _online_leaderboard_column_id_hopper_31_high_score_26 },
    { 30, _online_leaderboard_column_id_hopper_31_high_score_27 },
    { 31, _online_leaderboard_column_id_hopper_31_high_score_28 },
    { 32, _online_leaderboard_column_id_hopper_31_high_score_29 },
    { 33, _online_leaderboard_column_id_hopper_31_high_score_30 },
    { 34, _online_leaderboard_column_id_hopper_31_high_score_31 },
};

static s_online_leaderboard_column_map const k_online_leaderboard_column_map[k_online_leaderboard_id_count] =
{
    { 0xFFFF0000, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000003, k_online_leaderboard_column_map_global, NUMBEROF(k_online_leaderboard_column_map_global) },
    { 0x00000002, k_online_leaderboard_column_map_hopper_0, NUMBEROF(k_online_leaderboard_column_map_hopper_0) },
    { 0xFFFF0001, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0001, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000004, k_online_leaderboard_column_map_hopper_1, NUMBEROF(k_online_leaderboard_column_map_hopper_1) },
    { 0xFFFF0002, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0002, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000005, k_online_leaderboard_column_map_hopper_2, NUMBEROF(k_online_leaderboard_column_map_hopper_2) },
    { 0xFFFF0003, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0003, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000006, k_online_leaderboard_column_map_hopper_3, NUMBEROF(k_online_leaderboard_column_map_hopper_3) },
    { 0xFFFF0004, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0004, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000007, k_online_leaderboard_column_map_hopper_4, NUMBEROF(k_online_leaderboard_column_map_hopper_4) },
    { 0xFFFF0005, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0005, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000008, k_online_leaderboard_column_map_hopper_5, NUMBEROF(k_online_leaderboard_column_map_hopper_5) },
    { 0xFFFF0006, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0006, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000009, k_online_leaderboard_column_map_hopper_6, NUMBEROF(k_online_leaderboard_column_map_hopper_6) },
    { 0xFFFF0007, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0007, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000000A, k_online_leaderboard_column_map_hopper_7, NUMBEROF(k_online_leaderboard_column_map_hopper_7) },
    { 0xFFFF0008, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0008, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000000B, k_online_leaderboard_column_map_hopper_8, NUMBEROF(k_online_leaderboard_column_map_hopper_8) },
    { 0xFFFF0009, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0009, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000000C, k_online_leaderboard_column_map_hopper_9, NUMBEROF(k_online_leaderboard_column_map_hopper_9) },
    { 0xFFFF000A, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE000A, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000000D, k_online_leaderboard_column_map_hopper_10, NUMBEROF(k_online_leaderboard_column_map_hopper_10) },
    { 0xFFFF000B, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE000B, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000000E, k_online_leaderboard_column_map_hopper_11, NUMBEROF(k_online_leaderboard_column_map_hopper_11) },
    { 0xFFFF000C, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE000C, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000000F, k_online_leaderboard_column_map_hopper_12, NUMBEROF(k_online_leaderboard_column_map_hopper_12) },
    { 0xFFFF000D, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE000D, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000010, k_online_leaderboard_column_map_hopper_13, NUMBEROF(k_online_leaderboard_column_map_hopper_13) },
    { 0xFFFF000E, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE000E, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000011, k_online_leaderboard_column_map_hopper_14, NUMBEROF(k_online_leaderboard_column_map_hopper_14) },
    { 0xFFFF000F, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE000F, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000012, k_online_leaderboard_column_map_hopper_15, NUMBEROF(k_online_leaderboard_column_map_hopper_15) },
    { 0xFFFF0010, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0010, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000013, k_online_leaderboard_column_map_hopper_16, NUMBEROF(k_online_leaderboard_column_map_hopper_16) },
    { 0xFFFF0011, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0011, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000014, k_online_leaderboard_column_map_hopper_17, NUMBEROF(k_online_leaderboard_column_map_hopper_17) },
    { 0xFFFF0012, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0012, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000015, k_online_leaderboard_column_map_hopper_18, NUMBEROF(k_online_leaderboard_column_map_hopper_18) },
    { 0xFFFF0013, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0013, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000016, k_online_leaderboard_column_map_hopper_19, NUMBEROF(k_online_leaderboard_column_map_hopper_19) },
    { 0xFFFF0014, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0014, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000021, k_online_leaderboard_column_map_hopper_20, NUMBEROF(k_online_leaderboard_column_map_hopper_20) },
    { 0xFFFF0015, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0015, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000018, k_online_leaderboard_column_map_hopper_21, NUMBEROF(k_online_leaderboard_column_map_hopper_21) },
    { 0xFFFF0016, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0016, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000019, k_online_leaderboard_column_map_hopper_22, NUMBEROF(k_online_leaderboard_column_map_hopper_22) },
    { 0xFFFF0017, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0017, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000001A, k_online_leaderboard_column_map_hopper_23, NUMBEROF(k_online_leaderboard_column_map_hopper_23) },
    { 0xFFFF0018, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0018, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000001B, k_online_leaderboard_column_map_hopper_24, NUMBEROF(k_online_leaderboard_column_map_hopper_24) },
    { 0xFFFF0019, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0019, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000001C, k_online_leaderboard_column_map_hopper_25, NUMBEROF(k_online_leaderboard_column_map_hopper_25) },
    { 0xFFFF001A, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE001A, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000001D, k_online_leaderboard_column_map_hopper_26, NUMBEROF(k_online_leaderboard_column_map_hopper_26) },
    { 0xFFFF001B, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE001B, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000001E, k_online_leaderboard_column_map_hopper_27, NUMBEROF(k_online_leaderboard_column_map_hopper_27) },
    { 0xFFFF001C, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE001C, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x0000001F, k_online_leaderboard_column_map_hopper_28, NUMBEROF(k_online_leaderboard_column_map_hopper_28) },
    { 0xFFFF001D, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE001D, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000020, k_online_leaderboard_column_map_hopper_29, NUMBEROF(k_online_leaderboard_column_map_hopper_29) },
    { 0xFFFF001E, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE001E, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000017, k_online_leaderboard_column_map_hopper_30, NUMBEROF(k_online_leaderboard_column_map_hopper_30) },
    { 0xFFFF001F, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE001F, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0x00000022, k_online_leaderboard_column_map_hopper_31, NUMBEROF(k_online_leaderboard_column_map_hopper_31) },
    { 0xFFFF0020, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
    { 0xFFFE0020, k_online_leaderboard_column_map_skill, NUMBEROF(k_online_leaderboard_column_map_skill) },
};

/* ---------- public code */

unsigned long online_constant_get_session_search_query_id(e_online_session_search_query_id query_id)
{
    unsigned long result_query_id = static_cast<unsigned long>(-1);
    assert_tag_debug_untracked_jul_11_2011(734, query_id != k_online_session_search_query_none);
    assert_tag_debug_untracked_jul_11_2011(735, VALID_INDEX(query_id, NUMBEROF(k_online_session_search_query_id_map)));
    result_query_id = k_online_session_search_query_id_map[query_id];
    return result_query_id;
}

unsigned long online_constant_get_leaderboard_id(e_online_leaderboard_id leaderboard_id)
{
    unsigned long result_leaderboard_id = static_cast<unsigned long>(-1);
    assert_tag_debug_untracked_jul_11_2011(747, leaderboard_id != k_online_leaderboard_id_none);
    assert_tag_debug_untracked_jul_11_2011(748, VALID_INDEX(leaderboard_id, NUMBEROF(k_online_leaderboard_id_map)));
    result_leaderboard_id = k_online_leaderboard_id_map[leaderboard_id];
    return result_leaderboard_id;
}

e_online_leaderboard_id online_constant_get_leaderboard_by_id(unsigned long leaderboard_id)
{
    e_online_leaderboard_id result_leaderboard_id = k_online_leaderboard_id_none;
    for (long leaderboard_index = 0; leaderboard_index < NUMBEROF(k_online_leaderboard_id_map); leaderboard_index++)
    {
        if (k_online_leaderboard_id_map[leaderboard_index] == leaderboard_id)
        {
            result_leaderboard_id = static_cast<e_online_leaderboard_id>(leaderboard_index);
            break;
        }
    }
    return result_leaderboard_id;
}

unsigned short online_constant_get_leaderboard_column_id_by_view(e_online_leaderboard_column_id leaderboard_column_id, e_online_leaderboard_id leaderboard_id)
{
    assert_tag_debug_untracked_jul_11_2011(776, VALID_INDEX(leaderboard_id, NUMBEROF(k_online_leaderboard_id_map)));
    long result_leaderboard_column_id = k_online_leaderboard_id_column_none;
    s_online_leaderboard_column_map const * leaderboard_column_map = &k_online_leaderboard_column_map[leaderboard_id];
    for (long column_index = 0; column_index < leaderboard_column_map->column_map_count; column_index++)
    {
        if (leaderboard_column_map->column_map[column_index].column_id == leaderboard_column_id)
        {
            result_leaderboard_column_id = leaderboard_column_map->column_map[column_index].live_column_id;
            break;
        }
    }
    return static_cast<unsigned short>(result_leaderboard_column_id);
}

e_online_leaderboard_column_id online_constant_get_leaderboard_column_by_id_and_view(unsigned short leaderboard_column_id, unsigned long view_id)
{
    e_online_leaderboard_column_id result_leaderboard_column_id = k_online_leaderboard_id_column_none;
    for (long leaderboard_index = 0; leaderboard_index < NUMBEROF(k_online_leaderboard_column_map); leaderboard_index++)
    {
        s_online_leaderboard_column_map const * leaderboard_column_map = &k_online_leaderboard_column_map[leaderboard_index];
        if (leaderboard_column_map->leaderboard_id == view_id)
        {
            for (long column_index = 0; column_index < leaderboard_column_map->column_map_count; column_index++)
            {
                if (leaderboard_column_map->column_map[column_index].live_column_id == leaderboard_column_id)
                {
                    result_leaderboard_column_id = leaderboard_column_map->column_map[column_index].column_id;
                    break;
                }
            }
        }
    }
    return result_leaderboard_column_id;
}

unsigned long online_constant_get_context_id(e_online_context_id context_id)
{
    unsigned long result_context_id = static_cast<unsigned long>(-1);
    assert_tag_debug_untracked_jul_11_2011(824, context_id != k_online_context_id_none);
    assert_tag_debug_untracked_jul_11_2011(825, VALID_INDEX(context_id, NUMBEROF(k_online_context_id_map)));
    result_context_id = k_online_context_id_map[context_id];
    return result_context_id;
}

e_online_context_id online_constant_get_context_by_id(unsigned long context_id)
{
    e_online_context_id result_context_id = k_online_context_id_none;
    for (long context_index = 0; context_index < NUMBEROF(k_online_context_id_map); context_index++)
    {
        if (context_id == k_online_context_id_map[context_index])
        {
            result_context_id = static_cast<e_online_context_id>(context_id); // returns the id itself, not its index
            break;
        }
    }
    return result_context_id;
}

unsigned long online_constant_get_context_value(e_online_context_value context_value)
{
    unsigned long result_context_value = static_cast<unsigned long>(-1);
    assert_tag_debug_untracked_jul_11_2011(854, context_value != k_online_context_value_none);
    assert_tag_debug_untracked_jul_11_2011(855, VALID_INDEX(context_value, NUMBEROF(k_online_context_value_map)));
    result_context_value = k_online_context_value_map[context_value];
    return result_context_value;
}

e_online_context_value online_constant_get_context_value_by_value(unsigned long context_value)
{
    e_online_context_value result_context_value = k_online_context_value_none;
    for (long context_value_index = 0; context_value_index < NUMBEROF(k_online_context_value_map); context_value_index++)
    {
        if (context_value == k_online_context_value_map[context_value_index])
        {
            result_context_value = static_cast<e_online_context_value>(context_value_index);
            break;
        }
    }
    return result_context_value;
}

unsigned long online_constant_get_property_id(e_online_property_id property_id)
{
    unsigned long result_property_id = static_cast<unsigned long>(-1);
    assert_tag_debug_untracked_jul_11_2011(884, property_id != k_online_property_id_none);
    assert_tag_debug_untracked_jul_11_2011(885, VALID_INDEX(property_id, NUMBEROF(k_online_property_id_map)));
    result_property_id = k_online_property_id_map[property_id];
    return result_property_id;
}

e_online_property_id online_constant_get_property_by_id(unsigned long property_id)
{
    e_online_property_id result_property_id = k_online_property_id_none;
    for (long property_index = 0; property_index < NUMBEROF(k_online_property_id_map); property_index++)
    {
        if (property_id == k_online_property_id_map[property_index])
        {
            result_property_id = static_cast<e_online_property_id>(property_index);
            break;
        }
    }
    return result_property_id;
}

e_online_data_type online_constant_get_property_data_type(e_online_property_id property_id)
{
    e_online_data_type data_type = _online_data_null;
    assert_tag_debug_untracked_jul_11_2011(914, property_id != k_online_property_id_none);
    assert_tag_debug_untracked_jul_11_2011(915, VALID_INDEX(property_id, NUMBEROF(k_online_property_data_type_map)));
    data_type = k_online_property_data_type_map[property_id];
    return data_type;
}

e_online_leaderboard_id online_constant_get_hopper_leaderboard_id_by_xlast_index(long xlast_index)
{
    e_online_leaderboard_id hopper_leaderboard_id = k_online_leaderboard_id_none;
    assert_tag_debug_untracked_jul_11_2011(927, VALID_INDEX(xlast_index, k_online_xlast_leaderboard_count));
    hopper_leaderboard_id = static_cast<e_online_leaderboard_id>(xlast_index * 3 + _online_leaderboard_id_hopper_0);
    assert_tag_debug_untracked_jul_11_2011(931, hopper_leaderboard_id >= 0 && hopper_leaderboard_id < k_online_leaderboard_id_count);
    return hopper_leaderboard_id;
}

e_online_leaderboard_id online_constant_get_hopper_skill_leaderboard_id_by_xlast_index(long xlast_index, bool ranked)
{
    e_online_leaderboard_id hopper_skill_leaderboard_id = k_online_leaderboard_id_none;
    e_online_context_value game_type = online_constant_get_game_type(ranked);
    assert_tag_debug_untracked_jul_11_2011(943, VALID_INDEX(xlast_index, k_online_xlast_leaderboard_count));
    if (game_type == _online_context_value_game_type_ranked)
    {
        hopper_skill_leaderboard_id = static_cast<e_online_leaderboard_id>(xlast_index * 3 + _online_leaderboard_id_hopper_0_ranked_skill);
    }
    else if (game_type == _online_context_value_game_type_standard)
    {
        hopper_skill_leaderboard_id = static_cast<e_online_leaderboard_id>(xlast_index * 3 + _online_leaderboard_id_hopper_0_social_skill);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(955, "unknown game type");
    }
    assert_tag_debug_untracked_jul_11_2011(958, hopper_skill_leaderboard_id >= 0 && hopper_skill_leaderboard_id < k_online_leaderboard_id_count);
    return hopper_skill_leaderboard_id;
}

e_online_context_value online_constant_get_game_type(bool ranked)
{
    e_online_context_value context_value = k_online_context_value_none;
    if (ranked)
    {
        context_value = _online_context_value_game_type_ranked;
    }
    else
    {
        context_value = _online_context_value_game_type_standard;
    }
    assert_tag_debug_untracked_jul_11_2011(977, context_value != k_online_context_value_none);
    return context_value;
}

e_online_context_value online_constant_get_game_mode_by_xlast_index(long xlast_index)
{
    e_online_context_value context_value = k_online_context_value_none;
    assert_tag_debug_untracked_jul_11_2011(987, VALID_INDEX(xlast_index, k_online_xlast_leaderboard_count));
    context_value = static_cast<e_online_context_value>(xlast_index + _online_context_value_game_mode_hopper_0);
    assert_tag_debug_untracked_jul_11_2011(991, context_value >= _online_context_value_game_mode_hopper_0 && context_value <= k_online_context_value_last_game_mode_hopper);
    return context_value;
}

bool online_constant_property_id_is_matchmaking_weighted_parameter(e_online_property_id property_id)
{
    bool result = false;
    switch (property_id)
    {
    case _online_property_id_weighted_average_party_mu:
    case _online_property_id_weighted_min_party_skill:
    case _online_property_id_weighted_max_party_skill:
    case _online_property_id_weighted_average_party_skill:
    case _online_property_id_weighted_social_motivation:
    case _online_property_id_weighted_social_tone:
    case _online_property_id_weighted_social_chattiness:
    case _online_property_id_weighted_social_teamwork:
    case _online_property_id_weighted_locality_x:
    case _online_property_id_weighted_locality_y:
    case _online_property_id_weighted_locality_z:
    case _online_property_id_weighted_language:
    case _online_property_id_weighted_average_experience:
    case _online_property_id_weighted_dlc_1:
    case _online_property_id_weighted_dlc_2:
    case _online_property_id_weighted_dlc_3:
    case _online_property_id_weighted_has_guests:
        result = true;
        break;
    }
    return result;
}

float online_constant_get_default_mu(void)
{
    return 3.0f;
}

float online_constant_get_default_sigma(void)
{
    return 1.0f;
}

float online_constant_get_trueskill_scale(void)
{
    return 8.33333f;
}

char const * online_property_id_get_name(e_online_property_id property_id)
{
    assert_tag_debug_untracked_jul_11_2011(1050, VALID_INDEX(property_id, NUMBEROF(k_online_property_id_names)));
    return k_online_property_id_names[property_id];
}

char const * online_context_id_get_name(e_online_context_id context_id)
{
    assert_tag_debug_untracked_jul_11_2011(1058, VALID_INDEX(context_id, NUMBEROF(k_online_context_id_names)));
    return k_online_context_id_names[context_id];
}

/* ---------- private code */
