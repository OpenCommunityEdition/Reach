/* ---------- headers */

#include "omaha\interface\jpeg\jpeg_compression_target.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "libjpeg\jerror.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_jpeg_compression_target::initialize(jpeg_compress_struct * compress_struct)
{
}

boolean c_jpeg_compression_target::flush(jpeg_compress_struct * compress_struct)
{
    jpeg_destination_mgr * destination_mgr = compress_struct->dest;
    c_jpeg_compression_target * target = static_cast<c_jpeg_compression_target *>(destination_mgr);
    if (!target->write(target->m_buffer_begin, target->m_buffer_end))
    {
        compress_struct->err->msg_code = JERR_FILE_WRITE;
        compress_struct->err->error_exit(reinterpret_cast<jpeg_common_struct *>(compress_struct));
    }
    return TRUE;
}

bool c_jpeg_compression_target::write(unsigned char * buffer_begin, unsigned char * buffer_end)
{
    assert_decomp(
        buffer_end >= buffer_begin,
        "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_compression_target.h",
        55);

    unsigned int size = static_cast<unsigned int>(buffer_end - buffer_begin);
    bool success = false;
    if (do_write(&buffer_begin, &buffer_end))
    {
        set_buffer(buffer_begin, buffer_end);
        m_compressed_size += size;
        success = true;
    }
    return success;
}

void c_jpeg_compression_target::shutdown(jpeg_compress_struct * compress_struct)
{
    jpeg_destination_mgr * destination_mgr = compress_struct->dest;
    c_jpeg_compression_target * target = static_cast<c_jpeg_compression_target *>(destination_mgr);
    if (!target->write(target->m_buffer_begin, target->next_output_byte))
    {
        compress_struct->err->msg_code = JERR_FILE_WRITE;
        compress_struct->err->error_exit(reinterpret_cast<jpeg_common_struct *>(compress_struct));
    }
}

c_jpeg_compression_target::c_jpeg_compression_target(unsigned char * buffer, unsigned int buffer_size) :
    m_buffer_begin(buffer),
    m_buffer_end(buffer + buffer_size),
    m_compressed_size(0)
{
    assert_decomp(
        buffer,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_compression_target.cpp",
        45);

    next_output_byte = m_buffer_begin;
    free_in_buffer = buffer_size;
    init_destination = &c_jpeg_compression_target::initialize;
    empty_output_buffer = &c_jpeg_compression_target::flush;
    term_destination = &c_jpeg_compression_target::shutdown;
}

/* ---------- private code */

void c_jpeg_compression_target::set_buffer(unsigned char * buffer_begin, unsigned char * buffer_end)
{
    assert_decomp(
        buffer_end >= buffer_begin,
        "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_compression_target.h",
        73);

    m_buffer_end = buffer_end;
    m_buffer_begin = buffer_begin;
    next_output_byte = buffer_begin;
    free_in_buffer = static_cast<unsigned int>(buffer_end - buffer_begin);
}

bool c_jpeg_buffer_compression_target::do_write(unsigned char ** buffer_begin, unsigned char ** buffer_end)
{
    bool success = false;
    if (*buffer_end - *buffer_begin != 0)
    {
        *buffer_begin = 0;
        *buffer_end = 0;
        success = true;
    }
    return success;
}
