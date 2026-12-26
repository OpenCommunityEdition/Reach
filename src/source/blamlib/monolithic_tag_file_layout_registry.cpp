/* ---------- headers */

#include "blamlib/monolithic_tag_file_layout_registry.h"
#include "core/corelib/config/version.h"
#include "core/corelib/cseries/cseries_events.h"
#include "omaha/tag_files/single_tag_file_layout.h"
#include "omaha/tag_files/tag_field_locator.h"
#include "omaha/tag_files/tag_group_fixup.h"
#include "omaha/toolbox/chunk_persist_streams.h"
#include <algorithm>

/* ---------- public code */

c_monolithic_tag_file_layout_registry::c_monolithic_tag_file_layout_registry(void) :
    m_any_resources_potentially_invalidated(true)
{
}

bool c_monolithic_tag_file_layout_registry::any_resources_potentially_invalidated(void)
{
    return m_any_resources_potentially_invalidated;
}

bool c_monolithic_tag_file_layout_registry::resources_still_valid(unsigned long group_tag)
{
    return std::binary_search(m_valid_resource_groups.begin(), m_valid_resource_groups.end(), group_tag);
}

bool c_monolithic_tag_file_layout_registry::save(c_persist_stream * stream, c_tag_group_dictionary * dictionary, c_single_tag_file_layout_writer * layout_writer)
{
    bool success = true;
    c_persist_chunk_writer group_chunk_writer(stream);
    for (s_tag_group const * group = NULL; (group = dictionary->get_next_tag_group(group)) != NULL;)
    {
        c_scoped_variable_chunk chunk(&group_chunk_writer);
        if (chunk.create_chunk())
        {
            c_event_context event_context("tags:monolithic_layout_registry:save", 0, "tag_group %s", group->name);
            layout_writer->write_layout_to_stream_as_chunk(chunk.get_chunk_stream(), group->header_block_definition);
            chunk.commit_chunk(group->group_tag, group->version);
        }
        else
        {
            success = false;
            break;
        }
    }

    // A failed chunk stops the loop, but the original writer always reports success.
    return true;
}

bool c_monolithic_tag_file_layout_registry::load(c_persist_stream * stream, c_tag_group_dictionary * dictionary, c_single_tag_file_layout_reader * layout_reader, c_allocation_interface * allocator)
{
    m_any_resources_potentially_invalidated = false;
    bool success = true;
    c_persist_chunk_iterator iterator(stream);
    while (iterator.next())
    {
        s_persist_chunk_header const * header = iterator.get_chunk_header();
        s_tag_group const * group = dictionary->find_tag_group_by_tag(header->chunk_tag);
        if (group && group->version == header->chunk_version)
        {
            c_event_context event_context("tags:monolithic_layout_registry:load", 0, "tag_group %s", group->name);
            c_persist_stream * chunk_stream = iterator.acquire_chunk_stream();
            {
                c_persist_chunk_iterator layout_iterator(chunk_stream);
                if (layout_iterator.next())
                {
                    c_persist_stream * layout_chunk_stream = layout_iterator.acquire_chunk_stream();
                    c_tag_group_fixupper * fixupper;
                    if (layout_reader->read_layout_and_fixupper_from_stream(version_get_build_number_sequence_identifier(),
                        layout_iterator.get_chunk_header(), layout_chunk_stream, group->header_block_definition, allocator, &fixupper))
                    {
                        if (fixupper->xsynced_resources_still_valid())
                        {
                            m_valid_resource_groups.new_element() = group->group_tag;
                        }
                        else
                        {
                            m_any_resources_potentially_invalidated = true;
                        }
                        layout_reader->dispose_fixupper(allocator, fixupper);
                    }
                    layout_iterator.release_chunk_stream();
                }
            }
            iterator.release_chunk_stream();
        }
    }

    std::sort(m_valid_resource_groups.begin(), m_valid_resource_groups.end());
    return success;
}
