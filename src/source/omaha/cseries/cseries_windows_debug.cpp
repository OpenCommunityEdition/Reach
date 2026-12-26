/* ---------- headers */

#include "omaha\cseries\cseries_windows_debug.h"

#include <float.h>
#include <string.h>
#include <xbdm.h>

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\files\file_location_manager.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\minidump_writer.h"
#include "omaha\cseries\stack_walk_windows.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main.h"
#include "omaha\main\main_render.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static char const * exception_code_get_string(unsigned long exception_code);
static void warn_user_and_create_minidump(unsigned long exception_code, s_exception_information const * exception_information);

/* ---------- globals */

char const *const k_screenshot_file = "crash_screenshot.dds";
static bool g_minidump_created;
bool g_set_always_a_debugger_present;
bool g_set_never_a_debugger_present;
unsigned long g_exception_time;
s_exception_information g_exception_information;
c_synchronized_int32 g_exception_caching_in_progress(0);
c_synchronized_int32 g_exception_ready;

/* ---------- public code */

bool has_cached_exception(void)
{
    bool result = g_exception_ready.peek() != 0;
    return result;
}

void cache_exception_information(s_exception_pointers * exception_information)
{
    long previous_setting = g_exception_caching_in_progress.set(1);
    if (!previous_setting && !has_cached_exception())
    {
        system_build_exception_information(exception_information, &g_exception_information);
        g_exception_time = system_milliseconds();
        g_exception_ready = true;
    }
}

s_exception_information * get_cached_exception_information(void)
{
    return &g_exception_information;
}

long generic_exception_filter(unsigned long not_used_exception_code, _EXCEPTION_POINTERS * input_exception_information)
{
    cache_exception_information(reinterpret_cast<s_exception_pointers *>(input_exception_information));
    return exceptions_update();
}

long exceptions_update(void)
{
    long result = EXCEPTION_CONTINUE_SEARCH;
    if (has_cached_exception())
    {
        main_loop_pregame_disable_push();

        s_exception_information * info = &g_exception_information;
        unsigned long code = info->ExceptionCode;
        char const * exception_code_string = exception_code_get_string(code);

        if (g_catch_exceptions)
        {
            if (code != k_fake_exception_code)
            {
                long const k_version_string_max_length = 128;
                long const k_halt_code_max_length = 900;
                long const k_slack = 128;
                c_static_string<k_halt_code_max_length + k_version_string_max_length + k_slack> halt_info;
                char const * thread_name = get_thread_name_from_thread_id(info->thread_id);
                long thread_id = static_cast<long>(info->thread_id);

                _clearfp();
                events_flush();
                release_locks_safe_for_crash_release();
                crash_report_folder_create_if_not_present();

                generate_event(_event_message, "crash: ");
                generate_event(_event_message, "crash: FATAL ERROR ENCOUNTERED");
                stack_walk_with_context(NULL, 0, &info->context);
                generate_event(_event_message, "crash: ");
                generate_event(_event_message, "crash: ");

                unsigned long exception_address = reinterpret_cast<unsigned long>(info->ExceptionAddress);
                char const * exception_location = symbol_name_from_address(exception_address, NULL, NULL);

                generate_event(_event_message, "crash: %s", version_get_full_string());
                halt_info.print("version:\r\n%s\r\n", version_get_full_string());

                generate_event(_event_message, "crash:   thread information: thread_name: %s thread_id: %08lx", thread_name, thread_id);
                halt_info.append_print("thread information:\r\n thread_name: %s, thread_id: %08lx\r\n", thread_name, thread_id);

                if (code == 'asrt' && info->NumberParameters >= 4)
                {
                    char const * information = reinterpret_cast<char const *>(info->ExceptionInformation[0]);
                    char const * file = reinterpret_cast<char const *>(info->ExceptionInformation[1]);
                    long line = static_cast<long>(info->ExceptionInformation[2]);
                    bool fatal = info->ExceptionInformation[3] != 0;

                    generate_event(_event_message, "crash: %s at %s,#%d", fatal ? "### ASSERTION FAILED: " : "### RUNTIME WARNING: ", file, line);
                    halt_info.append_print("halt:\r\n%s at %s,#%d\r\n", fatal ? "### ASSERTION FAILED: " : "### RUNTIME WARNING: ", file, line);

                    if (information != NULL)
                    {
                        generate_event(_event_message, "crash:   %s", information);
                        halt_info.append_print("halt information:\r\n  %s\r\n", information);
                    }
                }
                else
                {
                    if (exception_code_string != NULL)
                    {
                        generate_event(_event_message, "crash: ### RUNTIME ERROR: %s at %08lX", exception_code_string, exception_address);
                        generate_event(_event_message, "crash:   (%s)", exception_location);
                        halt_info.append_print("halt:\r\n### RUNTIME ERROR: %s at %08lX\r\n", exception_code_string, exception_address);
                        halt_info.append_print("halt information:\r\n  (%s)\r\n", exception_location);
                    }
                    else
                    {
                        generate_event(_event_message, "crash: ### RUNTIME ERROR: UNKNOWN EXCEPTION %08lX at %08lX", code, exception_address);
                        generate_event(_event_message, "crash:   (%s)", exception_location);
                        halt_info.append_print("halt:\r\n### RUNTIME ERROR: UNKNOWN EXCEPTION %08lX at %08lX\r\n", code, exception_address);
                        halt_info.append_print("halt information:\r\n  (%s)\r\n", exception_location);
                    }

                    switch (code)
                    {
                    case EXCEPTION_ACCESS_VIOLATION:
                        if (info->NumberParameters >= 2)
                        {
                            generate_event(
                                _event_message,
                                "crash:   tried to %s address %08lx",
                                info->ExceptionInformation[0] == 0 ? "read" : "write",
                                info->ExceptionInformation[1]);
                            halt_info.append_print(
                                "crash:   tried to %s address %08lx\r\n",
                                info->ExceptionInformation[0] == 0 ? "read" : "write",
                                info->ExceptionInformation[1]);
                        }
                        break;
                    case VcppException(ERROR_SEVERITY_ERROR, ERROR_MOD_NOT_FOUND):
                        if (info->NumberParameters >= 1)
                        {
                            s_delay_load_info const * delay_load_info = reinterpret_cast<s_delay_load_info const *>(info->ExceptionInformation[0]);
                            generate_event(_event_message, "crash:   tried to load %s", delay_load_info->dll_name);
                            halt_info.append_print("  tried to load %s\r\n", delay_load_info->dll_name);
                        }
                        break;
                    }
                }

                main_write_stack_to_crash_info_status_file(halt_info, &info->context);
                call_fatal_error_callbacks();

                if (version_is_tracked_build() || g_force_upload_even_if_untracked)
                {
                    c_crash_report_output_path crash_output_path;
                    bool downsample_screenshot = false;
                    rasterizer_dump_display_to_dds(crash_output_path.get_path(k_screenshot_file), downsample_screenshot);
                    warn_user_and_create_minidump(code, &g_exception_information);
                }

                if (assert_handler_should_pass_exceptions_to_os())
                {
                    result = EXCEPTION_CONTINUE_SEARCH;
                }
                else
                {
                    if (!assert_is_debugger_present())
                    {
                        main_halt_and_catch_fire();
                    }
                    else
                    {
                        __debugbreak();
                    }

                    result = assert_is_debugger_present() ? EXCEPTION_CONTINUE_EXECUTION : EXCEPTION_EXECUTE_HANDLER;
                }
            }
            else
            {
                if (version_is_tracked_build() || g_force_upload_even_if_untracked)
                {
                    c_crash_report_output_path crash_output_path;
                    release_locks_safe_for_crash_release();
                    bool downsample_screenshot = false;
                    rasterizer_dump_display_to_dds(crash_output_path.get_path(k_screenshot_file), downsample_screenshot);
                    warn_user_and_create_minidump(code, &g_exception_information);
                }
                result = EXCEPTION_CONTINUE_EXECUTION;
            }
        }
        else
        {
            result = EXCEPTION_CONTINUE_SEARCH;
        }

        g_exception_ready = false;
        main_loop_pregame_disable_pop();
    }
    else
    {
        result = EXCEPTION_CONTINUE_SEARCH;
    }

    return result;
}

void build_error_report_progress_string(char * buffer, long buffer_capacity, char const * status_string)
{
    if (buffer != NULL && buffer_capacity > 0)
    {
        events_get_recent(32, buffer_capacity, buffer);
        csstrnzcat(buffer, status_string, buffer_capacity);
    }
}

void crash_uploading_render_pregame_safe(char const * progress_string, e_main_pregame_frame frame)
{
    if (progress_string != NULL)
    {
#line 497
        c_wait_for_render_thread wait_for_render_thread("C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\cseries_windows_debug.cpp", 497);
        if (c_rasterizer::get_device() != NULL)
        {
            main_render_pregame(frame, progress_string);
            c_rasterizer::end_frame();
        }
    }
}

bool is_debugger_present_internal(void)
{
    bool debugger_present = g_set_always_a_debugger_present;
    if (DmIsDebuggerPresent())
    {
        debugger_present = true;
    }
    if (g_set_never_a_debugger_present)
    {
        debugger_present = false;
    }
    return debugger_present;
}

bool debug_get_binary_filename(c_static_string<260> * out_filename)
{
    bool success = false;
    if (out_filename != NULL)
    {
        char const * target_application = version_get_target_application();
        char const * executable_name = version_get_project_executable_name();
        char const * k_separator = "_";
        if (strcmp(target_application, "blam") == 0)
        {
            target_application = executable_name;
        }
        out_filename->print(target_application);
        out_filename->append(k_separator);
        out_filename->append(version_get_target_variant());
        out_filename->append(k_separator);
        out_filename->append(version_get_target_configuration());
        success = true;
    }
    return success;
}

void crash_report_folder_create_if_not_present(void)
{
    c_crash_report_output_path crash_report_path;
    s_file_reference file_reference;
    c_static_string<260> path;
    path.print("%s%s", crash_report_path.get_root(), crash_report_path.get_crash_folder_name());
    if (file_reference_create_from_path(&file_reference, path.get_string(), true) != NULL && !file_exists(&file_reference))
    {
        file_create_parent_directories_if_not_present(&file_reference);
        file_create(&file_reference);
    }
}

void crash_report_folder_cleanup(void)
{
}

void error_report_think_of_the_kittens(char * buffer, long buffer_capacity)
{
    __int64 time_seconds = system_seconds_since_1970();
    if (time_seconds & 1)
    {
        csstrnzcat(buffer, "\r\n\r\nDO NOT REBOOT YOUR CONSOLE\r\nWE NEED THE CRASH LOGS!!!!", buffer_capacity);
    }
    else
    {
        csstrnzcat(buffer, "\r\n\r\nWE NEED THE CRASH LOGS!!!!\r\nDO NOT REBOOT YOUR CONSOLE", buffer_capacity);
    }
}

c_debug_output_path::c_debug_output_path(void)
{
    m_root.clear();
    m_path.clear();
}

char const * c_debug_output_path::get_root(void)
{
    build_root_if_necessary();
    return m_root.get_string();
}

char const * c_debug_output_path::get_path(char const * file_name)
{
    m_path.print("%s%s", get_root(), file_name);
    return m_path.get_string();
}

void c_debug_output_path::build_root_if_necessary(void)
{
    if (m_root.is_empty())
    {
        m_root.set(file_location_get_root_absolute_path(static_cast<e_file_location>(0)));
    }
}

c_static_string<260> make_debug_path(char const * path)
{
    c_static_string<260> result;
    if (strstr(path, ":\\") == NULL)
    {
        result.set(file_location_get_root_absolute_path(static_cast<e_file_location>(0)));
    }
    result.append(path);
    return result;
}

c_crash_report_output_path::c_crash_report_output_path(void)
{
    m_root.clear();
    m_path.clear();
    m_crash_folder_name.clear();

    c_debug_output_path debug_path;
    m_root.set(debug_path.get_root());
}

char const * c_crash_report_output_path::get_path(char const * file_name)
{
    m_path.print("%s%s%s", m_root.get_string(), m_crash_folder_name.get_string(), file_name);
    return m_path.get_string();
}

char const * c_crash_report_output_path::get_root(void)
{
    return m_root.get_string();
}

char const * c_crash_report_output_path::get_crash_folder_name(void)
{
    return m_crash_folder_name.get_string();
}

/* ---------- private code */

static char const * exception_code_get_string(unsigned long exception_code)
{
    char const * exception_code_string = NULL;
    switch (exception_code)
    {
    case EXCEPTION_ACCESS_VIOLATION:
        exception_code_string = "EXCEPTION_ACCESS_VIOLATION";
        break;
    case EXCEPTION_BREAKPOINT:
        exception_code_string = "EXCEPTION_BREAKPOINT";
        break;
    case EXCEPTION_DATATYPE_MISALIGNMENT:
        exception_code_string = "EXCEPTION_DATATYPE_MISALIGNMENT";
        break;
    case EXCEPTION_SINGLE_STEP:
        exception_code_string = "EXCEPTION_SINGLE_STEP";
        break;
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
        exception_code_string = "EXCEPTION_ARRAY_BOUNDS_EXCEEDED";
        break;
    case EXCEPTION_FLT_DENORMAL_OPERAND:
        exception_code_string = "EXCEPTION_FLT_DENORMAL_OPERAND";
        break;
    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
        exception_code_string = "EXCEPTION_FLT_DIVIDE_BY_ZERO";
        break;
    case EXCEPTION_FLT_INEXACT_RESULT:
        exception_code_string = "EXCEPTION_FLT_INEXACT_RESULT";
        break;
    case EXCEPTION_FLT_INVALID_OPERATION:
        exception_code_string = "EXCEPTION_FLT_INVALID_OPERATION";
        break;
    case EXCEPTION_FLT_OVERFLOW:
        exception_code_string = "EXCEPTION_FLT_OVERFLOW";
        break;
    case EXCEPTION_FLT_STACK_CHECK:
        exception_code_string = "EXCEPTION_FLT_STACK_CHECK";
        break;
    case EXCEPTION_FLT_UNDERFLOW:
        exception_code_string = "EXCEPTION_FLT_UNDERFLOW";
        break;
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
        exception_code_string = "EXCEPTION_INT_DIVIDE_BY_ZERO";
        break;
    case EXCEPTION_INT_OVERFLOW:
        exception_code_string = "EXCEPTION_INT_OVERFLOW";
        break;
    case EXCEPTION_PRIV_INSTRUCTION:
        exception_code_string = "EXCEPTION_PRIV_INSTRUCTION";
        break;
    case EXCEPTION_NONCONTINUABLE_EXCEPTION:
        exception_code_string = "EXCEPTION_NONCONTINUABLE_EXCEPTION";
        break;
    case EXCEPTION_ILLEGAL_INSTRUCTION:
        exception_code_string = "EXCEPTION_ILLEGAL_INSTRUCTION";
        break;
    case STATUS_FLOAT_MULTIPLE_FAULTS:
        exception_code_string = "STATUS_FLOAT_MULTIPLE_FAULTS";
        break;
    case STATUS_FLOAT_MULTIPLE_TRAPS:
        exception_code_string = "STATUS_FLOAT_MULTIPLE_TRAPS";
        break;
    case VcppException(ERROR_SEVERITY_ERROR, ERROR_MOD_NOT_FOUND):
        exception_code_string = "VCPPEXCEPTION_MODULE_NOT_FOUND";
        break;
    case VcppException(ERROR_SEVERITY_ERROR, ERROR_PROC_NOT_FOUND):
        exception_code_string = "VCPPEXCEPTION_PROC_NOT_FOUND";
        break;
    }
    return exception_code_string;
}

static void warn_user_and_create_minidump(unsigned long exception_code, s_exception_information const * exception_information)
{
    if (!g_minidump_created)
    {
        s_file_reference minidump_file = { 0 };
        char progress_string[0x6000] = { 0 };
        bool display_ui = network_configuration_display_crash_handling_ui() || g_minidump_always_force_regular_minidumps_with_ui;
        c_crash_report_output_path output_path;

        g_minidump_created = true;
        if (file_reference_create_from_path(&minidump_file, output_path.get_path(k_crash_minidump_file_path), false) != NULL && file_exists(&minidump_file))
        {
            file_delete(&minidump_file);
        }

        if (display_ui)
        {
            build_error_report_progress_string(progress_string, sizeof(progress_string), "\r\nbuilding crash report, please wait...");
            crash_uploading_render_pregame_safe(progress_string, _main_pregame_frame_crash_uploading);
        }

        input_clear_all_rumblers();

        if (!g_fake_minidump_creation)
        {
            e_minidump_generation generation_type = network_configuration_get_minidump_generation_type();
            if (generation_type != _minidump_generation_none || g_minidump_always_force_regular_minidumps_with_ui)
            {
                long flags = 0;
                SET_FLAG(flags, 1, generation_type == _minidump_generation_full);
                SET_FLAG(flags, 0, generation_type == _minidump_generation_mini);
                SET_FLAG(flags, 2, display_ui);
                minidump_from_exception(flags, output_path.get_path(k_crash_minidump_file_path), exception_code, exception_information, true);
            }
        }

        if (display_ui)
        {
            build_error_report_progress_string(progress_string, sizeof(progress_string), "\r\nCompressing crash report, please wait...");
            crash_uploading_render_pregame_safe(progress_string, _main_pregame_frame_crash_uploading);
        }
    }
}
