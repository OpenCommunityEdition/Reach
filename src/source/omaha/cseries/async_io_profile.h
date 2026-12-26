#pragma once
#ifndef __ASYNC_IO_PROFILE_H__
#define __ASYNC_IO_PROFILE_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"

/* ---------- constants */

/* ---------- definitions */

struct s_async_io_statistics
{
    long seek_count;
    long read_count;
    long bytes_read;
    long write_count;
    long bytes_written;
};

struct s_async_io_internal_statistics
{
    c_interlocked_int32 seek_count;
    c_interlocked_int32 read_count;
    c_interlocked_int32 bytes_read;
    c_interlocked_int32 write_count;
    c_interlocked_int32 bytes_written;
};

/* ---------- prototypes */

extern void async_io_profile_initialize(void);
extern void async_io_profile_dispose(void);
extern void async_io_get_statistics(s_async_io_statistics * async_io_statistics);

extern void async_io_record_seek(void);
extern void async_io_record_read(long bytes);
extern void async_io_record_write(long bytes);
extern void async_io_record_read_history(void const * task_data, long task_data_size, void const * buffer, long bytes);

/* ---------- globals */

/* ---------- public code */

#endif // __ASYNC_IO_PROFILE_H__
