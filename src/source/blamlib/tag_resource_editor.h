#pragma once
#ifndef __TAG_RESOURCE_EDITOR_H__
#define __TAG_RESOURCE_EDITOR_H__

/* ---------- headers */

#include "omaha\tag_files\tag_field_editors\tag_field_editor_defaults.h"

/* ---------- constants */

/* ---------- definitions */

struct s_tag_resource;

class c_tag_resource_editor :
    public c_tag_field_editor
{
public:
    virtual bool write(void * struct_address, void * field_address, void const * definition, c_persist_chunk_writer * chunk_writer, c_tag_persist_context * persist_context);
    virtual bool create(void * field_address, void const * definition, c_tag_persist_context * persist_context);
    virtual void dispose(void * field_address, void const * definition, c_tag_persist_context * persist_context);
    virtual bool read(void * struct_address, s_tag_struct_definition const * parent_definition, void * field_address, void const * definition, s_persist_chunk_header const * chunk_header, c_persist_stream * chunk_stream, c_tag_persist_context * persist_context);

private:
    bool read_xsynced_chunk(s_tag_resource * resource, s_persist_chunk_header const * chunk_header, c_persist_stream * chunk_stream, c_tag_resource_persist_reader * resource_reader);
    bool write_xsynced_chunk(c_allocation_interface * allocator, s_tag_resource const * resource, c_persist_chunk_writer * chunk_writer, c_tag_resource_persist_writer * resource_writer);
    bool read_exploded_chunk(s_tag_resource * resource, s_persist_chunk_header const * chunk_header, c_persist_stream * chunk_stream, c_tag_persist_context * persist_context, c_tag_resource_persist_reader * resource_reader);
    bool write_exploded_chunk(s_tag_resource const * resource, c_persist_chunk_writer * chunk_writer, c_tag_persist_context * persist_context, c_tag_resource_persist_writer * resource_writer);
    bool read_null_chunk(s_tag_resource * resource, s_persist_chunk_header const * chunk_header, c_persist_stream * chunk_stream, c_tag_resource_persist_reader * resource_reader);
    bool write_null_chunk(s_tag_resource const * resource, c_persist_chunk_writer * chunk_writer);
};

/* ---------- prototypes */

extern c_tag_field_editor * get_default_tag_resource_editor(void);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_EDITOR_H__
