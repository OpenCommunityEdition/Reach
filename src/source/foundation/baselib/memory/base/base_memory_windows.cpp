#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\memory\\base\\base_memory_windows.cpp"

/* ---------- headers */

#include <xtl.h>
#include <xbdm.h>

#include "foundation\baselib\memory\base\base_memory_windows.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_globals.h"
#include "foundation\baselib\multithreading\datatypes\initialization_lock.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

/* ---------- constants */

bool const k_base_memory_use_process_heap = true;
bool const k_base_memory_use_guard_pages = false;
bool const k_base_memory_query_physical_memory = true;

enum
{
    k_small_copy_maximum_size = 100,
    k_minimum_expanded_heap_megabytes = 384,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static t_initialization_lock<s_base_memory_globals> g_base_memory_globals;

/* ---------- public code */

long base_memory_get_alignment_bits(void)
{
    long alignment_bits = 0;

    if (k_base_memory_use_process_heap)
    {
        alignment_bits = 4;
    }
    else
    {
        alignment_bits = 12;
    }

    assert_tag_debug_untracked_jul_11_2011(121, alignment_bits>0);
    return alignment_bits;
}

void base_heap_validate(void)
{
    assert_tag_debug_untracked_jul_11_2011(131, HeapValidate(GetProcessHeap(), 0, NULL));
}

void * base_malloc(unsigned int size)
{
    void * result = NULL;

    assert_tag_debug_untracked_jul_11_2011(142, size>=0);

    if (k_base_memory_use_process_heap)
    {
        if (expanded_heap_available())
        {
            result = DmDebugAlloc(size);
        }
        else
        {
            result = HeapAlloc(GetProcessHeap(), 0, size);
        }
    }
    else
    {
        unsigned long const allocation_flags = MEM_TOP_DOWN;
        unsigned long const protection_flags = PAGE_READWRITE;
        unsigned long const commit_flags = MEM_COMMIT;
        unsigned int guard_page_size = base_memory_get_page_size();
        unsigned int guard_allocation_size = 0;
        unsigned int interior_allocation_size = size;

        if (k_base_memory_use_guard_pages)
        {
            guard_allocation_size = 2 * guard_page_size;
            interior_allocation_size = (size + (guard_page_size - 1)) & ~(guard_page_size - 1);
        }

        void * base_allocation = VirtualAlloc(
            NULL,
            interior_allocation_size + guard_allocation_size,
            allocation_flags | (k_base_memory_use_guard_pages ? MEM_RESERVE : commit_flags),
            protection_flags);
        if (base_allocation)
        {
            if (k_base_memory_use_guard_pages)
            {
                result = offset_pointer(base_allocation, guard_page_size);
                result = VirtualAlloc(result, interior_allocation_size, commit_flags, protection_flags);
            }
            else
            {
                result = base_allocation;
            }

            if (result)
            {
                assert_tag_debug_untracked_jul_11_2011(193, base_memory_get_used_memory_size(result)>=interior_allocation_size);
            }
        }
        else
        {
            unsigned long error = GetLastError();
        }

        if (!result && base_allocation)
        {
            VirtualFree(base_allocation, 0, MEM_RELEASE);
        }
    }

    return result;
}

void base_free(void * pointer)
{
    void * base_pointer = pointer;
    unsigned int guard_page_size = base_memory_get_page_size();

    if (pointer)
    {
        if (k_base_memory_use_guard_pages)
        {
            base_pointer = offset_pointer(base_pointer, -static_cast<long>(guard_page_size));
        }

        if (k_base_memory_use_process_heap)
        {
            if (expanded_heap_initialized())
            {
                DmDebugFree(pointer);
            }
            else
            {
                HeapFree(GetProcessHeap(), 0, base_pointer);
            }
        }
        else
        {
            BOOL success = VirtualFree(base_pointer, 0, MEM_RELEASE);

            if (!success)
            {
                unsigned long error = GetLastError();
            }
        }
    }
}

void * base_realloc(void * pointer, unsigned int size)
{
    void * result = NULL;
    unsigned int guard_page_size = base_memory_get_page_size();

    if (size > 0 && pointer && !expanded_heap_initialized())
    {
        void * base_pointer = pointer;
        unsigned int allocation_size = size;

        if (k_base_memory_use_guard_pages)
        {
            allocation_size = (allocation_size + (guard_page_size - 1)) & ~(guard_page_size - 1);
            allocation_size += 2 * guard_page_size;
        }

        if (k_base_memory_use_guard_pages)
        {
            base_pointer = offset_pointer(base_pointer, -static_cast<long>(guard_page_size));
        }

        if (k_base_memory_use_process_heap)
        {
            result = HeapReAlloc(GetProcessHeap(), 0, base_pointer, size);
        }
        else
        {
            MEMORY_BASIC_INFORMATION memory_basic_information;

            VirtualQuery(base_pointer, &memory_basic_information, sizeof(memory_basic_information));
            if (allocation_size == memory_basic_information.RegionSize)
            {
                result = base_pointer;
            }
        }

        if (k_base_memory_use_guard_pages)
        {
            result = offset_pointer(result, guard_page_size);
        }
    }

    if (!result)
    {
        if (size > 0)
        {
            void * new_pointer = base_malloc(size);

            if (pointer && new_pointer)
            {
                unsigned int old_size = base_memory_get_used_memory_size(pointer);

                if (int_min(old_size, size) > k_small_copy_maximum_size)
                {
                    memcpy_big_crossplatform_internal(new_pointer, pointer, int_min(old_size, size));
                }
                else if (!pointer_is_aligned(new_pointer, 2) || !pointer_is_aligned(pointer, 2) || (int_min(old_size, size) & 3) != 0)
                {
                    csmemcpy(new_pointer, pointer, int_min(old_size, size));
                }
                else
                {
                    unsigned int word_count = int_min(old_size, size) >> 2;

                    for (unsigned int word_index = 0; word_index < word_count; word_index++)
                    {
                        static_cast<unsigned long *>(new_pointer)[word_index] = static_cast<unsigned long const *>(pointer)[word_index];
                    }
                }
            }

            result = new_pointer;
            if (result)
            {
                base_free(pointer);
            }
        }
        else if (pointer)
        {
            base_free(pointer);
        }
    }

    return result;
}

unsigned int base_memory_get_used_memory_size(void const * pointer)
{
    unsigned int result = 0;

    if (pointer)
    {
        void * local_pointer = const_cast<void *>(pointer);
        unsigned int guard_page_size = base_memory_get_page_size();

        if (k_base_memory_use_guard_pages)
        {
            local_pointer = offset_pointer(local_pointer, -static_cast<long>(guard_page_size));
        }

        result = base_memory_get_used_memory_size_internal(local_pointer);
    }

    return result;
}

void base_memory_information_get(s_base_memory_information * information)
{
    s_debug_memory_information debug_memory_information;

    csmemset(information, 0, sizeof(*information));

    debug_memory_get_memory_information(&debug_memory_information);
    information->unknown_08 = debug_memory_information.current_heap_size;
    information->unknown_0c = debug_memory_information.current_nonheap_size;

    if (k_base_memory_query_physical_memory)
    {
        MEMORYSTATUS memory_status;

        csmemset(&memory_status, 0, sizeof(memory_status));
        memory_status.dwLength = sizeof(memory_status);
        GlobalMemoryStatus(&memory_status);
        information->free_bytes = memory_status.dwAvailPhys;
        information->unknown_04 = memory_status.dwTotalPhys;
    }
    else
    {
        information->free_bytes = 0x20000000;
        information->unknown_04 = 0x40000000;
    }
}

e_base_memory_expanded_heap_status base_memory_get_expanded_heap_status(void)
{
    s_base_memory_globals const * globals = g_base_memory_globals.get_const();

    return globals->expanded_heap_status;
}

/* ---------- private code */

bool expanded_heap_initialized(void)
{
    s_base_memory_globals const * globals = g_base_memory_globals.get_const();

    return globals->expanded_heap_status == _base_memory_expanded_heap_initialized;
}

bool expanded_heap_available(void)
{
    s_base_memory_globals const * globals = g_base_memory_globals.get_const();

    if (globals->expanded_heap_status == _base_memory_expanded_heap_uninitialized)
    {
        s_base_memory_globals * writable_globals = g_base_memory_globals.get_writable();

        if (expanded_heap_initialize())
        {
            writable_globals->expanded_heap_status = _base_memory_expanded_heap_initialized;
            {
                static volatile long category_index = -1;
                s_event_properties properties = { _event_message, 0, category_index };
                if (event_query(&properties))
                {
                    long event_id = event_process(&properties, "memory:base: expanded heap initialized");
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &category_index);
                    }
                }
            }
        }
        else
        {
            writable_globals->expanded_heap_status = _base_memory_expanded_heap_unavailable;
            {
                static volatile long category_index = -1;
                s_event_properties properties = { _event_message, 0, category_index };
                if (event_query(&properties))
                {
                    long event_id = event_process(&properties, "memory:base: expanded heap is unavailable");
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &category_index);
                    }
                }
            }
        }
    }

    return globals->expanded_heap_status == _base_memory_expanded_heap_initialized;
}

bool expanded_heap_initialize(void)
{
    bool result = false;
    DWORD console_information;

    if (DmGetConsoleType(&console_information) == XBDM_NOERR && console_information == DMCT_DEVELOPMENT_KIT &&
        DmGetConsoleFeatures(&console_information) == XBDM_NOERR && (console_information & DMCF_1GB_RAM) &&
        DmGetDebugMemorySize(&console_information) == XBDM_NOERR && console_information > k_minimum_expanded_heap_megabytes)
    {
        result = true;
    }

    return result;
}

unsigned int base_memory_get_page_size(void)
{
    unsigned int size = 0;

    size = 0x10000;
    assert_tag_debug_untracked_jul_11_2011(510, size>0);
    return size;
}

unsigned int base_memory_get_used_memory_size_internal(void * pointer)
{
    unsigned int result = 0;
    unsigned int guard_page_size = base_memory_get_page_size();

    if (k_base_memory_use_process_heap)
    {
        result = HeapSize(GetProcessHeap(), 0, pointer);
    }
    else if (k_base_memory_use_guard_pages)
    {
        MEMORY_BASIC_INFORMATION memory_basic_information;
        void * local_pointer = pointer;
        unsigned int structure_size = VirtualQuery(local_pointer, &memory_basic_information, sizeof(memory_basic_information));

        assert_tag_debug_untracked_jul_11_2011(535, structure_size==sizeof(memory_basic_information));
        assert_tag_debug_untracked_jul_11_2011(536, memory_basic_information.RegionSize==guard_page_size);
        assert_tag_debug_untracked_jul_11_2011(537, memory_basic_information.State==MEM_RESERVE);

        local_pointer = offset_pointer(local_pointer, guard_page_size);
        structure_size = VirtualQuery(local_pointer, &memory_basic_information, sizeof(memory_basic_information));

        assert_tag_debug_untracked_jul_11_2011(545, structure_size==sizeof(memory_basic_information));
        assert_tag_debug_untracked_jul_11_2011(546, memory_basic_information.State==MEM_COMMIT);
        assert_tag_debug_untracked_jul_11_2011(547, memory_basic_information.BaseAddress==local_pointer);

        result = memory_basic_information.RegionSize;

        local_pointer = offset_pointer(local_pointer, memory_basic_information.RegionSize);
        structure_size = VirtualQuery(local_pointer, &memory_basic_information, sizeof(memory_basic_information));

        assert_tag_debug_untracked_jul_11_2011(556, structure_size==sizeof(memory_basic_information));
        assert_tag_debug_untracked_jul_11_2011(557, memory_basic_information.RegionSize==guard_page_size);
        assert_tag_debug_untracked_jul_11_2011(558, memory_basic_information.State==MEM_RESERVE);
    }
    else
    {
        MEMORY_BASIC_INFORMATION memory_basic_information;
        unsigned int structure_size = VirtualQuery(pointer, &memory_basic_information, sizeof(memory_basic_information));

        assert_tag_debug_untracked_jul_11_2011(566, structure_size==sizeof(memory_basic_information));
        result = memory_basic_information.RegionSize;
    }

    return result;
}
