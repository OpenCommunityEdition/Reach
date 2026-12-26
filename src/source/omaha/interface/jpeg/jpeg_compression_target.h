#ifndef __JPEG_COMPRESSION_TARGET_H__
#define __JPEG_COMPRESSION_TARGET_H__
#pragma once

/* ---------- headers */

#include <stdio.h>
#include "libjpeg\jpeglib.h"

/* ---------- constants */

/* ---------- definitions */

struct jpeg_destination_mgr
{
    JOCTET * next_output_byte;
    size_t free_in_buffer;

    void (*init_destination)(j_compress_ptr cinfo);
    boolean (*empty_output_buffer)(j_compress_ptr cinfo);
    void (*term_destination)(j_compress_ptr cinfo);
};

class c_jpeg_compression_target : public jpeg_destination_mgr
{
public:
    c_jpeg_compression_target(unsigned char * buffer, unsigned int buffer_size);
    virtual ~c_jpeg_compression_target(void)
    {
    }

    unsigned int get_compressed_size(void) const
    {
        return m_compressed_size;
    }

    bool write(unsigned char * buffer_begin, unsigned char * buffer_end);

    static void initialize(j_compress_ptr cinfo);
    static boolean flush(j_compress_ptr cinfo);
    static void shutdown(j_compress_ptr cinfo);

protected:
    unsigned char * m_buffer_begin;
    unsigned char * m_buffer_end;
    unsigned int m_compressed_size;

private:
    virtual bool do_write(unsigned char ** buffer_begin, unsigned char ** buffer_end) = 0;
    void set_buffer(unsigned char * buffer_begin, unsigned char * buffer_end);
};

class c_jpeg_buffer_compression_target : public c_jpeg_compression_target
{
public:
    c_jpeg_buffer_compression_target(unsigned char * buffer, unsigned int buffer_size)
        : c_jpeg_compression_target(buffer, buffer_size)
    {
    }

private:
    virtual bool do_write(unsigned char ** buffer_begin, unsigned char ** buffer_end);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __JPEG_COMPRESSION_TARGET_H__

