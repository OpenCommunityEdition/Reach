#pragma once
#ifndef __FILE_PLATFORM_ERRORS_WINDOWS_H__
#define __FILE_PLATFORM_ERRORS_WINDOWS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_file_platform_error
{
    unsigned long error_code; // 0x0
};

/* ---------- prototypes */

extern "C" void * csmemset(void * buffer, int c, unsigned int size);

extern void file_platform_get_error(s_file_platform_error * error);
extern void file_platform_clear_last_error(void);
extern void file_platform_format_error(s_file_platform_error const * error, char * buffer, long buffer_size);

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_PLATFORM_ERRORS_WINDOWS_H__

