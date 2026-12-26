#ifndef __JPEG_COMPRESSOR_H__
#define __JPEG_COMPRESSOR_H__
#pragma once

/* ---------- headers */

#include <stdio.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\jpeg_error.h"
#include "interfacelib\jpeg_memory.h"
#include "omaha\interface\jpeg\jpeg_argb_image.h"

/* ---------- constants */

/* ---------- definitions */

class c_jpeg_compression_target;

class c_jpeg_compressor : public c_jpeg_operator
{
public:
    static long const k_default_quality_level = 75;

    bool compress(s_jpeg_const_argb_image const * argb_image, char const * comment, unsigned int comment_length);
    long get_quality_level(void) const;

protected:
    c_jpeg_compressor(c_jpeg_allocator * allocator);
    ~c_jpeg_compressor(void);

    bool m_initialized;
    s_jpeg_error_manager m_error_manager;
    jpeg_compress_struct m_compress_info;
    long m_quality_level;
};

class c_jpeg_target_compressor : public c_jpeg_compressor
{
public:
    c_jpeg_target_compressor(c_jpeg_allocator * allocator, c_jpeg_compression_target * target)
        : c_jpeg_compressor(allocator)
        , m_target(target)
    {
        assert_decomp(
            m_target,
            "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/jpeg/jpeg_compressor.h",
            92);
    }

    ~c_jpeg_target_compressor(void)
    {
    }

    bool initialize(void);

private:
    c_jpeg_compression_target * m_target;
};

class c_jpeg_file_compressor : public c_jpeg_compressor
{
public:
    c_jpeg_file_compressor(c_jpeg_allocator * allocator, char const * filename);
    ~c_jpeg_file_compressor(void);

    bool initialize(void);

private:
    FILE * m_file;
    char const * m_filename;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __JPEG_COMPRESSOR_H__

