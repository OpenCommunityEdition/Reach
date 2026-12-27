/* ---------- headers */

#include "omaha\interface\jpeg\jpeg_compressor.h"
#include "omaha\interface\jpeg\jpeg_argb_image.h"
#include "omaha\interface\jpeg\jpeg_compression_target.h"
#include "interfacelib\jpeg_internal.h"
#include "core\corelib\cseries\cseries_asserts.h"

#include <stdio.h>
#include <string.h>

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_compressor.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_jpeg_compressor::c_jpeg_compressor(c_jpeg_allocator * allocator) :
    c_jpeg_operator(allocator),
    m_initialized(false),
    m_quality_level(k_default_quality_level)
{
    memset(&m_error_manager, 0, sizeof(m_error_manager));
    memset(&m_compress_info, 0, sizeof(m_compress_info));
}

c_jpeg_compressor::~c_jpeg_compressor(void)
{
    jpeg_destroy_compress(&m_compress_info);
}

bool c_jpeg_compressor::compress(
    s_jpeg_const_argb_image const * argb_image,
    char const * comment,
    unsigned int comment_length)
{
    assert_tag_debug_untracked_jul_11_2011(36, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(37, argb_image);
    return jpeg_compressor_compress_argb_as_rgb(&m_compress_info, argb_image, comment, comment_length) != 0;
}

bool c_jpeg_target_compressor::initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(47, !m_initialized);
    c_jpeg_compression_target * target = m_target;
    m_initialized = jpeg_target_compressor_init(
        this,
        &m_error_manager,
        &m_compress_info,
        target) != 0;
    return m_initialized;
}

c_jpeg_file_compressor::c_jpeg_file_compressor(c_jpeg_allocator * allocator, char const * filename) :
    c_jpeg_compressor(allocator),
    m_file(NULL)
{
    assert_tag_debug_untracked_jul_11_2011(61, filename);
    m_file = fopen(filename, "wb");
}

c_jpeg_file_compressor::~c_jpeg_file_compressor(void)
{
    if (m_file != NULL)
    {
        fclose(m_file);
    }
}

bool c_jpeg_file_compressor::initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(78, !m_initialized);
    if (m_file != NULL)
    {
        m_initialized = jpeg_file_compressor_init(this, &m_error_manager, &m_compress_info, m_file) != 0;
    }
    return m_initialized;
}

extern "C" void jpeg_compressor_set_parameters(j_compress_ptr cinfo)
{
    c_jpeg_compressor * compressor = static_cast<c_jpeg_compressor *>(cinfo->client_data);
    jpeg_set_defaults(cinfo);
    jpeg_set_quality(cinfo, compressor->get_quality_level(), 1);
}

long c_jpeg_compressor::get_quality_level(void) const
{
    return m_quality_level;
}

extern "C" void jpeg_compressor_set_rgb_parameters(
    j_compress_ptr cinfo,
    s_jpeg_const_argb_image const * argb_image)
{
    cinfo->image_width = argb_image->width;
    cinfo->image_height = argb_image->height;
    cinfo->input_components = 3;
    cinfo->in_color_space = JCS_RGB;
    jpeg_compressor_set_parameters(cinfo);
}

/* ---------- private code */
