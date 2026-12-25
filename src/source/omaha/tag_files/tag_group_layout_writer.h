#pragma once
#ifndef __TAG_GROUP_LAYOUT_WRITER_H__
#define __TAG_GROUP_LAYOUT_WRITER_H__

/* ---------- headers */

#include "omaha\memory\persist.h"

/* ---------- constants */

/* ---------- definitions */

struct s_tag_block_definition;
class c_persist_stream;

class c_tag_layout_builder
{
public:
    bool save_string_characters(c_persist_stream * stream);
    bool save_string_offsets(c_persist_stream * stream);
    bool save_string_lists(c_persist_stream * stream);
    bool save_custom_search_names(c_persist_stream * stream);
    bool save_data_definition_names(c_persist_stream * stream);
    bool save_array_definitions(c_persist_stream * stream);
    bool save_field_types(c_persist_stream * stream);
    bool save_fields(c_persist_stream * stream);
    bool save_struct_definitions(c_persist_stream * stream);
    bool save_block_definitions(c_persist_stream * stream);
    bool save_resource_definitions(c_persist_stream * stream);
    bool save_interop_definitions(c_persist_stream * stream);
};

/* ---------- prototypes */

extern bool store_tag_block_persist_layout(s_tag_block_definition const * block_definition, c_persist_stream * stream);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_LAYOUT_WRITER_H__

