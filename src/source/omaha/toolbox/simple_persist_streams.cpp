#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\simple_persist_streams.cpp"

/* ---------- headers */

#include "omaha\toolbox\simple_persist_streams.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\files_windows.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_simple_persist_stream_base::c_simple_persist_stream_base(void) :
    m_needs_byteswapping(false)
{
}

c_simple_persist_stream_base::c_simple_persist_stream_base(bool needs_byteswapping) :
    m_needs_byteswapping(needs_byteswapping)
{
}

bool c_simple_persist_stream_base::needs_byteswapping(void)
{
    return m_needs_byteswapping;
}

void c_simple_persist_stream_base::set_needs_byteswapping(bool needs_byteswapping)
{
    m_needs_byteswapping = needs_byteswapping;
}

c_used_size_only_stream::c_used_size_only_stream(void) :
    m_write_count(0),
    m_total_size(0),
    m_position(0)
{
}

bool c_used_size_only_stream::read(void * buffer, unsigned long buffer_length)
{
    halt_tag_debug_untracked_jul_11_2011(45, "halt()");
    return false;
}

bool c_used_size_only_stream::write(void const * buffer, unsigned long buffer_length)
{
    if (buffer_length > 0)
    {
        m_position += buffer_length;
        m_total_size = m_total_size > m_position ? m_total_size : m_position;
        m_write_count++;
    }
    return true;
}

bool c_used_size_only_stream::write_extend_to_position(void)
{
    m_total_size = m_total_size > m_position ? m_total_size : m_position;
    return true;
}

bool c_used_size_only_stream::seek_relative(long offset)
{
    bool success = false;
    if (m_position + offset >= 0)
    {
        success = true;
        m_position += offset;
    }
    return success;
}

bool c_used_size_only_stream::seek_absolute(unsigned long position)
{
    m_position = position;
    return true;
}

bool c_used_size_only_stream::get_absolute_position(unsigned long * out_position)
{
    assert_tag_debug_untracked_jul_11_2011(94, out_position);
    *out_position = m_position;
    return true;
}

bool c_used_size_only_stream::get_total_size(unsigned long * out_total_size)
{
    assert_tag_debug_untracked_jul_11_2011(103, out_total_size);
    *out_total_size = m_total_size;
    return true;
}

unsigned long c_used_size_only_stream::get_used_size(void) const
{
    return m_total_size;
}

c_simple_file_persist_stream::c_simple_file_persist_stream(s_file_reference const * source_file, unsigned long file_open_flags)
{
    *reinterpret_cast<unsigned __int64 **>(m_stream_storage + 0x114) = NULL;
    m_open = false;
    assert_tag_debug_untracked_jul_11_2011(121, source_file);
    file_reference_copy(reinterpret_cast<s_file_reference *>(m_stream_storage), source_file);
    open(file_open_flags);
}

c_simple_file_persist_stream::c_simple_file_persist_stream(s_file_reference const * source_file, unsigned long file_open_flags, unsigned __int64 * position_out)
{
    *reinterpret_cast<unsigned __int64 **>(m_stream_storage + 0x114) = position_out;
    m_open = false;
    assert_tag_debug_untracked_jul_11_2011(134, source_file);
    file_reference_copy(reinterpret_cast<s_file_reference *>(m_stream_storage), source_file);
    open(file_open_flags);
}

c_simple_file_persist_stream::c_simple_file_persist_stream(char const * filename, unsigned long file_open_flags)
{
    *reinterpret_cast<unsigned __int64 **>(m_stream_storage + 0x114) = NULL;
    m_open = false;
    file_reference_create_from_path(reinterpret_cast<s_file_reference *>(m_stream_storage), filename, false);
    open(file_open_flags);
}

c_simple_file_persist_stream::c_simple_file_persist_stream(unsigned long file_open_flags)
{
    *reinterpret_cast<unsigned __int64 **>(m_stream_storage + 0x114) = NULL;
    m_open = false;
    assert_tag_debug_untracked_jul_11_2011(156, TEST_BIT(file_open_flags, _file_open_temporary_bit));
    file_reference_create_temporary(reinterpret_cast<s_file_reference *>(m_stream_storage));
    open(file_open_flags);
}

c_simple_file_persist_stream::c_simple_file_persist_stream(s_file_reference const * parent_directory, char const * filename, unsigned long file_open_flags)
{
    *reinterpret_cast<unsigned __int64 **>(m_stream_storage + 0x114) = NULL;
    m_open = false;
    file_reference_create(reinterpret_cast<s_file_reference *>(m_stream_storage), -1);
    file_reference_copy(reinterpret_cast<s_file_reference *>(m_stream_storage), parent_directory);
    file_reference_set_name(reinterpret_cast<s_file_reference *>(m_stream_storage), filename);
    open(file_open_flags);
}

c_simple_file_persist_stream::c_simple_file_persist_stream(s_file_reference const * parent_directory, char const * filename, unsigned long file_open_flags, unsigned __int64 * position_out)
{
    *reinterpret_cast<unsigned __int64 **>(m_stream_storage + 0x114) = position_out;
    m_open = false;
    file_reference_create(reinterpret_cast<s_file_reference *>(m_stream_storage), -1);
    file_reference_copy(reinterpret_cast<s_file_reference *>(m_stream_storage), parent_directory);
    file_reference_set_name(reinterpret_cast<s_file_reference *>(m_stream_storage), filename);
    open(file_open_flags);
}

c_simple_file_persist_stream::~c_simple_file_persist_stream(void)
{
    if (m_open)
    {
        close();
    }
}

bool c_simple_file_persist_stream::read(void * buffer, unsigned long buffer_length)
{
    bool success = buffer_length == 0;
    if (buffer_length > 0 && m_open && file_read_from_position(
        reinterpret_cast<s_file_reference *>(m_stream_storage),
        *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110),
        buffer_length,
        true,
        buffer))
    {
        generate_event(_event_status, "system:file_stream:read: position: %d, length: %d, SUCCESS",
            *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110), buffer_length);
        if (*reinterpret_cast<unsigned __int64 **>(m_stream_storage + 0x114) != NULL)
        {
            **reinterpret_cast<unsigned __int64 **>(m_stream_storage + 0x114) += buffer_length;
        }
        *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110) += buffer_length;
        success = true;
    }
    else
    {
        generate_event(_event_status, "system:file_stream:read: position: %d, length: %d, FAILURE",
            *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110), buffer_length);
    }
    return success;
}

bool c_simple_file_persist_stream::write(void const * buffer, unsigned long buffer_length)
{
    bool success = buffer_length == 0;
    if (buffer_length > 0 && m_open && file_write_to_position(
        reinterpret_cast<s_file_reference *>(m_stream_storage),
        *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110),
        buffer_length,
        buffer))
    {
        generate_event(_event_status, "system:file_stream:write: position: %d, length: %d, SUCCESS",
            *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110), buffer_length);
        *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110) += buffer_length;
        success = true;
    }
    else
    {
        generate_event(_event_status, "system:file_stream:write: position: %d, length: %d, FAILURE",
            *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110), buffer_length);
    }
    return success;
}

bool c_simple_file_persist_stream::write_extend_to_position(void)
{
    bool success = false;
    if (file_get_eof(reinterpret_cast<s_file_reference *>(m_stream_storage)) >= *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110))
    {
        success = true;
    }
    else
    {
        success = file_set_eof(
            reinterpret_cast<s_file_reference *>(m_stream_storage),
            *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110));
    }
    return success;
}

bool c_simple_file_persist_stream::seek_relative(long offset)
{
    bool success = false;
    if (m_open)
    {
        *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110) += offset;
        generate_event(_event_status, "system:file_stream:seek_relative: new position: %d, SUCCESS",
            *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110));
        success = true;
    }
    return success;
}

bool c_simple_file_persist_stream::seek_absolute(unsigned long position)
{
    bool success = false;
    if (m_open)
    {
        *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110) = position;
        generate_event(_event_status, "system:file_stream:seek_absolute: new position: %d, SUCCESS",
            *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110));
        success = true;
    }
    return success;
}

bool c_simple_file_persist_stream::get_absolute_position(unsigned long * position_out)
{
    bool success = m_open;
    if (m_open)
    {
        *position_out = *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110);
    }
    return success;
}

bool c_simple_file_persist_stream::get_total_size(unsigned long * size_out)
{
    return m_open && file_get_size(reinterpret_cast<s_file_reference *>(m_stream_storage), size_out);
}

bool c_simple_file_persist_stream::close(void)
{
    bool success = false;
    if (m_open && file_close(reinterpret_cast<s_file_reference *>(m_stream_storage)))
    {
        success = true;
        m_open = false;
        *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110) = 0xFFFFFFFFUL;
    }
    return success;
}

bool c_simple_file_persist_stream::open(unsigned long file_open_flags)
{
    if ((file_open_flags & _permission_write_bit) && !file_exists(reinterpret_cast<s_file_reference *>(m_stream_storage)))
    {
        file_create_parent_directories_if_not_present(reinterpret_cast<s_file_reference *>(m_stream_storage));
        file_create(reinterpret_cast<s_file_reference *>(m_stream_storage));
    }
    unsigned long error_code;
    m_open = file_open(reinterpret_cast<s_file_reference *>(m_stream_storage), file_open_flags, &error_code);
    if (m_open)
    {
        *reinterpret_cast<unsigned long *>(m_stream_storage + 0x110) = 0;
    }
    return m_open;
}

unsigned long c_simple_file_persist_stream::get_position(void) const
{
    vassert_tag_debug_untracked_jul_11_2011(361, m_open, "m_file_open");
    return *reinterpret_cast<unsigned long const *>(m_stream_storage + 0x110);
}

bool c_simple_file_persist_stream::set_eof(unsigned long position)
{
    return m_open && file_set_eof(reinterpret_cast<s_file_reference *>(m_stream_storage), position);
}

void c_simple_file_persist_stream::get_file_reference(s_file_reference * out_file_reference)
{
    assert_tag_debug_untracked_jul_11_2011(375, out_file_reference);
    file_reference_copy(out_file_reference, reinterpret_cast<s_file_reference *>(m_stream_storage));
}

s_file_reference const * c_simple_file_persist_stream::get_file_reference_const(void) const
{
    return reinterpret_cast<s_file_reference const *>(m_stream_storage);
}

c_relative_persist_stream_base::c_relative_persist_stream_base(c_persist_stream * parent_stream, unsigned long base_position) :
    m_parent_stream(parent_stream),
    m_base_position(base_position),
    m_local_position(0)
{
    assert_tag_debug_untracked_jul_11_2011(395, m_parent_stream);
    set_needs_byteswapping(parent_stream->needs_byteswapping());
}

bool c_relative_persist_stream_base::read(void * buffer, unsigned long buffer_length)
{
    bool success = buffer_length == 0;
    if (buffer_length > 0 &&
        validate_range(m_local_position, static_cast<long>(buffer_length)) &&
        m_parent_stream->seek_absolute(get_parent_relative_position()) &&
        m_parent_stream->read(buffer, buffer_length))
    {
        m_local_position += buffer_length;
        success = true;
    }
    return success;
}

bool c_relative_persist_stream_base::write(void const * buffer, unsigned long buffer_length)
{
    bool success = buffer_length == 0;
    if (buffer_length > 0 &&
        validate_range(m_local_position, static_cast<long>(buffer_length)) &&
        m_parent_stream->seek_absolute(get_parent_relative_position()) &&
        m_parent_stream->write(buffer, buffer_length))
    {
        m_local_position += buffer_length;
        success = true;
    }
    return success;
}

bool c_relative_persist_stream_base::reserve_write(unsigned long position, unsigned long size)
{
    return m_parent_stream->reserve_write(m_local_position + position, size);
}

bool c_relative_persist_stream_base::seek_relative(long offset)
{
    bool success = false;
    if (validate_range(m_local_position + offset, 0))
    {
        m_local_position += offset;
        success = true;
    }
    return success;
}

bool c_relative_persist_stream_base::seek_absolute(unsigned long offset)
{
    bool success = false;
    if (validate_range(offset, 0))
    {
        m_local_position = offset;
        success = true;
    }
    return success;
}

bool c_relative_persist_stream_base::get_absolute_position(unsigned long * out_position)
{
    *out_position = m_local_position;
    return true;
}

bool c_relative_persist_stream_base::get_position_relative_to_stream(c_persist_stream * other_stream, unsigned long * out_position)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(488, other_stream);
    assert_tag_debug_untracked_jul_11_2011(489, out_position);
    if (c_persist_stream::get_position_relative_to_stream(other_stream, out_position))
    {
        success = true;
    }
    else
    {
        unsigned long parent_actual_position;
        if (m_parent_stream->get_position_relative_to_stream(other_stream, out_position) &&
            m_parent_stream->get_absolute_position(&parent_actual_position))
        {
            long position_offset = static_cast<long>(get_parent_relative_position() - parent_actual_position);
            *out_position += position_offset;
            success = true;
        }
    }
    return success;
}

bool c_relative_persist_stream_base::get_absolute_position_relative_to_stream(c_persist_stream * other_stream, unsigned long offset, unsigned long * out_position)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(524, other_stream);
    assert_tag_debug_untracked_jul_11_2011(525, out_position);
    if (c_persist_stream::get_absolute_position_relative_to_stream(other_stream, offset, out_position))
    {
        success = true;
    }
    else
    {
        if (m_parent_stream->get_absolute_position_relative_to_stream(other_stream, offset, out_position))
        {
            *out_position += m_base_position;
            success = true;
        }
    }
    return success;
}

unsigned long c_relative_persist_stream_base::get_local_position(void) const
{
    return m_local_position;
}

unsigned long c_relative_persist_stream_base::get_parent_relative_position(void) const
{
    return m_local_position + m_base_position;
}

c_persist_stream * c_relative_persist_stream_base::get_ancestor_stream(void)
{
    return m_parent_stream;
}

c_persist_stream * c_relative_persist_stream_base::get_parent_stream(void)
{
    return m_parent_stream;
}

c_bounded_relative_persist_stream::c_bounded_relative_persist_stream(c_persist_stream * parent_stream, unsigned long base_position, unsigned long size) :
    c_relative_persist_stream_base(parent_stream, base_position),
    m_size(size)
{
}

bool c_bounded_relative_persist_stream::validate_range(unsigned long position, long size)
{
    return position <= m_size && position + size <= m_size;
}

bool c_bounded_relative_persist_stream::get_total_size(unsigned long * out_total_size)
{
    *out_total_size = m_size;
    return true;
}

bool c_bounded_relative_persist_stream::write_extend_to_position(void)
{
    return get_local_position() <= m_size;
}

c_unbounded_relative_persist_stream::c_unbounded_relative_persist_stream(c_persist_stream * parent_stream, unsigned long base_position) :
    c_relative_persist_stream_base(parent_stream, base_position),
    m_maximum_position(0)
{
}

bool c_unbounded_relative_persist_stream::validate_range(unsigned long position, long size)
{
    m_maximum_position = m_maximum_position > position + size ? m_maximum_position : position + size;
    return true;
}

bool c_unbounded_relative_persist_stream::get_total_size(unsigned long * out_total_size)
{
    *out_total_size = m_maximum_position;
    return true;
}

bool c_unbounded_relative_persist_stream::write_extend_to_position(void)
{
    c_persist_stream * parent_stream = get_parent_stream();
    return parent_stream->seek_absolute(get_parent_relative_position()) && parent_stream->write_extend_to_position();
}

c_quantum_canary_unbounded_relative_persist_stream::c_quantum_canary_unbounded_relative_persist_stream(c_persist_stream * parent_stream, unsigned long base_position) :
    c_unbounded_relative_persist_stream(parent_stream, base_position)
{
    synchronize_position();
}

bool c_quantum_canary_unbounded_relative_persist_stream::validate_range(unsigned long position, long size)
{
    bool success = false;
    unsigned long current_position;
    if (get_parent_stream()->get_absolute_position(&current_position))
    {
        if (current_position == get_parent_relative_position())
        {
            success = c_unbounded_relative_persist_stream::validate_range(position, size);
        }
        else
        {
            halt_tag_debug_untracked_jul_11_2011(659, "parent stream out of sync with relative stream!");
        }
    }
    return success;
}

bool c_quantum_canary_unbounded_relative_persist_stream::seek_relative(long offset)
{
    bool success = c_relative_persist_stream_base::seek_relative(offset);
    if (success)
    {
        synchronize_position();
    }
    return success;
}

bool c_quantum_canary_unbounded_relative_persist_stream::seek_absolute(unsigned long offset)
{
    bool success = c_relative_persist_stream_base::seek_absolute(offset);
    if (success)
    {
        synchronize_position();
    }
    return success;
}

void c_quantum_canary_unbounded_relative_persist_stream::synchronize_position(void)
{
    bool resync_success = get_parent_stream()->seek_absolute(get_parent_relative_position());
    assert_tag_debug_untracked_jul_11_2011(696, resync_success);
}

c_memory_persist_stream::c_memory_persist_stream(void * buffer, unsigned long size) :
    m_memory_stream(buffer, size),
    m_position(0)
{
}

c_memory_persist_stream::c_memory_persist_stream(c_basic_buffer<void> buffer) :
    m_memory_stream(buffer),
    m_position(0)
{
}

bool c_memory_persist_stream::read(void * buffer, unsigned long buffer_length)
{
    bool success = buffer_length == 0;
    if (buffer_length > 0 &&
        m_position <= m_memory_stream.size() &&
        m_position + buffer_length <= m_memory_stream.size())
    {
        generate_event(_event_status, "system:memory_stream:read: position: %d, length: %d, SUCCESS", m_position, buffer_length);
        memcpy(buffer, m_memory_stream.get_range(m_position, buffer_length), buffer_length);
        m_position += buffer_length;
        success = true;
    }
    else
    {
        generate_event(_event_status, "system:memory_stream:read: position: %d, length: %d, FAILURE", m_position, buffer_length);
    }
    return success;
}

bool c_memory_persist_stream::write(void const * buffer, unsigned long buffer_length)
{
    bool success = buffer_length == 0;
    if (buffer_length > 0 &&
        m_position <= m_memory_stream.size() &&
        m_position + buffer_length <= m_memory_stream.size())
    {
        generate_event(_event_status, "system:memory_stream:write: position: %d, length: %d, SUCCESS", m_position, buffer_length);
        if (buffer_length != 0)
        {
            memcpy(m_memory_stream.get_range(m_position, buffer_length), buffer, buffer_length);
        }
        m_position += buffer_length;
        success = true;
    }
    else
    {
        generate_event(_event_status, "system:memory_stream:write: position: %d, length: %d, FAILURE", m_position, buffer_length);
    }
    return success;
}

bool c_memory_persist_stream::write_extend_to_position(void)
{
    bool success = m_position <= m_memory_stream.size();
    return success;
}

bool c_memory_persist_stream::seek_relative(long offset)
{
    bool success = false;
    if (m_position + offset <= m_memory_stream.size())
    {
        m_position += offset;
        generate_event(_event_status, "system:memory_stream:seek_relative: new position: %d, SUCCESS", m_position);
        success = true;
    }
    if (!success)
    {
        generate_event(_event_warning, "memory relative seek poop!");
    }
    return success;
}

bool c_memory_persist_stream::seek_absolute(unsigned long offset)
{
    bool success = false;
    if (offset <= m_memory_stream.size())
    {
        m_position = offset;
        generate_event(_event_status, "system:memory_stream:seek_absolute: new position: %d, SUCCESS", m_position);
        success = true;
    }
    if (!success)
    {
        generate_event(_event_warning, "memory absolute seek poop!");
    }
    return success;
}

bool c_memory_persist_stream::get_absolute_position(unsigned long * out_position)
{
    assert_tag_debug_untracked_jul_11_2011(823, out_position);
    *out_position = m_position;
    return true;
}

bool c_memory_persist_stream::get_total_size(unsigned long * out_total_size)
{
    assert_tag_debug_untracked_jul_11_2011(831, out_total_size);
    *out_total_size = m_memory_stream.size();
    return true;
}

unsigned long c_memory_persist_stream::get_position(void) const
{
    return m_position;
}

c_write_verify_persist_stream::c_write_verify_persist_stream(c_basic_buffer<void const> verify_buffer) :
    m_verify_buffer(verify_buffer),
    m_position(0)
{
}

bool c_write_verify_persist_stream::read(void * buffer, unsigned long buffer_length)
{
    copy_buffer(
        c_basic_buffer<void>(buffer, buffer_length),
        c_basic_buffer<void const>(m_verify_buffer, m_position, buffer_length));
    return true;
}

bool c_write_verify_persist_stream::write(void const * buffer, unsigned long buffer_length)
{
    bool success = buffer_length == 0;
    if (buffer_length > 0 &&
        m_position <= m_verify_buffer.size() &&
        m_position + buffer_length <= m_verify_buffer.size())
    {
        generate_event(_event_status, "system:memory_stream:write: position: %d, length: %d, SUCCESS", m_position, buffer_length);
        if (buffer_length != 0)
        {
            assert_tag_debug_untracked_jul_11_2011(873, memcmp(m_verify_buffer.get_range(m_position, buffer_length), buffer, buffer_length)==0);
        }
        m_position += buffer_length;
        success = true;
    }
    else
    {
        generate_event(_event_status, "system:memory_stream:write: position: %d, length: %d, FAILURE", m_position, buffer_length);
    }
    return success;
}

bool c_write_verify_persist_stream::write_extend_to_position(void)
{
    return m_position <= m_verify_buffer.size();
}

bool c_write_verify_persist_stream::seek_relative(long offset)
{
    bool success = false;
    if (m_position + offset <= m_verify_buffer.size())
    {
        m_position += offset;
        generate_event(_event_status, "system:memory_stream:seek_relative: new position: %d, SUCCESS", m_position);
        success = true;
    }
    if (!success)
    {
        generate_event(_event_warning, "memory relative seek poop!");
    }
    return success;
}

bool c_write_verify_persist_stream::seek_absolute(unsigned long offset)
{
    bool success = false;
    if (offset <= m_verify_buffer.size())
    {
        m_position = offset;
        generate_event(_event_status, "system:memory_stream:seek_absolute: new position: %d, SUCCESS", m_position);
        success = true;
    }
    if (!success)
    {
        generate_event(_event_warning, "memory absolute seek poop!");
    }
    return success;
}

bool c_write_verify_persist_stream::get_absolute_position(unsigned long * out_position)
{
    assert_tag_debug_untracked_jul_11_2011(939, out_position);
    *out_position = m_position;
    return true;
}

bool c_write_verify_persist_stream::get_total_size(unsigned long * out_total_size)
{
    assert_tag_debug_untracked_jul_11_2011(947, out_total_size);
    *out_total_size = m_verify_buffer.size();
    return true;
}

c_positional_stream_base::c_positional_stream_base(void) :
    m_position(0)
{
}

c_positional_stream_base::c_positional_stream_base(unsigned long position) :
    m_position(position)
{
}

bool c_positional_stream_base::read(void * buffer, unsigned long buffer_length)
{
    bool success = false;
    if (read_from_position(c_basic_buffer<void>(buffer, buffer_length), m_position))
    {
        m_position += buffer_length;
        success = true;
    }
    return success;
}

bool c_positional_stream_base::write(void const * buffer, unsigned long buffer_length)
{
    bool success = false;
    if (write_to_position(c_basic_buffer<void const>(buffer, buffer_length), m_position))
    {
        m_position += buffer_length;
        success = true;
    }
    return success;
}

bool c_positional_stream_base::write_extend_to_position(void)
{
    return write_extend_to_position(m_position);
}

bool c_positional_stream_base::seek_relative(long offset)
{
    bool success = false;
    if (m_position + offset >= 0)
    {
        m_position += offset;
        success = true;
    }
    return success;
}

bool c_positional_stream_base::seek_absolute(unsigned long position)
{
    m_position = position;
    return true;
}

bool c_positional_stream_base::get_absolute_position(unsigned long * out_position)
{
    assert_tag_debug_untracked_jul_11_2011(1027, out_position);
    *out_position = m_position;
    return true;
}

c_read_only_memory_stream::c_read_only_memory_stream(c_basic_buffer<void const> buffer) :
    m_buffer(buffer)
{
}

bool c_read_only_memory_stream::get_total_size(unsigned long * out_total_size)
{
    assert_tag_debug_untracked_jul_11_2011(1044, out_total_size);
    *out_total_size = m_buffer.size();
    return true;
}

bool c_read_only_memory_stream::read_from_position(c_basic_buffer<void> buffer, unsigned long position)
{
    bool success = false;
    if (position <= m_buffer.size() && position + buffer.size() <= m_buffer.size())
    {
        memcpy(buffer.begin(), m_buffer.get_range(position, buffer.size()), buffer.size());
        success = true;
    }
    return success;
}

bool c_read_only_memory_stream::write_to_position(c_basic_buffer<void const> buffer, unsigned long position)
{
    halt_tag_debug_untracked_jul_11_2011(1070, "unsupported!");
    return false;
}

bool c_read_only_memory_stream::write_extend_to_position(unsigned long position)
{
    halt_tag_debug_untracked_jul_11_2011(1077, "unsupported!");
    return false;
}

c_dynamic_memory_persist_stream::c_dynamic_memory_persist_stream(array_template<unsigned char> * buffer, bool growable) :
    m_buffer(buffer),
    m_position(0),
    m_total_size(0),
    m_growable(growable)
{
}

array_template<unsigned char> const & c_dynamic_memory_persist_stream::get_buffer(void) const
{
    return *m_buffer;
}

bool c_dynamic_memory_persist_stream::read(void * buffer, unsigned long buffer_length)
{
    bool success = buffer_length == 0;
    if (buffer_length > 0 &&
        m_position <= m_buffer->size() &&
        m_position + buffer_length <= m_buffer->size())
    {
        generate_event(_event_status, "system:array_stream:read: position: %d, length: %d, SUCCESS", m_position, buffer_length);
        memcpy(buffer, m_buffer->get_element(m_position), buffer_length);
        m_position += buffer_length;
        success = true;
    }
    else
    {
        generate_event(_event_status, "system:array_stream:read: position: %d, length: %d, FAILURE", m_position, buffer_length);
    }
    return success;
}

bool c_dynamic_memory_persist_stream::write(void const * buffer, unsigned long buffer_length)
{
    bool success = buffer_length == 0;
    if (buffer_length > 0 && ensure_buffer_size(m_position + buffer_length))
    {
        generate_event(_event_status, "system:array_stream:write: position: %d, length: %d, SUCCESS", m_position, buffer_length);
        if (buffer_length != 0)
        {
            memcpy(m_buffer->get_element(m_position), buffer, buffer_length);
        }
        m_position += buffer_length;
        success = true;
    }
    else
    {
        generate_event(_event_status, "system:array_stream:write: position: %d, length: %d, FAILURE", m_position, buffer_length);
    }
    return success;
}

bool c_dynamic_memory_persist_stream::write_extend_to_position(void)
{
    return ensure_buffer_size(m_position);
}

bool c_dynamic_memory_persist_stream::seek_relative(long offset)
{
    bool success = false;
    if (m_position + offset >= 0 && (m_position + offset <= m_buffer->size() || m_growable))
    {
        m_position += offset;
        generate_event(_event_status, "system:array_stream:seek_relative: new position: %d, SUCCESS", m_position);
        success = true;
    }
    return success;
}

bool c_dynamic_memory_persist_stream::seek_absolute(unsigned long offset)
{
    bool success = false;
    if (offset <= m_buffer->size() || m_growable)
    {
        m_position = offset;
        generate_event(_event_status, "system:array_stream:seek_absolute: new position: %d, SUCCESS", m_position);
        success = true;
    }
    return success;
}

bool c_dynamic_memory_persist_stream::get_absolute_position(unsigned long * out_position)
{
    assert_tag_debug_untracked_jul_11_2011(1198, out_position);
    *out_position = m_position;
    return true;
}

bool c_dynamic_memory_persist_stream::get_total_size(unsigned long * out_total_size)
{
    assert_tag_debug_untracked_jul_11_2011(1206, out_total_size);
    *out_total_size = m_total_size;
    return true;
}

bool c_dynamic_memory_persist_stream::ensure_buffer_size(unsigned long required_size)
{
    bool success = false;
    if (m_growable && required_size > m_buffer->size())
    {
        m_buffer->resize(required_size);
    }
    if (required_size <= m_buffer->size())
    {
        m_total_size = m_total_size > required_size ? m_total_size : required_size;
        success = true;
    }
    return success;
}

c_simple_array_persist_stream::c_simple_array_persist_stream(void) :
    c_dynamic_memory_persist_stream(&m_array, true)
{
}
