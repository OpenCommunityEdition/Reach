#pragma once
#ifndef __NETWORK_LEADERBOARD_H__
#define __NETWORK_LEADERBOARD_H__

/* ---------- headers */

/* ---------- constants */

enum e_network_leaderboard_write_status
{
    _network_leaderboard_write_none = 0,
    _network_leaderboard_write_in_progress = 1,
    _network_leaderboard_write_completed = 2,
    k_network_leaderboard_write_status_count
};

enum
{
    k_leaderboard_high_score_column_count = 32
};

/* ---------- definitions */

class c_game_results;
struct s_network_session_player;

/* ---------- prototypes */

extern bool network_leaderboard_player_stats_valid(s_network_session_player const * player);
extern void network_leaderboard_refresh(void);
extern void network_leaderboard_write_stats(long managed_session_index, c_game_results const * game_results);
extern e_network_leaderboard_write_status network_leaderboard_get_write_status(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LEADERBOARD_H__

