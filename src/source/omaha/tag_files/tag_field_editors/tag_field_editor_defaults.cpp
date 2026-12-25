#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_field_editors\\tag_field_editor_defaults.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_field_editors\tag_field_editor_defaults.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_tag_field_editor * get_default_tag_field_editor(e_tag_field field_type, void const * field_definition)
{
    c_tag_field_editor * editor = 0;
    switch (field_type)
    {
    case _field_struct:
        editor = get_default_tag_struct_editor();
        break;
    case _field_block:
        editor = get_default_tag_block_editor();
        break;
    case _field_data:
        editor = get_default_tag_data_editor();
        break;
    case _field_tag_reference:
        editor = get_default_tag_reference_editor();
        break;
    case _field_string_id:
    case _field_old_string_id:
        editor = get_default_tag_string_id_editor();
        break;
    case _field_resource:
        editor = get_default_tag_resource_editor();
        break;
    case _field_interop:
        editor = get_default_tag_interop_editor();
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(62, "unreachable");
    }
    return editor;
}

void initialize_tag_field_scanner_for_tag_field_editors(tag_field_scan_state * state)
{
    tag_field_scan_state_add_field_type(state, _field_struct);
    tag_field_scan_state_add_field_type(state, _field_block);
    tag_field_scan_state_add_field_type(state, _field_resource);
    tag_field_scan_state_add_field_type(state, _field_data);
    tag_field_scan_state_add_field_type(state, _field_tag_reference);
    tag_field_scan_state_add_field_type(state, _field_string_id);
    tag_field_scan_state_add_field_type(state, _field_old_string_id);
    tag_field_scan_state_add_field_type(state, _field_interop);
    state->scan_flags = FLAG(0) | FLAG(2) | FLAG(3);
}

bool tag_field_has_storage_chunk(e_tag_field field_type)
{
    return field_type == _field_struct
        || field_type == _field_block
        || field_type == _field_resource
        || field_type == _field_data
        || field_type == _field_tag_reference
        || field_type == _field_string_id
        || field_type == _field_old_string_id
        || field_type == _field_interop;
}

c_tag_field_editor * c_tag_field_editor_manager_default::tag_field_editor_get(e_tag_field field_type, void const * field_definition)
{
    return get_default_tag_field_editor(field_type, field_definition);
}

c_tag_field_editor * c_tag_field_editor_manager_default::tag_struct_editor_get(s_tag_struct_definition const * struct_definition)
{
    return tag_field_editor_get(_field_struct, struct_definition);
}

void c_tag_field_editor_manager_default::set_tag_field_scanner_fields(tag_field_scan_state * state)
{
    initialize_tag_field_scanner_for_tag_field_editors(state);
}

s_tag_struct_definition const * c_tag_field_editor_manager_default::get_struct_from_block_definition(s_tag_block_definition const * block_definition)
{
    return block_definition->struct_definition;
}

s_tag_struct_definition const * c_tag_field_editor_manager_default::get_struct_from_resource_definition(s_tag_resource_definition const * resource_definition)
{
    return resource_definition->struct_definition;
}

s_tag_struct_definition const * c_tag_field_editor_manager_default::get_struct_from_interop_definition(s_tag_interop_definition const * interop_definition)
{
    return interop_definition->get_descriptor_definition();
}

/* ---------- private code */
