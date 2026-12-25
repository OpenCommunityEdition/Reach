#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\system\\system_os_interface_xenon.cpp"

/* ---------- headers */

#include <xtl.h>
#include <stdlib.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\system\system_os_interface_xenon.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void system_register_exit_function(system_function_t const exit_function)
{
}

void system_exit_application(e_application_exit_code exit_code)
{
    if (exit_code == _application_exit_code_halt)
    {
        system_function_t halt_function = system_get_halt_function();
        if (halt_function)
        {
            halt_function();
        }
        else
        {
            system_exit_application(_application_exit_code_failure);
        }
    }
    else
    {
        for (;;)
        {
        }
    }
}

bool system_get_operating_system_version(s_operating_system_version * out_version)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(62, out_version);
    csmemset(out_version, 0, sizeof(*out_version));
    out_version->kernel_version_string.set("UNKNOWN");
    out_version->xtl_version_string.set("UNKNOWN");
    if (XGetSystemVersion(out_version->kernel_version_string.get_buffer(), out_version->kernel_version_string.max_length()))
    {
        long version_number = parse_version_string(out_version->kernel_version_string.get_string());
        if (version_number > 0)
        {
            out_version->kernel_version = version_number;
            success = true;
        }
    }
    if (XDebugGetXTLVersionA(out_version->xtl_version_string.get_buffer(), out_version->xtl_version_string.max_length()))
    {
        long version_number = parse_version_string(out_version->xtl_version_string.get_string());
        if (version_number > 0)
        {
            out_version->xtl_version = version_number;
            success = true;
        }
    }
    return success;
}

long system_execute_command(char const * command)
{
    halt_tag_debug_untracked_jul_11_2011(104, "unreachable");
    return NONE;
}

/* ---------- private code */

long parse_version_string(char const * version_string)
{
    long version_number = 0;
    long start_offset = 0;
    long dot_index = 0;
    long component_index = 0;
    s_static_string<256> string;
    string.set(version_string);
    do
    {
        start_offset = dot_index + 1;
        dot_index = string.next_index_of(".", start_offset);
        component_index++;
    }
    while (component_index < k_version_string_component_count && dot_index != NONE);
    if (dot_index != NONE)
    {
        string.set_length(dot_index);
        version_number = atoi(string.get_string() + start_offset);
    }
    return version_number;
}
