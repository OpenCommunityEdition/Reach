#pragma once
#ifndef __FILES_WINDOWS_H__
#define __FILES_WINDOWS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_file_handle
{
    unsigned long m_handle;
};

/* ---------- prototypes */

extern bool file_handle_is_valid(s_file_handle file_handle);
extern void invalidate_file_handle(s_file_handle * file_handle);

/* ---------- globals */

/* ---------- public code */

#endif // __FILES_WINDOWS_H__

