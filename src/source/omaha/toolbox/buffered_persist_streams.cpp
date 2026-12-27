/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\buffered_persist_streams.cpp"

#include <ppcintrinsics.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\integer_math.h"
#include "omaha\toolbox\buffered_persist_streams.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_type>
void c_basic_buffer<t_type>::advance_start(unsigned long offset)
{
    assert_decomp(offset<=m_size, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\wrapped_arrays.h", 671);
    m_data = static_cast<t_type *>(offset_pointer(m_data, offset));
    m_size -= offset;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_buffered_write_stream::c_buffered_write_stream(
    c_persist_stream * stream,
    c_basic_buffer<void> buffer_storage,
    s_buffered_write_stream_stats * stats) :
    m_stream(stream),
    m_buffer_storage(buffer_storage),
    m_write_buffer(m_buffer_storage, 0, 0),
    m_flush_count(0),
    m_forward_seek_count(0),
    m_forward_seek_bytes(0),
    m_backward_seek_count(0),
    m_backward_seek_bytes(0),
    m_write_time_ticks(0),
    m_stats(stats)
{
    bool must_succeed = stream->get_absolute_position(&m_write_position);
    assert_tag_debug_untracked_jul_11_2011(33, must_succeed);
    m_highest_written_position = m_write_position;
    m_position = m_write_position;
    m_underlying_position = m_write_position;
}

c_buffered_write_stream::~c_buffered_write_stream(void)
{
    flush();
    if (m_stats != NULL)
    {
        m_stats->flush_count = m_flush_count;
        m_stats->forward_seek_count = m_forward_seek_count;
        m_stats->forward_seek_bytes = m_forward_seek_bytes;
        m_stats->backward_seek_count = m_backward_seek_count;
        m_stats->backward_seek_bytes = m_backward_seek_bytes;
        m_stats->write_time_seconds = static_cast<float>((static_cast<double>(m_write_time_ticks) / 49875.0) / 1000.0);
    }
}

bool c_buffered_write_stream::read(void * buffer, unsigned long size)
{
    halt_tag_debug_untracked_jul_11_2011(65, "not supported for write buffering!");
    return false;
}

bool c_buffered_write_stream::write(void const * buffer, unsigned long size)
{
    bool result = false;
    if (fill_buffer(m_position, buffer, size))
    {
        m_position += size;
        result = true;
    }
    return result;
}

bool c_buffered_write_stream::write_extend_to_position(void)
{
    bool result = true;
    if (!m_write_buffer.empty())
    {
        result = flush();
    }
    if (result)
    {
        result = m_stream->seek_absolute(m_position) && m_stream->write_extend_to_position();
    }
    return result;
}

bool c_buffered_write_stream::seek_absolute(unsigned long position)
{
    bool result = true;
    m_position = position;
    return result;
}

bool c_buffered_write_stream::reserve_write(unsigned long position, unsigned long size)
{
    if (m_write_buffer.empty())
    {
        fill_buffer(position, m_write_buffer.begin(), size);
    }
    else if (position == m_write_position + m_write_buffer.size() && buffer_bytes_left(position) >= size)
    {
        fill_buffer(position, m_buffer_storage.get_range(m_write_buffer.size(), size), size);
    }
    return true;
}

bool c_buffered_write_stream::seek_relative(long offset)
{
    return seek_absolute(m_position + offset);
}

bool c_buffered_write_stream::get_absolute_position(unsigned long * position)
{
    *position = m_position;
    return true;
}

bool c_buffered_write_stream::get_total_size(unsigned long * size)
{
    halt_tag_debug_untracked_jul_11_2011(171, "not supported for write buffering!");
    return false;
}

bool c_buffered_write_stream::needs_byteswapping(void)
{
    return m_stream->needs_byteswapping();
}

void c_buffered_write_stream::set_needs_byteswapping(bool needs_byteswapping)
{
    m_stream->set_needs_byteswapping(needs_byteswapping);
}

bool c_buffered_write_stream::flush(void)
{
    bool result = false;
    if (write_internal(m_write_position, m_write_buffer))
    {
        m_write_position += m_write_buffer.size();
        m_write_buffer = c_basic_buffer<void>(m_buffer_storage, 0, 0);
        m_flush_count++;
        result = true;
    }
    return result;
}

/* ---------- private code */

bool c_buffered_write_stream::write_internal(unsigned long write_position, c_basic_buffer<void const> data)
{
    bool result = false;
    __int64 start_time = __mftb();
    if (m_stream->seek_absolute(write_position) && m_stream->write(data.begin(), data.size()))
    {
        if (write_position > m_underlying_position)
        {
            m_forward_seek_count++;
            m_forward_seek_bytes += write_position - m_underlying_position;
        }
        else if (m_underlying_position > write_position)
        {
            m_backward_seek_count++;
            m_backward_seek_bytes += m_underlying_position - write_position;
        }
        m_underlying_position = write_position + data.size();
        m_highest_written_position = int_max(m_highest_written_position, m_underlying_position);
        __int64 end_time = __mftb();
        m_write_time_ticks += end_time - start_time;
        result = true;
    }
    return result;
}

bool c_buffered_write_stream::fill_buffer(unsigned long write_offset, void const * buffer, unsigned long size)
{
    if (write_offset < m_write_position ||
        write_offset > m_write_position + m_buffer_storage.size() ||
        (!is_buffer_window_wholly_uncommitted() && write_offset != m_write_position + m_write_buffer.size()))
    {
        flush();
        m_write_position = write_offset;
    }

    unsigned long next_write_offset = write_offset;
    c_basic_buffer<void const> data_remaining(buffer, size);
    bool success = true;
    while (!data_remaining.empty() && success)
    {
        unsigned long bytes_left = buffer_bytes_left(next_write_offset);
        if (bytes_left > 0)
        {
            c_basic_buffer<void const> input_buffer(
                data_remaining,
                0,
                bytes_left > data_remaining.size() ? data_remaining.size() : bytes_left);
            c_basic_buffer<void> write_buffer(m_buffer_storage, next_write_offset - m_write_position, input_buffer.size());
            if (write_buffer.begin() != input_buffer.begin())
            {
                copy_buffer(write_buffer, input_buffer);
            }
            data_remaining.advance_start(input_buffer.size());
            m_write_buffer = c_basic_buffer<void>(
                m_write_buffer.begin(),
                write_buffer.end() > m_write_buffer.end() ? write_buffer.end() : m_write_buffer.end());
            assert_tag_debug_untracked_jul_11_2011(301, m_write_buffer.begin()==m_buffer_storage.begin());
            assert_tag_debug_untracked_jul_11_2011(302, m_write_buffer.size()<=m_buffer_storage.size());
            next_write_offset += input_buffer.size();
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(309, !buffer_in_buffer(data_remaining, m_buffer_storage));
            flush();
            if (data_remaining.size() >= m_buffer_storage.size())
            {
                assert_tag_debug_untracked_jul_11_2011(316, m_write_buffer.empty());
                if (write_internal(next_write_offset, data_remaining))
                {
                    next_write_offset += data_remaining.size();
                    unsigned long check_position;
                    bool must_succeed = m_stream->get_absolute_position(&check_position);
                    assert_tag_debug_untracked_jul_11_2011(329, must_succeed);
                    assert_tag_debug_untracked_jul_11_2011(330, check_position==next_write_offset);
                    assert_tag_debug_untracked_jul_11_2011(331, m_write_buffer.empty());
                    data_remaining.advance_start(data_remaining.size());
                    success = true;
                }
                else
                {
                    success = false;
                }
            }
        }
    }
    return success;
}

unsigned long c_buffered_write_stream::buffer_bytes_left(unsigned long next_write_position) const
{
    assert_tag_debug_untracked_jul_11_2011(351, IN_RANGE_INCLUSIVE(next_write_position, m_write_position, m_write_position + m_buffer_storage.size()));
    return m_buffer_storage.size() - (next_write_position - m_write_position);
}

bool c_buffered_write_stream::is_buffer_window_wholly_uncommitted(void) const
{
    return m_write_position >= m_highest_written_position;
}
