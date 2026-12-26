/* ---------- headers */

#include "omaha\interface\jpeg\jpeg.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\jpeg\jpeg_argb_image.h"
#include "omaha\interface\jpeg\jpeg_compression_target.h"
#include "omaha\interface\jpeg\jpeg_compressor.h"
#include "omaha\interface\jpeg\jpeg_decompression_source.h"
#include "omaha\interface\jpeg\jpeg_decompressor.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool jpeg_compress_to_file(
    c_jpeg_allocator * allocator,
    s_jpeg_const_argb_image const * argb_image,
    char const * comment,
    unsigned int comment_length,
    char const * filename)
{
    assert_decomp(
        argb_image,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg.cpp",
        24);
    assert_decomp(
        filename,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg.cpp",
        25);

    bool result = false;
    c_jpeg_file_compressor compressor(allocator, filename);
    if (compressor.initialize())
    {
        if (compressor.compress(argb_image, comment, comment_length))
        {
            result = true;
        }
        else
        {
            generate_event(_event_error, "jpeg: error compressing image to %s", filename);
        }
    }
    else
    {
        generate_event(_event_error, "jpeg: error initializing compressor for %s", filename);
    }
    return result;
}

bool jpeg_compress_to_buffer(
    c_jpeg_allocator * allocator,
    s_jpeg_const_argb_image const * argb_image,
    char const * comment,
    unsigned int comment_length,
    unsigned char * out_compressed_buffer,
    unsigned int * in_out_compressed_buffer_size)
{
    assert_decomp(
        argb_image,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg.cpp",
        58);
    assert_decomp(
        out_compressed_buffer,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg.cpp",
        59);
    assert_decomp(
        in_out_compressed_buffer_size,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg.cpp",
        60);
    assert_decomp(
        *in_out_compressed_buffer_size,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg.cpp",
        61);

    bool result = false;
    c_jpeg_buffer_compression_target target(out_compressed_buffer, *in_out_compressed_buffer_size);
    c_jpeg_target_compressor compressor(allocator, &target);
    if (compressor.initialize())
    {
        if (compressor.compress(argb_image, comment, comment_length))
        {
            *in_out_compressed_buffer_size = target.get_compressed_size();
            result = true;
        }
        else
        {
            generate_event(_event_error, "jpeg: error compressing image");
        }
    }
    else
    {
        generate_event(_event_error, "jpeg: error initializing compressor");
    }
    return result;
}

bool jpeg_read_image_details_from_buffer(
    c_jpeg_allocator * allocator,
    unsigned char const * compressed_buffer,
    unsigned int compressed_buffer_size,
    s_jpeg_image_details * out_image_details)
{
    assert_decomp(
        compressed_buffer,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg.cpp",
        94);
    assert_decomp(
        compressed_buffer_size,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg.cpp",
        95);
    assert_decomp(
        out_image_details,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg.cpp",
        96);

    bool result = false;
    c_jpeg_buffer_decompression_source source(compressed_buffer, compressed_buffer_size);
    c_jpeg_source_decompressor decompressor(allocator, &source);
    if (decompressor.initialize())
    {
        result = decompressor.read_header(out_image_details);
    }
    else
    {
        generate_event(_event_error, "jpeg: error initializing decompressor");
    }
    return result;
}

/* ---------- private code */
