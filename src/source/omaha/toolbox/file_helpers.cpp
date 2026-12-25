#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\file_helpers.cpp"

/* ---------- headers */

#include <string.h>

#include "omaha\toolbox\file_helpers.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_file_finder::c_file_finder(unsigned long flags, s_file_reference const * starting_directory)
{
    find_files_start(&m_find_file_data, flags, starting_directory);
}

c_file_finder::c_file_finder(unsigned long flags, s_file_reference const * starting_directory, char const * file_spec)
{
    find_files_start_with_search_spec(&m_find_file_data, flags, starting_directory, file_spec);
}

c_file_finder::~c_file_finder(void)
{
    find_files_end(&m_find_file_data);
}

bool c_file_finder::next(s_file_reference * out_file_reference, s_file_last_modification_date * out_modification_date)
{
    return find_files_next(&m_find_file_data, out_file_reference, out_modification_date);
}

c_aligned_buffered_file_writer::c_aligned_buffered_file_writer(void)
{
    m_write_buffer = NULL;
    m_write_buffer_size = 0;
    m_write_buffer_count = 0;
}

void c_aligned_buffered_file_writer::initialize(s_file_reference * file, char * write_buffer, long write_buffer_size)
{
    m_file = file;
    m_write_buffer = write_buffer;
    m_write_buffer_size = write_buffer_size;
    m_write_buffer_count = 0;
}

unsigned long c_aligned_buffered_file_writer::get_physical_file_size(void)
{
    return file_get_eof(m_file);
}

bool c_aligned_buffered_file_writer::get_is_at_end_of_phyisical_file(void)
{
    bool result = false;
    result = file_get_position(m_file) == get_physical_file_size();
    return result;
}

bool c_aligned_buffered_file_writer::write(char const * data, long count)
{
    bool result = true;
    char const * position = data;
    while (result && count > 0)
    {
        long bytes_to_copy = count > m_write_buffer_size - m_write_buffer_count ? m_write_buffer_size - m_write_buffer_count : count;
        if (m_write_buffer_count == 0 && !read_current_block_into_buffer())
        {
            result = false;
            break;
        }
        memcpy(m_write_buffer + m_write_buffer_count, position, bytes_to_copy);
        m_write_buffer_count += bytes_to_copy;
        if (m_write_buffer_count == m_write_buffer_size)
        {
            result = file_write(m_file, m_write_buffer_size, m_write_buffer);
            m_write_buffer_count = 0;
        }
        count -= bytes_to_copy;
        position += bytes_to_copy;
    }
    return result;
}

bool c_aligned_buffered_file_writer::read_current_block_into_buffer(void)
{
    bool result = true;
    unsigned long bytes_to_read = 0;

    assert_tag_debug_untracked_jul_11_2011(109, m_write_buffer_count == 0);

    if (!get_is_at_end_of_phyisical_file())
    {
        unsigned long original_offset = file_get_position(m_file);
        bytes_to_read = get_physical_file_size() > m_write_buffer_size ? m_write_buffer_size : get_physical_file_size();
        if (!file_read(m_file, bytes_to_read, true, m_write_buffer) || !file_set_position(m_file, original_offset, true))
        {
            result = false;
        }
    }
    memset(m_write_buffer, 0, m_write_buffer_size - bytes_to_read);
    return result;
}

bool c_aligned_buffered_file_writer::flush(void)
{
    bool result = true;
    if (m_write_buffer_count > 0)
    {
        result = file_write(m_file, m_write_buffer_size, m_write_buffer);
        m_write_buffer_count = 0;
    }
    return result;
}

unsigned long c_aligned_buffered_file_writer::get_position(void)
{
    return file_get_position(m_file) + m_write_buffer_count;
}

bool c_aligned_buffered_file_writer::set_position(unsigned long offset)
{
    bool result = false;
    if (flush())
    {
        unsigned long aligned_position = offset & ~(m_write_buffer_size - 1);

        assert_tag_debug_untracked_jul_11_2011(157, VALID_INDEX(offset-aligned_position, m_write_buffer_size));

        if (file_get_position(m_file) == offset)
        {
            result = true;
        }
        else if (file_set_position(m_file, aligned_position, true))
        {
            if (aligned_position == offset)
            {
                result = true;
            }
            else if (read_current_block_into_buffer())
            {
                m_write_buffer_count = offset - aligned_position;

                assert_tag_debug_untracked_jul_11_2011(175, get_position() == offset);
                assert_tag_debug_untracked_jul_11_2011(176, file_get_position(m_file)+m_write_buffer_count == offset);

                result = true;
            }
        }
    }
    return result;
}

/* ---------- private code */
