#pragma once
#ifndef __CACHE_FILE_BUILDER_STREAM_H__
#define __CACHE_FILE_BUILDER_STREAM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cache_file_scratch_allocator;
class c_cache_file_resource_library;
class c_cache_file_tracer;
class c_cache_file_space_marker;
struct s_tag_block;

struct s_cache_file_builder_stream_extra
{
    long unknown0;
    long unknown4;
};

struct s_cache_file_builder_stream_context
{
    long flags;
    c_cache_file_scratch_allocator * scratch_allocator;
    c_cache_file_resource_library * resource_library;
    c_cache_file_tracer * tracer;
    c_cache_file_space_marker * space_marker;
    s_cache_file_builder_stream_extra extra_data;
    s_cache_file_builder_stream_extra * extra_ptr;
};

/* ---------- prototypes */

extern void cache_file_builder_stream_tag_block(
    long tag_index,
    s_tag_block * block,
    s_cache_file_builder_stream_context const * context,
    void ** out_virtual_base_address);

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_BUILDER_STREAM_H__
