#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\async\\async_thread.cpp"

/* ---------- headers */

#include "foundation\threadlib\async\async_thread.h"

#include "baselib\system_time_xenon.h"
#include "baselib\thread_execution_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "foundation\baselib\multithreading\synchronization\semaphore_windows.h"
#include "foundation\baselib\multithreading\synchronization\virtual_guard_block.h"
#include "foundation\threadlib\async\async.h"
#include "foundation\threadlib\async\async_profile.h"
#include "foundation\threadlib\async\async_setup.h"
#include "foundation\threadlib\multithreading\profiler\mt_profiler_context.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

unsigned short & get_profile_index(unsigned long category);

/* ---------- globals */

/* ---------- public code */

unsigned short & get_profile_index(unsigned long category)
{
    static unsigned short none_index = profiler_get_index("0", "none", _mt_color_12);
    static unsigned short background_copy_index = profiler_get_index("0", "bckgrnd_copy", _mt_color_12);
    static unsigned short cache_misc_index = profiler_get_index("0", "cache_misc", _mt_color_12);
    static unsigned short text_index = profiler_get_index("0", "text", _mt_color_12);
    static unsigned short saved_games_index = profiler_get_index("0", "saved_games", _mt_color_12);
    static unsigned short online_files_index = profiler_get_index("0", "online_files", _mt_color_12);
    static unsigned short datamine_index = profiler_get_index("0", "datamine", _mt_color_12);
    static unsigned short pref_index = profiler_get_index("0", "pref", _mt_color_12);
    static unsigned short sound_index = profiler_get_index("0", "sound", _mt_color_12);
    static unsigned short levels_dvd_index = profiler_get_index("0", "levels_dvd", _mt_color_12);
    static unsigned short content_index = profiler_get_index("0", "content", _mt_color_12);
    static unsigned short command_buffer_index = profiler_get_index("0", "cmd bf", _mt_color_12);
    static unsigned short state_machine_index = profiler_get_index("0", "stmch", _mt_color_12);
    static unsigned short film_index = profiler_get_index("0", "film", _mt_color_12);
    static unsigned short debug_index = profiler_get_index("0", "debug", _mt_color_12);
    static unsigned short decompression_index = profiler_get_index("0", "decomp", _mt_color_12);

    unsigned short * profile_indices[16] =
    {
        &none_index,
        &background_copy_index,
        &cache_misc_index,
        &text_index,
        &saved_games_index,
        &online_files_index,
        &datamine_index,
        &pref_index,
        &sound_index,
        &levels_dvd_index,
        &content_index,
        &command_buffer_index,
        &state_machine_index,
        &text_index,
        &saved_games_index,
        &decompression_index,
    };

    if (category < 16)
    {
        return *profile_indices[category];
    }
    return *profile_indices[0];
}

bool async_thread_tick(void * context)
{
    bool running = true;
    t_thread_safe_list<s_async_task_element>::s_list_element * work_element = NULL;
    long thread_index = address_from_pointer(context);
    s_async_thread_context * thread_context = async_setup_get_context_for_thread(thread_index);
    long work_delay;

    semaphore_take_internal(thread_context->semaphore);
    work_element = thread_context->work_list.get_and_remove_head_element();
    if (work_element != NULL)
    {
        {
            unsigned long begin_time = system_milliseconds();
            c_async_profile_block profile_block(async_profile_get_block_name(_async_profile_block_thread_tick));
            c_mtp_profiler_context mt_profiler(get_profile_index(work_element->category));
            work_delay = async_setup_get_thread_work_delay(thread_index);
            long priority = work_element->priority;
            e_async_completion completion_status;
            {
                c_virtual_guard_block_scope guard(thread_context->yield_guard);
                completion_status = work_element->work_callback(work_element->task_data);
                assert_tag_debug_untracked_jul_11_2011(109, VALID_INDEX(completion_status, k_async_completion_count));
            }

            // async.h currently names status 0 "done" and status 1 "retry"; status 0 is the one that requeues the task.
            if (completion_status != _async_completion_done)
            {
                vassert_tag_debug_untracked_jul_11_2011(
                    116,
                    completion_status == _async_completion_retry || completion_status == _async_completion_exit_thread,
                    "completion_status==_async_completion_done || completion_status==_async_completion_thread_exit");
                if (work_element->completion_flag != NULL)
                {
                    work_element->completion_flag->set(1);
                }
                thread_context->statistics.tasks_completed++;
                thread_context->statistics.tasks_by_category[work_element->category]++;
                thread_context->statistics.tasks_by_priority[priority]++;
                work_element->task_id = k_invalid_async_task_id;
                thread_context->free_list.add_element_to_front(work_element);
                running = completion_status != _async_completion_exit_thread;
            }
            else
            {
                async_add_task_to_work_list_ordered(thread_context, work_element);
            }

            unsigned long elapsed_time = system_milliseconds() - begin_time;
            async_profile_record_task_timings(thread_context, priority, elapsed_time);
        }
        thread_sleep(work_delay);
    }
    return running;
}

c_virtual_guard_block_scope::c_virtual_guard_block_scope(s_virtual_guard_block guard)
{
    m_guard = guard;
    virtual_guard_block_enter(m_guard);
}

c_virtual_guard_block_scope::~c_virtual_guard_block_scope(void)
{
    virtual_guard_block_leave(m_guard);
}

/* ---------- private code */
