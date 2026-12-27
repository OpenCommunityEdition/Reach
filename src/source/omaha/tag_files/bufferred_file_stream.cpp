/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\bufferred_file_stream.cpp"

#include <string.h>
#include <ppcintrinsics.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\tag_files\bufferred_file_stream.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_buffered_read_stream::c_buffered_read_stream(c_persist_stream * stream, unsigned __int64 * in_out_bytes_read_counter)
{
    initialize(stream, in_out_bytes_read_counter);
}

c_buffered_read_stream::c_buffered_read_stream(e_dont_initialize_yet)
{
}

void c_buffered_read_stream::initialize(c_persist_stream * stream, unsigned __int64 * in_out_bytes_read_counter)
{
    m_stream = stream;
    m_buffer_valid_bytes = 0;
    m_buffer_position = 0;
    m_buffer_stream_position = 0;
    m_bytes_read_counter = in_out_bytes_read_counter;
    m_blocking_ticks = 0;
    assert_tag_debug_untracked_jul_11_2011(38, in_out_bytes_read_counter);
    bool size_success = m_stream->get_total_size(&m_stream_size);
    assert_tag_debug_untracked_jul_11_2011(40, size_success);
}

c_buffered_read_stream::~c_buffered_read_stream(void)
{
}

float c_buffered_read_stream::get_blocking_time(void) const
{
    return static_cast<float>((static_cast<double>(m_blocking_ticks) / 49875.0) / 1000.0);
}

bool c_buffered_read_stream::read(void * buffer, unsigned long size)
{
    bool success = true;
    if (size != 0)
    {
        void * destination = buffer;
        long remaining = size;
        while (success && remaining > 0)
        {
            long bytes_read = 0;
            if (buffer_bytes_left() > 0)
            {
                bytes_read = consume_buffer(destination, remaining);
            }
            else if (remaining >= k_buffer_size)
            {
                unsigned long direct_read_size = remaining - (remaining % k_buffer_size);
                __int64 start_time = __mftb();
                if (m_stream->read(destination, direct_read_size))
                {
                    *m_bytes_read_counter += direct_read_size;
                    bytes_read = direct_read_size;
                    __int64 finish_time = __mftb();
                    m_blocking_ticks += finish_time - start_time;
                }
                else
                {
                    generate_event(_event_warning, "tags:single_file_new:read: buffered read failed %d bytes", direct_read_size);
                    success = false;
                }
            }
            else
            {
                success = refill_buffer_from_stream() && buffer_bytes_left() > 0;
            }
            remaining -= bytes_read;
            destination = offset_pointer(destination, bytes_read);
        }
    }
    return success;
}

bool c_buffered_read_stream::write(void const * buffer, unsigned long size)
{
    halt_tag_debug_untracked_jul_11_2011(116, "unsupported operation on buffered file stream");
    return false;
}

bool c_buffered_read_stream::write_extend_to_position(void)
{
    halt_tag_debug_untracked_jul_11_2011(124, "unsupported operation on buffered file stream");
    return false;
}

bool c_buffered_read_stream::seek_relative(long offset)
{
    bool success = false;
    if (buffer_bytes_left() > 0 && update_buffer_position(offset))
    {
        success = true;
    }
    else
    {
        flush_buffer();
        success = m_stream->seek_relative(offset);
    }
    return success;
}

bool c_buffered_read_stream::seek_absolute(unsigned long position)
{
    bool success = false;
    if (buffer_bytes_left() > 0 && update_buffer_position(position - current_buffer_stream_position()))
    {
        success = true;
    }
    else
    {
        flush_buffer();
        success = m_stream->seek_absolute(position);
    }
    return success;
}

bool c_buffered_read_stream::get_absolute_position(unsigned long * out_position)
{
    assert_tag_debug_untracked_jul_11_2011(168, out_position);
    bool success = m_stream->get_absolute_position(out_position);
    if (success && buffer_bytes_left() > 0)
    {
        *out_position -= buffer_bytes_left();
        assert_tag_debug_untracked_jul_11_2011(176, *out_position==current_buffer_stream_position());
    }
    return success;
}

bool c_buffered_read_stream::get_total_size(unsigned long * out_size)
{
    return m_stream->get_total_size(out_size);
}

bool c_buffered_file_stream::is_open(void) const
{
    return m_file_stream.is_open();
}

s_file_reference const * c_buffered_file_stream::get_file_reference_const(void) const
{
    return m_file_stream.get_file_reference_const();
}

/* ---------- private code */

bool c_buffered_read_stream::refill_buffer_from_stream(void)
{
    bool success = true;
    flush_buffer();
    success = success && m_stream->get_absolute_position(&m_buffer_stream_position);
    {
        __int64 start_time = __mftb();
        unsigned long bytes_to_read = (m_buffer.get_total_element_size() > (m_stream_size - m_buffer_stream_position))
            ? (m_stream_size - m_buffer_stream_position)
            : m_buffer.get_total_element_size();
        success = success && m_stream->read(m_buffer.get_elements(), bytes_to_read);
        __int64 finish_time = __mftb();
        m_blocking_ticks += finish_time - start_time;
        if (success)
        {
            m_buffer_valid_bytes = bytes_to_read;
            *m_bytes_read_counter += bytes_to_read;
        }
    }
    return success;
}

void c_buffered_read_stream::flush_buffer(void)
{
    m_buffer_valid_bytes = 0;
    m_buffer_position = 0;
}

bool c_buffered_read_stream::update_buffer_position(long offset)
{
    bool valid = (buffer_bytes_left() > 0 &&
        (m_buffer_position + offset) >= 0 &&
        (m_buffer_position + offset) <= m_buffer_valid_bytes);
    if (valid)
    {
        m_buffer_position += offset;
    }
    return valid;
}

long c_buffered_read_stream::consume_buffer(void * destination, long requested_bytes)
{
    long bytes_to_copy = (requested_bytes > buffer_bytes_left()) ? buffer_bytes_left() : requested_bytes;
    memcpy(destination, &m_buffer[m_buffer_position], bytes_to_copy);
    m_buffer_position += bytes_to_copy;
    return bytes_to_copy;
}

long c_buffered_read_stream::buffer_bytes_left(void) const
{
    return m_buffer_valid_bytes - m_buffer_position;
}

unsigned long c_buffered_read_stream::current_buffer_stream_position(void) const
{
    assert_tag_debug_untracked_jul_11_2011(290, buffer_bytes_left()>0);
    return m_buffer_stream_position + m_buffer_position;
}

c_buffered_file_stream::c_buffered_file_stream(s_file_reference const * reference, unsigned long flags, unsigned __int64 * in_out_bytes_read_counter) :
    c_buffered_read_stream(_dont_initialize_yet),
    m_file_stream(reference, flags)
{
    if (is_open())
    {
        initialize(&m_file_stream, in_out_bytes_read_counter);
    }
}
