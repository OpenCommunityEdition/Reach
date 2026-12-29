#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\chunk_persist_streams.cpp"

/* ---------- headers */

#include "omaha\toolbox\chunk_persist_streams.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\memory\persist.h"
#include "omaha\toolbox\simple_persist_streams.h"

BYTE_SWAP_DEFINITION(s_persist_chunk_header, 1, _4byte, _4byte, _4byte);

/* ---------- constants */

static unsigned long const k_invalid_stream_position = 0xFFFFFFFFUL;

/* ---------- definitions */

/* ---------- prototypes */

bool safe_chunk_header_increment(unsigned long position, unsigned long chunk_size);

/* ---------- globals */

/* ---------- public code */

c_persist_chunk_writer::c_persist_chunk_writer(c_persist_stream * persist_stream) :
    m_persist_stream(persist_stream),
    m_variable_chunk_available(true)
{
    assert_tag_debug_untracked_jul_11_2011(31, m_persist_stream);
    m_persist_stream->get_absolute_position(&m_stream_position);
}

c_persist_chunk_writer::~c_persist_chunk_writer(void)
{
    assert_tag_debug_untracked_jul_11_2011(41, m_variable_chunk_available);
}

c_persist_stream * c_persist_chunk_writer::add_chunk(unsigned long chunk_tag, long chunk_version, unsigned long chunk_size)
{
    assert_tag_debug_untracked_jul_11_2011(51, m_variable_chunk_available);
    c_persist_stream * chunk_stream = NULL;
    s_persist_chunk_header chunk_header;
    chunk_header.chunk_tag = chunk_tag;
    chunk_header.chunk_version = chunk_version;
    chunk_header.chunk_size = chunk_size;
    if (m_persist_stream->seek_absolute(m_stream_position) &&
        m_persist_stream->write_typed(&chunk_header, 1))
    {
        m_stream_position += sizeof(s_persist_chunk_header);
        chunk_stream = new c_bounded_relative_persist_stream(m_persist_stream, m_stream_position, chunk_size);
        m_stream_position += chunk_size;
    }
    else
    {
        s_static_string<5> tag_string;
        generate_event(_event_warning, "could not write header for variable chunk (%s, %d)", tag_string.from_tag(chunk_tag), chunk_version);
    }
    return chunk_stream;
}

void c_persist_chunk_writer::close_chunk(c_persist_stream * chunk_stream)
{
    delete chunk_stream;
}

void c_persist_chunk_writer::abort_chunk(c_persist_stream * chunk_stream)
{
    delete chunk_stream;
}

c_persist_stream * c_persist_chunk_writer::add_variable_chunk(void)
{
    assert_tag_debug_untracked_jul_11_2011(94, m_variable_chunk_available);
    c_persist_stream * chunk_stream = m_variable_chunk_stream.construct(
        m_persist_stream,
        m_stream_position + sizeof(s_persist_chunk_header));
    m_variable_chunk_available = false;
    return chunk_stream;
}

bool c_persist_chunk_writer::commit_variable_chunk(unsigned long chunk_tag, long chunk_version, c_persist_stream * chunk_stream)
{
    assert_tag_debug_untracked_jul_11_2011(107, !m_variable_chunk_available);
    bool success = false;
    unsigned long chunk_size;
    if (chunk_stream->get_total_size(&chunk_size))
    {
        s_persist_chunk_header chunk_header;
        chunk_header.chunk_tag = chunk_tag;
        chunk_header.chunk_version = chunk_version;
        chunk_header.chunk_size = chunk_size;
        if (m_persist_stream->seek_absolute(m_stream_position) &&
            m_persist_stream->write_typed(&chunk_header, 1))
        {
            m_stream_position += sizeof(s_persist_chunk_header);
            m_stream_position += chunk_size;
            success = m_persist_stream->seek_absolute(m_stream_position);
        }
        else
        {
            s_static_string<5> tag_string;
            generate_event(_event_warning, "could not write header for variable chunk (%s, %d)", tag_string.from_tag(chunk_tag), chunk_version);
        }
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(136, "unreachable");
    }
    m_variable_chunk_stream.destruct();
    m_variable_chunk_available = true;
    return success;
}

void c_persist_chunk_writer::abort_variable_chunk(c_persist_stream * chunk_stream)
{
    assert_tag_debug_untracked_jul_11_2011(148, !m_variable_chunk_available);
    m_variable_chunk_stream.destruct();
    m_variable_chunk_available = true;
    m_persist_stream->seek_absolute(m_stream_position);
}

void c_persist_chunk_reader::restore(c_persist_stream * persist_stream)
{
    assert_tag_debug_untracked_jul_11_2011(161, persist_stream);
    unsigned long total_size;
    if (persist_stream->get_total_size(&total_size))
    {
        unsigned long position = 0;
        while (position < total_size)
        {
            if (persist_stream->seek_absolute(position))
            {
                s_persist_chunk_header chunk_header;
                if (persist_stream->read_typed(&chunk_header, 1))
                {
                    position += sizeof(s_persist_chunk_header);
                    if (position + chunk_header.chunk_size <= total_size)
                    {
                        c_bounded_relative_persist_stream chunk_stream(persist_stream, position, chunk_header.chunk_size);
                        process_chunk(chunk_header.chunk_tag, chunk_header.chunk_version, &chunk_stream);
                        position += chunk_header.chunk_size;
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
    }
}

c_persist_chunk_iterator::c_persist_chunk_iterator(c_persist_stream * persist_stream) :
    m_root_stream(persist_stream),
    m_parent_stream(persist_stream),
    m_chunk_list_stream(persist_stream),
    m_chunk_list_base_position(0),
    m_done(false)
{
    assert_tag_debug_untracked_jul_11_2011(201, m_chunk_list_stream);
    m_chunk_list_stream->get_absolute_position(&m_chunk_list_position);
    m_chunk_stream.construct(m_parent_stream, k_invalid_stream_position, 0);
}

c_persist_chunk_iterator::c_persist_chunk_iterator(c_persist_stream * parent_stream, c_persist_stream * root_stream) :
    m_root_stream(root_stream),
    m_parent_stream(parent_stream),
    m_chunk_list_base_position(0),
    m_done(false)
{
    unsigned long parent_offset;
    bool root_stream_check = root_stream->get_position_relative_to_stream(parent_stream, &parent_offset);
    assert_tag_debug_untracked_jul_11_2011(218, root_stream_check);
    unsigned long total_size = 0;
    root_stream->get_total_size(&total_size);
    root_stream->get_absolute_position(&m_chunk_list_base_position);
    m_chunk_list_stream_storage.construct(parent_stream, parent_offset, total_size - m_chunk_list_base_position);
    m_chunk_list_stream = m_chunk_list_stream_storage.get();
    assert_tag_debug_untracked_jul_11_2011(227, m_chunk_list_stream);
    m_chunk_list_stream->get_absolute_position(&m_chunk_list_position);
    m_chunk_stream.construct(m_parent_stream, k_invalid_stream_position, 0);
}

c_persist_chunk_iterator::~c_persist_chunk_iterator(void)
{
    m_root_stream->seek_absolute(m_chunk_list_base_position + m_chunk_list_position);
}

bool safe_chunk_header_increment(unsigned long position, unsigned long chunk_size)
{
    bool safe = (position < position + sizeof(s_persist_chunk_header)) &&
        (position + sizeof(s_persist_chunk_header) <= position + sizeof(s_persist_chunk_header) + chunk_size);
    return safe;
}

bool c_persist_chunk_iterator::next(void)
{
    assert_tag_debug_untracked_jul_11_2011(256, m_chunk_stream_reference_count.unlocked());
    bool found = false;
    if (!m_done)
    {
        s_persist_chunk_header chunk_header;
        if (m_chunk_list_stream->seek_absolute(m_chunk_list_position) &&
            m_chunk_list_stream->read_typed(&chunk_header, 1) &&
            safe_chunk_header_increment(m_chunk_list_position, chunk_header.chunk_size))
        {
            m_chunk_header = chunk_header;
            m_chunk_stream.destruct();
            unsigned long ancestor_position;
            bool ancestor_position_success = m_chunk_list_stream->get_position_relative_to_stream(m_parent_stream, &ancestor_position);
            assert_tag_debug_untracked_jul_11_2011(278, ancestor_position_success);
            m_chunk_stream.construct(m_parent_stream, ancestor_position, chunk_header.chunk_size);
            m_chunk_list_position += sizeof(s_persist_chunk_header) + chunk_header.chunk_size;
            found = true;
        }
        else
        {
            m_done = true;
        }
    }
    return found;
}

bool c_persist_chunk_iterator::done(void) const
{
    return m_done;
}

s_persist_chunk_header const * c_persist_chunk_iterator::get_chunk_header(void) const
{
    return &m_chunk_header;
}

c_persist_stream * c_persist_chunk_iterator::acquire_chunk_stream(void)
{
    m_chunk_stream_reference_count.acquire();
    return m_chunk_stream.get();
}

void c_persist_chunk_iterator::release_chunk_stream(void)
{
    m_chunk_stream_reference_count.release();
}

void c_persist_chunk_iterator::open_chunk_stream(c_typed_opaque_data<c_bounded_relative_persist_stream, 24, 4> * out_chunk_stream)
{
    assert_tag_debug_untracked_jul_11_2011(324, out_chunk_stream);
    out_chunk_stream->construct(*m_chunk_stream.get());
}

c_scoped_variable_chunk::c_scoped_variable_chunk(c_persist_chunk_writer * chunk_writer) :
    m_chunk_created(false),
    m_chunk_writer(chunk_writer),
    m_chunk_stream(NULL)
{
    assert_tag_debug_untracked_jul_11_2011(338, chunk_writer);
}

c_scoped_variable_chunk::~c_scoped_variable_chunk(void)
{
    if (!m_chunk_created && m_chunk_stream)
    {
        m_chunk_writer->abort_variable_chunk(m_chunk_stream);
        m_chunk_stream = NULL;
    }
}

bool c_scoped_variable_chunk::create_chunk(void)
{
    if (!(m_chunk_stream == NULL) && !assert_handle("m_persist_stream==NULL", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 357))
    {
        if (assert_is_debugger_present())
        {
            __debugbreak();
        }
        else
        {
            assert_halt();
        }
    }
    m_chunk_stream = m_chunk_writer->add_variable_chunk();
    return m_chunk_stream != NULL;
}

c_persist_stream * c_scoped_variable_chunk::get_chunk_stream(void)
{
    if (!(m_chunk_stream != NULL) && !assert_handle("m_persist_stream!=NULL", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 367))
    {
        if (assert_is_debugger_present())
        {
            __debugbreak();
        }
        else
        {
            assert_halt();
        }
    }
    return m_chunk_stream;
}

bool c_scoped_variable_chunk::commit_chunk(unsigned long chunk_tag, long chunk_version)
{
    if (!(m_chunk_stream != NULL) && !assert_handle("m_persist_stream!=NULL", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 376))
    {
        if (assert_is_debugger_present())
        {
            __debugbreak();
        }
        else
        {
            assert_halt();
        }
    }
    bool success = m_chunk_writer->commit_variable_chunk(chunk_tag, chunk_version, m_chunk_stream);
    if (success)
    {
        m_chunk_stream = NULL;
    }
    return success;
}
