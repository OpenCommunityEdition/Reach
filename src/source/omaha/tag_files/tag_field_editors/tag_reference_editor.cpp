#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_field_editors\\tag_reference_editor.cpp"

/* ---------- headers */

#include <string.h>
#include "omaha\tag_files\tag_field_editors\tag_reference_editor.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\toolbox\chunk_persist_streams.h"
#include "omaha\toolbox\simple_persist_streams.h"

/* ---------- constants */

enum
{
    k_tag_reference_chunk_tag = 'tgrf',
    k_tag_reference_chunk_version = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_tag_reference_editor g_tag_reference_editor;

/* ---------- public code */

c_tag_field_editor * get_default_tag_reference_editor(void)
{
    return &g_tag_reference_editor;
}

bool c_tag_reference_editor::write(
    void * struct_address,
    void * field_address,
    void const * definition,
    c_persist_chunk_writer * chunk_writer,
    c_tag_persist_context * persist_context)
{
    bool success = false;
    s_tag_reference * reference = static_cast<s_tag_reference *>(field_address);

    if (reference_points_somewhere(reference))
    {
        c_used_size_only_stream used_size_stream;

        if (write_to_stream(&used_size_stream, reference))
        {
            unsigned long used_reference_size;

            if (used_size_stream.get_total_size(&used_reference_size))
            {
                c_persist_stream * chunk_stream;

                {
                    unsigned long position;

                    if (used_size_stream.get_absolute_position(&position))
                    {
                        assert_tag_debug_untracked_jul_11_2011(70, position==used_reference_size);
                    }
                    else
                    {
                        halt_tag_debug_untracked_jul_11_2011(74, "unreachable");
                    }
                }

                chunk_stream = chunk_writer->add_chunk(k_tag_reference_chunk_tag, k_tag_reference_chunk_version, used_reference_size);
                if (chunk_stream)
                {
                    success = write_to_stream(chunk_stream, reference);
                    chunk_writer->close_chunk(chunk_stream);
                }
            }
            else
            {
                halt_tag_debug_untracked_jul_11_2011(89, "unreachable");
            }
        }
    }
    else
    {
        c_persist_stream * chunk_stream = chunk_writer->add_chunk(k_tag_reference_chunk_tag, k_tag_reference_chunk_version, 0);

        if (chunk_stream)
        {
            success = true;
            chunk_writer->close_chunk(chunk_stream);
        }
    }

    return success;
}

bool c_tag_reference_editor::create(
    void * field_address,
    void const * definition,
    c_tag_persist_context * persist_context)
{
    bool success = true;
    c_tag_allocator * allocator = persist_context->get_allocator();
    s_tag_reference * reference = static_cast<s_tag_reference *>(field_address);

    reference->group_tag = static_cast<unsigned long>(NONE);
    reference->name = allocator->add_tracked_string("");
    reference->index = NONE;
    reference->name_length = 0;

    return success;
}

void c_tag_reference_editor::dispose(
    void * field_address,
    void const * definition,
    c_tag_persist_context * persist_context)
{
    s_tag_reference * reference = static_cast<s_tag_reference *>(field_address);
    c_tag_allocator * allocator = persist_context->get_allocator();

    allocator->remove_tracked_string(reference->name);
    reference->name = NULL;
}

bool c_tag_reference_editor::read(
    void * struct_address,
    s_tag_struct_definition const * parent_definition,
    void * field_address,
    void const * definition,
    s_persist_chunk_header const * chunk_header,
    c_persist_stream * chunk_stream,
    c_tag_persist_context * persist_context)
{
    bool success = false;

    if (chunk_header->chunk_tag == k_tag_reference_chunk_tag)
    {
        success = create(field_address, definition, persist_context);
        if (success)
        {
            c_tag_allocator * allocator = persist_context->get_allocator();
            s_tag_reference * reference = static_cast<s_tag_reference *>(field_address);

            if (chunk_header->chunk_size > 0)
            {
                unsigned long group_tag;

                success = chunk_stream->read_typed(&group_tag, 1);
                if (success)
                {
                    char name_buffer[256];
                    long name_length = chunk_header->chunk_size - sizeof(group_tag);

                    if (chunk_stream->read(name_buffer, MIN(name_length, sizeof(name_buffer))))
                    {
                        name_buffer[MIN(name_length, 255)] = '\0';
                        reference->group_tag = group_tag;
                        reference->name = allocator->add_tracked_string(name_buffer);
                        reference->name_length = strlen(reference->name);
                    }
                }
            }
            else
            {
                reference->name = allocator->add_tracked_string("");
                reference->name_length = 0;
            }
        }
    }
    else
    {
        s_static_string<5> expected_chunk_tag_string;
        s_static_string<5> tag_string;

        generate_event(
            _event_warning,
            "cannot read tag reference, invalid chunk tag ('%s' should be '%s')",
            tag_string.from_tag(chunk_header->chunk_tag),
            expected_chunk_tag_string.from_tag(k_tag_reference_chunk_tag));
    }

    return success;
}

/* ---------- private code */

bool c_tag_reference_editor::write_to_stream(
    c_persist_stream * persist_stream,
    s_tag_reference * reference)
{
    assert_tag_debug_untracked_jul_11_2011(200, persist_stream);
    assert_tag_debug_untracked_jul_11_2011(201, reference);

    bool success = false;

    success = persist_stream->write_typed(&reference->group_tag, 1);
    success = success && persist_stream->write(reference->name, strlen(reference->name));

    return success;
}
