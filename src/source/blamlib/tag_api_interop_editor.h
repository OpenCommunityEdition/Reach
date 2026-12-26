#pragma once
#ifndef __TAG_API_INTEROP_EDITOR_H__
#define __TAG_API_INTEROP_EDITOR_H__

/* ---------- headers */

#include "omaha\tag_files\tag_field_editors\tag_field_editor_defaults.h"

/* ---------- constants */

/* ---------- definitions */

class c_tag_interop_editor :
    public c_tag_field_editor
{
public:
    virtual bool write(void * root_address, void * address, void const * definition, c_persist_chunk_writer * chunk_writer, c_tag_persist_context * context);
    virtual bool create(void * address, void const * definition, c_tag_persist_context * context);
    virtual void dispose(void * address, void const * definition, c_tag_persist_context * context);
    virtual bool read(void * root_address, s_tag_struct_definition const * struct_definition, void * address, void const * definition, s_persist_chunk_header const * chunk_header, c_persist_stream * chunk_stream, c_tag_persist_context * context);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_API_INTEROP_EDITOR_H__

