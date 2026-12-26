/* ---------- headers */

#include "blamlib\async_io_file_overlapped_windows.h"

/* ---------- public code */

void initialize_simple_overlapped(
    unsigned long file_offset,
    unsigned long bytes_to_read,
    struct _OVERLAPPED * overlapped,
    s_simple_read_file_ex_overlapped_result * result)
{
    overlapped->Offset = file_offset;
    overlapped->OffsetHigh = 0;
    overlapped->hEvent = result;
    result->m_unused = bytes_to_read;
    result->reset();
}

void s_simple_read_file_ex_overlapped_result::reset(void)
{
    m_completed.set(0);
}

void WINAPI simple_read_file_ex_completion_routine(
    unsigned long error_code,
    unsigned long bytes_transferred,
    struct _OVERLAPPED * overlapped)
{
    s_simple_read_file_ex_overlapped_result * result =
        static_cast<s_simple_read_file_ex_overlapped_result *>(overlapped->hEvent);
    if (result)
    {
        result->m_error_code = error_code;
        result->m_bytes_transferred = bytes_transferred;
        result->m_completed.set(1);
    }
}
