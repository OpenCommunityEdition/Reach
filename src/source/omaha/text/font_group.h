#pragma once
#ifndef __FONT_GROUP_H__
#define __FONT_GROUP_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_font_package_size = 32768,
    k_font_package_maximum_fonts = 16,
};

enum e_font_index
{
    _font_index_fallback = -2,
    _font_index_none = -1,
};

/* ---------- definitions */

struct s_font_package_file_header;
struct s_font_package_entry;

struct s_font_package
{
    unsigned short table_offset;
    unsigned short table_count;
    unsigned short data_offset;
    unsigned short data_size;
};

struct s_font_package_character
{
    unsigned long character_code;
    unsigned short offset;
    unsigned short reserved;
};

struct s_font_character
{
    unsigned short reserved;
    unsigned short packed_size;
    unsigned char data[8];
};

/* ---------- prototypes */

extern void font_package_entries_byteswap(s_font_package_entry * entries, long count);
extern void font_package_file_header_byteswap(s_font_package_file_header * header);
extern bool font_package_file_header_validate(s_font_package_file_header const * header);
extern void font_package_header_byteswap(s_font_package * package);
extern bool font_package_header_validate(s_font_package const * package);
extern void font_package_character_byteswap(s_font_package_character * package_character);
extern bool font_package_character_validate(s_font_package const * package, s_font_package_character const * package_character);
extern void font_character_byteswap(s_font_character * character);
extern bool font_character_validate(s_font_character const * character);

/* ---------- globals */

/* ---------- public code */

#endif // __FONT_GROUP_H__
