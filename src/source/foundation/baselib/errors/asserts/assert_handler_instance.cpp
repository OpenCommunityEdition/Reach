#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\errors\\asserts\\assert_handler_instance.cpp"
/* ---------- headers */

#include "foundation\baselib\errors\asserts\assert_handler_instance.h"
#include "core\corelib\cseries\asserts\assert_handler.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\config\version.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "foundation\baselib\system\system_os_interface_xenon.h"
#include "foundation\baselib\multithreading\threads\thread_wrappers.h"
#include "baselib\synchronized_value_windows.h"
#include "baselib\system_debugger_xenon.h"

/* ---------- constants */

/* ---------- definitions */

#define assert_event_critical(...) \
    do { \
        static volatile long x_event_category_index = -1; \
        s_event_properties properties = { _event_critical, 0, x_event_category_index }; \
        if (event_query(&properties)) \
        { \
            long event_id = event_process(&properties, __VA_ARGS__); \
            if (properties.category_index == -1) \
            { \
                event_store_category(event_id, &x_event_category_index); \
            } \
        } \
    } while (0)

/* ---------- prototypes */

long assert_tracker_register_assert(char const * expression, long line);
void assert_tracker_log_assert(long assert_index);

/* ---------- globals */

static c_engine_assert_interface * g_engine_assert_interface;
static bool g_force_debugger_always_present;
static bool g_force_debugger_not_present;
static bool g_pass_exceptions_to_os;
static bool g_force_crash_report;
static c_assert_handler_instance g_assert_handler_instance;
static c_interlocked_int32 g_assert_handler_global_entry_gate(0);
static long g_assert_halt_disabled;
static __declspec(thread) bool g_in_assert_handler;

/* ---------- public code */

c_assert_handler_instance::c_assert_handler_instance(void)
{
}

void assert_handler_initialize(c_engine_assert_interface * engine_interface)
{
    g_pass_exceptions_to_os |= (!version_is_tracked_build() && true);
    g_engine_assert_interface = engine_interface;
    c_assert_handler_hook::attach_handler(&g_assert_handler_instance);
}

void assert_handler_force_crash_report(bool force)
{
    g_force_crash_report = force;
}

void assert_handler_force_debugger_not_present(bool force)
{
    g_force_debugger_not_present = force;
    if (force)
    {
        g_force_debugger_always_present = false;
    }
}

void assert_handler_force_debugger_always_present(bool force)
{
    g_force_debugger_always_present = force;
    if (force)
    {
        g_force_debugger_not_present = false;
    }
}

bool assert_handler_should_pass_exceptions_to_os(void)
{
    return g_pass_exceptions_to_os && !assert_is_debugger_present();
}

void assert_handler_dispose(void)
{
    c_assert_handler_hook::detach_handler(&g_assert_handler_instance);
}

long assert_tracker_register_assert(char const * expression, long line)
{
    return -1;
}

void assert_tracker_log_assert(long assert_index)
{
}

/* ---------- private code */

long c_assert_handler_instance::register_tracked_assert(char const * expression, long line)
{
    return assert_tracker_register_assert(expression, line);
}

void c_assert_handler_instance::log_tracked_assert(long assert_index)
{
    assert_tracker_log_assert(assert_index);
}

bool c_assert_handler_instance::debugger_present(void)
{
    bool result = false;
    if (!g_force_debugger_not_present)
    {
        result = g_force_debugger_always_present || system_is_debugger_present();
    }
    return result;
}

bool c_assert_handler_instance::handle_assert(char const * expression, char const * file, long line)
{
    bool result = false;
    if (g_in_assert_handler)
    {
        output_debug("FATAL ERROR: assert fired during assert handling! %s at %s, %d", expression, file, line);
        halt_execution();
    }
    else
    {
        g_in_assert_handler = true;
    }

    {
        long previous = g_assert_handler_global_entry_gate.set_if_equal(1, 0);
        while (previous != 0)
        {
            thread_switch();
            previous = g_assert_handler_global_entry_gate.set_if_equal(1, 0);
        }
    }

    if (assert_is_debugger_present())
    {
    }
    else
    {
        if (g_pass_exceptions_to_os)
        {
            __debugbreak();
        }
        if (g_engine_assert_interface != NULL && g_engine_assert_interface->should_handle_assert())
        {
            g_engine_assert_interface->pre_crash_report(expression, file, line);
            g_assert_handler_global_entry_gate.set(0);
            g_engine_assert_interface->handle_crash(expression, file, line);
            if (!assert_handle("unreachable", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 226))
            {
                if (assert_is_debugger_present())
                {
                    __debugbreak();
                }
                else
                {
                    assert_halt();
                }
            }
        }
    }

    if (!result)
    {
        bool report = (g_force_crash_report || (version_is_tracked_build() && !assert_is_debugger_present())) ? true : false;
        report_assertion(expression, file, line);
        if (g_engine_assert_interface != NULL)
        {
            g_engine_assert_interface->post_report();
        }
        if (report && g_engine_assert_interface != NULL)
        {
            g_engine_assert_interface->post_assert(expression, file, line);
        }
    }

    g_in_assert_handler = false;
    g_assert_handler_global_entry_gate.set(0);
    return result;
}

void c_assert_handler_instance::halt_execution(void)
{
    if (assert_is_debugger_present())
    {
        __debugbreak();
    }
    if (!g_assert_halt_disabled)
    {
        system_exit_application(_application_exit_code_halt);
    }
}

void c_assert_handler_instance::handle_slim_assert_constant(s_slim_assert_info const * info)
{
    if (!handle_assert(info->expression, info->file, info->line))
    {
        halt_execution();
    }
}

void c_assert_handler_instance::handle_slim_assert_dynamic(s_slim_assert_info const * info, c_assert_string const & string)
{
    s_slim_assert_info dynamic_info = *info;
    dynamic_info.expression = string;
    handle_slim_assert_constant(&dynamic_info);
}

void c_assert_handler_instance::report_assertion(char const * expression, char const * file, long line)
{
    s_static_string<1156> message;
    if (!assert_is_debugger_present())
    {
        char const * version = version_get_full_string();
        assert_event_critical("%s", version);
        message.print("version:\r\n%s\r\n", version);
        assert_event_critical("### ASSERTION FAILED: at %s,#%d", file, line);
        message.append_print("halt:\r\n### ASSERTION FAILED:  at %s,#%d\r\n", file, line);
        if (expression != NULL)
        {
            assert_event_critical("  %s", expression);
            message.append_print(" %s\r\n", expression);
        }
    }
    else
    {
        assert_event_critical("%s(%d): ASSERT: %s", file, line, expression ? expression : "");
        message.print("halt:\r\n%s(%d): ASSERT: %s\r\n", file, line, expression ? expression : "");
    }

    if (g_engine_assert_interface != NULL)
    {
        g_engine_assert_interface->report_string(message.get_string());
    }
}
