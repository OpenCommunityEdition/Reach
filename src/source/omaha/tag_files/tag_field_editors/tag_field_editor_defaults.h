#pragma once
#ifndef __TAG_FIELD_EDITOR_DEFAULTS_H__
#define __TAG_FIELD_EDITOR_DEFAULTS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_file_interface.h"

/* ---------- constants */

/* ---------- definitions */

class c_tag_field_editor_manager_default : public c_tag_field_editor_manager
{
public:
    c_tag_field_editor_manager_default(void);
    virtual c_tag_field_editor * tag_field_editor_get(e_tag_field field_type, void const * definition);
    virtual c_tag_field_editor * tag_struct_editor_get(s_tag_struct_definition const * definition);
    virtual void set_tag_field_scanner_fields(tag_field_scan_state * state);
    virtual s_tag_struct_definition const * get_struct_from_block_definition(s_tag_block_definition const * definition);
    virtual s_tag_struct_definition const * get_struct_from_resource_definition(s_tag_resource_definition const * definition);
    virtual s_tag_struct_definition const * get_struct_from_interop_definition(s_tag_interop_definition const * definition);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_FIELD_EDITOR_DEFAULTS_H__

