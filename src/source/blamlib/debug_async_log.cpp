/* ---------- headers */

#include "blamlib\debug_async_log.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include <string.h>

/* ---------- public code */

void c_debug_async_log::initialize(c_allocation_interface * allocator, unsigned long buffer_size)
{
    m_buffer.allocate_storage(allocator, buffer_size);
}

bool c_debug_async_log::open(char const * filename)
{
    close();
    return m_buffer.open_file(make_debug_path(filename), _async_buffer_file_access_write, _async_buffer_disposition_create_new);
}

void c_debug_async_log::write(char const * text)
{
    long bytes_written = 0;
    bool fatal_error = false;
    m_buffer.write(text, strlen(text), &bytes_written, &fatal_error);
    if (bytes_written != static_cast<long>(strlen(text)) || fatal_error)
    {
        generate_event(_event_warning, "sound:event:log: sound event logging stopped for some reason!");
    }
}

void c_debug_async_log::close(void)
{
    m_buffer.close_file();
}

void c_debug_async_log::dispose(c_allocation_interface * allocator)
{
    m_buffer.release_storage(allocator);
}
