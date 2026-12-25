#pragma once
#ifndef __SINGLE_TAG_FILE_BACKEND_H__
#define __SINGLE_TAG_FILE_BACKEND_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

class c_allocation_interface;
class c_tag_file_backend_setup;
struct s_tag_file_backend;

extern bool create_single_tag_file_backend(c_allocation_interface * allocator, c_tag_file_backend_setup * setup, s_tag_file_backend ** out_backend);
extern void dispose_single_tag_file_backend(c_allocation_interface * allocator, s_tag_file_backend ** backend);

/* ---------- globals */

/* ---------- public code */

#endif // __SINGLE_TAG_FILE_BACKEND_H__

