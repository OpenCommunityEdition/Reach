#pragma once
#ifndef __PATCHED_TAG_FILE_BACKEND_H__
#define __PATCHED_TAG_FILE_BACKEND_H__

/* ---------- headers */

/* ---------- constants */

enum e_cache_file_cache_type
{
    _cache_file_cache_type_single = 0,
    _cache_file_cache_type_shared = 1,
    _cache_file_cache_type_campaign = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

class c_allocation_interface;
class c_tag_allocator;
class c_tag_file_backend_setup;
class c_tag_group_dictionary;
struct s_tag_file_backend;

extern bool create_cache_file_builder_cache_backend(c_allocation_interface * allocator, c_tag_allocator * tag_allocator, c_tag_group_dictionary * dictionary, e_cache_file_cache_type cache_type, c_tag_file_backend_setup * setup, s_tag_file_backend ** out_backend);
extern void dispose_cache_file_builder_cache_backend(c_allocation_interface * allocator, s_tag_file_backend ** backend);
extern bool create_simple_patched_backend(c_allocation_interface * allocator, c_tag_allocator * tag_allocator, c_tag_group_dictionary * dictionary, c_tag_file_backend_setup * setup, s_tag_file_backend ** out_backend);

/* ---------- globals */

/* ---------- public code */

#endif // __PATCHED_TAG_FILE_BACKEND_H__

