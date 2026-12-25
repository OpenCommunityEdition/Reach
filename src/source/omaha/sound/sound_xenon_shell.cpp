#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_xenon_shell.cpp"

/* ---------- headers */

#include "omaha\sound\sound_xenon_shell.h"

#include "baselib\platform_tracking_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cache\physical_memory_regions.h"
#include "omaha\math\integer_math.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_sound_allocation_override_xenon g_sound_allocation_override_xenon;

/* ---------- public code */

void shell_sound_memory_initialize(void)
{
    allocation_override_xenon_register(eXALLOCAllocatorId_XAUDIO, &g_sound_allocation_override_xenon);
}

void shell_sound_memory_dispose(void)
{
    allocation_override_xenon_deregister(eXALLOCAllocatorId_XAUDIO, &g_sound_allocation_override_xenon);
}

char const * xaudio_allocation_type_name(unsigned long allocation_type)
{
    char const * name = "<unknown>";

    switch (allocation_type)
    {
    case _xaudio_allocation_type_internal:
        name = "INTERNAL";
        break;
    case _xaudio_allocation_type_batch_allocator:
        name = "BATCH_ALLOCATOR";
        break;
    case _xaudio_allocation_type_frame_buffer:
        name = "FRAME_BUFFER";
        break;
    case _xaudio_allocation_type_effect:
        name = "EFFECT";
        break;
    case _xaudio_allocation_type_effect_manager:
        name = "EFFECT_MANAGER";
        break;
    case _xaudio_allocation_type_engine:
        name = "ENGINE";
        break;
    case _xaudio_allocation_type_voice:
        name = "VOICE";
        break;
    case _xaudio_allocation_type_xma_driver:
        name = "XMA_DRIVER";
        break;
    case _xaudio_allocation_type_event:
        name = "EVENT";
        break;
    }

    return name;
}

void * c_sound_allocation_override_xenon::allocate(unsigned int size, XALLOC_ATTRIBUTES attributes)
{
    void * retval = NULL;

    if (attributes.dwMemoryType == XALLOC_MEMTYPE_PHYSICAL && attributes.dwMemoryProtect == XALLOC_MEMPROTECT_READWRITE)
    {
        assert_tag_debug_untracked_jul_11_2011(99, !attributes.dwHeapTracksAttributes);
        retval = _physical_memory_region_allocate(
            _physical_memory_allocation_region_xaudio,
            size,
            attributes.dwMemoryType == XALLOC_MEMTYPE_HEAP ?
                (attributes.dwAlignment == XALLOC_ALIGNMENT_DEFAULT ? 2 : ceiling_log2(attributes.dwAlignment * 4)) :
                (attributes.dwAlignment == XALLOC_PHYSICAL_ALIGNMENT_DEFAULT ? XALLOC_PHYSICAL_ALIGNMENT_4K : attributes.dwAlignment),
            xaudio_allocation_type_name(attributes.dwObjectType));
        assert_tag_debug_untracked_jul_11_2011(113, retval);
        if (retval && attributes.dwZeroInitialize)
        {
            XMemSet(retval, 0, size);
        }
    }
    else
    {
        retval = XMemAlloc_tracked(size, *reinterpret_cast<unsigned long *>(&attributes));
    }

    return retval;
}

unsigned int c_sound_allocation_override_xenon::allocation_size(void * address, XALLOC_ATTRIBUTES attributes)
{
    unsigned int size = 0;

    if (attributes.dwMemoryType == XALLOC_MEMTYPE_PHYSICAL && attributes.dwMemoryProtect == XALLOC_MEMPROTECT_READWRITE)
    {
        size = 0;
    }
    else
    {
        size = XMemSize_tracked(address, *reinterpret_cast<unsigned long *>(&attributes));
    }

    return size;
}

void c_sound_allocation_override_xenon::deallocate(void * address, XALLOC_ATTRIBUTES attributes)
{
    if (attributes.dwMemoryType == XALLOC_MEMTYPE_PHYSICAL && attributes.dwMemoryProtect == XALLOC_MEMPROTECT_READWRITE)
    {
    }
    else
    {
        XMemFree_tracked(address, *reinterpret_cast<unsigned long *>(&attributes));
    }
}

/* ---------- private code */

