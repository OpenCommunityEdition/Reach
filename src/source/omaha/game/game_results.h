#pragma once
#ifndef __GAME_RESULTS_H__
#define __GAME_RESULTS_H__

/* ---------- headers */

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

class c_game_results
{
public:
    bool initialized; // 0x0
    bool finalized; // 0x1
};

/* ---------- prototypes */

extern c_game_results const * game_results_get_final_results(void);
extern void game_results_griefing_statistic_increment(long player_index, e_game_results_player_griefing_statistic statistic, float amount);
extern void game_results_notify_only_machine_with_full_connectivity(s_machine_identifier const * machine_identifier);
extern void game_results_notify_machine_on_only_team_with_full_connectivity(s_machine_identifier const * machine_identifier);
extern void game_results_incremental_update_encode(c_bitstream * packet, s_game_results_incremental_update const * update);
extern bool game_results_incremental_update_decode(c_bitstream * packet, s_game_results_incremental_update * update);
extern bool game_results_incremental_update_clear_for_comparison(s_game_results_incremental_update * update_a, s_game_results_incremental_update * update_b);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_RESULTS_H__
