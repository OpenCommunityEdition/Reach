#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\async\\async_profile.cpp"

/* ---------- headers */

#include "foundation\threadlib\async\async_profile.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "foundation\threadlib\async\async_setup.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

template<typename t_type>
t_type int_max(t_type const & a, t_type const & b);

/* ---------- globals */

static char const * g_async_profile_block_names[k_async_profile_block_count] =
{
    "async_thread_tick",
    "async_task_add_sized_task_data_unsafe",
};

/* ---------- public code */

void async_profile_get_statistics_for_thread(long thread_index, s_async_thread_statistics * statistics)
{
    s_async_thread_context * thread_context = NULL;
    assert_tag_debug_untracked_jul_11_2011(32, statistics);
    csmemset(statistics, 0, sizeof(*statistics));
    thread_context = async_setup_get_context_for_thread(thread_index);
    statistics->work_list_size = thread_context->work_list.size();
    statistics->tasks_completed = thread_context->statistics.tasks_completed;
    statistics->full_count = thread_context->statistics.full_count.peek();
    csmemcpy(&statistics->tasks_by_category, &thread_context->statistics.tasks_by_category, sizeof(statistics->tasks_by_category));
    csmemcpy(&statistics->tasks_by_priority, &thread_context->statistics.tasks_by_priority, sizeof(statistics->tasks_by_priority));
    csmemcpy(&statistics->priority_timings, &thread_context->statistics.priority_timings, sizeof(statistics->priority_timings));
}

long async_profile_get_total_tasks_added(void)
{
    return async_setup_get_total_tasks_added();
}

char const * async_profile_get_block_name(e_async_profile_blocks block_index)
{
    assert_tag_debug_untracked_jul_11_2011(65, VALID_INDEX(block_index, k_async_profile_block_count));
    return g_async_profile_block_names[block_index];
}

void async_profile_record_task_timings(s_async_thread_context * thread_context, long priority, unsigned long milliseconds)
{
    s_async_task_priority_timings * timings = NULL;
    assert_tag_debug_untracked_jul_11_2011(78, thread_context!=NULL);
    timings = &thread_context->statistics.priority_timings[priority];
    timings->total_milliseconds += milliseconds;
    timings->maximum_milliseconds = int_max(timings->maximum_milliseconds, milliseconds);
    timings->task_count++;
}

c_async_profile_block::c_async_profile_block(char const * name)
{
    c_async_profile_interface * profiler = async_setup_get_registered_profiler();
    if (profiler != NULL)
    {
        profiler->start_profile_block(name, this->m_data);
    }
}

c_async_profile_block::~c_async_profile_block(void)
{
    c_async_profile_interface * profiler = async_setup_get_registered_profiler();
    if (profiler != NULL)
    {
        profiler->end_profile_block(this->m_data);
    }
}

template<typename t_type>
t_type int_max(t_type const & a, t_type const & b)
{
    return a > b ? a : b;
}

/* ---------- private code */
