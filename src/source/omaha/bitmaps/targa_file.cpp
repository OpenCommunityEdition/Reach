/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\bitmaps\\targa_file.cpp"

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\bitmaps\bitmaps.h"
#include "omaha\bitmaps\targa_file.h"

/* ---------- constants */

#define TARGA_SWAP_WORD(value) (static_cast<unsigned short>(((value) >> 8) | ((value) << 8)))
#define TARGA_SWAP_DWORD(value) ((((value) >> 24) | (((value) >> 8) & 0x0000FF00UL) | (((value) << 8) & 0x00FF0000UL) | ((value) << 24)))

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void byte_swap_tga_header(tga_header * header)
{
    header->first_color_map_entry_index = TARGA_SWAP_WORD(header->first_color_map_entry_index);
    header->color_map_length = TARGA_SWAP_WORD(header->color_map_length);
    header->xorigin = TARGA_SWAP_WORD(header->xorigin);
    header->yorigin = TARGA_SWAP_WORD(header->yorigin);
    header->width = TARGA_SWAP_WORD(header->width);
    header->height = TARGA_SWAP_WORD(header->height);
}

bool targa_export(s_file_reference * file, bitmap_data const * bitmap, bool first_pixel_horizontal_is_left, bool first_pixel_vertical_is_top)
{
    unsigned char image_descriptor_alpha_bits;
    bool success = false;
    unsigned long file_error_code = 0;
    unsigned char image_bytes_per_pixel;

    assert_tag_debug_untracked_jul_11_2011(125, file!=NULL);
    assert_tag_debug_untracked_jul_11_2011(126, bitmap!=NULL);
    assert_tag_debug_untracked_jul_11_2011(127, bitmap->type==_bitmap_type_2d);
    assert_tag_debug_untracked_jul_11_2011(128, bitmap->width<=k_maximum_exported_bitmap_width);

    if (file_create(file) && file_open(file, _permission_write_bit, &file_error_code))
    {
        switch (bitmap->format)
        {
        case _bitmap_format_r5g6b5:
            image_descriptor_alpha_bits = 0;
            image_bytes_per_pixel = 2;
            break;
        case _bitmap_format_a1r5g5b5:
            image_descriptor_alpha_bits = 1;
            image_bytes_per_pixel = 2;
            break;
        case _bitmap_format_a4r4g4b4:
            image_descriptor_alpha_bits = 4;
            image_bytes_per_pixel = 2;
            break;
        case _bitmap_format_x8r8g8b8:
            image_descriptor_alpha_bits = 0;
            image_bytes_per_pixel = 3;
            break;
        case _bitmap_format_a8r8g8b8:
            image_descriptor_alpha_bits = 8;
            image_bytes_per_pixel = 4;
            break;
        default:
            assert_tag_debug_untracked_jul_11_2011(156, !"unsupported pixel format");
            image_bytes_per_pixel = 0;
            break;
        }

        if (image_bytes_per_pixel != 0)
        {
            short const mipmap_level = 0;
            tga_header header;

            header.id_length = 0;
            header.color_map_type = 0;
            header.image_type = _tga_image_type_uncompressed_true_color;
            header.first_color_map_entry_index = 0;
            header.color_map_length = 0;
            header.color_map_entry_size = 0;
            header.xorigin = 0;
            header.yorigin = 0;
            header.width = static_cast<unsigned short>(bitmap->width);
            header.height = static_cast<unsigned short>(bitmap->height);
            header.depth = static_cast<unsigned char>(8 * image_bytes_per_pixel);
            header.image_descriptor = image_descriptor_alpha_bits;
            SET_FLAG(header.image_descriptor, _tga_image_descriptor_horizontal_orientation_bit4, !first_pixel_horizontal_is_left);
            SET_FLAG(header.image_descriptor, _tga_image_descriptor_vertical_orientation_bit5, first_pixel_vertical_is_top);
            byte_swap_tga_header(&header);

            success = file_write(file, sizeof(header), &header);
            if (success)
            {
                for (long row = 0; success && row < bitmap->height; row++)
                {
                    u_tga_row_pixels dest_pixels;
                    void const * source_pixels = bitmap_2d_address(bitmap, 0, static_cast<short>(row), mipmap_level);

                    switch (bitmap->format)
                    {
                    case _bitmap_format_r5g6b5:
                    case _bitmap_format_a1r5g5b5:
                    case _bitmap_format_a4r4g4b4:
                        for (long pixel_index = 0; pixel_index < bitmap->width; pixel_index++)
                        {
                            dest_pixels.word_pixel[pixel_index] = TARGA_SWAP_WORD(static_cast<unsigned short const *>(source_pixels)[pixel_index]);
                        }
                        break;
                    case _bitmap_format_x8r8g8b8:
                        for (long pixel_index = 0; pixel_index < bitmap->width; pixel_index++)
                        {
                            dest_pixels.rgb888_pixel[pixel_index].r = static_cast<unsigned char>((static_cast<unsigned long const *>(source_pixels)[pixel_index] & 0x00FF0000) >> 16);
                            dest_pixels.rgb888_pixel[pixel_index].g = static_cast<unsigned char>((static_cast<unsigned long const *>(source_pixels)[pixel_index] & 0x0000FF00) >> 8);
                            dest_pixels.rgb888_pixel[pixel_index].b = static_cast<unsigned char>(static_cast<unsigned long const *>(source_pixels)[pixel_index] & 0x000000FF);
                        }
                        break;
                    case _bitmap_format_a8r8g8b8:
                        for (long pixel_index = 0; pixel_index < bitmap->width; pixel_index++)
                        {
                            dest_pixels.dword_pixel[pixel_index] = TARGA_SWAP_DWORD(static_cast<unsigned long const *>(source_pixels)[pixel_index]);
                        }
                        break;
                    default:
                        halt_tag_debug_untracked_jul_11_2011(227, "unreachable");
                        break;
                    }

                    success = file_write(file, static_cast<unsigned long>(bitmap->width * image_bytes_per_pixel), &dest_pixels);
                }
            }
        }

        file_close(file);
    }

    return success;
}

bitmap_data * targa_import(s_file_reference * file)
{
    unsigned long file_error_code = 0;
    bitmap_data * bitmap = NULL;

    if (file_open(file, _permission_read_bit, &file_error_code))
    {
        short format;
        unsigned char const desired_tga_header[12] = { 0, 0, _tga_image_type_uncompressed_true_color, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        tga_header header;

        if (file_read(file, sizeof(header), false, &header))
        {
            byte_swap_tga_header(&header);
            if (memcmp(&header, desired_tga_header, sizeof(desired_tga_header)) == 0)
            {
                long bytes_per_pixel;

                if (header.depth == 32)
                {
                    format = _bitmap_format_a8r8g8b8;
                    bytes_per_pixel = 4;
                }
                else if (header.depth == 24)
                {
                    format = _bitmap_format_x8r8g8b8;
                    bytes_per_pixel = 4;
                }
                else if (header.depth == 16)
                {
                    unsigned char alpha_bits = header.image_descriptor & TGA_IMAGE_DESCRIPTOR_ALPHA_MASK;

                    switch (alpha_bits)
                    {
                    case 0:
                        format = _bitmap_format_r5g6b5;
                        break;
                    case 1:
                        format = _bitmap_format_a1r5g5b5;
                        break;
                    case 4:
                        format = _bitmap_format_a4r4g4b4;
                        break;
                    default:
                        format = NONE;
                        break;
                    }

                    bytes_per_pixel = 2;
                }
                else
                {
                    format = NONE;
                }

                if (format != NONE)
                {
                    short const mipmap_level = 0;

                    bitmap = bitmap_2d_new(static_cast<short>(header.width), static_cast<short>(header.height), 0, format, 0);
                    if (bitmap != NULL)
                    {
                        bool success = true;

                        for (long row = 0; success && row < bitmap->height; row++)
                        {
                            switch (bitmap->format)
                            {
                            case _bitmap_format_r5g6b5:
                            case _bitmap_format_a1r5g5b5:
                            case _bitmap_format_a4r4g4b4:
                                {
                                    unsigned short * dest_pixels = static_cast<unsigned short *>(bitmap_2d_address(bitmap, 0, static_cast<short>(row), mipmap_level));

                                    success = file_read(file, static_cast<unsigned long>(bitmap->width * bytes_per_pixel), false, dest_pixels);
                                    if (success)
                                    {
                                        for (long pixel_index = 0; pixel_index < bitmap->width; pixel_index++)
                                        {
                                            dest_pixels[pixel_index] = TARGA_SWAP_WORD(dest_pixels[pixel_index]);
                                        }
                                    }
                                }
                                break;
                            case _bitmap_format_a8r8g8b8:
                                {
                                    unsigned long * dest_pixels = static_cast<unsigned long *>(bitmap_2d_address(bitmap, 0, static_cast<short>(row), mipmap_level));

                                    success = file_read(file, static_cast<unsigned long>(bitmap->width * bytes_per_pixel), false, dest_pixels);
                                    if (success)
                                    {
                                        for (long pixel_index = 0; pixel_index < bitmap->width; pixel_index++)
                                        {
                                            dest_pixels[pixel_index] = TARGA_SWAP_DWORD(dest_pixels[pixel_index]);
                                        }
                                    }
                                }
                                break;
                            case _bitmap_format_x8r8g8b8:
                                {
                                    color_3b * convert_row_pixels;
                                    unsigned long * row_pixels = static_cast<unsigned long *>(bitmap_2d_address(bitmap, 0, static_cast<short>(row), mipmap_level));
                                    long row_bytes_actual;
                                    long row_bytes_read;

                                    row_bytes_actual = static_cast<long>(sizeof(unsigned long) * static_cast<size_t>(bitmap->width));
                                    row_bytes_read = static_cast<long>(sizeof(color_3b) * static_cast<size_t>(bitmap->width));
                                    convert_row_pixels = reinterpret_cast<color_3b *>(reinterpret_cast<unsigned char *>(row_pixels) + (row_bytes_actual - row_bytes_read));

                                    success = file_read(file, static_cast<unsigned long>(row_bytes_read), false, convert_row_pixels);
                                    if (success)
                                    {
                                        for (long i = 0; i < bitmap->width; i++)
                                        {
                                            row_pixels[i] = 0xFF000000 | static_cast<unsigned long>(convert_row_pixels[i].r << 16) | static_cast<unsigned long>(convert_row_pixels[i].g << 8) | convert_row_pixels[i].b;
                                        }
                                    }
                                }
                                break;
                            default:
                                halt_tag_debug_untracked_jul_11_2011(360, "unreachable");
                                break;
                            }
                        }

                        if (success)
                        {
                            if (TEST_BIT(header.image_descriptor, _tga_image_descriptor_horizontal_orientation_bit4))
                            {
                                switch (bitmap->format)
                                {
                                case _bitmap_format_r5g6b5:
                                case _bitmap_format_a1r5g5b5:
                                case _bitmap_format_a4r4g4b4:
                                    for (long row = 0; row < bitmap->height; row++)
                                    {
                                        unsigned short * row_pixels = static_cast<unsigned short *>(bitmap_2d_address(bitmap, 0, static_cast<short>(row), mipmap_level));

                                        for (long i = 0, j = bitmap->width - 1; i < j; i++, j--)
                                        {
                                            unsigned short temp = row_pixels[i];
                                            row_pixels[i] = row_pixels[j];
                                            row_pixels[j] = temp;
                                        }
                                    }
                                    break;
                                case _bitmap_format_x8r8g8b8:
                                case _bitmap_format_a8r8g8b8:
                                    for (long row = 0; row < bitmap->height; row++)
                                    {
                                        unsigned long * row_pixels = static_cast<unsigned long *>(bitmap_2d_address(bitmap, 0, static_cast<short>(row), mipmap_level));

                                        for (long i = 0, j = bitmap->width - 1; i < j; i++, j--)
                                        {
                                            unsigned long temp = row_pixels[i];
                                            row_pixels[i] = row_pixels[j];
                                            row_pixels[j] = temp;
                                        }
                                    }
                                    break;
                                default:
                                    halt_tag_debug_untracked_jul_11_2011(404, "unreachable");
                                    break;
                                }
                            }

                            if (!TEST_BIT(header.image_descriptor, _tga_image_descriptor_vertical_orientation_bit5))
                            {
                                long remainder_bytes;
                                long pitch = bitmap_mipmap_get_row_pitch(bitmap, mipmap_level);
                                long number_of_longs;

                                number_of_longs = static_cast<long>(static_cast<size_t>(pitch) / sizeof(long));
                                remainder_bytes = static_cast<long>(static_cast<size_t>(pitch) % sizeof(long));

                                for (long i = 0, j = bitmap->height - 1; i < j; i++, j--)
                                {
                                    long * flip_long = static_cast<long *>(bitmap_2d_address(bitmap, 0, static_cast<short>(i), mipmap_level));
                                    unsigned char * flip_byte;
                                    long * flop_long = static_cast<long *>(bitmap_2d_address(bitmap, 0, static_cast<short>(j), mipmap_level));
                                    unsigned char * flop_byte;
                                    long k;

                                    for (k = 0; k < number_of_longs; k++)
                                    {
                                        long temp = flip_long[k];
                                        flip_long[k] = flop_long[k];
                                        flop_long[k] = temp;
                                    }

                                    flip_byte = reinterpret_cast<unsigned char *>(&flip_long[k]);
                                    flop_byte = reinterpret_cast<unsigned char *>(&flop_long[k]);

                                    for (k = 0; k < remainder_bytes; k++)
                                    {
                                        unsigned char temp = flip_byte[k];
                                        flip_byte[k] = flop_byte[k];
                                        flop_byte[k] = temp;
                                    }
                                }
                            }
                        }

                        if (!success)
                        {
                            generate_event(_event_warning, "tga file does not appear to be valid");

                            bitmap_delete(bitmap);
                            bitmap = NULL;
                        }
                    }
                }
            }
        }
    }
    else
    {
        generate_event(_event_warning, "file not found");
    }

    return bitmap;
}

/* ---------- private code */
