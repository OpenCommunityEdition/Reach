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

struct s_machine_identifier;

struct s_game_results_game_engine_snapshot
{
    long m_data[4100 / 4];
};

/* ---------- prototypes */

extern void game_results_griefing_statistic_increment(long player_index, e_game_results_player_griefing_statistic statistic, float amount);
extern void game_results_notify_only_machine_with_full_connectivity(s_machine_identifier const * machine_identifier);
extern void game_results_notify_machine_on_only_team_with_full_connectivity(s_machine_identifier const * machine_identifier);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_RESULTS_H__
