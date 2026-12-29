#pragma once
#ifndef __FILES_WINDOWS_H__
#define __FILES_WINDOWS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    _permission_read_bit = 1 << 0,
    _permission_write_bit = 1 << 1,
    _file_open_temporary_bit = 5,
};

/* ---------- definitions */

// file_helpers.h needs the permission bits above, and c_aligned_stored_buffered_file_writer needs its writer
#include "omaha\toolbox\file_helpers.h"

struct s_file_reference;

struct s_file_handle
{
    unsigned long m_handle;
};

template<long k_buffer_size_val>
class c_aligned_stored_buffered_file_writer
{
public:
    c_aligned_stored_buffered_file_writer(void);
    void initialize(s_file_reference * file);
    bool write(char const * buffer, long size);
    bool flush(void);
    unsigned long get_position(void);
    bool set_position(unsigned long position);

private:
    c_aligned_buffered_file_writer m_writer; // 0x0
    char m_write_buffer[k_buffer_size_val]; // 0x10
};

template<long k_buffer_size_val>
unsigned long c_aligned_stored_buffered_file_writer<k_buffer_size_val>::get_position(void)
{
    return m_writer.get_position();
}

template<long k_buffer_size_val>
bool c_aligned_stored_buffered_file_writer<k_buffer_size_val>::set_position(unsigned long position)
{
    return m_writer.set_position(position);
}

template<long k_buffer_size_val>
c_aligned_stored_buffered_file_writer<k_buffer_size_val>::c_aligned_stored_buffered_file_writer(void)
{
}

template<long k_buffer_size_val>
void c_aligned_stored_buffered_file_writer<k_buffer_size_val>::initialize(s_file_reference * file)
{
    m_writer.initialize(file, m_write_buffer, k_buffer_size_val);
}

template<long k_buffer_size_val>
bool c_aligned_stored_buffered_file_writer<k_buffer_size_val>::write(char const * buffer, long size)
{
    return m_writer.write(buffer, size);
}

template<long k_buffer_size_val>
bool c_aligned_stored_buffered_file_writer<k_buffer_size_val>::flush(void)
{
    return m_writer.flush();
}

/* ---------- prototypes */

extern bool file_handle_is_valid(s_file_handle file_handle);
extern void invalidate_file_handle(s_file_handle * file_handle);
extern bool file_reference_get_file_handle(s_file_reference const * reference, s_file_handle * handle);
extern char * file_reference_get_fullpath(s_file_reference const * reference, char * path, long maximum_length);
template<long k_maximum_length>
char * file_reference_get_fullpath(s_file_reference const * reference, char (&path)[k_maximum_length])
{
    return file_reference_get_fullpath(reference, path, k_maximum_length);
}
extern unsigned long file_get_position(s_file_reference const * reference);
extern bool file_set_position(s_file_reference * reference, unsigned long position, bool suppress_errors);
extern bool file_read_from_position(s_file_reference * reference, unsigned long position, unsigned long size, bool print_error, void * buffer);
extern unsigned long file_get_eof(s_file_reference const * reference);
extern bool file_set_eof(s_file_reference * reference, unsigned long size);
extern bool file_write_to_position(s_file_reference * reference, unsigned long position, unsigned long size, void const * buffer);
extern bool file_reference_create_temporary(s_file_reference * reference);

/* ---------- globals */

extern bool g_force_aligned_utility_drive;

/* ---------- public code */

#endif // __FILES_WINDOWS_H__