#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_statistics_xenon.cpp"
#line 1 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_statistics_xenon.cpp"

/* ---------- headers */

#include "omaha\networking\online\online_statistics_xenon.h"
#include "omaha\networking\online\online_statistics_xenon_internal.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\async_xoverlapped_memory.h"
#include "omaha\memory\crc.h"
#include "omaha\networking\online\online_xenon.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool managed_session_handle_valid(void * session_handle);

/* ---------- globals */

static s_online_statistics_globals g_online_statistics_globals;

/* ---------- public code */

void online_statistics_initialize(void)
{
    memset(&g_online_statistics_globals, 0, sizeof(g_online_statistics_globals));
    g_online_statistics_globals.global_write_task =
        new(__FILE__, 224, _overlapped_allocation_marker) c_statistics_write_overlapped_task(__FILE__, 224);

    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        g_online_statistics_globals.query_tasks[controller_index] =
            new(__FILE__, 228, _overlapped_allocation_marker) c_statistics_query_overlapped_task(__FILE__, 228);
    }

    for (long player_index = 0; player_index < k_online_stat_write_maximum_players; ++player_index)
    {
        g_online_statistics_globals.write_tasks[player_index] =
            new(__FILE__, 233, _overlapped_allocation_marker) c_statistics_write_overlapped_task(__FILE__, 233);
    }

    g_online_statistics_globals.initialized = true;
}

void online_statistics_dispose(void)
{
    overlapped_track_delete(g_online_statistics_globals.global_write_task);

    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        overlapped_track_delete(g_online_statistics_globals.query_tasks[controller_index]);
    }

    for (long player_index = 0; player_index < k_online_stat_write_maximum_players; ++player_index)
    {
        overlapped_track_delete(g_online_statistics_globals.write_tasks[player_index]);
    }

    memset(&g_online_statistics_globals, 0, sizeof(g_online_statistics_globals));
    g_online_statistics_globals.initialized = false;
}

bool online_stats_query_initiate(
    e_controller_index controller_index,
    long user_count,
    unsigned __int64 const * xuids,
    long query_count,
    s_online_stat_query const * queries)
{
    bool task_started = false;
    assert_tag_debug_untracked_jul_11_2011(271, online_stats_query_get_status(controller_index) != _online_stats_query_in_progress);

    XUSER_STATS_SPEC stat_queries[k_online_stat_query_leaderboard_count];
    unsigned __int64 user_xuids[k_online_stat_query_player_count];
    memset(stat_queries, 0, sizeof(stat_queries));

    assert_tag_debug_untracked_jul_11_2011(282, query_count <= NUMBEROF(stat_queries));
    assert_tag_debug_untracked_jul_11_2011(285, user_count <= NUMBEROF(user_xuids));

    for (long user_index = 0; user_index < user_count; ++user_index)
    {
        user_xuids[user_index] = xuids[user_index];
    }

    for (long query_index = 0; query_index < query_count; ++query_index)
    {
        s_online_stat_query const * current_query = &queries[query_index];
        XUSER_STATS_SPEC * current_stat_spec = &stat_queries[query_index];

        assert_tag_debug_untracked_jul_11_2011(298, current_query->leaderboard_id != k_online_leaderboard_id_none);
        current_stat_spec->dwViewId = online_constant_get_leaderboard_id(current_query->leaderboard_id);
        current_stat_spec->dwNumColumnIds = current_query->column_count;
        assert_tag_debug_untracked_jul_11_2011(302, current_query->column_count > 0);
        assert_tag_debug_untracked_jul_11_2011(303, current_query->column_count <= NUMBEROF(current_stat_spec->rgwColumnIds));

        for (long column_index = 0; column_index < current_query->column_count; ++column_index)
        {
            vassert_tag_debug_untracked_jul_11_2011(
                307,
                current_query->column_ids[column_index] != k_online_leaderboard_id_column_none,
                "current_query->columns[column_index] != k_online_leaderboard_id_column_none");
            current_stat_spec->rgwColumnIds[column_index] = online_constant_get_leaderboard_column_id_by_view(
                static_cast<e_online_leaderboard_column_id>(current_query->column_ids[column_index]),
                current_query->leaderboard_id);
        }
    }

    g_online_statistics_globals.query_tasks[controller_index]->initialize(
        user_count,
        user_xuids,
        query_count,
        stat_queries);

    task_started = overlapped_task_start_internal(g_online_statistics_globals.query_tasks[controller_index], __FILE__, 315);
    if (!task_started)
    {
        generate_event(
            _event_error,
            "networking:online:statistics: failed to initiate stats query for controller %d, query count %d",
            controller_index,
            query_count);
    }

    return task_started;
}

e_online_stats_query_status online_stats_query_get_status(e_controller_index controller_index)
{
    e_overlapped_task_state task_state = g_online_statistics_globals.query_tasks[controller_index]->get_task_state();
    e_online_stats_query_status status = _online_stats_query_none;
    switch (task_state)
    {
    case _overlapped_task_state_starting:
    case _overlapped_task_state_pending:
    case _overlapped_task_state_completing:
        status = _online_stats_query_in_progress;
        break;
    case _overlapped_task_state_succeeded:
        status = _online_stats_query_complete;
        break;
    case _overlapped_task_state_failed:
        status = _online_stats_query_failed;
        break;
    case _overlapped_task_state_none:
        status = _online_stats_query_none;
        break;
    default:
        generate_event(
            _event_error,
            "networking:online:statistics: unexpected task state %d for stats query (controller %d)",
            task_state,
            controller_index);
        status = _online_stats_query_none;
        break;
    }
    return status;
}

bool online_stats_query_get_results(e_controller_index controller_index, s_online_stat_query_result * result_out)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(365, result_out);
    assert_tag_debug_untracked_jul_11_2011(366, online_stats_query_get_status(controller_index) == _online_stats_query_complete);

    memset(result_out, 0, sizeof(*result_out));
    XUSER_STATS_READ_RESULTS const * stats_results =
        reinterpret_cast<XUSER_STATS_READ_RESULTS const *>(g_online_statistics_globals.query_tasks[controller_index]->m_result_buffer);
    if (!VALID_COUNT(stats_results->dwNumViews, k_online_stat_query_leaderboard_count))
    {
        generate_event(
            _event_error,
            "networking:online:statistics: out of range query results count %d (controller %d)",
            stats_results->dwNumViews,
            controller_index);
        goto cleanup;
    }
    result_out->leaderboard_count = stats_results->dwNumViews;
    for (long view_index = 0; view_index < result_out->leaderboard_count; ++view_index)
    {
        s_online_stat_query_leaderboard_result * leaderboard_result = &result_out->leaderboard_results[view_index];
        XUSER_STATS_VIEW const * view = &stats_results->pViews[view_index];
        if (!VALID_COUNT(view->dwNumRows, k_online_stat_query_player_count))
        {
            generate_event(
                _event_error,
                "networking:online:statistics: out of range player count %d for leaderboard %d (user %d)",
                view->dwNumRows,
                view_index,
                controller_index);
            goto cleanup;
        }

        leaderboard_result->leaderboard_id = online_constant_get_leaderboard_by_id(view->dwViewId);
        leaderboard_result->player_count = view->dwNumRows;
        for (long row_index = 0; row_index < leaderboard_result->player_count; ++row_index)
        {
            XUSER_STATS_ROW const * row = &view->pRows[row_index];
            s_online_player_stat_collection * player_stats = &leaderboard_result->player_stats[row_index];
            if (!VALID_COUNT(row->dwNumColumns, k_online_stat_query_column_count))
            {
                generate_event(
                    _event_error,
                    "networking:online:statistics: out of range stat count %d for leaderboard %d player %d (controller %d)",
                    row->dwNumColumns,
                    view_index,
                    row_index,
                    controller_index);
                goto cleanup;
            }

            player_stats->xuid = row->xuid;
            csstrnzcpy(player_stats->gamertag, row->szGamertag, sizeof(player_stats->gamertag));
            player_stats->stat_count = row->dwNumColumns;
            for (long column_index = 0; column_index < player_stats->stat_count; ++column_index)
            {
                XUSER_STATS_COLUMN const * column = &row->pColumns[column_index];
                s_online_stat * stat = &player_stats->stats[column_index];
                stat->column_id = online_constant_get_leaderboard_column_by_id_and_view(
                    column->wColumnId,
                    view->dwViewId);
                stat->data = *reinterpret_cast<s_online_data const *>(&column->Value);
            }
        }
    }
    success = true;

cleanup:
    return success;
}

bool online_global_stats_write_initiate(void * session_handle, long write_count, s_online_stat_write const * writes)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(454, online_global_stats_write_get_status() != _online_stats_write_in_progress);

    s_internal_leaderboard_write leaderboard_writes[k_online_stat_write_maximum_leaderboards];
    assert_tag_debug_untracked_jul_11_2011(460, write_count <= NUMBEROF(leaderboard_writes));
    memset(leaderboard_writes, 0, sizeof(leaderboard_writes));

    for (long write_index = 0; write_index < write_count; ++write_index)
    {
        s_internal_leaderboard_write * current_write = &leaderboard_writes[write_index];
        s_online_stat_write const * stat_write = &writes[write_index];
        current_write->view_id = online_constant_get_leaderboard_id(stat_write->leaderboard_id);
        current_write->property_count = stat_write->property_count;
        assert_tag_debug_untracked_jul_11_2011(472, current_write->property_count <= NUMBEROF(current_write->properties));

        for (long property_index = 0; property_index < stat_write->property_count; ++property_index)
        {
            XUSER_PROPERTY * dest_property = &current_write->properties[property_index];
            s_online_stat_write_property const * source_property = &stat_write->properties[property_index];
            dest_property->dwPropertyId = online_constant_get_property_id(source_property->property_id);
            dest_property->value = *reinterpret_cast<XUSER_DATA const *>(&source_property->data);
        }
    }

    {
        unsigned __int64 xuid = 0;
        g_online_statistics_globals.global_write_task->initialize(session_handle, xuid, write_count, leaderboard_writes);
    }
    success = overlapped_task_start_internal(g_online_statistics_globals.global_write_task, __FILE__, 493);
    if (!success)
    {
        generate_event(
            _event_error,
            "networking:online:statistics: failed to initiate global stats write, write count %d",
            write_count);
    }

    return success;
}

e_online_stats_write_status online_global_stats_write_get_status(void)
{
    e_overlapped_task_state task_state = g_online_statistics_globals.global_write_task->get_task_state();
    e_online_stats_write_status status = _online_stats_write_none;
    switch (task_state)
    {
    case _overlapped_task_state_starting:
    case _overlapped_task_state_pending:
    case _overlapped_task_state_completing:
        status = _online_stats_write_in_progress;
        break;
    case _overlapped_task_state_succeeded:
        status = _online_stats_write_complete;
        break;
    case _overlapped_task_state_failed:
        status = _online_stats_write_failed;
        break;
    case _overlapped_task_state_none:
        status = _online_stats_write_none;
        break;
    default:
        generate_event(
            _event_error,
            "networking:online:statistics: unexpected task state %d for global stats write",
            task_state);
        status = _online_stats_write_none;
        break;
    }
    return status;
}

bool online_stats_write_initiate(
    long player_index,
    void * session_handle,
    unsigned __int64 xuid,
    long write_count,
    s_online_stat_write const * writes)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(544, online_stats_write_get_status(player_index) != _online_stats_write_in_progress);

    s_internal_leaderboard_write leaderboard_writes[k_online_stat_write_maximum_leaderboards];
    assert_tag_debug_untracked_jul_11_2011(550, write_count <= NUMBEROF(leaderboard_writes));
    memset(leaderboard_writes, 0, sizeof(leaderboard_writes));

    for (long write_index = 0; write_index < write_count; ++write_index)
    {
        s_internal_leaderboard_write * current_write = &leaderboard_writes[write_index];
        s_online_stat_write const * stat_write = &writes[write_index];
        current_write->view_id = online_constant_get_leaderboard_id(stat_write->leaderboard_id);
        current_write->property_count = stat_write->property_count;
        assert_tag_debug_untracked_jul_11_2011(562, current_write->property_count <= NUMBEROF(current_write->properties));

        for (long property_index = 0; property_index < stat_write->property_count; ++property_index)
        {
            XUSER_PROPERTY * dest_property = &current_write->properties[property_index];
            s_online_stat_write_property const * source_property = &stat_write->properties[property_index];
            dest_property->dwPropertyId = online_constant_get_property_id(source_property->property_id);
            dest_property->value = *reinterpret_cast<XUSER_DATA const *>(&source_property->data);
        }
    }

    g_online_statistics_globals.write_tasks[player_index]->initialize(session_handle, xuid, write_count, leaderboard_writes);
    success = overlapped_task_start_internal(g_online_statistics_globals.write_tasks[player_index], __FILE__, 581);
    if (!success)
    {
        generate_event(
            _event_error,
            "networking:online:statistics: failed to initiate stats write for player %d, write count %d",
            player_index,
            write_count);
    }

    return success;
}

e_online_stats_write_status online_stats_write_get_status(long player_index)
{
    e_overlapped_task_state task_state = g_online_statistics_globals.write_tasks[player_index]->get_task_state();
    e_online_stats_write_status status = _online_stats_write_none;
    switch (task_state)
    {
    case _overlapped_task_state_starting:
    case _overlapped_task_state_pending:
    case _overlapped_task_state_completing:
        status = _online_stats_write_in_progress;
        break;
    case _overlapped_task_state_succeeded:
        status = _online_stats_write_complete;
        break;
    case _overlapped_task_state_failed:
        status = _online_stats_write_failed;
        break;
    case _overlapped_task_state_none:
        status = _online_stats_write_none;
        break;
    default:
        generate_event(
            _event_error,
            "networking:online:statistics: unexpected task state %d for stats write [player %d]",
            task_state,
            player_index);
        status = _online_stats_write_none;
        break;
    }
    return status;
}

void online_user_reset_stats_synchronous(e_online_leaderboard_id leaderboard_id, long controller_index)
{
    unsigned long view_id = online_constant_get_leaderboard_id(leaderboard_id);
    DWORD result = XUserResetStatsView(controller_index, view_id, NULL);
    if (result != ERROR_SUCCESS)
    {
        generate_event(
            _event_warning,
            "networking:online:statistics: failed to reset leaderboard %d/%d for controller %d",
            leaderboard_id,
            view_id,
            controller_index);
    }
    else
    {
        generate_event(
            _event_warning,
            "networking:online:statistics: reset leaderboard %d/%d for controller %d",
            leaderboard_id,
            view_id,
            controller_index);
    }
}

void online_reset_stats_synchronous(e_online_leaderboard_id leaderboard_id)
{
    unsigned long view_id = online_constant_get_leaderboard_id(leaderboard_id);
    DWORD result = XUserResetStatsViewAllUsers(view_id, NULL);
    if (result != ERROR_SUCCESS)
    {
        generate_event(
            _event_warning,
            "networking:online:statistics: failed to reset leaderboard %d/%d",
            leaderboard_id,
            view_id);
    }
    else
    {
        generate_event(
            _event_warning,
            "networking:online:statistics: reset leaderboard %d/%d",
            leaderboard_id,
            view_id);
    }
}

/* ---------- c_statistics_query_overlapped_task */

c_statistics_query_overlapped_task::c_statistics_query_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
}

char const * c_statistics_query_overlapped_task::get_context_string(void) const
{
    return "stats-query";
}

unsigned long c_statistics_query_overlapped_task::start(void * platform_handle)
{
    DWORD result = XUserReadStats(
        0,
        m_xuid_count,
        m_xuids,
        m_query_count,
        m_queries,
        &m_result_size,
        reinterpret_cast<XUSER_STATS_READ_RESULTS *>(m_result_buffer),
        static_cast<XOVERLAPPED *>(platform_handle));
    assert_tag_debug_untracked_jul_11_2011(65, m_result_size <= sizeof(m_result_buffer));
    return result;
}

void c_statistics_query_overlapped_task::initialize(
    long xuid_count,
    unsigned __int64 const * xuids,
    long query_count,
    XUSER_STATS_SPEC const * queries)
{
    assert_tag_debug_untracked_jul_11_2011(76, xuid_count > 0 && xuid_count <= NUMBEROF(m_xuids));
    assert_tag_debug_untracked_jul_11_2011(77, query_count > 0 && query_count <= NUMBEROF(m_queries));

    memset(m_xuids, 0, sizeof(m_xuids));
    memset(m_queries, 0, sizeof(m_queries));
    memset(m_result_buffer, 0, sizeof(m_result_buffer));

    m_xuid_count = xuid_count;
    memcpy(m_xuids, xuids, sizeof(XUID) * xuid_count);
    m_query_count = query_count;
    memcpy(m_queries, queries, sizeof(XUSER_STATS_SPEC) * query_count);
    m_result_size = sizeof(m_result_buffer);
}

/* ---------- c_statistics_write_overlapped_task */

c_statistics_write_overlapped_task::c_statistics_write_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
}

char const * c_statistics_write_overlapped_task::get_context_string(void) const
{
    return "stats-write";
}

unsigned long c_statistics_write_overlapped_task::start(void * platform_handle)
{
    unsigned long return_value;
    unsigned long checksum = crc_new();
    checksum = crc_checksum_buffer(checksum, &m_xuid, sizeof(m_xuid));
    checksum = crc_checksum_buffer(checksum, &m_leaderboard_write_count, sizeof(m_leaderboard_write_count));

    for (long view_index = 0; view_index < m_leaderboard_write_count; ++view_index)
    {
        XSESSION_VIEW_PROPERTIES const * view = &m_views[view_index];
        checksum = crc_checksum_buffer(checksum, &view->dwViewId, sizeof(view->dwViewId));
        checksum = crc_checksum_buffer(checksum, &view->dwNumProperties, sizeof(view->dwNumProperties));
        for (DWORD property_index = 0; property_index < view->dwNumProperties; ++property_index)
        {
            checksum = crc_checksum_buffer(checksum, &view->pProperties[property_index], sizeof(XUSER_PROPERTY));
        }
    }

    generate_event(
        _event_message,
        "networking:leaderboards: stat write xuid %I64d session 0x%08X count %d checksum 0x%08X",
        m_xuid,
        m_session_handle,
        m_leaderboard_write_count,
        checksum);

    return_value = E_FAIL;
    if (!online_is_connected_to_live())
    {
        generate_event(
            _event_warning,
            "networking:leaderboards: not connected to live, not writing stats");
    }
    else if (!managed_session_handle_valid(m_session_handle))
    {
        generate_event(
            _event_warning,
            "networking:leaderboards: session handle 0x%08X is invalid",
            m_session_handle);
    }
    else
    {
        return_value = XSessionWriteStats(
            m_session_handle,
            m_xuid,
            m_leaderboard_write_count,
            m_views,
            static_cast<XOVERLAPPED *>(platform_handle));
    }

    return return_value;
}

void c_statistics_write_overlapped_task::initialize(
    void * session_handle,
    unsigned __int64 xuid,
    long write_count,
    s_internal_leaderboard_write const * leaderboard_writes)
{
    assert_tag_debug_untracked_jul_11_2011(175, leaderboard_writes);
    assert_tag_debug_untracked_jul_11_2011(176, write_count <= NUMBEROF(m_leaderboard_writes));

    m_session_handle = session_handle;
    m_xuid = xuid;
    m_leaderboard_write_count = write_count;
    memcpy(m_leaderboard_writes, leaderboard_writes, sizeof(s_internal_leaderboard_write) * write_count);

    for (long view_index = 0; view_index < m_leaderboard_write_count; ++view_index)
    {
        XSESSION_VIEW_PROPERTIES * target_view = &m_views[view_index];
        s_internal_leaderboard_write const * source_write = &m_leaderboard_writes[view_index];
        target_view->dwViewId = source_write->view_id;
        target_view->dwNumProperties = source_write->property_count;
        target_view->pProperties = const_cast<XUSER_PROPERTY *>(source_write->properties);
    }
}
