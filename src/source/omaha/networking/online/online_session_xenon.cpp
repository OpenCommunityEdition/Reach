#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_session_xenon.cpp"

/* ---------- headers */

#include "omaha\networking\online\online_session_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\multithreading\threads\thread_manipulation_windows.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_error.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void calculate_slot_counts_for_session(s_online_session const * session, long wanted_private_slot_count, long wanted_public_slot_count, long * private_slot_count, long * public_slot_count)
{
    long filled_private_slot_count = 0;
    long filled_public_slot_count = 0;
    assert_tag_debug_untracked_jul_11_2011(34, private_slot_count);
    assert_tag_debug_untracked_jul_11_2011(35, public_slot_count);
    for (long player_index = 0; player_index < NUMBEROF(session->players); player_index++)
    {
        if (session->players[player_index].flags.test(_online_session_player_valid_bit))
        {
            if (session->players[player_index].flags.test(_online_session_player_occupies_private_slot_bit))
            {
                filled_private_slot_count++;
            }
            else
            {
                filled_public_slot_count++;
            }
        }
    }
    long unused_private_slot_count = MAX(wanted_private_slot_count - filled_private_slot_count, 0);
    long unused_public_slot_count = MAX(wanted_public_slot_count - filled_public_slot_count, 0);
    long new_private_slot_count = MAX(unused_private_slot_count - filled_public_slot_count, 0) + filled_private_slot_count;
    long new_public_slot_count = MAX(unused_public_slot_count - filled_private_slot_count, 0) + filled_public_slot_count;
    assert_tag_debug_untracked_jul_11_2011(62, new_private_slot_count + new_public_slot_count <= k_online_session_max_player_count);
    for (long player_index = 0; player_index < NUMBEROF(session->players); player_index++)
    {
        if (session->players[player_index].flags.test(_online_session_player_valid_bit)
            && !session->players[player_index].flags.test(_online_session_player_is_online_enabled_bit))
        {
            if (session->players[player_index].flags.test(_online_session_player_occupies_private_slot_bit))
            {
                new_private_slot_count--;
            }
            else
            {
                new_public_slot_count--;
            }
        }
    }
    *private_slot_count = new_private_slot_count;
    *public_slot_count = new_public_slot_count;
}

unsigned long calculate_slot_counts(s_online_session const * desired_session, s_online_session * actual_session, long * private_slot_count, long * public_slot_count)
{
    long xsession_private_slot_count = 0;
    long xsession_public_slot_count = 0;
    unsigned long xsession_flags = 0;
    long desired_private_slot_count;
    long desired_public_slot_count;
    long actual_private_slot_count;
    long actual_public_slot_count;
    calculate_slot_counts_for_session(desired_session, desired_session->private_slot_count, desired_session->public_slot_count, &desired_private_slot_count, &desired_public_slot_count);
    calculate_slot_counts_for_session(actual_session, desired_session->private_slot_count, desired_session->public_slot_count, &actual_private_slot_count, &actual_public_slot_count);
    {
        s_xsession_full_details full;
        unsigned long size = sizeof(full);
        unsigned long result = ERROR_INVALID_FUNCTION;
        if (VALID_HANDLE(actual_session->handle))
        {
            result = XSessionGetDetails(actual_session->handle, &size, &full.details, NULL);
        }
        if (result != ERROR_SUCCESS)
        {
            generate_event(_event_warning, "networking:managed_session: unable to get XSession state, result=%d", result);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(131, full.details.dwActualMemberCount == full.details.dwReturnedMemberCount);
            for (unsigned long member_index = 0; member_index < full.details.dwReturnedMemberCount; member_index++)
            {
                if ((full.details.pSessionMembers[member_index].dwFlags & XSESSION_MEMBER_FLAGS_PRIVATE_SLOT) != 0)
                {
                    xsession_private_slot_count++;
                }
                else
                {
                    xsession_public_slot_count++;
                }
            }
            xsession_flags = full.details.dwFlags;
        }
    }
    long new_private_slots = MAX(0, desired_private_slot_count - actual_private_slot_count);
    long new_public_slots = MAX(0, desired_public_slot_count - actual_public_slot_count);
    long private_slots_needed = MAX(desired_private_slot_count, actual_private_slot_count);
    private_slots_needed = MAX(private_slots_needed, xsession_private_slot_count);
    private_slots_needed += new_private_slots;
    long public_slots_needed = MAX(desired_public_slot_count, actual_public_slot_count);
    public_slots_needed = MAX(public_slots_needed, xsession_public_slot_count);
    public_slots_needed += new_public_slots;
    if (desired_session->flags.test(_online_session_join_via_presence_friends_only_bit))
    {
        xsession_flags |= XSESSION_CREATE_JOIN_VIA_PRESENCE_FRIENDS_ONLY;
    }
    else
    {
        xsession_flags &= ~XSESSION_CREATE_JOIN_VIA_PRESENCE_FRIENDS_ONLY;
    }
    if (!get_network_configuration().sub_1AF4.m_u8_1B00 && desired_session->private_slot_count == 0 && desired_session->public_slot_count == 0)
    {
        generate_event(_event_message, "networking:managed_session: considering slot count hack for xsession");
        if (desired_private_slot_count < xsession_private_slot_count || desired_public_slot_count < xsession_public_slot_count)
        {
            generate_event(_event_message, "networking:managed_session: aborted slot count hack for xsession [%d/%d %d/%d]", desired_private_slot_count, xsession_private_slot_count, desired_public_slot_count, xsession_public_slot_count);
        }
        else
        {
            generate_event(_event_message, "networking:managed_session: executing slot count hack for xsession [%d/%d %d/%d]", desired_private_slot_count, xsession_private_slot_count, desired_public_slot_count, xsession_public_slot_count);
            private_slots_needed = desired_private_slot_count;
            public_slots_needed = desired_public_slot_count;
        }
    }
    *private_slot_count = private_slots_needed;
    *public_slot_count = public_slots_needed;
    return xsession_flags;
}

unsigned long c_managed_session_overlapped_task::start(void * platform_handle)
{
    unsigned long xsession_flags;
    unsigned long result;
    switch (m_overlapped_task)
    {
    case _process_create:
        assert_tag_debug_untracked_jul_11_2011(233, m_session);
        xsession_flags = build_xsession_flags_from_online_session_flags(m_session->flags & m_mask);
        result = controller_get(m_session->controller_index)->is_signed_in_to_live()
            ? XSessionCreate(
                xsession_flags,
                m_session->controller_index,
                m_session->public_slot_count,
                m_session->private_slot_count,
                &m_session->nonce,
                reinterpret_cast<XSESSION_INFO *>(&m_session->session_description),
                static_cast<XOVERLAPPED *>(platform_handle),
                &m_session->handle)
            : E_FAIL;
        generate_event(_event_message, "networking:managed_session: created XSession handle %08X", m_session->handle);
        break;
    case _process_delete:
    {
        assert_tag_debug_untracked_jul_11_2011(257, m_session);
        assert_tag_debug_untracked_jul_11_2011(258, VALID_HANDLE(m_session->handle));
        bool can_delete = false;
        s_xsession_full_details full;
        unsigned long size = sizeof(full);
        unsigned long details_result = E_FAIL;
        details_result = XSessionGetDetails(m_session->handle, &size, &full.details, NULL);
        if (details_result == ERROR_SUCCESS)
        {
            can_delete = true;
        }
        if (can_delete)
        {
            result = XSessionDelete(m_session->handle, static_cast<XOVERLAPPED *>(platform_handle));
        }
        else
        {
            generate_event(_event_warning, "networking:managed_session: attempting to delete XSession handle %08X, but GetDetails() failed, so we are assuming the session is toast!", m_session->handle);
            result = E_FAIL;
        }
        break;
    }
    case _process_session_host_migrate:
        assert_tag_debug_untracked_jul_11_2011(304, m_session);
        result = XSessionMigrateHost(
            m_session->handle,
            m_is_host ? m_session->controller_index : XUSER_INDEX_NONE,
            reinterpret_cast<XSESSION_INFO *>(m_host_migration_description),
            static_cast<XOVERLAPPED *>(platform_handle));
        break;
    case _process_modify:
    {
        assert_tag_debug_untracked_jul_11_2011(318, VALID_HANDLE(m_session->handle));
        long private_slot_count;
        long public_slot_count;
        xsession_flags = calculate_slot_counts(m_desired_session, m_actual_session, &private_slot_count, &public_slot_count);
        generate_event(_event_message, "networking:managed_session:process_modify: flags=%X, private=%d, public=%d", xsession_flags, private_slot_count, public_slot_count);
        result = XSessionModify(m_session->handle, xsession_flags, public_slot_count, private_slot_count, static_cast<XOVERLAPPED *>(platform_handle));
        break;
    }
    case _process_add_players:
        assert_tag_debug_untracked_jul_11_2011(334, VALID_HANDLE(m_session->handle));
        assert_tag_debug_untracked_jul_11_2011(335, m_player_xuids);
        assert_tag_debug_untracked_jul_11_2011(336, m_player_count > 0);
        assert_tag_debug_untracked_jul_11_2011(337, m_private_slots);
        result = XSessionJoinRemote(m_session->handle, m_player_count, m_player_xuids, m_private_slots, static_cast<XOVERLAPPED *>(platform_handle));
        break;
    case _process_remove_players:
        assert_tag_debug_untracked_jul_11_2011(349, m_player_xuids);
        assert_tag_debug_untracked_jul_11_2011(350, m_player_count > 0);
        assert_tag_debug_untracked_jul_11_2011(351, m_session);
        assert_tag_debug_untracked_jul_11_2011(352, VALID_HANDLE(m_session->handle));
        result = XSessionLeaveRemote(m_session->handle, m_player_count, m_player_xuids, static_cast<XOVERLAPPED *>(platform_handle));
        break;
    case _process_start:
        assert_tag_debug_untracked_jul_11_2011(362, m_session);
        assert_tag_debug_untracked_jul_11_2011(363, VALID_HANDLE(m_session->handle));
        result = XSessionStart(m_session->handle, 0, static_cast<XOVERLAPPED *>(platform_handle));
        break;
    case _process_end:
        assert_tag_debug_untracked_jul_11_2011(371, m_session);
        assert_tag_debug_untracked_jul_11_2011(372, VALID_HANDLE(m_session->handle));
        result = XSessionEnd(m_session->handle, static_cast<XOVERLAPPED *>(platform_handle));
        break;
    }
    return result;
}

void c_managed_session_overlapped_task::process_create(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, c_online_session_flags mask)
{
    m_overlapped_task = _process_create;
    m_session = session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    m_mask = mask;
    if (!overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 399))
    {
        complete();
    }
}

void c_managed_session_overlapped_task::process_delete(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session)
{
    m_overlapped_task = _process_delete;
    m_session = session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    if (!overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 418))
    {
        complete();
    }
}

void c_managed_session_overlapped_task::process_session_host_migrate(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, bool is_host, s_transport_session_description * host_migration_description)
{
    m_overlapped_task = _process_session_host_migrate;
    m_session = session;
    m_is_host = is_host;
    m_host_migration_description = host_migration_description;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    if (!overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 441))
    {
        complete();
    }
}

void c_managed_session_overlapped_task::process_modify(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, s_online_session * desired_session, s_online_session * actual_session)
{
    m_overlapped_task = _process_modify;
    m_session = session;
    m_desired_session = desired_session;
    m_actual_session = actual_session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    if (!overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 464))
    {
        complete();
    }
}

void c_managed_session_overlapped_task::process_add_players(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, unsigned __int64 const * player_xuids, bool const * online_enabled, bool const * private_slots, long player_count)
{
    m_overlapped_task = _process_add_players;
    m_session = session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    filter_local_users(player_count, player_xuids, online_enabled, private_slots);
    if (m_player_count == 0)
    {
        m_result = true;
        complete();
    }
    else if (!overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 494))
    {
        complete();
    }
}

void c_managed_session_overlapped_task::process_remove_players(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, unsigned __int64 const * player_xuids, bool const * online_enabled, long player_count)
{
    m_overlapped_task = _process_remove_players;
    m_session = session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    filter_local_users(player_count, player_xuids, online_enabled, NULL);
    if (m_player_count == 0)
    {
        m_result = true;
        complete();
    }
    else if (!overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 523))
    {
        complete();
    }
}

bool c_managed_session_overlapped_task::process_modify_immediately(s_online_session * desired_session, s_online_session * actual_session)
{
    bool success = true;
    long private_slot_count;
    long public_slot_count;
    unsigned long xsession_flags = calculate_slot_counts(desired_session, actual_session, &private_slot_count, &public_slot_count);
    generate_event(_event_message, "networking:managed_session:process_modify_immediately: flags=%X, private=%d, public=%d", xsession_flags, private_slot_count, public_slot_count);
    unsigned long result = XSessionModify(desired_session->handle, xsession_flags, public_slot_count, private_slot_count, NULL);
    assert_tag_debug_untracked_jul_11_2011(552, result != E_PENDING);
    if (result != ERROR_SUCCESS)
    {
        generate_event(_event_warning, "networking:managed_session:process_modify_immediately: XSessionModify failed. error= %s, %s", online_error_get_string(result).get_string(), online_error_get_string(GetLastError()).get_string());
        success = false;
    }
    return success;
}

bool c_managed_session_overlapped_task::process_add_players_immediately(s_online_session * session, unsigned __int64 const * player_xuids, bool const * online_enabled, bool const * private_slots, long player_count)
{
    bool success = true;
    filter_local_users(player_count, player_xuids, online_enabled, private_slots);
    if (m_player_count != 0)
    {
        unsigned long result = XSessionJoinRemote(session->handle, m_player_count, m_player_xuids, m_private_slots, NULL);
        assert_tag_debug_untracked_jul_11_2011(586, result != E_PENDING);
        if (result != ERROR_SUCCESS)
        {
            generate_event(_event_warning, "networking:managed_session:process_add_players_immediately: XSessionJoinRemote failed. error= %s, %s", online_error_get_string(result).get_string(), online_error_get_string(GetLastError()).get_string());
            success = false;
        }
    }
    return success;
}

bool c_managed_session_overlapped_task::process_remove_players_immediately(s_online_session * session, unsigned __int64 const * player_xuids, bool const * online_enabled, long player_count)
{
    bool success = true;
    filter_local_users(player_count, player_xuids, online_enabled, NULL);
    if (m_player_count != 0)
    {
        unsigned long result = XSessionLeaveRemote(session->handle, m_player_count, m_player_xuids, NULL);
        assert_tag_debug_untracked_jul_11_2011(620, result != E_PENDING);
        if (result != ERROR_SUCCESS)
        {
            generate_event(_event_warning, "networking:managed_session:process_remove_players_immediately: failed. error= %s, %s", online_error_get_string(result).get_string(), online_error_get_string(GetLastError()).get_string());
            success = false;
        }
    }
    return success;
}

void c_managed_session_overlapped_task::process_game_start(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session)
{
    m_overlapped_task = _process_start;
    m_session = session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    if (!overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 648))
    {
        complete();
    }
}

void c_managed_session_overlapped_task::process_game_end(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session)
{
    m_overlapped_task = _process_end;
    m_session = session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    if (!overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 669))
    {
        complete();
    }
}

unsigned long build_xsession_flags_from_online_session_flags(c_online_session_flags flags)
{
    unsigned long xsession_flags = 0;
    if (flags.test(_online_session_create_as_host_bit))
    {
        xsession_flags |= XSESSION_CREATE_HOST;
    }
    if (flags.test(_online_session_uses_presence_bit))
    {
        xsession_flags |= XSESSION_CREATE_USES_PRESENCE;
    }
    if (flags.test(_online_session_uses_stats_bit))
    {
        xsession_flags |= XSESSION_CREATE_USES_STATS;
    }
    if (flags.test(_online_session_uses_matchmaking_bit))
    {
        xsession_flags |= XSESSION_CREATE_USES_MATCHMAKING;
    }
    if (flags.test(_online_session_uses_arbitration_bit))
    {
        xsession_flags |= XSESSION_CREATE_USES_ARBITRATION;
    }
    if (flags.test(_online_session_multiplayer_bit))
    {
        xsession_flags |= XSESSION_CREATE_USES_PEER_NETWORK;
    }
    if (flags.test(_online_session_invites_disabled_bit))
    {
        xsession_flags |= XSESSION_CREATE_INVITES_DISABLED;
    }
    if (flags.test(_online_session_join_via_presence_disabled_bit))
    {
        xsession_flags |= XSESSION_CREATE_JOIN_VIA_PRESENCE_DISABLED;
    }
    if (flags.test(_online_session_join_in_progress_disabled_bit))
    {
        xsession_flags |= XSESSION_CREATE_JOIN_IN_PROGRESS_DISABLED;
    }
    if (flags.test(_online_session_join_via_presence_friends_only_bit))
    {
        xsession_flags |= XSESSION_CREATE_JOIN_VIA_PRESENCE_FRIENDS_ONLY;
    }
    return xsession_flags;
}

/* ---------- private code */

void c_managed_session_overlapped_task::filter_local_users(long player_count, unsigned __int64 const * players, bool const * online_enabled, bool const * private_slots)
{
    long filtered_player_count = 0;
    assert_tag_debug_untracked_jul_11_2011(737, VALID_COUNT(player_count, NUMBEROF(m_player_xuids)));
    for (long player_index = 0; player_index < player_count; player_index++)
    {
        if (online_enabled[player_index])
        {
            m_player_xuids[filtered_player_count] = players[player_index];
            if (private_slots != NULL)
            {
                m_private_slots[filtered_player_count] = private_slots[player_index];
            }
            filtered_player_count++;
        }
    }
    m_player_count = filtered_player_count;
}
