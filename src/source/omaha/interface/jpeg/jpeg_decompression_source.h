#ifndef __JPEG_DECOMPRESSION_SOURCE_H__
#define __JPEG_DECOMPRESSION_SOURCE_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"

/* ---------- constants */

enum
{
    JERR_INPUT_EMPTY = 44,
};

/* ---------- definitions */

struct jpeg_common_struct;
struct jpeg_decompress_struct;

struct jpeg_error_mgr
{
    void (*error_exit)(jpeg_common_struct * cinfo);
    void (*emit_message)(jpeg_common_struct * cinfo, int msg_level);
    void (*output_message)(jpeg_common_struct * cinfo);
    void (*format_message)(jpeg_common_struct * cinfo, char * buffer);
    void (*reset_error_mgr)(jpeg_common_struct * cinfo);
    int msg_code;
};

struct jpeg_source_mgr
{
    unsigned char const * next_input_byte;
    unsigned int bytes_in_buffer;
    void (*init_source)(jpeg_decompress_struct * cinfo);
    unsigned char (*fill_input_buffer)(jpeg_decompress_struct * cinfo);
    void (*skip_input_data)(jpeg_decompress_struct * cinfo, long num_bytes);
    unsigned char (*resync_to_restart)(jpeg_decompress_struct * cinfo, int desired);
    void (*term_source)(jpeg_decompress_struct * cinfo);
};

struct jpeg_decompress_struct
{
    jpeg_error_mgr * err;
    void * mem;
    void * progress;
    void * client_data;
    unsigned char is_decompressor;
    int global_state;
    jpeg_source_mgr * src;
};

class c_jpeg_decompression_source : public jpeg_source_mgr
{
public:
    static void initialize(jpeg_decompress_struct * decompress_info);
    static unsigned char fill(jpeg_decompress_struct * decompress_info);
    static void skip(jpeg_decompress_struct * decompress_info, long byte_count);
    static void shutdown(jpeg_decompress_struct * decompress_info);

    c_jpeg_decompression_source(unsigned char const * buffer, unsigned int buffer_size);

    bool read(void);
    bool skip(unsigned int byte_count);

protected:
    unsigned char const * get_buffer_begin(void) const
    {
        return next_input_byte;
    }

    unsigned char const * get_buffer_end(void) const
    {
        return next_input_byte + bytes_in_buffer;
    }

    unsigned int get_buffer_size(void) const
    {
        return bytes_in_buffer;
    }

    void set_buffer(unsigned char const * buffer_begin, unsigned char const * buffer_end)
    {
        assert_decomp(
            buffer_end >= buffer_begin,
            "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompression_source.h",
            57);
        next_input_byte = buffer_begin;
        bytes_in_buffer = buffer_end - buffer_begin;
    }

private:
    virtual bool do_read(void) = 0;
    virtual bool do_skip(unsigned int byte_count);
};

class c_jpeg_buffer_decompression_source : public c_jpeg_decompression_source
{
public:
    c_jpeg_buffer_decompression_source(unsigned char const * buffer, unsigned int buffer_size);

private:
    virtual bool do_read(void);
};

class c_jpeg_file_reference_decompression_source : public c_jpeg_decompression_source
{
public:
    c_jpeg_file_reference_decompression_source(s_file_reference * file_reference);

private:
    virtual bool do_read(void);

    enum
    {
        k_buffer_size = 4096,
    };

    s_file_reference * m_file_reference;
    unsigned char m_buffer[k_buffer_size];
};

/* ---------- prototypes */

extern unsigned long int_min(int a, unsigned long b);

/* ---------- globals */

/* ---------- public code */

#endif // __JPEG_DECOMPRESSION_SOURCE_H__
