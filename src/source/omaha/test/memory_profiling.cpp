#include "omaha\test\memory_profiling.h"

#include <string.h>
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\rockall_allocator.h"
#include "omaha\memory\rockall_heap.h"
#include "omaha\profiler\profiler_stopwatch.h"
#include "omaha\tag_files\files.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\memory_profiling.cpp"

long const k_maximum_allocation_count = 102400;

extern void set_random_seed(unsigned long seed);
extern float _real_random(unsigned long * seed, char const * purpose, char const * file, unsigned long line);
extern void output_message(char const * format, ...);
extern c_allocation_interface * get_user_interface_allocation(void);
extern c_allocation_interface * get_overlapped_allocation(void);
extern class c_fixed_memory_rockall_heap * get_networking_rockall_heap(void);

char const * k_result_header_format_string = "Allocations: %d, Size range: %d-%d, Random seed: %d";
char const * k_results_format_string = "%s: %f sec";
char const * k_base_allocation_name = "c_base_allocation";
char const * k_normal_allocation_name = "c_normal_allocation";
char const * k_user_interface_allocation_name = "c_user_interface_allocation";
char const * k_overlapped_allocation_name = "c_overlapped_allocation";
char const * k_rockall_allocation_name = "c_rockall_allocator with c_fixed_memory_rockall_heap";
char const * k_report_separator = "*************************************************************";

void test_memory_allocators_internal(long allocation_count, short minimum_size, short maximum_size, short deallocation_percentage, long random_seed, char const * filename);
float performance_test_for_allocator(c_allocation_interface * allocator, long allocation_count, short minimum_size, short maximum_size, short deallocation_percentage, long random_seed);

void test_memory_allocators(long allocation_count, short minimum_size, short maximum_size, short deallocation_percentage, long random_seed)
{
    test_memory_allocators_internal(allocation_count, minimum_size, maximum_size, deallocation_percentage, random_seed, NULL);
}

void test_memory_allocators_dump_to_file(long allocation_count, short minimum_size, short maximum_size, short deallocation_percentage, long random_seed, char const * filename)
{
    test_memory_allocators_internal(allocation_count, minimum_size, maximum_size, deallocation_percentage, random_seed, filename);
}

void test_memory_allocators_internal(long allocation_count, short minimum_size, short maximum_size, short deallocation_percentage, long random_seed, char const * filename)
{
    float duration = 0.0f;
    char results_buffer[1024] = { 0 };
    char result_line[1024] = { 0 };
    c_fixed_memory_rockall_heap * networking_heap = NULL;
    c_allocation_interface * user_interface_allocation = NULL;
    c_allocation_interface * overlapped_allocation = NULL;

    if (allocation_count <= 0 || allocation_count > k_maximum_allocation_count)
    {
        generate_event(_event_warning, "allocation count should be between 0 and %i", k_maximum_allocation_count);
        return;
    }
    else if (minimum_size > maximum_size)
    {
        generate_event(_event_warning, "lower bound is greater than higher bound for size range");
        return;
    }
    else if (deallocation_percentage < 0 || deallocation_percentage > 100)
    {
        generate_event(_event_warning, "deallocation percentage should be between 0 and %i", 100);
        return;
    }
    else
    {
        csnzprintf(results_buffer, sizeof(results_buffer), k_result_header_format_string, allocation_count, minimum_size, maximum_size, random_seed);
        output_message(results_buffer);
        csstrnzcat(results_buffer, "\r\n", sizeof(results_buffer));

        if (g_base_allocation)
        {
            duration = performance_test_for_allocator(g_base_allocation, allocation_count, minimum_size, maximum_size, deallocation_percentage, random_seed);
            csnzprintf(result_line, sizeof(result_line), k_results_format_string, k_base_allocation_name, duration);
            csstrnzcat(results_buffer, result_line, sizeof(results_buffer));
            output_message(result_line);
            csstrnzcat(results_buffer, "\r\n", sizeof(results_buffer));
        }
        else
        {
            generate_event(_event_warning, "could not do performance tests for g_base_allocation, is NULL");
        }

        if (g_heap_allocation)
        {
            duration = performance_test_for_allocator(g_heap_allocation, allocation_count, minimum_size, maximum_size, deallocation_percentage, random_seed);
            csnzprintf(result_line, sizeof(result_line), k_results_format_string, k_normal_allocation_name, duration);
            csstrnzcat(results_buffer, result_line, sizeof(results_buffer));
            output_message(result_line);
            csstrnzcat(results_buffer, "\r\n", sizeof(results_buffer));
        }
        else
        {
            generate_event(_event_warning, "could not do performance tests for g_normal_allocation, is NULL");
        }

        user_interface_allocation = get_user_interface_allocation();
        if (user_interface_allocation)
        {
            duration = performance_test_for_allocator(user_interface_allocation, allocation_count, minimum_size, maximum_size, deallocation_percentage, random_seed);
            csnzprintf(result_line, sizeof(result_line), k_results_format_string, k_user_interface_allocation_name, duration);
            csstrnzcat(results_buffer, result_line, sizeof(results_buffer));
            output_message(result_line);
            csstrnzcat(results_buffer, "\r\n", sizeof(results_buffer));
        }
        else
        {
            generate_event(_event_warning, "could not do performance tests for user_interface_allocation, is NULL");
        }

        overlapped_allocation = get_overlapped_allocation();
        if (overlapped_allocation)
        {
            duration = performance_test_for_allocator(overlapped_allocation, allocation_count, minimum_size, maximum_size, deallocation_percentage, random_seed);
            csnzprintf(result_line, sizeof(result_line), k_results_format_string, k_overlapped_allocation_name, duration);
            csstrnzcat(results_buffer, result_line, sizeof(results_buffer));
            output_message(result_line);
            csstrnzcat(results_buffer, "\r\n", sizeof(results_buffer));
        }
        else
        {
            generate_event(_event_warning, "could not do performance tests for overlapped_allocation, is NULL");
        }

        networking_heap = get_networking_rockall_heap();
        if (networking_heap)
        {
            c_rockall_allocator allocator(reinterpret_cast<c_rockall_heap *>(networking_heap));
            duration = performance_test_for_allocator(&allocator, allocation_count, minimum_size, maximum_size, deallocation_percentage, random_seed);
            csnzprintf(result_line, sizeof(result_line), k_results_format_string, k_rockall_allocation_name, duration);
            csstrnzcat(results_buffer, result_line, sizeof(results_buffer));
            output_message(result_line);
            csstrnzcat(results_buffer, "\r\n", sizeof(results_buffer));
        }
        else
        {
            generate_event(_event_warning, "could not do performance tests for rockall_heap, is NULL");
        }

        if (filename)
        {
            unsigned long open_error = 0;
            unsigned long open_flags = 2;
            bool success = true;
            s_file_reference file_reference;

            file_reference_create_from_path(&file_reference, filename, false);
            if (!file_exists(&file_reference))
            {
                success = file_create(&file_reference);
                if (!success)
                {
                    generate_event(_event_warning, "could not create file to dump memory test results");
                }
            }
            else
            {
                open_flags |= 4;
            }

            success = success && file_open(&file_reference, open_flags, &open_error);
            if (success)
            {
                file_write(&file_reference, strlen(results_buffer), results_buffer);
                file_write(&file_reference, strlen("\r\n"), "\r\n");
                file_write(&file_reference, strlen(k_report_separator), k_report_separator);
                file_write(&file_reference, strlen("\r\n"), "\r\n");
                file_close(&file_reference);
            }
            else
            {
                generate_event(_event_warning, "could not open the file to dump memory test results");
            }
        }
    }
}

float performance_test_for_allocator(c_allocation_interface * allocator, long allocation_count, short minimum_size, short maximum_size, short deallocation_percentage, long random_seed)
{
    long index = 0;
    long allocation = 0;
    float elapsed_time = 0.0f;
    c_static_stack<void *, k_maximum_allocation_count> allocation_stack;
    void * ptr = NULL;
    long bytes = 0;
    bool allocation_success = true;
    c_stop_watch stop_watch;
    stop_watch.hold();

    if (allocation_count <= 0 || allocation_count > k_maximum_allocation_count)
    {
        generate_event(_event_warning, "allocation count should be between 0 and %i", k_maximum_allocation_count);
    }
    else if (minimum_size > maximum_size)
    {
        generate_event(_event_warning, "lower bound is greater than higher bound for size range");
    }
    else if (deallocation_percentage < 0 || deallocation_percentage > 100)
    {
        generate_event(_event_warning, "deallocation percentage should be between 0 and %i", 100);
    }
    else
    {
        set_random_seed(random_seed);
        index = 0;
        allocation_success = true;
        while (allocation_success && index < allocation_count)
        {
            bytes = _random_range(get_random_seed_address(), "tests for memory allocation",
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 147, minimum_size, maximum_size + 1);
            stop_watch.start();
            ptr = allocator->allocate(bytes, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 151, "", "", "");
            stop_watch.hold();

            allocation_success = ptr != NULL;
            if (allocation_success)
            {
                allocation_stack.push();
                *allocation_stack.get(allocation_stack.top()) = ptr;
                if (_random_range(get_random_seed_address(), "deallocation percentage for memory tests",
                    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 166, 0, 100) < deallocation_percentage)
                {
                    long deallocation_index = static_cast<long>(_real_random(get_random_seed_address(),
                        "random deallocation index", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 170) * (allocation_stack.count() - 1));
                    ptr = *allocation_stack.get(deallocation_index);
                    stop_watch.start();
                    allocator->deallocate(ptr, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 176);
                    stop_watch.hold();

                    *allocation_stack.get(deallocation_index) = *allocation_stack.get(allocation_stack.top());
                    allocation_stack.pop();
                }
                index++;
            }
        }

        elapsed_time = stop_watch.total_elapsed_time_in_seconds();
        if (!allocation_success)
        {
            generate_event(_event_warning, "could not allocate the memory requested");
        }
        for (allocation = 0; allocation < allocation_stack.count(); allocation++)
        {
            allocator->deallocate(*allocation_stack.get(allocation), __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 203);
        }
    }
    return elapsed_time;
}
