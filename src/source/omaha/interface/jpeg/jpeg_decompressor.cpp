/* ---------- headers */

#include <string.h>
#include "omaha\interface\jpeg\jpeg_decompressor.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_jpeg_decompressor::c_jpeg_decompressor(c_jpeg_allocator * allocator) :
    c_jpeg_operator(allocator),
    m_initialized(false),
    m_rgb_scanlines(NULL)
{
    memset(&m_error_manager, 0, sizeof(m_error_manager));
    memset(&m_decompress_info, 0, sizeof(m_decompress_info));
}

c_jpeg_decompressor::~c_jpeg_decompressor(void)
{
    jpeg_destroy_decompress(&m_decompress_info);
}

bool c_jpeg_decompressor::read_header(s_jpeg_image_details * out_image_details)
{
    assert_decomp(m_initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 35);
    assert_decomp(out_image_details, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 36);

    bool result = false;
    if (jpeg_decompressor_read_header(&m_decompress_info))
    {
        get_image_details(out_image_details);
        result = true;
    }
    return result;
}

bool c_jpeg_decompressor::get_image_details(s_jpeg_image_details * out_image_details)
{
    assert_decomp(m_initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 52);
    assert_decomp(out_image_details, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 53);

    jpeg_calc_output_dimensions(&m_decompress_info);
    out_image_details->width = m_decompress_info.output_width;
    out_image_details->height = m_decompress_info.output_height;
    return false;
}

bool c_jpeg_decompressor::decompress(s_jpeg_argb_image * out_buffer)
{
    assert_decomp(m_initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 66);
    assert_decomp(out_buffer, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 67);

    return jpeg_decompressor_decompress_complete_as_argb(&m_decompress_info, out_buffer) != 0;
}

bool c_jpeg_decompressor::start(void)
{
    assert_decomp(m_initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 74);
    assert_decomp(!m_rgb_scanlines && "start() already succeeded; must call finish() first", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 75);

    return jpeg_decompressor_start(&m_decompress_info, &m_rgb_scanlines) != 0;
}

bool c_jpeg_decompressor::decompress_partial(s_jpeg_argb_image * out_buffer)
{
    assert_decomp(m_initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 83);
    assert_decomp(m_rgb_scanlines && "decompress_partial() called before successful call to start()", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 84);
    assert_decomp(out_buffer, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 85);

    return jpeg_decompressor_decompress_partial_as_argb(&m_decompress_info, m_rgb_scanlines, out_buffer) != 0;
}

bool c_jpeg_decompressor::finish(void)
{
    assert_decomp(m_initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 92);
    assert_decomp(m_rgb_scanlines && "finish() called before successful call to start()", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 93);

    return jpeg_decompressor_finish(&m_decompress_info) != 0;
}

bool c_jpeg_source_decompressor::initialize(void)
{
    assert_decomp(!m_initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 103);

    c_jpeg_decompression_source * source = m_source;
    m_initialized = jpeg_source_decompressor_init(this, &m_error_manager, &m_decompress_info, source) != 0;
    return m_initialized;
}

c_jpeg_file_decompressor::c_jpeg_file_decompressor(c_jpeg_allocator * allocator, char const * filename) :
    c_jpeg_decompressor(allocator),
    m_file(NULL)
{
    assert_decomp(filename, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 117);

    m_file = fopen(filename, "rb");
}

c_jpeg_file_decompressor::~c_jpeg_file_decompressor(void)
{
    if (m_file)
    {
        fclose(m_file);
    }
}

bool c_jpeg_file_decompressor::initialize(void)
{
    assert_decomp(!m_initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompressor.cpp", 134);

    if (m_file)
    {
        m_initialized = jpeg_file_decompressor_init(this, &m_error_manager, &m_decompress_info, m_file) != 0;
    }
    return m_initialized;
}

/* ---------- private code */
