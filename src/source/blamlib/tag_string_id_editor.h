#pragma once
#ifndef __TAG_STRING_ID_EDITOR_H__
#define __TAG_STRING_ID_EDITOR_H__

/* ---------- headers */

#include "omaha\tag_files\tag_field_editors\tag_field_editor_defaults.h"

/* ---------- constants */

/* ---------- definitions */

class c_tag_string_id_editor :
    public c_tag_field_editor
{
public:
    virtual bool write(void * struct_address, void * field_address, void const * definition, c_persist_chunk_writer * chunk_writer, c_tag_persist_context * persist_context);
    virtual bool create(void * field_address, void const * definition, c_tag_persist_context * persist_context);
    virtual void dispose(void * field_address, void const * definition, c_tag_persist_context * persist_context);
    virtual bool read(void * struct_address, s_tag_struct_definition const * parent_definition, void * field_address, void const * definition, s_persist_chunk_header const * chunk_header, c_persist_stream * chunk_stream, c_tag_persist_context * persist_context);
};

/* ---------- prototypes */

extern c_tag_field_editor * get_default_tag_string_id_editor(void);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_STRING_ID_EDITOR_H__
