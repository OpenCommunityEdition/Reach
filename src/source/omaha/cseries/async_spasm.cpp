#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\async_spasm.cpp"

/* ---------- headers */

#include "omaha\cseries\async_spasm.h"

#include "baselib\synchronized_value_windows.h"
#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "foundation\threadlib\async\async.h"
#include "foundation\threadlib\async\async_profile.h"
#include "foundation\threadlib\async\async_setup.h"
#include "omaha\cseries\async_io_profile.h"
#include "omaha\cseries\async_io_windows.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\main\console.h"
#include "omaha\main\loading.h"
#include "omaha\main\main.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\multithreading\threads.h"
#include "omaha\profiler\profiler.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_manager.h"

/* ---------- constants */

enum
{
    k_async_thread_count = 3,
    k_async_status_line_count = 48,
    k_async_priority_display_count = 11,
    k_async_category_display_count = 16,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void * operator new(unsigned int size, void * address);

/* ---------- globals */

static long const k_thread_0_categories[] = { 0, 2, 4, 5, 8, 9, 13, 14, 15 };
static long const k_thread_1_categories[] = { 3, 6, 1, 7, 11 };
static long const k_thread_2_categories[] = { 10, 12 };

s_async_thread_setup_definition g_async_thread_definitions[k_async_thread_count] =
{
    {
        k_thread_0_categories,
        9,
        0,
        _critical_section_async_freelist_0,
        _critical_section_async_worklist_0,
        0,
        main_loop_pregame,
        {
            async_compare_tasks_begin,
            async_compare_tasks_compare_function,
            async_compare_tasks_end,
        },
    },
    {
        k_thread_1_categories,
        5,
        1,
        _critical_section_async_freelist_1,
        _critical_section_async_worklist_1,
        1,
        main_loop_pregame,
        {
            async_compare_tasks_begin,
            async_compare_tasks_compare_function,
            async_compare_tasks_end,
        },
    },
    {
        k_thread_2_categories,
        2,
        2,
        _critical_section_async_freelist_2,
        _critical_section_async_worklist_2,
        2,
        main_loop_pregame,
        {
            NULL,
            NULL,
            NULL,
        },
    },
};

bool g_async_display_statistics = false;
static c_interlocked_int32 g_async_yield_milliseconds;
c_status_line g_async_status_lines[k_async_status_line_count];
c_async_omaha_profiler g_async_profiler;
static c_async_completion_flag g_async_test_hang_done(1);

/* ---------- public code */

void async_omaha_initialize(void)
{
    async_initialize();
    async_io_profile_initialize();
    async_omaha_profile_display_initialize();
    async_setup_set_thread_count(k_async_thread_count);

    for (unsigned long thread_index = 0; thread_index < k_async_thread_count; thread_index++)
    {
        s_async_thread_setup_definition * definition = &g_async_thread_definitions[thread_index];
        async_setup_set_categories_for_thread(
            thread_index,
            definition->categories,
            definition->category_count);
        async_setup_synchronization_for_thread(
            thread_index,
            g_omaha_semaphores[definition->semaphore_index],
            g_omaha_critical_sections[definition->free_list_critical_section_index],
            g_omaha_critical_sections[definition->work_list_critical_section_index],
            g_omaha_virtual_guard_blocks[definition->virtual_guard_block_index]);
        async_setup_set_free_list_blocked_callback_for_thread(
            thread_index,
            definition->free_list_blocked_callback);
        async_setup_set_compare_interface_for_thread(
            thread_index,
            &definition->compare_interface);
    }

    async_setup_set_profiler(&g_async_profiler);

    for (e_registered_threads thread = _registered_thread_async_first; thread <= _registered_thread_async_last; ++thread)
    {
        start_thread(thread);
    }
}

e_registered_threads & operator++(e_registered_threads & thread)
{
    thread = static_cast<e_registered_threads>(thread + 1);
    return thread;
}

void async_omaha_dispose(void)
{
    async_request_shutdown();

    for (e_registered_threads thread = _registered_thread_async_first; thread <= _registered_thread_async_last; ++thread)
    {
        stop_thread(thread);
    }

    async_dispose();
    async_omaha_profile_display_dispose();
    async_io_profile_dispose();
}

bool async_usable(void)
{
    return !async_has_any_async_thread_crashed();
}

void async_yield_until_done_internal(c_async_completion_flag * completion_flag, bool pump_sound, bool enable_spinner)
{
    async_yield_until_done_function(completion_flag, pump_sound, enable_spinner);
}

void async_test_hang(float duration_seconds, long category, long priority)
{
    if (g_async_test_hang_done.is_done())
    {
        s_async_test_hang_data task_data(duration_seconds);
        async_task_add(priority, &task_data, category, async_test_hang_callback, &g_async_test_hang_done);
    }
}

s_async_test_hang_data::s_async_test_hang_data(float duration_seconds_in) :
    stop_watch(true),
    duration_seconds(duration_seconds_in)
{
}

e_async_completion async_test_hang_callback(void * context)
{
    s_async_test_hang_data * hang_data = static_cast<s_async_test_hang_data *>(context);
    e_async_completion result = _async_completion_done;

    if (hang_data->stop_watch.paused())
    {
        hang_data->stop_watch.start();
    }

    if (hang_data->stop_watch.total_elapsed_time_in_seconds() > hang_data->duration_seconds)
    {
        result = _async_completion_retry;
        hang_data->stop_watch.stop();
    }

    return result;
}

s_async_test_hang_data::~s_async_test_hang_data(void)
{
}

void async_statistics_display(void)
{
    static char const * k_async_priority_names[k_async_priority_display_count] =
    {
        "ignored_for_round_robin_tasks",
        "background_idle_loading",
        "background_user_task",
        "background_important_loading",
        "background_important_user_task",
        "predicted",
        "important_non_blocking",
        "blocking_below_sound",
        "sound",
        "blocking_generic",
        "blocking_render",
    };

    static char const * k_async_category_names[k_async_category_display_count] =
    {
        "none",
        "background_copy",
        "cache_misc",
        "text",
        "saved_games",
        "online_files",
        "datamine",
        "game preferences",
        "sound",
        "levels_dvd",
        "content_tasks",
        "renerage_render",
        "lightweight state machines",
        "films",
        "debug",
        "decompression",
    };

    static s_async_io_statistics previous_io_statistics;
    static unsigned long previous_time;

    unsigned long current_ms = system_milliseconds();
    s_async_io_statistics io_statistics = { 0 };
    float delta_seeks = 0.0f;
    float delta_read_kbytes = 0.0f;
    float delta_out_kbytes = 0.0f;
    float delta_reads = 0.0f;
    float delta_writes = 0.0f;
    float delta_milliseconds = 0.0f;
    float elapsed_seconds = 1.0f;
    bool updated = false;

    if (current_ms > previous_time + 1000)
    {
        async_io_get_statistics(&io_statistics);
        delta_milliseconds = static_cast<float>(current_ms - previous_time);
        previous_time = current_ms;
        elapsed_seconds = delta_milliseconds / 1000.0f;
        elapsed_seconds = ((elapsed_seconds > 1.0f) ? elapsed_seconds : 1.0f) < 60000.0f ? ((elapsed_seconds > 1.0f) ? elapsed_seconds : 1.0f) : 60000.0f;
        delta_seeks = static_cast<float>(io_statistics.seek_count - previous_io_statistics.seek_count);
        delta_read_kbytes = static_cast<float>((io_statistics.bytes_read - previous_io_statistics.bytes_read) / 1024);
        delta_out_kbytes = static_cast<float>((io_statistics.bytes_written - previous_io_statistics.bytes_written) / 1024);
        delta_reads = static_cast<float>(io_statistics.read_count - previous_io_statistics.read_count);
        delta_writes = static_cast<float>(io_statistics.write_count - previous_io_statistics.write_count);
        previous_io_statistics = io_statistics;
        updated = true;
    }

    if (g_async_display_statistics && updated)
    {
        long const k_max_allowed_thread_count = 3;
        long k_async_thread_count = async_setup_get_thread_count();
        long total_tasks_added = async_profile_get_total_tasks_added();
        s_async_thread_statistics thread_statistics[k_max_allowed_thread_count] = { 0 };

        assert_tag_debug_untracked_jul_11_2011(414, k_max_allowed_thread_count>=k_async_thread_count);

        status_line_printf(&g_async_status_lines[0], "async");
        status_line_printf(&g_async_status_lines[1], "total tasks added: %d", total_tasks_added);

        for (long thread_index = 0; thread_index < k_async_thread_count; thread_index++)
        {
            async_profile_get_statistics_for_thread(thread_index, &thread_statistics[thread_index]);
            status_line_printf(
                &g_async_status_lines[2 + thread_index],
                "thread: %d, work in queue: %d, work retired: %d, stalls: %d",
                thread_index,
                thread_statistics[thread_index].work_list_size,
                thread_statistics[thread_index].tasks_completed,
                thread_statistics[thread_index].full_count);
        }

        status_line_printf(
            &g_async_status_lines[5],
            "total yield seconds: %.2f",
            static_cast<float>(g_async_yield_milliseconds.peek()) / 1000.0f);

        status_line_printf(&g_async_status_lines[6], "priorities histogram");

        for (long priority = 0; priority < k_async_priority_display_count; priority++)
        {
            long total_priority_count = 0;
            for (long thread_index = 0; thread_index < k_async_thread_count; thread_index++)
            {
                total_priority_count += thread_statistics[thread_index].tasks_by_priority[priority];
            }

            if (total_priority_count > 0)
            {
                long status_line_index = 7 + priority;
                status_line_clear_text(&g_async_status_lines[status_line_index]);
                status_line_appendf(&g_async_status_lines[status_line_index], k_async_priority_names[priority]);

                for (long thread_index = 0; thread_index < k_async_thread_count; thread_index++)
                {
                    long priority_count = thread_statistics[thread_index].tasks_by_priority[priority];
                    s_async_task_priority_timings * timings = &thread_statistics[thread_index].priority_timings[priority];
                    float average_ms = timings->task_count > 0
                        ? static_cast<float>(timings->total_milliseconds) / static_cast<float>(timings->task_count)
                        : 0.0f;
                    status_line_appendf(
                        &g_async_status_lines[status_line_index],
                        "%2d: %6d (avg %4.2f, max %4.2f sec)",
                        thread_index,
                        priority_count,
                        average_ms / 1000.0f,
                        static_cast<float>(timings->maximum_milliseconds) / 1000.0f);
                }
            }
        }

        status_line_printf(&g_async_status_lines[19], "categories histogram");

        for (long category = 0; category < k_async_category_display_count; category++)
        {
            long total_category_count = 0;
            for (long thread_index = 0; thread_index < k_async_thread_count; thread_index++)
            {
                total_category_count += thread_statistics[thread_index].tasks_by_category[category];
            }

            if (total_category_count > 0)
            {
                long status_line_index = 20 + category;
                status_line_clear_text(&g_async_status_lines[status_line_index]);
                status_line_appendf(&g_async_status_lines[status_line_index], k_async_category_names[category]);

                for (long thread_index = 0; thread_index < k_async_thread_count; thread_index++)
                {
                    status_line_appendf(
                        &g_async_status_lines[status_line_index],
                        " %2d: %6d",
                        thread_index,
                        thread_statistics[thread_index].tasks_by_category[category]);
                }
            }
        }

        status_line_printf(&g_async_status_lines[37], "async io");
        status_line_printf(&g_async_status_lines[38], "total seeks %d", io_statistics.seek_count);
        status_line_printf(&g_async_status_lines[39], "total reads %d", io_statistics.read_count);
        status_line_printf(
            &g_async_status_lines[40],
            "total read Mbytes %.2f",
            static_cast<float>(io_statistics.bytes_read) / 1048576.0f);
        status_line_printf(&g_async_status_lines[41], "total writes %d", io_statistics.write_count);
        status_line_printf(
            &g_async_status_lines[42],
            "total writes Mbytes %.2f",
            static_cast<float>(io_statistics.bytes_written) / 1048576.0f);
        status_line_printf(
            &g_async_status_lines[43],
            "delta seeks %.2f",
            delta_seeks / elapsed_seconds);
        status_line_printf(
            &g_async_status_lines[44],
            "delta reads %.2f",
            delta_reads / elapsed_seconds);
        status_line_printf(
            &g_async_status_lines[45],
            "delta read Kbytes %.2f",
            delta_read_kbytes / elapsed_seconds);
        status_line_printf(
            &g_async_status_lines[46],
            "delta writes %.2f",
            delta_writes / elapsed_seconds);
        status_line_printf(
            &g_async_status_lines[47],
            "delta writes Kbytes %.2f",
            delta_out_kbytes / elapsed_seconds);
    }
}

c_async_omaha_profiler::c_async_omaha_profiler(void)
{
    for (unsigned long index = 0; index < k_maximum_profile_blocks_allowed; index++)
    {
        m_blocks[index].name = NULL;
        m_blocks[index].definition_index = -1;
    }
}

c_async_profile_interface::c_async_profile_interface(void)
{
}

c_async_profile_interface::~c_async_profile_interface(void)
{
}

void c_async_omaha_profiler::register_profile_blocks(char const ** block_names, long block_count)
{
    assert_tag_debug_untracked_jul_11_2011(572, block_count<=k_maximum_profile_blocks_allowed);

    for (long index = 0; index < block_count; index++)
    {
        char const * block_name = block_names[index];
        long definition_index = -1;

        assert_tag_debug_untracked_jul_11_2011(579, block_name!=NULL);
        definition_index = profiler_add_new_definition(block_name, 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 581);
        m_blocks[index].name = block_name;
        m_blocks[index].definition_index = definition_index;
    }
}

void c_async_omaha_profiler::start_profile_block(char const * block_name, unsigned char * const block_data)
{
    c_profile_instance * instance = NULL;
    s_async_profile_block_entry * block = NULL;

    assert_tag_debug_untracked_jul_11_2011(594, block_name!=NULL);

    for (long index = 0; index < k_maximum_profile_blocks_allowed && block == NULL; index++)
    {
        if (m_blocks[index].name == block_name)
        {
            block = &m_blocks[index];
        }
    }

    assert_tag_debug_untracked_jul_11_2011(605, block!=NULL);
    instance = new(block_data) c_profile_instance(block->definition_index);
    instance->begin();
}

void c_async_omaha_profiler::end_profile_block(unsigned char * const block_data)
{
    c_profile_instance * profile_instance = reinterpret_cast<c_profile_instance *>(block_data);
    c_profile_instance * instance = profile_instance;
    instance->end();
    instance->~c_profile_instance();
}

void async_yield_until_done_function(c_async_completion_flag * completion_flag, bool pump_sound, bool enable_spinner)
{
    vassert_tag_debug_untracked_jul_11_2011(640, !is_any_async_thread(), "The ASYNC thread is trying to block on it's own completion.");

    if (!completion_flag->is_done())
    {
        unsigned long yield_start = system_milliseconds();
        unsigned long yield_end = 0;

        if (enable_spinner)
        {
            main_loading_enable_spinner(true);
        }

        while (!completion_flag->is_done())
        {
            async_yield_begin(completion_flag);
            async_yield_end(completion_flag);
            switch_to_thread();

            if (async_has_any_async_thread_crashed())
            {
                exceptions_update();
            }

            if (pump_sound)
            {
                sound_idle();
            }

            main_loop_pregame();
        }

        if (enable_spinner)
        {
            main_loading_enable_spinner(false);
        }

        yield_end = system_milliseconds();
        g_async_yield_milliseconds.add(int_max(0, static_cast<long>(yield_end - yield_start)));
    }
}

void async_compare_tasks_begin(unsigned char * const context)
{
    s_async_compare_context * compare_context = NULL;
    compare_context = reinterpret_cast<s_async_compare_context *>(context);
    memset(&compare_context, 0, sizeof(s_async_compare_context));
}

bool async_compare_tasks_compare_function(
    unsigned char * const context,
    s_async_task_compare_data const * a,
    s_async_task_compare_data const * b)
{
    bool result;
    s_async_compare_context * compare_data = reinterpret_cast<s_async_compare_context *>(context);
    result = false;

    if (a->priority > b->priority)
    {
        result = true;
    }
    else if (a->priority < b->priority)
    {
        result = false;
    }
    else if (async_io_is_read_operation(a->work_callback) && !async_io_is_read_operation(b->work_callback))
    {
        result = true;
    }
    else if (!async_io_is_read_operation(a->work_callback) && async_io_is_read_operation(b->work_callback))
    {
        result = false;
    }
    else if (async_io_is_read_operation(a->work_callback) && async_io_is_read_operation(b->work_callback))
    {
        if (!compare_data->previous_valid)
        {
            result = false;
        }
        else
        {
            unsigned long a_handle;
            unsigned long b_handle;
            unsigned long position_a;
            unsigned long file_offset_b;
            void const * a_data = a->task_data;
            void const * b_data = b->task_data;
            a_handle = 0;
            b_handle = 0;
            position_a = 0;
            file_offset_b = 0;

            async_io_get_read_data_from_task_data(a->work_callback, a_data, &a_handle, &position_a);
            async_io_get_read_data_from_task_data(b->work_callback, b_data, &b_handle, &file_offset_b);

            a_handle -= compare_data->previous_handle;
            b_handle -= compare_data->previous_handle;
            position_a -= compare_data->previous_offset;
            file_offset_b -= compare_data->previous_offset;

            if (a_handle < b_handle)
            {
                result = true;
            }
            else if (a_handle > b_handle)
            {
                result = false;
            }
            else
            {
                result = position_a < file_offset_b;
            }
        }
    }

    if (async_io_is_read_operation(b->work_callback))
    {
        void const * read_data = &b->task_data;
        unsigned long prev_handle = 0;
        unsigned long prev_offset = 0;

        async_io_get_read_data_from_task_data(b->work_callback, read_data, &prev_handle, &prev_offset);
        compare_data->previous_handle = prev_handle;
        compare_data->previous_offset = prev_offset;
        compare_data->previous_valid = true;
    }

    return result;
}

void async_compare_tasks_end(unsigned char * const context)
{
    (void)context;
}

bool async_has_any_async_thread_crashed(void)
{
    bool crashed = false;

    for (e_registered_threads thread = _registered_thread_async_first; !crashed && thread <= _registered_thread_async_last; ++thread)
    {
        crashed = crashed || thread_has_crashed(thread);
    }

    return crashed;
}

void async_omaha_profile_display_initialize(void)
{
    status_lines_initialize(g_async_status_lines, &g_async_display_statistics, k_async_status_line_count);
}

void async_omaha_profile_display_dispose(void)
{
    status_lines_dispose(g_async_status_lines, k_async_status_line_count);
}

/* ---------- private code */
