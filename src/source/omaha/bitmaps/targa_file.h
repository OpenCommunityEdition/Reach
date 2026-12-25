#pragma once
#ifndef __TARGA_FILE_H__
#define __TARGA_FILE_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    _tga_image_type_none = 0,
    _tga_image_type_uncompressed_color_mapped = 1,
    _tga_image_type_uncompressed_true_color = 2,
    _tga_image_type_uncompressed_black_and_white = 3,
    _tga_image_type_rle_color_mapped = 4,
    _tga_image_type_rle_true_color = 5,
    _tga_image_type_rle_black_and_white = 6,
    NUMBER_OF_TGA_IMAGE_TYPES = 7,
    _tga_image_descriptor_alpha_bit0 = 0,
    _tga_image_descriptor_alpha_bit1 = 1,
    _tga_image_descriptor_alpha_bit2 = 2,
    _tga_image_descriptor_alpha_bit3 = 3,
    _tga_image_descriptor_horizontal_orientation_bit4 = 4,
    _tga_image_descriptor_vertical_orientation_bit5 = 5,
    _tga_image_descriptor_unused_bit6 = 6,
    _tga_image_descriptor_unused_bit7 = 7,
    NUMBER_OF_TGA_IMAGE_DESCRIPTOR_FLAGS = 8,
    TGA_IMAGE_DESCRIPTOR_ALPHA_MASK = 15,
    k_maximum_exported_bitmap_width = 2048,
};

/* ---------- definitions */

struct s_file_reference;
struct bitmap_data;

struct color_3b
{
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

#pragma pack(push, 1)
struct tga_header
{
    unsigned char id_length;
    unsigned char color_map_type;
    unsigned char image_type;
    unsigned short first_color_map_entry_index;
    unsigned short color_map_length;
    unsigned char color_map_entry_size;
    unsigned short xorigin;
    unsigned short yorigin;
    unsigned short width;
    unsigned short height;
    unsigned char depth;
    unsigned char image_descriptor;
};
#pragma pack(pop)

union u_tga_row_pixels
{
    unsigned short word_pixel[k_maximum_exported_bitmap_width];
    color_3b rgb888_pixel[k_maximum_exported_bitmap_width];
    unsigned long dword_pixel[k_maximum_exported_bitmap_width];
};

/* ---------- prototypes */

extern bool targa_export(s_file_reference * file, bitmap_data const * bitmap, bool first_pixel_horizontal_is_left, bool first_pixel_vertical_is_top);
extern void byte_swap_tga_header(tga_header * header);
extern bitmap_data * targa_import(s_file_reference * file);

/* ---------- globals */

/* ---------- public code */

#endif // __TARGA_FILE_H__
