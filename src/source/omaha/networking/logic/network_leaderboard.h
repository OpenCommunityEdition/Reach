#pragma once
#ifndef __NETWORK_LEADERBOARD_H__
#define __NETWORK_LEADERBOARD_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_leaderboard_high_score_column_count = 32
};

/* ---------- definitions */

struct s_network_session_player;

/* ---------- prototypes */

extern bool network_leaderboard_player_stats_valid(s_network_session_player const * player);
extern void network_leaderboard_refresh(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LEADERBOARD_H__

