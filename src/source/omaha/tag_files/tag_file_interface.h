#pragma once
#ifndef __TAG_FILE_INTERFACE_H__
#define __TAG_FILE_INTERFACE_H__

/* ---------- headers */

#include "omaha/tag_files/tag_group_series.h"

/* ---------- constants */

/* ---------- definitions */

enum e_runtime_platform_type;

struct s_tag_block;
struct s_persist_chunk_header;
struct tag_field_scan_state;
class c_allocation_interface;
class c_persist_chunk_writer;
class c_persist_stream;
class c_tag_allocator;
class c_tag_persist_context;
class c_tag_resource_persist_reader;
class c_tag_resource_persist_writer;

class c_tag_field_editor
{
public:
    virtual bool write(void * root_address, void * address, void const * definition, c_persist_chunk_writer * chunk_writer, c_tag_persist_context * context) = 0;
    virtual bool create(void * address, void const * definition, c_tag_persist_context * context) = 0;
    virtual void dispose(void * address, void const * definition, c_tag_persist_context * context) = 0;
    virtual bool read(void * root_address, s_tag_struct_definition const * struct_definition, void * address, void const * definition, s_persist_chunk_header const * chunk_header, c_persist_stream * chunk_stream, c_tag_persist_context * context) = 0;
};

class c_tag_field_editor_manager
{
public:
    virtual c_tag_field_editor * tag_field_editor_get(e_tag_field field_type, void const * definition) = 0;
    virtual c_tag_field_editor * tag_struct_editor_get(s_tag_struct_definition const * definition) = 0;
    virtual void set_tag_field_scanner_fields(tag_field_scan_state * state) = 0;
    virtual s_tag_struct_definition const * get_struct_from_block_definition(s_tag_block_definition const * definition) = 0;
    virtual s_tag_struct_definition const * get_struct_from_resource_definition(s_tag_resource_definition const * definition) = 0;
    virtual s_tag_struct_definition const * get_struct_from_interop_definition(s_tag_interop_definition const * definition) = 0;
};

class c_tag_persist_context
{
public:
    virtual c_persist_stream * get_root_data_stream(void) = 0;
    virtual c_tag_field_editor_manager * get_editor_manager(void) = 0;
    virtual c_tag_allocator * get_allocator(void) = 0;
    virtual c_allocation_interface * get_scratch_allocator(void) = 0;
    virtual c_tag_resource_persist_reader * get_resource_reader(void) { return 0; }
    virtual c_tag_resource_persist_writer * get_resource_writer(void) { return 0; }
    virtual e_runtime_platform_type get_runtime_platform(void) = 0;
    virtual bool editing(void) = 0;
    virtual bool for_checkpoint(void) = 0;
};

/* ---------- prototypes */

extern bool tag_block_load_from_context(s_tag_block * block, c_tag_persist_context * context);
extern bool tag_block_save_into_context(s_tag_block * block, c_tag_persist_context * context);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_FILE_INTERFACE_H__

