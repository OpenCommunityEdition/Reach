/* ---------- headers */

#include "omaha\main\main_block_detection.h"

#include <string.h>
#include <xtl.h>
#include <xbdm.h>

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\system\system_time.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\multithreading\threads.h"
#include "omaha\networking\network_time.h"
#include "omaha\profiler\profiler_stopwatch.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\main\\main_block_detection.cpp"

/* ---------- constants */

enum
{
    k_block_detection_thread_index = 11,
    k_block_detection_poll_interval_milliseconds = 5,
};

/* ---------- definitions */

/* ---------- prototypes */

unsigned long block_detection_thread_main(void * parameter);
void block_detection_initialize(void);
void block_detection_dispose(void);
bool block_detection_is_debugger_present_internal(void);

/* ---------- globals */

c_block_detection_globals_container block_detection_globals;

/* ---------- public code */

unsigned long block_detection_thread_main(void * parameter)
{
    (void)parameter;

    while (!current_thread_should_exit())
    {
        bool should_poll = true;
        synchronization_event_wait_internal(g_omaha_events[_synchronization_event_block_detection]);
        while (should_poll && !current_thread_should_exit())
        {
            unsigned long poll_interval = k_block_detection_poll_interval_milliseconds;
            sleep(poll_interval);
            {
                c_block_detection_globals_accessor globals;
                should_poll = false;
                if (globals->shutting_down)
                {
                    should_poll = true;
                }
                for (long type_index = 0; type_index < k_block_detection_type_count; type_index++)
                {
                    s_block_detection_type_data * block_detection_type_data = &globals->type_data[type_index];
                    should_poll |= block_detection_type_data->enabled;
                    if (block_detection_type_data->enabled &&
                        block_detection_type_data->threshold > 0 &&
                        block_detection_type_data->suspend_block_detection_stack == 0)
                    {
                        long effective_threshold = block_detection_type_data->threshold + block_detection_type_data->total_suspended_time;
                        if (network_time_since(block_detection_type_data->last_unblocked_time) >= effective_threshold &&
                            !block_detection_type_data->triggered)
                        {
                            bool should_break = true;
                            if (block_detection_type_data->break_only_with_debugger)
                            {
                                should_break = block_detection_is_debugger_present_internal();
                            }
                            if (should_break)
                            {
                                c_stop_watch stop_watch;
                                DebugBreak();
                                block_detection_type_data->triggered = true;
                            }
                        }
                    }
                }
            }
            current_thread_update_test_functions();
        }
    }

    return 0;
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

unsigned long network_time_get(void)
{
    unsigned long current_time;
    if (network_time_globals.clock_paused)
    {
        current_time = network_time_globals.time;
    }
    else
    {
        current_time = network_time_get_exact();
    }
    return current_time;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void block_detection_initialize(void)
{
    start_thread(static_cast<e_registered_threads>(k_block_detection_thread_index));
    c_block_detection_globals_accessor globals;
    for (long type_index = 0; type_index < k_block_detection_type_count; type_index++)
    {
        s_block_detection_type_data * block_detection_type_data = &globals->type_data[type_index];
        block_detection_type_data->last_unblocked_time = network_time_get();
    }
}

void block_detection_dispose(void)
{
    {
        c_block_detection_globals_accessor globals;
        globals->shutting_down = true;
    }
    synchronization_event_set_internal(g_omaha_events[_synchronization_event_block_detection]);
    stop_thread(static_cast<e_registered_threads>(k_block_detection_thread_index));
}

void block_detection_configure(e_block_detection_type type, bool enabled, bool break_on_block, long threshold)
{
    c_block_detection_globals_accessor globals;
    s_block_detection_type_data * block_detection_type_data = &globals->type_data[type];
    block_detection_type_data->enabled = enabled;
    block_detection_type_data->break_only_with_debugger = break_on_block;
    block_detection_type_data->threshold = threshold;
    if (enabled)
    {
        synchronization_event_set_internal(g_omaha_events[_synchronization_event_block_detection]);
    }
    block_detection_notify_unblocked(type);
}

long block_detection_notify_unblocked(e_block_detection_type type)
{
    c_block_detection_globals_accessor globals;
    s_block_detection_type_data * block_detection_type_data = &globals->type_data[type];
    long elapsed_time = network_time_since(block_detection_type_data->last_unblocked_time);
    block_detection_type_data->last_unblocked_time = network_time_get();
    block_detection_type_data->total_suspended_time = 0;
    block_detection_type_data->triggered = false;
    if (globals->needs_wakeup)
    {
        synchronization_event_set_internal(g_omaha_events[_synchronization_event_block_detection]);
        globals->needs_wakeup = false;
    }
    return elapsed_time;
}

void block_detection_suspend(e_block_detection_type type)
{
    c_block_detection_globals_accessor globals;
    s_block_detection_type_data * block_detection_type_data = &globals->type_data[type];
    assert_tag_debug_untracked_jul_11_2011(289, block_detection_type_data->suspend_block_detection_stack>=0);
    if (block_detection_type_data->suspend_block_detection_stack == 0)
    {
        block_detection_type_data->suspend_start_time = network_time_get();
    }
    block_detection_type_data->suspend_block_detection_stack++;
}

void block_detection_resume(e_block_detection_type type)
{
    c_block_detection_globals_accessor globals;
    s_block_detection_type_data * block_detection_type_data = &globals->type_data[type];
    assert_tag_debug_untracked_jul_11_2011(305, block_detection_type_data->suspend_block_detection_stack>0);
    block_detection_type_data->suspend_block_detection_stack--;
    if (block_detection_type_data->suspend_block_detection_stack == 0)
    {
        block_detection_type_data->total_suspended_time += network_time_since(block_detection_type_data->suspend_start_time);
    }
}

/* ---------- private code */

s_block_detection_globals::s_block_detection_globals(void)
{
    memset(this, 0, sizeof(*this));
}

c_block_detection_globals_container::c_block_detection_globals_container(void)
{
}

c_block_detection_globals_accessor::c_block_detection_globals_accessor(void)
{
    critical_section_enter_internal(g_omaha_critical_sections[_critical_section_block_detection], _critical_section_recursive_0);
}

c_block_detection_globals_accessor::~c_block_detection_globals_accessor(void)
{
    critical_section_leave_internal(g_omaha_critical_sections[_critical_section_block_detection], _critical_section_recursive_0);
}

s_block_detection_globals const * c_block_detection_globals_accessor::operator->(void) const
{
    return &block_detection_globals.m_globals;
}

s_block_detection_globals * c_block_detection_globals_accessor::operator->(void)
{
    return &block_detection_globals.m_globals;
}

bool block_detection_is_debugger_present_internal(void)
{
    bool debugger_present = false;
    if (DmIsDebuggerPresent())
    {
        debugger_present = true;
    }
    return debugger_present;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
