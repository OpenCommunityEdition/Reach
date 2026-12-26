#pragma once
#ifndef __CACHE_FILE_RUNTIME_CODECS_H__
#define __CACHE_FILE_RUNTIME_CODECS_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cache_file_decompressor
{
public:
    virtual bool begin(c_basic_buffer<void> output_buffer) = 0;
    virtual bool decompress_buffer(c_basic_buffer<void const> input_buffer, c_basic_buffer<void const> * out_decompressed_buffer) = 0;
    virtual bool finish(c_basic_buffer<void const> * out_decompressed_buffer) = 0;
};

class c_cache_file_decompressor_service;
struct s_tag_persistent_identifier;

struct s_runtime_decompressor_entry
{
    s_tag_persistent_identifier const * identifier;
    c_cache_file_decompressor_service * (*get_service)(void);
};

class c_cache_file_runtime_decompressor_registry
{
public:
    virtual c_cache_file_decompressor_service * find_decompressor_service(s_tag_persistent_identifier const & identifier);
    virtual long get_decompressor_service_count(void);
    virtual s_tag_persistent_identifier get_decompressor_service_identifier(long decompressor_service_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_RUNTIME_CODECS_H__
