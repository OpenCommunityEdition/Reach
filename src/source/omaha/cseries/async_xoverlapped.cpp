/* ---------- headers */

#include "omaha\cseries\async_xoverlapped_internal.h"
#include "omaha\cseries\async_xoverlapped_memory.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\math\integer_math.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\multithreading\threads.h"
#include "baselib\system_time_xenon.h"
#include "omaha\networking\online\online_error.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\text\draw_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\async_xoverlapped.cpp"

/* ---------- constants */

static e_critical_sections const k_crit_section_async_xoverlapped = _critical_section_xoverlapped;

/* ---------- definitions */

/* ---------- prototypes */

static void task_block_until_finished(s_task_slot * task_slot);
static void task_start(s_task_slot * task_slot);
static bool task_is_complete(s_task_slot * task_slot, unsigned long * return_result, unsigned long * calling_result, unsigned long * overlapped_error, unsigned long * overlapped_extended_error, bool always_give_task_processing_time);
static void task_now_finished(s_task_slot * task_slot, unsigned long return_result, unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
static s_task_slot * find_task_slot(c_overlapped_task const * task);

/* ---------- globals */

char const * overlapped_task_state_strings[] =
{
    "none",
    "starting",
    "pending",
    "completing",
    "succeeded",
    "failed",
};

/* ---------- private variables */

static s_overlapped_globals g_overlapped_globals;

/* ---------- public code */

c_async_xoverlapped_scope_lock::c_async_xoverlapped_scope_lock(void)
{
    critical_section_enter_internal(g_omaha_critical_sections[_critical_section_xoverlapped], _critical_section_recursive_0);
}

c_async_xoverlapped_scope_lock::~c_async_xoverlapped_scope_lock(void)
{
    critical_section_leave_internal(g_omaha_critical_sections[_critical_section_xoverlapped], _critical_section_recursive_0);
}

c_overlapped_task::c_overlapped_task(char const * file, long line) :
    m_flags(),
    m_task_state(),
    m_file(file),
    m_line(line),
    m_minimum_duration_milliseconds(0)
{
    set_task_state_internal(_overlapped_task_state_none);
}

void c_overlapped_task::set_task_state_internal(e_overlapped_task_state task_state)
{
    m_task_state = task_state;
}

c_overlapped_task::~c_overlapped_task(void)
{
    c_async_xoverlapped_scope_lock lock;
    if (busy())
    {
        assert_tag_debug_untracked_jul_11_2011(153, false && "overlapped task object being destroyed while busy");
    }
}

void c_overlapped_task::update(unsigned long overlapped_result)
{
}

void c_overlapped_task::success(unsigned long return_result)
{
}

void c_overlapped_task::failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error)
{
}

void c_overlapped_task::complete(void)
{
}

void c_overlapped_task::reset(void)
{
    c_async_xoverlapped_scope_lock lock;
    assert_tag_debug_untracked_jul_11_2011(191, !busy() || get_task_state()==_overlapped_task_state_completing);
    set_task_state_internal(_overlapped_task_state_none);
}

void c_overlapped_task::post_complete(e_overlapped_task_state task_state)
{
    set_task_state_internal(task_state);
}

bool c_overlapped_task::is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error)
{
    return (calling_result == 0 || calling_result == 997) && overlapped_error == 0 && overlapped_extended_error == 0;
}

unsigned long c_overlapped_task::get_minimum_duration_milliseconds(void)
{
    return m_minimum_duration_milliseconds;
}

void overlapped_initialize(void)
{
    memset(&g_overlapped_globals, 0, sizeof(g_overlapped_globals));
    overlapped_memory_initialize();
    c_virtual_keyboard_task::get_instance(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 228, k_any_controller, NULL, NULL, NULL, 0, 0, true);
}

void overlapped_dispose(void)
{
    overlapped_task_wait_for_all_tasks_to_finish();
    c_virtual_keyboard_task::dispose_instance();
    overlapped_memory_dispose();
}

void overlapped_update(void)
{
    c_game_tag_defense_push_scope tag_defense_scope(true);
    bool updated = false;

    for (long task_slot_index = 0; static_cast<size_t>(task_slot_index) < NUMBEROF(g_overlapped_globals.overlapped); task_slot_index++)
    {
        bool check_pending = true;
        if (check_pending)
        {
            c_async_xoverlapped_scope_lock lock;
            s_task_slot * task_slot = &g_overlapped_globals.overlapped[task_slot_index];
            if (task_slot->task && task_slot->task->get_task_state() == _overlapped_task_state_pending)
            {
                unsigned long calling_result;
                unsigned long overlapped_error;
                bool const always_give_task_processing_time = false;
                unsigned long overlapped_extended_error;
                unsigned long return_result;
                if (task_is_complete(task_slot, &return_result, &calling_result, &overlapped_error, &overlapped_extended_error, always_give_task_processing_time))
                {
                    bool const minimum_duration_elapsed = (system_milliseconds() - task_slot->start_time) >= task_slot->task->get_minimum_duration_milliseconds();
                    if (minimum_duration_elapsed)
                    {
                        task_now_finished(task_slot, return_result, calling_result, overlapped_error, overlapped_extended_error);
                    }
                }
                else
                {
                    task_slot->task->update(return_result);
                }
                updated = true;
            }
        }

        {
            c_async_xoverlapped_scope_lock lock;
            s_task_slot * task_slot = &g_overlapped_globals.overlapped[task_slot_index];
            if (task_slot->task && task_slot->task->get_task_state() == _overlapped_task_state_starting)
            {
                long running_task_count = 0;
                for (long count_task_index = 0; static_cast<size_t>(count_task_index) < NUMBEROF(g_overlapped_globals.overlapped); count_task_index++)
                {
                    if (g_overlapped_globals.overlapped[count_task_index].task && g_overlapped_globals.overlapped[count_task_index].task->get_task_state() == _overlapped_task_state_pending)
                    {
                        running_task_count++;
                    }
                }

                if (running_task_count < 3)
                {
                    unsigned long current_time = system_milliseconds();
                    bool should_start = true;
                    if (should_start)
                    {
                        task_slot->start_time = current_time;
                        task_start(task_slot);
                        g_overlapped_globals.launched_task_this_frame = true;
                        g_overlapped_globals.last_task_launching_time = current_time;
                    }
                    else
                    {
                        static unsigned long last_spew_time;
                        if (system_milliseconds() > last_spew_time + 1000)
                        {
                            generate_event(_event_warning, "networking:async:xoverlapped: can't launch task %s, too many simultaneous tasks running", task_slot->task->get_context_string());
                            last_spew_time = system_milliseconds();
                        }
                    }
                }
            }
        }
    }
}

void overlapped_render(void)
{
    if (g_overlapped_globals.debug_render)
    {
        c_simple_font_draw_string draw_string;
        short_rectangle2d text_bounds;

        interface_get_current_display_settings(NULL, NULL, NULL, &text_bounds);
        text_bounds.x0 += (text_bounds.x1 - text_bounds.x0) >> 1;
        draw_string.set_bounds(&text_bounds);
        draw_string.set_color(global_real_argb_green);
        draw_string.draw(NULL, "---------- xoverlapped tasks ----------\r\n");

        long task_count = 0;
        long task_index;
        for (task_index = task_count; static_cast<size_t>(task_index) < NUMBEROF(g_overlapped_globals.overlapped); task_index++)
        {
            char const * state_string = NULL;
            char buffer[256];
            buffer[0] = 0;

            {
                c_async_xoverlapped_scope_lock lock_async_xoverlapped_for_scope;
                if (g_overlapped_globals.overlapped[task_index].task)
                {
                    switch (g_overlapped_globals.overlapped[task_index].task->get_task_state())
                    {
                    case _overlapped_task_state_none:
                        state_string = "none";
                        break;
                    case _overlapped_task_state_starting:
                        state_string = "starting";
                        break;
                    case _overlapped_task_state_pending:
                        state_string = "pending";
                        break;
                    case _overlapped_task_state_completing:
                        state_string = "completing";
                        break;
                    case _overlapped_task_state_succeeded:
                        state_string = "success";
                        break;
                    case _overlapped_task_state_failed:
                        state_string = "failure";
                        break;
                    default:
                        state_string = "<unknown>";
                        break;
                    }

                    csnzprintf(buffer, NUMBEROF(buffer), "#%ld task info: context= '%s', status= '%s', file= '%s', line= '%ld'\r\n",
                        task_count + 1,
                        g_overlapped_globals.overlapped[task_index].task->get_context_string(),
                        state_string,
                        g_overlapped_globals.overlapped[task_index].task->get_file(),
                        g_overlapped_globals.overlapped[task_index].task->get_line());
                    task_count++;
                }
            }

            if (buffer[0])
            {
                draw_string.draw_more(NULL, buffer);
            }
        }

        draw_string.draw_more(NULL, "---------------------------------------");
    }
}

void overlapped_tasks_log_to_debug_txt(e_event_level event_level)
{
    c_async_xoverlapped_scope_lock lock;

    for (long task_index = 0, count = 0; static_cast<size_t>(task_index) < NUMBEROF(g_overlapped_globals.overlapped); task_index++)
    {
        if (g_overlapped_globals.overlapped[task_index].task)
        {
            s_task_slot const * task_slot = &g_overlapped_globals.overlapped[task_index];
            char const * state_string;

            switch (task_slot->task->get_task_state())
            {
            case _overlapped_task_state_none:
                state_string = "none";
                break;
            case _overlapped_task_state_starting:
                state_string = "starting";
                break;
            case _overlapped_task_state_pending:
                state_string = "pending";
                break;
            case _overlapped_task_state_completing:
                state_string = "completing";
                break;
            case _overlapped_task_state_succeeded:
                state_string = "success";
                break;
            case _overlapped_task_state_failed:
                state_string = "failure";
                break;
            default:
                state_string = "<unknown>";
                break;
            }

            generate_event(event_level, "xoverlapped: #%ld task info: context= '%s', status= '%s', file= '%s', line= '%ld'",
                count + 1,
                task_slot->task->get_context_string(),
                state_string,
                task_slot->task->get_file(),
                task_slot->task->get_line());
            count++;
        }
    }
}

bool overlapped_task_start_internal(c_overlapped_task * task, char const * file, long line)
{
    assert_tag_debug_untracked_jul_11_2011(476, task);

    bool result = false;
    task->set_file(file);
    task->set_line(line);

    c_async_xoverlapped_scope_lock lock;
    s_task_slot * first_free_task_slot = NULL;

    for (long task_slot_index = 0; static_cast<size_t>(task_slot_index) < NUMBEROF(g_overlapped_globals.overlapped); task_slot_index++)
    {
        s_task_slot * task_slot = &g_overlapped_globals.overlapped[task_slot_index];
        if (task_slot->task == task)
        {
            if (task_slot->task->get_task_state() == _overlapped_task_state_none)
            {
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(506, !"Duplicate task already present in async_xoverlapped (daldridge).");
            }
        }
    }

    for (long task_slot_index = 0; static_cast<size_t>(task_slot_index) < NUMBEROF(g_overlapped_globals.overlapped); task_slot_index++)
    {
        if (g_overlapped_globals.overlapped[task_slot_index].task == NULL)
        {
            first_free_task_slot = &g_overlapped_globals.overlapped[task_slot_index];
            break;
        }
    }

    if (first_free_task_slot != NULL)
    {
        first_free_task_slot->task = task;
        first_free_task_slot->task->set_task_state_internal(_overlapped_task_state_starting);

        bool found = false;
        if (strlen(task->get_context_string()) >= 64)
        {
            generate_event(_event_warning, "xoverlapped: task context string '%s' is too long to fit into error-code-injection table (maximum %ld characters)", task->get_context_string(), 64);
        }
        else
        {
            for (long index = 0; index < g_overlapped_globals.task_description_count; index++)
            {
                c_static_string<64> context_string(task->get_context_string());
                context_string.to_lower();
                if (g_overlapped_globals.task_descriptions[index].is_equal(context_string.get_string()))
                {
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                if (g_overlapped_globals.task_description_count < s_static_array<c_static_string<64>, 64>::get_count())
                {
                    g_overlapped_globals.task_descriptions[g_overlapped_globals.task_description_count].set(task->get_context_string());
                    g_overlapped_globals.task_descriptions[g_overlapped_globals.task_description_count].to_lower();
                    g_overlapped_globals.task_description_count++;
                }
                else
                {
                    generate_event(_event_warning, "xoverlapped: task context string '%s' not added to error-code-injection table, maximum tasks already being tracked!", task->get_context_string());
                }
            }
        }

        result = true;
    }
    else
    {
        generate_event(_event_status, "xoverlapped: overlapped_task_start() failed: maximum tasks already active!");
    }

    return result;
}

bool overlapped_task_is_running(c_overlapped_task const * task)
{
    c_async_xoverlapped_scope_lock lock;
    bool result = false;
    s_task_slot * task_slot = find_task_slot(task);

    if (task_slot != NULL)
    {
        result = (task_slot->task->get_task_state() == _overlapped_task_state_pending ||
                  task_slot->task->get_task_state() == _overlapped_task_state_completing);
    }

    return result;
}

void overlapped_task_block_until_finished(c_overlapped_task const * task)
{
    c_async_xoverlapped_scope_lock lock;
    s_task_slot * task_slot = find_task_slot(task);

    while (task_slot != NULL)
    {
        task_block_until_finished(task_slot);
        task_slot = find_task_slot(task);
    }
}

void overlapped_task_terminate(c_overlapped_task const * task)
{
    c_async_xoverlapped_scope_lock lock;
    s_task_slot * task_slot = find_task_slot(task);

    if (task_slot != NULL)
    {
        task_slot->cancelled = true;
    }
}

void overlapped_task_toggle_debug_rendering(bool enable_debug_rendering)
{
    g_overlapped_globals.debug_render = enable_debug_rendering;
}

void overlapped_task_wait_for_all_tasks_to_finish(void)
{
    for (long task_slot_index = 0; static_cast<size_t>(task_slot_index) < NUMBEROF(g_overlapped_globals.overlapped); task_slot_index++)
    {
        c_async_xoverlapped_scope_lock lock;
        if (g_overlapped_globals.overlapped[task_slot_index].task &&
            g_overlapped_globals.overlapped[task_slot_index].task->get_task_state() == _overlapped_task_state_pending)
        {
            overlapped_task_block_until_finished(g_overlapped_globals.overlapped[task_slot_index].task);
        }
    }

    for (long task_slot_index = 0; static_cast<size_t>(task_slot_index) < NUMBEROF(g_overlapped_globals.overlapped); task_slot_index++)
    {
        c_async_xoverlapped_scope_lock lock;
        if (g_overlapped_globals.overlapped[task_slot_index].task &&
            g_overlapped_globals.overlapped[task_slot_index].task->get_task_state() != _overlapped_task_state_none)
        {
            generate_event(_event_error,
                "xoverlapped: Overlapped task still %s after overlapped_task_wait_for_all_tasks_to_finish.",
                overlapped_task_state_strings[g_overlapped_globals.overlapped[task_slot_index].task->get_task_state()]);
        }
    }
}

void overlapped_task_display_task_descriptions(void)
{
    c_async_xoverlapped_scope_lock lock;
    generate_event(_event_warning, "xoverlapped: dumping task descriptions [count %d]", g_overlapped_globals.task_description_count);

    for (long index = 0; index < g_overlapped_globals.task_description_count; index++)
    {
        generate_event(_event_warning, "xoverlapped: %s", g_overlapped_globals.task_descriptions[index].get_string());
    }
}

void overlapped_task_inject_error(char const * task_description, bool inject_error)
{
    bool found_task = false;
    c_async_xoverlapped_scope_lock lock;

    for (long index = 0; index < g_overlapped_globals.task_description_count; index++)
    {
        if (g_overlapped_globals.task_descriptions[index].is_equal(task_description))
        {
            found_task = true;
            break;
        }
    }

    if (!found_task)
    {
        generate_event(_event_warning, "xoverlapped: failed to find setting error injection for %s to %s",
            task_description,
            inject_error ? "TRUE" : "FALSE");
    }
    else
    {
        generate_event(_event_warning, "xoverlapped: setting error injection for %s to %s",
            task_description,
            inject_error ? "TRUE" : "FALSE");
        g_overlapped_globals.error_injection_task_description.set(task_description);
        g_overlapped_globals.error_injection_enabled = inject_error;
    }
}

void overlapped_task_pause(char const * task_description, bool pause)
{
    bool found_task = false;
    c_async_xoverlapped_scope_lock lock;

    for (long index = 0; index < g_overlapped_globals.task_description_count; index++)
    {
        if (g_overlapped_globals.task_descriptions[index].is_equal(task_description))
        {
            found_task = true;
            break;
        }
    }

    if (!found_task)
    {
        generate_event(_event_warning, "xoverlapped: failed to find setting pause for %s to %s",
            task_description,
            pause ? "TRUE" : "FALSE");
    }
    else
    {
        generate_event(_event_warning, "xoverlapped: setting pause for %s to %s",
            task_description,
            pause ? "TRUE" : "FALSE");
        g_overlapped_globals.pause_task_description.set(task_description);
        g_overlapped_globals.pause_enabled = pause;
    }
}

void c_overlapped_task::task_recycled_during_completion(bool restarted_successfully)
{
    m_flags.set(_overlapped_task_recycled_during_completion_bit, restarted_successfully);
}

bool c_overlapped_task::task_was_recycled_during_completion(void) const
{
    return m_flags.test(_overlapped_task_recycled_during_completion_bit);
}

/* ---------- private code */

static void task_block_until_finished(s_task_slot * task_slot)
{
    bool const always_give_task_processing_time = true;
    c_async_xoverlapped_scope_lock lock;

    unsigned long calling_result;
    unsigned long overlapped_error;
    unsigned long overlapped_extended_error;
    unsigned long return_result;
    while (task_slot->task != NULL && !task_is_complete(task_slot, &return_result, &calling_result, &overlapped_error, &overlapped_extended_error, always_give_task_processing_time))
    {
        if (task_slot->task->get_task_state() == _overlapped_task_state_starting)
        {
            task_start(task_slot);
        }
        else
        {
            task_slot->task->update(return_result);
        }
        switch_to_thread();
    }

    if (task_slot->task)
    {
        task_now_finished(task_slot, return_result, calling_result, overlapped_error, overlapped_extended_error);
    }
}

static void task_start(s_task_slot * task_slot)
{
    task_slot->calling_result = task_slot->task->start(&task_slot->overlapped);
    task_slot->task->set_task_state_internal(_overlapped_task_state_pending);
    task_slot->cancelled = false;
}

static bool task_is_complete(s_task_slot * task_slot, unsigned long * return_result, unsigned long * calling_result, unsigned long * overlapped_error, unsigned long * overlapped_extended_error, bool always_give_task_processing_time)
{
    bool complete = false;

    assert_tag_debug_untracked_jul_11_2011(829, task_slot!=NULL);
    assert_tag_debug_untracked_jul_11_2011(830, task_slot->task!=NULL);
    assert_tag_debug_untracked_jul_11_2011(831, return_result!=NULL);
    assert_tag_debug_untracked_jul_11_2011(832, calling_result!=NULL);
    assert_tag_debug_untracked_jul_11_2011(833, overlapped_error!=NULL);
    assert_tag_debug_untracked_jul_11_2011(834, overlapped_extended_error!=NULL);

    *return_result = ERROR_SUCCESS;
    *calling_result = task_slot->calling_result;
    *overlapped_error = ERROR_SUCCESS;
    *overlapped_extended_error = ERROR_SUCCESS;

    if (task_slot->task->get_task_state() == _overlapped_task_state_starting)
    {
    }
    else if (task_slot->calling_result != ERROR_IO_PENDING)
    {
        complete = true;
    }
    else
    {
        bool allow_poll = true;
        unsigned long current_time = system_milliseconds();
        bool should_poll = true;
        if (should_poll)
        {
            complete = (XHasOverlappedIoCompleted(&task_slot->overlapped) == true);
            g_overlapped_globals.polled_tasks_this_frame = true;
            g_overlapped_globals.last_task_polling_time = current_time;
        }

        if (complete)
        {
            *overlapped_error = XGetOverlappedResult(&task_slot->overlapped, return_result, FALSE);
            switch (*overlapped_error)
            {
            case ERROR_SUCCESS:
                break;
            case ERROR_IO_PENDING:
                break;
            case ERROR_IO_INCOMPLETE:
                break;
            default:
                *overlapped_extended_error = XGetOverlappedExtendedError(&task_slot->overlapped);
                break;
            }
        }
    }

    if (g_overlapped_globals.pause_enabled)
    {
        c_static_string<64> context_string(task_slot->task->get_context_string());
        context_string.to_lower();
        if (g_overlapped_globals.pause_task_description.is_equal(context_string.get_string()))
        {
            complete = false;
        }
    }

    return complete;
}

static void task_now_finished(s_task_slot * task_slot, unsigned long return_result, unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error)
{
    assert_tag_debug_untracked_jul_11_2011(923, task_slot->task!=NULL);

    bool task_successful;
    e_overlapped_task_state task_state = task_slot->task->get_task_state();
    assert_tag_debug_untracked_jul_11_2011(929, critical_section_inside(g_omaha_critical_sections[k_crit_section_async_xoverlapped]));

    switch (task_state)
    {
    default:
        generate_event(_event_error, "xoverlapped: task in an unknown state inside task_now_finished() (#%ld)", task_state);
        break;
    case _overlapped_task_state_starting:
    case _overlapped_task_state_pending:
        break;
    case _overlapped_task_state_completing:
    case _overlapped_task_state_succeeded:
    case _overlapped_task_state_failed:
        generate_event(_event_error, "xoverlapped: task in a finishing/finished state for task_now_finished() (#%ld)", task_state);
        break;
    }

    if (task_slot->task->get_task_state() == _overlapped_task_state_starting)
    {
        task_successful = false;
    }
    else
    {
        task_successful = !task_slot->cancelled && task_slot->task->is_result_successful(calling_result, overlapped_error, overlapped_extended_error);

        if (g_overlapped_globals.error_injection_enabled)
        {
            c_static_string<64> context_string(task_slot->task->get_context_string());
            context_string.to_lower();
            if (g_overlapped_globals.error_injection_task_description.is_equal(context_string.get_string()))
            {
                generate_event(_event_warning, "xoverlapped: injecting error for task %s", g_overlapped_globals.error_injection_task_description.get_string());
                task_successful = false;
            }
        }
    }

    task_slot->task->set_task_state_internal(_overlapped_task_state_completing);

    {
        e_overlapped_task_state completion_state;
        if (task_successful)
        {
            completion_state = _overlapped_task_state_succeeded;
            task_slot->task->success(return_result);
            generate_event(_event_status,
                "xoverlapped: task '%s' succeeded. return result= %s",
                task_slot->task->get_context_string(),
                online_error_get_string(return_result).get_string());
        }
        else
        {
            completion_state = _overlapped_task_state_failed;
            if (task_slot->cancelled)
            {
                overlapped_error = ERROR_CANCELLED;
            }

            task_slot->task->failure(calling_result, overlapped_error, overlapped_extended_error);
            if (task_slot->cancelled ||
                overlapped_error == ERROR_CANCELLED ||
                (overlapped_error == ERROR_FUNCTION_FAILED && overlapped_extended_error == ERROR_CANCELLED))
            {
                generate_event(_event_message,
                    "xoverlapped: task '%s' was cancelled.",
                    task_slot->task->get_context_string());
            }
            else
            {
                generate_event(_event_warning,
                    "xoverlapped: task '%s' failed. calling result= %s, error= %s, extended error= %s, file= '%s', line= '%ld'",
                    task_slot->task->get_context_string(),
                    online_error_get_string(calling_result).get_string(),
                    online_error_get_string(overlapped_error).get_string(),
                    online_error_get_string(overlapped_extended_error).get_string(),
                    task_slot->task->get_file(),
                    task_slot->task->get_line());
            }
        }

        task_slot->task->complete();

        if (task_slot->task)
        {
            if (task_slot->task->task_was_recycled_during_completion())
            {
                task_slot->task->task_recycled_during_completion(false);
            }
            else if (task_slot->task->busy())
            {
                task_slot->task->post_complete(completion_state);
            }
        }
    }

    memset(task_slot, 0, sizeof(s_task_slot));
}

static s_task_slot * find_task_slot(c_overlapped_task const * task)
{
    assert_tag_debug_untracked_jul_11_2011(1046, task);

    s_task_slot * task_slot = NULL;
    for (long task_slot_index = 0; static_cast<size_t>(task_slot_index) < NUMBEROF(g_overlapped_globals.overlapped); task_slot_index++)
    {
        if (g_overlapped_globals.overlapped[task_slot_index].task == task)
        {
            task_slot = &g_overlapped_globals.overlapped[task_slot_index];
        }
    }

    return task_slot;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
