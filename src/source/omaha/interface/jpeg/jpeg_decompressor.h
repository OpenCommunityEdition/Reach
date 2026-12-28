#ifndef __JPEG_DECOMPRESSOR_H__
#define __JPEG_DECOMPRESSOR_H__
#pragma once

/* ---------- headers */

#include <setjmp.h>
#include <stdio.h>
#include "omaha\interface\jpeg\jpeg_decompression_source.h"

/* ---------- constants */

/* ---------- definitions */

class c_jpeg_allocator;
struct s_jpeg_argb_image;

struct s_jpeg_image_details
{
    unsigned int width;
    unsigned int height;
};

#ifndef __JPEG_ERROR_H__
struct s_jpeg_error_manager
{
    jpeg_error_mgr error_mgr;
    jmp_buf jump_buffer;
};
#endif

#ifndef __JPEG_MEMORY_H__
class c_jpeg_operator
{
public:
    c_jpeg_operator(c_jpeg_allocator * allocator) :
        m_allocator(allocator)
    {
    }

protected:
    c_jpeg_allocator * m_allocator;
};
#endif

class c_jpeg_decompressor : public c_jpeg_operator
{
public:
    void set_scale(unsigned int scale);
    bool is_complete(void) const;
    bool read_header(s_jpeg_image_details * out_image_details);
    bool get_image_details(s_jpeg_image_details * out_image_details);
    bool decompress(s_jpeg_argb_image * out_buffer);
    bool start(void);
    bool decompress_partial(s_jpeg_argb_image * out_buffer);
    bool finish(void);

protected:
    c_jpeg_decompressor(c_jpeg_allocator * allocator);
    ~c_jpeg_decompressor(void);

    bool m_initialized;
    s_jpeg_error_manager m_error_manager;
    jpeg_decompress_struct m_decompress_info;
    unsigned char ** m_rgb_scanlines;
};

class c_jpeg_source_decompressor : public c_jpeg_decompressor
{
public:
    c_jpeg_source_decompressor(c_jpeg_allocator * allocator, c_jpeg_decompression_source * source);
    bool initialize(void);

private:
    c_jpeg_decompression_source * m_source;
};

class c_jpeg_file_decompressor : public c_jpeg_decompressor
{
public:
    c_jpeg_file_decompressor(c_jpeg_allocator * allocator, char const * filename);
    ~c_jpeg_file_decompressor(void);
    bool initialize(void);

private:
    FILE * m_file;
};

/* ---------- prototypes */

extern "C"
{
    void jpeg_destroy_decompress(jpeg_decompress_struct * cinfo);
    void jpeg_calc_output_dimensions(jpeg_decompress_struct * cinfo);
    int jpeg_source_decompressor_init(c_jpeg_operator * jpeg_operator, s_jpeg_error_manager * error_manager, jpeg_decompress_struct * decompress_info, jpeg_source_mgr * source);
    int jpeg_file_decompressor_init(c_jpeg_operator * jpeg_operator, s_jpeg_error_manager * error_manager, jpeg_decompress_struct * decompress_info, FILE * file);
    int jpeg_decompressor_read_header(jpeg_decompress_struct * decompress_info);
    int jpeg_decompressor_decompress_complete_as_argb(jpeg_decompress_struct * decompress_info, s_jpeg_argb_image * out_buffer);
    int jpeg_decompressor_start(jpeg_decompress_struct * decompress_info, unsigned char *** out_rgb_scanlines);
    int jpeg_decompressor_decompress_partial_as_argb(jpeg_decompress_struct * decompress_info, unsigned char ** rgb_scanlines, s_jpeg_argb_image * out_buffer);
    int jpeg_decompressor_finish(jpeg_decompress_struct * decompress_info);
}

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/jpeg/jpeg_decompressor.h"

inline void c_jpeg_decompressor::set_scale(unsigned int scale)
{
    assert_tag_debug_untracked_jul_11_2011(70, scale >= 1 && scale <= 16);
    m_decompress_info.scale_num = scale;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

inline bool c_jpeg_decompressor::is_complete(void) const
{
    return m_decompress_info.output_scanline == m_decompress_info.output_height;
}

inline c_jpeg_source_decompressor::c_jpeg_source_decompressor(
    c_jpeg_allocator * allocator,
    c_jpeg_decompression_source * source) :
    c_jpeg_decompressor(allocator),
    m_source(source)
{
}

#endif // __JPEG_DECOMPRESSOR_H__
