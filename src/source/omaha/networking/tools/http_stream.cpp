#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\tools\\http_stream.cpp"

/* ---------- headers */

#include "omaha\networking\tools\http_stream.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

/* ---------- constants */

long const k_url_size = 256;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_http_post_stream_unit_tester http_post_stream_unit_tester;
c_http_get_stream_unit_tester http_get_stream_unit_tester;

/* ---------- public code */

inline c_http_post_stream_unit_tester::c_http_post_stream_unit_tester(void)
{
    vassert_tag_debug_untracked_jul_11_2011(25, c_http_post_stream::unit_test(), "Unit test on c_http_post_stream failed.");
}

inline c_http_get_stream_unit_tester::c_http_get_stream_unit_tester(void)
{
    vassert_tag_debug_untracked_jul_11_2011(26, c_http_get_stream::unit_test(), "Unit test on c_http_get_stream failed.");
}

c_http_stream::c_http_stream(void) :
    m_http_header_length(0),
    m_overall_position(0)
{
}

void c_http_stream::set_url(char const * url)
{
    assert_tag_debug_untracked_jul_11_2011(46, url);
    assert_tag_debug_untracked_jul_11_2011(47, strlen(url)<k_url_size);
    m_url.set(url);
}

void c_http_stream::clear_headers(void)
{
    m_extra_headers.clear();
}

void c_http_stream::add_header(char const * key, char const * value)
{
    assert_tag_debug_untracked_jul_11_2011(66, key);
    assert_tag_debug_untracked_jul_11_2011(67, value);
    m_extra_headers.append_print("%s: \"%s\"\r\n", key, value);
}

void c_http_stream::set_headers(char const * headers)
{
    m_extra_headers.set(headers);
}

long c_http_stream::get_position(void) const
{
    return m_overall_position;
}

void c_http_stream::set_position(long position)
{
    m_overall_position = position;
}

bool c_http_stream::reset(void)
{
    bool success = true;
    m_overall_position = 0;
    return success;
}

c_http_post_source::c_http_post_source(void) :
    m_source_type(_contents_source_not_set_yet),
    m_content_type("text/plain"),
    m_filename("blob"),
    m_contents_buffer(NULL),
    m_contents_file(NULL),
    m_contents_length(0),
    m_start_position(0)
{
}

void c_http_post_source::set_source_as_buffer(char const * contents_buffer, long contents_buffer_length)
{
    assert_tag_debug_untracked_jul_11_2011(123, contents_buffer);
    m_source_type = _contents_source_buffer;
    m_contents_buffer = contents_buffer;
    m_contents_length = contents_buffer_length;
}

bool c_http_post_source::set_source_as_file(s_file_reference * contents_file)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(137, contents_file);
    m_source_type = _contents_source_file;
    m_contents_file = contents_file;
    if (file_get_size(m_contents_file, reinterpret_cast<unsigned long *>(&m_contents_length)))
    {
        vassert_tag_debug_untracked_jul_11_2011(144, IN_RANGE_INCLUSIVE(m_contents_length, 0, LONG_MAX), "We shouldn't be uploading files larger than 2 GB anyway.");
        success = true;
    }
    return success;
}

void c_http_post_source::set_content_type(char const * content_type)
{
    assert_tag_debug_untracked_jul_11_2011(155, content_type);
    assert_tag_debug_untracked_jul_11_2011(156, strlen(content_type)<k_content_type_length);
    m_content_type.set(content_type);
}

void c_http_post_source::set_filename(char const * filename)
{
    assert_tag_debug_untracked_jul_11_2011(166, filename);
    assert_tag_debug_untracked_jul_11_2011(167, strlen(filename)<FILENAME_MAX);
    m_filename.set(filename);
}

void c_http_post_source::set_start_position(long start_position)
{
    assert_tag_debug_untracked_jul_11_2011(177, start_position >= 0);
    m_start_position = start_position;
}

c_http_post_stream::c_http_post_stream(void) :
    m_http_header_length(0),
    m_mime_header_length(0),
    m_mime_footer_length(0)
{
}

void c_http_post_stream::set_source(c_http_post_source const * source)
{
    m_http_post_source = *source;
    reset();
}

void c_http_post_stream::build_headers(void)
{
    m_mime_footer.set("\r\n--BUNGIEr0x0rz--\r\n");
    m_mime_footer_length = m_mime_footer.length();
    m_mime_header.print(
        "--BUNGIEr0x0rz\r\n"
        "Content-Disposition: form-data; name=\"upload\"; filename=\"%s\"\r\n"
        "Content-Type: %s\r\n"
        "\r\n",
        m_http_post_source.get_filename(),
        m_http_post_source.get_content_type());
    m_mime_header_length = m_mime_header.length();
    m_http_header.print(
        "POST %s HTTP/1.0\r\n"
        "Content-type: multipart/form-data; boundary=BUNGIEr0x0rz\r\n"
        "Content-Length: %d\r\n"
        "%s\r\n",
        m_url.get_string(),
        m_mime_header_length + m_http_post_source.get_contents_length() + m_mime_footer_length,
        m_extra_headers.get_string());
    m_http_header_length = m_http_header.length();
}

bool c_http_post_stream::read(char * buffer, long buffer_length, long * bytes_read)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(243, buffer);
    assert_tag_debug_untracked_jul_11_2011(244, bytes_read);
    char * position = buffer;
    long bytes_remaining = buffer_length;
    long item_offset = m_overall_position;
    long bytes_to_read = 0;
    if (verify_nescessary_state_is_set())
    {
        if (m_overall_position == 0)
        {
            build_headers();
        }
        success = true;
        while (!at_end() && bytes_remaining > 0)
        {
            item_offset = m_overall_position;
            if (item_offset < m_http_header_length)
            {
                bytes_to_read = CEILING(bytes_remaining, m_http_header_length - item_offset);
                memcpy(position, m_http_header.get_string() + item_offset, bytes_to_read);
            }
            else
            {
                item_offset -= m_http_header_length;
                if (item_offset < m_mime_header_length)
                {
                    bytes_to_read = CEILING(bytes_remaining, m_mime_header_length - item_offset);
                    memcpy(position, m_mime_header.get_string() + item_offset, bytes_to_read);
                }
                else
                {
                    item_offset -= m_mime_header_length;
                    if (item_offset < m_http_post_source.get_contents_length())
                    {
                        bytes_to_read = CEILING(bytes_remaining, m_http_post_source.get_contents_length() - item_offset);
                        if (m_http_post_source.get_source_type() == c_http_post_source::_contents_source_buffer)
                        {
                            memcpy(position, m_http_post_source.get_contents_buffer() + item_offset + m_http_post_source.get_start_position(), bytes_to_read);
                        }
                        else
                        {
                            if (!file_read_from_position(m_http_post_source.get_contents_file(), item_offset + m_http_post_source.get_start_position(), bytes_to_read, false, position))
                            {
                                success = false;
                            }
                        }
                    }
                    else
                    {
                        item_offset -= m_http_post_source.get_contents_length();
                        if (item_offset < m_mime_footer_length)
                        {
                            bytes_to_read = CEILING(bytes_remaining, m_mime_footer_length - item_offset);
                            memcpy(position, m_mime_footer.get_string() + item_offset, bytes_to_read);
                        }
                        else
                        {
                            vassert_tag_debug_untracked_jul_11_2011(317, !at_end(), "c_http_stream::read: Read past the maximum length of the stream.");
                            success = false;
                            break;
                        }
                    }
                }
            }
            position += bytes_to_read;
            m_overall_position += bytes_to_read;
            bytes_remaining = buffer_length - (position - buffer);
        }
        *bytes_read = position - buffer;
    }
    return success;
}

long c_http_post_stream::get_length(void)
{
    return m_http_header_length + m_mime_header_length + m_http_post_source.get_contents_length() + m_mime_footer_length;
}

bool c_http_post_stream::at_end(void)
{
    return m_overall_position == m_http_header_length + m_mime_header_length + m_http_post_source.get_contents_length() + m_mime_footer_length;
}

bool c_http_post_stream::reset(void)
{
    bool success = true;
    if (m_http_post_source.get_source_type() == c_http_post_source::_contents_source_file)
    {
        if (!file_set_position(m_http_post_source.get_contents_file(), m_http_post_source.get_start_position(), true))
        {
            success = false;
        }
    }
    c_http_stream::reset();
    return success;
}

bool c_http_post_stream::verify_nescessary_state_is_set(void)
{
    bool success = true;
    success &= m_http_post_source.get_source_type() == c_http_post_source::_contents_source_file ||
        m_http_post_source.get_source_type() == c_http_post_source::_contents_source_buffer;
    success &= m_url.length() != 0;
    return success;
}

bool c_http_post_stream::unit_test(void)
{
    bool success = false;
    c_static_string<1024> contents;
    contents.set(
        "01234567890123456789012345678901234567890123456789012345678901234567890123456789"
        "--------------------------------------------------------------------------------"
        "--------------------------------------------------------------------------------"
        "--------------------------------------------------------------------------------"
        "--------------------------------------------------------------------------------"
        "--------------------------------------------------------------------------------"
        "--------------------------------------------------------------------------------"
        "-----------------------------------------------------------------------------640");
    c_static_string<1024> expected;
    expected.print(
        "POST /webstats/stats.ashx HTTP/1.0\r\n"
        "Content-type: multipart/form-data; boundary=BUNGIEr0x0rz\r\n"
        "Content-Length: 780\r\n"
        "random-header: \"I'm a header!\"\r\n"
        "\r\n"
        "--BUNGIEr0x0rz\r\n"
        "Content-Disposition: form-data; name=\"upload\"; filename=\"blob\"\r\n"
        "Content-Type: application/x-halo2pcr\r\n"
        "\r\n"
        "%s\r\n"
        "--BUNGIEr0x0rz--\r\n",
        contents.get_string());
    char buffer[64] = { 0 };
    long bytes_read = 0;
    long position = 0;
    c_http_post_stream stream;
    c_http_post_source post_source;
    post_source.set_source_as_buffer(contents.get_string(), contents.length());
    post_source.set_content_type("application/x-halo2pcr");
    stream.set_source(&post_source);
    stream.set_url("/webstats/stats.ashx");
    stream.add_header("random-header", "I'm a header!");
    while (position < expected.length())
    {
        if (stream.read(buffer, NUMBEROF(buffer), &bytes_read))
        {
            if (memcmp(buffer, expected.get_string() + position, bytes_read) != 0)
            {
                break;
            }
            else if (position + bytes_read == expected.length())
            {
                success = true;
            }
            position += bytes_read;
        }
        else
        {
            break;
        }
    }
    return success;
}

c_http_get_stream::c_http_get_stream(void)
{
}

void c_http_get_stream::build_headers(void)
{
    m_http_header.print("GET %s HTTP/1.0\r\n%s\r\n", m_url.get_string(), m_extra_headers.get_string());
    m_http_header_length = m_http_header.length();
}

bool c_http_get_stream::read(char * buffer, long buffer_length, long * bytes_read)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(474, buffer);
    assert_tag_debug_untracked_jul_11_2011(475, bytes_read);
    char * position = buffer;
    long bytes_remaining = buffer_length;
    long item_offset = m_overall_position;
    long bytes_to_read = 0;
    if (verify_nescessary_state_is_set())
    {
        if (m_overall_position == 0)
        {
            build_headers();
        }
        success = true;
        while (!at_end() && bytes_remaining > 0)
        {
            item_offset = m_overall_position;
            if (item_offset < m_http_header_length)
            {
                bytes_to_read = CEILING(bytes_remaining, m_http_header_length - item_offset);
                memcpy(position, m_http_header.get_string() + item_offset, bytes_to_read);
            }
            else
            {
                vassert_tag_debug_untracked_jul_11_2011(506, !at_end(), "c_http_stream::read: Read past the maximum length of the stream.");
                success = false;
                break;
            }
            position += bytes_to_read;
            m_overall_position += bytes_to_read;
            bytes_remaining = buffer_length - (position - buffer);
        }
        *bytes_read = position - buffer;
    }
    return success;
}

long c_http_get_stream::get_length(void)
{
    return m_http_header_length;
}

bool c_http_get_stream::at_end(void)
{
    return m_overall_position == m_http_header_length;
}

bool c_http_get_stream::verify_nescessary_state_is_set(void)
{
    bool success = true;
    success &= m_url.length() != 0;
    return success;
}

bool c_http_get_stream::unit_test(void)
{
    bool success = false;
    c_static_string<1024> expected;
    expected.print(
        "GET /webstats/stats.ashx HTTP/1.0\r\n"
        "random-header: \"I'm a header!\"\r\n"
        "\r\n");
    char buffer[64] = { 0 };
    long bytes_read = 0;
    long position = 0;
    c_http_get_stream stream;
    stream.set_url("/webstats/stats.ashx");
    stream.add_header("random-header", "I'm a header!");
    while (position < expected.length())
    {
        if (stream.read(buffer, NUMBEROF(buffer), &bytes_read))
        {
            if (memcmp(buffer, expected.get_string() + position, bytes_read) != 0)
            {
                break;
            }
            else if (position + bytes_read == expected.length())
            {
                success = true;
            }
            position += bytes_read;
        }
        else
        {
            break;
        }
    }
    return success;
}

/* ---------- private code */
