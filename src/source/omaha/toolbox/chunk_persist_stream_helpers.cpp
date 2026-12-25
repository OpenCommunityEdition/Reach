#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\chunk_persist_stream_helpers.cpp"

/* ---------- headers */

#include "omaha\toolbox\chunk_persist_stream_helpers.h"

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\toolbox\chunk_persist_streams.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool persist_chunk_with_archiver(c_persist_archiver const * archiver, c_typed_pointer_holder & object, c_persist_chunk_writer * chunk_writer)
{
    bool success = false;
    c_persist_stream * chunk_stream = chunk_writer->add_variable_chunk();
    if (chunk_stream)
    {
        bool persisted = persist_chunk_with_archiver_explicit(archiver, object, chunk_stream);
        if (persisted)
        {
            success = chunk_writer->commit_variable_chunk(archiver->get_chunk_tag(), archiver->get_chunk_version(), chunk_stream);
        }
        else
        {
            chunk_writer->abort_variable_chunk(chunk_stream);
        }
    }
    return success;
}

bool persist_chunk_with_archiver_explicit(c_persist_archiver const * archiver, c_typed_pointer_holder & object, c_persist_stream * persist_stream)
{
    c_event_context context("", 0, "%s", archiver->get_description());
    bool success = archiver->persist(object, persist_stream);
    if (!success)
    {
        generate_event(_event_warning, "archiver '%s' failed in ::persist", archiver->get_description());
    }
    return success;
}

bool restore_chunk_with_archiver(c_persist_archiver const * archiver, c_typed_pointer_holder & object, c_persist_chunk_iterator * chunk_iterator)
{
    bool success = false;
    s_persist_chunk_header const * chunk_header = chunk_iterator->get_chunk_header();
    c_persist_stream * chunk_stream = chunk_iterator->acquire_chunk_stream();
    success = restore_chunk_with_archiver_explicit(archiver, object, chunk_header, chunk_stream);
    chunk_iterator->release_chunk_stream();
    return success;
}

bool restore_chunk_with_archiver_explicit(c_persist_archiver const * archiver, c_typed_pointer_holder & object, s_persist_chunk_header const * chunk_header, c_persist_stream * persist_stream)
{
    c_event_context context("", 0, "%s", archiver->get_description());
    bool success = false;
    if (archiver->can_handle_chunk(chunk_header->chunk_tag, chunk_header->chunk_version))
    {
        if (archiver->restore(chunk_header, object, persist_stream))
        {
            success = true;
        }
        else
        {
            s_static_string<5> tag_string;
            generate_event(_event_warning, "archiver '%s' failed reading chunk (%s, %d)", archiver->get_description(), tag_string.from_tag(chunk_header->chunk_tag), chunk_header->chunk_version);
        }
    }
    else
    {
        s_static_string<5> tag_string;
        generate_event(_event_warning, "archiver '%s' cannot handle chunk (%s, %d)", archiver->get_description(), tag_string.from_tag(chunk_header->chunk_tag), chunk_header->chunk_version);
    }
    return success;
}

bool save_or_restore_with_archiver(c_persist_archiver const * archiver, c_typed_pointer_holder & object, c_persist_stream * persist_stream, e_chunk_archive_action action)
{
    bool success = false;
    switch (action)
    {
    case _chunk_archive_action_save:
    {
        c_persist_chunk_writer chunk_writer(persist_stream);
        success = persist_chunk_with_archiver(archiver, object, &chunk_writer);
        break;
    }
    case _chunk_archive_action_restore:
    {
        c_persist_stream * ancestor_stream = persist_stream->get_ancestor_stream();
        c_persist_chunk_iterator chunk_iterator(ancestor_stream, persist_stream);
        if (chunk_iterator.next())
        {
            success = restore_chunk_with_archiver(archiver, object, &chunk_iterator);
        }
        break;
    }
    default:
        halt_tag_debug_untracked_jul_11_2011(133, "unreachable");
        break;
    }
    return success;
}

/* ---------- private code */
