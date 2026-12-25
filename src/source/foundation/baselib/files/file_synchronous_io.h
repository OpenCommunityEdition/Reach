#pragma once
#ifndef __FILE_SYNCHRONOUS_IO_H__
#define __FILE_SYNCHRONOUS_IO_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\flags.h"
#include "foundation\baselib\files\file_errors.h"
#include "foundation\baselib\files\file_path.h"

/* ---------- constants */

enum e_file_open_flags
{
    _file_open_read_bit = 0,
    _file_open_write_bit = 1,
    _file_open_write_append_bit = 2,
    _file_open_write_allow_read_bit = 3,
    _file_open_temporary_bit = 4,
    _file_open_delete_on_close_bit = 5,
    _file_open_random_access_bit = 6,
    _file_open_sequential_scan_bit = 7,
    k_num_file_open_flags = 8
};

enum e_find_files_flags
{
    _find_files_recursive_bit = 0,
    _find_files_files_bit = 1,
    _find_files_directories_bit = 2,
    k_num_find_files_flags = 3
};

enum e_file_open_result
{
    _file_open_succeeded = 0,
    _file_open_file_not_found = 1,
    _file_open_access_denied = 2,
    _file_open_invalid_name = 3,
    _file_open_path_not_found = 4,
    _file_open_invalid_drive = 5,
    _file_open_sharing_violation = 6,
    _file_open_append_failed = 7,
    _file_open_unknown_error = 8,
};

enum e_file_overwrite_mode;

/* ---------- definitions */

struct s_file_accessor
{
    void * handle; // 0x0
    e_file_location location; // 0x4
    unsigned int position; // 0x8
    s_static_string<256> path; // 0xC
};

struct s_find_files_data
{
    unsigned char data[976];
};

struct s_file_time;

/* ---------- prototypes */

extern e_file_open_result file_open(c_file_path const * path, c_flags_zero_init<e_file_open_flags, unsigned long, 8> flags, e_file_error_mode error_mode, s_file_accessor * out_file);
extern bool file_close(s_file_accessor * file);
extern bool file_create(c_file_path const * path, e_file_overwrite_mode mode);
extern bool file_valid(s_file_accessor const * file);
extern bool file_write(s_file_accessor * file, unsigned int size, e_file_error_mode error_mode, void const * buffer);
extern void file_print(s_file_accessor * file, char const * string);
extern unsigned int file_get_eof(s_file_accessor * file);
extern bool file_set_eof(s_file_accessor * file, unsigned int size);
extern unsigned int file_get_position(s_file_accessor * file);
extern bool file_set_position(s_file_accessor * file, unsigned int position, e_file_error_mode error_mode);
extern bool file_get_read_only(s_file_accessor * file);
extern bool file_set_position_eof(s_file_accessor * file);
extern bool file_at_eof(s_file_accessor * file);
extern bool file_flush(s_file_accessor * file);
extern void file_invalidate(s_file_accessor * file);
extern bool file_valid(s_file_accessor const * file);
extern bool file_write(s_file_accessor * file, unsigned int size, e_file_error_mode error_mode, void const * buffer);
extern void file_print(s_file_accessor * file, char const * string);
extern void file_printf(s_file_accessor * file, char const * format, ...);
extern void file_vprintf(s_file_accessor * file, char const * format, char * arglist);
extern bool file_read(s_file_accessor * file, unsigned int size, e_file_error_mode error_mode, void * buffer);
extern bool file_read_from_position(s_file_accessor * file, unsigned int position, unsigned int size, e_file_error_mode error_mode, void * buffer);
extern bool file_write_to_position(s_file_accessor * file, unsigned int position, unsigned int size, e_file_error_mode error_mode, void const * buffer);
extern bool file_copy(c_file_path const * source, c_file_path const * dest, e_file_overwrite_mode mode);
extern bool file_set_read_only(c_file_path const * path, bool read_only);
extern bool directory_exists(c_file_path const * path);
extern bool directory_create(c_file_path const * path);
extern void find_files_start(s_flags<e_find_files_flags, unsigned long, 3> flags, c_file_path const * path, char const * extension, s_find_files_data * data);
extern bool find_files_next(s_find_files_data * data, c_file_path * out_path, s_file_time * out_time);
extern void find_files_end(s_find_files_data * data);

/* ---------- globals */

extern char const * k_file_directory_string;

/* ---------- public code */

#endif // __FILE_SYNCHRONOUS_IO_H__

