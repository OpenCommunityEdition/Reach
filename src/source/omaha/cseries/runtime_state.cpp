/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\runtime_state.cpp"

#include <string.h>

#include "omaha\cseries\runtime_state.h"
#include "omaha\cseries\runtime_state_windows.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\crc.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "foundation\baselib\memory\platform\platform_memory.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

unsigned long align_address(unsigned long address, long alignment_bits);

/* ---------- globals */

c_runtime_state_allocation g_actual_runtime_state_allocation;
c_allocation_interface * g_runtime_state_allocation = &g_actual_runtime_state_allocation;
s_runtime_state_globals g_runtime_state_globals;

/* ---------- public code */

void runtime_state_shell_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(83, !g_runtime_state_globals.base_address);
    g_runtime_state_globals.base_address = runtime_state_allocate_buffer(k_runtime_state_size);
    assert_tag_debug_untracked_jul_11_2011(85, g_runtime_state_globals.base_address);
    debug_track_nonheap_alloc(
        g_runtime_state_globals.base_address,
        k_runtime_state_size,
        _debug_memory_none,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        87,
        NONE,
        "available runtime state",
        NULL,
        NULL);
    g_runtime_state_globals.allocated_size = 0;
}

void runtime_state_shell_dispose(void)
{
    if (g_runtime_state_globals.base_address)
    {
        debug_track_nonheap_free(
            offset_pointer(g_runtime_state_globals.base_address, g_runtime_state_globals.allocated_size),
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            99);
        runtime_state_free_buffer(g_runtime_state_globals.base_address);
        memset(&g_runtime_state_globals, 0, sizeof(g_runtime_state_globals));
    }
}

void runtime_state_adjust_available_region(unsigned long old_allocated_size, unsigned long new_allocated_size)
{
    debug_track_nonheap_free(
        offset_pointer(g_runtime_state_globals.base_address, old_allocated_size),
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        111);
    debug_track_nonheap_alloc(
        offset_pointer(g_runtime_state_globals.base_address, new_allocated_size),
        k_runtime_state_size - new_allocated_size,
        _debug_memory_none,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        112,
        NONE,
        "available runtime state",
        NULL,
        NULL);
}

void runtime_state_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(119, g_runtime_state_globals.base_address);
}

void runtime_state_dispose(void)
{
}

void runtime_state_initialize_for_new_map(void)
{
    g_runtime_state_globals.locked = true;
}

void runtime_state_dispose_from_old_map(void)
{
}

void * runtime_state_malloc_verbose(char const * file, long line, char const * name, char const * type, long size)
{
    return runtime_state_malloc_aligned_verbose(file, line, name, type, size, 2);
}

void * runtime_state_malloc_aligned_verbose(char const * file, long line, char const * name, char const * type, long size, long alignment_bits)
{
    assert_tag_debug_untracked_jul_11_2011(158, !g_runtime_state_globals.locked);

    void * result = NULL;
    void * base_address = offset_pointer(g_runtime_state_globals.base_address, g_runtime_state_globals.allocated_size);
    void * aligned_pointer = align_pointer(base_address, alignment_bits);
    long aligned_size = size + pointer_distance32(base_address, aligned_pointer);
    unsigned long old_allocated_size = g_runtime_state_globals.allocated_size;

    if (static_cast<unsigned long>(g_runtime_state_globals.allocated_size + aligned_size) <= k_runtime_state_size)
    {
        result = aligned_pointer;
        g_runtime_state_globals.allocated_size += aligned_size;
        unsigned long new_allocated_size = g_runtime_state_globals.allocated_size;
        runtime_state_adjust_available_region(old_allocated_size, new_allocated_size);
        debug_track_nonheap_alloc(
            aligned_pointer,
            aligned_size,
            _debug_memory_pretracked_bit,
            file,
            line,
            NONE,
            "runtime state",
            type,
            name);
        generate_event(
            _event_message,
            "system:runtime_state: runtime_state_malloc %s: %d (total: %d, remaining: %d)",
            name,
            aligned_size,
            g_runtime_state_globals.allocated_size,
            k_runtime_state_size - g_runtime_state_globals.allocated_size);
        g_runtime_state_globals.size_checksum = crc_checksum_buffer(
            g_runtime_state_globals.size_checksum,
            &aligned_size,
            sizeof(aligned_size));
    }
    else
    {
        generate_event(
            _event_critical,
            "system:runtime_state: runtime_state_malloc FAILED %s: %d (total: %d, remaining: %d)",
            name,
            aligned_size,
            g_runtime_state_globals.allocated_size,
            k_runtime_state_size - g_runtime_state_globals.allocated_size);
        halt_tag_debug_untracked_jul_11_2011(190, "runtime_state_malloc failed, increase k_runtime_state_size");
    }

    return result;
}

void const * runtime_state_get_buffer_address(long * buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(199, buffer_size);
    *buffer_size = g_runtime_state_globals.allocated_size;
    return g_runtime_state_globals.base_address;
}

void * align_pointer(void * pointer, long alignment_bits)
{
    return pointer_from_address(align_address(address_from_pointer(pointer), alignment_bits));
}

unsigned long align_address(unsigned long address, long alignment_bits)
{
    unsigned long mask = static_cast<unsigned long>(FLAG_64(alignment_bits) - 1);
    return (address + mask) & ~mask;
}

c_runtime_state_allocation::c_runtime_state_allocation(void) :
    c_allocation_interface()
{
}

void * c_runtime_state_allocation::allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name)
{
    void * result = runtime_state_malloc_verbose(file, line, name, group, size);
    return result;
}

void c_runtime_state_allocation::deallocate(void * ptr, char const * file, long line)
{
}

/* ---------- private code */
