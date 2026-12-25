#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_file_layout_persist.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_file_layout_persist.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\memory\persist.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_fixup.h"
#include "omaha\tag_files\tag_groups.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool tag_file_read_into_block(s_tag_persist_parameters const * parameters, c_tag_file_read_interface * read_interface, bool editing, s_tag_block * out_block)
{
    bool success = false;

    if (read_interface)
    {
        c_tag_group_fixupper * group_fixupper = read_interface->get_group_fixupper();

        if (group_fixupper)
        {
            s_tag_block source_block;
            tag_block_initialize(&source_block, group_fixupper->get_source_block_definition());
            c_persist_stream * root_data_stream = read_interface->get_root_data_stream();

            if (root_data_stream)
            {
                c_tag_group_files_persist_context context(root_data_stream, parameters, editing);

                success = tag_block_load_from_context(&source_block, &context);
                if (!success)
                {
                    generate_event(_event_warning, "failed to load tag from context");
                }
            }
            else
            {
                generate_event(_event_warning, "failed to get data stream '%s' from tag file", group_fixupper->get_destination_block_definition()->get_block_name());
            }

            if (success)
            {
                tag_block_initialize(out_block, group_fixupper->get_destination_block_definition());

                s_tag_fixup_context fixup_context;
                fixup_context.allocator = parameters->tag_allocator;
                fixup_context.resource_reader = parameters->resource_reader;
                fixup_context.needs_byteswapping = root_data_stream->needs_byteswapping();

                success = group_fixupper->fixup_tag(&source_block, out_block, &fixup_context);
                if (!success)
                {
                    generate_event(_event_warning, "failed to fixup tag stream '%s'", group_fixupper->get_destination_block_definition()->get_block_name());
                }
            }
        }

        read_interface->signal_complete();
    }

    return success;
}

c_tag_group_files_persist_context::c_tag_group_files_persist_context(c_persist_stream * root_data_stream, s_tag_persist_parameters const * persist_parameters, bool editing) :
    m_root_data_stream(root_data_stream),
    m_persist_parameters(persist_parameters),
    m_editing(editing),
    m_for_checkpoint(false)
{
}

c_persist_stream * c_tag_group_files_persist_context::get_root_data_stream(void)
{
    return m_root_data_stream;
}

c_tag_field_editor_manager * c_tag_group_files_persist_context::get_editor_manager(void)
{
    return m_persist_parameters->editor_manager;
}

c_tag_allocator * c_tag_group_files_persist_context::get_allocator(void)
{
    return m_persist_parameters->tag_allocator;
}

c_allocation_interface * c_tag_group_files_persist_context::get_scratch_allocator(void)
{
    return m_persist_parameters->scratch_allocator;
}

c_tag_resource_persist_reader * c_tag_group_files_persist_context::get_resource_reader(void)
{
    return m_persist_parameters->resource_reader;
}

c_tag_resource_persist_writer * c_tag_group_files_persist_context::get_resource_writer(void)
{
    return m_persist_parameters->resource_writer;
}

e_runtime_platform_type c_tag_group_files_persist_context::get_runtime_platform(void)
{
    return m_persist_parameters->runtime_platform;
}

bool c_tag_group_files_persist_context::editing(void)
{
    return m_editing;
}

bool c_tag_group_files_persist_context::for_checkpoint(void)
{
    return m_for_checkpoint;
}

bool tag_load_new(s_tag_persist_parameters * persist_parameters, c_tag_file_read_backend * read_backend, bool editing, e_tag_file_open_result * out_open_result, bool * out_unknown, unsigned long * out_checksum, s_tag_group const * group, char const * path, s_tag_block * out_block, c_tag_alternate_stream_consumer * stream_consumer)
{
    assert_tag_debug_untracked_jul_11_2011(178, read_backend);
    assert_tag_debug_untracked_jul_11_2011(179, persist_parameters);

    bool success = out_block == NULL;
    c_tag_file_alternate_stream_read_iterator * alternate_stream_iterator = NULL;

    if (strcmp(path, "objects\\weapons\\pistol\\magnum\\magnum") == 0 && group->group_tag == 'coll')
    {
        long breakpoint = 0;
        breakpoint = breakpoint;
    }

    c_tag_file_read_interface * tag_file = read_backend->load_tag_file(persist_parameters->scratch_allocator, group, path, out_unknown, out_checksum, out_open_result, &alternate_stream_iterator);

    if (strcmp(path, "objects\\weapons\\pistol\\magnum\\magnum") == 0 && group->group_tag == 'coll')
    {
        c_tag_group_fixupper * group_fixupper = tag_file->get_group_fixupper();
        group_fixupper = group_fixupper;
    }

    if (tag_file && out_block)
    {
        success = tag_file_read_into_block(persist_parameters, tag_file, editing, out_block);
    }

    if (stream_consumer && alternate_stream_iterator)
    {
        while (stream_consumer->wants_streams() && alternate_stream_iterator->next())
        {
            unsigned long stream_tag = alternate_stream_iterator->get_alternate_stream_tag();
            s_tag_block_definition const * definition;
            s_tag_block * destination_block = stream_consumer->get_stream_block(stream_tag, &definition);

            if (destination_block)
            {
                c_tag_file_read_interface * stream_reader = alternate_stream_iterator->get_alternate_stream(definition);
                bool read_success = tag_file_read_into_block(persist_parameters, stream_reader, true, destination_block);

                if (!read_success)
                {
                    generate_event(_event_warning, "failed to read stream '%s'", definition->get_block_name());
                }
            }
        }
    }

    if (tag_file)
    {
        read_backend->release_tag_file(group, path, tag_file);
    }

    return success;
}

bool tag_load_new_from_backend(s_tag_read_parameters * parameters, c_tag_file_read_backend * read_backend, c_tag_file_resource_backend * resource_backend, bool editing, e_tag_file_open_result * out_open_result, bool * out_unknown, unsigned long * out_checksum, s_tag_group const * group, char const * path, s_tag_block * out_block, c_tag_alternate_stream_consumer * stream_consumer)
{
    c_tag_resource_persist_reader * reader = resource_backend ? resource_backend->get_persist_reader(group, path) : NULL;
    s_tag_persist_parameters persist_parameters;

    persist_parameters.scratch_allocator = parameters->scratch_allocator;
    persist_parameters.tag_allocator = parameters->tag_allocator;
    persist_parameters.editor_manager = parameters->editor_manager;
    persist_parameters.runtime_platform = parameters->runtime_platform;
    persist_parameters.resource_reader = reader;
    persist_parameters.resource_writer = NULL;

    bool success = tag_load_new(&persist_parameters, read_backend, editing, out_open_result, out_unknown, out_checksum, group, path, out_block, stream_consumer);

    if (resource_backend)
    {
        resource_backend->release_persist_reader(group, path, reader);
    }

    return success;
}

bool tag_save_new(s_tag_persist_parameters * persist_parameters, c_tag_file_create_backend * create_backend, s_tag_group const * group, char const * path, bool unknown, s_tag_block * block, unsigned long * out_new_checksum, c_tag_alternate_stream_iterator * stream_iterator)
{
    assert_tag_debug_untracked_jul_11_2011(320, persist_parameters);
    assert_tag_debug_untracked_jul_11_2011(322, create_backend);
    assert_tag_debug_untracked_jul_11_2011(323, out_new_checksum);

    bool success = false;
    c_tag_file_write_interface * tag_file_write_interface = create_backend->create_tag_file(group, unknown);

    if (tag_file_write_interface)
    {
        c_persist_stream * root_stream = tag_file_write_interface->create_root_stream();

        if (root_stream)
        {
            success = tag_file_write_from_block(root_stream, persist_parameters, block);
            if (success)
            {
                success = tag_file_write_interface->commit_stream(root_stream);
            }
        }

        if (stream_iterator)
        {
            while (success && stream_iterator->next())
            {
                unsigned long stream_tag = stream_iterator->get_stream_tag();
                s_tag_block * stream_block = stream_iterator->get_stream_block();

                if (stream_block)
                {
                    if (stream_block->count > 0)
                    {
                        c_persist_stream * alternate_data_stream = tag_file_write_interface->create_alternate_data_stream(stream_tag, stream_block->definition);

                        if (alternate_data_stream)
                        {
                            success = tag_file_write_from_block(alternate_data_stream, persist_parameters, stream_block);
                            if (success)
                            {
                                success = tag_file_write_interface->commit_stream(alternate_data_stream);
                            }
                        }
                    }
                }
                else
                {
                    success = false;
                }
            }
        }

        if (success)
        {
            success = create_backend->save_tag_file(tag_file_write_interface, path, out_new_checksum);
        }
        else
        {
            create_backend->cancel_save_tag_file(tag_file_write_interface);
        }
    }

    return success;
}

bool tag_file_write_from_block(c_persist_stream * stream, s_tag_persist_parameters * persist_parameters, s_tag_block * block)
{
    bool success = false;

    if (stream)
    {
        c_tag_group_files_persist_context context(stream, persist_parameters, false);
        success = tag_block_save_into_context(block, &context);
    }

    return success;
}

/* ---------- private code */
