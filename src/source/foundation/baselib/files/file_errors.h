#pragma once
#ifndef __FILE_ERRORS_H__
#define __FILE_ERRORS_H__

/* ---------- headers */

#include "foundation\baselib\files\file_path.h"

/* ---------- constants */

/* ---------- definitions */

enum e_file_error_mode
{
    _file_error_normal = 0,
    _file_error_silent = 1,
    k_file_error_mode_count = 2,
};

/* ---------- prototypes */

struct s_file_accessor;

void file_errors_suppress_push(void);
void file_errors_suppress_pop(void);
void file_error(char const * function_name, e_file_error_mode error_mode, s_file_accessor const * file);
void file_utility_error(char const * function_name, e_file_error_mode error_mode, c_file_path const * path1, c_file_path const * path2);

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_ERRORS_H__

