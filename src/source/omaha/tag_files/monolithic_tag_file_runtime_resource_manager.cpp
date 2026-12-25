#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\monolithic_tag_file_runtime_resource_manager.cpp"

/* ---------- headers */

#include "omaha\tag_files\monolithic_tag_file_runtime_resource_manager.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_tag_allocator_wrapper_to_allocation_base::c_tag_allocator_wrapper_to_allocation_base(void) :
    m_actual_allocator(NULL)
{
}

void c_tag_allocator_wrapper_to_allocation_base::set_allocator(c_tag_allocator * actual_allocator)
{
    m_actual_allocator = actual_allocator;
}

void * c_tag_allocator_wrapper_to_allocation_base::allocate(
    unsigned int size,
    char const * file,
    long line,
    char const * group,
    char const * type,
    char const * name)
{
    assert_tag_debug_untracked_jul_11_2011(46, m_actual_allocator);
    return m_actual_allocator->allocate(size, 0, name, 0);
}

void c_tag_allocator_wrapper_to_allocation_base::deallocate(void * ptr, char const * file, long line)
{
    assert_tag_debug_untracked_jul_11_2011(57, m_actual_allocator);
    m_actual_allocator->deallocate(ptr, 0, 0);
}

void c_monolithic_tag_file_single_zone_set_resource_set::initialize(c_tag_resource_runtime_listener * runtime_listener)
{
    m_runtime_listener = runtime_listener;
}

bool c_monolithic_tag_file_single_zone_set_resource_set::any_resources_active(void) const
{
    c_tag_resource_runtime_active_set const * active_set = m_runtime_listener->get_resource_active_set_dont_cache();
    return active_set && active_set->any_resources_active();
}

bool c_monolithic_tag_file_single_zone_set_resource_set::is_resource_required(long resource_owner, long external_resource_handle) const
{
    c_tag_resource_runtime_active_set const * active_set = m_runtime_listener->get_resource_active_set_dont_cache();
    bool required = active_set && active_set->is_resource_required(resource_owner, external_resource_handle);
    return required;
}

bool c_monolithic_tag_file_single_zone_set_resource_set::is_resource_deferred(long resource_owner, long external_resource_handle) const
{
    c_tag_resource_runtime_active_set const * active_set = m_runtime_listener->get_resource_active_set_dont_cache();
    bool deferred = active_set && active_set->is_resource_deferred(resource_owner, external_resource_handle);
    return deferred;
}

/* ---------- private code */

