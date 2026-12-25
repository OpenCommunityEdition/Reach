#pragma once
#ifndef __ONLINE_STATISTICS_XENON_H__
#define __ONLINE_STATISTICS_XENON_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\networking\online\online_constants_xenon.h"

/* ---------- constants */

enum e_online_stats_query_status
{
    _online_stats_query_none = 0,
    _online_stats_query_in_progress = 1,
    _online_stats_query_complete = 2,
    _online_stats_query_failed = 3,
    k_online_stats_query_status_count = 4
};

enum
{
    k_online_stat_query_column_count = 34,
    k_online_stat_query_player_count = 101,
    k_online_stat_query_leaderboard_count = 3
};

/* ---------- definitions */

struct s_online_stat
{
    long column_id;
    s_online_data data;
};

struct s_online_player_stat_collection
{
    unsigned __int64 xuid;
    char gamertag[16];
    long stat_count;
    s_online_stat stats[k_online_stat_query_column_count];
};

struct s_online_stat_query_leaderboard_result
{
    e_online_leaderboard_id leaderboard_id;
    long player_count;
    s_online_player_stat_collection player_stats[k_online_stat_query_player_count];
};

struct s_online_stat_query_result
{
    long leaderboard_count;
    s_online_stat_query_leaderboard_result leaderboard_results[k_online_stat_query_leaderboard_count];
};

struct s_online_stat_query
{
    e_online_leaderboard_id leaderboard_id;
    long column_count;
    long column_ids[k_online_stat_query_column_count];
};

/* ---------- prototypes */

extern bool online_stats_query_initiate(e_controller_index controller_index, long xuid_count, unsigned __int64 const * xuids, long query_count, s_online_stat_query const * queries);
extern e_online_stats_query_status online_stats_query_get_status(e_controller_index controller_index);
extern bool online_stats_query_get_results(e_controller_index controller_index, s_online_stat_query_result * result);
extern void online_statistics_initialize(void);
extern void online_statistics_dispose(void);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_STATISTICS_XENON_H__

