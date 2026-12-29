/* ---------- headers */

#include "omaha\networking\online\online_avatar_xenon.h"

#include <xtl.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_avatar_xenon.cpp"

/* ---------- constants */

static unsigned long const k_online_avatar_award_ids[k_online_avatar_award_count] =
{
    1,
    2,
    3,
    4,
    5,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_online_avatar_globals online_avatar_globals;

/* ---------- public code */

void online_avatar_initialize(void)
{
#line 85 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_avatar_xenon.cpp"
    online_avatar_globals.avatar_award_task = new(__FILE__, 85, _overlapped_allocation_marker) c_avatar_award_overlapped_task(__FILE__, 85);
    assert_tag_debug_untracked_jul_11_2011(86, online_avatar_globals.avatar_award_task);
}

c_avatar_award_overlapped_task::c_avatar_award_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
}

char const * c_avatar_award_overlapped_task::get_context_string(void) const
{
    return "XUserAwardAvatarAssets";
}

unsigned long c_avatar_award_overlapped_task::start(void * platform_handle)
{
    unsigned long result = XUserAwardAvatarAssets(
        m_award_count,
        reinterpret_cast<XUSER_AVATARASSET const *>(m_awards.get_elements()),
        static_cast<PXOVERLAPPED>(platform_handle));
    return result;
}

void online_avatar_dispose(void)
{
    overlapped_task_block_until_finished(online_avatar_globals.avatar_award_task);
    online_avatar_globals.avatar_award_task->reset();
    overlapped_track_delete(online_avatar_globals.avatar_award_task);
}

void online_avatar_update(void)
{
    e_overlapped_task_state state = online_avatar_globals.avatar_award_task->get_task_state();
    if (state != _overlapped_task_state_none && !online_avatar_globals.avatar_award_task->busy())
    {
        if (state != _overlapped_task_state_succeeded)
        {
            generate_event(_event_warning, "networking:online:avatar: avatar award failed");
        }
        else
        {
            generate_event(_event_message, "networking:online:avatar: avatar award completed successfully");
        }
        online_avatar_globals.avatar_award_task->reset();
    }
}

bool online_avatar_award_grant_in_progress(void)
{
    e_overlapped_task_state state = online_avatar_globals.avatar_award_task->get_task_state();
    return state != _overlapped_task_state_none;
}

bool online_avatar_award_grant(s_online_avatar_award_list const * award_list)
{
    bool result = false;

    if (online_avatar_globals.avatar_award_task->get_task_state() != _overlapped_task_state_none)
    {
        overlapped_task_block_until_finished(online_avatar_globals.avatar_award_task);
        online_avatar_globals.avatar_award_task->reset();
    }

    if (online_avatar_globals.avatar_award_task->get_task_state() != _overlapped_task_state_none)
    {
        generate_event(_event_warning, "networking:online:avatar: can't initiate grant, task state not ready");
    }
    else
    {
        s_static_array<s_avatar_award, k_online_avatar_max_awards_per_grant> awards;
        for (long index = 0; index < award_list->count; index++)
        {
            s_avatar_award & award = awards[index];
            award.user_index = award_list->awards[index].controller_index;
            award.award_id = online_avatar_get_award_id(award_list->awards[index].award);
        }

        online_avatar_globals.avatar_award_task->initialize(award_list->count, awards.get_elements());

#line 174 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_avatar_xenon.cpp"
        if (overlapped_task_start(online_avatar_globals.avatar_award_task))
        {
            generate_event(_event_warning, "networking:online:avatar: initiated award for [%d] awards", award_list->count);
            result = true;
        }
        else
        {
            generate_event(_event_warning, "networking:online:avatar: failed to initiate task");
        }
    }

    return result;
}

void c_avatar_award_overlapped_task::initialize(long count, s_avatar_award const * awards)
{
    m_award_count = count;
    memcpy(m_awards.get_elements(), awards, count * sizeof(s_avatar_award));
}

unsigned long online_avatar_get_award_id(e_online_avatar_award award)
{
    return k_online_avatar_award_ids[award];
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
