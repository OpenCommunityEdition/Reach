/* ---------- headers */

#include "blamlib\tag_api_interop_editor.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\memory\persist.h"
#include "omaha\tag_files\tag_api_interop.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\toolbox\chunk_persist_streams.h"

/* ---------- constants */

enum
{
    k_tag_interop_chunk_tag = 'ti][',
    k_tag_interop_chunk_version = 0,
    k_tag_interop_descriptor_chunk_tag = 'tid@',
    k_tag_interop_descriptor_chunk_version = 0,
    k_tag_interop_null_chunk_tag = 'ti00',
    k_tag_interop_null_chunk_version = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_tag_interop_editor g_tag_interop_editor;

/* ---------- public code */

bool c_tag_interop_editor::write(
    void * root_address,
    void * address,
    void const * definition,
    c_persist_chunk_writer * chunk_writer,
    c_tag_persist_context * context)
{
    bool result = false;
    {
        c_scoped_variable_chunk scoped_chunk(chunk_writer);

        if (scoped_chunk.create_chunk())
        {
            s_tag_interop * interop = static_cast<s_tag_interop *>(address);
            c_persist_stream * interop_stream = scoped_chunk.get_chunk_stream();
            c_tag_field_editor_manager * editor_mgr = context->get_editor_manager();
            s_tag_struct_definition const * descriptor_definition = editor_mgr->get_struct_from_interop_definition(interop->definition);
            c_tag_field_editor * struct_editor = editor_mgr->tag_struct_editor_get(descriptor_definition);
            c_persist_chunk_writer interop_chunk_writer(interop_stream);

            if (tag_interop_descriptor_exists(interop))
            {
                void * descriptor = tag_interop_descriptor_get_with_definition(interop, descriptor_definition);
                {
                    c_scoped_variable_chunk descriptor_chunk(&interop_chunk_writer);

                    if (descriptor_chunk.create_chunk())
                    {
                        c_persist_stream * descriptor_stream = descriptor_chunk.get_chunk_stream();

                        if (descriptor_stream->write_bs(
                            descriptor,
                            descriptor_definition->get_struct_size(),
                            1,
                            descriptor_definition->get_byte_swap_definition()))
                        {
                            result = descriptor_chunk.commit_chunk(k_tag_interop_descriptor_chunk_tag, k_tag_interop_descriptor_chunk_version);
                        }
                    }
                }

                if (result)
                {
                    result = struct_editor->write(
                        descriptor,
                        descriptor,
                        descriptor_definition,
                        &interop_chunk_writer,
                        context);
                }
            }
            else
            {
                c_persist_stream * null_chunk = interop_chunk_writer.add_chunk(k_tag_interop_null_chunk_tag, k_tag_interop_null_chunk_version, 0);
                interop_chunk_writer.close_chunk(null_chunk);
                result = true;
            }

            if (result)
            {
                result = scoped_chunk.commit_chunk(k_tag_interop_chunk_tag, k_tag_interop_chunk_version);
            }
            else
            {
                generate_event(_event_warning, "tags:write: failed to write out interop on save");
            }
        }
    }

    return result;
}

bool c_tag_interop_editor::create(
    void * address,
    void const * definition,
    c_tag_persist_context * context)
{
    s_tag_interop * interop = static_cast<s_tag_interop *>(address);
    s_tag_interop_definition const * interop_definition = static_cast<s_tag_interop_definition const *>(definition);

    tag_interop_initialize(interop, interop_definition);
    return true;
}

void c_tag_interop_editor::dispose(
    void * address,
    void const * definition,
    c_tag_persist_context * context)
{
    s_tag_interop * interop = static_cast<s_tag_interop *>(address);

    tag_interop_destroy(interop);
}

bool c_tag_interop_editor::read(
    void * root_address,
    s_tag_struct_definition const * struct_definition,
    void * address,
    void const * definition,
    s_persist_chunk_header const * chunk_header,
    c_persist_stream * chunk_stream,
    c_tag_persist_context * context)
{
    bool result = false;

    if (chunk_header->chunk_tag == k_tag_interop_chunk_tag && chunk_header->chunk_version == k_tag_interop_chunk_version)
    {
        c_tag_field_editor * value_editor;
        s_tag_interop * interop_field;
        c_tag_allocator * allocator;
        c_tag_field_editor_manager * editor_manager;
        s_tag_struct_definition const * descriptor_def;

        interop_field = static_cast<s_tag_interop *>(address);
        editor_manager = context->get_editor_manager();
        allocator = context->get_allocator();
        descriptor_def = editor_manager->get_struct_from_interop_definition(interop_field->definition);
        value_editor = editor_manager->tag_struct_editor_get(descriptor_def);
        c_persist_chunk_iterator iterator(context->get_root_data_stream(), chunk_stream);

        if (iterator.next())
        {
            if (iterator.get_chunk_header()->chunk_tag == k_tag_interop_descriptor_chunk_tag)
            {
                c_persist_stream * descriptor_stream;
                void * descriptor_data;

                descriptor_data = allocator->allocate(
                    descriptor_def->get_struct_size(),
                    descriptor_def->get_alignment_bits(),
                    interop_field->definition->get_interop_name(),
                    0);
                descriptor_stream = iterator.acquire_chunk_stream();

                result = descriptor_stream->read_bs(
                    descriptor_data,
                    descriptor_def->get_struct_size(),
                    1,
                    descriptor_def->get_byte_swap_definition());
                iterator.release_chunk_stream();

                if (value_editor->create(descriptor_data, descriptor_def, context))
                {
                    if (iterator.next())
                    {
                        result = value_editor->read(
                            descriptor_data,
                            descriptor_def,
                            descriptor_data,
                            descriptor_def,
                            iterator.get_chunk_header(),
                            iterator.acquire_chunk_stream(),
                            context);
                        iterator.release_chunk_stream();
                    }
                }

                if (result)
                {
                    interop_field->descriptor = descriptor_data;
                }
                else
                {
                    allocator->deallocate(descriptor_data, descriptor_def->get_alignment_bits(), 0);
                }
            }
            else if (iterator.get_chunk_header()->chunk_tag == k_tag_interop_null_chunk_tag)
            {
                result = true;
            }
        }
    }

    return result;
}

c_tag_field_editor * get_default_tag_interop_editor(void)
{
    return &g_tag_interop_editor;
}

/* ---------- private code */
