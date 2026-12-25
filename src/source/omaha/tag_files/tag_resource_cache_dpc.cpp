#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_resource_cache_dpc.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_resource_cache_dpc.h"

#include "omaha\cseries\cseries.h"
#include "omaha\rasterizer\rasterizer_primitives.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long tag_resource_cache_allocate_dpc_event(void)
{
    long dpc_event = c_rasterizer::rasterizer_insert_fence();
    return dpc_event;
}

void tag_resource_cache_block_on_dpc_event(long dpc_event)
{
    c_rasterizer::rasterizer_block_on_fence(dpc_event);
}

bool tag_resource_cache_dpc_event_set(long dpc_event)
{
    return !c_rasterizer::rasterizer_is_fence_pending(dpc_event);
}

void c_tag_resource_cache_dpc_event::allocate_dpc_event(void) volatile
{
    long new_event = tag_resource_cache_allocate_dpc_event();
    __int64 new_value = make_int64(new_event, 1);
    const_cast<c_interlocked_int64 &>(m_dpc_event).set(new_value);
}

bool c_tag_resource_cache_dpc_event::wait_on_dpc_event(bool wait_blocking)
{
    bool event_set = true;
    __int64 current_value = m_dpc_event.peek();
    long event_index = extract_low_long(current_value);
    bool event_valid = extract_high_long(current_value) != 0;
    if (event_valid)
    {
        if (wait_blocking)
        {
            tag_resource_cache_block_on_dpc_event(event_index);
        }
        else
        {
            event_set = tag_resource_cache_dpc_event_set(event_index);
        }
    }
    return event_set;
}

void c_tag_resource_cache_dpc_event::clear_dpc_event(void)
{
    m_dpc_event.set(0);
}

/* ---------- private code */
