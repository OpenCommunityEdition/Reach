#pragma once
#ifndef __GAME_RESULTS_H__
#define __GAME_RESULTS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_results_player_griefing_statistic
{
    _game_results_player_griefing_statistic_betrayals = 0,
    _game_results_player_griefing_statistic_shield_damage = 1,
    _game_results_player_griefing_statistic_body_damage = 2,
    _game_results_player_griefing_statistic_betrayal_penalty = 3,
    _game_results_player_griefing_statistic_shield_damage_penalty = 4,
    _game_results_player_griefing_statistic_body_damage_penalty = 5,
};

enum e_game_results_game_end_reason
{
    _game_results_game_end_reason_none = 0,
    _game_results_game_end_simulation_first_reason = 5,
    k_game_results_game_end_reason_count = 15
};

enum e_game_results_statistic
{
    _game_results_statistic_games_played = 0
};

/* ---------- definitions */

class c_bitstream;
struct s_machine_identifier;

struct s_game_results_game_engine_snapshot
{
    long m_data[4100 / 4];
};

struct s_game_results_incremental_update
{
    unsigned char m_data[39912 - 8];
};

struct s_integer_statistic
{
    unsigned short value : 15;
    unsigned short unused : 1;
};

struct s_game_results_player_data
{
    bool exists; // 0x0
    unsigned char m_pad_001[0x30 - 0x01];
    unsigned __int64 xuid; // 0x30
    unsigned char m_pad_038[0x140 - 0x38];
}; // 0x140

struct s_game_results_player_statistics
{
    s_integer_statistic statistics[0x6B8 / 2]; // 0x0
}; // 0x6B8

class c_game_results
{
public:
    bool initialized; // 0x0
    bool finalized; // 0x1
    bool unreliable; // 0x2
    unsigned char m_pad_00003[0x05 - 0x03];
    c_enum_no_init<e_game_results_game_end_reason, unsigned char, _game_results_game_end_reason_none, k_game_results_game_end_reason_count> game_end_reason; // 0x5
    unsigned char m_pad_00006[0x18 - 0x06];
    bool is_matchmade_game; // 0x18
    s_game_matchmaking_options matchmaking_options; // 0x1C
    unsigned char m_pad_after_matchmaking_options[0xFB08 - 0x1C - sizeof(s_game_matchmaking_options)];
    s_game_results_player_data players[k_maximum_players]; // 0xFB08
    unsigned char m_pad_10F08[0x110C8 - 0x10F08];
    s_game_results_player_statistics player_statistics[k_maximum_players]; // 0x110C8
};

/* ---------- prototypes */

extern c_game_results const * game_results_get_final_results(void);
extern void game_results_griefing_statistic_increment(long player_index, e_game_results_player_griefing_statistic statistic, float amount);
extern void game_results_notify_only_machine_with_full_connectivity(s_machine_identifier const * machine_identifier);
extern void game_results_notify_machine_on_only_team_with_full_connectivity(s_machine_identifier const * machine_identifier);
extern void game_results_incremental_update_encode(c_bitstream * packet, s_game_results_incremental_update const * update);
extern bool game_results_incremental_update_decode(c_bitstream * packet, s_game_results_incremental_update * update);
extern bool game_results_incremental_update_clear_for_comparison(s_game_results_incremental_update * update_a, s_game_results_incremental_update * update_b);
extern bool game_results_get_game_finalized(void);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_RESULTS_H__
