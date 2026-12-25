#pragma once
#ifndef __FILE_OUTPUT_BUFFER_H__
#define __FILE_OUTPUT_BUFFER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum
{
    k_file_output_buffer_size = 16384,
};

/* ---------- definitions */

struct s_file_accessor;

class c_file_output_buffer
{
public:
    c_file_output_buffer(void);
    ~c_file_output_buffer(void);
    void attach_file(s_file_accessor * file);
    void release_file(void);
    void write(long length, void const * data);
    void flush(void);

private:
    void write_internal(long length, void const * data);

    s_file_accessor * m_file;
    s_static_array<unsigned char, k_file_output_buffer_size> m_buffer;
    long m_buffer_length;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_OUTPUT_BUFFER_H__

