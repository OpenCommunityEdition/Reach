/* ---------- headers */

#include "omaha\interface\jpeg\jpeg_decompression_source.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_jpeg_decompression_source::initialize(jpeg_decompress_struct * decompress_info)
{
}

unsigned char c_jpeg_decompression_source::fill(jpeg_decompress_struct * decompress_info)
{
    c_jpeg_decompression_source * source;
    {
        jpeg_source_mgr * source_manager = decompress_info->src;
        source = static_cast<c_jpeg_decompression_source *>(source_manager);
    }
    if (!source->read())
    {
        decompress_info->err->msg_code = JERR_INPUT_EMPTY;
        (*decompress_info->err->error_exit)(reinterpret_cast<jpeg_common_struct *>(decompress_info));
    }
    return 1;
}

bool c_jpeg_decompression_source::read(void)
{
    return do_read();
}

void c_jpeg_decompression_source::skip(jpeg_decompress_struct * decompress_info, long byte_count)
{
    c_jpeg_decompression_source * source;
    {
        jpeg_source_mgr * source_manager = decompress_info->src;
        source = static_cast<c_jpeg_decompression_source *>(source_manager);
    }
    if (!source->skip(byte_count))
    {
        decompress_info->err->msg_code = JERR_INPUT_EMPTY;
        (*decompress_info->err->error_exit)(reinterpret_cast<jpeg_common_struct *>(decompress_info));
    }
}

bool c_jpeg_decompression_source::skip(unsigned int byte_count)
{
    return do_skip(byte_count);
}

void c_jpeg_decompression_source::shutdown(jpeg_decompress_struct * decompress_info)
{
}

c_jpeg_decompression_source::c_jpeg_decompression_source(unsigned char const * buffer, unsigned int buffer_size)
{
    next_input_byte = buffer;
    bytes_in_buffer = buffer_size;
    init_source = &c_jpeg_decompression_source::initialize;
    fill_input_buffer = &c_jpeg_decompression_source::fill;
    skip_input_data = &c_jpeg_decompression_source::skip;
    term_source = &c_jpeg_decompression_source::shutdown;
}

bool c_jpeg_decompression_source::do_skip(unsigned int byte_count)
{
    unsigned int skipped_bytes = 0;
    bool result = true;
    while (skipped_bytes < byte_count)
    {
        unsigned int available_bytes = get_buffer_size();
        if (available_bytes != 0)
        {
            unsigned int advance_bytes = int_min(available_bytes, byte_count - skipped_bytes);
            set_buffer(get_buffer_begin() + advance_bytes, get_buffer_end());
            skipped_bytes += advance_bytes;
        }
        else if (!read())
        {
            result = false;
            break;
        }
    }
    return result;
}

bool c_jpeg_buffer_decompression_source::do_read(void)
{
    set_buffer(0, 0);
    return false;
}

c_jpeg_file_reference_decompression_source::c_jpeg_file_reference_decompression_source(s_file_reference * file_reference)
    : c_jpeg_decompression_source(0, 0)
    , m_file_reference(file_reference)
{
    assert_decomp(
        m_file_reference,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompression_source.cpp",
        100);
}

bool c_jpeg_file_reference_decompression_source::do_read(void)
{
    bool result = false;
    unsigned long eof = file_get_eof(m_file_reference);
    unsigned long position = file_get_position(m_file_reference);
    unsigned long read_size = int_min(k_buffer_size, eof - position);
    if (file_read(m_file_reference, read_size, false, m_buffer))
    {
        set_buffer(m_buffer, m_buffer + read_size);
        result = true;
    }
    return result;
}

/* ---------- private code */
