#pragma once
#ifndef __FONT_LOADING_H__
#define __FONT_LOADING_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\cseries\language.h"
#include "omaha\tag_files\files.h"
#include "omaha\text\font_group.h"

/* ---------- constants */

enum
{
    k_maximum_font_table_size = 2048,
    k_fonts_max_retry_count = 3,
    k_async_priority_blocking_below_sound = 6,
};

/* ---------- definitions */

struct s_file_handle;
struct s_font_header;
enum e_font_id;

struct s_font_loading_state
{
    char debug_filename[32];
    e_font_index font_index;
    bool file_open;
    s_file_reference file_reference;
    s_async_task_id task_id;
    c_synchronized_int32 started;
    c_synchronized_int32 failed;
    c_async_completion_flag finished;
};

struct s_font_loading_task
{
    s_font_loading_state * loading_state;
};

struct s_font_globals
{
    bool initialized;
    bool cached_to_hard_drive;
    bool emergency_mode;
    bool fonts_unavailable;
    e_language language;
    long failure_retry_count;
    c_synchronized_int32 async_error;
    s_font_loading_state package_loading_state;
    struct s_font_package_file_header const * package_file_header;
    unsigned char header_storage[k_font_package_size];
};

struct s_font_package_font_entry
{
    long header_offset;
    long header_size;
    long reserved;
};

struct s_font_package_file_header
{
    union
    {
        unsigned char header_data[0x114];
        struct
        {
            long version;
            long font_count;
            s_font_package_font_entry fonts[16];
            long font_mapping[16];
            long header_data_offset;
            long header_data_size;
            long package_table_offset;
        };
    };
    long package_table_count;
};

/* ---------- prototypes */

extern bool font_in_emergency_mode(void);
extern s_font_package_file_header const * font_get_package_header_internal(void);
extern bool font_get_package_file_handle(s_file_handle * out_handle);
extern void font_initialize_emergency(void);
extern void font_initialize(void);
extern void font_dispose(void);
extern void font_idle(void);
extern void font_reload(void);
extern s_font_header const * font_get_header_internal(e_font_index font_index);
extern char const * font_get_debug_name(enum e_font_index font_index);
extern s_font_header const * font_get_header(e_font_id font_id);
extern e_font_index font_get_font_index(e_font_id font_id);
extern long font_table_get_font_file_references(
    char const * text,
    s_file_reference const * directory,
    s_file_reference * references,
    long max_references,
    long * font_id_mapping,
    long max_font_ids);

/* ---------- globals */

extern char const * const k_hard_drive_font_directory;
extern char const * const k_dvd_font_directory;
extern char const * const k_font_package_base_name;
extern char const * const k_font_package_suffix;

/* ---------- public code */

#endif // __FONT_LOADING_H__
