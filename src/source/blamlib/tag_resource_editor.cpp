/* ---------- headers */

#include "blamlib\tag_resource_editor.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\persist.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_resource_runtime.h"
#include "omaha\toolbox\chunk_persist_streams.h"

/* ---------- constants */

enum
{
    k_tag_resource_null_chunk_tag = 0x74670063, // 'tg\0c'
    k_tag_resource_xsynced_chunk_tag = 'tgxc',
    k_tag_resource_exploded_chunk_tag = 'tgrc',
    k_tag_resource_data_chunk_tag = 'tgdt',
    k_tag_resource_null_chunk_version = 0,
    k_tag_resource_exploded_chunk_version = 0,
    k_tag_resource_data_chunk_version = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_tag_resource_editor g_tag_resource_editor;

/* ---------- public code */

c_tag_field_editor * get_default_tag_resource_editor(void)
{
    return &g_tag_resource_editor;
}

bool c_tag_resource_editor::write(
    void * struct_address,
    void * field_address,
    void const * definition,
    c_persist_chunk_writer * chunk_writer,
    c_tag_persist_context * persist_context)
{
    c_tag_resource_persist_writer * resource_writer;
    bool success = true;

    resource_writer = persist_context->get_resource_writer();

    if (resource_writer)
    {
        s_tag_resource const * resource = static_cast<s_tag_resource const *>(field_address);

        if (resource_writer->resource_is_cached_for_xsync(resource))
        {
            write_xsynced_chunk(persist_context->get_scratch_allocator(), resource, chunk_writer, resource_writer);
        }
        else if (resource_writer->resource_available(resource))
        {
            write_exploded_chunk(resource, chunk_writer, persist_context, resource_writer);
        }
        else
        {
            write_null_chunk(resource, chunk_writer);
        }
    }
    else
    {
        generate_event(_event_warning, "this tag runtime does not support saving tag resources");
        success = false;
    }

    return success;
}

bool c_tag_resource_editor::create(
    void * field_address,
    void const * definition,
    c_tag_persist_context * persist_context)
{
    s_tag_resource * resource = static_cast<s_tag_resource *>(field_address);
    s_tag_resource_definition const * resource_definition = static_cast<s_tag_resource_definition const *>(definition);

    tag_resource_initialize(resource, resource_definition);

    return true;
}

void c_tag_resource_editor::dispose(
    void * field_address,
    void const * definition,
    c_tag_persist_context * persist_context)
{
    c_tag_resource_persist_reader * resource_reader = persist_context->get_resource_reader();

    if (resource_reader)
    {
        s_tag_resource * resource = static_cast<s_tag_resource *>(field_address);

        resource_reader->free_resource(resource);
    }
}

bool c_tag_resource_editor::read(
    void * struct_address,
    s_tag_struct_definition const * parent_definition,
    void * field_address,
    void const * definition,
    s_persist_chunk_header const * chunk_header,
    c_persist_stream * chunk_stream,
    c_tag_persist_context * persist_context)
{
    bool result = false;
    c_tag_resource_persist_reader * resource_reader = persist_context->get_resource_reader();

    if (resource_reader)
    {
        s_tag_resource * resource = static_cast<s_tag_resource *>(field_address);

        switch (chunk_header->chunk_tag)
        {
        case k_tag_resource_exploded_chunk_tag:
            result = read_exploded_chunk(resource, chunk_header, chunk_stream, persist_context, resource_reader);
            break;

        case k_tag_resource_xsynced_chunk_tag:
            result = read_xsynced_chunk(resource, chunk_header, chunk_stream, resource_reader);
            break;

        case k_tag_resource_null_chunk_tag:
            result = read_null_chunk(resource, chunk_header, chunk_stream, resource_reader);
            break;

        default:
            {
                s_static_string<5> actual_tag_string;

                generate_event(
                    _event_warning,
                    "cannot read tag resource, invalid chunk tag ('%s')",
                    actual_tag_string.from_tag(chunk_header->chunk_tag));
            }
            break;
        }
    }
    else
    {
        generate_event(_event_warning, "this tag runtime does not support loading tag resources");
    }

    return result;
}

/* ---------- private code */

bool c_tag_resource_editor::read_xsynced_chunk(
    s_tag_resource * resource,
    s_persist_chunk_header const * chunk_header,
    c_persist_stream * chunk_stream,
    c_tag_resource_persist_reader * resource_reader)
{
    bool result = false;

    if (chunk_header->chunk_tag == k_tag_resource_xsynced_chunk_tag && resource_reader)
    {
        result = resource_reader->restore_xsync_state_and_register(chunk_header->chunk_version, resource, chunk_stream);
        if (!result)
        {
            resource_reader->free_resource(resource);
        }
    }

    return result;
}

bool c_tag_resource_editor::write_xsynced_chunk(
    c_allocation_interface * allocator,
    s_tag_resource const * resource,
    c_persist_chunk_writer * chunk_writer,
    c_tag_resource_persist_writer * resource_writer)
{
    bool result = false;

    if (resource_writer)
    {
        c_scoped_variable_chunk variable_chunk(chunk_writer);

        if (variable_chunk.create_chunk())
        {
            c_persist_stream * chunk_stream = variable_chunk.get_chunk_stream();

            if (resource_writer->save_xsync_state(allocator, resource, chunk_stream))
            {
                unsigned long version = resource_writer->get_xsync_state_version();

                result = variable_chunk.commit_chunk(k_tag_resource_xsynced_chunk_tag, version);
            }
        }
    }

    return result;
}

bool c_tag_resource_editor::read_exploded_chunk(
    s_tag_resource * resource,
    s_persist_chunk_header const * chunk_header,
    c_persist_stream * chunk_stream,
    c_tag_persist_context * persist_context,
    c_tag_resource_persist_reader * resource_reader)
{
    bool result = false;

    if (chunk_header->chunk_tag == k_tag_resource_exploded_chunk_tag &&
        chunk_header->chunk_version == k_tag_resource_exploded_chunk_version &&
        resource_reader->allocate_resource(resource))
    {
        c_tag_field_editor_manager * manager = persist_context->get_editor_manager();
        s_tag_struct_definition const * struct_definition = manager->get_struct_from_resource_definition(resource->definition);
        c_tag_field_editor * struct_editor = manager->tag_struct_editor_get(struct_definition);
        void * resource_data = resource_reader->get_mutable_resource_data(resource);

        if (resource_data)
        {
            c_persist_chunk_iterator chunk_iterator(persist_context->get_root_data_stream(), chunk_stream);

            if (chunk_iterator.next() && chunk_iterator.get_chunk_header()->chunk_tag == k_tag_resource_data_chunk_tag)
            {
                c_persist_stream * data_stream = chunk_iterator.acquire_chunk_stream();

                result = data_stream->read_bs(
                    resource_data,
                    struct_definition->get_struct_size(),
                    1,
                    struct_definition->get_byte_swap_definition());
                chunk_iterator.release_chunk_stream();
            }

            if (result)
            {
                result = false;
                if (struct_editor->create(resource_data, struct_definition, persist_context))
                {
                    if (chunk_iterator.next())
                    {
                        result = struct_editor->read(
                            resource_data,
                            struct_definition,
                            resource_data,
                            struct_definition,
                            chunk_iterator.get_chunk_header(),
                            chunk_iterator.acquire_chunk_stream(),
                            persist_context);
                        chunk_iterator.release_chunk_stream();
                    }
                }
            }
        }

        if (!result)
        {
            resource_reader->free_resource(resource);
        }
    }

    return result;
}

bool c_tag_resource_editor::write_exploded_chunk(
    s_tag_resource const * resource,
    c_persist_chunk_writer * chunk_writer,
    c_tag_persist_context * persist_context,
    c_tag_resource_persist_writer * resource_writer)
{
    bool result = false;

    {
        c_scoped_variable_chunk variable_chunk(chunk_writer);

        if (variable_chunk.create_chunk())
        {
            c_persist_stream * chunk_stream = variable_chunk.get_chunk_stream();

            if (resource_writer->resource_available(resource))
            {
                c_tag_field_editor_manager * manager = persist_context->get_editor_manager();
                s_tag_struct_definition const * struct_definition = manager->get_struct_from_resource_definition(resource->definition);
                c_tag_field_editor * struct_editor = manager->tag_struct_editor_get(struct_definition);
                c_persist_chunk_writer sub_chunk_writer(chunk_stream);
                void * resource_data = resource_writer->get_resource_data(resource);

                if (resource_data)
                {
                {
                    c_scoped_variable_chunk data_chunk(&sub_chunk_writer);

                    if (data_chunk.create_chunk())
                    {
                        c_persist_stream * data_stream = data_chunk.get_chunk_stream();

                        if (data_stream->write_bs(
                                resource_data,
                                struct_definition->get_struct_size(),
                                1,
                                struct_definition->get_byte_swap_definition()))
                        {
                            result = data_chunk.commit_chunk(k_tag_resource_data_chunk_tag, k_tag_resource_data_chunk_version);
                        }
                    }
                }

                    if (result)
                    {
                        result = struct_editor->write(
                            resource_data,
                            resource_data,
                            struct_definition,
                            &sub_chunk_writer,
                            persist_context);
                    }
                }
            }

            if (result)
            {
                result = variable_chunk.commit_chunk(k_tag_resource_exploded_chunk_tag, k_tag_resource_exploded_chunk_version);
            }
        }
    }

    return result;
}

bool c_tag_resource_editor::read_null_chunk(
    s_tag_resource * resource,
    s_persist_chunk_header const * chunk_header,
    c_persist_stream * chunk_stream,
    c_tag_resource_persist_reader * resource_reader)
{
    bool result = false;

    if (chunk_header->chunk_tag == k_tag_resource_null_chunk_tag)
    {
        result = true;
    }

    return result;
}

bool c_tag_resource_editor::write_null_chunk(
    s_tag_resource const * resource,
    c_persist_chunk_writer * chunk_writer)
{
    bool result = false;

    {
        c_scoped_variable_chunk variable_chunk(chunk_writer);

        if (variable_chunk.create_chunk())
        {
            result = variable_chunk.commit_chunk(k_tag_resource_null_chunk_tag, k_tag_resource_null_chunk_version);
        }
    }

    return result;
}
