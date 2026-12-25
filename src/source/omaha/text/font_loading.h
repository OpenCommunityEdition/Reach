#pragma once
#ifndef __FONT_LOADING_H__
#define __FONT_LOADING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_file_handle;

struct s_font_package_file_header
{
    unsigned char header_data[0x114];
    long package_table_count;
};

/* ---------- prototypes */

extern bool font_in_emergency_mode(void);
extern s_font_package_file_header const * font_get_package_header_internal(void);
extern bool font_get_package_file_handle(s_file_handle * out_handle);
extern char const * font_get_debug_name(enum e_font_index font_index);

/* ---------- globals */

/* ---------- public code */

#endif // __FONT_LOADING_H__
