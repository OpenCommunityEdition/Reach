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

/* ---------- prototypes */

extern void game_results_griefing_statistic_increment(long player_index, e_game_results_player_griefing_statistic statistic, float amount);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_RESULTS_H__
