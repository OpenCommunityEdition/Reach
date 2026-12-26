#pragma once
#ifndef __GAME_STATBORG_H__
#define __GAME_STATBORG_H__

/* ---------- headers */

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
    short get_player_stat(long player_index, e_statborg_entry statistic);
    short get_team_stat(e_multiplayer_team team_index, e_statborg_entry statistic);
};

struct s_game_statborg_game_results_snapshot
{
    s_game_statborg_game_results_snapshot(void);

    unsigned char m_data[198];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_STATBORG_H__
