/* ---------- headers */

#include <xtl.h>
#include <string.h>

#include "omaha\networking\online\online_friend_xenon.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\text\unicode.h"

#ifndef VALID_HANDLE
#define VALID_HANDLE(handle) ((handle) != NULL && (handle) != INVALID_HANDLE_VALUE)
#endif

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_friend_xenon.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- globals */

static s_online_friend_globals online_friend_globals;

/* ---------- public code */

c_online_friends_enumerate_task::c_online_friends_enumerate_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
    m_controller_index = k_no_controller;
    m_enumeration_handle = INVALID_HANDLE_VALUE;
    memset(m_overlapped_results_buffer, 0, sizeof(m_overlapped_results_buffer));
    m_friend_count = 0;
}

c_online_friends_enumerate_task::c_online_friends_enumerate_task(void) :
    c_overlapped_task(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 79)
{
}

c_online_friends_enumerate_task::~c_online_friends_enumerate_task(void)
{
    cleanup();
}

void c_online_friends_enumerate_task::initialize(e_controller_index controller_index)
{
    assert_tag_debug_untracked_jul_11_2011(95, !busy());
    m_controller_index = controller_index;
    m_enumeration_handle = INVALID_HANDLE_VALUE;
    memset(m_overlapped_results_buffer, 0, sizeof(m_overlapped_results_buffer));
    m_friend_count = 0;
}

char const * c_online_friends_enumerate_task::get_context_string(void) const
{
    return "XFriendsCreateEnumerator";
}

unsigned long c_online_friends_enumerate_task::start(void * overlapped)
{
    assert_tag_debug_untracked_jul_11_2011(114, m_enumeration_handle == INVALID_HANDLE_VALUE);

    unsigned long buffer_size = 0;
    unsigned long result = E_FAIL;

    if (controller_get(m_controller_index)->is_signed_in_to_live())
    {
        result = XFriendsCreateEnumerator(
            m_controller_index,
            0,
            k_maximum_online_friends,
            &buffer_size,
            &m_enumeration_handle);
    }

    if (buffer_size > sizeof(m_overlapped_results_buffer))
    {
        generate_event(
            _event_critical,
            "networking:online:friend: insufficient buffer size %d/%d in call to XFriendsCreateEnumerator",
            buffer_size,
            sizeof(m_overlapped_results_buffer));
        result = E_FAIL;
    }
    else if (result == ERROR_SUCCESS)
    {
        result = ERROR_CANCELLED;
        assert_tag_debug_untracked_jul_11_2011(143, VALID_HANDLE(m_enumeration_handle));
        result = XEnumerate(
            m_enumeration_handle,
            m_overlapped_results_buffer,
            sizeof(m_overlapped_results_buffer),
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

void c_online_friends_enumerate_task::success(unsigned long return_result)
{
    m_friend_count = return_result;
}

void c_online_friends_enumerate_task::cleanup(void)
{
    if (VALID_HANDLE(m_enumeration_handle))
    {
        CloseHandle(m_enumeration_handle);
        m_enumeration_handle = INVALID_HANDLE_VALUE;
    }
}

void c_online_friends_enumerate_task::complete(void)
{
    cleanup();
}

bool c_online_friends_enumerate_task::is_result_successful(
    unsigned long calling_result,
    unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    return (calling_result == ERROR_SUCCESS || calling_result == ERROR_IO_PENDING) &&
        ((overlapped_error == ERROR_SUCCESS && overlapped_extended_error == ERROR_SUCCESS) ||
         (overlapped_error == ERROR_FUNCTION_FAILED && overlapped_extended_error == static_cast<unsigned long>(0x80070012)));
}

void c_online_friends_enumerate_task::reset(void)
{
    c_overlapped_task::reset();
    cleanup();
    assert_tag_debug_untracked_jul_11_2011(215, m_enumeration_handle == INVALID_HANDLE_VALUE);
}

s_online_friend * c_online_friends_enumerate_task::get_friend_absolute_index(long absolute_index, s_online_friend * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(224, VALID_INDEX(absolute_index, m_friend_count));
    assert_tag_debug_untracked_jul_11_2011(225, your_friend!=NULL);
    memcpy(your_friend, &m_overlapped_results_buffer[absolute_index], sizeof(s_online_friend));
    return your_friend;
}

bool c_online_friends_enumerate_task::get_friend(s_online_friend * target_friend, unsigned __int64 friend_xuid)
{
    bool found = false;
    assert_tag_debug_untracked_jul_11_2011(238, target_friend!=NULL);
    assert_tag_debug_untracked_jul_11_2011(239, !busy());
    memset(target_friend, 0, sizeof(s_online_friend));
    assert_tag_debug_untracked_jul_11_2011(243, VALID_COUNT(m_friend_count, NUMBEROF(m_overlapped_results_buffer)));

    for (unsigned long i = 0; i < m_friend_count; ++i)
    {
        if (m_overlapped_results_buffer[i].xuid == friend_xuid)
        {
            memcpy(target_friend, &m_overlapped_results_buffer[i], sizeof(s_online_friend));
            found = true;
            break;
        }
    }
    return found;
}

void online_friend_update(void)
{
    s_online_friend_globals * data = &online_friend_globals;
    unsigned long result = 0;
    bool cancel = false;

    if (data->active)
    {
        if (data->friend_count == 0)
        {
            if (data->enumerator_handle == NULL)
            {
                data->current_controller_index = static_cast<e_controller_index>(data->current_controller_index + 1);
                if (data->current_controller_index == k_number_of_controllers)
                {
                    if (data->joinable_search)
                    {
                        data->current_controller_index = _controller_0;
                    }
                    else
                    {
                        data->friend_not_found = true;
                        data->active = false;
                        cancel = true;
                    }
                }

                if (!data->friend_not_found)
                {
                    unsigned long buffer_size;
                    result = XFriendsCreateEnumerator(
                        data->current_controller_index,
                        0,
                        k_find_a_friend_max_results,
                        &buffer_size,
                        &data->enumerator_handle);
                    if (result == ERROR_SUCCESS)
                    {
                        assert_tag_debug_untracked_jul_11_2011(299, buffer_size <= sizeof(data->friend_buffer));
                    }
                    else
                    {
                        assert_tag_debug_untracked_jul_11_2011(303, data->enumerator_handle == NULL);
                    }
                }
            }

            if (!cancel && data->enumerator_handle != NULL && !data->enumerating)
            {
                result = XEnumerate(
                    data->enumerator_handle,
                    data->friend_buffer,
                    sizeof(data->friend_buffer),
                    NULL,
                    &data->overlapped);
                if (result == ERROR_SUCCESS || result == ERROR_IO_PENDING)
                {
                    data->enumerating = true;
                }
                else
                {
                    cancel = true;
                }
            }

            if (!cancel && data->enumerator_handle != NULL && data->enumerating)
            {
                result = XGetOverlappedResult(&data->overlapped, &data->friend_count, false);
                if (result == ERROR_SUCCESS)
                {
                    if (data->friend_count == 0)
                    {
                        cancel = true;
                    }
                }
                else if (result != ERROR_IO_INCOMPLETE)
                {
                    cancel = true;
                }
            }
        }
    }
    else
    {
        cancel = true;
    }

    if (cancel)
    {
        online_cancel_find_a_friend(data->friend_not_found);
    }
}

unsigned __int64 online_friend_get_xuid(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(361, your_friend!=NULL);
    return your_friend->xuid;
}

char * online_friend_get_gamertag(s_online_friend const * your_friend, char * gamertag, long length)
{
    assert_tag_debug_untracked_jul_11_2011(371, your_friend!=NULL);
    csstrnzcpy(gamertag, your_friend->gamertag, length);
    return gamertag;
}

s_transport_secure_identifier * online_friend_get_sessionid(s_online_friend const * your_friend, s_transport_secure_identifier * session_id)
{
    assert_tag_debug_untracked_jul_11_2011(382, your_friend!=NULL);
    memcpy(session_id, your_friend->session_id, sizeof(your_friend->session_id));
    return session_id;
}

unsigned long online_friend_get_titleid(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(392, your_friend!=NULL);
    return your_friend->title_id;
}

wchar_t * online_friend_get_rich_presence_string(s_online_friend const * your_friend, wchar_t * string, long length)
{
    assert_tag_debug_untracked_jul_11_2011(402, your_friend!=NULL);
    ustrnzcpy(string, your_friend->rich_presence, length);
    return string;
}

bool online_friend_is_online(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(412, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_ONLINE) != 0;
}

bool online_friend_is_away(s_online_friend const * your_friend)
{
    bool is_away = false;
    assert_tag_debug_untracked_jul_11_2011(421, your_friend!=NULL);
    if (online_is_connected_to_live())
    {
        is_away = XOnlineIsUserAway(your_friend->friend_state);
    }
    else
    {
        generate_event(_event_warning, "networking:online:friend: online_friend_is_away cannot invoke XOnlineIsUserAway due to !online_is_connected_to_live.");
    }
    return is_away;
}

bool online_friend_is_busy(s_online_friend const * your_friend)
{
    bool is_busy = false;
    assert_tag_debug_untracked_jul_11_2011(439, your_friend!=NULL);
    if (online_is_connected_to_live())
    {
        is_busy = XOnlineIsUserBusy(your_friend->friend_state);
    }
    else
    {
        generate_event(_event_warning, "networking:online:friend: online_friend_is_away cannot invoke XOnlineIsUserBusy due to !online_is_connected_to_live.");
    }
    return is_busy;
}

bool online_friend_in_a_session(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(456, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_PLAYING) != 0;
}

bool online_friend_is_playing_our_game(s_online_friend const * your_friend)
{
    return online_friend_get_titleid(your_friend) == k_our_title_id;
}

bool online_friend_has_voice(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(470, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_VOICE) != 0;
}

bool online_friend_is_joinable(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(478, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_JOINABLE) != 0;
}

bool online_friend_is_joinable_friends_only(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(486, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_JOINABLE_FRIENDS_ONLY) != 0;
}

bool online_friend_invite_sent(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(495, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_SENTINVITE) != 0;
}

bool online_friend_invite_received(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(503, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_RECEIVEDINVITE) != 0;
}

bool online_friend_invite_accepted(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(511, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_INVITEACCEPTED) != 0;
}

bool online_friend_invite_rejected(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(519, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_INVITEREJECTED) != 0;
}

bool online_friend_request_sent(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(527, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_SENTREQUEST) != 0;
}

bool online_friend_request_received(s_online_friend const * your_friend)
{
    assert_tag_debug_untracked_jul_11_2011(535, your_friend!=NULL);
    return (your_friend->friend_state & XONLINE_FRIENDSTATE_FLAG_RECEIVEDREQUEST) != 0;
}

bool online_friend_is_actual_friend(s_online_friend const * your_friend)
{
    bool is_actual_friend = false;
    if (online_friend_request_sent(your_friend))
    {
    }
    else if (online_friend_request_received(your_friend))
    {
    }
    else
    {
        is_actual_friend = true;
    }
    return is_actual_friend;
}

e_find_a_friend online_find_friend(
    char const * friend_name,
    unsigned __int64 * out_friend_xuid,
    s_transport_secure_identifier * out_session_id)
{
    e_find_a_friend result = _find_a_friend_in_progress;
    s_online_friend_globals * data = &online_friend_globals;

    if (data->friend_not_found)
    {
        result = _find_a_friend_not_found;
        data->friend_not_found = false;
    }
    else
    {
        data->active = true;
        data->joinable_search = false;
        if (data->friend_count != 0)
        {
            for (unsigned long i = 0; i < data->friend_count; ++i)
            {
                if (csstricmp(friend_name, data->friend_buffer[i].gamertag) == 0)
                {
                    if ((data->friend_buffer[i].friend_state & (XONLINE_FRIENDSTATE_FLAG_JOINABLE | XONLINE_FRIENDSTATE_FLAG_JOINABLE_FRIENDS_ONLY)) != 0)
                    {
                        data->active = false;
                        result = _find_a_friend_found;
                        if (out_friend_xuid != NULL)
                        {
                            *out_friend_xuid = data->friend_buffer[i].xuid;
                        }
                        if (out_session_id != NULL)
                        {
                            memcpy(out_session_id, data->friend_buffer[i].session_id, sizeof(data->friend_buffer[i].session_id));
                        }
                    }
                    online_cancel_find_a_friend(true);
                    break;
                }
            }
            data->friend_count = 0;
            data->enumerating = false;
        }
    }
    return result;
}

e_find_a_friend online_find_next_joinable_friend(
    unsigned __int64 * out_friend_xuid,
    s_transport_secure_identifier * out_session_id)
{
    e_find_a_friend result = _find_a_friend_in_progress;
    s_online_friend_globals * data = &online_friend_globals;

    data->active = true;
    data->joinable_search = true;
    if (data->friend_count != 0)
    {
        unsigned long i = data->next_friend_index;
        while (true)
        {
            if (i == data->friend_count)
            {
                i = 0;
                data->friend_count = 0;
                data->enumerating = false;
                break;
            }
            else if ((data->friend_buffer[i].friend_state & XONLINE_FRIENDSTATE_FLAG_JOINABLE) != 0)
            {
                result = _find_a_friend_found;
                if (out_friend_xuid != NULL)
                {
                    *out_friend_xuid = data->friend_buffer[i].xuid;
                }
                if (out_session_id != NULL)
                {
                    memcpy(out_session_id, data->friend_buffer[i].session_id, sizeof(data->friend_buffer[i].session_id));
                }
                ++i;
                break;
            }
            ++i;
        }
        data->next_friend_index = i;
    }
    return result;
}

void online_cancel_find_a_friend(bool wait_for_completion)
{
    s_online_friend_globals * data = &online_friend_globals;
    if (data->enumerator_handle != NULL)
    {
        CloseHandle(data->enumerator_handle);
        data->enumerator_handle = NULL;
    }
    data->friend_count = 0;
    if (wait_for_completion)
    {
        data->current_controller_index = k_no_controller;
    }
    data->active = false;
    data->enumerating = false;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
