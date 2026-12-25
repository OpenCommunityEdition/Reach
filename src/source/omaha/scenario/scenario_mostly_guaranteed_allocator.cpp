#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_mostly_guaranteed_allocator.cpp"

/* ---------- headers */

#include "omaha\scenario\scenario_mostly_guaranteed_allocator.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_resource_runtime.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_scenario_mostly_guaranteed_allocation g_scenario_single_allocation;

/* ---------- public code */

c_allocation_interface * scenario_mostly_guaranteed_allocator_initialize(void)
{
    return &g_scenario_single_allocation;
}

void scenario_mostly_guaranteed_allocator_dispose(void)
{
}

c_scenario_mostly_guaranteed_allocation::c_scenario_mostly_guaranteed_allocation(void)
{
}

void * c_tracked_allocation_base::allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name)
{
    void * result = allocate_internal(size);
    if (result)
    {
        debug_track_nonheap_alloc(offset_pointer(this, reinterpret_cast<long>(result)), size, _debug_memory_none, file, line, -1, group, type, name);
    }
    return result;
}

void c_tracked_allocation_base::deallocate(void * ptr, char const * file, long line)
{
    if (ptr)
    {
        debug_track_nonheap_free(offset_pointer(this, reinterpret_cast<long>(ptr)), file, line);
    }
    deallocate_internal(ptr);
}

/* ---------- private code */

char const * c_scenario_mostly_guaranteed_allocation::get_name(void)
{
    return "scenario_single_allocation";
}

void c_scenario_mostly_guaranteed_allocation::get_memory_configuration(e_map_memory_configuration memory_configuration, s_optional_cache_user_memory_configuration * out_configuration)
{
    out_configuration->maximum_priority = _optional_cache_user_cant_fail_blocking;
    out_configuration->maximum_size = 0;
}

void c_scenario_mostly_guaranteed_allocation::idle(void const * pointer)
{
}

void c_scenario_mostly_guaranteed_allocation::terminate(void const * pointer)
{
    halt_tag_debug_untracked_jul_11_2011(46, "can't free single scenario allocation while it is use! :(");
}

void * c_scenario_mostly_guaranteed_allocation::allocate_internal(unsigned int size)
{
    assert_tag_debug_untracked_jul_11_2011(55, m_allocation.empty());
    m_allocation = tag_resources_try_to_steal_memory(size);
    if (!m_allocation.empty())
    {
        m_allocation_type = _allocation_type_resource_stoler;
    }
    return m_allocation.empty() ? NULL : m_allocation.begin();
}

void c_scenario_mostly_guaranteed_allocation::deallocate_internal(void * ptr)
{
    assert_tag_debug_untracked_jul_11_2011(70, ptr==m_allocation.begin());
    assert_tag_debug_untracked_jul_11_2011(71, m_allocation_type==_allocation_type_resource_stoler);
    if (m_allocation_type == _allocation_type_resource_stoler)
    {
        tag_resources_return_memory(m_allocation);
    }
    m_allocation.clear();
    m_allocation_type = _allocation_type_none;
}
