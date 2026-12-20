#pragma once
#ifndef __ASYNC_IO_WINDOWS_H__
#define __ASYNC_IO_WINDOWS_H__

/* ---------- headers */

#include "foundation\threadlib\async\async.h"
#include "omaha\tag_files\files_windows.h"

class c_synchronized_int32;

/* ---------- constants */

enum e_file_open_disposition
{
    _file_open_disposition_create_always = 0,
    _file_open_disposition_open_existing = 1,
};

/* ---------- definitions */

/* ---------- prototypes */

extern s_async_task_id async_create_file(char const * file_path, unsigned long desired_access, e_file_open_disposition disposition, unsigned long flags, long priority, long category, s_file_handle volatile * out_handle, c_async_completion_flag * completion_flag);
extern s_async_task_id async_close_file(s_file_handle file_handle, long priority, long category, c_async_completion_flag * completion_flag);
extern s_async_task_id async_get_file_size(s_file_handle file_handle, unsigned long volatile * out_size, long priority, long category, c_async_completion_flag * completion_flag);
extern s_async_task_id async_read_position(s_file_handle file_handle, void * buffer, long size, unsigned long position, long priority, long category, c_synchronized_int32 * bytes_read, c_async_completion_flag * completion_flag);
extern s_async_task_id async_write_position(s_file_handle file_handle, void * buffer, long size, unsigned long position, long priority, long category, bool is_utility_drive, c_synchronized_int32 * bytes_written, c_async_completion_flag * completion_flag);

/* ---------- globals */

/* ---------- public code */

#endif // __ASYNC_IO_WINDOWS_H__

