/* ---------- headers */

#include "omaha\cache\cache_file_tag_resource_data_access.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"

/* ---------- constants */

#define k_cache_file_tag_resource_data_access_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_tag_resource_data_access.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_cache_file_tag_resource_handle_remapper::initialize(c_allocation_interface * allocator, long maximum_container_count, char const * name)
{
    m_handle_bounds_storage = allocate_tracked_wrapped_array<s_datum_handle_bounds>(allocator, maximum_container_count, name);
    m_handle_bounds.initialize(m_handle_bounds_storage, 0);
}

void c_cache_file_tag_resource_handle_remapper::dispose(c_allocation_interface * allocator)
{
    free_wrapped_array(allocator, &m_handle_bounds_storage);
}

long c_cache_file_tag_resource_handle_remapper::add_cache_file(long cache_file_load_index, long resource_count)
{
    long first_absolute_index = get_global_resource_count();
    long one_past_last_absolute_index = first_absolute_index + resource_count;
    long new_partition_index = m_handle_bounds.new_element_index();
    assert_decomp(new_partition_index!=NONE, k_cache_file_tag_resource_data_access_file, 166);
    assert_decomp(new_partition_index==cache_file_load_index, k_cache_file_tag_resource_data_access_file, 167);
    m_handle_bounds.get_element(new_partition_index)->first_absolute_index = first_absolute_index;
    m_handle_bounds.get_element(new_partition_index)->one_past_last_absolute_index = one_past_last_absolute_index;
    return new_partition_index;
}

void c_cache_file_tag_resource_handle_remapper::remove_cache_file(long cache_file_index)
{
    assert_decomp(cache_file_index==m_handle_bounds.count() - 1, k_cache_file_tag_resource_data_access_file, 178);
    m_handle_bounds.resize(cache_file_index);
}

long c_cache_file_tag_resource_handle_remapper::get_global_handle_container_index(long global_handle) const
{
    long global_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(global_handle);
    return get_global_absolute_index_container_index(global_absolute_index);
}

long c_cache_file_tag_resource_handle_remapper::get_global_absolute_index_container_index(long global_absolute_index) const
{
    long containing_partition_index = NONE;
    for (long partition_index = 0; partition_index < m_handle_bounds.count(); partition_index++)
    {
        if (global_absolute_index >= m_handle_bounds[partition_index].first_absolute_index &&
            global_absolute_index < m_handle_bounds[partition_index].one_past_last_absolute_index)
        {
            containing_partition_index = partition_index;
            break;
        }
    }
    assert_decomp(containing_partition_index!=NONE, k_cache_file_tag_resource_data_access_file, 208);
    return containing_partition_index;
}

long c_cache_file_tag_resource_handle_remapper::map_global_absolute_index_to_local_absolute_index(long global_absolute_index) const
{
    long container_index = get_global_absolute_index_container_index(global_absolute_index);
    return map_global_absolute_index_to_local_absolute_index(container_index, global_absolute_index);
}

long c_cache_file_tag_resource_handle_remapper::map_global_absolute_index_to_local_absolute_index(long container_index, long global_absolute_index) const
{
    s_datum_handle_bounds const * handle_bounds = m_handle_bounds.get_element(container_index);
    assert_decomp(ITERATOR_IN_RANGE(global_absolute_index, handle_bounds->first_absolute_index, handle_bounds->one_past_last_absolute_index), k_cache_file_tag_resource_data_access_file, 226);
    long local_absolute_index = global_absolute_index - handle_bounds->first_absolute_index;
    return local_absolute_index;
}

long c_cache_file_tag_resource_handle_remapper::map_global_handle_to_local_handle(long global_handle) const
{
    c_datum_index global_datum_index(global_handle);
    long container_index = get_global_absolute_index_container_index(global_datum_index.get_absolute_index());
    return map_global_handle_to_local_handle(container_index, global_handle);
}

long c_cache_file_tag_resource_handle_remapper::map_global_handle_to_local_handle(long container_index, long global_handle) const
{
    c_datum_index global_datum_index(global_handle);
    s_datum_handle_bounds const * handle_bounds = m_handle_bounds.get_element(container_index);
    assert_decomp(ITERATOR_IN_RANGE(global_datum_index.get_absolute_index(), handle_bounds->first_absolute_index, handle_bounds->one_past_last_absolute_index), k_cache_file_tag_resource_data_access_file, 251);
    long absolute_index = global_datum_index.get_absolute_index() - handle_bounds->first_absolute_index;
    long global_identifier = global_datum_index.get_identifier();
    return BUILD_DATUM_INDEX(global_identifier, absolute_index);
}

long c_cache_file_tag_resource_handle_remapper::map_local_handle_to_global_handle(long container_index, long local_handle) const
{
    c_datum_index local_datum_index(local_handle);
    s_datum_handle_bounds const * handle_bounds = m_handle_bounds.get_element(container_index);
    long global_absolute_index = local_datum_index.get_absolute_index() + handle_bounds->first_absolute_index;
    long global_identifier = local_datum_index.get_identifier();
    return BUILD_DATUM_INDEX(global_identifier, global_absolute_index);
}

long c_cache_file_tag_resource_handle_remapper::get_container_resource_count(long container_index) const
{
    return m_handle_bounds[container_index].one_past_last_absolute_index - m_handle_bounds[container_index].first_absolute_index;
}

long c_cache_file_tag_resource_handle_remapper::get_global_resource_count(void) const
{
    long resource_count = 0;
    if (!m_handle_bounds.empty())
    {
        resource_count = m_handle_bounds[m_handle_bounds.count() - 1].one_past_last_absolute_index;
    }
    return resource_count;
}

long c_cache_file_tag_resource_handle_remapper::get_maximum_container_count(void) const
{
    return m_handle_bounds.get_maximum_count();
}

long c_cache_file_tag_resource_handle_remapper::get_actual_container_count(void) const
{
    return m_handle_bounds.count();
}

/* ---------- private code */
