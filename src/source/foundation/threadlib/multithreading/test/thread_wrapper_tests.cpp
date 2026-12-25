#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\multithreading\\test\\thread_wrapper_tests.cpp"

/* ---------- headers */

#include "foundation\threadlib\multithreading\test\thread_wrapper_tests.h"
#include "baselib\system_processor_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void thread_wrapper_run_unit_tests(void)
{
    thread_wrapper_test_set_affinity();
}

/* ---------- private code */

void thread_wrapper_test_set_affinity(void)
{
    thread_wrapper_test_affinity_single_thread();
    thread_wrapper_test_affinity_multiple_threads();
    thread_wrapper_test_affinity_thread_crew();
    thread_wrapper_test_affinity_suspension_thread_crew();
}

void thread_wrapper_test_affinity_single_thread(void)
{
    long test_thread_count = system_processor_get_logical_count();
    for (long affinity_index = 0; affinity_index < test_thread_count; affinity_index++)
    {
        c_synchronized_int32 actual_affinity;
        e_thread_xenon_processor processor_affinity = thread_wrapper_build_affinity(affinity_index);
        c_thread_platform_flags flags;
        s_thread_platform_parameters parameters(0, _thread_priority_normal, processor_affinity, flags);
        c_thread_wrapper thread_wrapper;
        thread_wrapper.setup(thread_wrapper_test_affinity_function, &actual_affinity);
        thread_wrapper.set_name("Test");
        thread_wrapper.start_with_parameters(&parameters);
        thread_wrapper.wait();
        thread_wrapper_validate_affinity(actual_affinity.peek(), processor_affinity);
    }
}

unsigned long thread_wrapper_test_affinity_function(void * parameter)
{
    c_synchronized_int32 * output_affinity = static_cast<c_synchronized_int32 *>(parameter);
    e_thread_xenon_processor xenon_processor = thread_get_current_thread_xenon_processor();
    output_affinity->set(xenon_processor);
    return 0;
}

e_thread_xenon_processor thread_wrapper_build_affinity(long processor_index)
{
    e_thread_xenon_processor processor_affinity = static_cast<e_thread_xenon_processor>(processor_index);
    return processor_affinity;
}

void thread_wrapper_validate_affinity(long processor_affinity, e_thread_xenon_processor expected_processor_affinity)
{
    assert_tag_debug_untracked_jul_11_2011(90, expected_processor_affinity==static_cast<e_thread_xenon_processor>(processor_affinity));
}

void thread_wrapper_test_affinity_multiple_threads(void)
{
    const long k_affinity_count = 64;
    long test_thread_count = system_processor_get_logical_count();
    c_synchronized_int32 affinities[k_affinity_count];
    c_thread_wrapper threads[k_affinity_count];
    long thread_indices[k_affinity_count];
    c_thread_base::allocate_thread_indices(test_thread_count, thread_indices);
    for (long thread_index = 0; thread_index < test_thread_count; thread_index++)
    {
        c_thread_platform_flags flags;
        e_thread_xenon_processor affinity = thread_wrapper_build_affinity(thread_index);
        flags.set(_thread_platform_start_suspended_bit, true);
        s_thread_platform_parameters parameters(0, _thread_priority_normal, affinity, flags);
        threads[thread_index].setup_with_thread_index(thread_wrapper_test_affinity_function, &affinities[thread_index], thread_indices[thread_index]);
        threads[thread_index].set_name("Test");
        threads[thread_index].start_with_parameters(&parameters);
    }
    for (long thread_index = 0; thread_index < test_thread_count; thread_index++)
    {
        threads[thread_index].resume();
    }
    for (long thread_index = 0; thread_index < test_thread_count; thread_index++)
    {
        threads[thread_index].wait();
    }
    for (long affinity_index = 0; affinity_index < test_thread_count; affinity_index++)
    {
        thread_wrapper_validate_affinity(affinities[affinity_index].peek(), thread_wrapper_build_affinity(affinity_index));
    }
}

void thread_wrapper_test_affinity_thread_crew(void)
{
    const long k_affinity_count = 64;
    long test_thread_count = system_processor_get_logical_count();
    s_thread_platform_parameters affinity_parameters[k_affinity_count];
    c_synchronized_int32 affinities[k_affinity_count];
    c_thread_crew thread_crew;
    for (long affinity_index = 0; affinity_index < test_thread_count; affinity_index++)
    {
        affinity_parameters[affinity_index].xenon_processor = thread_wrapper_build_affinity(affinity_index);
    }
    thread_crew.setup_array("test", test_thread_count, thread_wrapper_test_affinity_function, affinities, sizeof(affinities[0]));
    thread_crew.start_with_parameters(affinity_parameters, test_thread_count);
    thread_crew.wait();
    for (long affinity_index = 0; affinity_index < test_thread_count; affinity_index++)
    {
        thread_wrapper_validate_affinity(affinities[affinity_index].peek(), thread_wrapper_build_affinity(affinity_index));
    }
}

void thread_wrapper_test_affinity_suspension_thread_crew(void)
{
    const long k_affinity_count = 64;
    long test_thread_count = system_processor_get_logical_count();
    s_thread_platform_parameters affinity_parameters[k_affinity_count];
    c_synchronized_int32 affinities[k_affinity_count];
    c_thread_crew thread_crew;
    for (long affinity_index = 0; affinity_index < test_thread_count; affinity_index++)
    {
        affinity_parameters[affinity_index].flags.set(_thread_platform_start_suspended_bit, true);
        affinity_parameters[affinity_index].xenon_processor = thread_wrapper_build_affinity(affinity_index);
    }
    for (long affinity_index = 0; affinity_index < test_thread_count; affinity_index++)
    {
        affinities[affinity_index].set(NONE);
    }
    thread_crew.setup_array("test", test_thread_count, thread_wrapper_test_affinity_function, affinities, sizeof(affinities[0]));
    thread_crew.start_with_parameters(affinity_parameters, test_thread_count);
    for (long affinity_index = 0; affinity_index < test_thread_count; affinity_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(225, affinities[affinity_index].peek()==NONE);
    }
    thread_crew.resume();
    thread_crew.wait();
    for (long affinity_index = 0; affinity_index < test_thread_count; affinity_index++)
    {
        thread_wrapper_validate_affinity(affinities[affinity_index].peek(), thread_wrapper_build_affinity(affinity_index));
    }
}
