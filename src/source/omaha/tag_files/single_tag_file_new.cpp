/* ---------- headers */

#include "omaha\tag_files\single_tag_file_new.h"

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\crc.h"
#include "omaha\tag_files\single_tag_file_layout.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_series.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\single_tag_file_new.cpp"

/* ---------- constants */

/* ---------- definitions */

#line 35
BYTE_SWAP_DEFINITION(s_single_tag_file_header, 1, 36, _4byte, _4byte, _4byte, _4byte, _4byte, _4byte, _4byte);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool read_tag_header_checksum(
    c_persist_stream * tag_persist_stream,
    s_tag_group const * group,
    unsigned long * out_checksum)
{
    assert_tag_debug_untracked_jul_11_2011(138, out_checksum);

    s_single_tag_file_header header;
    bool toggle_byteswapping;
    bool result = read_and_validate_tag_header(tag_persist_stream, group, &header, &toggle_byteswapping);
    if (result)
    {
        *out_checksum = header.checksum;
    }

    return result;
}

bool read_and_validate_tag_header(
    c_persist_stream * tag_persist_stream,
    s_tag_group const * group,
    s_single_tag_file_header * out_header,
    bool * out_toggle_byteswapping)
{
    assert_tag_debug_untracked_jul_11_2011(75, tag_persist_stream);
    assert_tag_debug_untracked_jul_11_2011(76, group);
    assert_tag_debug_untracked_jul_11_2011(77, out_header);
    assert_tag_debug_untracked_jul_11_2011(78, out_toggle_byteswapping);

    bool result = false;
    s_single_tag_file_header header;
    if (tag_persist_stream->read_typed(&header, 1))
    {
        bool valid_signature = false;
        if (header.header_signature == k_single_tag_file_header_signature)
        {
            *out_toggle_byteswapping = false;
            valid_signature = true;
        }
        else if (header.header_signature == k_single_tag_file_header_signature_byteswapped)
        {
            *out_toggle_byteswapping = true;
            byte_swap_type(&header, 1);
            valid_signature = true;
        }

        if (valid_signature)
        {
            if (header.group_tag != group->group_tag)
            {
                s_static_string<5> header_group_tag_string;
                s_static_string<5> expected_group_tag_string;
                generate_event(
                    _event_warning,
                    "tags: invalid tag file header, mismatched group tag ('%s' isn't '%s')",
                    header_group_tag_string.from_tag(header.group_tag),
                    expected_group_tag_string.from_tag(group->group_tag));
            }
            else if (header.group_version != group->version)
            {
                generate_event(
                    _event_warning,
                    "tags: old tag file header, unsupported group version ('%d' isn't '%d'), somehow you will need to recreate this tag",
                    header.group_version,
                    group->version);
            }
            else
            {
                *out_header = header;
                result = true;
            }
        }
        else
        {
            generate_event(_event_warning, "tags: BAD TAG FILE HEADER???");
        }
    }
    else
    {
        generate_event(_event_warning, "tags: NO TAG FILE HEADER???");
    }

    return result;
}

c_single_tag_file_block_stream::c_single_tag_file_block_stream(
    long build_number,
    c_allocation_interface * allocator,
    c_persist_stream * root_stream,
    c_persist_stream * block_chunk_list_stream,
    c_single_tag_file_layout_reader * layout_reader,
    s_tag_block_definition const * block_definition) :
    m_root_data_stream(),
    m_group_fixupper(NULL),
    m_layout_reader(layout_reader),
    m_allocator(allocator)
{
    assert_tag_debug_untracked_jul_11_2011(164, root_stream);
    assert_tag_debug_untracked_jul_11_2011(165, block_chunk_list_stream);

    load_from_stream(build_number, root_stream, block_chunk_list_stream, block_definition);
}

c_single_tag_file_block_stream::c_single_tag_file_block_stream(
    long build_number,
    c_allocation_interface * allocator,
    c_persist_chunk_iterator * parent_chunk_iterator,
    c_single_tag_file_layout_reader * layout_reader,
    s_tag_block_definition const * block_definition) :
    m_root_data_stream(),
    m_group_fixupper(NULL),
    m_layout_reader(layout_reader),
    m_allocator(allocator)
{
    assert_tag_debug_untracked_jul_11_2011(182, parent_chunk_iterator);

    c_typed_opaque_data<c_bounded_relative_persist_stream, 24, 4> chunk_stream;
    parent_chunk_iterator->open_chunk_stream(&chunk_stream);
    load_from_stream(build_number, chunk_stream.get()->get_parent_stream(), chunk_stream.get(), block_definition);
}

void c_single_tag_file_block_stream::load_from_stream(
    long build_number,
    c_persist_stream * root_stream,
    c_persist_stream * block_chunk_list_stream,
    s_tag_block_definition const * block_definition)
{
    c_persist_chunk_iterator chunk_iterator(root_stream, block_chunk_list_stream);
    if (chunk_iterator.next())
    {
        if (!m_layout_reader || load_tag_layout_and_fixupper_from_current_chunk(build_number, &chunk_iterator, block_definition))
        {
            if (chunk_iterator.next())
            {
                load_tag_root_data_stream(root_stream, &chunk_iterator);
            }
        }
    }
}

void c_single_tag_file_block_stream::signal_complete(void)
{
    if (m_group_fixupper)
    {
        assert_tag_debug_untracked_jul_11_2011(223, m_layout_reader);
        m_layout_reader->dispose_fixupper(m_allocator, m_group_fixupper);
        m_group_fixupper = NULL;
    }
}

c_single_tag_file_block_stream::~c_single_tag_file_block_stream(void)
{
    vassert_tag_debug_untracked_jul_11_2011(235, !m_group_fixupper, "forgot to call signal_complete()?");
}

c_tag_group_fixupper * c_single_tag_file_block_stream::get_group_fixupper(void)
{
    return m_group_fixupper;
}

c_persist_stream * c_single_tag_file_block_stream::get_root_data_stream(void)
{
    return m_root_data_stream.get();
}

bool c_single_tag_file_block_stream::load_tag_layout_and_fixupper_from_current_chunk(
    long build_number,
    c_persist_chunk_iterator * chunk_iterator,
    s_tag_block_definition const * block_definition)
{
    assert_tag_debug_untracked_jul_11_2011(257, m_layout_reader);
    assert_tag_debug_untracked_jul_11_2011(258, chunk_iterator);

    s_persist_chunk_header const * chunk_header = chunk_iterator->get_chunk_header();
    bool result = m_layout_reader->read_layout_and_fixupper_from_stream(
        build_number,
        chunk_header,
        chunk_iterator->acquire_chunk_stream(),
        block_definition,
        m_allocator,
        &m_group_fixupper);
    chunk_iterator->release_chunk_stream();

    return result;
}

bool c_single_tag_file_block_stream::load_tag_root_data_stream(
    c_persist_stream * root_stream,
    c_persist_chunk_iterator * chunk_iterator)
{
    assert_tag_debug_untracked_jul_11_2011(272, chunk_iterator);

    bool result = false;
    s_persist_chunk_header const * chunk_header = chunk_iterator->get_chunk_header();
    if (chunk_header->chunk_tag == k_single_tag_file_block_data_chunk_tag)
    {
        c_persist_stream * chunk_stream = chunk_iterator->acquire_chunk_stream();
        unsigned long chunk_position;
        if (chunk_stream->get_position_relative_to_stream(root_stream, &chunk_position))
        {
            m_root_data_stream.construct(root_stream, chunk_position, chunk_header->chunk_size);
            result = true;
        }
        else
        {
            generate_event(_event_warning, "failed to get the root data chunk's starting position relative to the chunk's root data stream");
        }
        chunk_iterator->release_chunk_stream();
    }
    else
    {
        s_static_string<5> chunk_tag_string;
        s_static_string<5> expected_chunk_tag_string;
        generate_event(
            _event_warning,
            "cannot find root data stream, invalid chunk tag ('%s' should be '%s')",
            chunk_tag_string.from_tag(chunk_header->chunk_tag),
            expected_chunk_tag_string.from_tag(k_single_tag_file_block_data_chunk_tag));
    }

    return result;
}

c_single_tag_file_reader::c_single_tag_file_reader(
    c_allocation_interface * allocator,
    s_tag_group const * group,
    c_single_tag_file_layout_reader * layout_reader,
    c_persist_stream * tag_persist_stream) :
    m_root_stream(),
    m_alternate_stream_iterator(),
    m_layout_reader(layout_reader),
    m_allocator(allocator)
{
    assert_tag_debug_untracked_jul_11_2011(313, tag_persist_stream);
    assert_tag_debug_untracked_jul_11_2011(314, !layout_reader || allocator);

    memset(&m_header, 0, sizeof(m_header));
    m_header.checksum = 0x0BADF00D;

    bool toggle_byteswapping;
    if (read_and_validate_tag_header(tag_persist_stream, group, &m_header, &toggle_byteswapping))
    {
        if (toggle_byteswapping)
        {
            tag_persist_stream->set_needs_byteswapping(!tag_persist_stream->needs_byteswapping());
        }

        switch (m_header.file_version)
        {
        case 0:
            m_root_stream.construct(
                m_header.build_number_sequence_identifier,
                allocator,
                tag_persist_stream,
                tag_persist_stream,
                m_layout_reader,
                group ? group->header_block_definition : NULL);
            break;

        case 1:
            {
                c_persist_chunk_iterator * chunk_iterator = m_alternate_stream_iterator.construct(tag_persist_stream);
                if (m_alternate_stream_iterator.get()->next())
                {
                    s_persist_chunk_header const * chunk_header = chunk_iterator->get_chunk_header();
                    if (chunk_header->chunk_tag == k_tag_file_root_data_stream_tag && chunk_header->chunk_version == 0)
                    {
                        m_root_stream.construct(
                            m_header.build_number_sequence_identifier,
                            allocator,
                            chunk_iterator,
                            m_layout_reader,
                            group ? group->header_block_definition : NULL);
                    }
                }
            }
            break;

        default:
            vassert_tag_debug_untracked_jul_11_2011(
                350,
                0,
                c_string_builder("unknown tag file version %d (WTF?\?\?\?)", m_header.file_version));
            break;
        }
    }
}

c_single_tag_file_reader::~c_single_tag_file_reader(void)
{
}

unsigned long c_single_tag_file_reader::get_checksum(void)
{
    return m_header.checksum;
}

c_tag_group_fixupper * c_single_tag_file_reader::get_group_fixupper(void)
{
    return m_root_stream.get()->get_group_fixupper();
}

c_persist_stream * c_single_tag_file_reader::get_root_data_stream(void)
{
    return m_root_stream.get()->get_root_data_stream();
}

void c_single_tag_file_reader::signal_complete(void)
{
    m_root_stream.get()->signal_complete();
}

bool c_single_tag_file_reader::open(void) const
{
    return m_root_stream.alive();
}

bool c_single_tag_file_reader::next(void)
{
    if (m_root_stream.alive())
    {
        m_root_stream.destruct();
    }

    bool result = m_alternate_stream_iterator.get()->next();
    return result;
}

unsigned long c_single_tag_file_reader::get_alternate_stream_tag(void)
{
    return m_alternate_stream_iterator.get()->get_chunk_header()->chunk_tag;
}

c_tag_file_read_interface * c_single_tag_file_reader::get_alternate_stream(
    s_tag_block_definition const * block_definition)
{
    c_tag_file_read_interface * result = m_root_stream.construct(
        m_header.build_number_sequence_identifier,
        m_allocator,
        m_alternate_stream_iterator.get(),
        m_layout_reader,
        block_definition);
    return result;
}

c_checksumed_unbounded_relative_persist_stream::c_checksumed_unbounded_relative_persist_stream(
    c_persist_stream * parent_stream,
    unsigned long base_position,
    bool need_checksum) :
    c_unbounded_relative_persist_stream(parent_stream, base_position),
    m_need_checksum(need_checksum)
{
    if (m_need_checksum)
    {
        m_checksum = crc_new();
    }
}

bool c_checksumed_unbounded_relative_persist_stream::write(
    void const * buffer,
    unsigned long size)
{
    bool result = false;
    if (c_relative_persist_stream_base::write(buffer, size))
    {
        if (m_need_checksum)
        {
            m_checksum = crc_checksum_buffer(m_checksum, buffer, size);
        }
        result = true;
    }
    else
    {
        generate_event(_event_error, "failed to write to tag file");
    }

    return result;
}

unsigned long c_checksumed_unbounded_relative_persist_stream::get_checksum(void) const
{
    assert_tag_debug_untracked_jul_11_2011(475, m_need_checksum);
    return m_checksum;
}

c_single_tag_file_block_stream_writer::c_single_tag_file_block_stream_writer(
    c_persist_stream * parent_stream,
    c_single_tag_file_layout_writer * layout_writer,
    unsigned long stream_tag,
    s_tag_block_definition const * block_definition,
    bool need_checksum) :
    m_stream_tag(stream_tag),
    m_chunk_writer(parent_stream),
    m_data_chunk_stream(),
    m_parent_stream(parent_stream)
{
    if (single_tag_file_write_layout_stream(layout_writer, &m_chunk_writer, block_definition))
    {
        c_persist_stream * data_stream = m_chunk_writer.add_variable_chunk();
        if (data_stream)
        {
            m_data_chunk_stream.construct(data_stream, 0, need_checksum);
        }
    }
    else
    {
        generate_event(
            _event_error,
            "tags:single_file_new:write: failed to write tag layout '%s'",
            block_definition->get_block_name());
    }
}

c_persist_stream * c_single_tag_file_block_stream_writer::get_data_stream(void)
{
    return m_data_chunk_stream.get();
}

c_persist_stream * c_single_tag_file_block_stream_writer::get_parent_stream(void)
{
    return m_parent_stream;
}

unsigned long c_single_tag_file_block_stream_writer::get_checksum(void) const
{
    return m_data_chunk_stream.get_const()->get_checksum();
}

unsigned long c_single_tag_file_block_stream_writer::get_stream_tag(void) const
{
    return m_stream_tag;
}

void c_single_tag_file_block_stream_writer::cancel(void)
{
    assert_tag_debug_untracked_jul_11_2011(534, m_data_chunk_stream.alive());
    m_chunk_writer.abort_variable_chunk(m_data_chunk_stream.get()->get_parent_stream());
    m_data_chunk_stream.destruct();
}

bool c_single_tag_file_block_stream_writer::close(void)
{
    assert_tag_debug_untracked_jul_11_2011(545, m_data_chunk_stream.alive());
    bool result = m_chunk_writer.commit_variable_chunk(
        k_single_tag_file_block_data_chunk_tag,
        k_single_tag_file_block_data_chunk_version,
        m_data_chunk_stream.get()->get_parent_stream());
    m_data_chunk_stream.destruct();

    return result;
}

c_single_tag_file_writer::c_single_tag_file_writer(
    s_tag_group const * tag_group,
    c_persist_stream * output_stream,
    c_single_tag_file_layout_writer * layout_writer) :
    m_output_stream(output_stream),
    m_layout_writer(layout_writer),
    m_chunk_writer(),
    m_tag_stream_writer(),
    m_committed_root_data_stream(false),
    m_tag_group(tag_group)
{
    assert_tag_debug_untracked_jul_11_2011(562, m_output_stream);
    assert_tag_debug_untracked_jul_11_2011(563, m_layout_writer);

    memset(&m_header, 0, sizeof(m_header));
    bool header_written = m_output_stream->get_absolute_position(&m_header_position) && m_output_stream->write_typed(&m_header, 1);
    if (header_written)
    {
        m_header.file_version = k_single_tag_file_current_version;
        m_header.build_number = version_get_build_number();
        m_header.build_number_sequence_identifier = version_get_build_number_sequence_identifier();
        m_header.group_tag = m_tag_group->group_tag;
        m_header.group_version = m_tag_group->version;
        m_header.header_signature = k_single_tag_file_header_signature;
        m_chunk_writer.construct(m_output_stream);
    }
    else
    {
        generate_event(_event_warning, "failed to write out tag header");
    }
}

void c_single_tag_file_writer::cancel(void)
{
    assert_tag_debug_untracked_jul_11_2011(592, m_tag_stream_writer.alive());
    m_tag_stream_writer.get()->cancel();
    if (m_chunk_writer.alive())
    {
        c_single_tag_file_block_stream_writer * tag_stream_writer = m_tag_stream_writer.get();
        c_persist_stream * parent_stream = tag_stream_writer->get_parent_stream();
        m_chunk_writer.get()->abort_variable_chunk(parent_stream);
    }
    m_tag_stream_writer.destruct();
}

bool c_single_tag_file_writer::commit(void)
{
    assert_tag_debug_untracked_jul_11_2011(611, m_committed_root_data_stream);
    assert_tag_debug_untracked_jul_11_2011(612, !m_tag_stream_writer.alive());

    bool result = false;
    if (m_output_stream->seek_absolute(m_header_position))
    {
        result = m_output_stream->write_typed(&m_header, 1);
        if (result)
        {
        }
        else
        {
            generate_event(_event_warning, "failed to write out final tag file header");
        }
    }
    else
    {
        generate_event(_event_warning, "failed to seek to the tag file header location");
    }

    return result;
}

s_tag_group const * c_single_tag_file_writer::get_tag_group(void) const
{
    return m_tag_group;
}

unsigned long c_single_tag_file_writer::get_checksum(void) const
{
    return m_header.checksum;
}

c_persist_stream * c_single_tag_file_writer::create_root_stream(void)
{
    assert_tag_debug_untracked_jul_11_2011(652, !m_committed_root_data_stream);
    c_persist_stream * result = create_data_stream(k_tag_file_root_data_stream_tag, m_tag_group->header_block_definition, true);
    return result;
}

c_persist_stream * c_single_tag_file_writer::create_alternate_data_stream(
    unsigned long alternate_data_tag,
    s_tag_block_definition const * block_definition)
{
    assert_tag_debug_untracked_jul_11_2011(663, m_committed_root_data_stream);
    assert_tag_debug_untracked_jul_11_2011(664, alternate_data_tag!=k_tag_file_root_data_stream_tag);
    c_persist_stream * result = create_data_stream(alternate_data_tag, block_definition, false);
    return result;
}

c_persist_stream * c_single_tag_file_writer::create_data_stream(
    unsigned long stream_tag,
    s_tag_block_definition const * block_definition,
    bool need_checksum)
{
    assert_tag_debug_untracked_jul_11_2011(675, !m_tag_stream_writer.alive());

    c_persist_stream * data_stream = NULL;
    c_persist_stream * stream = m_chunk_writer.get()->add_variable_chunk();
    if (stream)
    {
        m_tag_stream_writer.construct(stream, m_layout_writer, stream_tag, block_definition, need_checksum);
        data_stream = m_tag_stream_writer.get()->get_data_stream();
    }

    return data_stream;
}

bool c_single_tag_file_writer::commit_stream(
    c_persist_stream * stream)
{
    bool result = false;
    c_persist_chunk_writer * chunk_writer = m_chunk_writer.get();
    c_single_tag_file_block_stream_writer * tag_stream_writer = m_tag_stream_writer.get();
    unsigned long stream_checksum = (tag_stream_writer->get_stream_tag() == k_tag_file_root_data_stream_tag) ? tag_stream_writer->get_checksum() : 0;
    bool close_success = tag_stream_writer->close();
    if (close_success)
    {
        c_persist_stream * parent_stream = tag_stream_writer->get_parent_stream();
        unsigned long stream_tag = tag_stream_writer->get_stream_tag();
        result = chunk_writer->commit_variable_chunk(stream_tag, 0, parent_stream);
        if (result)
        {
            if (stream_tag == k_tag_file_root_data_stream_tag)
            {
                m_header.checksum = stream_checksum;
                m_committed_root_data_stream = true;
            }
        }
        else
        {
            generate_event(_event_warning, "failed to commit data chunk");
        }
    }

    m_tag_stream_writer.destruct();
    return result;
}

bool single_tag_file_write_layout_stream(
    c_single_tag_file_layout_writer * layout_writer,
    c_persist_chunk_writer * chunk_writer,
    s_tag_block_definition const * block_definition)
{
    assert_tag_debug_untracked_jul_11_2011(733, layout_writer);
    assert_tag_debug_untracked_jul_11_2011(734, chunk_writer);
    assert_tag_debug_untracked_jul_11_2011(735, block_definition);

    bool result = false;
    c_persist_stream * layout_stream = chunk_writer->add_variable_chunk();
    if (layout_stream)
    {
        result = layout_writer->write_layout_to_stream(layout_stream, block_definition);
        if (result)
        {
            unsigned long layout_tag = layout_writer->get_layout_tag();
            long layout_version = layout_writer->get_layout_version();
            result = chunk_writer->commit_variable_chunk(layout_tag, layout_version, layout_stream);
            if (!result)
            {
                generate_event(_event_warning, "failed to commit layout chunk");
            }
        }
        else
        {
            generate_event(_event_warning, "failed to write out tag layout");
        }
    }
    else
    {
        generate_event(_event_warning, "failed to create layout chunk");
    }

    return result;
}

c_single_use_tag_file_create_backend::c_single_use_tag_file_create_backend(
    c_persist_stream * output_stream,
    c_single_tag_file_layout_writer * layout_writer) :
    m_output_stream(output_stream),
    m_layout_writer(layout_writer),
    m_single_tag_file_writer()
{
}

c_tag_file_write_interface * c_single_use_tag_file_create_backend::create_tag_file(
    s_tag_group const * group,
    bool alternate_streams)
{
    c_tag_file_write_interface * result = NULL;
    if (!m_single_tag_file_writer.alive())
    {
        m_output_stream->set_needs_byteswapping(alternate_streams);
        result = m_single_tag_file_writer.construct(group, m_output_stream, m_layout_writer);
    }

    return result;
}

bool c_single_use_tag_file_create_backend::save_tag_file(
    c_tag_file_write_interface * write_interface,
    char const * name,
    unsigned long * out_checksum)
{
    bool result = false;
    if (m_single_tag_file_writer.alive())
    {
        result = m_single_tag_file_writer.get()->commit();
    }

    return result;
}

void c_single_use_tag_file_create_backend::cancel_save_tag_file(
    c_tag_file_write_interface * write_interface)
{
    assert_tag_debug_untracked_jul_11_2011(811, m_single_tag_file_writer.alive());
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
