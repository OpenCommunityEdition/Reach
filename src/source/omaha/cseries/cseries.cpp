/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_core.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\memory\base\base_memory_windows.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\cseries\stack_walk_windows.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\crc.h"
#include "omaha\multithreading\threads.h"

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\cseries.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cseries_engine_assert_interface g_cseries_engine_assert_interface;
static c_cseries_base_allocation g_cseries_base_allocation_instance;

/* ---------- public code */

void cseries_core_initialize(void)
{
    halt_function_initialize();
    assert_handler_initialize(&g_cseries_engine_assert_interface);
}

void cseries_foundation_initialize(void)
{
    initialization_lock_startup_begin();
    initialization_lock_thread_begin();
    initialize_performance_counters();
    synchronization_manager_initialize(&g_cseries_base_allocation_instance);
    initialize_thread_management();
    initialize_synchronization_objects();
    debug_memory_manager_initialize(debug_memory_checksum_buffer, debug_memory_local_random);
    physical_memory_register_allocation();
    profiler_initialize_system();
}

void cseries_foundation_dispose(void)
{
    debug_memory_begin_exit();
    events_dispose();
    destroy_thread_management();
    destroy_synchronization_objects();
}

void cseries_core_dispose(void)
{
    assert_handler_dispose();
    halt_function_dispose();
}

void halt_function_initialize(void)
{
    if (!g_managed_dll)
    {
        system_register_halt_function(main_halt_and_catch_fire);
    }
}

void halt_function_dispose(void)
{
    if (!g_managed_dll)
    {
        system_register_halt_function(NULL);
    }
}

long assert_stack_walk_exception_filter(unsigned long exception_code, _EXCEPTION_POINTERS * exception_information)
{
    long result = EXCEPTION_CONTINUE_SEARCH;
    if (exception_information != NULL && exception_information->ExceptionRecord != NULL)
    {
        EXCEPTION_POINTERS fake_exception_pointers;
        EXCEPTION_RECORD fake_exception_record;

        fake_exception_pointers = *exception_information;
        fake_exception_record = *exception_information->ExceptionRecord;
        fake_exception_record.ExceptionCode = k_assert_stack_walk_exception_code;
        fake_exception_pointers.ExceptionRecord = &fake_exception_record;
        generic_exception_filter(k_assert_stack_walk_exception_code, &fake_exception_pointers);

        result = EXCEPTION_EXECUTE_HANDLER;
    }
    else
    {
        result = generic_exception_filter(exception_code, exception_information);
    }

    return result;
}

bool c_cseries_engine_assert_interface::thread_manager_handle_assertion_via_exception(void)
{
    return !is_main_thread();
}

void c_cseries_engine_assert_interface::thread_manager_post_assertion(char const * information, char const * file, long line)
{
    s_thread_assert_arguments arguments;
    memset(&arguments, 0, sizeof(arguments));
    arguments.information = information;
    arguments.file = file;
    arguments.line = line;
    arguments.fatal = 1;
    post_thread_assert_arguments(&arguments);
}

void c_cseries_engine_assert_interface::call_fatal_error_callbacks(void)
{
    ::call_fatal_error_callbacks();
}

void c_cseries_engine_assert_interface::generate_stack_walk(char const * information)
{
    long const levels_to_ignore = 3;
    stack_walk(static_cast<short>(levels_to_ignore));
    main_write_stack_to_crash_info_status_file(information, NULL);
}

void c_cseries_engine_assert_interface::raise_exception_unhandled(char const * information, char const * file, long line)
{
    if (g_managed_dll)
    {
        raise_managed_dll_exception_immediate(information, file, line, _crash_type_assertion);
    }
    else
    {
        raise_unmanaged_exception_immediate(information, file, line);
    }
}

void raise_managed_dll_exception_immediate(char const * information, char const * file, long line, e_crash_type crash_type)
{
    UNREFERENCED_PARAMETER(information);
    UNREFERENCED_PARAMETER(file);
    UNREFERENCED_PARAMETER(line);
    UNREFERENCED_PARAMETER(crash_type);
    halt_tag_debug_untracked_jul_11_2011(412, "unreachable");
}

void raise_unmanaged_exception_immediate(char const * information, char const * file, long line)
{
    UNREFERENCED_PARAMETER(information);
    UNREFERENCED_PARAMETER(file);
    UNREFERENCED_PARAMETER(line);
    // Trigger the access violation caught by raise_exception_handled.
    *static_cast<char const **>(NULL) =
        "There once was a man from Bungie...... Nothing rhymes with Bungie."
        "This is the worst possible way we can emulate a stupid !@#$%^& OS exception. "
        "And it's not our fault. And that makes it suck even more.I are sad.";
}

void c_cseries_engine_assert_interface::raise_exception_handled(char const * information, char const * file, long line)
{
    __try
    {
        raise_exception_unhandled(information, file, line);
    }
    __except (assert_stack_walk_exception_filter(k_assert_stack_walk_exception_code, GetExceptionInformation()))
    {
    }
}

unsigned long debug_memory_checksum_buffer(void const * buffer, unsigned int size)
{
    unsigned long crc = crc_new();
    crc = crc_checksum_buffer(crc, buffer, size);
    return crc;
}

unsigned short debug_memory_local_random(void)
{
    return _random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1033);
}

void * c_cseries_base_allocation::allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name)
{
    UNREFERENCED_PARAMETER(file);
    UNREFERENCED_PARAMETER(line);
    UNREFERENCED_PARAMETER(group);
    UNREFERENCED_PARAMETER(type);
    UNREFERENCED_PARAMETER(name);
    return base_malloc(size);
}

void c_cseries_base_allocation::deallocate(void * ptr, char const * file, long line)
{
    UNREFERENCED_PARAMETER(file);
    UNREFERENCED_PARAMETER(line);
    base_free(ptr);
}

/* ---------- private code */
