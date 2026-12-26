/* ---------- headers */

#include <xtl.h>

#include "blamlib\cseries_xenon.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "omaha\cseries\cseries.h"

/* ---------- prototypes */

extern unsigned long physical_memory_get_page_size(void const volatile * address);

/* ---------- public code */

void * allocate_contiguous_memory_untracked(unsigned long size, void const * address, long alignment_bits, unsigned long flags)
{
    ULONG_PTR alignment = (alignment_bits == NONE) ? 0 : 1 << alignment_bits;
    ULONG_PTR physical_address = address ? reinterpret_cast<ULONG_PTR>(address) : MAXULONG_PTR;
    unsigned long page_size = physical_memory_get_page_size(address);
    DWORD page_type = (page_size == 4096)
        ? 0
        : (page_size == 0x10000)
            ? MEM_LARGE_PAGES
            : (page_size == 0x1000000) ? MEM_16MB_PAGES : 0;
    void * allocation = XPhysicalAlloc(size, physical_address, alignment | page_type, flags);
    return allocation;
}

void free_contiguous_memory_untracked(void * memory)
{
    XPhysicalFree(memory);
}

void * allocate_contiguous_memory_tracked_verbose(
    unsigned long size,
    void const * address,
    long alignment_bits,
    unsigned long flags,
    unsigned long debug_flags,
    char const * file,
    long line,
    char const * tag,
    char const * group_name,
    char const * sub_type)
{
    void * memory = allocate_contiguous_memory_untracked(size, address, alignment_bits, flags);
    if (memory)
    {
        debug_track_nonheap_alloc(memory, XPhysicalSize(memory), static_cast<e_debug_memory_flags>(debug_flags),
            file, line, -1, tag, group_name, sub_type);
        generate_event(_event_message, "system:contiguous_memory:allocate: %s %ld at 0x%08X", sub_type, size, memory);
    }
    return memory;
}

void free_contiguous_memory_tracked_verbose(void * memory, char const * file, long line)
{
    if (memory)
    {
        generate_event(_event_message, "system:contiguous_memory:free: at 0x%08X", memory);
        debug_track_nonheap_free(memory, file, line);
    }
    free_contiguous_memory_untracked(memory);
}
