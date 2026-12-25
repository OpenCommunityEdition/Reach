#pragma once
#ifndef __MONOLITHIC_TAG_FILE_BACKEND_H__
#define __MONOLITHIC_TAG_FILE_BACKEND_H__

/* ---------- headers */

/* ---------- constants */

static char const * const k_monolithic_tag_file_index_filename = "blob_index.dat";

/* ---------- definitions */

/* ---------- prototypes */

class c_allocation_interface;
class c_tag_allocator;
class c_tag_file_backend_setup;
class c_tag_group_dictionary;
struct s_file_reference;
struct s_tag_file_backend;

extern bool create_monolithic_tag_file_backend(c_allocation_interface * allocator, c_tag_allocator * tag_allocator, c_tag_group_dictionary * dictionary, c_tag_file_backend_setup * setup, s_file_reference const * directory, char const * index_filename, bool xbox, s_tag_file_backend ** out_backend);
extern void dispose_monolithic_tag_file_backend(c_allocation_interface * allocator, s_tag_file_backend ** backend);

/* ---------- globals */

/* ---------- public code */

#endif // __MONOLITHIC_TAG_FILE_BACKEND_H__

