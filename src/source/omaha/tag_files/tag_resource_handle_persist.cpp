#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_resource_handle_persist.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_resource_handle_persist.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool save_or_load_resource_handle_datum(
    c_basic_buffer<void> datum,
    s_tag_persistent_identifier * identifier,
    c_persist_stream * persist_stream,
    e_chunk_archive_action action)
{
    s_persist_archiver_holder section_archivers[2] =
    {
        s_persist_archiver_holder::make(make_raw_buffer_archiver("resource handle datum layout", 'rhdl', 0, datum)),
        s_persist_archiver_holder::make(make_raw_section_archiver("resource handle datum identifier", 'rhdi', 0, identifier)),
    };
    c_chunk_with_sections_archiver handle_archiver("resource handle datum structure archiver", 'rhds', 0, section_archivers);
    c_typed_pointer_holder null_context(static_cast<void *>(NULL));

    return save_or_restore_with_archiver(&handle_archiver, null_context, persist_stream, action);
}

bool save_resource_handle_datum(
    c_basic_buffer<void const> datum,
    s_tag_resource_definition const * resource_definition,
    c_persist_stream * persist_stream)
{
    s_tag_persistent_identifier identifier = resource_definition->get_persistent_identifier();

    return save_or_load_resource_handle_datum(
        c_basic_buffer<void>(const_cast<void *>(datum.begin()), datum.size()),
        &identifier,
        persist_stream,
        _chunk_archive_action_save);
}

bool load_resource_handle_datum(
    c_basic_buffer<void> datum,
    s_tag_resource_definition const ** out_resource_definition,
    c_tag_resource_definition_dictionary * definition_dictionary,
    c_persist_stream * persist_stream)
{
    assert_tag_debug_untracked_jul_11_2011(57, buffer_in_buffer(c_const_buffer(out_resource_definition, out_resource_definition + 1), datum));

    bool success = false;
    s_tag_persistent_identifier identifier;

    if (save_or_load_resource_handle_datum(datum, &identifier, persist_stream, _chunk_archive_action_restore))
    {
        s_tag_resource_definition const * matching_definition = definition_dictionary->lookup_resource_definition(identifier);

        if (matching_definition)
        {
            *out_resource_definition = matching_definition;
            success = true;
        }
    }

    return success;
}

/* ---------- private code */
