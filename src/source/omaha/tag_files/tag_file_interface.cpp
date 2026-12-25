#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_file_interface.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_file_interface.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\toolbox\chunk_persist_streams.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool tag_block_load_from_context(s_tag_block * block, c_tag_persist_context * context)
{
    assert_tag_debug_untracked_jul_11_2011(20, block);

    bool success = false;
    c_tag_field_editor_manager * editor_manager = context->get_editor_manager();
    c_tag_field_editor * editor = editor_manager->tag_field_editor_get(_field_block, block->definition);
    c_persist_chunk_iterator iterator(context->get_root_data_stream());

    if (iterator.next())
    {
        s_persist_chunk_header const * chunk_header = iterator.get_chunk_header();
        c_persist_stream * chunk_stream = iterator.acquire_chunk_stream();

        success = editor->read(0, 0, block, block->definition, chunk_header, chunk_stream, context);
        iterator.release_chunk_stream();
    }

    return success;
}

bool tag_block_save_into_context(s_tag_block * block, c_tag_persist_context * context)
{
    assert_tag_debug_untracked_jul_11_2011(44, block);

    bool success = false;
    c_persist_chunk_writer writer(context->get_root_data_stream());
    c_tag_field_editor_manager * editor_manager = context->get_editor_manager();
    c_tag_field_editor * editor = editor_manager->tag_field_editor_get(_field_block, block->definition);

    success = editor->write(0, block, block->definition, &writer, context);

    return success;
}

/* ---------- private code */
