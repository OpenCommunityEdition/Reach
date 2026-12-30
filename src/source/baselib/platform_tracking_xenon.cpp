/* ---------- headers */

#include <xtl.h>

#include "baselib\platform_tracking_xenon.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"

/* ---------- constants */

/* ---------- definitions */

struct s_platform_memory_tracking_globals
{
    bool tracking_enabled;
    long line;
    char const * file;
    char const * consumer;
};

/* ---------- prototypes */

void debug_platform_memory_consumer(char const * consumer, char const * file, long line);
void debug_platform_memory_tracking_thread_enable(bool enable);
bool xenon_allocator_tracking_enabled(void);
char const * xenon_allocator_type(unsigned long allocator_id, unsigned long object_type);

/* ---------- globals */

static __declspec(thread) s_platform_memory_tracking_globals g_platform_memory_tracking_globals;

/* ---------- public code */

void debug_platform_memory_consumer(char const * consumer, char const * file, long line)
{
    g_platform_memory_tracking_globals.consumer = consumer;
    g_platform_memory_tracking_globals.file = file;
    g_platform_memory_tracking_globals.line = line;
}

void debug_platform_memory_tracking_thread_enable(bool enable)
{
    g_platform_memory_tracking_globals.tracking_enabled = enable;
}

void * XMemAlloc_tracked(unsigned long size, unsigned long allocation_attributes)
{
    XALLOC_ATTRIBUTES attributes = *reinterpret_cast<XALLOC_ATTRIBUTES const *>(&allocation_attributes);
    char const * allocator_type = xenon_allocator_type(attributes.dwAllocatorId, attributes.dwObjectType);
    void * result = XMemAllocDefault(size, allocation_attributes);

    do
    {
        static volatile long x_event_category_index = -1;
        s_event_properties properties = { _event_message, 0, x_event_category_index };
        if (event_query(&properties))
        {
            long event_id = event_process(
                &properties,
                "memory:platform:xenon: XMemAlloc %s %s(%d) %ld (really %ld) at 0x%08X",
                xenon_allocator_tracking_enabled() ? "tracked" : "UNTRACKED",
                allocator_type,
                attributes.dwObjectType,
                size,
                result != NULL ? XMemSize(result, allocation_attributes) : 0,
                result);
            if (properties.category_index == -1)
            {
                event_store_category(event_id, &x_event_category_index);
            }
        }
    } while (0);

    if (result != NULL && xenon_allocator_tracking_enabled())
    {
        unsigned long actual_size = XMemSizeDefault(result, allocation_attributes);
        char const * file = g_platform_memory_tracking_globals.file;
        long line = g_platform_memory_tracking_globals.line;
        char const * name = g_platform_memory_tracking_globals.consumer;
        if (file == NULL || file[0] == '\0')
        {
            file = allocator_type;
            line = 0;
        }
        debug_track_nonheap_alloc(
            result,
            actual_size,
            _debug_memory_none,
            file,
            line,
            -1,
            allocator_type,
            name,
            "");
    }

    return result;
}

void XMemFree_tracked(void * address, unsigned long allocation_attributes)
{
    if (address != NULL)
    {
        XALLOC_ATTRIBUTES attributes = *reinterpret_cast<XALLOC_ATTRIBUTES const *>(&allocation_attributes);
        char const * allocator_type = xenon_allocator_type(attributes.dwAllocatorId, attributes.dwObjectType);

        do
        {
            static volatile long x_event_category_index = -1;
            s_event_properties properties = { _event_message, 0, x_event_category_index };
            if (event_query(&properties))
            {
                long event_id = event_process(
                    &properties,
                    "memory:platform:xenon: XMemFree %s %s(%d) (really %ld) at 0x%08X",
                    xenon_allocator_tracking_enabled() ? "tracked" : "UNTRACKED",
                    allocator_type,
                    attributes.dwObjectType,
                    XMemSize(address, allocation_attributes),
                    address);
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &x_event_category_index);
                }
            }
        } while (0);
    }

    XMemFreeDefault(address, allocation_attributes);

    if (address != NULL && xenon_allocator_tracking_enabled())
    {
        debug_track_nonheap_free(
            address,
            g_platform_memory_tracking_globals.file,
            g_platform_memory_tracking_globals.line);
    }
}

unsigned long XMemSize_tracked(void * address, unsigned long allocation_attributes)
{
    unsigned long result = XMemSizeDefault(address, allocation_attributes);
    return result;
}

bool xenon_allocator_tracking_enabled(void)
{
    return g_platform_memory_tracking_globals.tracking_enabled;
}

char const * xenon_allocator_type(unsigned long allocator_id, unsigned long object_type)
{
    char const * result = "<unknown xmemory-alloc>";

    switch (allocator_id)
    {
    case eXALLOCAllocatorId_D3D:
        result = "D3D";
        break;
    case eXALLOCAllocatorId_D3DX:
        result = "D3DX";
        break;
    case eXALLOCAllocatorId_XAUDIO:
        result = "XAUDIO";
        break;
    case eXALLOCAllocatorId_XAUDIO2:
        result = "XAUDIO2";
        break;
    case eXALLOCAllocatorId_XAPI:
        result = "XAPI";
        break;
    case eXALLOCAllocatorId_XACT:
        result = "XACT";
        break;
    case eXALLOCAllocatorId_XBOXKERNEL:
        result = "XBOXKERNEL";
        break;
    case eXALLOCAllocatorId_XBDM:
        result = "XBDM";
        break;
    case eXALLOCAllocatorId_XGRAPHICS:
        result = "XGRAPHICS";
        break;
    case eXALLOCAllocatorId_XONLINE:
        result = "XONLINE";
        break;
    case eXALLOCAllocatorId_XVOICE:
        result = "XVOICE";
        break;
    case eXALLOCAllocatorId_XHV:
        result = "XHV";
        break;
    case eXALLOCAllocatorId_USB:
        result = "USB";
        break;
    case eXALLOCAllocatorId_XMV:
        result = "XMV";
        break;
    case eXALLOCAllocatorId_SHADERCOMPILER:
        result = "shader compiler";
        break;
    case eXALLOCAllocatorId_XUI:
        result = "XUI";
        break;
    case eXALLOCAllocatorId_XASYNC:
        result = "XASYNC";
        break;
    case eXALLOCAllocatorId_XCAM:
        result = "XCAM";
        break;
    default:
        break;
    }

    return result;
}
