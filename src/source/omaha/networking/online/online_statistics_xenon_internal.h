#pragma once
#ifndef __ONLINE_STATISTICS_XENON_INTERNAL_H__
#define __ONLINE_STATISTICS_XENON_INTERNAL_H__

/* ---------- headers */

#include <xtl.h>

#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\online_constants_xenon.h"
#include "omaha\networking\online\online_statistics_xenon.h"

/* ---------- constants */

enum e_online_stats_write_status
{
    _online_stats_write_none = 0,
    _online_stats_write_in_progress = 1,
    _online_stats_write_complete = 2,
    _online_stats_write_failed = 3,
    k_online_stats_write_status_count = 4,
};

enum
{
    k_online_stat_query_result_buffer_size = 0x2000,
    k_online_stat_write_maximum_leaderboards = 4,
    k_online_stat_write_maximum_properties = 34,
    k_online_stat_write_maximum_players = 16,
};

/* ---------- definitions */

struct s_online_stat_write_property
{
    e_online_property_id property_id;
    s_online_data data;
};

struct s_online_stat_write
{
    e_online_leaderboard_id leaderboard_id;
    long property_count;
    s_online_stat_write_property properties[16];
};

struct s_internal_leaderboard_write
{
    DWORD view_id;
    DWORD property_count;
    XUSER_PROPERTY properties[k_online_stat_write_maximum_properties];
};

class c_statistics_query_overlapped_task : public c_overlapped_task
{
public:
    c_statistics_query_overlapped_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);

    void initialize(long xuid_count, unsigned __int64 const * xuids, long query_count, XUSER_STATS_SPEC const * queries);

    unsigned char m_result_buffer[k_online_stat_query_result_buffer_size];
    DWORD m_result_size;
    long m_xuid_count;
    XUID m_xuids[k_online_stat_query_player_count];
    long m_query_count;
    XUSER_STATS_SPEC m_queries[k_online_stat_query_leaderboard_count];
};

class c_statistics_write_overlapped_task : public c_overlapped_task
{
public:
    c_statistics_write_overlapped_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);

    void initialize(void * session_handle, unsigned __int64 xuid, long write_count, s_internal_leaderboard_write const * leaderboard_writes);

private:
    void * m_session_handle;
    unsigned __int64 m_xuid;
    long m_leaderboard_write_count;
    s_internal_leaderboard_write m_leaderboard_writes[k_online_stat_write_maximum_leaderboards];
    XSESSION_VIEW_PROPERTIES m_views[k_online_stat_write_maximum_leaderboards];
};

struct s_online_statistics_globals
{
    bool initialized;
    s_static_array<c_statistics_query_overlapped_task *, k_number_of_controllers> query_tasks;
    c_statistics_write_overlapped_task * global_write_task;
    s_static_array<c_statistics_write_overlapped_task *, k_online_stat_write_maximum_players> write_tasks;
};

/* ---------- prototypes */

extern bool online_global_stats_write_initiate(void * session_handle, long write_count, s_online_stat_write const * writes);
extern e_online_stats_write_status online_global_stats_write_get_status(void);
extern bool online_stats_write_initiate(long player_index, void * session_handle, unsigned __int64 xuid, long write_count, s_online_stat_write const * writes);
extern e_online_stats_write_status online_stats_write_get_status(long player_index);
extern void online_user_reset_stats_synchronous(e_online_leaderboard_id leaderboard_id, long controller_index);
extern void online_reset_stats_synchronous(e_online_leaderboard_id leaderboard_id);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_STATISTICS_XENON_INTERNAL_H__
