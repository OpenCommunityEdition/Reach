#pragma once
#ifndef __FILES_H__
#define __FILES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_file_reference
{
    unsigned long m_signature;
    unsigned short m_flags;
    short m_location;
    char m_path[256];
    long m_extra[2];
};

/* ---------- prototypes */

extern s_file_reference * file_reference_create_from_path(s_file_reference * reference, char const * path, bool is_directory);
extern bool file_exists(s_file_reference const * reference);
extern bool file_write(s_file_reference * reference, unsigned long size, void const * buffer);
extern bool file_delete(s_file_reference * reference);

/* ---------- globals */

/* ---------- public code */

#endif // __FILES_H__
