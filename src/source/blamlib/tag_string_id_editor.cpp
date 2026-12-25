/* ---------- headers */

#include <string.h>
#include "blamlib\tag_string_id_editor.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\persist.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\toolbox\chunk_persist_streams.h"

/* ---------- constants */

enum
{
    k_tag_string_id_chunk_tag = 'tgsi',
    k_tag_string_id_chunk_version = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_tag_string_id_editor g_tag_string_id_editor;

/* ---------- public code */

c_tag_field_editor * get_default_tag_string_id_editor(void)
{
    return &g_tag_string_id_editor;
}

bool c_tag_string_id_editor::write(
    void * struct_address,
    void * field_address,
    void const * definition,
    c_persist_chunk_writer * chunk_writer,
    c_tag_persist_context * persist_context)
{
    char const * string_value;
    c_tag_allocator * tag_allocator;
    bool result = false;
    long * string_id = static_cast<long *>(field_address);

    tag_allocator = persist_context->get_allocator();
    string_value = tag_allocator->string_id_get_string_const(*string_id);

    if (*string_id && string_value)
    {
        c_persist_stream * writer_stream;
        unsigned long text_length = strlen(string_value);

        writer_stream = chunk_writer->add_chunk(k_tag_string_id_chunk_tag, k_tag_string_id_chunk_version, text_length);

        if (writer_stream)
        {
            result = writer_stream->write(string_value, text_length);
            if (result)
            {
                chunk_writer->close_chunk(writer_stream);
            }
            else
            {
                chunk_writer->abort_chunk(writer_stream);
            }
        }
    }
    else
    {
        c_persist_stream * chunk_stream = chunk_writer->add_chunk(k_tag_string_id_chunk_tag, k_tag_string_id_chunk_version, 0);

        if (chunk_stream)
        {
            result = true;
            chunk_writer->close_chunk(chunk_stream);
        }
    }

    return result;
}

bool c_tag_string_id_editor::create(
    void * field_address,
    void const * definition,
    c_tag_persist_context * persist_context)
{
    bool success = true;
    long * string_id = static_cast<long *>(field_address);

    *string_id = 0;

    return success;
}

void c_tag_string_id_editor::dispose(
    void * field_address,
    void const * definition,
    c_tag_persist_context * persist_context)
{
    long * string_id = static_cast<long *>(field_address);
    c_tag_allocator * allocator = persist_context->get_allocator();

    allocator->string_id_release(*string_id);
}

bool c_tag_string_id_editor::read(
    void * struct_address,
    s_tag_struct_definition const * parent_definition,
    void * field_address,
    void const * definition,
    s_persist_chunk_header const * chunk_header,
    c_persist_stream * chunk_stream,
    c_tag_persist_context * persist_context)
{
    bool success = false;

    if (chunk_header->chunk_tag == k_tag_string_id_chunk_tag)
    {
        if (chunk_header->chunk_size > 0)
        {
            long * string_id = static_cast<long *>(field_address);
            char buffer[128];

            if (chunk_stream->read(buffer, MIN(chunk_header->chunk_size, sizeof(buffer))))
            {
                long id;
                c_tag_allocator * allocator;

                buffer[MIN(chunk_header->chunk_size, sizeof(buffer) - 1)] = '\0';
                allocator = persist_context->get_allocator();
                id = allocator->string_id_new(buffer);

                if (id != -1)
                {
                    *string_id = id;
                    success = true;
                }
            }
        }
        else
        {
            success = true;
        }
    }
    else
    {
        s_static_string<5> actual_tag_string;
        s_static_string<5> expected_tag_string;

        generate_event(
            _event_warning,
            "cannot read tag string_id, invalid chunk tag ('%s' should be '%s')",
            actual_tag_string.from_tag(chunk_header->chunk_tag),
            expected_tag_string.from_tag(k_tag_string_id_chunk_tag));
    }

    return success;
}

/* ---------- private code */
