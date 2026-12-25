#pragma once
#ifndef __NETWORK_FRIENDS_LEADERBOARD_H__
#define __NETWORK_FRIENDS_LEADERBOARD_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\online_constants_xenon.h"

/* ---------- constants */

enum e_network_friends_leaderboard_controller_flags
{
    _network_friends_leaderboard_controller_scores_ready = 0,
    _network_friends_leaderboard_controller_query_in_progress = 1,
    k_network_friends_leaderboard_controller_flags_count = 2
};

enum
{
    k_maximum_network_friends_leaderboard_friends = 100
};

/* ---------- definitions */

struct s_network_friends_leaderboard_friend_score
{
    char gamertag[16];
    long high_score;
};

struct s_network_friends_leaderboard_controller
{
    c_flags<e_network_friends_leaderboard_controller_flags, unsigned char, k_network_friends_leaderboard_controller_flags_count> flags;
    long xlast_index;
    e_online_leaderboard_id leaderboard_id;
    long column_index;
    long column_id;
    long high_score;
    long friend_count;
    s_static_array<s_network_friends_leaderboard_friend_score, k_maximum_network_friends_leaderboard_friends> friend_scores;
};

class c_network_friends_leaderboard_controller_monitor :
    public c_controller_monitor
{
public:
    virtual bool controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);
};

struct s_network_friends_leaderboard_globals
{
    c_network_friends_leaderboard_controller_monitor controller_monitor;
    s_static_array<s_network_friends_leaderboard_controller, k_number_of_controllers> controllers;
};

/* ---------- prototypes */

extern bool network_friends_leaderboard_initialize(void);
extern void network_friends_leaderboard_dispose(void);
extern void network_friends_leaderboard_update(void);
extern bool network_friends_leaderboard_ui_enabled(void);
extern bool network_friends_leaderboard_get_ui_friend_score(unsigned __int64 xuid, long score, s_network_friends_leaderboard_friend_score * out_friend_score);
extern void network_friends_leaderboard_query(long xlast_index, long column_index);
extern void network_friends_leaderboard_initialize_controller(e_controller_index controller_index);
extern void network_friends_leaderboard_initiate_controller_query(e_controller_index controller_index, long xlast_index, long column_index);
extern void network_friends_leaderboard_update_query(void);
extern void network_friends_leaderboard_update_controller_query(e_controller_index controller_index);

/* ---------- globals */

extern bool g_network_friends_leaderboard_test_enabled;

/* ---------- public code */

#endif // __NETWORK_FRIENDS_LEADERBOARD_H__
