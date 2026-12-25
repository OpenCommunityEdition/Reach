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

enum e_network_leaderboard_clear_type
{
    _network_leaderboard_clear_hopper = 0,
    _network_leaderboard_clear_global_unarbitrated = 1,
    k_network_leaderboard_clear_type_count
};

enum
{
    k_leaderboard_high_score_column_count = 32
};

/* ---------- definitions */

class c_game_results;
struct game_player_options;
struct s_network_session_player;

/* ---------- prototypes */

extern bool online_xuid_is_guest_account(unsigned __int64 xuid);

extern bool network_leaderboard_initialize(void);
extern void network_leaderboard_dispose(void);
extern void network_leaderboard_update(void);
extern bool network_leaderboard_get_user_query_status(enum e_controller_index controller_index, struct c_status_line * status_line);
extern bool network_leaderboard_get_player_write_status(long player_index, struct c_status_line * status_line);
extern void network_leaderboard_clear_user(e_network_leaderboard_clear_type clear_type, long user_index);
extern void network_leaderboard_clear(e_network_leaderboard_clear_type clear_type, char const * password);
extern bool network_leaderboard_player_stats_valid(s_network_session_player const * player);
extern void network_leaderboard_refresh(void);
extern void network_leaderboard_write_initial_stats(
    long managed_session_index,
    unsigned short hopper_identifier,
    bool is_ranked,
    bool use_team_scoring,
    long draw_probability,
    float beta,
    float tau,
    game_player_options const * player_options);
extern void network_leaderboard_write_stats(long managed_session_index, c_game_results const * game_results);
extern e_network_leaderboard_write_status network_leaderboard_get_write_status(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LEADERBOARD_H__
