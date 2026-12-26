#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\async_io_profile.cpp"

#include "omaha\cseries\async_io_profile.h"
#include "core\corelib\cseries\cseries_asserts.h"

static s_async_io_internal_statistics g_async_io_statistics;

void async_io_record_seek(void)
{
    g_async_io_statistics.seek_count.increment();
}

void async_io_record_read(long bytes)
{
    g_async_io_statistics.read_count.increment();
    g_async_io_statistics.bytes_read.add(bytes);
}

void async_io_record_write(long bytes)
{
    g_async_io_statistics.write_count.increment();
    g_async_io_statistics.bytes_written.add(bytes);
}

void async_io_get_statistics(s_async_io_statistics * async_io_statistics)
{
    assert_tag_debug_untracked_jul_11_2011(87, async_io_statistics);
    async_io_statistics->seek_count = g_async_io_statistics.seek_count.peek();
    async_io_statistics->read_count = g_async_io_statistics.read_count.peek();
    async_io_statistics->bytes_read = g_async_io_statistics.bytes_read.peek();
    async_io_statistics->write_count = g_async_io_statistics.write_count.peek();
    async_io_statistics->bytes_written = g_async_io_statistics.bytes_written.peek();
}

void async_io_profile_initialize(void)
{
}

void async_io_profile_dispose(void)
{
}

void async_io_record_read_history(void const * task_data, long task_data_size, void const * buffer, long bytes)
{
}
