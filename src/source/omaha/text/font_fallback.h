#pragma once
#ifndef __FONT_FALLBACK_H__
#define __FONT_FALLBACK_H__

/* ---------- headers */

#include "omaha\text\font_group.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

enum
{
    k_font_character_page_size = 8,
    k_font_character_page_size_bits = 3,
    k_font_location_page_index_bits = 21,
    k_font_location_page_count_bits = 11,
    k_font_character_maximum_pages = 1026,
};

/* ---------- definitions */

enum e_utf32;

struct s_kerning_pair
{
    unsigned char second_character;
    char offset;
};

struct s_font_header
{
    long version;
    char debug_name[32];
    short ascending_height;
    short descending_height;
    short leading_height;
    short leading_width;
    long kerning_pairs_offset;
    long kerning_pair_count;
    unsigned char character_first_kerning_pair_index[256];
    long location_table_offset;
    long location_table_count;
    long character_count;
    long character_data_offset;
    long character_data_size_bytes;
    unsigned long no_such_character_data_location;
    long maximum_packed_pixel_size_bytes;
    long maximum_unpacked_pixel_size_bytes;
    long total_packed_pixel_size_bytes;
    long total_unpacked_pixel_size_bytes;
};

/* ---------- prototypes */

extern long font_get_line_height(s_font_header const * header);
extern short font_get_kerning_pair_offset(s_font_header const * header, unsigned long first_character, unsigned long second_character);
extern void font_header_byteswap(s_font_header * header);
extern void font_kerning_pairs_byteswap(s_kerning_pair * kerning_pairs, long kerning_pair_count);
extern bool font_header_validate(s_font_header const * header);

extern void fallback_font_initialize(void);
extern s_font_header const * fallback_font_get_header(void);
extern bool fallback_font_get_character(e_utf32 character, s_font_character const ** out_character, void const ** out_pixel_data);

/* ---------- globals */

extern unsigned char k_fallback_font_data[4500];
extern s_font_header const * g_fallback_font_header;

/* ---------- public code */

#endif // __FONT_FALLBACK_H__

