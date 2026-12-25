#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\errors\\events\\event_log_interface.cpp"

/* ---------- headers */

#include "foundation\baselib\errors\events\event_log_interface.h"
#include "foundation\baselib\errors\events\event_globals.h"
#include "foundation\baselib\errors\events\event_log_globals.h"
#include "foundation\baselib\files\file_errors.h"
#include "foundation\baselib\files\file_location_manager.h"
#include "foundation\baselib\multithreading\datatypes\initialization_lock.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_event_windows.h"
#include "foundation\baselib\multithreading\threads\thread_manipulation_windows.h"
#include "foundation\baselib\multithreading\threads\thread_wrappers.h"
#include "foundation\baselib\system\system_os_interface_xenon.h"
#include "baselib\system_time_xenon.h"
#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

/* ---------- constants */

// _unk8 is declared long but the target stores a leading byte of 1 there (0x01000000 big-endian)
static s_critical_section_definition const k_event_logs_critical_section_definition = { "CS:SpasmEventLogs", 0, 0x01000000 };
static s_synchronization_event_definition const k_event_logs_flush_event_definition = { "EV:SpasmEventLogs", true, false };

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_event_log_globals g_event_log_globals;

/* ---------- public code */

void event_logs_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(98, !g_event_log_globals.initialized);
    g_event_log_globals.critical_section = critical_section_declare(0, &k_event_logs_critical_section_definition);
    g_event_log_globals.flush_event = synchronization_event_declare(0, &k_event_logs_flush_event_definition);
    g_event_log_globals.thread_interface = NULL;
    file_locations_initialize();
    g_event_log_globals.folder_manager.initialize();
    g_event_log_globals.folder_manager.set_subfolder(g_event_log_globals.initial_subfolder.get_string());
    g_event_log_globals.folder_manager.obtain_report_directory_lock();
    g_event_log_globals.log_manager.initialize(&g_event_log_globals.folder_manager);
    g_event_log_globals.log_manager.set_retain_open_files(true);
    g_event_log_globals.cache.initialize(&g_event_log_globals.log_manager);
    g_event_log_globals.cache.set_enabled(true);
    system_register_exit_function(event_logs_dispose_atexit);
    g_event_log_globals.initialized = true;
}

void event_logs_dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(148, g_event_log_globals.initialized);
    event_logs_flush();
    if (g_event_log_globals.thread_interface)
    {
        g_event_log_globals.thread_interface->stop_thread();
    }
    {
        c_event_logs_critical_section critical_section;

        g_event_log_globals.cache.dispose();
        g_event_log_globals.log_manager.dispose();
        g_event_log_globals.folder_manager.dispose();
    }
    g_event_log_globals.initialized = false;
}

void event_logs_set_thread_interface(c_event_log_thread_interface * thread_interface)
{
    assert_tag_debug_untracked_jul_11_2011(173, thread_interface);
    assert_tag_debug_untracked_jul_11_2011(174, g_event_log_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(175, g_event_log_globals.thread_interface==NULL);
    g_event_log_globals.thread_interface = thread_interface;
    thread_interface->start_thread(event_logs_worker_thread_function);
}

void event_logs_set_subfolder(char const * subfolder)
{
    if (g_event_log_globals.initialized)
    {
        if (!subfolder)
        {
            static volatile long x_event_category_index = -1;
            s_event_properties properties = { _event_message, 0, x_event_category_index };
            if (event_query(&properties))
            {
                long event_id = event_process(&properties, "events: removing subfolder and returning to main event log folder");
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &x_event_category_index);
                }
            }
        }
        else
        {
            static volatile long x_event_category_index = -1;
            s_event_properties properties = { _event_message, 0, x_event_category_index };
            if (event_query(&properties))
            {
                long event_id = event_process(&properties, "events: setting subfolder to '%s'", subfolder);
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &x_event_category_index);
                }
            }
        }
        {
            c_event_logs_critical_section critical_section;

            event_logs_flush_cache();
            g_event_log_globals.log_manager.reset_all_logs_for_redirect();
            g_event_log_globals.folder_manager.release_report_directory_lock();
            g_event_log_globals.folder_manager.set_subfolder(subfolder);
            g_event_log_globals.folder_manager.obtain_report_directory_lock();
        }
    }
    else if (subfolder)
    {
        g_event_log_globals.initial_subfolder.set(subfolder);
    }
    else
    {
        g_event_log_globals.initial_subfolder.clear();
    }
}

bool event_logs_get_subfolder(long maximum_length, char * out_subfolder)
{
    bool found = false;

    if (g_event_log_globals.initialized)
    {
        c_event_logs_critical_section critical_section;

        found = g_event_log_globals.folder_manager.get_subfolder(maximum_length, out_subfolder);
    }
    else
    {
        g_event_log_globals.initial_subfolder.copy_to(out_subfolder, maximum_length);
        found = !g_event_log_globals.initial_subfolder.is_empty();
    }
    return found;
}

e_event_log_index event_logs_create_log(char const * filename, s_flags<e_event_log_flags, unsigned long, k_event_log_flags_count> flags)
{
    e_event_log_index index = k_event_log_invalid;

    if (event_logs_usable())
    {
        c_event_logs_critical_section critical_section;

        index = g_event_log_globals.log_manager.create_log(filename, flags);
    }
    return index;
}

void event_logs_write(long event_log_count, e_event_log_index const * event_log_indices, char const * string)
{
    if (event_logs_usable())
    {
        c_event_logs_critical_section critical_section;
        bool request_flush = false;

        assert_tag_debug_untracked_jul_11_2011(272, event_log_count>0 && event_log_count<=k_maximum_event_logs);
        assert_tag_debug_untracked_jul_11_2011(273, event_log_indices);
        assert_tag_debug_untracked_jul_11_2011(274, string);
        if (g_event_log_globals.cache.get_enabled() && g_event_log_globals.cache.add_to_cache(event_log_count, event_log_indices, string, &request_flush))
        {
            request_flush = request_flush || events_should_force_flush(g_event_log_globals.cache.get_last_flush_time());
            if (request_flush)
            {
                if (g_event_log_globals.thread_interface)
                {
                    synchronization_event_set_internal(g_event_log_globals.flush_event);
                }
                else
                {
                    event_logs_flush_cache();
                }
            }
        }
        else
        {
            event_logs_flush_cache();
            assert_tag_debug_untracked_jul_11_2011(300, g_event_log_globals.cache.is_empty());
            for (long log_index = 0; log_index < event_log_count; log_index++)
            {
                e_event_log_index event_log_index = event_log_indices[log_index];
                g_event_log_globals.log_manager.write_to_log(event_log_index, c_event_log_manager::_write_buffer_mode_flush, string);
            }
        }
    }
}

void event_logs_flush(void)
{
    if (event_logs_usable())
    {
        c_event_logs_critical_section critical_section;

        event_logs_flush_cache();
    }
}

long event_logs_build_snapshot_files(long maximum_file_count, c_file_path * out_file_paths)
{
    long file_count = 0;

    assert_tag_debug_untracked_jul_11_2011(332, maximum_file_count>=k_maximum_event_logs);
    assert_tag_debug_untracked_jul_11_2011(333, out_file_paths);
    if (event_logs_usable())
    {
        c_event_logs_critical_section critical_section;

        event_logs_flush_cache();
        g_event_log_globals.log_manager.touch_all_logs();
        g_event_log_globals.log_manager.close_all_logs();
        file_count = g_event_log_globals.log_manager.get_log_paths(maximum_file_count, out_file_paths);
    }
    return file_count;
}

bool event_logs_build_report_file_path(char const * filename, e_report_file_location location, c_file_path * out_path)
{
    bool built = false;

    if (g_event_log_globals.initialized)
    {
        c_event_logs_critical_section critical_section;

        g_event_log_globals.folder_manager.build_report_file_path(filename, location, out_path);
        built = true;
    }
    return built;
}

void event_logs_get_synchronization_objects(s_critical_section * out_critical_section)
{
    assert_tag_debug_untracked_jul_11_2011(375, g_event_log_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(376, out_critical_section);
    *out_critical_section = g_event_log_globals.critical_section;
}

c_event_logs_critical_section::c_event_logs_critical_section(void)
{
    m_entered = false;
    assert_tag_debug_untracked_jul_11_2011(386, g_event_log_globals.initialized);
    if (synchronization_object_group_created(0))
    {
        events_blocking_begin();
        critical_section_enter_internal(g_event_log_globals.critical_section, _critical_section_recursive_0);
        events_blocking_end();
        m_entered = true;
        file_errors_suppress_push();
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(400, g_event_log_globals.thread_interface==NULL);
        initialization_lock_assert_thread_write_valid();
    }
}

c_event_logs_critical_section::~c_event_logs_critical_section(void)
{
    if (m_entered)
    {
        file_errors_suppress_pop();
        critical_section_leave_internal(g_event_log_globals.critical_section, _critical_section_recursive_0);
        m_entered = false;
    }
}

bool event_logs_usable(void)
{
    bool usable = g_event_log_globals.initialized;

    if (g_event_log_globals.thread_interface)
    {
        usable = usable && !g_event_log_globals.thread_interface->is_crashed();
    }
    return usable;
}

void event_logs_flush_cache(void)
{
    unsigned long start_time = system_milliseconds();

    g_event_log_globals.cache.flush();
    if (g_event_log_globals.thread_interface)
    {
        synchronization_event_reset_internal(g_event_log_globals.flush_event);
    }

    unsigned long elapsed_time = system_milliseconds() - start_time;
    if (elapsed_time > 100)
    {
        events_internal_error("events: flush_event_log_cache took %d msecs to flush", elapsed_time);
    }
}

void event_logs_dispose_atexit(void)
{
    if (g_event_log_globals.initialized)
    {
        event_logs_flush_cache();
    }
}

unsigned long event_logs_worker_thread_function(void * thread_parameter)
{
    events_force_emergency_redirection_thread_push();
    thread_set_current_thread_name("EVENT_LOGS");
    assert_tag_debug_untracked_jul_11_2011(474, g_event_log_globals.thread_interface);
    while (!g_event_log_globals.thread_interface->thread_should_exit())
    {
        long const wait_time = 1000;

        if (synchronization_event_wait_timeout_internal(g_event_log_globals.flush_event, wait_time))
        {
            c_event_logs_critical_section critical_section;

            event_logs_flush_cache();
        }
        g_event_log_globals.thread_interface->thread_idle();
        thread_switch();
    }
    events_force_emergency_redirection_thread_pop();
    return 0;
}

bool events_should_force_flush(unsigned long last_flush_time)
{
    bool should_flush = false;

    if (!version_is_tracked_build())
    {
        unsigned long current_time = system_milliseconds();
        unsigned long elapsed_since_flush = current_time - last_flush_time;

        should_flush = elapsed_since_flush > 5000;
    }
    return should_flush;
}

/* ---------- private code */
