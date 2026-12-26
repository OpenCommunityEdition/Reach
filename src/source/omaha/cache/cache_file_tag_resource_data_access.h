#pragma once
#ifndef __CACHE_FILE_TAG_RESOURCE_DATA_ACCESS_H__
#define __CACHE_FILE_TAG_RESOURCE_DATA_ACCESS_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cache_file_tag_resource_handle_remapper
{
public:
    struct s_datum_handle_bounds
    {
        long first_absolute_index;
        long one_past_last_absolute_index;
    };

    void initialize(c_allocation_interface * allocator, long maximum_container_count, char const * name);
    void dispose(c_allocation_interface * allocator);
    long add_cache_file(long cache_file_load_index, long resource_count);
    void remove_cache_file(long cache_file_index);
    long get_global_handle_container_index(long global_handle) const;
    long get_global_absolute_index_container_index(long global_absolute_index) const;
    long map_global_absolute_index_to_local_absolute_index(long global_absolute_index) const;
    long map_global_absolute_index_to_local_absolute_index(long container_index, long global_absolute_index) const;
    long map_global_handle_to_local_handle(long global_handle) const;
    long map_global_handle_to_local_handle(long container_index, long global_handle) const;
    long map_local_handle_to_global_handle(long container_index, long local_handle) const;
    long get_container_resource_count(long container_index) const;
    long get_global_resource_count(void) const;
    long get_maximum_container_count(void) const;
    long get_actual_container_count(void) const;

private:
    c_wrapped_array<s_datum_handle_bounds> m_handle_bounds_storage;
    c_fixed_sized_dynamic_array<s_datum_handle_bounds> m_handle_bounds;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_TAG_RESOURCE_DATA_ACCESS_H__

