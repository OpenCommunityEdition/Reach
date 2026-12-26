#pragma once
#ifndef __GAME_STATBORG_H__
#define __GAME_STATBORG_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"

/* ---------- constants */

enum e_multiplayer_team;

enum e_statborg_entry
{
    _statborg_entry_round_score = 0,
};

/* ---------- definitions */

class c_game_statborg
{
public:
    void adjust_player_stat(long player_index, e_statborg_entry statistic, short adjustment, long game_results_statistic, bool propagate_to_teams);
    short get_player_stat(long player_index, e_statborg_entry statistic);
    void adjust_team_stat(e_multiplayer_team team_index, e_statborg_entry statistic, short adjustment, long game_results_statistic);
    short get_team_stat(e_multiplayer_team team_index, e_statborg_entry statistic);
    void player_added(long player_index);
    static void player_left(long player_index);
    static void player_rejoined(long player_index);
    static void player_deleted(long player_index);
    void player_indices_swapped(long player_absolute_index_a, long player_absolute_index_b);
    static void player_changed_indices(long player_old_index, long player_new_index);
    void player_changed_teams(long player_index, short old_team_index, short new_team_index);
};

struct s_game_statborg_game_results_snapshot
{
    s_game_statborg_game_results_snapshot(void);

    unsigned char m_data[198];
};

/* ---------- prototypes */

/* ---------- globals */

extern bool game_engine_debug_statborg;

/* ---------- public code */

#endif // __GAME_STATBORG_H__
