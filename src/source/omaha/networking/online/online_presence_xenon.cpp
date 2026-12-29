/* ---------- headers */

#include "omaha\networking\online\online_presence_xenon.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>
#include <xtl.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"

/* ---------- constants */

#ifndef VALID_HANDLE
#define VALID_HANDLE(handle) ((handle) != NULL && (handle) != INVALID_HANDLE_VALUE)
#endif

enum
{
    k_max_simultaneous_presence_subscriptions = 400,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_online_presence_enumerate_task::c_online_presence_enumerate_task(char const * file, long line) :
    c_overlapped_task(file, line),
    m_controller_index(k_no_controller),
    m_enumeration_handle(INVALID_HANDLE_VALUE),
    m_target_player_count(0)
{
    memset(m_player_presence, 0, sizeof(m_player_presence));
    m_player_count = 0;
}

c_online_presence_enumerate_task::c_online_presence_enumerate_task(void) :
    c_overlapped_task(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 41)
{
}

c_online_presence_enumerate_task::~c_online_presence_enumerate_task(void)
{
    cleanup();
}

void c_online_presence_enumerate_task::initialize(
    e_controller_index controller_index,
    long target_player_count,
    unsigned __int64 const * target_players)
{
#line 59 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(59, !busy());
#line 60 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(60, VALID_COUNT(target_player_count, NUMBEROF(m_target_players)));
#line 61 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(61, target_player_count > 0);

    m_controller_index = controller_index;
    m_enumeration_handle = INVALID_HANDLE_VALUE;
    memset(m_player_presence, 0, sizeof(m_player_presence));
    m_player_count = 0;
    m_target_player_count = target_player_count;
    memcpy(m_target_players, target_players, sizeof(unsigned __int64) * target_player_count);
}

char const * c_online_presence_enumerate_task::get_context_string(void) const
{
    return "XPresenceCreateEnumerator";
}

unsigned long c_online_presence_enumerate_task::start(void * overlapped)
{
#line 84 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(84, m_enumeration_handle == INVALID_HANDLE_VALUE);

    unsigned long buffer_size = 0;
    unsigned long result = E_FAIL;

    if (controller_get(m_controller_index)->is_signed_in_to_live())
    {
        result = XPresenceCreateEnumerator(
            m_controller_index,
            m_target_player_count,
            m_target_players,
            0,
            m_target_player_count,
            &buffer_size,
            &m_enumeration_handle);
    }

    if (buffer_size > sizeof(m_player_presence))
    {
        generate_event(
            _event_critical,
            "networking:online:presence: insufficient buffer size %d/%d in call to XPresenceCreateEnumerator",
            buffer_size,
            sizeof(m_player_presence));
    }
    else if (result == ERROR_SUCCESS)
    {
        result = ERROR_CANCELLED;
#line 113 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
        assert_tag_debug_untracked_jul_11_2011(113, VALID_HANDLE(m_enumeration_handle));
        result = XEnumerate(
            m_enumeration_handle,
            m_player_presence,
            sizeof(m_player_presence),
            NULL,
            static_cast<PXOVERLAPPED>(overlapped));
    }

    if (result != ERROR_IO_PENDING)
    {
        if (!VALID_HANDLE(m_enumeration_handle) && m_enumeration_handle != INVALID_HANDLE_VALUE)
        {
            m_enumeration_handle = INVALID_HANDLE_VALUE;
        }
        cleanup();
    }

    return result;
}

void c_online_presence_enumerate_task::success(unsigned long return_result)
{
    m_player_count = return_result;
}

void c_online_presence_enumerate_task::cleanup(void)
{
    if (VALID_HANDLE(m_enumeration_handle))
    {
        CloseHandle(m_enumeration_handle);
        m_enumeration_handle = INVALID_HANDLE_VALUE;
    }
}

void c_online_presence_enumerate_task::complete(void)
{
    cleanup();
}

bool c_online_presence_enumerate_task::is_result_successful(
    unsigned long calling_result,
    unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    return (calling_result == ERROR_SUCCESS || calling_result == ERROR_IO_PENDING) &&
        ((overlapped_error == ERROR_SUCCESS && overlapped_extended_error == ERROR_SUCCESS) ||
         (overlapped_error == ERROR_FUNCTION_FAILED && overlapped_extended_error == __HRESULT_FROM_WIN32(ERROR_NO_MORE_FILES)));
}

void c_online_presence_enumerate_task::reset(void)
{
    c_overlapped_task::reset();
    cleanup();
#line 185 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(185, m_enumeration_handle == INVALID_HANDLE_VALUE);
}

s_online_presence * c_online_presence_enumerate_task::get_player_presence(
    long player_absolute_index,
    s_online_presence * online_presence)
{
#line 194 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    vassert_tag_debug_untracked_jul_11_2011(
        194,
        VALID_INDEX(player_absolute_index, static_cast<long>(m_player_count)),
        "VALID_INDEX(player_absolute_index, m_player_count)");
    *online_presence = m_player_presence[player_absolute_index];
    return online_presence;
}

bool online_presence_initialize(long max_simultaneous_subscription)
{
    bool success = false;
    unsigned long result = E_FAIL;
#line 207 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(207, max_simultaneous_subscription > 0);
#line 208 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(208, max_simultaneous_subscription <= k_max_simultaneous_presence_subscriptions);

    generate_event(
        _event_message,
        "networking:online:presence: initializing presence for %d players",
        max_simultaneous_subscription);

    result = XPresenceInitialize(max_simultaneous_subscription);
    if (result != ERROR_SUCCESS)
    {
        generate_event(
            _event_warning,
            "networking:online:presence: XPresenceInitialize failed error %d",
            result);
    }
    else
    {
        success = true;
    }

    return success;
}

bool online_presence_subscribe(
    e_controller_index controller_index,
    long player_count,
    unsigned __int64 const * players)
{
    bool success = false;
    unsigned long result = E_FAIL;
    result = XPresenceSubscribe(controller_index, player_count, players);
    if (result != ERROR_SUCCESS)
    {
        generate_event(
            _event_warning,
            "networking:online:presence: XPresenceSubscribe failed error %d",
            result);
    }
    else
    {
        success = true;
    }

    return success;
}

bool online_presence_unsubscribe(
    e_controller_index controller_index,
    long player_count,
    unsigned __int64 const * players)
{
    bool success = false;
    unsigned long result = E_FAIL;
    result = XPresenceUnsubscribe(controller_index, player_count, players);
    if (result != ERROR_SUCCESS)
    {
        generate_event(
            _event_warning,
            "networking:online:presence: XPresenceUnsubscribe failed error %d",
            result);
    }
    else
    {
        success = true;
    }

    return success;
}

bool online_presence_is_online(s_online_presence const * online_presence)
{
#line 284 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(284, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_ONLINE) != 0;
}

bool online_presence_is_playing(s_online_presence const * online_presence)
{
#line 292 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(292, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_PLAYING) != 0;
}

bool online_presence_has_voice(s_online_presence const * online_presence)
{
#line 300 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(300, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_VOICE) != 0;
}

bool online_presence_is_joinable(s_online_presence const * online_presence)
{
#line 308 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(308, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_JOINABLE) != 0;
}

bool online_presence_is_joinable_friends_only(s_online_presence const * online_presence)
{
#line 316 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(316, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_JOINABLE_FRIENDS_ONLY) != 0;
}

bool online_presence_has_sent_invite(s_online_presence const * online_presence)
{
#line 325 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(325, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_SENTINVITE) != 0;
}

bool online_presence_has_received_invite(s_online_presence const * online_presence)
{
#line 333 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(333, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_RECEIVEDINVITE) != 0;
}

bool online_presence_has_accepted_invite(s_online_presence const * online_presence)
{
#line 341 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(341, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_INVITEACCEPTED) != 0;
}

bool online_presence_has_rejected_invite(s_online_presence const * online_presence)
{
#line 349 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(349, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_INVITEREJECTED) != 0;
}

bool online_presence_has_sent_friend_request(s_online_presence const * online_presence)
{
#line 357 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(357, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_SENTREQUEST) != 0;
}

bool online_presence_has_received_friend_request(s_online_presence const * online_presence)
{
#line 365 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(365, online_presence);
    return (online_presence->state_flags & XONLINE_FRIENDSTATE_FLAG_RECEIVEDREQUEST) != 0;
}

bool online_presence_is_online_away(s_online_presence const * online_presence)
{
#line 373 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(373, online_presence);
    return XOnlineIsUserAway(online_presence->state_flags);
}

bool online_presence_is_online_busy(s_online_presence const * online_presence)
{
#line 381 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_presence_xenon.cpp"
    assert_tag_debug_untracked_jul_11_2011(381, online_presence);
    return XOnlineIsUserBusy(online_presence->state_flags);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
