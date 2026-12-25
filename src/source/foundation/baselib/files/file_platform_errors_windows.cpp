#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\files\\file_platform_errors_windows.cpp"

/* ---------- headers */

#include <xtl.h>

#include "foundation\baselib\files\file_platform_errors_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void file_platform_get_error(s_file_platform_error * error)
{
    csmemset(error, 0, sizeof(*error));
    error->error_code = GetLastError();
}

void file_platform_clear_last_error(void)
{
    SetLastError(ERROR_SUCCESS);
}

void file_platform_format_error(s_file_platform_error const * error, char * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(39, error);
    csnzprintf(buffer, buffer_size, "0x%08x", error->error_code);
}

/* ---------- private code */
