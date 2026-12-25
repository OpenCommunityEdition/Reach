#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\errors\\events\\file_output_buffer.cpp"

/* ---------- headers */

#include "foundation\baselib\errors\events\file_output_buffer.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "foundation\baselib\files\file_synchronous_io.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_file_output_buffer::c_file_output_buffer(void) :
    m_file(NULL),
    m_buffer_length(0)
{
}

c_file_output_buffer::~c_file_output_buffer(void)
{
    release_file();
}

void c_file_output_buffer::attach_file(s_file_accessor * file)
{
    release_file();
    assert_tag_debug_untracked_jul_11_2011(34, file_valid(file));
    assert_tag_debug_untracked_jul_11_2011(35, m_file==NULL);
    m_file = file;
}

void c_file_output_buffer::release_file(void)
{
    if (m_file)
    {
        flush();
        m_file = NULL;
    }
}

void c_file_output_buffer::write(long length, void const * data)
{
    if (m_file)
    {
        if (m_buffer_length + length > m_buffer.get_count())
        {
            flush();
        }

        if (m_buffer_length + length <= m_buffer.get_count())
        {
            csmemcpy(&m_buffer[m_buffer_length], data, length);
            m_buffer_length += length;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(67, m_buffer_length==0);
            write_internal(length, data);
        }
    }
}

void c_file_output_buffer::flush(void)
{
    if (m_buffer_length > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(78, m_file!=NULL);
        write_internal(m_buffer_length, m_buffer.get_elements());
        m_buffer_length = 0;
    }
}

/* ---------- private code */

void c_file_output_buffer::write_internal(long length, void const * data)
{
    assert_tag_debug_untracked_jul_11_2011(88, m_file!=NULL);
    file_write(m_file, length, _file_error_normal, data);
}
