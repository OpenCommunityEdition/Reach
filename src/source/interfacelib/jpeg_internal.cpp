#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\jpeg_internal.cpp"
/* ---------- headers */

#include "interfacelib\jpeg_internal.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void convert_argb_to_rgb(unsigned char const * source, unsigned int source_pixel_count, unsigned char * destination, unsigned int destination_pixel_count);
static void convert_rgb_to_argb(unsigned char const * source, unsigned int source_pixel_count, unsigned char * destination, unsigned int destination_pixel_count);

/* ---------- globals */

/* ---------- public code */

long jpeg_target_compressor_init(void * client_data, s_jpeg_error_manager * error_manager, j_compress_ptr cinfo, jpeg_destination_mgr * destination)
{
    long result = FALSE;

    cinfo->err = jpeg_error_manager_init(&error_manager->error_manager);
    if (setjmp(error_manager->setjmp_buffer))
    {
        jpeg_destroy_compress(cinfo);
    }
    else
    {
        cinfo->client_data = client_data;
        jpeg_create_compress(cinfo);
        cinfo->dest = destination;
        result = TRUE;
    }

    return result;
}

long jpeg_file_compressor_init(void * client_data, s_jpeg_error_manager * error_manager, j_compress_ptr cinfo, FILE * file)
{
    long result = FALSE;

    cinfo->err = jpeg_error_manager_init(&error_manager->error_manager);
    if (setjmp(error_manager->setjmp_buffer))
    {
        jpeg_destroy_compress(cinfo);
    }
    else
    {
        cinfo->client_data = client_data;
        jpeg_create_compress(cinfo);
        jpeg_stdio_dest(cinfo, file);
        result = TRUE;
    }

    return result;
}

long jpeg_compressor_compress_argb_as_rgb(j_compress_ptr cinfo, s_jpeg_const_argb_image const * image, char const * comment, unsigned int comment_length)
{
    s_jpeg_error_manager * error_manager = (s_jpeg_error_manager *)cinfo->err;
    unsigned long const * argb_pixels = NULL;
    JSAMPROW row = NULL;
    JSAMPARRAY scanlines = &row;
    long result = FALSE;

    if (!setjmp(error_manager->setjmp_buffer))
    {
        row = (JSAMPROW)(*cinfo->mem->alloc_large)((j_common_ptr)cinfo, JPOOL_IMAGE, image->width * 3);
        if (row)
        {
            jpeg_compressor_set_rgb_parameters(cinfo, image);
            jpeg_start_compress(cinfo, TRUE);

            if (comment && comment_length)
            {
                jpeg_write_marker(cinfo, JPEG_COM, (JOCTET const *)comment, comment_length);
            }

            while (cinfo->next_scanline < cinfo->image_height)
            {
                argb_pixels = image->pixels + cinfo->next_scanline * image->pitch;
                convert_argb_to_rgb((unsigned char const *)argb_pixels, image->width, row, image->width);
                jpeg_write_scanlines(cinfo, scanlines, 1);
            }

            jpeg_finish_compress(cinfo);
            result = TRUE;
        }
    }

    return result;
}

long jpeg_source_decompressor_init(void * client_data, s_jpeg_error_manager * error_manager, j_decompress_ptr cinfo, jpeg_source_mgr * source)
{
    long result = FALSE;

    cinfo->err = jpeg_error_manager_init(&error_manager->error_manager);
    if (setjmp(error_manager->setjmp_buffer))
    {
        jpeg_destroy_decompress(cinfo);
    }
    else
    {
        cinfo->client_data = client_data;
        jpeg_create_decompress(cinfo);
        cinfo->src = source;
        result = TRUE;
    }

    return result;
}

long jpeg_file_decompressor_init(void * client_data, s_jpeg_error_manager * error_manager, j_decompress_ptr cinfo, FILE * file)
{
    long result = FALSE;

    cinfo->err = jpeg_error_manager_init(&error_manager->error_manager);
    if (setjmp(error_manager->setjmp_buffer))
    {
        jpeg_destroy_decompress(cinfo);
    }
    else
    {
        cinfo->client_data = client_data;
        jpeg_create_decompress(cinfo);
        jpeg_stdio_src(cinfo, file);
        result = TRUE;
    }

    return result;
}

long jpeg_decompressor_read_header(j_decompress_ptr cinfo)
{
    s_jpeg_error_manager * error_manager = (s_jpeg_error_manager *)cinfo->err;
    long result = FALSE;

    if (!setjmp(error_manager->setjmp_buffer))
    {
        result = jpeg_read_header(cinfo, TRUE) == JPEG_HEADER_OK;
    }

    return result;
}

long jpeg_decompressor_decompress_complete_as_argb(j_decompress_ptr cinfo, s_jpeg_argb_image * image)
{
    s_jpeg_error_manager * jpeg_error_manager = (s_jpeg_error_manager *)cinfo->err;
    JSAMPARRAY sample_rows = NULL;
    unsigned long * pixels = NULL;
    JDIMENSION start_row = 0;
    JDIMENSION scanline_count = 0;
    JDIMENSION index = 0;
    long result = FALSE;

    if (!setjmp(jpeg_error_manager->setjmp_buffer))
    {
        sample_rows = (*cinfo->mem->alloc_sarray)((j_common_ptr)cinfo, JPOOL_IMAGE, cinfo->output_width * 3, cinfo->rec_outbuf_height);
        if (sample_rows)
        {
            jpeg_start_decompress(cinfo);

            while (cinfo->output_scanline < cinfo->output_height)
            {
                start_row = cinfo->output_scanline;
                scanline_count = jpeg_read_scanlines(cinfo, sample_rows, cinfo->rec_outbuf_height);
                for (index = 0; index < scanline_count; index++)
                {
                    pixels = image->pixels + (start_row + index) * image->pitch;
                    convert_rgb_to_argb(sample_rows[index], cinfo->output_width, (unsigned char *)pixels, cinfo->output_width);
                }
            }

            jpeg_finish_decompress(cinfo);
            result = TRUE;
        }
    }

    return result;
}

long jpeg_decompressor_start(j_decompress_ptr cinfo, JSAMPARRAY * scanlines)
{
    s_jpeg_error_manager * error_manager = (s_jpeg_error_manager *)cinfo->err;
    long result = FALSE;

    if (!setjmp(error_manager->setjmp_buffer))
    {
        *scanlines = (*cinfo->mem->alloc_sarray)((j_common_ptr)cinfo, JPOOL_IMAGE, cinfo->output_width * 3, cinfo->rec_outbuf_height);
        if (*scanlines)
        {
            jpeg_start_decompress(cinfo);
            result = TRUE;
        }
    }

    return result;
}

long jpeg_decompressor_decompress_partial_as_argb(j_decompress_ptr cinfo, JSAMPARRAY scanlines, s_jpeg_argb_image * image)
{
    s_jpeg_error_manager * jpeg_error_manager = (s_jpeg_error_manager *)cinfo->err;
    unsigned long * pixels = NULL;
    JDIMENSION start_row = 0;
    JDIMENSION scanline_count = 0;
    JDIMENSION index = 0;
    long result = FALSE;

    if (!setjmp(jpeg_error_manager->setjmp_buffer))
    {
        start_row = cinfo->output_scanline;
        scanline_count = jpeg_read_scanlines(cinfo, scanlines, cinfo->rec_outbuf_height);
        for (index = 0; index < scanline_count; index++)
        {
            pixels = image->pixels + (start_row + index) * image->pitch;
            convert_rgb_to_argb(scanlines[index], cinfo->output_width, (unsigned char *)pixels, cinfo->output_width);
        }

        result = TRUE;
    }

    return result;
}

long jpeg_decompressor_finish(j_decompress_ptr cinfo)
{
    s_jpeg_error_manager * error_manager = (s_jpeg_error_manager *)cinfo->err;
    long result = FALSE;

    if (!setjmp(error_manager->setjmp_buffer))
    {
        jpeg_finish_decompress(cinfo);
        result = TRUE;
    }

    return result;
}

/* ---------- private code */

static void convert_argb_to_rgb(unsigned char const * source, unsigned int source_pixel_count, unsigned char * destination, unsigned int destination_pixel_count)
{
    unsigned long const * source_limit = (unsigned long const *)source + source_pixel_count;
    unsigned long const * source_byte = (unsigned long const *)source;
    unsigned char * target = destination;
    unsigned long pixel = 0;

    while (source_byte < source_limit)
    {
        pixel = *source_byte++;
        *target++ = (unsigned char)((pixel >> 16) & 0xFF);
        *target++ = (unsigned char)((pixel >> 8) & 0xFF);
        *target++ = (unsigned char)(pixel & 0xFF);
    }
}

static void convert_rgb_to_argb(unsigned char const * source, unsigned int source_pixel_count, unsigned char * destination, unsigned int destination_pixel_count)
{
    unsigned char const * source_last = source + source_pixel_count * 3;
    unsigned char const * source_bytes = source;
    unsigned long * destination_pixel = (unsigned long *)destination;
    unsigned long pixel = 0;

    while (source_bytes < source_last)
    {
        pixel = 0xFF000000 | (source_bytes[0] << 16) | (source_bytes[1] << 8) | source_bytes[2];
        source_bytes += 3;
        *destination_pixel++ = pixel;
    }
}
