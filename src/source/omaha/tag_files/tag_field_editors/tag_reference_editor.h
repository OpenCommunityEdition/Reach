#pragma once
#ifndef __TAG_REFERENCE_EDITOR_H__
#define __TAG_REFERENCE_EDITOR_H__

/* ---------- headers */

#include "omaha\tag_files\tag_field_editors\tag_field_editor_defaults.h"

/* ---------- constants */

/* ---------- definitions */

struct s_tag_reference;

class c_tag_reference_editor :
    public c_tag_field_editor
{
public:
    virtual bool write(void * struct_address, void * field_address, void const * definition, c_persist_chunk_writer * chunk_writer, c_tag_persist_context * persist_context);
    virtual bool create(void * field_address, void const * definition, c_tag_persist_context * persist_context);
    virtual void dispose(void * field_address, void const * definition, c_tag_persist_context * persist_context);
    virtual bool read(void * struct_address, s_tag_struct_definition const * parent_definition, void * field_address, void const * definition, s_persist_chunk_header const * chunk_header, c_persist_stream * chunk_stream, c_tag_persist_context * persist_context);

private:
    static bool write_to_stream(c_persist_stream * persist_stream, s_tag_reference * reference);
};

/* ---------- prototypes */

extern c_tag_field_editor * get_default_tag_reference_editor(void);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_REFERENCE_EDITOR_H__

